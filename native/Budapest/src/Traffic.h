#pragma once
#include "Bridge.h"
#include "People.h"
#include <string_view>

namespace scene {
namespace chaintraffic {
constexpr C glass=0x233743,black=0x202225,blue=0x138ac5, taxi=0xf5bc20;

inline void wheels(Mesh& m,float x,float z,float r) {
    for(float s:{-1.f,1.f}) {
        V p{x,r,s*z};
        m.rod(p-V{0,0,.23f*s},p,r,10,black);
        m.rod(p,p+V{0,0,.014f*s},r*.58f,8,0x98a0a5);
    }
}

// Three columns per octal digit, from the top scanline down.
inline void display(Mesh& m,V center,V right,std::string_view label,float pitch,C ink,float glow) {
    constexpr std::string_view chars="105TAXIPORVLMSEGYNUC";
    constexpr unsigned glyph[]={026227,075557,074717,072222,025755,055255,072227,
        075744,025552,075765,055552,044447,057755,074717,074747,034552,055222,057775,055557,034443};
    static_assert(chars.size()==sizeof(glyph)/sizeof(*glyph));
    for(char ch:label) {
        bool accent=ch=='@'||ch=='~'; // É and Ö
        auto i=chars.find(ch=='@'?'E':ch=='~'?'O':ch);
        if(i!=chars.npos) for(int row=accent?-1:0;row<5;row++) {
            unsigned bits=row<0?(ch=='@'?1:5):(glyph[i]>>(12-row*3))&7;
            for(int col=0;col<3;col++) if(bits&(4>>col)) {
                V a=center+right*((col+1-2.f*label.size())*pitch)+V{0,(2-row)*pitch,0};
                V x=right*(.46f*pitch),y{0,.46f*pitch,0};
                m.quad(a-x-y,a+x-y,a+x+y,a-x+y,ink,glow);
            }
        }
        center+=right*(4*pitch);
    }
}

inline Mesh cab(C c) {
    Mesh m;
    m.box({0,.563f,0},{4.36f,.547f,1.77f},c);
    m.box({0,.292f,0},{4.07f,.132f,1.64f},black);
    m.box({-.12f,1.398f,0},{1.82f,.083f,1.49f},c);
    m.box({0,1.526f,0},{.242f,.18f,.64f},0xffdb5c,.43f);
    for(float d:{-1.f,1.f}) {
        wheels(m,1.4f*d,.908f,.321f);
        V a{1.44f*d-.08f,.833f,.86f},b{.91f*d-.12f,1.4f,.728f};
        m.quad(a,b,{b.x,b.y,-b.z},{a.x,a.y,-a.z},glass,.05f);
        m.beam(a,b,.079f,c);
        m.beam({a.x,a.y,-a.z},{b.x,b.y,-b.z},.079f,c);
        m.quad({-1.51f,.834f,d*.86f},{-1.03f,1.4f,d*.73f},
            {.79f,1.4f,d*.73f},{1.36f,.834f,d*.86f},glass,.06f);
        m.beam({-.1f,.823f,d*.86f},{-.1f,1.4f,d*.73f},.064f,black);
        m.box({.97f,.926f,d*.914f},{.147f,.126f,.192f},c);
        m.box({2.17f,.709f,d*.64f},{.079f,.152f,.41f},0xfff7d3,2.15f);
        m.box({-2.17f,.682f,d*.65f},{.072f,.207f,.38f},0xf24628,1.68f);
        m.box({2.19f*d,.486f,0},{.038f,.117f,.507f},0xffcb26,.16f);
        display(m,{.122f*d,1.526f,0},{0,0,-d},"TAXI",.029f,black,0);
        m.box({-.54f,.618f,d*.889f},{.37f,.258f,.012f},0xedeae1);
        for(int j=0;j<4;j++)
            m.box({-.54f,.697f-j*.052f,d*.897f},{.297f,.021f,.005f},black);
        for(float handle:{-.96f,.067f})
            m.box({handle,.782f,d*.891f},{.164f,.035f,.025f},black);
    }
    display(m,{.47f,.607f,-.89f},{-1,0,0},"TAXI",.026f,black,0);
    m.box({2.18f,.673f,0},{.028f,.159f,.83f},black);
    return m;
}

inline Mesh bus(bool pest=true) {
    Mesh m;
    m.box({0,1.704f,0},{11.96f,2.87f,2.48f},blue);
    m.box({0,2.014f,0},{12.01f,1.61f,2.51f},black);
    m.box({0,3.154f,0},{11.55f,.104f,2.39f},0xa9b0ad);
    m.box({-.4f,3.328f,0},{5.61f,.267f,2.01f},0xd3d3c9);
    m.box({-4.34f,3.286f,0},{1.44f,.201f,1.72f},0x555d5e);
    for(float s:{-1.f,1.f}) {
        m.box({6.014f*s,1.737f,0},{.052f,1.73f,2.27f},glass,.089f);
        m.box({6.01f*s,.316f,0},{.041f,.145f,2.42f},black);
        m.box({6.027f*s,2.742f,0},{.037f,.33f,2.25f},black);
        display(m,{6.048f*s,2.742f,s>0?.83f:0.f},{0,0,-s},"105",.045f,0xffb24d,1.21f);
        m.box({-6.034f,.692f,s*.99f},{.043f,.348f,.168f},0xff3c28,1.6f);
        m.box({6.026f,.682f,s*.96f},{.051f,.173f,.362f},0xffeedb,2.3f);
        m.box({.01f,1.104f,s*1.242f},{11.79f,.088f,.027f},0xdaeef5);
        for(int i=0;i<8;++i) {
            float x=i*1.47f-5.14f;
            bool door=s>0 && (i==0||i==4||i==7);
            if(door) m.box({x,1.43f,1.254f},{1.414f,2.25f,.04f},black);
            for(int j=0;j<2;++j) {
                float a=x+(j-.5f)*.69f;
                m.box({a,door?1.54f:2.01f,s*1.28f},{.638f,door?2.06f:1.19f,.027f},
                     (j+i)%3==0?0x354f60:0x2e4351,.128f);
                if(!door && (i+j)%3!=0) {
                    float h=(i+j)%2?.11f:0;
                    m.box({a,1.566f+h,s*1.303f},{.38f,.34f+h,.018f},0x212e38);
                    m.box({a,1.859f+h,s*1.303f},{.225f,.241f,.018f},0x273743);
                }
            }
        }
        m.box({5.26f,2.61f,s*1.319f},{.22f,.346f,.11f},black);
    }
    display(m,{6.048f,2.731f,-.277f},{0,0,-1},pest?"GY~NGY~SI UTCA M":"APOR VILMOS T@R",.025f,0xffb24d,1.21f);
    m.box({3.6f,2.716f,1.274f},{.67f,.274f,.04f},black);
    display(m,{3.6f,2.716f,1.296f},{1,0,0},"105",.041f,0xffb24d,1.21f);
    wheels(m,3.61f,1.26f,.492f);
    wheels(m,-3.44f,1.26f,.492f);
    return m;
}

constexpr C coats[]={0xbd473c,0xc48451,0x54717c,0x274658,0xd2bb8a,0x5b5843,0x97585c,0xe6dfd6};
constexpr C pants[]={0x263143,0x383a42,0x4b5e6b,0x655249};
constexpr C skin[]={0xcd9168,0x935943,0xe2af86,0xc68a60};
inline void walker(Mesh& m,V p,int i,float phase,float dir) {
    people::draw(m,p,dir*.5f*PI,i,phase,people::Pose::Walk);
}
inline void bicycle(Mesh& m,V p,float dir,float t,int i) {
    C coat=coats[i%8];
    auto at=[&](float x,float y,float z=0){return p+V{x*dir,y,z};};
    for(float d:{-1.f,1.f}) {
        for(int j=0;j<12;++j) {
            float a=j*PI/6,b=a+PI/6;
            auto rim=[&](float u,float r){return at(.567f*d+r*cosf(u),.34f+r*sinf(u));};
            m.quad(rim(a,.345f),rim(b,.345f),rim(b,.305f),rim(a,.305f),black);
        }
        m.beam(at(.568f*d,.34f),at(.08f,.35f),.045f,0x838989);
        m.beam(at(.568f*d,.34f),at(d*.35f,.952f),.048f,black);
        V pedal=at(.152f*d*sinf(t),.37f+.155f*d*cosf(t),d*.139f);
        m.beam(pedal,at(.138f,.73f+.093f*d*cosf(t),d*.15f),.115f,pants[i%4]);
        m.beam(at(.138f,.73f+.093f*d*cosf(t),d*.15f),at(-.258f,.973f,d*.127f),.157f,pants[i%4]);
        m.beam(at(.058f,1.423f,d*.197f),at(.367f,1.029f,d*.277f),.114f,coat);
    }
    m.beam(at(.08f,.35f),at(-.35f,.952f),.055f,0xb55836);
    m.beam(at(-.35f,.919f),at(.35f,.919f),.045f,0xb55836);
    m.beam(at(.367f,1.03f,-.29f),at(.367f,1.03f,.29f),.043f,black);
    m.beam(at(-.267f,.974f),at(.07f,1.428f),.339f,coat);
    m.box(at(.166f,1.584f),{.234f,.259f,.216f},skin[i%4]);
    m.box(at(.122f,1.697f),{.321f,.121f,.252f},0xe7dbc5);
}
} // namespace chaintraffic

inline void addTraffic(Mesh& m,float seconds) {
    using namespace chaintraffic;
    static const Mesh east=bus(true),west=bus(false),sedan=cab(taxi);
    auto loop=[](float x,float len){return x-len*floorf(x/len)-len*.5f;};
    for(float s:{-1.f,1.f}) {
        // Even spacing and a shared speed keep riders in gaps between vehicles.
        constexpr float start[]={0,42,100,179,248,289,352,431};
        for(int i=0;i<8;++i) {
            float x=loop(seconds*(6.8f+.47f*s)+start[i]+128*s,486)*s;
            float yaw=s<0?PI:0;
            if(i==1||i==5) bicycle(m,{x,11.607f,s*2.45f},s,seconds*7.2f+i,i+(s>0));
            else m.append(i==3?(s>0?east:west):sedan,{x,11.613f,s*1.8f},yaw);
        }
        for(int i=0;i<8;++i) {
            float dir=i%2?1.f:-1.f;
            int id=i+(s<0?31:0);
            float x=loop((i/2)*99.f+9*sinf(3.14f*id*.47f)+seconds*1.31f*dir+s*39,396);
            walker(m,{x,11.8f,s*(bridgeWalk(x)+dir*.32f)},id,seconds*5.31f+i,dir);
        }
    }
}
} // namespace scene
