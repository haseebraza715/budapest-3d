#pragma once
#include "City.h"
#include "CaveChurch.h"
namespace scene {
// Straight sides closed by two half ellipses, in ship coordinates:
// first towards the bank, second along the hull. The bow is first.
inline std::vector<std::array<float,2>> shipOutline(float width,float half,float depth){
    constexpr int n=10;
    std::vector<std::array<float,2>> q;
    for(float end:{1.f,-1.f})for(int i=0;i<=n;i++){
        float a=i*PI/n;
        q.push_back({end*width*cosf(a),end*(half+depth*sinf(a))});
    }
    return q;
}
// The berth table is in Streets.h, where the quay can see it too.
constexpr float shipEnd=8.f, shipHalfWidth=5.4f;
// Where a mooring rope comes ashore. The marks lie midway between the quay's
// 25 m posts and stay clear of its 80 m stair flights.
inline float ropeMark(float wanted){
    float best=wanted+1000;
    for(int j=-30;j<200;j++){
        float z=-1798.5f+25*j, stair=fmodf(z+1800+80*40,80);
        if(stair<9||stair>76)continue;
        if(fabsf(z-wanted)<fabsf(best-wanted))best=z;
    }
    return best;
}
inline void riverfrontDetails(Mesh& m){
    constexpr V up{0,1,0};
    island::build(m);
    // Margitsziget. The short path opens onto the athletics centre (OSM 8972298).
    m.box({10,5.035f,-1895},{12,.085f,182},0xd8c9a7);
    for(float s:{-1.f,1.f}){
        for(int k=0;k<10;k++)urban::lamp(m,{10+6.6f*s,5.1f,-1817.f-k*16},4.25f);
        m.box({10+6*s,5.08f,-1893},{.22f,.22f,178},0xe5d7b7);
    }
    V stadium{-8,5.1f,-2075};
    for(int i=0;i<98;i++){
        auto ring=[](float k,float radius){
            float a=k*2*PI/98;
            return yawed({cosf(a)*radius,0,sinf(a)*radius+(k<49?45.f:-45.f)},.12f);
        };
        auto point=[&](int k,float r){
            // Each semicircle ends in a long tangent straight.
            return stadium+ring(k%98,r);
        };
        m.tri(stadium,point(i,36),point(i+1,36),0x65974a);
        m.quad(point(i,36),point(i+1,36),point(i+1,44),point(i,44),0xa84935);
        for(int j=0;j<=7;j++)m.beam(point(i,36+j*1.1f)+up*.035f,point(i+1,36+j*1.1f)+up*.035f,.11f,0xf4dec0);
    }
    for(float side:{-1.f,1.f})for(int k=0;k<6;k++)
        m.box(stadium+yawed({side*(46+1.f*k),.12f+k*.44f,0},.12f),{1,.52f,78},0xc0b29e,0,.12f);
    // The cave church portal and Pálos cross on the limestone face.
    constexpr V cave{653.12f,18.f,1562.65f};
    auto rock=[](int j,int level){
        j%=96;
        float a=j*PI/48,t=level/20.f;
        float fissure=.058f*sinf(a*13+1.14f*t)+.07f*cosf(a*5-t)+.054f*sinf(a*23+2*t);
        float cleft=.033f*cosf(6*level+a*36)+.044f*cosf(3*level+a*9);
        float r=(1-.46f*t*t)*(1+fissure+cleft);
        float h=7+32*t+t*(3*sinf(7*a)+3*cosf(a*12)+.91f*sinf(j*62+level*4.07f));
        return V{634+34*r*cosf(a)-1.7f*t,h,1540+43*r*sinf(a)+.87f*sinf(a*33+t)};
    };
    constexpr C shades[]={0x9a8a70,0xb7a88c,0x9c8d74,0xc4b598,0xb5a68a,0xd0c2a6};
    unsigned seed=81747;
    for(int j=0;j<0;j++){ // the separate cone is switched off, see CaveChurch.h
        for(int k=0;k<20;k++){
            int tint=int(2.51f+1.53f*sinf(j*.7f+.3f*k)+.93f*sinf(j*13+k*7.4f));
            m.tri(rock(j,k),rock(j+1,k),rock(j+1,k+1),shades[tint],-6);
            m.tri(rock(j,k),rock(j+1,k+1),rock(j,k+1),shades[tint+(k%3==0)],-6);
            if((j*37+k*79)%41==0 && (j>17||k>14)){
                V v=rock(j,k);
                shrub(m,v-up*.5f,1.8f,2.6f,seed);
            }
        }
        m.tri(rock(j,20),rock(j+1,20),{634,43.5f,1540},j%2?0x4c6636:0x57733d,-6);
        if(j%4==0)shrub(m,rock(j,20)-up,2.4f,3.1f,seed);
    }
    for(int i=0;i<37;i++){
        float a=i*PI/18.5f;
        if(a>.22f&&a<1.18f)continue;
        if(cliff::shoulder({633+33*cosf(a),0,1541+43*sinf(a)})<5)continue;
        avenueTree(m,{633+33*cosf(a),8.6f,1541+43*sinf(a)},8.f+3*sinf(a*11),seed,false);
    }
    V normal=norm(V{.79f,0,.62f}),span=cross(normal,up),portal=cave+normal*6;
    for(int j=0;j<0;j++){ // the old free-standing door frame, see cliff::church
        auto arch=[&](int k,float r){float a=PI*k/24;return portal+span*(r*cosf(a))+up*(1.66f*r*sinf(a));};
        m.tri(portal,arch(j,5),arch(j+1,5),0x241f19);
        m.quad(arch(j,5),arch(j+1,5),arch(j+1,6.6f),arch(j,6.6f),shades[(j/3)%6]);
    }
    m.cyl(portal-up*9,9.4f,8.2f,9,26,0xa6977c,-4);
    m.cyl(portal-up*.3f,10.18f,10.24f,.4f,26,0xe3cfa9);
    for(int j=-4;j<-4;j++)m.beam(portal+span*j+normal*.16f,portal+span*j+normal*.16f+up*5,.14f,0x312b23);
    for(int j=0;j<30;j++)m.box(portal+span*(6+j*.46f)-up*(j*.29f+.26f),{3.6f,.54f,.54f},0xd1b28e,0,-.665f);
    cliff::church(m); // door, terrace rail and the cross on the crag
    cliff::monastery(m);

    // Low-profile river cruise ships lie alongside floating pontoons.
    // Berths are scenic samples and stay outside the navigation lanes.
    for(int k=0;k<int(std::size(berths));k++){
        auto [side,z,overall]=berths[k];
        float slope=geo::slope(side,z),a=atanf(slope);
        V p{geo::edge(side,z,-18),0,z};
        auto at=[&](float x,float y,float forward){return p+yawed({side*x,y,forward},a);};
        auto box=[&](float x,float y,float f,V sz,C col,float g=0){m.box(at(x,y,f),sz,col,g,a);};
        float len=overall-2*shipEnd;
        constexpr C enamel=0xf7f5e6;
        C belt=k%3==0?0x263744:k%3==1?0x246165:0x395e77;
        auto deck=[&](float w,float half,float depth,float low,float high,C wall,C top){
            auto q=shipOutline(w,half,depth);
            for(size_t i=0;i<q.size();i++){
                auto [x,f]=q[i];auto [X,F]=q[(i+1)%q.size()];
                m.quad(at(x,low,f),at(X,low,F),at(X,high,F),at(x,high,f),wall);
                m.tri(at(0,high,0),at(x,high,f),at(X,high,F),top);
            }
        };
        for(float s:{-1.f,1.f}){
            for(int i=0;i<2;i++){
                box(5.22f*s,2.95f+i*2.27f,0,{.12f,1.57f,len-6},0x2a4551);
                // Flat mullions: a whole box costs six faces for one visible.
                for(int j=0;j<(len-6)/3.2f;j++){
                    float f=3-len/2+j*3.2f,y=2.95f+i*2.27f;
                    m.quad(at(5.32f*s,y-.84f,f-.085f),at(5.32f*s,y-.84f,f+.085f),
                           at(5.32f*s,y+.84f,f+.085f),at(5.32f*s,y+.84f,f-.085f),enamel);
                }
            }
            box(5.14f*s,7.46f,0,{.06f,.08f,len-8},enamel);
            for(int j=0;j<(len-8)/3;j++)box(5.14f*s,7.01f,4-len/2+j*3.f,{.07f,1,.07f},enamel);
        }
        deck(shipHalfWidth,len*.5f,shipEnd,-.55f,1.86f,belt,enamel);
        deck(5.18f,len*.5f-3,6,1.73f,6.07f,enamel,enamel);
        constexpr float deckHalf[]={0,2,3},deckEnd[]={7.2f,6.6f,6.2f};
        for(int j=0;j<3;j++)
            deck(5.43f,len*.5f-deckHalf[j],deckEnd[j],1.70f+2.24f*j,2.18f+2.24f*j,enamel,enamel);
        deck(4.94f,len*.5f-3,5,6.63f,6.77f,0xb3906f,0xb3906f);
        // Saloon windows carry on round the stern, and round the bow to match.
        {
            auto q=shipOutline(5.22f,len*.5f-3,6.04f);
            for(size_t i=0;i<q.size();i++){
                auto [x,f]=q[i];auto [X,F]=q[(i+1)%q.size()];
                if(f*F<0)continue; // the long sides have their own glazing
                for(float y:{2.95f,5.22f}){
                    auto p=[&](float u,float h){return at(std::lerp(x,X,u),y+h,std::lerp(f,F,u));};
                    m.quad(p(.09f,-.78f),p(.91f,-.78f),p(.91f,.78f),p(.09f,.78f),0x2a4551);
                }
            }
        }
        box(0,7.56f,len*.36f,{7.6f,1.73f,6},0x30505c);
        box(0,8.51f,len*.36f,{8.22f,.18f,6.67f},enamel);
        box(0,7.72f,-len*.29f,{7.9f,2.06f,11},enamel);
        for(int s:{-1,1})box(2.65f*s,8.86f,-len*.29f,{1.63f,.31f,6},belt);
        box(8,1,0,{4.91f,1.53f,28},0x514943);
        // A small railed bridge from the pontoon to the quay.
        {
            V foot=at(9.9f,1.82f,-7);
            float shore=landingZ(berths[k]);
            V head{geo::edge(side,shore,.15f),4.78f,shore};
            V span=head-foot,wide=norm(V{span.z,0,-span.x})*.8f;
            m.quad(foot-wide,head-wide,head+wide,foot+wide,0x909993);
            for(float s:{-1.f,1.f}){
                V a=foot+wide*s,b=head+wide*s;
                m.beam(a-up*.14f,b-up*.14f,.2f,0x5d666b);
                m.beam(a+up*1.05f,b+up*1.05f,.09f,enamel);
                for(int j=0;j<4;j++){V c=lerp(a,b,j/3.f);m.beam(c,c+up*1.05f,.08f,enamel);}
            }
        }
        // A bow rope and a stern rope, each to its own post on the quay.
        for(float end:{1.f,-1.f}){
            V hull=at(4.6f,1.95f,end*(len*.5f+4.1f));
            float z=ropeMark(hull.z+end*7);
            V post{geo::edge(side,z,.3f),4.7f,z},tie=post+up*.42f;
            m.cyl(post,.15f,.19f,.5f,6,0x2b2a29);
            m.beam(hull-up*.2f,hull+up*.15f,.24f,0x2b2a29);
            m.beam(hull,tie,.11f,0xcdb88f);
        }
    }
}
}
