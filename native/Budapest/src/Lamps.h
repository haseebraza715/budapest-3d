#pragma once
#include <map>
#include "Scene.h"
namespace scene {
// Where every street lamp stands, found in the finished city. The rules and
// the order match pack/export.cpp, so the browser and the app light one map.
using LampHead=std::array<int,3>;
inline std::vector<LampHead> lampHeads(const Mesh& city){
    std::map<std::array<int,2>,V> heads; // one entry per street lamp, 2 m cells
    auto put=[&](V p){heads.try_emplace({int(floor(p.x/2)),int(floor(p.z/2))},p);};
    auto scan=[&](const Mesh& m){
        for(size_t i=0;i+2<m.v.size();i+=3){
            const Vertex* v=&m.v[i];
            if(v->glow>=2.f&&v->glow<4.2f&&((v->color>>16)&255)>225&&(v->color&255)>90)
                put((v[0].p+v[1].p+v[2].p)/3);
        }
    };
    scan(city);
    // The app draws the funicular track with the moving scene.
    Mesh track;geo::cable.add(track,funicularPart(true));scan(track);
    // Light for the inner streets: one light every 32 m, at the kerb of a mapped road (class 4 or 5).
    const auto& streets=geo::data().streets;
    auto roadAt=[&](int x,int z){
        int i=x+3072,j=z+3584;
        if(i<0||j<0||i>=8192||j>=8192)return false;
        int c=streets[size_t(j)*8192+i];return c==4||c==5;
    };
    for(int gz=-3200;gz<4400;gz+=32)for(int gx=-2900;gx<4900;gx+=32){
        bool placed=false;
        for(int r=0;r<16&&!placed;r+=2)for(int k=0;k<8&&!placed;k++){
            int x=gx+int(r*cosf(k*PI/4)),z=gz+int(r*sinf(k*PI/4));
            if(roadAt(x,z)&&(!roadAt(x+4,z)||!roadAt(x-4,z)||!roadAt(x,z+4)||!roadAt(x,z-4))){
                put({float(x),geo::height(x,z)+6,float(z)});placed=true;
            }
        }
    }
    std::vector<LampHead> out;out.reserve(heads.size());
    for(auto& [cell,q]:heads)out.push_back({int(roundf(q.x)),int(roundf(q.y)),int(roundf(q.z))});
    return out;
}
// Lamp light map: 2 m a pixel. Red = brightness on the ground, green = lamp height.
constexpr int lampSide=4096;
inline std::vector<uint8_t> lampLight(const std::vector<LampHead>& lamps){
    std::vector<uint8_t> map(size_t(lampSide)*lampSide*2);
    for(auto [wx,wy,wz]:lamps){
        double cx=(wx+3072)/2.,cz=(wz+3584)/2.;
        int top=std::clamp(wy,1,255),x0=int(floor(cx)),z0=int(floor(cz));
        for(int z=std::max(0,z0-9);z<=std::min(lampSide-1,z0+9);z++)for(int x=std::max(0,x0-9);x<=std::min(lampSide-1,x0+9);x++){
            double d=2*std::hypot(x+.5-cx,z+.5-cz);
            auto* px=&map[2*(size_t(z)*lampSide+x)];
            px[0]=uint8_t(std::min(255.,px[0]+230*exp(-d*d/52)*std::max(0.,1-d/18)));
            px[1]=uint8_t(std::max<int>(px[1],top));
        }
    }
    return map;
}
}
