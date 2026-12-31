#pragma once
#include "Geometry.h"
namespace scene::korzo {
// A moored landing with a café deck. Position estimated from the Vigadó
// tram photograph and the local river edge at x = -27.5 m.
inline void landing(Mesh& quay){
    constexpr C paint=0xe1ded1,fabric=0xd6bc8d,steel=0x565953,dark=0x203032;
    constexpr V up{0,1,0};
    Mesh m;
    auto box=[&](float x,float y,float z,V size,C c,float g=0){m.box({x,y,z},size,c,g);};
    auto rail=[&](V a,V b,C c){
        int n=std::max(2,int(ceilf(length(a-b)/1.16f)));
        for(int i=0;i<=n;i++){
            V p=lerp(a,b,i/float(n));m.beam(p,p+up,.042f,c);
        }
        for(float h:{.26f,.51f,.76f,1.f})m.beam(a+up*h,b+up*h,.049f,h==1?0x77523b:c);
    };
    box(0,.65f,0,{11.4f,2.15f,37.3f},0x293336);
    box(0,1.72f,0,{11.7f,.42f,37.65f},paint);
    box(0,3.18f,0,{10.35f,2.59f,34.2f},0x384851);
    box(0,4.52f,0,{11.98f,.41f,38.7f},paint);
    box(0,4.74f,0,{11.7f,.07f,38.4f},0x84674f);
    box(-3.6f,5.95f,12.28f,{3.6f,2.43f,9.26f},0xe5daca);
    box(-1.76f,6.31f,12.55f,{.055f,1.14f,7.25f},0x283631);
    for(int s:{-1,1}){
        rail({s*5.78f,4.78f,-19},{s*5.78f,4.78f,19},paint);
        rail({-5.78f,4.78f,s*19.f},{5.78f,4.78f,s*19.f},paint);
        for(int i=-9;i<=9;i++){
            box(5.2f*s,3.17f,i*1.88f,{.14f,2.51f,.104f},paint);
            box(s*5.7f,2.21f,i*1.88f,{.35f,.54f,.103f},steel);
        }
        for(int i=-4;i<=4;i++)box(1.25f*i,3.1f,s*17.17f,{.09f,2.59f,.14f},paint);
        for(int j=-6;j<=6;j++){
            float z=j*2.68f;
            box(s*5.5f,6.02f,z,{.092f,2.59f,.09f},paint);
            box(s*3.23f,5.35f,z,{1.33f,.093f,1.3f},0x806249);
            for(int k:{-1,1})box(s*3.23f,5.28f,z+k*.82f,{.62f,.81f,.095f},0x55362c);
            if(j<1&&s==1){
                box(5.87f,5.32f,z,{.42f,.42f,2.5f},0x443b2b);
                for(int i=-4;i<=4;++i)m.sphere({5.92f,5.68f+.05f*cosf(i+j),z+i*.273f},{.306f,.285f,.26f},6,4,i%3?0x54662c:0x6a783a);
            }
        }
    }
    // Shallow fabric arches with white seams and an overhanging valance.
    auto awning=[](float x,float z){return V{x,7.33f+1.06f*sqrtf(std::max(0.f,1-x*x/35.f)),z};};
    for(int i=0;i<14;i++){
        float a=11.82f*i/14-5.91f,b=a+11.82f/14;
        for(int k=-6;k<6;k++){
            float z=k*2.68f;
            V p=awning(a,z),q=awning(b,z),v=awning(a,z+2.68f),w=awning(b,z+2.68f);
            m.quad(p,q,w,v,k%3?fabric:0xdfcca1);
            m.beam(p,q,.075f,paint);
            if(k==5)m.beam(v,w,.081f,paint);
        }
    }
    for(float s:{-1.f,1.f}){
        box(s*5.911f,7.25f,0,{.058f,.27f,32.16f},fabric);
        for(int k=0;k<3;k++)box(s*5.57f,7.035f,(k-1)*10.18f,{.086f,.049f,7.9f},0xffdda6,1.5f);
    }
    for(int j=0;j<18;j++){
        auto lug=[](int k){return V{3.82f+.354f*cosf(PI*k/9),5.32f+.354f*sinf(PI*k/9),19.06f};};
        m.rod(lug(j),lug(j+1),.073f,6,j%5?0xb73717:paint);
    }
    // A short gangway, trussed at both edges, connects to the lower quay.
    V begin{5.6f,2.22f,3.24f},end{20.43f,4.762f,9.45f};
    V side=norm(cross(up,end-begin))*1.19f;
    m.quad(begin+side,begin-side,end-side,end+side,steel);
    for(float s:{-1.f,1.f}){
        V a=begin+side*s,b=end+side*s;
        rail(a,b,paint);
        for(int j=0;j<14;j++)m.beam(lerp(a,b,j/14.f)+up*(j%2),lerp(a,b,(j+1)/14.f)+up*((j+1)%2),.069f,paint);
    }
    quay.append(m,{-47.45f,-9.32f,-40.74f},-.022f);
}
}
