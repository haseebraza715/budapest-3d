#pragma once
#include "Geo.h"
#include "Foliage.h"

namespace scene {
inline void castleOrchard(Mesh& m) {
    // On the steep south face the map grid cuts across the rounded grade.
    // Intersect the actual ground triangles so the roots meet the visible bank.
    std::vector<size_t> slope;
    for(size_t i=0;i<m.v.size();i+=3){
        const auto& v=m.v[i];
        if(v.glow==-16 && v.p.x>-355 && v.p.x<100 && v.p.z>325 && v.p.z<755)
            slope.push_back(i);
    }
    auto ground=[&](V p){
        for(size_t i:slope){
            V a=m.v[i].p,b=m.v[i+1].p-a,c=m.v[i+2].p-a,d=p-a;
            float det=b.x*c.z-b.z*c.x;
            if(fabsf(det)<.001f)continue;
            float u=(d.x*c.z-d.z*c.x)/det,v=(b.x*d.z-b.z*d.x)/det;
            if(u>=0 && v>=0 && u+v<=1)return a.y+u*b.y+v*c.y;
        }
        return geo::height(p.x,p.z);
    };
    uint32_t seed=43173;
    auto rand01=[&](){seed=1664525u*seed+1013904223u;return float(seed>>8)/16777216.f;};
    auto plant=[&](float across,float down,float size,bool low){
        // Leave the two mapped structures and the approach from Tabán open.
        if((across>-46 && across<0 && down>212 && down<253) ||
           (across>-12 && across<10 && down>216 && down<238))return;
        V p=geo::royal(geo::royal.origin+V{across,0,down});
        V arcade=yawed(p-geo::bazaarPlot.anchor,-geo::bazaarPlot.angle);
        if(fabsf(arcade.x)<19 && fabsf(arcade.z)<130)return;
        auto land=geo::data().streets[int(p.z+3584)*8192+int(p.x+3072)];
        if(land>=3 || (down>277 && land!=2))return;
        p.y=ground(p)-.46f;
        float h=std::min(size,64.f-p.y);
        if(h<=.35f)return;
        if(low || h<4.5f){
            float radius=2.1f+rand01()*1.5f;
            shrub(m,p,radius,h*.31f,seed);
        }else if(down>186 && down<270 && across>-42 && across<88){
            // Low growth only around the south walls and round bastion.
            shrub(m,p,2.4f,2.1f,seed);
        }else avenueTree(m,p,h,seed,false);
    };

    // Stagger the crowns along curved terraces, graduating from low clipped
    // planting below the parapet to mature trees around the lower rondella.
    for(int row=0;row<15;++row){
        for(int col=0;col<43;++col){
            float x=-106+5.1f*col+2.55f*(row%2)+4.4f*(rand01()-.5f)+1.65f*sinf(.66f*row+.17f*col);
            float z=181+5.5f*row+3.1f*sinf(x*.057f+row*.21f)+4.45f*(rand01()-.5f);
            float grove=.5f+.25f*(sinf(x*.124f+z*.095f)+cosf(x*.071f-z*.166f));
            if(fabsf(x)>52 && rand01()>.54f+grove*.55f)continue;
            float h=8.9f+8.2f*grove+6.4f*rand01();
            plant(x,z,h,false);
            float dx=2.55f+1.4f*(rand01()-.5f);
            plant(x+dx,z+1.9f,h*.7f,true);
        }
    }
    // More widely separated groups between the winding paths at the foot.
    for(int j=0;j<41;++j){
        float x=-69+126*rand01(),z=264+51*rand01();
        for(int k=0;k<7;++k){
            float a=k*2.4f,r=4.2f*sqrtf(float(k));
            float h=9+9*rand01();
            plant(x+cosf(a)*r,z+sinf(a)*r,h,k%3==2);
        }
    }
}
} // namespace scene
