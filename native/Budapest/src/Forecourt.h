#pragma once
#include "Foliage.h"
#include "Geo.h"
namespace scene {
inline void civicGrounds(Mesh& m){
    struct Ground {float x,z,x1,z1,x2,z2;int type;};
    struct Kerb {float x,z,u,v;int type;};
    struct Tree {float x,z,h;};
    struct Plant {float x,z,r;int flowers;};
    #include "PublicGardens.h"
    auto p=[](float x,float z,float y=9.08f){
        return V{x,y+geo::height(x,z)-9.f,z};
    };
    constexpr C colour[]={0,0x4e713f,0x6b8a47,0x617638,0x446970,0x59763b,0xada18c};
    for(const auto& b:beds){
        float h=b.type==6?9.048f:b.type==4?9.061f:9.093f;
        m.tri(p(b.x,b.z,h),p(b.x2,b.z2,h),p(b.x1,b.z1,h),colour[b.type]);
    }
    for(const auto& e:edges) m.beam(p(e.x,e.z),p(e.u,e.v),e.type==4?.34f:.17f,e.type==4?0x686d6a:0xc2bbab);
    unsigned seed=9326165;
    for(const auto& a:shrubs){
        ++seed;
        shrub(m,p(a.x,a.z),a.r,a.r*.83f,seed,a.flowers?(seed%3==0?0xe9bfa4:0xbe5355):0);
    }
    for(const auto& t:trees)
        foliage::grow(m,p(t.x,t.z,8.94f),t.h,++seed,foliage::Detail::distant);
    // The plinth follows the projecting entrance and ends at the planted courts.
    auto at=[](float x,float y,float z){return geo::parl({273.f+x,y,-840.f+z});};
    auto stone=[&](float x,float y,float z,float w,float h,float d,C color){
        m.box(at(x,y,z),{w,h,d},color,0,geo::parl.angle);
    };
    stone(-18.65f,9.47f,0,85.3f,1.36f,272,0xb6a999);
    stone(47.2f,9.47f,0,47.3f,1.36f,79,0xbfb5a6);
    for(int i=0;i<7;i++){
        float h=1.12f-i*.16f;
        stone(-61.25f-i*.41f,9+h*.5f,0,.46f,h,272,0xb8aa9b);
        stone(71.03f+i*.46f,9+h*.5f,0,.5f,h,78,0xb8aa9b);
        for(float sign:{-1.f,1.f}){
            stone(24.18f+.28f*i,9+h*.5f,sign*88.1f,.31f,h,97.8f,0xb9b0a2);
            stone(-16.82f,9+h*.5f,sign*(136.18f+.4f*i),90.4f,h,.41f,0xb9b0a2);
        }
    }
    // Kossuth tér. Narrow stone joints and the unobstructed flag court.
    stone(90,9.014f,-1,61.8f,.042f,80,0xb3ada1);
    for(int i=0;i<18;++i)stone(61.1f+i*3.42f,9.04f,-1,.085f,.013f,79.9f,0x998f83);
    for(int i=-11;i<=11;++i)stone(90,9.04f,-1+i*3.42f,61.8f,.013f,.085f,0x998f83);
    auto base=at(76,9.04f,-1);
    m.cyl(base,1.29f,1.16f,.51f,16,0x89867e);
    m.cyl(base,.22f,.086f,33,9,0xb7babb);
    for(int i=0;i<12;++i){
        auto stripe=[&](int a,int b){return base+V{a*.58f,32.f-b*1.21f-.11f*a,.55f*sinf(a*.85f+b*.18f)};};
        for(int j=0;j<3;j++)m.quad(stripe(i,j),stripe(i+1,j),stripe(i+1,j+1),stripe(i,j+1),j==0?0xb42034:j==1?0xeee9df:0x175c43);
    }
}
}
