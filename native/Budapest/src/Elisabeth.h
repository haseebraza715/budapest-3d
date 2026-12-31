#pragma once
#include "Geometry.h"
#include "BridgeEnds.h"

namespace scene {
inline void buildElisabeth(Mesh& m) {
    // 1964 Erzsébet híd. 44 + 290 + 44 m, plus approach slabs.
    constexpr C white=0xfffdf9, cool=0xd7dadd, steel=0x858d96, dark=0x32404b;
    auto p=[](float x,float y,float z){return V{x,y,1040+z};};
    auto box=[&](float x,float y,float z,float l,float h,float w,C c,float g=0){
        m.box(p(x,y,z),{l,h,w},c,g);
    };
    box(0,13.37f,0,436,.46f,26.94f,0x3e4045);
    box(0,13,0,436,.32f,27,cool,.17f);
    for(int j=-4;j<=4;j++) box(0,12.14f,2.22f*j,378,1.42f,.32f,steel,.06f);
    for(int i=-37;i<=37;i++) {
        float x=5*i;
        box(x,12.12f,0,.23f,1.52f,20.6f,cool,.1f);
        box(x,11.35f,0,.46f,.1f,20.6f,white,.12f);
    }
    {   // Buda has the upper road, the quay road and the promenade below. Pest has one street.
        using bridgeends::Opening;
        constexpr bridgeends::Stone stone{0xbeb4a4,0xcfc6b6,0x877d6f,0x8f867a,0xe3dbcc,.08f};
        Mesh ends;
        bridgeends::block(ends,-218,-188,13.6f,-1.78f,12.9f,
            {Opening{-217.1f,-212.7f,9.02f,10.5f,12.05f},Opening{-209.3f,-198.1f,4.79f,7.3f,11.6f},Opening{-196.7f,-191.2f,4.76f,7.4f,10.3f}},stone,1.04f);
        bridgeends::block(ends,188,218,13.6f,-1.78f,12.9f,{Opening{204.6f,213.4f,9.02f,9.9f,12.1f}},stone,1.04f);
        for(float s:{-1.f,1.f})for(float d:{-1.f,1.f})for(float x:{188.8f,217.2f}){
            ends.box({s*x,14.1f,13.98f*d},{1.5f,2.6f,.74f},stone.face,stone.glow);
            ends.box({s*x,15.5f,13.98f*d},{1.72f,.24f,.94f},stone.trim,stone.glow);
        }
        m.append(ends,{0,0,1040});
    }
    for(float s:{-1.f,1.f}) {
        float z=s*10.13f;
        box(0,12.18f,z,378,1.78f,.32f,white,.32f);
        box(0,11.27f,z,378,.18f,.68f,cool,.28f);
        box(0,13.58f,s*11.3f,436,.34f,4.4f,0xb2afa8);
        box(0,13.36f,s*13.48f,436,.65f,.16f,white,.35f);
        for(int i=-74;i<=74;i++) {
            float x=i*2.9f;
            box(x,14.29f,s*13.36f,.082f,1.1f,.084f,cool,.12f);
            if(i%2==0) {
                box(x,14.14f,s*9.36f,.09f,.8f,.1f,steel);
                m.beam(p(x,11.51f,z),p(x,12.94f,s*13.29f),.22f,cool,.15f);
            }
        }
        for(float y:{13.92f,14.25f,14.55f,14.83f})
            box(0,y,s*13.36f,436,.064f,.091f,white,.23f);
        box(0,14.41f,s*9.36f,436,.28f,.14f,cool,.11f);
        for(float d:{.12f,8.91f}) box(0,13.612f,s*d,436,.023f,.12f,0xece7d8);
        for(int i=-21;i<=21;i++)for(float d:{3.f,6.f})
            box(i*10,13.612f,d*s,3.6f,.023f,.13f,0xe9e6de);

        // Cable centreline and ten-metre hanger stations. Side stays run
        // directly into anchor chambers with no intermediate hangers.
        auto c=[&](float x){return p(x,15.95f+33.1f*(x*x/(145*145)),z);};
        for(int i=-58;i<58;i++)
            m.rod(c(i*2.5f),c((i+1)*2.5f),.395f,10,white,.39f);
        for(int i=-14;i<14;i++) {
            float x=i*10+5;
            m.rod(c(x-.33f),c(x+.33f),.465f,10,cool,.28f);
            for(float d:{-.19f,.19f}) {
                V a=p(x+d,13.81f,z);
                m.rod(a,c(x+d),.065f,6,white,.31f);
                m.cyl(a,.13f,.1f,.71f,7,cool,.2f);
            }
            box(x,13.94f,z,.76f,.42f,.81f,white,.24f);
        }
        for(float t:{-1.f,1.f}) {
            float x=t*145;
            m.rod(c(x),p(t*189,12,z),.401f,12,white,.4f);
            box(t*186.6f,14.46f,z,3.4f,1.59f,1.56f,cool,.2f);
            // Pin bearing and gently tapered, folded steel tower faces.
            box(x,8.58f,z,4.1f,.86f,3.13f,steel);
            m.rod(p(x,9.23f,z-1.24f),p(x,9.23f,z+1.24f),.67f,12,dark);
            auto corner=[&](float a,float b,float u){
                return p(x+a*(1.92f-.6f*u),9.23f+41.22f*u,z+b*(1.01f-.25f*u));
            };
            for(float a:{-1.f,1.f}) {
                m.quad(corner(a,-a,0),corner(a,-a,1),corner(a,a,1),corner(a,a,0),white,.47f);
                m.quad(corner(a,a,0),corner(a,a,1),corner(-a,a,1),corner(-a,a,0),white,.41f);
                for(float b:{-1.f,1.f})
                    m.beam(corner(a,b,0),corner(a,b,1),.092f,cool,.35f);
                for(float b:{-.34f,.34f}) {
                    m.beam(corner(a,b,.14f),corner(a,b,.89f),.118f,white,.39f);
                    m.beam(corner(b,a,.14f),corner(b,a,.89f),.118f,white,.39f);
                }
                // The cable passes through projecting steel saddle housings.
                box(x+a*1.38f,49.02f,z,.55f,1.32f,1.19f,white,.41f);
                box(x+a*1.66f,48.74f,z,.09f,1.03f,.92f,steel,.22f);
            }
            for(int i=1;i<8;i++) {
                float u=i/8.f;
                box(x,9.23f+41.22f*u,z,3.88f-1.2f*u,.047f,2.06f-.5f*u,cool,.26f);
            }
            box(x,50.42f,z,2.76f,.29f,1.65f,white,.46f);
            box(x,50.7f,z,.22f,.28f,.22f,0xff5240,1.7f);
            box(x,15.22f,z,3.95f,.23f,2.11f,cool,.23f);
        }
        // Granite pier with semicircular cutwaters and a projecting coping.
        float x=s*145;
        for(int i=0;i<=10;i++){
            float r=i==10?4.52f:4.55f-.053f*i;
            float y=-1.78f+i*.91f;
            C stone=i==10?0xe3dbcc:i<3?0x7c776d:i%2?0xbcb4a6:0xb3ab9d;
            box(x,y+.455f,0,r*2,.91f,21.6f,stone,.1f);
            for(float t:{-1.f,1.f}) {
                auto rim=[&](int k){float a=PI*k/12; return p(x+t*r*cosf(a),y,t*(10.8f+r*sinf(a)));};
                V h{0,.91f,0};
                for(int k=0;k<12;k++){
                    V a=rim(k),b=rim(k+1);
                    m.quad(a,a+h,b+h,b,stone,.11f);
                    m.tri(p(x,y+.91f,t*10.8f),b+h,a+h,stone,.11f);
                    m.tri(p(x,y,t*10.8f),a,b,stone,.07f);
                }
            }
        }
        // Recessed web and repeating vertical stiffeners on each portal.
        box(x,48.04f,0,2.06f,3.76f,19.26f,0xebecef,.41f);
        for(float y:{46.16f,49.92f})box(x,y,0,2.63f,.45f,19.12f,white,.48f);
        for(int j=-6;j<=6;++j)
            box(x,48.04f,j*1.34f,2.52f,3.34f,.115f,white,.45f);
        // Narrow coloured banners on the river side of the lighting poles.
        constexpr C cloth[]={0xa83240,0x3886ae,0xd29344,0x719a50};
        for(int i=-6;i<=6;i++){
            float a=i*31+s*4;
            V tip=p(a,22.15f,s*10.17f);
            m.rod(p(a,13.75f,s*10.78f),p(a,22.15f,s*10.78f),.084f,6,white);
            m.beam(p(a,22.15f,s*10.78f),tip,.095f,cool);
            m.box(tip,{.43f,.15f,1.1f},dark);
            m.box(tip-V{0,.094f,0},{.39f,.08f,.99f},0xffedc1,2.1f);
            V pole=p(a+1.65f,13.75f,s*12.89f);
            m.beam(pole,pole+V{0,6.46f,0},.074f,white);
            V top=pole+V{0,6.25f,0};
            for(int j=0;j<4;++j) {
                auto hem=[&](float t){return top+V{t,-.22f*t,.136f*sinf(5*t)};};
                V u=hem(j*.26f),v=hem((j+1)*.26f),down{.12f,-1.92f,.08f};
                m.quad(u,v,v+down,u+down,cloth[(6+i)%4]);
            }
        }
    }
}
}
