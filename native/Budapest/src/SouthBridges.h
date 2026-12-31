#pragma once
#include "Geometry.h"
#include "Tram.h"
#include "BridgeEnds.h"

namespace scene {
namespace crossings {
constexpr float location[]={-1650,2770,1760};
constexpr C green=0x416e45,bright=0x8bb27a,shade=0x274b31,gold=0xe8b04b,
            orange=0xe5c066,metal=0x919995,slate=0x333d42,lamp=0xffe2a4;
inline void strap(Mesh& m,V a,V b,float thickness,C c,float glow) {
    V w=norm(cross(b-a,{0,0,1}))*(thickness*.5f);
    m.quad(a-w,b-w,b+w,a+w,c,glow);
}

// Faceted rivet heads on the exposed face of a plate.
inline void stud(Mesh& m,V p,V axis,float r) {
    V u{0,r,0},v=cross(axis,u),tip=p+axis*(.62f*r);
    m.tri(p-u,p-v,tip,bright,.28f);
    m.tri(p-v,p+u,tip,0x9ebca0,.29f);
    m.tri(p+u,p+v,tip,0x9ebca0,.25f);
    m.tri(p+v,p-u,tip,shade,.19f);
}

inline void footing(Mesh& m,float x,float w,float depth) {
    for(int i=0;i<7;++i) {
        float y=-1.4f+i*1.38f;
        C stone=i==0?0x777268:(i%2?0xb7ab97:0xc7b9a3);
        float h=w-i*.07f;
        m.box({x,y+.695f,0},{2*h,1.39f,depth*2},stone,.09f);
        for(float s:{-1.f,1.f}) for(int j=0;j<6;++j) {
            auto pt=[&](int k,float t) {
                return V{x+(h-t*.06f)*cosf(PI*k/6),y+t*1.38f,s*(depth+(h-t*.06f)*sinf(PI*k/6))};
            };
            m.quad(pt(j,0),pt(j+1,0),pt(j+1,1),pt(j,1),stone,.1f);
            if(i==6) m.tri(pt(j,1),pt(j+1,1),{x,y+1.38f,s*depth},stone,.1f);
        }
    }
    for(float s:{-1.f,1.f}) {
        for(float y:{.32f,6.96f,7.52f})
            m.cyl({x,y,s*depth},w+.064f,w+.12f,.18f,12,y<1?0x827966:0xb9af9c,.12f);
        for(float d:{-1.f,1.f}) for(int j=0;j<7;++j) {
            float y=.82f+j*.94f;
            m.box({x+d*(w-.048f*(y+1)),y,s*depth*.5f},{.1f,.056f,depth},0x817b70,.09f);
        }
    }
    m.box({x,7.88f,0},{2*w,.59f,depth*2+2.7f},0xe1d2b9,.11f);
}

inline void shared(Mesh& m,int bridge) {
    float w=bridge==2?10.2f:13.4f;
    C paint=bridge==0?orange:bridge==1?metal:green;
    // Split long beams at the elbow where Margaret Bridge changes bearing.
    auto deck=[&](V p,V size,C color,float power=0.f){
        int n=bridge==0&&size.x>100?72:1;
        float dx=size.x/n;
        for(int j=0;j<n;j++)
            m.box(p+V{(j+.5f)*dx-size.x*.5f,0,0},{dx,size.y,size.z},color,power);
    };
    deck({0,8.48f,0},{396,.79f,2*w},paint,.1f);
    deck({0,8.91f,0},{396,.18f,2*w},0x52545a);
    deck({0,9.012f,0},{396,.028f,6.51f},0x817d75);
    for(float s:{-1.f,1.f}) {
        float bank=bridge==0?(s<0?176.f:174.f):194.f;
        m.box({s*bank,4,0},{14,8.37f,2*w},0xb8aa91,.11f);
        for(float d:{-1.f,1.f}) {
            m.box({s*(bank-1),7.68f,d*w},{14.7f,.44f,.67f},0xd4c6ae,.13f);
            for(int i=0;i<5;++i)
                m.box({s*(bank-6),1.f+1.44f*i,d*w},{2.4f,1.39f,.85f},0xa99d89,.14f);
        }
        auto edgeDeck=[&](float y,float z,float len,float h,float depth,C col,float glow){
            if(bridge==0 && s<0){
                float half=len*.5f;
                for(float sign:{-1.f,1.f})
                    deck({sign*(half+4)*.5f,y,z},{half-4,h,depth},col,glow);
            } else deck({0,y,z},{len,h,depth},col,glow);
        };
        edgeDeck(9.045f,s*(w-1.32f),396,.22f,2.64f,0xb7b4a7,0);
        deck({0,8.57f,s*w},{395,.38f,.16f},paint,.21f);
        deck({0,9.026f,s*3.28f},{396,.035f,.1f},0xe5e0cc);
        for(float d:{-1.f,1.f}) {
            float z=1.65f*s+.718f*d;
            deck({0,9.035f,z},{462,.049f,.151f},slate);
            deck({0,9.059f,z},{462,.026f,.085f},0xabaeab);
        }
        deck({0,14.63f,s*1.65f},{462,.038f,.042f},slate);
        for(float h:{9.29f,10.14f,10.31f}) edgeDeck(h,(w-.13f)*s,394,.09f,.102f,paint,.13f);
        for(int i=-98;i<=98;++i) {
            float x=i*2.f,z=(w-.13f)*s;
            if(bridge==0 && s<0 && x>=-4 && x<4)continue;
            strap(m,{x,9.14f,z},{x,10.31f,z},.094f,paint,.13f);
            for(float d:{0.f,1.f}) {
                V a{x,9.3f+.78f*d,z},b{x+2,10.08f-.78f*d,z},h{0,.075f,0};
                m.quad(a,b,b+h,a+h,paint,.17f);
            }
            if(bridge==0) for(int k=1;k<5;++k){
                float bar=x+k*.4f;
                strap(m,{bar,9.29f,z},{bar,10.14f,z},.055f,paint,.13f);
            }
            if(i%2==0) m.box({x,8.6f,z+s*.244f},{.16f,.15f,.131f},lamp,2.4f);
        }
        for(int i=-18;i<=18;++i)
            if(bridge!=2) m.box({10.5f*i,9.016f,6.99f*s},{4.26f,.027f,.123f},0xe2dfd4);
        C post=bridge==0?0x324c45:paint;
        for(int i=-8;i<=8;++i) {
            float x=23.f*i;
            if((bridge==2 && abs(i)==4)||(bridge==0 && i==0 && s<0)) continue;
            float z=s*(w-2.47f);
            m.cyl({x,9.12f,z},.142f,.064f,6.5f,6,post,.14f);
            m.cyl({x,9.12f,z},.238f,.17f,1.15f,6,post,.16f);
            if(bridge==2){
                // Curled swan neck on the green Liberty Bridge lighting standard.
                auto neck=[&](int j){
                    float t=PI*j/12;
                    return V{x,15.38f+1.06f*sinf(t),z-s*(1.2f-1.2f*cosf(t))};
                };
                for(int j=0;j<12;j++)m.beam(neck(j),neck(j+1),.08f,post,.16f);
            }else m.beam({x,14.68f,z},{x,15.38f,z-2.4f*s},.094f,post);
            m.beam({x,15.39f,z},{x,15.39f,z-2.4f*s},.09f,post);
            m.cyl({x,15.17f,z-2.4f*s},.247f,.12f,.225f,7,post,.19f);
            m.cyl({x,15.02f,z-2.4f*s},.127f,.225f,.15f,7,lamp,2.27f);
            if(bridge!=1) {
                m.cyl({x,15.56f,z},.18f,.09f,.346f,6,post,.2f);
                m.sphere({x,16.08f,z},{.205f,.26f,.205f},6,4,lamp,2.47f);
                m.cyl({x,16.29f,z},.215f,.028f,.288f,6,post,.22f);
            }
            if(bridge!=1) {
                for(float y:{10.32f,14.72f,15.44f})
                    m.cyl({x,y,z},.18f,.133f,.15f,6,post,.28f);
                for(int j=0;j<9;++j) {
                    auto scroll=[&](float t){
                        float r=.39f-.032f*t;
                        return V{x,14.98f+r*cosf(.69f*t),z-s*(.68f+r*sinf(.69f*t))};
                    };
                    V a=scroll(j),b=scroll(j+1),u=norm(cross(b-a,{1,0,0}))*.031f;
                    m.quad(a-u,b-u,b+u,a+u,post,.25f);
                }
            }
            if(s>0) m.beam({x,14.69f,-z},{x,14.69f,z},.037f,slate);
        }
    }
}

inline void islandApproach(Mesh& m) {
    // The elbow fans out upstream under geo::margit. Taper these local
    // sections so the mapped road remains 12 m wide, ending at (11,-1806).
    auto point=[](float t,float side,float y=0.f){
        float centre=std::lerp(-.36f,-4.39f,t)-.81f*t*(1-t);
        float width=std::lerp(3.61f,2.36f,t)-.39f*t*(1-t);
        return V{centre+side*width,9.03f-3.98f*t+y,-11.f-49*t};
    };
    for(int j=0;j<24;j++){
        float t=j/24.f,u=(j+1)/24.f;
        auto strip=[&](float a,float b,float y,float h,C c){
            m.quad(point(t,a,y),point(t,b,h),point(u,b,h),point(u,a,y),c);
        };
        strip(-1,1,0,0,0x52545a);
        strip(1,-1,-.75f,-.75f,orange);
        for(float side:{-1.f,1.f}){
            strip(.61f*side,side,.12f,.12f,0xb7b4a7);
            strip(.61f*side,.61f*side,0,.12f,0xb7b4a7);
            strip(side,side,-.75f,.12f,orange);
            for(float y:{.37f,1.19f})m.beam(point(t,side,y),point(u,side,y),.105f,orange,.16f);
            m.beam(point(t,side,.12f),point(t,side,1.19f),.11f,orange);
            m.beam(point(t,side,.37f),point(u,side,1.19f),.061f,orange);
            if(j<16){
                auto rib=[&](float q){float v=3*q-1;return point(q,side*.96f,-.98f-2.38f*v*v);};
                m.beam(rib(t),rib(u),.45f,orange,.18f);
                m.beam(rib(t),point(t,side*.96f,-.6f),.17f,orange);
            }
        }
    }
    m.box(point(16/24.f,0,-4.1f),{5.4f,7.0f,4},0xb7ab97);
}

inline void margaret(Mesh& m) {
    // Shore abutments, five river piers and six arches. The centre pier
    // carries both arms of the elbow and the island approach.
    constexpr float xs[]={-172,-121,-63,0,62,119,170};
    islandApproach(m);
    for(int i=1;i<=5;i++) {
        float x=xs[i];
        footing(m,x,x==0?5.55f:3.55f,12.86f);
        for(float s:{-1.f,1.f}) {
            if(x==0 && s<0)continue;
            V p{x,8.84f,s*(x==0?16.f:14.f)};
            m.box(p,{4.62f,1.29f,3.12f},0xd1bca0,.23f);
            m.box(p+V{0,.79f,0},{4.97f,.34f,3.46f},0xe2d1ba,.28f);
            m.cyl(p+V{0,.95f,0},1.03f,.72f,1.53f,8,0xd2bf9f,.22f);
            m.cyl(p+V{0,2.47f,0},.91f,.92f,.17f,8,0xe5d5bb,.26f);
            // Stone winged figure seated against the cutwater.
            constexpr C limestone=0xe1d2b9;
            V seat=p+V{0,-2.52f,s*2.28f};
            m.box(seat,{2.32f,.36f,1.36f},0xb9a687,.19f);
            m.cyl(seat+V{0,.12f,0},.77f,.42f,1.24f,8,limestone,.19f);
            m.sphere(seat+V{0,1.62f,s*.08f},{.34f,.412f,.35f},7,4,limestone,.22f);
            for(float d:{-1.f,1.f}) {
                m.rod(seat+V{.84f*d,0,0},seat+V{.84f*d,0,s*.78f},.39f,8,limestone,.23f);
                m.rod(seat+V{.84f*d,0,s*.77f},seat+V{.84f*d,0,s*.85f},.19f,7,0xa59680,.16f);
                m.beam(seat+V{d*.34f,1.12f,0},seat+V{d*.76f,.43f,s*.58f},.213f,limestone,.22f);
                m.beam(seat+V{d*.22f,.51f,s*.44f},seat+V{d*.23f,-.58f,s*.91f},.32f,limestone,.19f);
                for(int j=0;j<6;++j)
                    m.beam(seat+V{d*.32f,.83f,-s*.16f},seat+V{d*(1.77f-.16f*j),1.26f+.225f*j,-s*.41f},.182f,limestone,.21f);
            }
            m.cyl(p+V{0,2.6f,0},.52f,.25f,.62f,8,limestone,.22f);
            m.sphere(p+V{0,3.38f,0},{.327f,.39f,.327f},6,4,lamp,2.1f);
            m.cyl(p+V{0,3.69f,0},.35f,.052f,.33f,8,orange,.25f);
        }
    }
    for(int i=0;i<6;++i) {
        float start=xs[i],end=xs[i+1];
        for(float side:{-1.f,1.f}) {
            auto arch=[&](int j,float y,float z) {
                float f=j/24.f;
                return V{start+(end-start)*f,7.97f-4.11f*powf(fabsf(2*f-1),2.5f)+y,z*side};
            };
            for(int j=0;j<24;++j) {
                for(float z:{12.56f,4.35f}) {
                    m.beam(arch(j,0,z),arch(j+1,0,z),.603f,orange,.23f);
                    m.beam(arch(j,-.29f,z),arch(j+1,-.29f,z),.139f,0xffda8a,.49f);
                }
                V a=arch(j,0,12.56f),b=arch(j+1,0,12.56f);
                strap(m,a,{a.x,8.48f,a.z},.204f,orange,.25f);
                strap(m,a,{b.x,8.48f,b.z},.159f,orange,.26f);
                if(a.y<7.35f) strap(m,b,{a.x,8.48f,a.z},.159f,orange,.26f);
                m.beam(a+V{0,.27f,side*.29f},b+V{0,.27f,side*.29f},.143f,0xffda92,.29f);
                m.beam({a.x,8.09f,a.z},{a.x,7.78f,13.49f*side},.19f,orange,.22f);
                if(side>0) m.beam(a,{a.x,a.y,-a.z},.18f,orange,.16f);
                m.box(a+V{0,0,side*.33f},{.141f,.15f,.134f},lamp,1.92f);
            }
        }
    }
}

// Petőfi Bridge has low piers. The stone stops under the steel and one small
// block carries each of the four trusses, so the lattice stays visible.
inline void lowFooting(Mesh& m,float x,float w,float depth) {
    constexpr C course[]={0x777268,0xb7ab97,0xc7b9a3,0xb7ab97};
    for(int i=0;i<4;++i) {
        const float y=-1.4f+i*1.31f,h=w-i*.09f;
        m.box({x,y+.655f,0},{2*h,1.31f,depth*2},course[i],.09f);
        for(float s:{-1.f,1.f}) for(int j=0;j<8;++j) {
            auto pt=[&](int k,float t) {return V{x+(h-t*.06f)*cosf(PI*k/8),y+t*1.31f,s*(depth+(h-t*.06f)*sinf(PI*k/8))};};
            m.quad(pt(j,0),pt(j+1,0),pt(j+1,1),pt(j,1),course[i],.1f);
        }
    }
    // Coping, with the same rounded ends.
    const float r=w-.08f;
    m.box({x,3.94f,0},{2*r,.2f,depth*2},0xe1d2b9,.11f);
    for(float s:{-1.f,1.f}) for(int j=0;j<8;++j) {
        auto pt=[&](int k,float y) {return V{x+r*cosf(PI*k/8),y,s*(depth+r*sinf(PI*k/8))};};
        m.quad(pt(j,3.84f),pt(j+1,3.84f),pt(j+1,4.04f),pt(j,4.04f),0xe1d2b9,.11f);
        m.tri(pt(j,4.04f),pt(j+1,4.04f),{x,4.04f,s*depth},0xd4c6ae,.11f);
    }
    for(float z:{-12.f,-4.6f,4.6f,12.f}) {
        m.box({x,4.12f,z},{2.3f,.18f,1.5f},0xc7b9a3,.1f);
        m.box({x,4.24f,z},{1.5f,.12f,.96f},slate,.1f);
    }
}
inline void petofi(Mesh& m) {
    constexpr float pier=76.95f;
    for(float s:{-1.f,1.f}) lowFooting(m,pier*s,4.45f,12.56f);
    for(float z:{-12.f,-4.6f,4.6f,12.f}) {
        for(int i=-48;i<48;++i) {
            auto p=[&](int j) {
                // Pin the lowest truss joint to each bearing without shortening the approaches.
                float u=abs(j)<=20?abs(j)/20.f:1.f-(abs(j)-20)/28.f;
                float x=abs(j)<=20?u*pier:pier+(1-u)*(189.6f-pier);
                float sag=abs(j)<=20?powf(u,10.f):u*u;
                return V{j<0?-x:x,6.45f-2.03f*sag,z};
            };
            V a=p(i),b=p(i+1),c{a.x,8.37f,z},d{b.x,8.37f,z};
            m.beam(a,b,.36f,metal,.12f);
            strap(m,a,c,.214f,metal,.1f);
            if(i%2) strap(m,a,d,.34f,metal,.08f);
            else strap(m,b,c,.34f,metal,.08f);
            if(fabsf(z)>10) {
                float side=z/12;
                V lip{0,-.19f,0};
                m.prism((a+b)*.5f+lip,(b-a)*.5f,{0,.06f,0},{0,0,.365f},0xb8bcb7,.17f);
                m.beam(a,c,.22f,metal,.15f);
                m.beam(c,{a.x,7.88f,13.42f*side},.197f,metal,.17f);
                m.beam(a,{b.x,b.y,4.6f*side},.158f,metal,.13f);
                V q=a+V{0,0,side*.194f},u{.38f,0,0},h{0,.48f,0};
                m.quad(q-u,q+u,q+u*.43f+h,q-u*.43f+h,0xa1aaa7,.16f);
                for(float d:{-1.f,1.f}) stud(m,q+u*(d*.56f)+h*.24f,{0,0,side},.062f);
            }
            if(z==-12.f) m.beam(c,{a.x,8.37f,12},.233f,metal,.09f);
        }
    }
}

inline void turul(Mesh& m,V p) {
    constexpr C bronze=0x302f26;
    m.sphere(p+V{0,.19f,0},{.59f,.59f,.59f},12,7,gold,.51f);
    m.beam(p+V{.87f,1.2f,0},p+V{.825f,1.054f,0},.082f,gold,.31f);
    for(int i=-2;i<=2;++i)
        m.beam(p+V{-.18f,.94f,0},p+V{-1.19f,.48f,.137f*i},.153f,bronze,.16f);
    m.sphere(p+V{0,.94f,0},{.57f,.456f,.33f},9,5,bronze,.11f);
    m.sphere(p+V{.41f,1.3f,0},{.247f,.23f,.236f},8,4,bronze,.1f);
    m.beam(p+V{.5f,1.29f,0},p+V{.897f,1.19f,0},.113f,gold,.3f);
    for(float d:{-1.f,1.f}) {
        m.beam(p+V{0,.83f,.16f*d},p+V{-.17f,1.72f,1.75f*d},.39f,bronze,.17f);
        m.quad(p+V{-.58f,.78f,0},p+V{.25f,1.14f,0},
               p+V{.41f,1.89f,1.96f*d},p+V{-.77f,1.42f,1.91f*d},bronze,.2f);
        for(int j=0;j<6;++j) {
            V a=p+V{-.2f+.09f*j,1.61f,1.53f*d};
            V b=p+V{-.93f+.218f*j,1.91f+.174f*j,(2.68f+.05f*j)*d};
            m.beam(a,b,.151f,bronze,.13f);
        }
    }
}

inline void portal(Mesh& m,float x) {
    footing(m,x,4.5f,9.65f);
    constexpr float z=7.f;
    for(float s:{-1.f,1.f}) {
        float k=z*s;
        for(float f:{-1.f,1.f}) for(float d:{-1.f,1.f}) {
            float q=x+f*.82f,v=k+d*.75f;
            m.box({q,21.f,v},{.27f,24.f,.27f},green,.17f);
            for(int i=0;i<14;++i) {
                float a=i*1.7f+9.f;
                m.beam({q,a,v},{x-f*.82f,a+1.7f,v},.12f,bright,.12f);
                m.beam({q,a,v},{q,a+1.7f,k-d*.75f},.123f,green,.17f);
                strap(m,{q-.17f,a,v},{q+.17f,a,v},.24f,bright,.14f);
            }
            m.beam({q,34.8f,v},{x,40.f,k},.106f,green,.16f);
        }
        for(float d:{-1.f,1.f}) {
            for(int j=0;j<14;++j) {
                float y=9.34f+1.7f*j;
                m.box({x+d*.967f,y,k},{.11f,.189f,1.96f},bright,.19f);
                m.box({x,y,k+d*.907f},{2.f,.19f,.124f},green,.2f);
                for(float f:{-1.f,1.f}) {
                    stud(m,{x+1.025f*d,y,k+.804f*f},{d,0,0},.079f);
                    stud(m,{x+.82f*f,y,k+.973f*d},{0,0,d},.08f);
                }
            }
            for(float f:{-1.f,1.f}) {
                V base{x+d*.965f,34.86f,k+f*.946f};
                m.cyl(base,.267f,.129f,.784f,7,bright,.24f);
                m.cyl(base+V{0,.76f,0},.15f,.013f,.62f,7,gold,.36f);
                for(int j=0;j<6;++j) {
                    float r=.86f-.117f*j;
                    m.beam({x+d*r,35.24f+j*.71f,k+f*r},
                           {x-d*(r-.117f),35.95f+j*.71f,k+f*(r-.117f)},.094f,bright,.23f);
                }
            }
            m.rod({x,33.71f,k+d},{x,33.71f,k+d*1.21f},.78f,12,shade,.17f);
            m.rod({x,33.71f,k+d*1.21f},{x,33.71f,k+d*1.26f},.62f,12,gold,.34f);
            m.rod({x,33.71f,k+d*1.26f},{x,33.71f,k+d*1.29f},.51f,12,green,.23f);
            for(int j=0;j<8;++j) {
                float t=j*PI*.25f;
                m.beam({x,33.71f,k+d*1.31f},{x+.44f*cosf(t),33.71f+.44f*sinf(t),k+d*1.31f},.084f,gold,.34f);
            }
        }
        for(float y:{9.37f,25.9f,28.f,31.95f,32.65f,34.76f})
            m.box({x,y,k},{2.23f,.24f,2.16f},green,.21f);
        m.box({x,33.73f,k},{2.13f,1.99f,2.07f},green,.21f);
        for(float d:{-1.f,1.f}) {
            m.rod({x+d*.78f,33.72f,k},{x+d*1.21f,33.72f,k},.62f,10,bright,.23f);
            m.rod({x+d*1.21f,33.72f,k},{x+d*1.26f,33.72f,k},.41f,10,shade,.17f);
            m.rod({x+d*1.26f,33.72f,k},{x+d*1.28f,33.72f,k},.22f,9,gold,.44f);
        }
        m.cyl({x,34.74f,k},1.46f,.86f,1.01f,8,green,.21f);
        for(int j=0;j<6;++j)
            m.cyl({x,35.18f+j*.82f,k},1.03f-.15f*j,.98f-.15f*j,.12f,6,bright,.18f);
        m.cyl({x,39.69f,k},.42f,.43f,.31f,8,green,.25f);
        turul(m,{x,40.f,k});
    }
    for(float d:{-1.f,1.f}) {
        float a=x+d*.76f;
        m.beam({a,27.82f,-z},{a,27.82f,z},.42f,green,.22f);
        auto curve=[&](int i) {
            float u=i/12.f-1;
            return V{a,22.5f+3.68f*sqrtf(std::max(0.f,1-u*u)),z*u};
        };
        for(int i=0;i<24;++i) {
            V p=curve(i),q=curve(i+1);
            m.beam(p,q,.34f,green,.2f);
            if(i%2==0) {
                m.beam(p,{a,27.74f,q.z+.58f},.165f,bright,.17f);
                m.beam(curve(i+2),{a,27.74f,q.z-.58f},.165f,green,.17f);
            }
            float h=29.11f+.02f*(i-12)*(i-12);
            m.beam({a,27.96f,p.z},{a,h,p.z},.07f,green,.16f);
            m.beam({a,h,p.z},{a,29.11f+.02f*(i-11)*(i-11),q.z},.094f,green,.22f);
            m.box({a,h+.09f,p.z},{.13f,.16f,.13f},lamp,2.3f);
            // Small cast scrolls fill the rising balustrade above the portal.
            if(i>=2 && i<22 && (i<10 || i>13)){
                V origin{a+.072f*d,h-.52f,p.z+.29f};
                for(int j=0;j<12;++j){
                    auto curl=[&](int k,float inset){
                        float r=.305f-k*.018f-inset,t=k*.61f;
                        return origin+V{0,r*sinf(t),r*cosf(t)};
                    };
                    m.quad(curl(j,0),curl(j+1,0),curl(j+1,.057f),curl(j,.057f),green,.19f);
                }
                m.beam({a,h,p.z},{a,h+.35f,p.z},.058f,green,.24f);
                m.beam({a,h+.23f,p.z-.134f},{a,h+.23f,p.z+.134f},.056f,bright,.23f);
            }
        }
        for(float f:{-1.f,1.f}) {
            V base{a+d*.19f,28.14f,f*.72f};
            for(int j=0;j<16;++j) {
                auto spiral=[&](float t) {
                    float r=.77f-.041f*t;
                    return base+V{0,.75f+r*sinf(t*.45f),f*(.89f-r*cosf(t*.45f))};
                };
                m.beam(spiral(j),spiral(j+1),.111f,bright,.26f);
            }
            m.beam(base,base+V{0,.76f,f*.115f},.144f,bright,.22f);
            m.beam({a+.58f*d,28.02f,.565f*f},{a+.58f*d,29.34f,.565f*f},.093f,gold,.45f);
        }
        V crown{a,30.27f,0};
        m.beam(crown,crown+V{0,.58f,-.21f},.093f,gold,.56f);
        m.beam(crown+V{0,.336f,-.324f},crown+V{0,.46f,.053f},.091f,gold,.56f);
        m.sphere({a,28.63f,0},{.42f,.9f,.85f},12,6,shade,.24f);
        m.box({a+.47f*d,28.69f,0},{.129f,1.2f,1.05f},0xa03b2b,.35f);
        for(int i=0;i<3;++i) m.box({a+.55f*d,28.29f+.351f*i,.27f*d},{.082f,.118f,.44f},0xf0d7a5,.46f);
        m.box({a+.55f*d,28.68f,-.24f*d},{.092f,.83f,.083f},gold,.64f);
        for(int i=0;i<2;++i) m.box({a+.56f*d,28.69f+.23f*i,-.24f*d},{.08f,.082f,.31f},gold,.51f);
        m.cyl({a,29.35f,0},.5f,.403f,.65f,8,gold,.49f);
        m.cyl({a,30.f,0},.39f,.044f,.277f,8,gold,.59f);
    }
}

// The road ends of Liberty Bridge: a stone end wall round each truss and
// handrail. Pest also has the iron gate and the two toll houses.
inline void tollHouse(Mesh& m,V p) {
    constexpr C wall=0xd9c9a6,stone=0xc7b9a3,plinth=0x9d9282,roof=0x5b8f7c,wood=0x5a4030,glass=0x26343c;
    constexpr float w=2.45f,d=1.85f,h=3.7f;
    m.box(p+V{0,.28f,0},{2*w+.3f,.56f,2*d+.3f},plinth,.05f);
    m.box(p+V{0,.5f+h*.5f,0},{2*w,h,2*d},wall,.06f);
    for(float a:{-1.f,1.f})for(float b:{-1.f,1.f})for(int i=0;i<7;i++)
        m.box(p+V{a*(w-.18f),.82f+i*.5f,b*(d-.18f)},{i%2?.5f:.62f,.44f,i%2?.62f:.5f},stone,.07f);
    m.box(p+V{0,h+.62f,0},{2*w+.62f,.26f,2*d+.62f},stone,.08f);
    m.box(p+V{0,h+.4f,0},{2*w+.3f,.18f,2*d+.3f},stone,.08f);
    // Arched openings, one on each long side and two on each short side.
    auto arch=[&](V c,V r,V out,float half,float sill,float spring,C fill){
        auto rim=[&](int k,float g){float t=PI*k/8;return c+r*(-(half+g)*cosf(t))+V{0,spring+(half+g)*sinf(t),0};};
        const V lift=out*.03f,proud=out*.09f;
        bridgeends::quad(m,c-r*half+V{0,sill,0}+lift,c+r*half+V{0,sill,0}+lift,c+r*half+V{0,spring,0}+lift,c-r*half+V{0,spring,0}+lift,out,fill,.02f);
        for(int k=0;k<8;k++){
            V a=rim(k,0),b=rim(k+1,0),q=c+V{0,spring,0};
            bridgeends::quad(m,a+lift,b+lift,q+lift,q+lift,out,glass,.02f);
            bridgeends::quad(m,a+proud,b+proud,rim(k+1,.17f)+proud,rim(k,.17f)+proud,out,stone,.08f);
        }
        for(float e:{-1.f,1.f})
            bridgeends::quad(m,c+r*(e*half)+V{0,sill,0}+proud,c+r*(e*(half+.17f))+V{0,sill,0}+proud,c+r*(e*(half+.17f))+V{0,spring,0}+proud,c+r*(e*half)+V{0,spring,0}+proud,out,stone,.08f);
    };
    for(float s:{-1.f,1.f}){
        arch(p+V{0,0,s*d},{1,0,0},{0,0,s},.62f,.56f,2.5f,wood);
        for(float x:{-1.45f,1.45f})arch(p+V{x,0,s*d},{1,0,0},{0,0,s},.36f,1.5f,2.6f,glass);
        for(float z:{-.75f,.75f})arch(p+V{s*w,0,z},{0,0,1},{s,0,0},.42f,1.35f,2.6f,glass);
    }
    // A hipped copper roof with a small ridge and lamp.
    const float y=h+.75f,W=w+.36f,D=d+.36f,top=y+1.45f;
    V a=p+V{-W,y,-D},b=p+V{W,y,-D},c=p+V{W,y,D},e=p+V{-W,y,D},u=p+V{-.75f,top,0},v=p+V{.75f,top,0};
    bridgeends::quad(m,a,b,v,u,{0,.6f,-1},roof,.05f);
    bridgeends::quad(m,e,c,v,u,{0,.6f,1},roof,.05f);
    m.tri(b,v,c,roof,.05f);m.tri(a,e,u,roof,.05f);
    m.box(p+V{0,top+.05f,0},{1.72f,.16f,.2f},0x3f6b5c,.05f);
    for(float x:{-.75f,.75f}){
        m.cyl(p+V{x,top,0},.11f,.04f,.75f,6,gold,.3f);
        m.sphere(p+V{x,top+.78f,0},{.1f,.1f,.1f},6,4,gold,.4f);
    }
}
inline void libertyEnds(Mesh& m) {
    constexpr bridgeends::Stone stone{0xb8aa91,0xc7b9a3,0x7d7364,0x8a8072,0xe1d2b9,.1f};
    for(float e:{-1.f,1.f})for(float s:{-1.f,1.f}){
        // The block that the truss dies into.
        m.box({e*192.7f,10.35f,s*7},{2.1f,2.9f,1.9f},stone.face,.1f);
        for(float y:{9.75f,10.55f})m.box({e*192.7f,y,s*7},{2.13f,.05f,1.93f},stone.joint,.1f);
        m.box({e*192.7f,11.9f,s*7},{2.4f,.26f,2.2f},stone.trim,.12f);
        m.box({e*192.7f,9.14f,s*7},{2.3f,.5f,2.1f},stone.light,.1f);
        // The end wall follows the handrail and closes with a lamp post.
        bridgeends::parapet(m,e<0?-198.4f:189.6f,e<0?-189.6f:198.4f,9.02f,s*10.52f,stone);
        const V post{e*198.05f,10.55f,s*10.52f};
        m.cyl(post,.16f,.1f,1.5f,8,green,.16f);
        m.sphere(post+V{0,1.78f,0},{.27f,.31f,.27f},8,5,lamp,2.47f);
        m.cyl(post+V{0,2.06f,0},.2f,.03f,.25f,8,green,.2f);
    }
    // Iron gate over the Pest road. The beam clears the tram wires at 14.63 m.
    const float x=192.7f;
    for(float s:{-1.f,1.f}){
        for(float a:{-.55f,.55f})for(float b:{-.5f,.5f})m.box({x+a,14.1f,s*7+b},{.17f,4.2f,.17f},green,.17f);
        for(int i=0;i<4;i++)for(float b:{-.5f,.5f}){
            m.beam({x-.55f,12.05f+i,s*7+b},{x+.55f,13.05f+i,s*7+b},.09f,bright,.14f);
            m.beam({x+.55f,12.05f+i,s*7+b},{x-.55f,13.05f+i,s*7+b},.09f,green,.14f);
        }
        m.box({x,16.3f,s*7},{1.5f,.24f,1.4f},green,.2f);
        m.cyl({x,16.4f,s*7},.5f,.09f,.95f,8,green,.2f);
        m.sphere({x,17.5f,s*7},{.23f,.23f,.23f},8,5,gold,.45f);
    }
    for(float a:{-.45f,.45f}){
        auto arc=[&](int k,float lift){float z=-7+14.f*k/14,u=z/7;return V{x+a,15.35f+lift+1.15f*(1-u*u)*(lift>0?1.f:.55f),z};};
        for(int k=0;k<14;k++){
            m.beam(arc(k,0),arc(k+1,0),.2f,green,.2f);
            m.beam(arc(k,.7f),arc(k+1,.7f),.2f,green,.2f);
            m.beam(arc(k,k%2?.7f:0),arc(k+1,k%2?0:.7f),.1f,bright,.18f);
        }
    }
    m.cyl({x,17.15f,0},.55f,.4f,.5f,8,gold,.45f);
    m.sphere({x,17.85f,0},{.3f,.3f,.3f},8,5,gold,.5f);
    for(float s:{-1.f,1.f})tollHouse(m,{206.5f,9.02f,s*15.f});
}
inline void liberty(Mesh& m) {
    libertyEnds(m);
    constexpr float pier=87.74f;
    for(float s:{-1.f,1.f}) {
        portal(m,s*pier);
        float z=s*7;
        for(int j=-48;j<48;++j) {
            auto top=[&](int q){
                // Each tower sits at a panel joint, with 22 centre and 26 shore panels per side.
                float t=abs(q)<=22?abs(q)/22.f:(48-abs(q))/26.f;
                float r=abs(q)<=22?pier*t:192.f-(192.f-pier)*t;
                float x=q<0?-r:r;
                return V{x,10.41f+17.41f*t*t,z};
            };
            V a=top(j),b=top(j+1);
            V c{a.x,8.7f,z},d{b.x,8.7f,z};
            V u=norm(V{a.y-b.y,b.x-a.x,0});
            m.prism((a+b)*.5f,(b-a)*.5f,u*.37f,{0,0,.68f},green,.24f);
            // The top plate reads much lighter than the shaded lattice web.
            V cap=u*.381f,v{0,0,.67f};
            m.quad(a+cap-v,b+cap-v,b+cap+v,a+cap+v,0x82a878,.21f);
            for(int k=-2;k<=2;k++){
                V seam=u*.391f+V{0,0,.215f*k},width{0,0,.017f};
                m.quad(a+seam-width,b+seam-width,b+seam+width,a+seam+width,shade,.14f);
            }
            for(float f:{-1.f,1.f}) {
                V k{0,0,.55f*f};
                m.beam(a+k+u*.37f,b+k+u*.37f,.126f,bright,.26f);
                m.beam(c+k,a+k,.285f,green,.18f);
                strap(m,c+k,b+k,.21f,green,.16f);
                strap(m,d+k,a+k,.181f,shade,.12f);
                V outside{0,0,.702f*f};
                V plate=a+outside,along=norm(b-a)*.37f;
                m.quad(plate-along-u*.39f,plate+along-u*.39f,
                       plate+along+u*.39f,plate-along+u*.39f,bright,.19f);
                for(float d1:{-1.f,1.f}) for(float d2:{-1.f,1.f})
                    stud(m,plate+along*(.71f*d1)+u*(.269f*d2),{0,0,f},.068f);
                m.beam(a+outside-u*.349f,b+outside-u*.349f,.112f,shade,.17f);
                V foot=c+outside+V{0,.46f,0};
                m.tri(foot-V{.68f,0,0},foot+V{.68f,0,0},foot+V{0,1.14f,0},green,.21f);
                int n=std::max(1,int((a.y-c.y)/1.36f));
                for(int i=0;i<n;++i) {
                    V p=lerp(c,a,float(i)/n),q=lerp(c,a,(i+1.f)/n);
                    V u{.046f,0,0}; m.quad(p+k-u,q-k-u,q-k+u,p+k+u,bright,.14f);
                    strap(m,p+k-V{.19f,0,0},p+k+V{.19f,0,0},.15f,bright,.18f);
                }
            }
            m.box(a+V{0,.49f,0},{.229f,.169f,.215f},lamp,2.36f);
            m.beam(c,d,.62f,green,.19f);
        }
    }
}
} // namespace crossings

inline void buildCrossings(Mesh& m) {
    for(int i=0;i<3;++i) {
        Mesh part;
        crossings::shared(part,i);
        if(i==0) crossings::margaret(part);
        else if(i==1) crossings::petofi(part);
        else crossings::liberty(part);
        m.append(part,{0,0,crossings::location[i]});
    }
}

inline V crossingTram(int bridge,int route,float seconds) {
    float s=route==4?1.f:-1.f;
    float travel=seconds*(bridge==2?7.1f:8.64f)+228.f+(bridge==1?46.f:-19.f)+s*24;
    float x=travel-456.f*floorf(travel/456.f)-228.f;
    return {s*x,9.075f,crossings::location[bridge]+s*1.65f};
}
namespace crossings {
namespace combino {
constexpr C paint=0xffb920, black=0x191d22, seal=0x292c30, trim=0x43484b, silver=0x979997;
constexpr C pane=0x414f50, skyPane=0x65787d; // Tram glass in Facades.metal.
constexpr float nose=26.995f, endWall=25.40f;

// A pleated fabric tunnel over the hinge. Alternate the shallow and deep joints.
inline void joint(Mesh& m,float z,float width) {
    int count=width>1?16:8;
    for(int i=0;i<2*count;i++){
        float a=z-width*.5f+width*i/(2*count),b=a+width/(2*count);
        float x=i%2?1.157f:1.065f,y=2.222f-x;
        for(float d:{-1.f,1.f}){
            m.quad({d*x,.282f,a},{d*y,.282f,b},{d*y,3.28f,b},{d*x,3.28f,a},
                   i%2?0x757572:trim);
        }
        m.quad({-x,2.15f+x,a},{x,2.15f+x,a},{y,2.15f+y,b},{-y,2.15f+y,b},trim);
    }
}

inline void collector(Mesh& m,float d) {
    float z=11.97f*d;
    m.box({0,3.36f,z},{1.41f,.14f,1.86f},trim);
    V pivot{0,3.51f,z},knee{0,4.48f,z-1.54f*d};
    m.beam(pivot,knee,.099f,seal);
    m.beam({0,3.51f,z+.19f*d},knee+V{0,.09f,0},.041f,trim);
    for(float q:{-1.f,1.f}) {
        m.box({q*.46f,3.485f,z},{.13f,.14f,.15f},0x785b49);
        m.beam(knee,{q*.51f,5.446f,z},.05f,seal);
        m.beam({q*.51f,5.446f,z-.127f},{q*.51f,5.446f,z+.127f},.068f,trim);
        m.beam({q*.676f,5.5f,z},{q*.927f,5.332f,z},.038f,seal);
        m.beam({-.714f,5.5f,z+.082f*q},{.714f,5.5f,z+.082f*q},.068f,black);
    }
}

inline void cab(Mesh& m,float d,int route,const char32_t* number,const char32_t* dest,const char32_t* fleet) {
    auto at=[=](float x,float y,float z){return V{d*x,y,d*(nose+z)};};
    // The shallow bow in plan continues across the raked windshield.
    auto front=[&](float x,float y,float depth=0.f) {
        float inset=.18f*x*x+.245f*std::max(0.f,y-1.36f);
        return at(x,y,depth-inset);
    };
    auto width=[](float y){return 1.022f-.054f*std::max(0.f,y-1.36f);};
    auto patch=[&](float x,float y,float w,float h,float z,C color,float glow=0.f){
        m.quad(front(x-w/2,y-h/2,z),front(x+w/2,y-h/2,z),
               front(x+w/2,y+h/2,z),front(x-w/2,y+h/2,z),color,glow);
    };
    auto mask=[&](float y,float h,float lower,float upper,C color,float glow=0.f) {
        for(int i=-5;i<5;i++){
            float u=i*.2f,v=u+.2f;
            m.quad(front(width(y)*u,y,lower),front(width(y)*v,y,lower),
                   front(width(h)*v,h,upper),front(width(h)*u,h,upper),color,glow);
        }
    };
    mask(.185f,.253f,-.118f,-.06f,0xe89c17,.07f);
    mask(.253f,.584f,-.06f,-.033f,paint,.11f);
    mask(.584f,.636f,-.033f,.095f,trim);
    mask(.636f,.725f,.095f,.095f,seal);
    mask(.725f,.764f,.095f,0,trim);
    mask(.764f,1.36f,0,0,paint,.13f);
    mask(1.36f,1.398f,0,0,black);
    mask(2.804f,3.238f,0,0,black);
    mask(3.238f,3.293f,0,-.089f,seal);
    // Recessed glass behind driver and dashboard, with an upper reflecting pane.
    m.box(at(0,1.97f,-1.555f),{2.36f,1.72f,.075f},pane,.155f);
    m.box(at(0,1.298f,-.575f),{1.826f,.215f,.612f},seal);
    m.box(at(0,1.395f,-.602f),{.821f,.141f,.279f},trim);
    m.box(at(0,1.48f,-1.314f),{.49f,.777f,.133f},0x27303a);
    if(d>0)trams::rider(m,at(0,1.217f,-1.047f),route+3,0,true);
    for(int i=-5;i<5;i++){
        float a=i*.2f,b=a+.2f;
        auto edge=[&](float u){float y=2.303f-.161f*u*u;return front(u*width(y),y);};
        m.quad(edge(a),edge(b),front(b*width(2.804f),2.804f),front(a*width(2.804f),2.804f),skyPane,.141f);
        m.quad(front(a*width(3.293f),3.293f,-.089f),front(b*width(3.293f),3.293f,-.089f),
               at(b*1.124f,3.30f,endWall-nose),at(a*1.124f,3.30f,endWall-nose),trim);
    }
    // Conform individual lettering strokes to the mask so that the board
    // doesn't project like a flat box past the ends of the windscreen.
    auto print=[&](float x,float y,const char32_t* text,float w,float h,C color,float glow){
        size_t begin=m.v.size();
        trams::display(m,{x,y,0},{0,0,1},text,w,h,color,glow,false);
        for(size_t i=begin;i<m.v.size();i++){
            Vertex& v=m.v[i];
            v.p=front(v.p.x,v.p.y,.019f);
            v.n={0,0,d};
        }
    };
    print(-.732f,3.021f,number,.236f,.374f,0xffaf39,1.37f);
    print(.116f,3.017f,dest,1.563f,.243f,0xffaf39,1.34f);
    patch(0,1.062f,.013f,.59f,.008f,0x986e28);
    print(-.434f,.907f,fleet,.521f,.21f,black,0);
    print(-.365f,1.221f,U"BUDAPEST",.582f,.087f,seal,0);
    print(.278f,1.208f,U"BKK",.232f,.091f,black,0);
    for(int i=0;i<3;i++)patch(.507f,1.234f-i*.024f,.185f-i*.02f,.014f,.009f,0x94682f);
    for(float q:{-1.f,1.f}){
        // Each cheek rolls from the mask into the straight-sided body.
        auto cheek=[&](float u,float y){
            float off=y<=.185f?-.118f:y<=.253f?-.06f:y<=.584f?-.033f:y>=3.293f?-.089f:0;
            V a=front(q*width(y),y,off),b=at(q*(y>=3.293f?1.124f:1.2f),y,endWall-nose);
            return lerp(a,b,u)+V{d*q*.19f*u*(1-u),0,0};
        };
        auto strip=[&](float a,float b,C color,float glow=0.f){
            for(int j=0;j<3;j++){
                float u=j/3.f,v=(j+1)/3.f;
                m.quad(cheek(u,a),cheek(v,a),cheek(v,b),cheek(u,b),color,glow);
            }
        };
        strip(.185f,.253f,0xe89c17,.065f);
        strip(.253f,.706f,paint,.106f);
        strip(.706f,.732f,seal);
        strip(.732f,1.36f,paint,.135f);
        strip(1.36f,2.694f,paint,.135f);
        strip(2.694f,2.896f,seal);
        strip(2.896f,3.095f,paint,.14f);
        strip(3.095f,3.293f,paint,.14f);
        auto side=[&](float u,float y,float lift){
            V p=cheek(u,y);p.x+=q*d*lift;return p;
        };
        auto sidePane=[&](float u,float v,float y,float h,float rise,float lift,C color,float glow=0.f) {
            m.quad(side(u,y+rise,lift),side(v,y,lift),side(v,h,lift),side(u,h,lift),color,glow);
        };
        sidePane(.074f,.939f,1.064f,2.614f,.219f,.034f,black);
        sidePane(.123f,.895f,1.131f,1.694f,.197f,.043f,pane,.162f);
        sidePane(.123f,.895f,1.742f,2.077f,0,.043f,0x465153,.165f);
        sidePane(.123f,.895f,2.126f,2.545f,0,.043f,skyPane,.14f);
        V mirror=at(q*1.361f,2.389f,-.595f);
        m.beam(side(.598f,2.793f,0),mirror+V{0,.221f,0},.085f,seal);
        m.rod(mirror-V{0,.212f,0},mirror+V{0,.212f,0},.104f,8,black);
        m.box(mirror-V{0,0,d*.094f},{.129f,.354f,.015f},skyPane,.14f);
        m.beam(front(q*.989f,1.359f),front(q*.914f,2.817f),.063f,black);
        // Indicator, headlight and red tail lamp in individual recessed cups.
        for(int i=0;i<3;i++){
            float x=q*(i==0?.915f:.883f),y=i==0?1.238f:i==1?1.096f:.892f;
            float r=i==0?.044f:i==1?.091f:.074f;
            bool on=i==(d>0?1:2);
            C lens=i==0?0xe2791f:i==1?(on?0xfff4d7:0x9ba3a2):(on?0xfe2814:0x83241e);
            m.rod(front(x,y,-.036f),front(x,y,.041f),r+.017f,12,seal);
            m.rod(front(x,y,.041f),front(x,y,.053f),r,12,lens,on?2.63f:.075f);
            patch(x-q*r*.21f,y+r*.41f,r*.49f,r*.186f,.070f,0xffecd6,on?2.88f:.15f);
        }
    }
    // Linked single-arm wiper parks on the driver's left.
    for(float x:{-.145f,-.084f})
        m.beam(front(x,1.381f,.052f),front(x-.579f,1.963f,.051f),.018f,seal);
    m.beam(front(-.647f,1.439f,.063f),front(-.821f,2.438f,.061f),.032f,black);
}

inline void module(Mesh& m,int i,float d,int route,const char32_t* number,
                   const char32_t* dest,const char32_t* fleet){
    constexpr float start[]={.395f,9.77f,18.24f},end[]={8.075f,17.45f,endWall};
    constexpr float pivot[]={4.235f,13.61f,22.08f};
    float a=start[i],b=end[i],center=(a+b)*.5f,len=b-a;
    trams::bogie(m,d*pivot[i],.30f);
    auto band=[&](float y,float w,float h,C c,float glow=0.f){
        m.box({0,y,d*center},{w,h,len},c,glow);
    };
    band(.304f,2.288f,.095f,trim);
    band(.669f,2.4f,.727f,paint,.119f);
    band(1.07f,2.394f,.087f,black);
    band(1.86f,1.092f,1.533f,pane,.187f);
    band(2.584f,2.399f,.096f,black);
    band(2.669f,2.398f,.076f,paint,.13f);
    band(2.795f,2.4f,.202f,seal);
    band(3.062f,2.398f,.332f,paint,.131f);
    band(3.253f,2.27f,.094f,0x949797);
    // Recess the air conditioning grilles behind the painted roof edges.
    float roof=d*(pivot[i]+(i==1?.54f:0.f));
    m.box({0,3.422f,roof},{1.663f,.244f,3.36f},silver);
    m.box({0,3.545f,roof},{1.528f,.018f,3.209f},trim);
    for(int k=-6;k<=6;k++){
        float z=roof+k*.244f;
        m.quad({-.737f,3.559f,z-.062f},{.737f,3.559f,z-.062f},
               {.737f,3.559f,z+.062f},{-.737f,3.559f,z+.062f},0x7a8282);
    }
    for(float q:{-1.f,1.f}){
        auto panel=[&](float z,float y,float w,float h,float x,C c,float glow=0.f){
            V p{x*q,y,d*z},u{0,0,w*.5f*q},v{0,h*.5f,0};
            m.quad(p+u-v,p-u-v,p-u+v,p+u+v,c,glow);
        };
        V high{q*1.135f,3.3f,0},low{q*1.199f,3.218f,0};
        m.quad(low+V{0,0,d*a},low+V{0,0,d*b},high+V{0,0,d*b},high+V{0,0,d*a},0xf5b537,.1f);
        // Deep box frame around the opening leaves room for rails and passengers.
        panel(center,2.501f,len,.046f,.685f,0xffefd6,.46f);
        panel(center,.674f,len-.032f,.016f,1.206f,0x805b25);
        panel(center,.338f,len-.032f,.033f,1.205f,0xd28b20);
        for(float z:{a,b}){
            float t=z==a?z+.07f:z-.07f;
            panel(t,1.832f,.14f,1.52f,1.198f,seal);
            panel(t,1.782f,.027f,2.931f,1.206f,trim);
            m.box({q*.858f,1.824f,d*t},{.67f,1.44f,.097f},seal);
        }
        auto door=[&](float z,bool accessible){
            panel(z,1.469f,1.643f,2.325f,1.211f,black);
            for(float side:{-1.f,1.f}){
                float f=z+.378f*side;
                panel(f,1.462f,.722f,2.237f,1.219f,paint,.13f);
                panel(f,1.526f,.536f,1.696f,1.227f,seal);
                panel(f,1.526f,.484f,1.638f,1.231f,pane,.162f);
                panel(f,2.157f,.484f,.376f,1.237f,skyPane,.12f);
                panel(f+.141f*side,1.556f,.026f,1.531f,1.242f,0x607775,.16f);
                if(accessible){
                    panel(f,1.389f,.179f,.198f,1.249f,0x35568a);
                    panel(f,1.435f,.043f,.05f,1.256f,0xeeeade);
                    panel(f,1.378f,.04f,.056f,1.256f,0xeeeade);
                    panel(f,1.351f,.107f,.028f,1.257f,0xeeeade);
                }
            }
            panel(z,.323f,1.595f,.047f,1.233f,silver);
            panel(z+.083f,1.204f,.085f,.133f,1.24f,0xdfdfd2);
            panel(z+.083f,1.301f,.081f,.055f,1.24f,0x2f4873);
            panel(z+.083f,1.085f,.08f,.081f,1.241f,0x4ca570,.492f);
        };
        float first=pivot[i]-2.415f,last=pivot[i]+2.415f;
        door(first,i==2);
        if(i==2)door(last,false);
        float cursor=first+.8215f;
        panel((a+first-.8215f)*.5f,1.812f,first-.8215f-a,1.545f,1.191f,pane,.122f);
        auto window=[&](float right,int j) {
            float z=(cursor+right)*.5f,w=right-cursor-.129f;
            int seed=route*17+i*47+j*29+int(d)*9+int(q)*3;
            for(float side:{-1.f,1.f}){
                float edge=z+side*(w*.5f+.033f);
                panel(edge,1.817f,.067f,1.461f,1.191f,black);
                panel(edge,.848f,.014f,.366f,1.206f,0xab7827);
                panel(edge,.467f,.072f,.029f,1.209f,0xaa7420);
                // Inner faces of the reveals catch low, oblique views.
                V p{q*1.187f,1.106f,d*edge},r{-q*.115f,0,0},v{0,1.433f,0};
                m.quad(p,p+r,p+r+v,p+v,trim);
            }
            panel(z,1.122f,w,.036f,1.186f,trim);
            panel(z,2.104f,w,.057f,1.191f,black);
            panel(z,2.334f,w,.413f,1.17f,seed%3?skyPane:0x74817e,.127f);
            panel(z+.051f,2.334f,.045f,.417f,1.188f,black);
            panel(z,2.48f,w,.025f,1.185f,0x899492,.07f);
            float post=z-.342f*w;
            m.box({q*.998f,1.795f,d*post},{.035f,1.429f,.035f},0x699183,.14f);
            float seat=z+.182f*(seed%3-1);
            panel(seat,1.212f,.491f,.218f,.794f,0x374e6a,.145f);
            if(seed%5 || j==1){
                bool standing=seed%4==0;
                float yaw=standing?-q*PI*.5f:seed%2?PI:0.f;
                trams::rider(m,{q*.856f,standing?1.304f:.889f+.036f*(seed%3),d*seat},seed,yaw);
            }
            if(i!=2 && j==2){
                trams::display(m,{q*1.198f,2.333f,d*z+q*(w*.5f-.118f)},{q,0,0},number,.22f,.325f,0xffb344,1.22f);
                trams::display(m,{q*1.199f,2.333f,d*z-q*.109f},{q,0,0},dest,w-.241f,.257f,0xffb344,1.22f);
                trams::display(m,{q*1.203f,.86f,d*z},{q,0,0},U"BUDAPEST",.856f,.122f,seal,0,false);
            }
            cursor=right;
        };
        window(pivot[i],0);
        window(last-.8215f,1);
        if(i!=2)window(b-.14f,2);
        else trams::display(m,{q*1.202f,2.791f,d*last},{q,0,0},fleet,.462f,.177f,0xeeeae3,.14f,false);
    }
}
} // namespace combino

inline Mesh train(int route,bool vintage,bool toSzell=false) {
    Mesh m;
    if(vintage){
        m.append(trams::ganz(U"47",toSzell?U"DEÁK FERENC TÉR":U"VÁROSHÁZ TÉR",5.55f),{},PI*.5f);
        return m;
    }
    const char32_t* number=route==4?U"4":U"6";
    const char32_t* dest=toSzell?U"SZÉLL KÁLMÁN TÉR":
                          route==4?U"ÚJBUDA-KÖZPONT":U"MÓRICZ ZS KÖRTÉR";
    const char32_t* fleet=route==4?U"2014":U"2036";
    Mesh t;
    combino::joint(t,0,.79f);
    for(float d:{-1.f,1.f}){
        combino::joint(t,d*8.9225f,1.695f);
        combino::joint(t,d*17.845f,.79f);
        for(int i=0;i<3;i++)combino::module(t,i,d,route,number,dest,fleet);
        combino::collector(t,d);
        combino::cab(t,d,route,number,dest,fleet);
    }
    m.append(t,{},PI*.5f);
    return m;
}
} // namespace crossings

inline void crossingTraffic(Mesh& m,float seconds) {
    static const Mesh services[3][2]={
        {crossings::train(4,false),crossings::train(6,false,true)},
        {crossings::train(4,false,true),crossings::train(6,false)},
        {crossings::train(47,true,true),crossings::train(47,true)}
    };
    for(int bridge=0;bridge<3;++bridge) for(int route:{4,6}) {
        V p=crossingTram(bridge,route,seconds);
        m.append(services[bridge][route==6],p,route==4?0:PI);
    }
}
} // namespace scene
