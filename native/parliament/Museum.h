#pragma once
#include <stdexcept>
#include "rooms/Stairs.h"
#include "transport/curvature.h"
#include "rooms/Dome.h"
#include "rooms/Chamber.h"
#include "rooms/Lounge.h"
#include "rooms/Seventeen.h"
#include "rooms/Ney.h"
#include "rooms/Gallery.h"
namespace scene::museum {
// Bake a scalar accessibility and luminous-window field on a 19 cm grid.
// The tone at a vertex includes both sides of thin hand-modelled ornaments.
void bake(Mesh& m){
    constexpr float density=5.25f;
    V lo{1e4,1e4,1e4},hi=-lo;
    for(auto& v:m.v){
        V p=v.p;assert(std::isfinite(length(p)));assert(std::abs(length(v.n)-1)<.012f);
        lo={std::min(lo.x,p.x),std::min(lo.y,p.y),std::min(lo.z,p.z)};
        hi={std::max(hi.x,p.x),std::max(hi.y,p.y),std::max(hi.z,p.z)};
    }
    lo=lo-V{1.15f,1.15f,1.15f};hi=hi+V{1.15f,1.15f,1.15f};
    V size=(hi-lo)*density;
    int w=int(size.x)+1,s=w*(int(size.y)+1),count=s*(int(size.z)+1);
    if(count<=0||count>25000000)throw std::runtime_error("Interior grid out of range");
    auto index=[&](V p){return int(p.x)+int(p.y)*w+int(p.z)*s;};
    std::vector<float> light(count),blur(count),occ(count),densityMap(count);
    for(size_t i=0;i<m.v.size();i+=3){
        const auto& src=m.v[i];
        V a=(src.p-lo)*density,b=(m.v[i+1].p-lo)*density,c=(m.v[i+2].p-lo)*density;
        float power=src.glow>=1.99f?1.4f:src.glow>1.39f?.84f:0;
        int n=std::max(1,(int)ceilf(1.08f*std::max(length(a-b),length(a-c))));
        for(int u=0;u<=n;++u){
           float t=u/float(n);V start=lerp(a,b,t),end=lerp(a,c,t);int ne=int(1.13f*length(end-start))+1;
           for(int v=0;v<=ne;v++){
              int j=index(lerp(start,end,v/float(ne)));
              light[j]=std::max(light[j],power);occ[j]=1.f;
           }
        }
    }
    // Diffuse the surface and lamp fields at two radii to avoid voxel seams.
    auto convolve=[&](std::vector<float>& field,int cycles){
       for(int j=0;j<cycles;j++)for(int off:{1,w,s}){
          for(int i=off;i<count-off;i++)blur[i]=field[i]*.50f+.25f*(field[i-off]+field[i+off]);
          std::swap(field,blur);
       }
    };
    convolve(occ,4);convolve(light,15);
    for(int i=0;i<count;i++)densityMap[i]=std::clamp(1.104f-.864f*occ[i]+.55f*sqrtf(light[i]),.48f,1.54f);
    auto sample=[&](V pt){
       int idx=index(pt);V f{pt.x-floorf(pt.x),pt.y-floorf(pt.y),pt.z-floorf(pt.z)};
       auto row=[&](int offset){return std::lerp(densityMap[idx+offset],densityMap[idx+offset+1],f.x);};
       return std::lerp(std::lerp(row(0),row(w),f.y),std::lerp(row(s),row(w+s),f.y),f.z);
    };
    for(auto& vert:m.v){
       V p=(vert.p-lo)*density-V{.5f,.5f,.5f},n=vert.n*1.22f;
       float a=sample(p),b=std::max(sample(p+n),sample(p-n));
       vert.color=(vert.color&0xffffffu)|(unsigned(std::clamp(lroundf((a*.29f+b*.71f)*162),1L,255L))<<24);
    }
}
template<class Put>void rooms(Put put){
    auto add=[&](int id,void (*fn)(Mesh&)){
        Mesh m;m.v.reserve(650000);fn(m);
        if(m.v.empty()||m.v.size()%3)throw std::runtime_error("Incomplete room");
        printf("interior %d  %zu triangles\n",id,m.v.size()/3);fflush(stdout);
        curvature(m,id);bake(m);put(id,m);
    };
    add(1,stairs::build);add(2,dome::build);add(3,chamber::build);
    add(4,lounge::build);
    add(5,seventeen::build);
    add(6,ney::build);
    add(7,gallery::build);
}
}
