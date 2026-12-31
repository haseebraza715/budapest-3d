#pragma once
#include "Flight.h"
#include "Trackbed.h"
#include "Geo.h"
#include "People.h"
#include "Ornament.h"
#include "Streets.h"
#include "Foliage.h"
#include "Island.h"
namespace scene {
namespace urban {
struct RNG {
    uint32_t state=413032;
    float operator()(){state=1664525*state+1013904223;return float(state>>8)*(1.f/16777216);}
    float f(float a,float b){return a+(b-a)*(*this)();}
    int i(int n){return int((*this)()*n);}
};
// The two embankments rise in steps. Coordinates are metres from the centre of the bridge.
inline void tree(Mesh& m,RNG& r,V p,float h,bool close){
    avenueTree(m,p,h,r.state,close);
    r();
}
inline void lamp(Mesh& m,V p,float height=5.2f){
    const C dark=0x273335;
    m.box(p+V{0,height*.5f,0},{.10f,height,.10f},dark);
    m.box(p+V{0,.53f,0},{.23f,1.06f,.23f},dark);
    V cap=p+V{0,height,0};
    m.cyl(cap,.18f,.31f,.59f,6,0xffd294,3.5f);
    m.cyl(cap+V{0,.59f,0},.38f,.04f,.25f,6,dark);
}
inline void baseMap(Mesh& m){
    using namespace geo;
    auto point=[](float x,float z){return V{x,height(x,z),z};};
    // Adaptive spacing keeps the quays sharp, with larger cells on distant hillsides.
    for(int s:{-1,1}){
        auto grid=[&](float z){
            std::vector<V> row;row.reserve(206);
            float z0=std::clamp(z,-5000.f,5000.f),x0=edge(s,z0,streets::wall(s,z0)-.45f);
            float end=s*10100.f;
            row.push_back({x0,9,z});
            for(float d=25;d<4200;d+=(d<466?15:(d<1340?24:48)))row.push_back(point(x0+s*d,z));
            for(int j=1;j<=42;++j)row.push_back(point(std::lerp(x0+s*4200,end,j/42.f),z));
            return row;
        };
        auto prev=grid(-10100);
        for(float z=-10000;z<=10100;z+=(fabsf(z)>3950?100:20)){
            auto next=grid(z);
            for(size_t j=1;j<next.size();j++){
                // Resolve the ramparts and foot of the stair in metres, rather
                // than draping the walk over the distant city elevation grid.
                V a=prev[j-1],b=prev[j],c=next[j],e=next[j-1];
                // Match the cut under the western tracks to the rolling grade.
                // Taper back onto the coarse mesh before each patch boundary.
                if(s<0 && z>=-1530 && z<=-740 && a.x> -1710 && b.x< -520){
                    static const auto corridor=[](){
                        std::vector<V> out;
                        const auto& line=rail::network()[2];
                        for(float k=line.span();k>=line.span()-955;k-=10){
                            V p=line.at(k);p.y=0;out.push_back(p);
                        }
                        out.insert(out.begin(),out[0]+(out[0]-out[1])*3.4f);
                        return out;
                    }();
                    // Skip the whole patch when even the 30 m blend band
                    // cannot touch it. The corridor is sampled every 10 m.
                    float lo=std::min({a.x,b.x,c.x,e.x})-37.f;
                    float hi=std::max({a.x,b.x,c.x,e.x})+37.f;
                    bool near=false;
                    for(V v:corridor){
                        if(v.x>=lo&&v.x<=hi&&v.z>=a.z-37&&v.z<=c.z+37){near=true;break;}
                    }
                    if(!near){m.quad(a,b,c,e,0x928e79,-16);continue;}
                    auto adjust=[&](float u,float t){
                        V p=lerp(lerp(a,b,u),lerp(e,c,u),t);
                        V f{p.x,0,p.z};
                        float distance2=31*31;
                        for(int k=1;k<int(corridor.size());k++){
                            V d=corridor[k]-corridor[k-1],r=f-corridor[k-1];
                            if(fabsf(r.x)>65||fabsf(r.z)>65)continue;
                            V h=r-d*std::clamp(dot(d,r)/dot(d,d),0.f,1.f);
                            distance2=std::min(distance2,dot(h,h));
                        }
                        float w=1-blend((sqrtf(distance2)-11.f)/19);
                        p.y=std::lerp(p.y,rail::westGrade(p)-.153f,w);
                        return p;
                    };
                    const int N=c.z-a.z>29.f?12:6;
                    for(int k=0;k<N;k++){
                        float t=k/float(N),h=(k+1)/float(N);
                        V A=adjust(0,t),D=adjust(0,h);
                        for(int i=1;i<=N;i++){
                            V B=adjust(i/float(N),t),F=adjust(i/float(N),h);
                            m.quad(A,B,F,D,0x928e79,-16);A=B;D=F;
                        }
                    }
                }else if(s<0 && z>=-620 && z<=-60 && a.x>-1000 && b.x<-355){
                    const int steps=12;
                    auto sample=[&](float u,float t){
                        V p=lerp(lerp(a,b,u),lerp(e,c,u),t);
                        V r=yawed(p-bastion.anchor,-bastion.angle);
                        float f=blend((189-fabsf(r.x))/48)*blend((161-fabsf(r.z))/43);
                        if(f>0)p.y=std::lerp(p.y,height(p.x,p.z),f);
                        return p;
                    };
                    for(int k=0;k<steps;k++){
                        float v=k/float(steps),V1=(k+1)/float(steps);
                        V A=sample(0,v),D=sample(0,V1);
                        for(int i=1;i<=steps;i++){
                            V B=sample(i/float(steps),v),C1=sample(i/float(steps),V1);
                            V p=yawed((A+C1)*.5f-bastion.anchor,-bastion.angle);
                            float rim=std::max(fabsf(p.z+4)-101.f,fabsf(p.x-49.f)-84.f);
                            if(rim<0 && (p.x>53||fabsf(p.z+4)>65)){
                                // Sample the same continuous moss field at shared vertices.
                                size_t first=m.v.size();
                                m.quad(A,B,C1,D,0x515d32,-6.f);
                                for(size_t i=first;i<m.v.size();i++){
                                    V q=m.v[i].p;
                                    int hue=int(5*sinf(q.z*.19f)+4*cosf(q.x*.23f)+3*cosf(.42f*q.z-q.x*.13f));
                                    m.v[i].color+=hue*0x10100;
                                }
                            }else m.quad(A,B,C1,D,0x928e79,-16);
                            A=B;D=C1;
                        }
                    }
                }else m.quad(a,b,c,e,0x928e79,-16);
            }
            prev.swap(next);
        }
    }
    RNG rng;
    for(int s:{-1,1}){
        auto at=[&](float z,float off,float y){return V{edge(s,z,off),y,z};};
        for(int j=-500;j<500;j++){
            float z=j*10;
            auto ribbon=[&](float u,float y,float t,float y2,C c,float g=0){
                m.quad(at(z,u,y),at(z+10,u,y),at(z+10,t,y2),at(z,t,y2),c,g);
            };
            ribbon(-.8f,-.3f,0,4.7f,0x9b8c77,streets::quayStone);
            if(streets::dressed(z)){
                ribbon(-.03f,4.48f,-.15f,4.7f,streets::capstone);
                ribbon(-.15f,4.7f,.78f,4.7f,streets::capstone);
            }else ribbon(0,4.7f,.78f,4.7f,0xcebea9);
            ribbon(.78f,4.7f,.78f,4.77f,0x8b8479);
            streets::quay(m,s,j);
            if(abs(j)<360&&j%3==0){
                if(fabsf(z)<100&&fabsf(z-s*(-54))<31)continue;
                if(fabsf(z-(s<0?1568:1371))<23||fabsf(z-(s<0?2368:2122))<26)continue;
                lamp(m,at(z,2,4.77f),5.21f);
            }
        }
        streets::quayFittings(m,s);
    }
    // Terraced gardens above the river, leaving both axial staircases clear.
    for(int j=0;j<485;j++){
        float across=rng.f(-236,224),out=rng.f(94,185);
        if((fabsf(across)<146&&out<140)||fabsf(across)<18||across< -166)continue;
        V p=royal({-385+out,0,285+across});
        auto slopePos=yawed(p-cable.anchor,-cable.angle);
        if(fabsf(slopePos.z)<23 && fabsf(slopePos.x)<65)continue;
        p.y=height(p.x,p.z)-2;
        if(p.x<shore(-1,p.z)-27)tree(m,rng,p,rng.f(6,14),false);
    }
    // Small avenues flank the stone steps of the Bastion.
    for(int j=0;j<185;++j){
        float east=rng.f(90,196),along=rng.f(-119,115);
        if(fabsf(along)<35&&east<145)continue;
        V g=bastion({-410+east,0,-410+along});
        g.y=height(g.x,g.z)-2;
        tree(m,rng,g,rng.f(9,17),false);
    }
    // Uneven lime and maple crowns beneath the Halászbástya terraces.
    // Plant in the local castle grid. The centre flight and landings stay open.
    RNG slopeTrees{75431};
    for(int j=0;j<356;j++){
        float x=slopeTrees.f(24,78),z=slopeTrees.f(-102,100);
        if((x<55&&fabsf(z)<34)||(fabsf(z)<15&&x<68))continue;
        if(fabsf(z)>92 && x>59)continue;
        V p=bastion({-345+x,0,-414+z});
        p.y=height(p.x,p.z);
        float h=slopeTrees.f(4.6f,10.7f);
        if(j%5==0||x<28){
            shrub(m,p-V{0,.81f,0},slopeTrees.f(1.45f,3.05f),slopeTrees.f(1.7f,3.f),slopeTrees.state+j);
        }else tree(m,slopeTrees,p-V{0,.8f,0},h+(fabsf(z)>70?2.45f:0),false);
    }
    // The northern drum and southern return sit on two planted shoulders.
    // Short, staggered thickets follow the foot of the masonry.
    for(float side:{-1.f,1.f}){
        for(int i=0;i<83;i++){
            float x=slopeTrees.f(-23.f,28.f), z=side*slopeTrees.f(side<0?86.f:71.f,98.f);
            if(x< -7&&side<0&&fabsf(z)<90.f)continue;
            V p=bastion({-345+x,0,-414+z});p.y=height(p.x,p.z)-.42f;
            if(i%9==1)avenueTree(m,p,slopeTrees.f(4.3f,9.8f),slopeTrees.state,false);
            else shrub(m,p,slopeTrees.f(1.3f,3.2f),slopeTrees.f(1.6f,3.6f),slopeTrees.state);
        }
        for(int i=0;i<70;i++){
            float x=slopeTrees.f(16.2f,33.f), z=side*slopeTrees.f(26.f,side<0?66.f:54.f);
            if(x<23.f&&z< -57.f)continue;
            V p=bastion({-345+x,0,-414+z});p.y=height(p.x,p.z)-.36f;
            if(i%13==0)avenueTree(m,p,slopeTrees.f(4.5f,8.5f),slopeTrees.state,false);
            else shrub(m,p,slopeTrees.f(1.45f,3.1f),slopeTrees.f(1.54f,3.42f),slopeTrees.state);
        }
    }
    const auto& banks=data().bank;
    for(int j=0;j<323;j++){
        auto a=banks[j],b=banks[j+1];
        if(a.ir<=a.il)continue;
        float z=j*10.f-5000;
        if(b.ir<=b.il)b.il=b.ir=(a.ir+a.il)*.5f;
        V p{a.il,5,z},q{a.ir,5,z},r{b.ir,5,z+10},t{b.il,5,z+10};
        m.quad(p,q,r,t,0x688549,z>=-3580?-16:-6);
        for(auto h:{std::pair{p,t},std::pair{q,r}})m.quad(h.first,h.second,h.second-V{0,5,0},h.first-V{0,5,0},0xb5a791);
    }
    // Close the valley beyond the mapped stretch.
    for(auto k:{-1,1}){
        for(int j=0;j<55;++j){
            float z=k*(5000+j*90.f),z1=z+k*90.f,l=shore(-1,z),r=shore(1,z);
            m.quad(point(l-30,z),point(r+30,z),point(r+30,z1),point(l-30,z1),0x627a49,-6);
        }
    }
}
// Four-metre occupancy grid for infill only. Keep the metre-resolution
// land use intact for the ground shader and for selecting park interiors.
struct Planting {
    enum {occupied=1, tram=2, foreground=4};
    std::vector<uint8_t> mask=std::vector<uint8_t>(2048*2048);
    static int col(float x){return std::clamp(int((x+3072)*.25f),0,2047);}
    static int row(float z){return std::clamp(int((z+3584)*.25f),0,2047);}
    int at(float x,float z)const{return mask[row(z)*2048+col(x)];}
    void mark(float x,float z,float w,float d,int flag=occupied){
        for(int i=row(z-d);i<=row(z+d);i++)
            for(int j=col(x-w);j<=col(x+w);j++)mask[i*2048+j]|=flag;
    }
    void building(const std::vector<V>& loop){
        if(loop.empty())return;
        float l=loop.front().x,r=l,a=loop.front().z,b=a;
        for(auto v:loop){
            l=std::min(l,v.x); r=std::max(r,v.x);
            a=std::min(a,v.z); b=std::max(b,v.z);
        }
        mark((l+r)*.5f,(a+b)*.5f,(r-l)*.5f+3,(b-a)*.5f+3);
    }
    Planting(){
        using namespace geo;
        // Sweep both tracks and the entire tram-to-camera sightline through bends.
        for(int q=-1690;q<=3230;q+=3){
            V p=quayPath(q,1),d=quayPath(q+7,1)-quayPath(q-7,1);
            V eye=p+yawed({-18,0,25},atan2f(d.x,d.z));
            mark(p.x,p.z,38,38,foreground);
            mark(p.x,p.z,11,11,tram);
            for(int i=1;i<=6;i++){
                V v=lerp(p,eye,i/6.f);
                mark(v.x,v.z,10,10,tram);
            }
        }
        // Exclude bespoke landmarks and their terraces, including Gellért relief.
        mark(-288,300,226,301); mark(-677,-352,195,205);
        mark(178,-901,117,186); mark(790,-203,115,96);
        mark(1493,228,64,69); mark(1120,1380,145,163);
        mark(949,1918,165,170); mark(1410,2845,152,258);
        mark(675,1670,129,112);
        for(float z=-500;z<=500;z+=30){
            V v=gell({-650,0,1340+z});
            V a=v+yawed({-431,0,0},gell.angle),b=v+yawed({431,0,0},gell.angle);
            for(int i=0;i<=29;i++){
                V q=lerp(a,b,i/29.f);
                mark(q.x,q.z,24,24);
            }
        }
        for(float x=-320;x<=320;x+=10){
            for(auto v:{chain({x,0,0}),elisabeth({x,0,1040}),liberty({x,0,1760}),
                        petofi({x,0,2770}),margit({x,0,-1650})})mark(v.x,v.z,26,26);
        }
    }
    static int land(float x,float z){
        int i=int(x+3072),j=int(z+3584);
        return i>=0 && i<8192 && j>=0 && j<8192 ? geo::data().streets[j*8192+i] : 0;
    }
    // These upright forms have crown radii under one quarter of their height.
    static constexpr unsigned poplars[]={9,22,30,44,66,70,89,93,96,128,161,198,205};
    void mapped(Mesh& m,RNG& r,float x,float z,float h){
        using namespace geo;
        bool close=at(x,z)&foreground;
        unsigned seed=r.state;
        if(at(x,z)&tram){
            // Where simplified tracks differ from the survey, move only
            // trunks within the clearance envelope. Keep narrow crowns.
            V v{x,9.24f,z},nearest{};
            float clearance=8;
            for(int q=-1690;q<=3230;q++){
                V p=quayPath(q,1);
                if(fabsf(p.z-z)>45)continue;
                V d=quayPath(q+7,1)-quayPath(q-7,1);
                V eye=p+yawed({-18,0,25},atan2f(d.x,d.z));
                for(auto a:{p,quayPath(q,-1),eye}){
                    float gap=length(v-a);
                    if(gap<clearance){clearance=gap;nearest=a;}
                }
            }
            if(clearance<4.8f){
                v=nearest+norm(v-nearest)*4.8f;
                x=v.x;z=v.z;
            }
            seed=poplars[seed%std::size(poplars)];
            h=std::min(h,10.f);
        }
        // The mapped trunk at the belvedere falls inside the retaining wall.
        // Move it 3 m onto the lower terrace (59 - 19.92), clear of the lamp.
        if(fabsf(x+212.70f)<.1f && fabsf(z-229.43f)<.1f){
            V shift=yawed({1.8f,0,-2.4f},PI*.5f+royal.angle);
            avenueTree(m,{x+shift.x,39.08f-.65f,z+shift.z},h,seed,close);
        }else{
            avenueTree(m,{x,height(x,z)-.65f,z},h,seed,close);
        }
        r();
        mark(x,z,5,5);
    }
    void fill(Mesh& m){
        using namespace geo;
        RNG r{97634};
        // On the narrow section north of Széchenyi tér the façades lie
        // 7–10 m from the rail centre. Use upright poplar forms between poles.
        for(unsigned j=0;j<std::size(poplars);j++){
            if(j==3 || j==8)continue;
            float q=-506.f+20*j;
            V p=quayPath(q,1),d=norm(quayPath(q+5,1)-quayPath(q-5,1));
            V v=p+V{d.z,0,-d.x}*(5.1f-.064f*j);
            avenueTree(m,{v.x,8.94f,v.z},r.f(7.9,9.4),poplars[j],true);
        }
        // Street trees face the train across the landward pavement.
        for(float q=-1500;q<3060;q+=r.f(11,16)){
            V p=quayPath(q,1),d=norm(quayPath(q+5,1)-quayPath(q-5,1));
            V v=p+V{d.z,0,-d.x}*r.f(12,16);
            if((at(v.x,v.z)&(occupied|tram)) || land(v.x,v.z)>2)continue;
            tree(m,r,{v.x,8.86f,v.z},r.f(8,13),true);
            mark(v.x,v.z,5,5);
        }
        for(int s:{-1,1})for(float z=-3490;z<3500;z+=r.f(12,21)){
            float x=edge(s,z,r.f(18.7f,21.f));
            if((at(x,z)&(occupied|tram))||land(x,z)>2)continue;
            tree(m,r,{x,8.75f,z},r.f(8,15),false);
            mark(x,z,5,5);
        }
        // Keep the island's paths and pools open. Mature stands alternate
        // with lighter lawns, with the highest detail just beyond the bridge.
        for(float z=-4490;z<-1812;z+=10){
            int j=int(z*.1f+500);
            auto a=data().bank[j],b=data().bank[j+1];
            float end=std::min(a.ir,b.ir)-5;
            for(float x=std::max(a.il,b.il)+5;x<end;x+=10){
                float u=x+r.f(-4,4),v=z+r.f(1,9);
                V stadium=yawed(V{u+8,0,v+2075},-.12f);
                if((fabsf(stadium.x)<47 && fabsf(stadium.z)<95) ||
                   (v>-1982 && fabsf(u-10.f)<13))continue;
                if(land(u,v)>2 || (v>-3580 && at(u,v)&occupied))continue;
                float grove=sinf(.031f*u+.023f*v)+cosf(.047f*v-.015f*u);
                if(r()>.65f+.24f*grove)continue;
                float h=r.f(10,20)+1.6f*grove;
                if(island::keepClear(u,v)){r();continue;}
                if(v>-2190)tree(m,r,{u,4.85f,v},h,v>-1880);
                else {distantTree(m,{u,4.85f,v},h,r.state);r();}
            }
        }
        // Jittered copses on mapped parkland. Beyond the raster, follow
        // elevated ridges on the wooded western skyline, leaving valleys clear.
        for(float z=-3540;z<3990;z+=17)for(float x=-3030;x<2850;x+=17){
            float u=x+r.f(-7,7),v=z+r.f(-7,7);
            if(land(u,v)!=2 || (at(u,v)&(occupied|tram)))continue;
            if(u>edge(-1,v,27) && u<edge(1,v,27))continue;
            float h=height(u,v);
            float grove=sinf(.043f*u+.018f*v)+cosf(.031f*v-.021f*u);
            if(r()>(h>26?.76f:.37f)+.22f*grove)continue;
            V base{u,h-(h>10?2.f:.35f),v};
            float size=r.f(9,18)+grove;
            if(at(u,v)&foreground)tree(m,r,base,std::min(13.f,size),true);
            else {distantTree(m,base,size,r.state);r();}
        }
        for(float z=-4360;z<3110;z+=58)for(float x=-6110;x<-3100;x+=58){
            float u=x+r.f(-18,18),v=z+r.f(-18,18);
            float y=height(u,v);
            if(y<87 || r()>.59f)continue;
            for(int j=0;j<3;j++){
                float a=u+r.f(-13,13),b=v+r.f(-13,13);
                float h=r.f(16,25);
                distantTree(m,{a,height(a,b)-3,b},h,r.state);r();
            }
        }
    }
};
// Roof rings, including every retained interior courtyard, share the OSM wall lines.
inline void blocks(Mesh& m){
    using namespace geo;
    Reader src=data().blob;
    auto n=src.get<uint32_t>();
    int ornaments=0;
    Planting planting;
    // Limewashed cream, yellow ochre, muted rose and mineral green plaster.
    constexpr C stucco[]={0xead6b6,0xe6b879,0xf2e4c9,0xc78e68,0xcabda8,0xc7c9b4,
        0xe1c9a0,0xd49d80,0xf0d49b,0xe6c18a,0xd7b6a1,0xb7b6aa,0xe5dacc,
        0xcfa264,0xf3dcae,0xeed8bc,0xb6c0bf,0xcdad86,0xd6c7b5};
    constexpr C slate[]={0x713f37,0x99543d,0x875044,0xad583a,0x66433b,0x7f4839,
        0x643b33,0x504f55,0x625a56,0x5b6265,0x95553f,0x824733,0x644941};
    for(unsigned i=0;i<n;++i){
        auto id=src.get<uint32_t>(),kind=src.get<uint32_t>();
        float h=src.get<float>(),slopeH=src.get<float>(),x=src.get<float>(),z=src.get<float>();
        auto nr=src.get<uint32_t>(),np=src.get<uint32_t>(),nf=src.get<uint32_t>();
        if(nr>5000||np>5000||nf>60000)throw std::runtime_error("Invalid building record");
        std::vector<unsigned> ends(nr);
        for(auto& e:ends)e=src.get<uint16_t>();
        float y=height(x,z),top=y+h;
        float setback=std::min(fabsf(x-shore(-1,z)),fabsf(x-shore(1,z)));
        std::vector<V> loop(np),roof(np);
        for(auto& q:loop)q={src.get<float>(),top,src.get<float>()};
        planting.building(loop);
        if(id==1235815446u){src.off+=nf*2;continue;} // the monastery, modelled in CaveChurch.h
        C wall=stucco[id%std::size(stucco)],tile=slopeH>0?slate[(id/std::size(stucco))%std::size(slate)]:0x807d78;
        if(kind==10)wall=0xabb9c1;
        if(kind==9)wall=(id&1)?0xc59875:0xd3bca1;
        // Every house ages differently: some walls and roofs lighter, some sootier.
        auto aged=[](C c,float t){
            auto ch=[&](int s){return C(std::clamp(((c>>s)&255)*t,0.f,255.f))<<s;};
            return ch(16)|ch(8)|ch(0);
        };
        wall=aged(wall,.80f+.24f*((id*2654435761u>>22)&255)/255.f);
        tile=aged(tile,.78f+.36f*((id*2246822519u>>21)&255)/255.f);
        bool close=setback<465&&fabsf(z-200)<3070;
        // A quarter step in the wall tag marks a mapped house for the window shader.
        float wallTag=-float(kind)-.25f;
        // The front is the longest outer wall that faces a road, else the longest wall.
        unsigned front=~0u;
        {
            unsigned end=std::min(ends.empty()?0u:ends[0],np);
            float area=0,best=0;
            for(unsigned j=0;j<end;j++){
                auto p=loop[j],q=loop[(j+1)%end];area+=(p.x-x)*(q.z-z)-(q.x-x)*(p.z-z);
            }
            for(unsigned j=0;j<end;j++){
                V p=loop[j],q=loop[(j+1)%end];
                float w=length(q-p);
                if(w<4.5f)continue;
                V mid=lerp(p,q,.5f),out=norm(V{-(q-p).z,0,(q-p).x})*(area>0?1.f:-1.f);
                float score=w;
                for(float reach:{3.f,7.f,12.f}){
                    int land=Planting::land(mid.x+out.x*reach,mid.z+out.z*reach);
                    if(land>=3&&land<=5){score+=1000;break;}
                }
                if(score>best){best=score;front=j;}
            }
        }
        unsigned a=0;
        for(unsigned end:ends){
            if(end<=a||end>np)throw std::runtime_error("Invalid ring");
            float area=0;
            for(unsigned j=a;j<end;j++){
                auto p=loop[j],q=loop[j+1==end?a:j+1];area+=(p.x-x)*(q.z-z)-(q.x-x)*(p.z-z);
            }
            auto normal=[=](V v){return norm(V{-v.z,0,v.x})*((area>0)==(a==0)?1.f:-1.f);};
            for(unsigned j=a;j<end;j++){
                V p=loop[j],q=loop[j+1==end?a:j+1],last=loop[j==a?end-1:j-1];
                float w=length(q-p);
                V N=normal(q-p),B=normal(p-last);
                V inward=norm(N+B)*std::min({slopeH*1.12f,.47f*w,.47f*length(last-p)});
                roof[j]=p+inward+V{0,slopeH,0};
                float floor=std::max(.16f,std::min(y-1.12f,height(p.x,p.z)-1));
                float floor2=std::max(.16f,std::min(y-1.12f,height(q.x,q.z)-1));
                size_t first=m.v.size();
                m.quad({p.x,floor,p.z},{q.x,floor2,q.z},q,p,wall,wallTag);
                if(j==front){
                    V mid=lerp(p,q,.5f);
                    float ground=height(mid.x,mid.z);
                    if(ground<9.6f && m.v.size()==first+6){
                        // The tag runs across the front wall, so the shader can centre a door.
                        for(size_t k:{1,2,4})m.v[first+k].glow=wallTag+.5f;
                    }else{
                        // Hill streets have no flat shop floor. Set a stone frame and a wooden door.
                        V along=norm(q-p),foot{mid.x,std::min(ground,top-3.4f),mid.z};
                        auto panel=[&](float half,float high,float out,C col){
                            V o=foot+N*out,side=along*half,up{0,high,0};
                            m.quad(o-side,o+side,o+side+up,o-side+up,col);
                        };
                        panel(1.08f,3.25f,.05f,0xd2c7b6);
                        panel(.82f,2.95f,.09f,0x9f6946);
                    }
                }
                if(w>4.5f&&close&&a==0){
                    if(w>13 && h>11 && slopeH>0 && kind<=3 && setback<275 && ((x>shore(1,z)?N.x:-N.x)>.25f || ((id+j)%4==0))){
                        ornament(m,p,q,-N,y,id+107*j,kind);
                        ++ornaments;
                    }
                    V f=N*(-.41f),lo{0,.49f,0};
                    m.quad(p,q,q+f,p+f,0xe2d3bb);
                    m.quad(p+f,q+f,q+f-lo,p+f-lo,0xc3b197);
                    if(h>11&&w>11&&setback<240){
                        V ledge{0,8.55f-top+y,0};
                        m.quad(p+ledge,q+ledge,q+ledge+f,p+ledge+f,0xd2c7b6);
                        m.quad(p+ledge+f,q+ledge+f,q+ledge+f-lo*.55f,p+ledge+f-lo*.55f,0xc3b5a3);
                        if(slopeH>1.6f){
                            V chimney=lerp(p,q,.34f)+N*1.47f+V{0,slopeH*.65f,0};
                            m.box(chimney,{.9f,slopeH+1.7f,.85f},0xa48270);
                            m.box(chimney+V{0,slopeH*.5f+.9f,0},{1.05f,.27f,1},0xb8a393);
                        }
                    }
                }
            }
            if(slopeH>0)for(unsigned j=a;j<end;j++){
                unsigned k=j+1==end?a:j+1;
                m.quad(loop[j],loop[k],roof[k],roof[j],tile,-4);
                // Recessed attic lights follow the actual roof pitch. Vary the
                // group pattern per parcel, retaining the courtyard openings.
                float front=length(loop[k]-loop[j]);
                if(a==0&&front>13.f&&setback<820.f&&slopeH>2.8f&&((id+17*j)%5<3)){
                    unsigned count=std::min(5u,unsigned(front/7.f));
                    V axis=norm(loop[k]-loop[j]);
                    for(unsigned h=0;h<count;h++){
                        float u=(h+.52f)/count;
                        V foot=lerp(loop[j],loop[k],u),ridge=lerp(roof[j],roof[k],u);
                        V pitch=norm(ridge-foot),out=norm(cross(axis,pitch));
                        if(out.y<0)out=-out;
                        if(out.y<.14f || length(ridge-foot)<3.f)continue;
                        V o=lerp(foot,ridge,.54f)+out*.17f;
                        auto panel=[&](V c,float w,float h,C color){
                            V a=axis*w,b=pitch*h;
                            m.quad(c-a-b,c+a-b,c+a+b,c-a+b,color);
                        };
                        panel(o,.642f,.867f,0x534b45);
                        panel(o+out*.032f,.534f,.762f,0x728087);
                        panel(o+out*.049f,.031f,.779f,0x474641);
                        panel(o+pitch*.84f+out*.053f,.654f,.061f,0xb5a99b);
                    }
                }
            }
            a=end;
        }
        for(unsigned j=0;j<nf;j+=3){
            auto p=src.get<uint16_t>(),q=src.get<uint16_t>(),r=src.get<uint16_t>();
            m.tri(roof.at(p),roof.at(q),roof.at(r),tile,slopeH>0?-4:0);
        }
    }
    RNG rng{7814};
    auto trees=src.get<uint32_t>();
    for(unsigned i=0;i<trees;++i){
        float x=src.get<float>(),z=src.get<float>(),h=src.get<float>();
        planting.mapped(m,rng,x,z,h);
    }
    planting.fill(m);
    auto segments=src.get<uint32_t>();
    streets::network(m,src,segments);
    std::fprintf(stderr,"%u mapped buildings, %i detailed wall sections, %u road segments imported, %u mapped trees\n",n,ornaments,segments,trees);
    if(src.off!=src.bytes.size())throw std::runtime_error("Map length mismatch");
}
inline void tracks(Mesh& m){
    rail::tracks(m);
}
inline void platforms(Mesh& m){
    using namespace geo;
    for(int id=0;id<4;id++){
        const auto& lane=rail::network()[0];
        float q=lane.dist[lane.stops[std::array<int,4>{2,3,5,6}[id]]];
        V pos=lane.at(q);
#ifdef DUNA_VIGADO
        if(id==2)continue;
#endif
        auto d=norm(lane.at(q+10)-lane.at(q-10));
        float yaw=atan2f(d.x,d.z);
        Mesh platform;
        constexpr C grey=0x4a5151,cream=0xcfc5ae,rail=0x24413d;
        platform.box({-3.89f,-.057f,0},{4.22f,.376f,39},0x928d83);
        for(int j=-15;j<=15;++j){
            float z=j*1.24f;
            platform.box({-2.2f,.145f,z},{.31f,.036f,1.214f},0xd9b967);
            platform.box({-3.89f,.132f,z},{4.21f,.024f,.032f},0x746d61);
            if(j%2==0)platform.box({-5.86f,.66f,z},{.061f,1.11f,.074f},rail);
        }
        for(float h:{.43f,.78f,1.21f})platform.box({-5.86f,h,0},{.063f,.067f,38},rail);
        for(int j=-3;j<=3;j++){
            platform.box({-5.43f,1.53f,1.95f*j},{.112f,2.79f,.112f},grey);
            if(j<3)platform.box({-5.43f,1.63f,1.95f*j+.97f},{.052f,2.23f,1.82f},0x445661,.057f);
        }
        platform.box({-4.31f,3.01f,0},{2.87f,.14f,12.52f},0x424943);
        platform.box({-4.31f,2.87f,0},{.32f,.069f,10.92f},0xffdea7,.66f);
        platform.box({-4.73f,.685f,0},{.51f,.11f,6.8f},0x9a6239);
        for(int j=-2;j<=2;j++)platform.box({-4.73f,.46f,1.38f*j},{.18f,.59f,.14f},grey);
        for(int j=0;j<6;++j)
            people::draw(platform,{-3.04f-.4f*(j%3),.161f,-10.1f+j*3.98f},1.39f+.14f*j,17*id+j,.56f*j,people::Pose::Rest);
        for(int j=-1;j<=1;j++)people::draw(platform,{-4.44f,.14f,j*2.07f},1.61f,j+id+20,0,people::Pose::Seat);
        platform.box({-3.33f,1.99f,13},{.096f,3.84f,.096f},0xe0ab2c);
        platform.box({-3.33f,3.64f,13},{.81f,.84f,.14f},0xe4b624);
        trams::display(platform,{-3.33f,3.64f,13.08f},{0,0,1},U"2",.53f,.68f,cream,.5f);
        trams::display(platform,{-2.85f,2.93f,0},{1,0,0},std::array<const char32_t*,4>{U"KOSSUTH LAJOS TÉR",U"SZÉCHENYI ISTVÁN TÉR",U"VIGADÓ TÉR",U"MÁRCIUS 15 TÉR"}[id],6.9f,.46f,cream,.46f);
        m.append(platform,pos,yaw);
    }
#ifdef DUNA_GLYPHS
    signs::streetPlates(m);
#endif
    for(int k=-510;k< -260;k+=6){
        V p=quayPath(float(k),-1),q=quayPath(float(k+6),-1);
        V d=norm(q-p),n{-d.z,0,d.x};
        for(float h:{.21f,.78f})m.beam(p+n*3.65f+V{0,h,0},q+n*3.65f+V{0,h,0},.06f,0x344b42);
        for(int j=0;j<3;j++){
            V a=lerp(p,q,j/3.f)+n*3.65f;
            m.beam(a-V{0,.22f,0},a+V{0,.85f,0},.075f,0x2d453c);
        }
    }
}
} // urban
} // scene
