#pragma once
#include "Geo.h"
#include "SouthBridges.h"
#include "Tramway.h"
namespace scene {
inline float wrap(float v,float len){return v-len*floorf(v/len);}
inline float sat(float a){return std::clamp(a,0.f,1.f);}
struct Vessel {int kind;V pos;float yaw;};
constexpr int boatCount=7;
inline Vessel vessel(int i,float t){
    constexpr float start[]={375,-870,64,-370,1037,-1288,646};
    constexpr float lane[]={-51,25,61,-52,62,-36,9};
    constexpr float speed[]={-5.4f,5.8f,8.1f,-7.f,4.7f,-5.f,9.f};
    float z=wrap(start[i]+speed[i]*t+1650,5100)-1650;
    float bias=lane[i]+4*sinf(z*.003f+i);
    V p=geo::mainRiver(z,bias);
    p.y=.045f*sinf(i*12+t*1.25f);
    V d=geo::mainRiver(z+17,bias)-geo::mainRiver(z-17,bias);
    return {int(i==2||i==3||i==6),p,(speed[i]<0?PI:0.f)+atan2f(d.x,d.z)};
}
inline rail::Pose streetcarPose(int i,float t){
    const auto& route=rail::network()[i<3?1:0];
    return route.pose(route.distance(t,i%3));
}
inline V streetcar(int i,float t){return streetcarPose(i,t).p;}
// The established film offsets are measured from the rear cab.
inline float tramAngle(int i,float t){return streetcarPose(i,t).yaw+(i<3?PI:0);}
inline rail::Pose closestCar(int line,V aim,float t){
    auto& r=rail::network()[line];
    rail::Pose best{};float dist=1e8f;
    for(int i=0;i<r.count;i++){
        auto a=r.pose(r.distance(t,i));float d=length(a.p-aim);
        if(d<dist){dist=d;best=a;}
    }
    return best;
}
struct Camera {
    V eye,aim;
    float fov;
    V forward()const{return norm(aim-eye);}
    V right()const{return norm(cross(forward(),{0,1,0}));}
    V up()const{return cross(right(),forward());}
};
constexpr const char* views[]={"Danube panorama","Parliament","Chain Bridge","Buda Castle","Tram 2","On the river","Castle Hill","Parliament at dusk",
    "Gellért Hill","Liberty Bridge","BME  ·  Műegyetem","ELTE  ·  Lágymányos",
    "Trams 4 and 6","Margaret Island","Fővám Square","Castle Funicular","Gellért Baths","Fisherman’s Bastion","A38 Hajó","Szimpla Kert",
    "A38  ·  Roof terrace","Cruise on the Danube","Citadella","Margaret Bridge  ·  4 & 6",
    "Little Princess","St Stephen’s Basilica","Corvinus University"};
constexpr int nViews=sizeof(views)/sizeof(views[0]);
inline Camera localShot(int i,float u,float t){
    const float s=std::clamp(u,0.f,1.f);
    auto glide=[s](V a,V b){return lerp(a,b,s);};
    switch(i) {
    case 0:return {glide({160,141,785},{77,104,654}),glide({-198,8,10},{-169,17,-37}),44-2*s};
    case 1:return {glide({-115,15,-702},{-82,24,-856}),glide({218,43,-827},{233,40,-845}),36-3*s};
    case 2:return {glide({-192,31,82},{-146,20,52}),glide({-70,20,0},{-69,20,0}),43};
    case 3:return {glide({39,22,398},{-59,45,238}),glide({-331,60,293},{-331,66,277}),41};
    case 4:{V p=streetcar(0,t);return {p+yawed({-18,5.7f,25},tramAngle(0,t)),p+yawed({-1,2,-2},tramAngle(0,t)),45};}
    case 5:{auto b=vessel(0,t);return {b.pos+yawed({-23,6.7f,-42},b.yaw),b.pos+yawed({3,5,2},b.yaw),42};}
    case 6:return {glide({-278,75,140},{-253,100,-75}),glide({18,19,-210},{21,24,-409}),48};
    case 7:return {glide({117,83,-1190},{26,49,-1055}),glide({163,22,-669},{163,26,-685}),46};
    case 8:return {glide({-392,166,1235},{-352,159,1202}),{5,32,194},34};
    case 9:return {glide({143,40,1912},{56,23,1867}),glide({-53,18,1725},{-69,20,1715}),44};
    case 10:return {glide({-17,42,2240},{-59,25,2160}),{-282,32,2150},41};
    case 11:return {glide({57,82,3010},{-95,55,3075}),{-330,28,3118},44};
    case 12:{V p=crossingTram(1,6,t);p.x=std::clamp(p.x,-169.f,169.f);
        return {p+V{-31,7,-37},p+V{2,2,0},44};}
    case 13:return {glide({142,74,-1399},{94,43,-1515}),{-5,9,-1715},43};
    case 14:return {glide({338,33,1740},{377,23,1767}),{392,24,1850},44};
    case 15:return {glide({-202,25,56},{-218,40,54}),{-264,38,51},51};
    case 16:return {glide({-103,32,1884},{-159,24,1863}),{-274,27,1818},42};
    case 18:return {glide({-96,20,2908},{-126,15,2860}),{-168,7.5f,2857},42};
    case 19:return {glide({1107,11,422},{1106,12.2f,415}),glide({1098,11,413},{1104,11.5f,402}),53};
    case 20:return {glide({-164,13.3f,2857},{-166,11.7f,2854}),{-168,11.5f,2843},55};
    case 21:{auto b=vessel(0,t);return {b.pos+yawed({0,5.94f,11},b.yaw),b.pos+yawed({9,6.35f,55},b.yaw),54};}
    case 22:return {glide({-99,139,1414},{-174,143,1338}),{-420,124,1296},32};
    case 23:{V p=crossingTram(0,4,t);p.x=std::clamp(p.x,-159.f,159.f);
        return {p+V{34,8,39},p+V{-3,2,0},42};}
    case 24:return {glide({195.07f,6.51f,408.6f},{194.36f,6.38f,410.3f}),{191,5.99f,410},40};
    case 26:return {glide({95,36,2018},{131,24,1912}),{256,24,1930},43};
    default:return {glide({569,67,-245},{592,60,-274}),{708,47,-266},50};
    case 17:return {glide({-101,72,-346},{-170,96,-425}),{-401,89,-409},33};
    }
}
inline Camera shot(int i,float u,float t){
    using namespace geo;
    auto c=localShot(i,u,t);
    auto at=[&](Placement p){return Camera{p(c.eye),p(c.aim),c.fov};};
    switch(i){
        case 0:return {lerp({635,180,885},{391,145,701},u),{-27,28,16},45};
        case 1:case 7:return at(parl);
        case 2:return at(chain);
        case 3:return at(royal);
        case 6:return {lerp({-222,95,205},{-238,112,28},u),{65,20,-509},50};
        case 8:return {gell(c.eye),{40,28,61},36};
        case 9:return at(liberty);
        case 10:return at(bme);
        case 11:return at(elte);
        case 12:{V p=closestCar(4,petofi.anchor,t).p;return {p+V{-8,9,-48},p+V{0,2,0},40};}
        case 13:return {lerp({125,109,-1411},{76,73,-1501},u),{34,18,-1870},46};
        case 14:return at(market);
        case 15:return at(cable);
        case 16:return at(hotel);
        case 17:return at(bastion);
        case 18:case 20:return at(a38);
        case 19:return at(ruin);
        case 22:return at(gell);
        case 23:{V p=closestCar(3,{9,9,-1746},t).p;return {p+V{38,10,50},p+V{0,2,0},37};}
        case 24:return {bronzeSite(c.eye),bronzeSite(c.aim),c.fov};
        case 25:return at(basil);
        case 26:return at(corv);
        default:return c;
    }
}
// Looking towards Buda favours the morning light, Pest the afternoon.
// Keep the user's time until they explicitly return to these presets.
constexpr float viewHour[]={
    18.70f,16.8f,16.1f,8.5f,16.8f,18.48f,17.2f,19.55f,16.4f,
    10.f,9.15f,10.30f,9.25f,14.7f,16.4f,9.8f,9.7f,8.45f,
    19.81f,21.f,21.f,17.9f,9.4f,17.02f,10.55f,16.8f,16.65f
};
static_assert(std::size(viewHour)==nViews);
struct Flight {
    float time=0, phase=0, hour=viewHour[0], rain=0, speed=1;
    bool tour=true, paused=false, storm=false, custom=false, cycle=false, localLight=true;
    int current=0;
    Camera manual={};
    bool keys[128]{};
    float bank=0,iris=0; bool matte=false,lockLens=false;float aspect=16.f/9;
    static constexpr float duration=9;
    Camera camera() const {
        Camera c=custom?manual:shot(current,phase/duration,time);
        if(!lockLens&&aspect<1.55f)c.fov=2*atanf(tanf(c.fov*PI/360)*1.55f/std::max(.72f,aspect))*180/PI;
        return c;
    }
    void useViewLight(){cycle=false;localLight=true;hour=viewHour[current];}
    void setHour(float h){cycle=false;localLight=false;hour=wrap(h,24.f);}
    void select(int i){
        current=(i+nViews)%nViews;phase=0;custom=false;tour=false;
        if(localLight&&!cycle)hour=viewHour[current];
    }
    void takeOver(){if(!custom)manual=shot(current,phase/duration,time);custom=true;tour=false;}
    void rotate(float x,float y,bool orbit){
        takeOver();
        V d=manual.forward();
        float yaw=atan2f(d.x,-d.z)+x;
        float pitch=std::clamp(asinf(std::clamp(d.y,-1.f,1.f))+y,-1.48f,1.48f);
        V f{sinf(yaw)*cosf(pitch),sinf(pitch),-cosf(yaw)*cosf(pitch)};
        float distance=length(manual.aim-manual.eye);
        if(orbit)manual.eye=manual.aim-f*distance;else manual.aim=manual.eye+f*distance;
        manual.eye.y=std::max(.8f,manual.eye.y);
    }
    void move(V delta){
        takeOver();
        V dest=manual.eye+delta;
        dest.x=std::clamp(dest.x,-2790.f,3520.f);
        dest.y=std::clamp(dest.y,.8f,1090.f);
        dest.z=std::clamp(dest.z,-3450.f,3970.f);
        manual.aim+=dest-manual.eye;
        manual.eye=dest;
    }
    void advance(float dt,bool fast=false){
        V shift{float(keys['d']-keys['a']),float(keys['e']-keys['q']),float(keys['w']-keys['s'])};
        if(dot(shift,shift)>0){
            Camera c=camera();
            move((c.forward()*shift.z+c.right()*shift.x+V{0,shift.y,0})*dt*(fast?143.f:34.f));
        }
        rain+=((storm?1.f:0.f)-rain)*(1-expf(-dt*1.6f));
        if(paused)return;
        time+=dt*speed;
        if(cycle)hour=wrap(hour+dt*speed*.34f,24);
        if(tour){
            phase+=dt;
            while(phase>=duration){
                current=(current+1)%nViews;phase-=duration;
                if(localLight&&!cycle)hour=viewHour[current];
            }
        }
    }
};
}
