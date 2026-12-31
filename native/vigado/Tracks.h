#pragma once
#include "Geometry.h"

namespace scene::vigadotracks {
// The promenade railing lies at x=0. Track dimensions in metres, +z downstream.
// Continuous slab track, exposed base plates, no sleepers.
constexpr float top=-.080f, wire=top+5.7f, bed=-.269f, fenceX=-8.29f;
constexpr C iron=0x233c40, patina=0x365453, joint=0x514239;

inline void patch(Mesh& m,float x,float X,float y,float z,float Z,C c){
    m.quad({x,y,z},{x,y,Z},{X,y,Z},{X,y,z},c);
}

inline void deck(Mesh& m){
    m.box({-4.2f,-.298f,0},{8.4f,.04f,160},0x716054);
    constexpr C tones[]={0x9f7b5c,0xa68266,0xaa8669,0xa77e62,0x9d765a,0xa37b58,0x9e7e64};
    constexpr float edges[]={-8.4f,-6.67f,-5,-3.33f,-1.58f,-.42f};
    for(int i=0;i<80;i++){
        float z=-80+2*i;
        for(int j=0;j<5;j++){
            float x=edges[j],X=edges[j+1];
            unsigned k=(i*193u+j*157u+17u)*2654435761u;
            m.quad({x+.006f,bed,z+.008f},{x+.006f,bed,z+1.992f},{X-.006f,bed,z+1.992f},{X-.006f,bed,z+.008f},tones[(k>>18)%7],-14.f);
            // Occasional pale, shallow spalls on the side of the slab.
            if((k>>28)<4){
                float a=x+.18f+.003f*((k>>9)&255),b=z+.28f+.005f*(k&255);
                m.quad({a,bed+.003f,b},{a+.035f,bed+.003f,b+.13f},
                       {a+.17f,bed+.003f,b+.185f},{a+.12f,bed+.003f,b+.04f},0xc1b19f);
            }
        }
        m.box({-.21f,-.155f,z+1},{.42f,.31f,1.995f},tones[i%7]);
    }
}

// Open underside for fittings bolted flat to the deck.
inline void fitting(Mesh& m,float x,float y,float z,float w,float h,float d,C color){
    V a{x-w,y,z-d},b{x+w,y,z-d},c{x+w,y,z+d},e{x-w,y,z+d},u{0,h,0};
    m.quad(a+u,e+u,c+u,b+u,color);
    m.quad(a,a+u,b+u,b,color);m.quad(b,b+u,c+u,c,color);
    m.quad(c,c+u,e+u,e,color);m.quad(e,e+u,a+u,a,color);
}

inline void rail(Mesh& m,float x){
    // Half section from the foot to the polished crown. The inner faces of
    // the heads are 1435 mm apart. Keep rust on the web and under the lip.
    struct Edge {float r,y; C c;};
    constexpr Edge profile[]={
        {.071f,-.235f,0},{.071f,-.22f,0x67422f},{.011f,-.203f,0x8c5939},
        {.009f,-.13f,0x623b29},{.034f,-.116f,0x4d3025},{.034f,-.087f,0x886044},
        {.026f,top,0xb4a594}};
    for(float s:{-1.f,1.f}){
        for(int i=1;i<7;i++){
            Edge a=profile[i-1],b=profile[i];
            float u=x+s*a.r,v=x+s*b.r;
            m.quad({u,a.y,-80*s},{v,b.y,-80*s},{v,b.y,80*s},{u,a.y,80*s},b.c);
        }
        patch(m,x+s*.071f-.05f,x+s*.071f+.05f,bed+.004f,-80,80,0x98806a);
    }
    patch(m,x-.026f,x+.026f,top,-80,80,0xc5bbac);
    // Cast seats and opposed hold-downs, 640 mm centres. Small bolts are
    // represented by four-sided heads rather than threaded cylinders.
    for(int i=0;i<250;i++){
        float z=-79.68f+i*.64f;
        fitting(m,x,-.273f,z,.143f,.038f,.083f,i%7?0x785338:0x805e46);
        for(float s:{-1.f,1.f}){
            float u=x+s*.095f;
            fitting(m,x+s*.08f,-.236f,z,.042f,.04f,.0385f,0x956540);
            V tip{u,-.165f,z};
            V a{u-.022f,-.196f,z-.022f},b{u+.022f,-.196f,z-.022f};
            V c{b.x,b.y,z+.022f},d{a.x,a.y,c.z};
            m.tri(a,tip,b,0x785038);m.tri(b,tip,c,0x785038);
            m.tri(c,tip,d,0x785038);m.tri(d,tip,a,0x785038);
        }
    }
}

inline void barrier(Mesh& m,float a,float b){
    const int count=int((b-a)/.56f+.5f);
    float pitch=(b-a)/count;
    for(float h:{-.058f,.368f,.79f})
        m.beam({fenceX,h,a},{fenceX,h,b},.042f,iron);
    for(int i=0;i<=count;i++){
        float z=a+i*pitch;
        bool main=i%4==0||i==count;
        float r=main?.042f:.021f;
        m.cyl({fenceX,main?bed:-.086f,z},r*1.22f,r,main?1.1f:.915f,6,iron);
        if(main){
            m.cyl({fenceX,bed,z},.085f,.051f,.12f,8,iron);
            m.cyl({fenceX,.79f,z},.068f,.031f,.079f,8,patina);
            m.sphere({fenceX,.916f,z},{.05f,.069f,.05f},7,4,patina);
        }else{
            m.cyl({fenceX,.82f,z},.03f,0,.06f,5,patina);
            m.cyl({fenceX,-.123f,z},0,.031f,.052f,5,iron);
        }
        for(float h:{.369f,.77f})
            m.cyl({fenceX,h-.028f,z},r+.018f,r+.014f,.056f,5,patina);
    }
}

inline void mast(Mesh& m,float z){
    // Turned riverside mast with a curved bracket and downward-facing shade.
    constexpr float x=-8.19f;
    auto ring=[&](float y,float r,float R,float h,C c=iron){
        m.cyl({x,y,z},r,R,h,10,c);
    };
    ring(bed,.166f,.13f,.63f);
    ring(.34f,.112f,.07f,6.54f);
    for(float h:{.34f,1.64f,3.52f,5.13f,6.26f,6.78f})
        ring(h,.136f,.11f,.077f,patina);
    ring(6.856f,.072f,.166f,.124f);
    ring(6.98f,.17f,.17f,.052f,patina);
    ring(7.032f,.145f,.031f,.161f);
    m.sphere({x,7.21f,z},{.046f,.064f,.046f},8,5,patina);
    constexpr float lamp=x-1.45f;
    m.beam({x,6.27f,z},{lamp-.09f,6.27f,z},.046f,iron);
    V p{x,5.05f,z};
    for(int i=1;i<=9;i++){
        float t=i*PI/18;
        V q{x-1.45f*(1-cosf(t)),5.05f+1.13f*sinf(t),z};
        m.beam(p,q,.021f,patina);p=q;
    }
    m.cyl({lamp,5.87f,z},.069f,.022f,.42f,8,iron);
    m.cyl({lamp,5.61f,z},.186f,.061f,.27f,10,patina);
    m.cyl({lamp,5.56f,z},.252f,.192f,.051f,12,iron);
    m.sphere({lamp,5.51f,z},{.131f,.175f,.131f},10,6,0xffe5b5,2.1f);
    for(float s:{-1.f,1.f})
        m.beam({lamp+.126f*s,5.56f,z},{lamp+.085f*s,5.343f,z},.015f,iron);
    m.cyl({lamp,5.32f,z},.081f,.116f,.037f,8,iron);
    // Stay the double cantilever from the mast without adding a second
    // row of poles in the pedestrian avenue.
    m.beam({x,5.98f,z},{-2.57f,5.98f,z},.032f,iron);
    m.beam({x,6.79f,z},{-2.59f,5.98f,z},.015f,joint);
    for(float cx:{-3.33f,-6.67f}){
        m.beam({cx,wire+.01f,z},{cx-.47f,5.98f,z},.018f,joint);
        m.beam({cx,wire+.01f,z},{cx+.47f,5.98f,z},.018f,joint);
        for(float s:{-1.f,1.f}){
            float u=cx+s*.55f;
            m.rod({u,5.98f,z},{u+s*.13f,5.98f,z},.029f,6,0xa4957b);
        }
    }
}

inline void build(Mesh& local){
    deck(local);
    for(float cx:{-3.33f,-6.67f}){
        for(float side:{-1.f,1.f})rail(local,cx+side*.7515f);
        local.beam({cx,wire+.01f,-80},{cx,wire+.01f,80},.02f,0x483d34);
    }
    barrier(local,-79.88f,-72.12f);
    barrier(local,-31.88f,79.88f);
    for(float z:{-74.f,-30.f,5.f,40.f,75.f})mast(local,z);
}
}
