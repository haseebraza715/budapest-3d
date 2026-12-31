#define DUNA_VIGADO
#define DUNA_COURT_BAKE
#include "Alignment.h"
#include "Scene.h"
#include "Quay.h"
#include "WalkingBody.h"
#include "CanopyAtlas.h"
#include <zlib.h>
#include <map>
#include <fstream>
#include <stdexcept>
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
 auto [x,y,z]=v.n;
 auto c=v.color;
 assert(std::isfinite(length(v.p)));
 return {v.p,pack(x*127),pack(y*127),pack(z*127),pack(v.glow*4),uint8_t(c>>16),uint8_t(c>>8),uint8_t(c),uint8_t(c>>24)};
}
void writegz(std::string name,const void* p,size_t n){
 gzFile f=gzopen(name.c_str(),"wb4");
 if(!f || gzwrite(f,p,n)!=n || gzclose(f)!=Z_OK)throw std::runtime_error(name);
 printf("%s %zu bytes raw\n",name.c_str(),n);
}
int main(int argc,char** argv){
 if(argc!=2)return 2;
 std::string dir=std::string(argv[1])+"/";
 Mesh m;
 using Key=std::array<int,3>;
 std::map<Key,std::vector<unsigned>> groups;
 size_t start=0;int section=-1;
 auto group=[&](const char*){
    ++section;
    for(unsigned i=start;i<m.v.size();i+=3){
        Vertex* v=&m.v[i];V a=v[0].p,b=v[1].p,c=v[2].p;
        float area=.5f*length(cross(b-a,c-a));
        float span=std::max({length(a-b),length(a-c),length(b-c)});
        if(v->glow>=-19.5f){
            C surface=surfaceClass(v)<<24;
            for(int k=0;k<3;++k)v[k].color=(v[k].color&0xffffff)|surface;
        }
        V p=(a+b+c)/3;
        // Cull far pieces below the street camera horizon and remote decoration.
        float dist=length(p-korzo::zero);
        if(section>0&&dist>2140.f&&p.y<130.f)continue;
        if(dist>1160.f&&area<.65f&&span<3.8f&&v->glow>=-19.5f)continue;
        int range=area>2||span>7||section==0||section==1||v->glow<0?24000:
            area>.11f||span>1.7f?1800:((section>=4&&section<=8)||section==19?950:440);
        int step=range==24000?440:range==1800?215:range==950?170:115;
        groups[{range,int(floor(p.x/step)),int(floor(p.z/step))}].push_back(i);
    }
    start=m.v.size();
 };
 partition(m,group);
 const auto firstQuayVertex=m.v.size();
 korzo::build(m);
 printf("%zu Vigadó tér triangles\n",(m.v.size()-firstQuayVertex)/3);
 group("Vigado");
 std::ofstream out(dir+"city.json");
 out.exceptions(std::ios::failbit | std::ios::badbit);
 out.precision(9);
 out<<"{\"tiles\":[";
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
    out<<'['<<begin<<','<<vertices.size()-begin<<','<<center.x<<','<<center.y<<','<<center.z<<','<<radius<<','<<key[0]<<']';
 }
 printf("%zu static triangles in %zu groups\n",vertices.size()/3,groups.size());
 out<<"],\"objects\":{";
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
    for(auto v:obj.v){v.color&=0xffffffu;vertices.push_back(encode(v));}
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
 for(int i=0;i<=16;++i){
    Mesh feet;
    walkingbody::stance(feet,(i-1)*2*PI/16,i?1.f:0.f);
    instance("feet"+std::to_string(i),feet);
 }
 constexpr int groove=16;
 for(int i=0;i<4;i++)for(int j=0;j<groove;j++){
    Mesh obj;
    people::draw(obj,{},0,18+i*7,4*PI*j/(5.88f*groove),people::Pose::Dance);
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
 constexpr int pedestrianIds[]={3,11,17,25,31};
 int pedestrianTris=0;
 for(int i=0;i<5;i++)for(int phase=0;phase<pedestrianFrames;phase++){
    Mesh obj;
    people::draw(obj,{},0,pedestrianIds[i],2*PI*phase/pedestrianFrames,people::Pose::Walk);
    out<<",\"walk"<<(i*pedestrianFrames+phase)<<"\":["<<vertices.size()<<','<<obj.v.size()<<']';
    for(auto v:obj.v){v.color&=0xffffffu;vertices.push_back(encode(v));}
    pedestrianTris+=obj.v.size()/3;
 }
 printf("%d pedestrian triangles\n",pedestrianTris);
 assert(pedestrianTris>0 && pedestrianTris<=200000);
 out<<"},\"count\":"<<vertices.size();writeService(out);out<<",\"paths\":{";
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
 for(int i=0;i<4*groove;i++)out<<",\"dance"<<i<<"\":[]";
 auto placement=[&](const char* key,V p,float a){
    out<<",\""<<key<<"\":["<<p.x<<','<<p.y<<','<<p.z<<','<<a<<']';
 };
 placement("stageA",geo::a38(evening::ship),geo::a38.angle);
 placement("stageB",geo::ruin(evening::garden),geo::ruin.angle);
 placement("chain",geo::chain({0,11.613f,0}),geo::chain.angle);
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
 circuit(-79,79,1.1f,[](float z,float d){return korzo::world({3.28f+d,.01f,z});});
 circuit(-92,92,.69f,[](float z,float d){return geo::bme({-267+d,9.04f,2150+z});});
 for(V block:{geo::northBlock,geo::southBlock})
    circuit(-68,68,.74f,[&](float z,float d){return geo::elte({-300+d,9.04f,block.z+z});});
 circuit(-72,72,.69f,[](float z,float d){return geo::corv({249+d,9.08f,1930+z});});
 circuit(-34,34,.71f,[](float x,float d){return geo::market({392+x,9.08f,1841+d});});
 out<<']';
 for(int i=0;i<=16;++i)out<<",\"feet"<<i<<"\":[]";
 for(int k=1;k<5*pedestrianFrames;k++)out<<",\"walk"<<k<<"\":[]";
 out<<"}}";out.close();
 writegz(dir+"city.gz",vertices.data(),vertices.size()*20);
 auto& streets=geo::data().streets;
 writegz(dir+"roads.gz",streets.data(),streets.size());
 auto foliage=canopyPixels();writegz(dir+"leaves.gz",foliage.data(),foliage.size());
}
