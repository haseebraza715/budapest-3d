#pragma once
#include "City.h"
#include "Elisabeth.h"
#include "Promenade.h"
#include "Skyline.h"
#include "CourtShade.h"
#include "Bridge.h"
#include "Castle.h"
#include "Parliament.h"
#include "Tram.h"
#include "Boats.h"
#include "Traffic.h"
#include "SouthBridges.h"
#include "BridgeTraffic.h"
#include "Bronze.h"
#include "Gellert.h"
#include "Universities.h"
#include "Nightlife.h"
#include "QuayGarden.h"
#include "Orchard.h"
#include "Riverside.h"
#include "QuayLife.h"
#include "Squares.h"
#include "Forecourt.h"
#include "CityLife.h"
namespace scene {
template<class Fn>inline void remap(Mesh& m,size_t start,Fn fn){
    for(size_t i=start;i<m.v.size();i+=3){
        auto& a=m.v[i];auto& b=m.v[i+1];auto& c=m.v[i+2];
        if(a.glow< -19.5f || (a.color>>24)==32){
            // Preserve smooth foliage and character normals through the local transform.
            for(auto* v:{&a,&b,&c}){
                V q=fn(v->p);
                v->n=norm(fn(v->p+v->n)-q);
                v->p=q;
            }
            continue;
        }
        a.p=fn(a.p);b.p=fn(b.p);c.p=fn(c.p);
        auto n=cross(b.p-a.p,c.p-a.p);
        if(dot(n,n)>1e-12f)a.n=b.n=c.n=norm(n);
    }
}
template<class Fn>inline void placed(Mesh& m,geo::Placement t,Fn builder){
    Mesh local;builder(local);t.add(m,local);
}
inline void buildCity(Mesh& m){
    using namespace geo;
    // The full city has just under 20 million corners before indexing.
    m.v.reserve(20000000);
    urban::baseMap(m);urban::blocks(m);urban::tracks(m);urban::platforms(m);
    Mesh local;
    buildCastle(local);
    m.append(local,royal.anchor+V{0,59,0},PI*.5f+royal.angle);
    local.v.clear();buildParliament(local);
    m.append(local,parl.anchor+V{0,10.15f,0},-PI*.5f+parl.angle);
    placed(m,chain,buildBridge);
    placed(m,elisabeth,buildElisabeth);
    size_t mark=m.v.size();
    buildCrossings(m);
    remap(m,mark,[](V v){return geo::crossing(v.z<0?0:v.z>2100?1:2,v);});
    placed(m,gell,buildGellert);
    placed(m,hotel,buildHotel);
    mark=m.v.size();
    campus::Grounds{m}.place();
    remap(m,mark,[](V p){return p.x>0?geo::corv(p):p.z<2650?geo::bme(p):geo::elte(p);});
    auto campusBuilding=[&](Placement place,auto build,float a,V center){
        local.v.clear();campus::Detail d{local};build(d);
        m.append(local,place(center),a+place.angle);
    };
    campusBuilding(bme,[](auto& d){d.bme();},PI/2,{-271,9,2150});
    campusBuilding(elte,[](auto& d){d.science(true);},PI/2,northBlock);
    campusBuilding(elte,[](auto& d){d.science(false);},PI/2,southBlock);
    campusBuilding(corv,[](auto& d){d.corvinus();},-PI/2,{256,9,1930});
    campusBuilding(market,[](auto& d){d.market();},PI,{392,9,1850});
    placed(m,a38,[](Mesh& obj){evening::Studio{obj}.a38();});
    placed(m,ruin,[](Mesh& obj){evening::Studio{obj}.kert();});
    mark=m.v.size();
    buildSkyline(m);
    remap(m,mark,[](V p){return p.x>0?geo::basil(p):geo::bastion(p);});shadeCourt(m,mark);
    mark=m.v.size();
    hillGardens(m);
    remap(m,mark,cable);
    placed(m,bazaarPlot,hilltop::bazaar);
    mark=m.v.size();
    promenade(m);
    remap(m,mark,walk);
    quayGardens(m);
    castleOrchard(m);riverfrontDetails(m);quayLife(m);
    civicGrounds(m);
    squares(m);
    citylife::parked(m);
}
inline void liveCity(Mesh& m,float t,const Camera* cam=nullptr,float aspect=16.f/9){
    using namespace geo;
    m.v.clear();riverwalk::headlamps().clear();
    // Test whole actors before building geometry. Mirror their centres across
    // the water for the second camera. Keep nearby and low-sun shadow casters.
    const V eye=cam?cam->eye:V{},forward=cam?cam->forward():V{};
    const V right=cam?cam->right():V{},up=cam?cam->up():V{};
    const float h=cam?tanf(cam->fov*PI/360):1, w=aspect*h;
    const float rw=sqrtf(1+w*w),rh=sqrtf(1+h*h);
    auto visible=[&](V p,float radius,float shadow=32.f){
        if(!cam)return true;
        float r=radius+shadow;
        V delta=p-eye;
        if(dot(delta,delta)<=r*r)return true;
        auto inside=[&](V d){
            float z=dot(d,forward);
            return z>=-r && fabsf(dot(d,right))<=z*w+r*rw && fabsf(dot(d,up))<=z*h+r*rh;
        };
        return inside(delta)||inside(V{p.x,-p.y,p.z}-eye);
    };
    // Vehicle directions are part of the service, not inferred from yaw:
    // a northbound tram can face west or south on the Parliament detour.
    static const Mesh sets[]={
        trams::ganz(U"2",U"KÖZVÁGÓHÍD",5.7f),trams::ganz(U"2",U"JÁSZAI MARI TÉR",5.7f),
        crossings::train(4,false,true),crossings::train(4,false,false),
        crossings::train(6,false,false),crossings::train(6,false,true)
    };
    static const Mesh distantSet[]={rail::atDistance(sets[0]),rail::atDistance(sets[2])};
    for(const auto& r:rail::network())for(int j=0;j<r.count;j++){
        float along=r.distance(t,j);
        auto a=r.pose(along);
        if(cam && (length(a.p-eye)>1550||!visible(a.p,32,14)))continue;
        const bool combino=r.number!=2;
        float delta=combino?10:6;
        float turn=r.pose(along+delta).yaw-r.pose(along-delta).yaw;
        float bend=std::clamp(atan2f(sinf(turn),cosf(turn))/(2*delta),-.05f,.05f);
        float yaw=a.yaw-(combino?PI*.5f:0.f);
        const bool far=cam && length(a.p-eye)*h>148;
        const auto& car=far?distantSet[combino?1:0]:sets[r.line];
        float slope=combino?(r.at(along+17).y-r.at(along-17).y)/34.f:0;
        if(fabsf(bend)<.00032f&&fabsf(slope)<.0004f){m.append(car,a.p,yaw);continue;}
        for(auto& part:car.v){
            float z=combino?part.p.x:part.p.z;
            float pivot=combino?std::clamp(floorf(fabsf(z)/8.9225f),0.f,2.f)*8.9225f+4.46125f:
                        fabsf(z)<4.2f?0.f:8.4f;
            pivot=copysignf(pivot,z);
            float theta=pivot*bend;
            float sag=bend*pivot*(z-pivot*.5f);
            V offset=combino?V{0,0,-sag}:V{sag,0,0};
            offset.y=slope*z;
            m.v.push_back({a.p+yawed(part.p+offset,yaw),part.color,yawed(part.n,yaw+theta),part.glow});
        }
    }
    auto rigid=[&](Placement tr,auto draw){
        auto start=m.v.size();draw();
        for(size_t i=start;i<m.v.size();++i){auto& a=m.v[i];a.p=tr(a.p);a.n=yawed(a.n,tr.angle);}
    };
    if(visible(cable({-260,36,51}),58,60))rigid(cable,[&]{addFunicular(m,t);});
    for(int i=0;i<boatCount;i++){
        Vessel b=vessel(i,t);
        if(visible(b.pos,28,84))addBoat(m,b.kind,b.pos,b.yaw);
    }
    if(visible(chain({0,12,0}),255,50))rigid(chain,[&]{addTraffic(m,t);});
    if(visible(elisabeth({0,13,1040}),420,50))bridgetraffic::draw(m,t,visible);
    // The independent line 47 shuttle crosses Liberty Bridge only.
    static const Mesh libertyCars[]={crossings::train(47,true,true),crossings::train(47,true)};
    for(int i=0;i<2;i++){
        V p=liberty(crossingTram(2,i?6:4,t));
        if(visible(p,25))m.append(libertyCars[i],p,liberty.angle+(i?PI:0));
    }
    auto crowd=[&](Placement site,V stage,int seed){
        if(visible(site(stage+V{0,3,7}),12,60))
            rigid(site,[&]{evening::Studio{m}.dance(stage,t,seed);});
    };
    crowd(a38,evening::ship,18);
    crowd(ruin,evening::garden,41);
    island::live(m,t,eye,visible);
    auto mark=m.v.size();
    strollers(m,t,[&](V p,float radius){return !cam||visible(walk(p),radius);});
    remap(m,mark,walk);
    quayTraffic(m,t,visible);
    if(cam)citylife::draw(m,t,eye,visible);
    for(int j=0;j<27;j++){
        float a=t*.054f+j*.165f,rad=67+j%5*11;
        V p={rad*cosf(a)-52,54+sinf(12*j+t*.38f)*7+j%8,-313+rad*sinf(a)};
        V wing=V{cosf(a),0,sinf(a)},tip=V{-sinf(a),0,cosf(a)};
        for(int k:{-1,1})m.tri(p+tip*.21f,p-tip*.2f,p+wing*(k*.67f)+V{0,sinf(6*t+j)*.37f,0},0x463b36);
    }
}
}
