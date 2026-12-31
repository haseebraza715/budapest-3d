#define DUNA_COURT_BAKE
#define DUNA_GLYPHS
#include "Scene.h"
#include "CanopyAtlas.h"
#include "Folk.h"
#include <zlib.h>
#include <map>
#include <fstream>
#include <filesystem>
#include <cassert>
#include "service.h"
using namespace scene;
namespace scene {
#include "partition.h"
#include "surface.h"
}
struct Packed{V pos;int8_t nx,ny,nz,g;uint8_t r,gc,b,a;};
static_assert(sizeof(Packed)==20);
int8_t pack(float x){assert(std::isfinite(x));return std::clamp(lroundf(x),-127L,127L);}
Packed encode(Vertex v){
 auto [x,y,z]=v.n;auto c=v.color;assert(std::isfinite(length(v.p)));
 return {v.p,pack(x*127),pack(y*127),pack(z*127),pack(v.glow*4),uint8_t(c>>16),uint8_t(c>>8),uint8_t(c),uint8_t(c>>24)};
}
void writegz(std::string name,const void* p,size_t n){
 gzFile f=gzopen(name.c_str(),"wb4");
 if(!f || gzwrite(f,p,n)!=n || gzclose(f)!=Z_OK)throw std::runtime_error(name);
 printf("%s %zu bytes raw\n",name.c_str(),n);
}
int main(int argc,char** argv){
 std::string dir=std::string(argv[1])+"/";
 Mesh m;
 using Key=std::array<int,3>;
 std::map<Key,std::vector<unsigned>> groups;
 size_t start=0;int section=-1;
 constexpr int leafRange=24001; // sorts after every other group
 std::map<std::array<int,2>,V> lampHeads; // one entry per street lamp, 2 m cells
 std::vector<people::Sitter> sitters;people::ledger=&sitters;
 std::vector<std::vector<unsigned>> seated; // vertex numbers of each noted figure
 auto group=[&](const char* name){
    ++section;
    for(unsigned i=start;i<m.v.size();i+=3){
        Vertex* v=&m.v[i];V a=v[0].p,b=v[1].p,c=v[2].p;
        if(v->glow<-19.5f){
            // Leaf cards stay whole, in cells of their own at the end of the
            // stream. gpu.js draws the near ones as several smaller cards.
            assert(i+6<=m.v.size()&&v[5].glow==v->glow&&(v[2].color>>24)==2&&(v[5].color>>24)==3);
            V p=(a+c)*.5f;
            auto& cell=groups[{leafRange,int(floor(p.x/220)),int(floor(p.z/220))}];
            cell.push_back(i);cell.push_back(i+3);
            i+=3;continue;
        }
        float area=.5f*length(cross(b-a,c-a));
        float span=std::max({length(a-b),length(a-c),length(b-c)});
        if((v->color>>24)==32&&v->glow>0&&v->glow<.001f){
            size_t who=size_t(lroundf(v->glow*1e6f))-1;
            if(seated.size()<=who)seated.resize(who+1);
            for(unsigned k=0;k<3;++k)seated[who].push_back(i+k);
        }
        if(v->glow>=-19.5f&&v->glow<signs::shopTag-.5f){
            C surface=surfaceClass(v)<<24;
            for(int k=0;k<3;++k)v[k].color=(v[k].color&0xffffff)|surface;
        }
        V p=(a+b+c)/3;
        if(v->glow>=2.f&&v->glow<4.2f&&((v->color>>16)&255)>225&&(v->color&255)>90)
            lampHeads.try_emplace({int(floor(p.x/2)),int(floor(p.z/2))},p);
        bool landmark=section==4||section==5||section==18; // castle, Parliament + Chain Bridge, Basilica + Bastion
        int range=area>2||span>7||section==0||section==1||v->glow<0||(landmark&&(area>.11f||span>1.7f))?24000:
            area>.11f||span>1.7f?1800:((section>=4&&section<=8)||section==19?950:440);
        int step=range==24000?440:range==1800?215:range==950?170:115;
        groups[{range,int(floor(p.x/step)),int(floor(p.z/step))}].push_back(i);
    }
    start=m.v.size();
 };
 partition(m,group);
 std::vector<int> lights;
 signs::shopFronts(m,lights);
 printf("%zu shop signs\n",(m.v.size()-start)/6);
 group("shop signs");
 people::ledger=nullptr;
 // Where each baked figure ended up, and a tag that lets the browser hide it.
 struct Sat{V root;float yaw;int id,mode,tag;};
 std::vector<Sat> sats;
 for(size_t who=0;who<seated.size();++who){
    auto& ids=seated[who];const auto& s=sitters.at(who);
    if(ids.empty())continue;
    assert(ids.size()%s.size==0);
    for(size_t at=0;at<ids.size();at+=s.size){
        V a=m.v[ids[at]].p,b=m.v[ids[at+s.other]].p-a,c=m.v[ids[at+s.another]].p-a;
        V was=s.second-s.first,also=s.third-s.first;
        // Ground-plane map from draw() space to city space.
        float det=was.x*also.z-was.z*also.x;assert(fabsf(det)>.01f);
        auto moved=[&](V q){
            float u=(q.x*also.z-q.z*also.x)/det,v=(was.x*q.z-was.z*q.x)/det;
            return V{b.x*u+c.x*v,q.y,b.z*u+c.z*v};
        };
        V root=a+moved(s.root-s.first),face=moved({sinf(s.yaw),0,cosf(s.yaw)});
        // Anything beyond a turn, a shift and a mild shear would be a mistake.
        assert(hypotf(face.x,face.z)>.7f&&hypotf(face.x,face.z)<1.4f);
        unsigned used=0;
        bool taken[96]={}; // tags 128..223; higher values belong to night ornament
        for(auto& q:sats)if(length(q.root-root)<80)taken[q.tag]=true;
        while(used<95&&taken[used])used++;
        assert(!taken[used]);
        sats.push_back({root,atan2f(face.x,face.z),s.id,s.pose==people::Pose::Seat?3:1,int(used)});
        for(size_t k=at;k<at+s.size;k++){auto& c=m.v[ids[k]].color;c=(c&0xffffff)|(C(128+used)<<24);}
    }
 }
 printf("%zu baked figures can be swapped\n",sats.size());
 // Light for the inner streets: one light every 32 m, at the kerb of a mapped road (class 4 or 5).
 auto roadAt=[&](int x,int z){
    int i=x+3072,j=z+3584;
    if(i<0||j<0||i>=8192||j>=8192)return false;
    int c=geo::data().streets[size_t(j)*8192+i];return c==4||c==5;
 };
 for(int gz=-3200;gz<4400;gz+=32)for(int gx=-2900;gx<4900;gx+=32){
    bool placed=false;
    for(int r=0;r<16&&!placed;r+=2)for(int k=0;k<8&&!placed;k++){
        int x=gx+int(r*cosf(k*PI/4)),z=gz+int(r*sinf(k*PI/4));
        if(roadAt(x,z)&&(!roadAt(x+4,z)||!roadAt(x-4,z)||!roadAt(x,z+4)||!roadAt(x,z-4))){
            V q{float(x),geo::height(x,z)+6,float(z)};
            lampHeads.try_emplace({int(floor(q.x/2)),int(floor(q.z/2))},q);placed=true;
        }
    }
 }
 std::ofstream out(dir+"city.json");
 out.precision(9);
 out<<"{\"tiles\":[";
 // Start the leaves on a whole card, so none straddles an index block.
 if(auto leaves=groups.lower_bound({leafRange,-100000,-100000});leaves!=groups.begin()){
    size_t before=0;
    for(auto it=groups.begin();it!=leaves;++it)before+=it->second.size();
    auto& last=std::prev(leaves)->second;
    if(before%2)last.push_back(last.back());
 }
 std::vector<Packed> vertices;vertices.reserve(m.v.size()+180000);
 for(auto& [key,ids]:groups){
    size_t begin=vertices.size();
    V lo{1e6,1e6,1e6},hi=-lo;
    for(auto i:ids)for(int k=0;k<3;++k){
        auto v=encode(m.v[i+k]);vertices.push_back(v);
        auto [x,y,z]=v.pos;
        lo={std::min(lo.x,x),std::min(lo.y,y),std::min(lo.z,z)};
        hi={std::max(hi.x,x),std::max(hi.y,y),std::max(hi.z,z)};
    }
    V center=(lo+hi)*.5f;
    float radius=.5f*length(hi-lo)+.02f;
    if(begin)out<<',';
    out<<'['<<begin<<','<<vertices.size()-begin<<','<<center.x<<','<<center.y<<','<<center.z<<','<<radius<<','<<std::min(key[0],24000);
    if(key[0]==leafRange)out<<",1";
    out<<']';
 }
 printf("%zu static triangles in %zu groups\n",vertices.size()/3,groups.size());
 out<<"],\"lamps\":[";
 bool firstLamp=true;
 for(auto& [cell,q]:lampHeads){out<<(firstLamp?"":",")<<int(round(q.x))<<','<<int(round(q.y))<<','<<int(round(q.z));firstLamp=false;}
 printf("%zu lamp heads\n",lampHeads.size());
 // A point on the pavement for the weak light before each open shop.
 out<<"],\"shops\":[";
 for(size_t i=0;i<lights.size();i++)out<<(i?",":"")<<lights[i];
 printf("%zu shop light points\n",lights.size()/2);
 // Ten detailed bodies in their own small buffers.
 std::vector<folk::Vert> folkVerts;std::vector<uint16_t> folkIndex;
 out<<"],\"folk\":{\"meshes\":[";
 for(int k=0;k<10;k++){
    auto body=folk::build(k);assert(body.v.size()<65536);
    out<<(k?",":"")<<'['<<folkIndex.size()<<','<<body.i.size()<<','<<folkVerts.size()<<']';
    folkVerts.insert(folkVerts.end(),body.v.begin(),body.v.end());
    folkIndex.insert(folkIndex.end(),body.i.begin(),body.i.end());
 }
 if(folkIndex.size()%2)folkIndex.push_back(0);
 printf("%zu detailed vertices, %zu detailed indices, %zu detailed GPU bytes\n",folkVerts.size(),folkIndex.size(),
    folkVerts.size()*sizeof(folk::Vert)+folkIndex.size()*2);
 out<<"],\"vertices\":"<<folkVerts.size()<<",\"indices\":"<<folkIndex.size()<<",\"people\":[";
 for(size_t k=0;k<sats.size();k++){auto& q=sats[k];
    out<<(k?",":"")<<'['<<q.root.x<<','<<q.root.y<<','<<q.root.z<<','<<q.yaw<<','<<q.id<<','<<q.mode<<','<<q.tag<<']';}
 {
    std::vector<uint8_t> bytes(folkVerts.size()*sizeof(folk::Vert)+folkIndex.size()*2);
    memcpy(bytes.data(),folkVerts.data(),folkVerts.size()*sizeof(folk::Vert));
    memcpy(bytes.data()+folkVerts.size()*sizeof(folk::Vert),folkIndex.data(),folkIndex.size()*2);
    writegz(dir+"folk.gz",bytes.data(),bytes.size());
 }
 out<<"],";
 constexpr int walkers[]={3,11,17,25,31,6,12,23,33,21},dancers[]={7,17,33,14,43,35,22,28};
 auto idList=[&](const char* name,const int* ids,int n){
    out<<"\""<<name<<"\":[";for(int k=0;k<n;k++)out<<(k?",":"")<<ids[k];out<<']';};
 idList("walkIds",walkers,10);out<<',';idList("danceIds",dancers,8);
 out<<"},\"objects\":{";
 for(int k=0;k<4;k++){
    Mesh obj;
    if(k<2)addBoat(obj,k,{},0);
    if(k==2)obj=trams::ganz(U"2",U"KÖZVÁGÓHÍD",5.7f);
    if(k==3)obj=crossings::train(4,false,true);
    if(k)out<<',';
    out<<'"'<<std::array{"boat","speedboat","tram","combino"}[k]<<"\":["<<vertices.size()<<','<<obj.v.size()<<']';
    for(auto v:obj.v)vertices.push_back(encode(v));
 }
 auto instance=[&](const std::string& tag,const Mesh& obj){
    out<<",\""<<tag<<"\":["<<vertices.size()<<','<<obj.v.size()<<']';
    for(auto v:obj.v){if(v.glow<signs::shopTag-.5f)v.color&=0xffffffu;vertices.push_back(encode(v));}
 };
 instance("tramFar",rail::atDistance(trams::ganz(U"2",U"KÖZVÁGÓHÍD",5.7f)));
 instance("combinoFar",rail::atDistance(crossings::train(4,false,true)));
 instance("northtram",trams::ganz(U"2",U"JÁSZAI MARI TÉR",5.7f));
 instance("combino6",crossings::train(6,false,true));
 instance("combino4p",crossings::train(4,false,false));
 instance("combino6b",crossings::train(6,false,false));
 instance("tram47",trams::ganz(U"47",U"DEÁK FERENC TÉR",5.55f));
 instance("tram47b",trams::ganz(U"47",U"VÁROSHÁZ TÉR",5.55f));
 instance("chainbus",chaintraffic::bus(true));
 instance("chainreturn",chaintraffic::bus(false));
 instance("taxi",chaintraffic::cab(chaintraffic::taxi));
 constexpr int groove=16;
 for(int i=0;i<8;i++)for(int j=0;j<groove;j++){
    Mesh obj;
    people::draw(obj,{},0,dancers[i],4*PI*j/(5.88f*groove),people::Pose::Dance);
    instance("dance"+std::to_string(i*groove+j),obj);
 }
 // Instance the same lower-quay traffic as the native scene.
 constexpr C automotive[]={0xa43128,0xd8d6ca,0x383f46,0x466782,0x9d9d9a,0xdeb322,0xe1e2e3,0x262b32};
 for(unsigned i=0;i<std::size(automotive);++i){
    auto car=riverwalk::car(automotive[i]);
    out<<",\"car"<<i<<"\":["<<vertices.size()<<','<<car.v.size()<<']';
    for(auto v:car.v)vertices.push_back(encode(v));
 }
 const Mesh& coach=funicularPart(false);
 out<<R"(,"cable":[)"<<vertices.size()<<','<<coach.v.size()<<']';
 for(auto v:coach.v)vertices.push_back(encode(v));
 // Eight phases of one complete stride per wardrobe, reused across the city.
 constexpr int pedestrianFrames=8;
 int pedestrianTris=0;
 for(int i=0;i<10;i++)for(int phase=0;phase<pedestrianFrames;phase++){
    Mesh obj;
    people::draw(obj,{},0,walkers[i],2*PI*phase/pedestrianFrames,people::Pose::Walk);
    out<<",\"walk"<<(i*pedestrianFrames+phase)<<"\":["<<vertices.size()<<','<<obj.v.size()<<']';
    for(auto v:obj.v){v.color&=0xffffffu;vertices.push_back(encode(v));}
    pedestrianTris+=obj.v.size()/3;
 }
 printf("%d pedestrian triangles\n",pedestrianTris);
 assert(pedestrianTris<=200000);
 for(int k=0;k<island::runnerKinds*island::runnerSteps;k++){
    Mesh obj;
    island::runner(obj,k/island::runnerSteps,2*PI*(k%island::runnerSteps)/island::runnerSteps);
    instance("run"+std::to_string(k),obj);
 }
 out<<"},\"count\":"<<vertices.size();
 writeService(out);out<<",\"paths\":{";
 for(int k=0;k<4;k++){
    if(k)out<<',';
    out<<'"'<<std::array{"boat","speedboat","tram","combino"}[k]<<"\":[";
    bool first=true;
    for(int i=0;i<(k<2?boatCount:k==2?2:0);i++){
        if(k<2&&vessel(i,0).kind!=k)continue;
        if(!first)out<<',';
        first=false;out<<'[';
        int n=k<2?int(round(10200.f/std::array{5.4,5.8,8.1,7.,4.7,5.,9.}[i])):128;
        for(int j=0;j<n;j++){
            float t=j*.5f;
            V p;float yaw;
            if(k<2){auto b=vessel(i,t);p=b.pos;yaw=b.yaw;}
            else{
                p=geo::liberty(crossingTram(2,i?6:4,t));
                yaw=geo::liberty.angle+PI*.5f+(i?PI:0);
            }
            if(j)out<<',';
            out<<'['<<p.x<<','<<p.y<<','<<p.z<<','<<yaw<<']';
        }
        out<<']';
    }
    out<<']';
 }
 out<<R"(,"tram47":[],"tram47b":[],"tramFar":[],"combinoFar":[],"northtram":[],"combino4p":[],"combino6b":[],"combino6":[],"chainbus":[],"chainreturn":[],"taxi":[])";
 for(int i=0;i<8*groove;i++)out<<",\"dance"<<i<<"\":[]";
 auto placement=[&](const char* key,V p,float a){
    out<<",\""<<key<<"\":["<<p.x<<','<<p.y<<','<<p.z<<','<<a<<']';
 };
 placement("stageA",geo::a38(evening::ship),geo::a38.angle);
 placement("stageB",geo::ruin(evening::garden),geo::ruin.angle);
 placement("chain",geo::chain({0,11.613f,0}),geo::chain.angle);
 out<<",\"elisabeth\":[[";
 for(auto& stop:bridgetraffic::loop()){
    if(stop.s>0)out<<',';
    out<<'['<<stop.p.x<<','<<stop.p.y<<','<<stop.p.z<<','<<stop.s<<']';
 }
 out<<"]]";
 out<<",\"car0\":[";
 for(int lane=0;lane<4;++lane){
    if(lane)out<<',';
    out<<'[';V prev;float along=0;
    int side=lane<2?-1:1,dir=lane%2?1:-1;
    for(int k=0;k<=586;++k){
        float z=dir>0?-2490+10*k:3370-10*k;
        V p{streets::axis(side,z,-1.62f*side*dir),4.794f,z};
        if(k){along+=length(p-prev);out<<',';}
        out<<'['<<p.x<<','<<p.y<<','<<p.z<<','<<along<<']';prev=p;
    }
    out<<']';
 }
 // A closed loop per inner street, with the same four numbers for each point.
 auto closed=[&](const std::vector<V>& loop){
    out<<'[';float along=0;
    for(size_t k=0;k<loop.size();k++){
        if(k){along+=length(loop[k]-loop[k-1]);out<<',';}
        out<<'['<<loop[k].x<<','<<loop[k].y<<','<<loop[k].z<<','<<along<<']';
    }
    out<<']';
 };
 for(auto& loop:citylife::carLoops()){out<<',';closed(loop);}
 out<<']';
 for(int k=1;k<8;k++)out<<",\"car"<<k<<"\":[]";
 out<<R"(,"cable":[)";
 for(int dir:{-1,1}){
    if(dir>0)out<<',';
    out<<'[';
    for(int i=0;i<170;i++){
        float phase=std::clamp(1.18f*cosf((.5f*i+18.4f)*(2*PI/85.f)),-1.f,1.f);
        float progress=41+dir*37.33f*phase;
        V p=geo::cable({-302+progress,59-47.4f/82.f*progress,51+dir*2.19f});
        if(i)out<<',';
        out<<'['<<p.x<<','<<p.y<<','<<p.z<<','<<geo::cable.angle<<']';
    }
    out<<']';
 }
 out<<']';
 // All phases share the same circuits. Each point holds xyz and cumulative
 // distance so the speed stays constant around bends and after map transforms.
 out<<",\"walk0\":[";
 bool firstRoute=true;
 auto circuit=[&](float lo,float hi,float r,auto project){
    if(!firstRoute)out<<',';
    firstRoute=false;
    out<<'[';
    float distance=0;
    V previous{};
    bool firstPoint=true;
    auto addPoint=[&](float x,float side){
        V p=project(x,side);
        if(!firstPoint){distance+=length(p-previous);out<<',';}
        firstPoint=false;
        previous=p;
        out<<'['<<p.x<<','<<p.y<<','<<p.z<<','<<distance<<']';
    };
    int n=int(ceilf((hi-lo)/2));
    for(float s:{1.f,-1.f}){
        for(int j=(s>0?0:1);j<=n;j++)addPoint(std::lerp(lo,hi,s>0?float(j)/n:1-float(j)/n),r*s);
        for(int j=1;j<=8;j++){
            float a=j*PI/8;
            addPoint((s>0?hi:lo)+s*r*sinf(a),s*r*cosf(a));
        }
    }
    out<<']';
 };
 for(float s:{-1.f,1.f}){
    circuit(-178,178,.42f,[&](float x,float d){return geo::chain({x,11.8f,s*bridgeWalk(x)+d});});
    for(auto [lo,hi]:{std::pair{-1250.f,-76.f},std::pair{77.f,934.f}})
        circuit(lo,hi,.73f,[&](float z,float d){return geo::walk({s*193.61f+d,4.76f,z});});
 }
 circuit(-92,92,.69f,[](float z,float d){return geo::bme({-267+d,9.04f,2150+z});});
 for(V block:{geo::northBlock,geo::southBlock})
    circuit(-68,68,.74f,[&](float z,float d){return geo::elte({-300+d,9.04f,block.z+z});});
 circuit(-72,72,.69f,[](float z,float d){return geo::corv({249+d,9.08f,1930+z});});
 circuit(-34,34,.71f,[](float x,float d){return geo::market({392+x,9.08f,1841+d});});
 for(auto& loop:citylife::walkLoops()){out<<',';closed(loop);}
 out<<']';
 for(int k=1;k<10*pedestrianFrames;k++)out<<",\"walk"<<k<<"\":[]";
 // Runners on Margaret Island, with their own routes and three figures.
 out<<",\"run0\":[";
 for(auto& r:island::runs()){
    if(&r!=&island::runs()[0])out<<',';
    out<<'[';
    for(size_t i=0;i<r.p.size();i++)out<<(i?",[":"[")<<r.p[i].x<<','<<r.p[i].y<<','<<r.p[i].z<<','<<r.at[i]<<']';
    out<<']';
 }
 out<<']';
 for(int k=1;k<island::runnerKinds*island::runnerSteps;k++)out<<",\"run"<<k<<"\":[]";
 out<<"}}";out.close();
 writegz(dir+"city.gz",vertices.data(),vertices.size()*20);
 auto& streets=geo::data().streets;
 writegz(dir+"roads.gz",streets.data(),streets.size());
 auto foliage=canopyPixels();writegz(dir+"leaves.gz",foliage.data(),foliage.size());
}
