#pragma once
#include "Foliage.h"
#include "People.h"

namespace scene {
namespace hilltop {
constexpr C cream=0xebdaba,stone=0xd4c2a6,pale=0xf2e6cf,base=0xab9274,
    shadow=0x685548,slate=0x4b575c,gold=0xe7ad4c,glass=0x423c39,white=0xe7dcc6;
constexpr V y{0,1,0},x{1,0,0},z{0,0,1};

inline void crossTop(Mesh& m,V p,float k) {
    m.sphere(p,{.34f*k,.38f*k,.34f*k},7,4,gold,.63f);
    m.beam(p,p+y*(k*3.16f),k*.108f,gold,.67f);
    m.beam(p+(y*2-z*.84f)*k,p+(y*2+z*.84f)*k,k*.121f,gold,.67f);
}

// Barrel-vaulted opening. The spandrels stop at the intrados, leaving real
// lines of sight through the loggias, between columns and under the gate.
inline void arch(Mesh& m,V p,V across,float r,float h,float thick,bool closed=false) {
    V front=cross(y,across),q=p+y*h,n=front*(thick*.5f);
    float top=1.34f*r;
    for(float s:{-1.f,1.f}) {
        V c=p+across*(s*r);
        m.cyl(c,.179f*r,.143f*r,h,7,cream,.31f);
        m.cyl(c,.232f*r,.212f*r,.213f*r,7,stone,.28f);
        m.cyl(c+y*(h-.195f*r),.153f*r,.242f*r,.205f*r,7,pale,.4f);
    }
    if(closed) m.quad(p-across*r,p+across*r,q+across*r,q-across*r,glass,.23f);
    auto arc=[&](int i,float radius){return q+(across*cosf(i*PI/9)+y*sinf(i*PI/9))*radius;};
    for(int i=0;i<9;++i) {
        V a=arc(i,.87f*r),b=arc(i+1,.87f*r);
        m.quad(a-n,b-n,b+n,a+n,base,.15f);
        if(closed) m.tri(a,b,q,glass,.23f);
        for(float s:{-1.f,1.f}) {
            V d=n*s;
            m.quad(a+d,b+d,b+d+y*(q.y+top-b.y),a+d+y*(q.y+top-a.y),stone,.31f);
        }
        V d=n+front*.081f;
        m.quad(a+d,b+d,arc(i+1,1.07f*r)+d,arc(i,1.07f*r)+d,i%2?pale:cream,.43f);
    }
}
// Stagger joints on each face. Hash the block position so nearby courses
// differ in tone without consuming the city's random stream.
inline void courses(Mesh& m,V a,V b,float height,int rows) {
    constexpr C limestone[]={0xc5b29b,0xdac8ad,0xcebea9,0xd4c4ae,0xbeab95,0xd5bfa4,0xcdbba1};
    int cols=std::max(1,int(length(b-a)/1.38f));
    unsigned seed=unsigned(9000+31*a.x+71*a.z);
    for(int j=0;j<rows;++j) {
        float dy=height/rows;
        for(int i=0;i<cols+(j%2);++i) {
            seed=1664525u*seed+1013904223u;
            float u=(i-.5f*(j%2))/cols;
            V l=lerp(a,b,std::max(0.f,u)+.012f/cols)+y*(dy*j);
            V r=lerp(a,b,std::min(1.f,u+1.f/cols)-.012f/cols)+y*(dy*j);
            V up=y*(dy-.025f);
            m.quad(l,l+up,r+up,r,limestone[(seed>>16)%7],.15f+.06f*j/rows);
        }
    }
}

inline void visitors(Mesh& m,V p,int i) {
    constexpr C coats[]={0xa55c37,0x303942,0x883635,0x325359,0xc79a55,0x606b7a};
    float h=1.53f+.06f*(i%6);
    for(float d:{-1.f,1.f})
        m.beam(p+V{d*.09f,0,d*.14f},p+V{d*.08f,h*.48f,0},.144f,0x363338,.09f);
    m.cyl(p+y*(h*.4f),.228f,.244f,h*.414f,6,coats[i%6],.2f);
    m.sphere(p+y*(h*.897f),{.157f,.197f,.162f},6,4,0xc49071,.17f);
    m.cyl(p+y*(h*.936f),.17f,.12f,.119f,6,i%3?0x4a3226:0x967354,.15f);
}
// Schulek's galleries. Keep the space behind each arch open. Shared piers
// carry the springers of both bays, including where a gallery turns a corner.
constexpr C lime=0xd7ccba,cut=0xe7decd,soot=0x938571,bed=0xaea18e;
inline V ray(float a){return x*cosf(a)+z*sinf(a);}
inline void vault(Mesh& m,V p,V u,float r,float h,float depth,int n=10,float span=0) {
    V f=cross(y,u),back=f*(-depth*.5f),q=p+y*h;
    for(int i=0;i<n;i++){
        auto pt=[&](int j){return u*cosf(PI*j/n)+y*sinf(PI*j/n);};
        V a=pt(i),b=pt(i+1),l=q+a*r,t=q+b*r;
        m.quad(l+back,t+back,t-back,l-back,i%3?0x928470:0x9a8b79,.09f);
        for(float s:{-1.f,1.f}){
            V d=back*s;
            float w=r*1.19f;
            V e=q+a*w+d,g=q+b*w+d;
            m.quad(l+d,t+d,g,e,i==n/2?cut:i%3?0xcfc4b2:0xd9cfbd,.28f);
            m.quad(e,g,g+y*(w*(1.16f-b.y)),e+y*(w*(1.16f-a.y)),lime,.225f);
            if(span>w){
                // Close the wedge to the arris of each polygonal drum.
                // The exposed corner is joined across the two tangents below.
                if(i==0||i==n-1){
                    float sign=i==0?1.f:-1.f;
                    V a0=i==0?e:g,a1=q+d+u*(span*sign),up=y*(w*1.16f);
                    m.quad(a0,a1,a1+up,a0+up,lime,.225f);
                }
            }
        }
    }
}
inline void pier(Mesh& m,V p,float h,float r){
    people::loft<8>(m,x,z,{{p,r*1.28f,r*1.28f,bed},{p+y*.19f,r*1.28f,r*1.28f,bed},
        {p+y*.34f,r,r,lime},{p+y*(h-.42f),r*.88f,r*.88f,0xcabdac},
        {p+y*(h-.34f),r*1.05f,r*1.05f,soot},{p+y*(h-.11f),r*1.36f,r*1.36f,lime}},.215f);
    m.box(p+y*(h-.06f),{2.68f*r,.14f,2.68f*r},cut,.295f);
}
inline void hillVisitor(Mesh& m,V p,int i) {
    constexpr C coats[]={0x965533,0x3c4653,0x883635,0x376467,0xb48244,0x606b7a,0xb6ada1};
    C c=coats[i%7],hair=i%3?0x493225:0x82583a;
    float h=1.55f+.047f*(i%7);
    V d=ray(i*1.33f),u=cross(d,y),k=p+y*(h*.5f);
    for(float s:{-1.f,1.f}){
        V foot=p+(u*.1f+d*(.06f+.055f*(i%3)))*s;
        m.beam(foot+y*.07f,k+u*(s*.087f),.137f,0x363338,.075f);
        m.beam(foot-d*.08f+y*.065f,foot+d*.15f+y*.065f,.124f,0x292326);
        V elbow=k+u*(s*.243f)+y*.194f;
        m.beam(k+u*(s*.172f)+y*.453f,elbow,.11f,c,.1f);
        V hand=elbow+(s>0&&i%3?d*.216f-u*.084f+y*.073f:d*.047f-y*.225f);
        m.beam(elbow,hand,.092f,c,.1f);
        m.beam(hand,hand+norm(hand-elbow)*.089f,.078f,0xb48364,.105f);
    }
    people::loft<6>(m,u,d,{{k-y*.12f,.196f,.137f,c},{k+y*.16f,.167f,.122f,c},
        {k+y*.456f,.218f,.133f,c},{p+y*(h-.249f),.071f,.078f,c},
        {p+y*(h-.17f),.106f,.11f,0xb98567},{p+y*(h-.094f),.107f,.13f,0xc69470},
        {p+y*(h-.029f),.102f,.115f,hair},{p+y*h,0,0,hair}},.12f);
}
// Deep blind arches and projecting consoles support the overhanging walkway.
inline void corbel(Mesh& m,V p,V n,float r,float h) {
    V u=cross(n,y);
    V q=p-y*(1.13f*r),t=n*.61f;
    for(int j=0;j<7;j++){
        auto point=[&](int i){return q+(u*cosf(PI*i/7)+y*sinf(PI*i/7))*r;};
        V a=point(j),b=point(j+1);
        m.quad(a,b,b+t,a+t,0x7d6e5b,.074f);
        m.quad(a+t,b+t,b+t+y*(p.y-b.y),a+t+y*(p.y-a.y),0xc2b39e,.205f);
    }
    V a=q+u*(r*.97f),b=q-u*(r*.97f),c=n*.032f;
    m.quad(a+c,b+c,b+c-y*(h*.71f),a+c-y*(h*.71f),0xa0917d,.11f);
    V w=u*(r*.214f);
    m.prism(a+t*.43f-y*(h*.5f),w,y*(h*.5f),t*.57f,0xbbab96,.155f);
    m.prism(a+t*.46f,w*1.38f,y*.17f,t*.68f,0xd3c3ad,.225f);
}
// Round recess with a sunk centre and chamfer. Avoid cylinder end caps.
inline void eyelet(Mesh& m,V p,V normal,float r){
    V u=cross(normal,y);
    for(int i=0;i<9;i++){
        auto v=[&](int k){return (y*sinf(k*2*PI/9)+u*cosf(k*2*PI/9))*r;};
        V a=v(i),b=v(i+1),d=normal*.067f;
        m.tri(p,p+a,p+b,0x695d50,.064f);
        m.quad(p+a,p+b,p+b*1.33f+d,p+a*1.33f+d,0xae9e88,.14f);
    }
}
inline void lookout(Mesh& m,V p,float r,bool high,bool drum) {
    int count=high?14:drum?10:8;
    int facets=count*2;
    auto ring=[&](float h,float a,float b,float dh,C c,float g=.235f){
        m.cyl(p+y*h,r*a,r*b,dh,facets,c,g);
    };
    ring(-17,1.04f,1.f,16.f,0xb0a28d,.135f);
    ring(-1.15f,1.02f,1.117f,.67f,lime);
    ring(-.49f,1.11f,1.11f,.28f,soot,.15f);
    ring(-.22f,1.135f,1.135f,.43f,cut);
    for(int i=0;i<facets;i++){
        V n=ray((i+.5f)*2*PI/facets);
        if(n.x<-.5f)continue;
        V q=p+n*(r*cosf(PI/facets));
        corbel(m,q-y*1.04f,n,r*sinf(PI/facets),6.44f);
    }
    auto gallery=[&](float floor,float rad,float top,bool upper){
        float half=PI/count,w=rad*sinf(half),radius=w*(upper?.65f:.755f);
        float h=top-floor-1.38f*radius;
        for(int i=0;i<count;i++){
            V n=ray((i+.5f)*2*half),u=cross(n,y),q=p+n*(rad*cosf(half))+y*floor;
            V leg=p+ray(i*2*half)*rad+y*floor;
            pier(m,leg,h,w*(upper?.43f:.31f));
            float depth=upper?1.22f:1.f;
            vault(m,q,u,radius,h,depth,10,w);
            V top=leg+y*h;
            V left=top+ray(i*2*half-half)*(.5f*depth),right=top+n*(.5f*depth);
            m.quad(left,right,right+y*(1.38f*radius),left+y*(1.38f*radius),lime,.234f);
            if(n.x>.19f||upper){
                V a=p+ray(i*2*half)*(rad+.16f)+y*floor;
                V b=p+ray((i+1)*2*half)*(rad+.16f)+y*floor;
                m.prism((a+b)*.5f+y*.48f,(b-a)*.51f,y*.48f,n*.246f,lime,.236f);
                m.beam(a+y*.985f,b+y*.985f,.245f,cut,.305f);
                if(!upper)for(float s:{-.5f,.5f})eyelet(m,(a+b)*.5f+n*.26f+u*(w*s)+y*.52f,n,.218f);
            }
        }
    };
    float level=0;
    if(drum){
        gallery(.21f,r*.92f,6.78f,false);
        ring(6.72f,.998f,1.055f,.43f,bed);
        ring(7.15f,1.054f,1.05f,.29f,cut,.31f);
        ring(7.43f,1.013f,1.013f,.67f,lime);
        ring(8.09f,1.047f,1.047f,.28f,cut,.32f);
        level=8.37f;
    } else level=.21f;
    float h=level+(high?7.11f:drum?5.15f:6.95f);
    float width=high?.83f:drum?.795f:.934f;
    gallery(level,r*width,h,true);
    ring(h-.13f,width+.06f,width+.094f,.46f,soot,.105f);
    ring(h+.33f,width+.093f,width+.18f,.47f,cut,.28f);
    for(int i=0;i<count*3;i++){
        float a=i*2*PI/(count*3);
        m.box(p+ray(a)*(r*(width+.089f))+y*(h+.145f),{.43f,.58f,.48f},lime,.24f,-a);
    }
    // Five flaring courses form the bell at the foot of the stone cone.
    // Split the stones around the circle. Change the bond on alternate rows.
    float cap=r*(high?2.57f:2.785f),eave=r*(width+.21f);
    auto profile=[&](float t){return eave*(.021f+.725f*(1-t)+.254f*powf(1-t,8));};
    constexpr C shades[]={0xb5ada0,0xbdb6a8,0xc3baac,0xb2a999,0xbab1a3,0xbab1a6};
    for(int j=0;j<21;j++){
        float t=j/21.f,u=(j+1)/21.f,b=profile(u),a=profile(t)+(j<5?.117f:.034f);
        V q=p+y*(h+.8f+t*cap),k=p+y*(h+.8f+u*cap);
        for(int i=0;i<facets;i++){
            V d=ray(2*PI*i/facets),e=ray(2*PI*((i+1)%facets)/facets);
            m.quad(q+d*a,k+d*b,k+e*b,q+e*a,shades[((i+(j&1))/2*37+j*7+i*j/3)%6],.16f);
            m.quad(q+d*a,q+e*a,q+e*profile(t),q+d*profile(t),0x847969,.07f);
        }
    }
    for(int i=0;i<4;i++){
        V n=ray(i*PI*.5f),u=cross(n,y)*.125f;
        auto pt=[&](float a){return p+n*(profile(a)+.048f)+y*(h+.8f+cap*a);};
        m.quad(pt(.613f)-u,pt(.613f)+u,pt(.681f)+u,pt(.681f)-u,0x493e34);
    }
    V tip=p+y*(h+.8f+cap);
    m.cyl(tip,profile(1),.079f,.47f,8,bed,.19f);
    m.sphere(tip+y*.56f,{.185f,.21f,.185f},7,4,0x8d7f6b,.21f);
}
// Draw in a span's own frame. The outer string courses and balcony wrap
// around both ends of the hill instead of stopping on the river elevation.
inline void gallery(Mesh& m,V a,V b,float insetA,float insetB,int id){
    Mesh g;
    float dist=length(b-a),l=dist-insetA-insetB;
    int count=std::max(1,int(roundf(l/3.52f)));
    float w=.5f*l/count,r=.805f*w,h=6.49f-r*1.38f;
    auto slab=[&](float dx,float h,float depth,float height,C c,float g0){
        g.box({dx,h,l*.5f},{depth,height,l+.055f},c,g0);
    };
    slab(-.54f,-7.5f,6.21f,15.f,0x9f907c,.128f);
    slab(0,-.06f,6.82f,.51f,cut,.25f);
    slab(0,6.81f,6.47f,.385f,0xb1a08b,.184f);
    slab(0,7.088f,6.85f,.195f,cut,.28f);
    slab(0,7.61f,6.4f,.88f,0xcebfaa,.22f);
    slab(0,8.17f,6.76f,.264f,cut,.301f);
    if(id!=0&&id!=5){
        courses(g,{2.59f,-9.99f,0},{2.59f,-9.99f,l},9.46f,13);
        slab(2.908f,-.66f,.81f,.88f,bed,.165f);
        for(int i=0;i<count*2;++i)
            corbel(g,{2.58f,-1.05f,(i+.5f)*w},x,w*.5f,5.61f);
    }
    for(float sign:{-1.f,1.f}){
        float dx=sign*2.77f;
        for(int k=0;k<=count;k++){
            V p{dx,.19f,2*k*w};
            pier(g,p,h,w*.203f);
            g.box(p+y*(h+.68f*r),{.846f,1.37f*r,.53f},lime,.226f);
            if(k==count)break;
            V q=p+z*w;
            vault(g,q,z,r,h,.894f);
            if(sign>0){
                g.box(q+y*.45f,{.844f,.915f,w*2},lime,.232f);
                g.box(q+y*.962f,{1.f,.165f,w*2},cut,.3f);
                for(float u:{-.53f,.53f})eyelet(g,q+x*.435f+z*(w*u)+y*.495f,x,.218f);
            }
            for(float u:{-.55f,.55f}){
                V slot=V{sign*3.225f,7.62f,q.z+u*w};
                g.box(slot,{.115f,.595f,.102f},0x766b5d,.07f);
            }
        }
        // Solid coping with slit openings between the stone panels.
        bool access=(id==0||id==5)&&sign<0;
        int skip=id==0?count*2-2:0;
        for(int k=0;k<count*2;k++){
            if(access&&k>=skip&&k<skip+2)continue;
            V p{sign*2.941f,8.761f,(k+.5f)*w};
            g.box(p,{.51f,.93f,w-.148f},lime,.255f);
            g.box(p+x*sign*.052f-y*.344f,{.63f,.27f,w},bed,.19f);
        }
        if(access){
            float way=id==0?1.f:-1.f,top=(skip+1)*w;
            g.box({-2.941f,9.293f,(l-2*w)*.5f+(id==5?2*w:0.f)},{.72f,.194f,l-2*w},cut,.31f);
            // The end galleries are reached by a flight on the court side.
            V a{-5.13f,8.296f,top},step=V{0,-.17674f,-way*.338f};
            g.box(a-y*4.073f,{3.705f,8.148f,2*w+.015f},bed,.19f);
            V p=a-z*(way*w),q=p+step*46;
            for(int i=0;i<46;i++){
                V b=p+step*i,c=b-y*.17674f,d=b+step,W=x*1.797f;
                g.quad(b-W,b+W,c+W,c-W,0x8c857c,.117f);
                g.quad(c-W,c+W,d+W,d-W,lime,.199f);
            }
            for(float s:{-1.f,1.f}){
                V d=x*(s*1.737f),b=p+d,c=q+d;
                g.tri(b,c,b-y*8.13f,0xb3a38c,.163f);
                g.beam(b,c,.398f,bed,.164f);
                g.beam(b+y*.537f,c+y*.537f,.592f,lime,.238f);
                g.beam(b+y*.952f,c+y*.952f,.356f,cut,.3f);
                if(s<0)g.box(a+d+y*.48f,{.472f,1.02f,2*w},lime,.242f);
            }
            g.box(a+z*(way*w)+y*.48f,{3.745f,1.023f,.5f},cut,.271f);
        }else slab(sign*2.941f,9.293f,.72f,.194f,cut,.31f);
    }
    // Transverse diaphragms shade the passage and break up the vault.
    for(int i=0;i<=count;++i){
        V p{0,4.34f,2*w*i};
        vault(g,p,x,2.14f,-.54f,.348f,8);
        for(float s:{-1.f,1.f})g.box(p+x*(2.317f*s)+y*.78f,{.413f,2.79f,.52f},bed,.151f);
        if(i%3==1)g.cyl(p+y*1.89f,.145f,.28f,.39f,6,0xffcc86,1.37f);
    }
    for(int k=0;k<count;++k){
        float v=(2*k+1)*w;
        if((k+id)%3==0){
            hillVisitor(g,{2.175f,8.305f,v},id*7+k);
            hillVisitor(g,{1.855f,8.305f,v+.751f},id*9+k+2);
        }
        if((k+id)%4==1)hillVisitor(g,{1.805f,.202f,v},id*4+k);
    }
    m.append(g,a+norm(b-a)*insetA,atan2f(b.x-a.x,b.z-a.z));
}
inline void monument(Mesh& m,V p) {
    // St Stephen in the southern court. Oval dais, carved plinth with
    // recessed relief panels and bronze horse and rider facing the nave.
    constexpr C bronze=0x376559,patina=0x4b7365,dark=0x22453e;
    for(int j=0;j<4;++j)m.cyl(p+y*(j*.163f),6.07f-.376f*j,6.07f-.376f*j,.165f,32,j%2?lime:bed,.19f);
    m.box(p+y*2.525f,{3.57f,3.86f,5.84f},lime,.237f);
    for(float h:{.76f,1.12f,3.99f,4.35f})m.box(p+y*h,{4.16f,.34f,6.33f},cut,.26f);
    for(float s:{-1.f,1.f}){
        m.box(p+y*2.561f+x*(1.8f*s),{.088f,2.28f,4.602f},soot,.138f);
        for(float d:{-1.f,1.f})pier(m,p+x*(1.71f*s)+z*(d*2.71f)+y*1.18f,2.78f,.27f);
        for(int i=-4;i<=4;i++)m.cyl(p+y*1.49f+x*(1.849f*s)+z*(i*.448f),.226f,.16f,1.56f-.21f*cosf(i*3.2f),5,bed,.14f);
    }
    V q=p+y*4.515f;
    m.sphere(q+y*2.13f,{.581f,.722f,1.618f},12,7,bronze,.175f);
    m.rod(q+y*2.29f-z*1.064f,q+y*3.33f-z*1.651f,.438f,8,bronze,.196f);
    m.sphere(q+y*3.33f-z*1.883f,{.346f,.452f,.514f},8,5,patina,.18f);
    m.rod(q+y*3.376f-z*1.95f,q+y*2.89f-z*2.34f,.241f,7,bronze,.14f);
    m.rod(q+y*2.24f+z*1.485f,q+y*.452f+z*1.867f,.222f,7,dark,.095f);
    for(float s:{-1.f,1.f}){
        for(float d:{-1.f,1.f}){
            V leg=q+x*(.326f*s)+z*(1.034f*d);
            V joint=leg+y*.97f+z*(.209f*d);
            m.rod(leg+y*2.15f,joint,.209f,7,bronze,.136f);
            m.rod(joint,leg+z*(s*.29f),.131f,6,dark,.108f);
        }
        m.rod(q+y*3.53f+x*(.343f*s),q+y*3.03f-z*.86f+x*(.37f*s),.144f,6,patina,.189f);
        m.rod(q+y*2.65f+x*(.49f*s),q+y*1.31f+x*(.65f*s),.164f,6,bronze,.119f);
    }
    m.cyl(q+y*2.322f,.62f,.384f,1.49f,8,bronze,.19f);
    m.sphere(q+y*4.032f,{.268f,.342f,.281f},9,6,patina,.21f);
    m.cyl(q+y*4.187f,.289f,.296f,.216f,8,bronze,.168f);
    V staff=q-z*.836f+x*.394f;
    m.beam(staff+y*1.58f,staff+y*5.36f,.089f,dark,.112f);
    for(float h:{4.73f,5.08f})m.beam(staff+y*h-x*.356f,staff+y*h+x*.356f,.098f,bronze,.16f);
}

inline void terrace(Mesh& m){
    // The two end galleries return around asymmetrical courts. Adapt the
    // mapped folds to the hill mesh so that the steps stay clear of the slope.
    constexpr V t[]={{-20,0,-80},{12,0,-72},{4,0,-26},{10,0,-10},{10,0,12},{12,0,59},{-21,0,65}};
    constexpr float r[]={4.58f,8.74f,4.43f,4.23f,4.74f,5.14f,4.31f};
    m.box({-47,-3.335f,-5.5f},{102,7.f,145},0xb4a99b,.09f);
    for(int j=1;j<=4;j++){
        V a=t[j],b=t[j+1],c=V{3.93f,0,b.z},d=V{3.93f,0,a.z};
        m.quad(a+y*.144f,d+y*.144f,c+y*.144f,b+y*.144f,0xb4a99b,.09f);
        for(auto pair:{std::pair{a,b},std::pair{c,b},std::pair{a,d}}){
            V l=pair.first,k=pair.second;
            m.quad(l-y*15,k-y*15,k+y*.144f,l+y*.144f,bed,.121f);
        }
    }
    // Stone paving with long bands of granite in the court.
    for(int k=-8;k<=7;k++)
        m.box({-47,.173f,9.31f*k},{102,.019f,.237f},0x9e9486,.087f);
    for(float u:{-37.f,-13.f,-5.f}){
        m.box({u,.175f,-5.5f},{.475f,.022f,145},0x918676,.092f);
        for(int j=-8;j<=7;j++)m.box({u,.19f,j*9.31f},{.997f,.05f,.997f},0x857c6e,.07f,.785f);
    }
    // Cap the exposed ends with low terrace walls and dressed piers.
    for(float s:{-1.f,1.f}){
        float edge=s<0?-77.7f:66.7f;
        m.box({-57.6f,.556f,edge},{80.7f,.835f,.58f},bed,.183f);
        m.box({-57.6f,1.046f,edge},{81,.195f,.772f},cut,.26f);
        for(int k=0;k<16;k++){
            V q{-96.7f+k*5.14f,.761f,edge};
            m.box(q,{.786f,1.255f,.945f},lime,.238f);
            m.box(q+y*.664f,{.923f,.141f,1.014f},cut,.282f);
        }
    }
    for(int i=0;i<7;i++){
        bool drum=i!=0&&i!=6;
        lookout(m,t[i],r[i],i==1,drum);
        if(i<6&&i!=3)gallery(m,t[i],t[i+1],r[i]*.753f,r[i+1]*.756f,i);
    }
    monument(m,{-21,.166f,39});
    uint32_t courtSeed=901;
    for(float d:{-1.f,1.f}){
        for(int i=0;i<6;i++){
            V p{-89.f+i*10.1f,.196f,d*(d<0?68.2f:57.6f)+1.76f*sinf(i*2.8f)};
            m.box(p,{8.3f,.42f,6.78f},lime,.225f);
            m.box(p+y*.21f,{7.82f,.078f,6.32f},0x58573d,.081f);
            avenueTree(m,p+y*.228f,8.68f+2.1f*sinf(i*2.36f+d),++courtSeed,false);
        }
        for(int i=0;i<8;i++)hillVisitor(m,{-13.3f+i*1.27f,.17f,d*(34.f+4.71f*sinf(i*2.21f))},i+5);
    }
    // The central loggia is a broad segmental opening crowned by a balcony.
    V hub{10,.195f,1};
    vault(m,hub,z,4.81f,3.37f,5.42f,17);
    m.box({10,10.414f,1},{5.91f,.497f,15.66f},cut,.32f);
    m.box({10,11.081f,1},{5.533f,.93f,15.14f},lime,.257f);
    m.box({10,11.618f,1},{5.877f,.203f,15.53f},cut,.318f);
    for(float s:{-1.f,1.f}){
        V p=hub+z*(6.271f*s);
        m.box(p+y*4.992f,{5.487f,10.044f,2.961f},lime,.23f);
        for(float d:{-1.f,1.f}){
            V q=p+x*(d*2.798f);
            pier(m,q-z*(.964f*s),3.37f,.413f);
            pier(m,q+z*(.93f*s),3.37f,.481f);
            for(int k=0;k<13;k++)m.box(q+y*(.41f+.771f*k),{.16f,.748f,1.52f},k%3?0xc4b9a7:0xbcad98,.221f);
        }
    }
    for(float s:{-1.f,1.f}){
        V q{10+2.973f*s,10.836f,1};
        m.prism(q,x*.777f,y*.621f,z*3.81f,lime,.25f);
        m.box(q+y*.71f,{1.63f,.212f,7.91f},cut,.33f);
        for(int k=-4;k<=4;k++){
            V w=q+z*(k*.79f)+x*(s*.715f);
            m.box(w-y*.488f,{.354f,.974f,.24f},bed,.18f);
            eyelet(m,w+x*(.081f*s)+y*.252f,x*s,.185f);
        }
    }
    // Projecting voussoirs on both faces of the main barrel vault.
    for(float s:{-1.f,1.f}){
        V a=hub+x*(2.742f*s)+y*3.37f;
        for(int j=0;j<19;j++){
            auto dir=[&](int k){return z*cosf(k*PI/19)+y*sinf(k*PI/19);};
            V l=dir(j),r=dir(j+1),d=x*(s*(j==9?.293f:.12f));
            float out=j==9?5.65f:5.298f;
            m.quad(a+l*4.81f+d,a+r*4.81f+d,a+r*out+d,a+l*out+d,j%3?0xd3c6af:0xc3b39e,.25f);
            m.quad(a+l*4.81f,a+r*4.81f,a+r*4.81f+d,a+l*4.81f+d,0x94836e,.128f);
            m.quad(a+l*out,a+r*out,a+r*out+d,a+l*out+d,bed,.187f);
        }
    }
    m.box({10,7.84f,1},{.27f,1.251f,.26f},shadow,.06f);
    m.cyl({10,6.885f,1},.31f,.483f,.876f,6,0xeabb76,.93f);
    // Granite nosings are continuous across a flight. Side aprons follow
    // the grade rather than extruding each tread down through the hill.
    auto flight=[&](V start,V d,float span,float run,float fall,int count){
        V u=cross(d,y),w=u*span,drop=y*(fall/count),step=d*(run/count);
        V end=start+d*run-y*fall;
        for(int i=0;i<count;i++){
            V a=start+(step-drop)*i,b=a-drop,c=b+step;
            m.quad(a-w,a+w,b+w,b-w,i%3?0x8c857c:0x908b84,.111f);
            m.quad(b-w,b+w,c+w,c-w,i%3?0xc1b8a9:0xc8c0b3,.161f);
            for(float s:{-1.f,1.f})m.tri(a+w*s,b+w*s,c+w*s,bed,.13f);
        }
        for(float s:{-1.f,1.f}){
            V a=start+w*s,b=end+w*s;
            m.quad(a,b,b-y*16,a-y*16,0xb3a48e,.132f);
            m.beam(a+y*.09f,b+y*.09f,.48f,bed,.168f);
            m.beam(a+y*.99f,b+y*.99f,.55f,cut,.286f);
            for(int k=0;k<count;k+=2){
                V p=lerp(a,b,k/float(count)),q=lerp(a,b,(k+1.52f)/count);
                for(float side:{-1.f,1.f}){
                    V d=u*(side*.184f);
                    m.quad(p+d,q+d,q+d+y*.86f,p+d+y*.86f,lime,.231f);
                    V e=side<0?p:q;
                    m.quad(e-d,e+d,e+d+y*.86f,e-d+y*.86f,bed,.135f);
                }
            }
        }
    };
    for(int j=0;j<4;++j){
        float a=11.3f+8.6f*j,dy=.166f-j*3.996f,w=4.399f+.33f*j;
        flight({a,dy,1},x,w,6.93f,3.996f,21);
        m.box({a+7.763f,dy-11.995f,1},{1.672f,16.f,2*w+.68f},0xb6aa99,.17f);
        for(float s:{-1.f,1.f}){
            V post{a+7.7f,dy-3.332f,1+s*(w+.117f)};
            m.box(post,{1.851f,1.441f,1.31f},lime,.248f);
            m.box(post+y*.715f,{1.97f,.219f,1.53f},cut,.312f);
            eyelet(m,post+x*.941f,x,.327f);
            m.cyl(post+y*.814f,.241f,.114f,.396f,8,shadow,.058f);
            m.cyl(post+y*1.206f,.113f,.074f,1.811f,7,0x493f35,.051f);
            m.cyl(post+y*2.99f,.215f,.318f,.622f,6,0xffdf9c,1.18f);
            for(int i=0;i<4;i++)m.beam(post+y*2.96f+ray(i*PI*.5f)*.199f,post+y*3.6f+ray(i*PI*.5f)*.315f,.051f,shadow);
            m.cyl(post+y*3.611f,.389f,.059f,.327f,6,shadow);
        }
        for(int k:{2+j,5+j,17-2*j}){
            if(j==2&&k==7)continue;
            V p{a+.33f*(k+.5f),dy-3.996f*(k+1)/21.f,1+(j%2?-1:1)*(k>9?-2.47f+.21f*j:1.63f+.197f*(k-3)+.23f*cosf(j*3.f))};
            hillVisitor(m,p,j*5+k);
        }
    }
    // Lower terraces form a continuous stepped plinth around the stair.
    uint32_t terraceSeed=8126;
    for(float s:{-1.f,1.f})for(int j=0;j<3;j++){
        V p{18.949f+8.6f*j,-4.12f-3.93f*j,1+s*(14.48f+j*.576f)};
        m.box(p-y*10,{8.644f,20,17.65f},0xa79883,.126f);
        courses(m,p+V{4.355f,-15,-8.805f},p+V{4.355f,-15,8.805f},15,18);
        courses(m,p+V{-4.311f,-13,s*8.861f},p+V{4.311f,-13,s*8.861f},13,16);
        m.box(p,{8.98f,.39f,17.97f},lime,.21f);
        m.box(p+y*.24f,{7.85f,.23f,16.83f},0x556039,.09f);
        for(int k=-3;k<=3;++k){
            V q=p+V{2.96f,.41f,k*2.17f};
            shrub(m,q,1.17f,1.34f+.23f*cosf(k*2.f),++terraceSeed);
            shrub(m,q-x*1.39f,.96f,.87f,++terraceSeed,j%2?0xc9809f:0xf5c483);
            if(k%3==0)avenueTree(m,q-x*3.81f,5.4f+.45f*j+(k==0?.52f:0.f),++terraceSeed,false);
        }
        for(int k=0;k<5;k++)corbel(m,p+V{4.352f,-.26f,(k-2)*3.53f},x,1.755f,5.68f);
    }
    m.box({43.33f,-24.01f,1},{5.32f,16.22f,14.94f},0xa19684,.151f);
    m.box({43.33f,-15.99f,1},{5.35f,.34f,14.94f},lime,.216f);
    m.box({45.81f,-15.4f,1},{.41f,1.19f,14.94f},cut,.24f);
    courses(m,{46.046f,-30.96f,-6.47f},{46.046f,-30.96f,8.47f},14.88f,19);
    for(int i=-3;i<=3;i++){
        corbel(m,{46.046f,-16.18f,1+i*2.122f},x,1.051f,7.83f);
        eyelet(m,{46.023f,-15.325f,1+i*2.122f},x,.219f);
    }
    for(float s:{-1.f,1.f}){
        flight({43.27f,-15.82f,1+s*7.47f},z*s,2.483f,17.14f,10.51f,48);
        m.box({43.295f,-30.341f,1+s*26.13f},{5.251f,8.04f,3.11f},bed,.157f);
        for(int i=0;i<6;i++)corbel(m,{45.762f,-16.23f-1.75f*(i+.95f),1+s*(8.91f+2.85f*i)},x,1.386f,5.86f);
    }
}

inline void lancet(Mesh& m,V p,V n,float r,float height){
    V u=cross(n,y),b=p+y*(height-1.86f*r),tip=p+y*height;
    std::array<V,9> pts{};
    for(int j=0;j<=4;j++){
        float t=j/4.f;
        V a=y*(1.86f*r*t),w=u*(r*(1.f-.27f*t-.73f*t*t));
        pts[j]=b+a-w;pts[8-j]=b+a+w;
    }
    constexpr C stained[]={0x394243,0x464748,0x3a4349,0x544d4b,0x4a4b46,0x313637};
    for(int i=0;i<8;++i){
        float v=(i-4)*.25f;
        V w=p+u*(r*v),e=w+u*(r*.25f);
        m.quad(w,e,b+u*(r*(v+.25f)),b+u*(r*v),stained[(i+2)%6],.1f);
        m.tri(pts[i],pts[i+1],b,stained[i%6],.123f);
    }
    V inset=n*(r*.174f);
    auto edge=[&](V a,V c){
        m.quad(a,c,c+inset,a+inset,0x8a7c6b,.125f);
        m.beam(a+inset,c+inset,r*.14f,0xcfc3ad,.248f);
    };
    for(int i=0;i<8;i++)edge(pts[i],pts[i+1]);
    for(float s:{-1.f,1.f}){
        edge(p+u*(s*r),b+u*(s*r));
        for(float f:{-.254f,.254f}){
            V w=u*((.513f+f)*s*r)+n*(r*.024f);
            m.quad(p+w-u*.027f,p+w+u*.027f,b+w+u*.027f,b+w-u*.027f,0x171d23,.01f);
        }
        if(r>1.f){
            V left=b+u*(s*.86f*r)+n*.089f,top=b+(u*(s*.46f)+y*.66f)*r+n*.089f;
            m.beam(left,top,r*.082f,lime,.223f);
            m.beam(top,b+n*.089f,r*.082f,lime,.223f);
        }
    }
    m.beam(p+n*.103f,b+n*.103f,r*.091f,0xcec1ac,.236f);
    if(r>1.f){
        V o=tip-y*(.96f*r)+n*.105f;
        for(int i=0;i<10;i++){
            auto dir=[&](int j){return (y*cosf(PI*j/5)+u*sinf(PI*j/5))*r;};
            V a=dir(i),d=dir(i+1);
            m.quad(o+a*.281f,o+d*.281f,o+d*.354f,o+a*.354f,lime,.275f);
        }
        for(int i=1;i<=6;i++){
            V k=lerp(p,b,i/6.f)+n*.049f;
            m.quad(k-u*r,k+u*r,k+u*r+y*.095f,k-u*r+y*.095f,0x191919,.012f);
        }
    }
    m.beam(p-u*(1.12f*r),p+u*(1.12f*r),.255f,cut,.319f);
}

inline void matthias(Mesh& m) {
    size_t first=m.v.size();
    // Tall nave between lower side halls. Half widths at the walls, in metres.
    constexpr float nave=10.8f,hall=16,hallTop=12.5f,hallRoof=18.1f,hallFrom=-23.2f,hallTo=27;
    m.box({0,11.45f,0},{2*nave,22.9f,68},white,.21f);
    m.box({0,22.91f,0},{2*nave+1.6f,.97f,69},cream,.37f);
    constexpr C tile[]={0xc26c2c,0xe6ad54,0x526d5f,0x8f4026,0xe1c89e,0x364a48};
    // Zsolnay tiles in diagonal bands, chevrons and repeating diamond motifs.
    for(float s:{-1.f,1.f}) {
        auto pt=[&](int row,int j){
            float t=row/27.f;
            return V{s*11.9f*(1-t),23.36f+19.5f*t,-35.f+70.f*j/76};
        };
        for(int i=0;i<27;++i)for(int j=0;j<76;++j) {
            int d=abs(j%12-6)+abs((i+1)%12-6);
            constexpr int pattern[]={5,1,0,3,1,4,2,5,1,0,3,1,0};
            int k=pattern[d];
            if(i<=1||i>=25||j<=1||j>=74) k=(i+j)%2?0:1;
            m.quad(pt(i,j),pt(i+1,j),pt(i+1,j+1),pt(i,j+1),tile[k],.17f);
        }
        // Side hall: its own wall, eaves and tiled lean-to roof under the nave windows.
        float mid=(hallFrom+hallTo)*.5f,len=hallTo-hallFrom;
        m.box({s*(nave+hall)*.5f,hallTop*.5f,mid},{hall-nave,hallTop,len},white,.21f);
        m.box({s*(hall+.1f),hallTop-.1f,mid},{.9f,.62f,len+.5f},pale,.41f);
        m.box({s*(hall+.12f),1.1f,mid},{.7f,2.2f,len+.3f},stone,.28f);
        auto low=[&](int row,int j){
            float t=row/8.f;
            return V{s*std::lerp(hall+.75f,nave-.1f,t),std::lerp(hallTop+.1f,hallRoof,t),hallFrom+(len+.3f)*j/54};
        };
        for(int i=0;i<8;++i)for(int j=0;j<54;++j){
            int d=abs(j%12-6)+abs((i+2)%8-4);
            constexpr int pattern[]={5,1,0,3,1,4,2,5,1,0,3};
            int k=i==0||i==7||j<=1||j>=52?((i+j)%2?0:1):pattern[d];
            m.quad(low(i,j),low(i+1,j),low(i+1,j+1),low(i,j+1),tile[k],.17f);
        }
        m.beam({s*(nave+.12f),hallRoof+.05f,hallFrom},{s*(nave+.12f),hallRoof+.05f,hallTo},.42f,pale,.41f);
        m.tri({s*nave,hallTop,hallTo},{s*(hall+.4f),hallTop,hallTo},{s*nave,hallRoof,hallTo},white,.3f);
        m.beam({s*(hall+.7f),hallTop+.15f,hallTo+.15f},{s*nave,hallRoof+.15f,hallTo+.15f},.5f,pale,.41f);
        V tip{0,42.86f,35.f*s};
        m.tri({11.9f,23.36f,35*s},{-11.9f,23.36f,35*s},tip,white,.32f);
        for(float d:{-1.f,1.f}) m.beam(tip,{11.9f*d,23.36f,35*s},.54f,pale,.41f);
        crossTop(m,tip,.87f);
        m.rod({0,30,35*s},{0,30,35.26f*s},4.f,16,glass,.34f);
        for(int j=0;j<12;++j) m.beam({0,30,35.35f*s},
            {3.91f*cosf(j*PI/6),30+3.91f*sinf(j*PI/6),35.35f*s},.202f,cream,.38f);
        for(int j=-4;j<=4;++j) {
            float v=7.5f*j;
            if(j==4){
                // Last bay before the choir has no side hall.
                lancet(m,{s*(nave+.1f),5,v},x*s,1.7f,15.6f);
                V q{s*(nave+.5f),0,v+3.6f};
                m.box(q+y*10,{2.f,20,1.29f},cream,.34f);
                m.box(q+y*7+x*s*.7f,{2.2f,14,1.61f},stone,.28f);
                m.box(q+y*17.8f,{2.6f,.55f,1.87f},pale,.42f);
                m.cyl(q+y*20,1.33f,.18f,5.43f,5,white,.34f);
                m.cyl(q+y*25.39f,.26f,0,1.17f,5,pale,.45f);
            }else if(j>-3)lancet(m,{s*(nave+.1f),hallRoof+.35f,v},x*s,1.3f,4.1f);
            // The south porch takes the bay beside the tall tower.
            if(j>(s<0?-2:-3)&&j<4)lancet(m,{s*(hall+.1f),2.9f,v},x*s,1.8f,8.7f);
            if(j>(s<0?-3:-4)&&j<4){
                // Hall buttress, pinnacle and a flying arch to the nave wall.
                V q{s*(hall+.55f),0,v+3.75f};
                m.box(q+y*6.7f,{1.9f,13.4f,1.25f},cream,.34f);
                m.box(q+y*3.4f+x*s*.8f,{1.9f,6.8f,1.55f},stone,.28f);
                m.box(q+y*13.5f,{2.3f,.5f,1.7f},pale,.42f);
                m.cyl(q+y*13.7f,1.02f,.14f,4.6f,5,white,.34f);
                m.cyl(q+y*18.2f,.22f,0,1.f,5,pale,.45f);
                V wall{s*(nave+.3f),21.6f,q.z},foot=q+y*13.7f;
                for(int k=0;k<5;k++){
                    auto rib=[&](int i){float t=i/5.f;return lerp(foot,wall,t)+y*(1.5f*sinf(t*PI*.5f)-1.5f*t);};
                    m.beam(rib(k),rib(k+1),.55f,cream,.34f);
                }
                m.box({s*(nave+.3f),20.6f,q.z},{.9f,5.1f,1.1f},cream,.34f);
            }
            if(j%2==0) {
                V p{s*8.45f,28.7f,v};
                m.box(p,{3.1f,3.31f,2.88f},white,.29f);
                lancet(m,p+x*(s*1.66f)-y*1.47f,x*s,.85f,2.63f);
                m.cyl(p+y*1.55f,2.22f,0,3.36f,4,0xb05d30,.17f);
            }
        }
    }
    {   // South porch: pointed arch under a tiled gable, twin doors, carved tympanum.
        constexpr float half=4.8f,open=3.1f,spring=4.3f,peak=8.7f,eave=7.7f,top=14,deep=5.2f;
        auto at=[&](float d,float h,float v){return V{-hall-d,h,-17.2f+v};};
        auto rake=[&](float v){return std::lerp(top,eave,fabsf(v)/half);};
        auto bend=[&](int i,float grow){   // 0 left springer, 8 apex, 16 right springer
            float t=1-abs(i-8)/8.f,w=(open+grow)*(1-.27f*t-.73f*t*t);
            return std::array<float,2>{i<8?-w:w,spring+(peak+grow*1.5f-spring)*t};
        };
        for(int i=0;i<16;i++){
            auto a=bend(i,0),b=bend(i+1,0);
            m.quad(at(deep,a[1],a[0]),at(deep,b[1],b[0]),at(deep,rake(b[0]),b[0]),at(deep,rake(a[0]),a[0]),white,.3f);
            m.quad(at(deep,a[1],a[0]),at(deep,b[1],b[0]),at(0,b[1],b[0]),at(0,a[1],a[0]),0xa8977c,.12f);
            for(int k=0;k<3;k++){
                auto p=bend(i,.02f+.3f*k),q=bend(i+1,.02f+.3f*k);
                m.beam(at(deep-.15f+.2f*k,p[1],p[0]),at(deep-.15f+.2f*k,q[1],q[0]),.34f,k%2?stone:pale,.3f);
            }
            // Tympanum over the lintel.
            auto l=bend(i,-.5f),r=bend(i+1,-.5f);
            float h0=5.2f;
            if(std::max(l[1],r[1])>h0)
                m.quad(at(.62f,h0,l[0]),at(.62f,h0,r[0]),at(.62f,std::max(h0,r[1]),r[0]),at(.62f,std::max(h0,l[1]),l[0]),stone,.2f);
        }
        for(float s:{-1.f,1.f}){
            m.quad(at(deep,0,open*s),at(deep,0,half*s),at(deep,rake(half),half*s),at(deep,rake(open),open*s),white,.3f);
            m.box(at(deep*.5f,eave*.5f,s*(half-.35f)),{deep,eave,.7f},white,.24f);
            m.box(at(deep*.5f,spring*.5f,s*(open+.55f)),{deep,spring,1.1f},0xa8977c,.12f);
            for(int k=0;k<3;k++)pier(m,at(deep-.1f+.22f*k,.3f,s*(open+.05f+.34f*k)),spring-.3f,.17f);
            // Corner buttress and pinnacle.
            m.box(at(deep-.1f,4.1f,s*(half+.15f)),{1.5f,8.2f,1.5f},cream,.34f);
            m.box(at(deep-.1f,8.3f,s*(half+.15f)),{1.8f,.42f,1.8f},pale,.3f);
            m.cyl(at(deep-.1f,8.5f,s*(half+.15f)),.8f,.1f,4.1f,6,pale,.3f);
            // Tiled slope, run back into the hall roof.
            auto shed=[&](int i,int j){
                float t=i/7.f;
                return at(std::lerp(-2.1f,deep+.35f,j/7.f),std::lerp(eave-.25f,top+.2f,t),s*(half+.45f)*(1-t));
            };
            for(int i=0;i<7;i++)for(int j=0;j<7;j++)
                m.quad(shed(i,j),shed(i+1,j),shed(i+1,j+1),shed(i,j+1),
                       tile[i==0||j==6?(i+j)%2:(abs(j-3)+abs(i-3)+4)%6],.17f);
            m.beam(at(deep+.3f,eave-.05f,s*(half+.4f)),at(deep+.3f,top+.35f,0),.46f,pale,.3f);
            // Door leaf with iron straps.
            m.box(at(.68f,2.7f,s*1.18f),{.25f,4.7f,2.24f},0x594742,.1f);
            for(float h:{1.2f,2.8f,4.3f})m.box(at(.83f,h,s*1.18f),{.1f,.12f,2.f},0x2b2826,0);
            m.box(at(.73f,2.7f,s*2.5f),{.5f,4.9f,.4f},pale,.3f);
        }
        m.box(at(.73f,2.7f,0),{.55f,4.9f,.28f},pale,.3f);
        m.box(at(.78f,5.2f,0),{.6f,.36f,5.4f},pale,.3f);
        // Mourners around the bed of the Virgin.
        m.box(at(.85f,5.75f,0),{.4f,.35f,2.3f},cream,.34f);
        for(int k=-3;k<=3;k++){
            float h=1.35f-.17f*abs(k);
            m.cyl(at(.82f,5.55f,.52f*k),.2f,.15f,h,7,cream,.34f);
            m.sphere(at(.82f,5.7f+h,.52f*k),{.13f,.16f,.17f},7,5,pale,.3f);
        }
        m.rod(at(deep-.05f,10.9f,0),at(deep+.12f,10.9f,0),1.05f,18,pale,.3f);
        m.rod(at(deep+.1f,10.9f,0),at(deep+.18f,10.9f,0),.76f,18,glass,.1f);
        for(int k=0;k<4;k++){
            float a=k*PI/4;V d=y*(.74f*sinf(a))+z*(.74f*cosf(a));
            m.beam(at(deep+.2f,10.9f,0)-d,at(deep+.2f,10.9f,0)+d,.11f,pale,.3f);
        }
        crossTop(m,at(deep+.3f,top+.6f,0),.5f);
        for(int k=0;k<2;k++)m.box(at(deep*.5f+.3f+.35f*k,.36f-.16f*k,0),{deep+.6f+.7f*k,.16f,2*open+1.6f*k},stone,.27f);
    }
    // Ridge crest and the folded copper flashing at each end of the tiled nave.
    m.beam({0,42.91f,-35},{0,42.91f,35},.47f,0xd79f41,.27f);
    for(int j=-25;j<=25;j++){
        V foot{0,43.12f,1.34f*j};
        for(float sign:{-1.f,1.f}){
            V edge=foot+z*(.59f*sign);
            m.tri(edge,foot+y*.66f,foot+y*.08f,0x776137,.16f);
        }
    }
    // Polygonal choir with a tiled hipped end and projecting buttresses.
    V choir{0,0,33.8f};
    for(int j=0;j<6;++j) {
        auto ray=[](int i){return x*cosf(i*PI/6)+z*sinf(i*PI/6);};
        V a=ray(j),b=ray(j+1),n=norm(a+b);
        V l=choir+a*10.6f,r=choir+b*10.6f;
        m.quad(l,l+y*22.97f,r+y*22.97f,r,white,.24f);
        lancet(m,choir+n*10.34f+y*5,n,1.95f,15.74f);
        m.cyl(l,.92f,.72f,22.94f,6,cream,.32f);
        m.cyl(l+y*22.94f,1.06f,.04f,4.61f,6,pale,.39f);
        m.beam(l+y*22.98f,r+y*22.98f,.72f,cream,.36f);
        auto roofPoint=[&](int row,int col){
            return choir+y*(23+row*.82f)+lerp(a,b,col/8.f)*(11.5f*(1-row/18.f));
        };
        for(int t=0;t<18;++t)for(int k=0;k<8;++k)
            m.quad(roofPoint(t,k),roofPoint(t+1,k),roofPoint(t+1,k+1),roofPoint(t,k+1),
                   tile[(abs(k-4)+abs(t%8-4)+2)%6],.18f);
    }
    // Tall octagonal Gothic belfry with openwork traceries and corner pinnacles.
    V tower{-9.7f,0,-29.71f};
    m.box(tower+y*14,{14,28,14},white,.3f);
    for(float s:{-1.f,1.f}) for(float d:{-1.f,1.f}) {
        V p=tower+V{s*6.41f,0,d*6.41f};
        m.box(p+y*16.4f,{1.66f,32.8f,1.66f},cream,.37f);
        m.cyl(p+y*32.8f,1.3f,.07f,6.61f,5,pale,.45f);
        p=tower+V{s*5.11f,41,d*5.11f};
        m.cyl(p,1.03f,.8f,8.83f,6,white,.36f);
        m.cyl(p+y*8.83f,1.23f,.07f,9.5f,6,pale,.41f);
        m.cyl(p+y*18.33f,.17f,0,1.47f,6,gold,.49f);
    }
    for(int tier=0;tier<3;++tier) {
        float r=7.45f-.37f*tier;
        V p=tower+y*(27.94f+tier*7.59f);
        m.cyl(p,r,r,7.6f,8,cream,.29f);
        m.cyl(p,r+.74f,r+.61f,.59f,8,pale,.42f);
        for(int j=0;j<8;++j) {
            float a=(j+.5f)*PI/4;
            V u=x*cosf(a)+z*sinf(a);
            lancet(m,p+y*1.2f+u*(r*.925f+.07f),u,1.52f,5.85f);
            m.cyl(p+u*(r+.14f)+cross(u,y)*2.5f,.29f,.22f,7.6f,5,pale,.43f);
        }
    }
    for(int j=0;j<8;++j) {
        float a=j*PI/4;
        V u=x*cosf(a)+z*sinf(a);
        m.beam(tower+y*50.74f+u*6.98f,tower+y*79.16f,.237f,pale,.4f);
        for(int j=0;j<7;++j)
            m.cyl(tower+y*(51.13f+3.67f*j)+u*(6.69f-.87f*j),.33f,.068f,1.75f,5,pale,.38f);
    }
    m.cyl(tower+y*50.69f,7.13f,0,28.7f,8,0xb2a99a,.22f);
    for(int j=0;j<8;++j){
        float a=(j+.5f)*PI/4;
        V n=x*cosf(a)+z*sinf(a),u=cross(n,y);
        for(int k=0;k<5;++k){
            float level=52.13f+4.13f*k;
            auto pt=[&](float h){return tower+y*h+n*(6.587f*(79.39f-h)/28.7f+.04f);};
            float half=.58f-.087f*k;
            for(float sign:{-1.f,1.f}){
                V offset=u*(half*1.24f*sign);
                V a=pt(level)+offset,b=pt(level+1.23f)+offset,c=pt(level+2.12f)+offset;
                V side=u*half;
                m.quad(a-side,a+side,b+side,b-side,0x5c554e,.06f);
                m.tri(b-side,b+side,c,0x514b46,.05f);
                for(float d:{-1.f,1.f})m.beam(b+side*d,c,.112f,pale,.3f);
            }
        }
    }
    crossTop(m,tower+y*79.35f,1.08f);
    V west{9.1f,0,-29.49f};
    m.box(west+y*15.7f,{12.7f,31.4f,12.3f},white,.26f);
    for(float h:{15.f,25.f,31.f}) m.box(west+y*h,{13.1f,.58f,12.91f},cream,.41f);
    // Steep tiled roof set square on the short tower: diamonds between plain
    // border courses, stone hips, and a pinnacle on each corner.
    for(V n:{x,-x,z,-z}){
        V u=cross(n,y);
        float out=n.x!=0?6.95f:6.75f,wide=n.x!=0?6.75f:6.95f;
        auto pt=[&](int row,float col){
            float t=row/18.f;
            return west+y*(31.25f+14.2f*t)+(n*out+u*(wide*(col/6-1)))*(1-t);
        };
        for(int i=0;i<18;i++)for(int j=0;j<12;j++){
            int d=(abs(2*j-11)/2+abs(i%10-5))%6;
            constexpr int pattern[]={5,1,0,3,4,2};
            int k=i<2||i>15||j==0||j==11?(i+j)%2:pattern[d];
            m.quad(pt(i,j),pt(i+1,j),pt(i+1,j+1),pt(i,j+1),tile[k],.17f);
        }
        m.beam(pt(0,0),pt(17,0),.4f,pale,.3f);
        V corner=west+y*31.2f+(n*out+u*wide)*.93f;
        m.cyl(corner,.72f,.6f,1.7f,6,cream,.34f);
        m.cyl(corner+y*1.7f,.86f,.08f,3.9f,6,pale,.3f);
    }
    crossTop(m,west+y*45.46f,.75f);
    // Recessed west portal under the rose, and punched openings on both
    // outer faces of the square towers below the steeples.
    V entry{0,.16f,-34.18f};
    lancet(m,entry,-z,3.236f,11.64f);
    for(int j=0;j<4;j++){
        V p=entry-z*(.43f+.447f*j);
        float w=3.34f+.455f*j;
        for(float s:{-1.f,1.f}){
            V leg=p+x*(s*w),peak=p+y*(12.1f+j*.48f);
            pier(m,leg,6.12f,.299f);
            V shoulder=leg+y*6.12f;
            m.beam(shoulder,peak,.505f,j%2?cut:bed,.239f);
        }
    }
    for(float s:{-1.f,1.f}){
        V p=entry+x*(1.48f*s)-z*.155f;
        m.box(p+y*3.13f,{2.876f,6.11f,.214f},0x584533,.101f);
        for(int i=0;i<6;i++)m.box(p+y*(.661f+i)-z*.134f,{2.7f,.098f,.102f},0x312d2a,.06f);
    }
    lancet(m,{0,15.68f,-34.12f},-z,2.97f,7.093f);
    for(float s:{-1.f,1.f}){
        V base=s<0?tower:west;
        for(V n:{-z,x*s}){
            V q=base+n*(s<0?7.13f:6.58f);
            for(float v:{-1.f,1.f}){
                lancet(m,q+y*4.62f+cross(n,y)*v*2.591f,n,1.42f,8.93f);
                lancet(m,q+y*16.31f+cross(n,y)*v*2.591f,n,1.57f,8.55f);
            }
        }
    }
    // Light creamy limestone, warm enough to stay cream under blue skylight.
    // The names are shared with the bastion, so change only this mesh.
    constexpr C fresh[][2]={{white,0xdfcaae},{cream,0xe3cdaf},{stone,0xcdb698},{pale,0xecdac0},
        {0xb2a99a,0xd8c4a7},{0xcfc3ad,0xe8d5b9},{0xcec1ac,0xe8d5b9},{0xcfc4b2,0xe8d5b9},{0x8a7c6b,0x9f8c70},
        {0xa8977c,0xb5a083},{lime,0xe3cfb2},{cut,0xecdac0},{bed,0xc6af92},{soot,0x9f8c70},{0xcabdac,0xddc9ac}};
    // Retain full tower and eaves heights while fitting the surveyed
    // west front to apse length. Rotate packed vertex normals accordingly.
    for(size_t i=first;i<m.v.size();i++){
        auto &v=m.v[i];
        for(auto& [from,to]:fresh)if(v.color==from){v.color=to;break;}
        v.p.z=(v.p.z-4.65f)*.743f;
        v.n=norm({v.n.x,v.n.y,v.n.z/.743f});
    }
}

// Gilded roman capitals on the west front, one unit tall. Verticals are heavy,
// horizontals and upstrokes light. Holds only the letters the motto needs.
inline void motto(Mesh& m,V centre,float tall,float width,C ink) {
    constexpr char text[]="EGO SUM VIA VERITAS ET VITA";
    constexpr float T=.17f,t=.065f;
    float pen=0,gap=0;
    auto at=[&](float u,float v){return centre+z*(pen+u*tall)+y*((v-.5f)*tall);};
    auto stroke=[&](float a,float b,float c,float d,float w){
        m.quad(at(a-w/2,b),at(a+w/2,b),at(c+w/2,d),at(c-w/2,d),ink,.38f);
    };
    auto flat=[&](float a,float b,float v,float w=t){stroke((a+b)/2,v-w/2,(a+b)/2,v+w/2,b-a);};
    auto foot=[&](float u,float v,float w=.3f){flat(u-w/2,u+w/2,v?1-.022f:.022f,.045f);};
    auto bow=[&](float u,float v,float rx,float ry,float from,float to,float w=T){
        for(int i=0;i<12;i++){
            float a=std::lerp(from,to,i/12.f)*PI/180,b=std::lerp(from,to,(i+1)/12.f)*PI/180;
            m.quad(at(u+rx*cosf(a),v+ry*sinf(a)),at(u+rx*cosf(b),v+ry*sinf(b)),
                   at(u+(rx-w)*cosf(b),v+(ry-t)*sinf(b)),at(u+(rx-w)*cosf(a),v+(ry-t)*sinf(a)),ink,.38f);
        }
    };
    auto wide=[](char c){
        switch(c){case 'E':return .62f;case 'G':return .80f;case 'O':return .84f;case 'S':return .56f;
            case 'U':return .78f;case 'M':return .98f;case 'I':return .30f;case 'R':return .76f;
            case 'T':return .70f;case ' ':return .34f;default:return .82f;}
    };
    float total=0;
    for(int i=0;text[i];i++)total+=wide(text[i])*tall;
    gap=(width-total)/(sizeof(text)-2);
    pen=-width*.5f;
    for(int i=0;text[i];i++){
        switch(text[i]){
            case 'E':stroke(.15f,0,.15f,1,T);flat(.02f,.58f,1-t/2);flat(.02f,.60f,t/2);flat(.2f,.44f,.52f);
                stroke(.555f,.80f,.565f,1,.05f);stroke(.60f,0,.575f,.23f,.05f);stroke(.44f,.42f,.44f,.62f,.045f);break;
            case 'G':bow(.42f,.5f,.41f,.5f,42,318);stroke(.66f,.1f,.66f,.42f,.15f);flat(.52f,.79f,.42f,.045f);
                stroke(.71f,.74f,.71f,.97f,.045f);break;
            case 'O':bow(.42f,.5f,.41f,.5f,0,180);bow(.42f,.5f,.41f,.5f,180,360);break;
            case 'S':bow(.28f,.745f,.25f,.255f,35,270,.15f);bow(.28f,.265f,.26f,.265f,90,-145,.15f);
                stroke(.49f,.74f,.49f,.97f,.045f);stroke(.045f,.03f,.045f,.27f,.045f);break;
            case 'U':stroke(.16f,.32f,.16f,1,T);stroke(.63f,.32f,.63f,1,t);foot(.16f,1);foot(.63f,1,.24f);
                bow(.37f,.33f,.295f,.33f,180,360,.12f);break;
            case 'M':stroke(.13f,0,.13f,1,t);stroke(.84f,0,.84f,1,T);stroke(.16f,1,.47f,.04f,T);
                stroke(.47f,.04f,.80f,1,t);foot(.13f,0,.24f);foot(.84f,0);foot(.10f,1,.2f);foot(.87f,1,.22f);break;
            case 'V':stroke(.15f,1,.42f,0,T);stroke(.42f,0,.69f,1,t);foot(.15f,1);foot(.69f,1,.24f);break;
            case 'A':stroke(.13f,0,.40f,1,t);stroke(.40f,1,.67f,0,T);flat(.21f,.60f,.33f);foot(.13f,0,.24f);foot(.67f,0);break;
            case 'I':stroke(.15f,0,.15f,1,T);foot(.15f,0);foot(.15f,1);break;
            case 'R':stroke(.15f,0,.15f,1,T);foot(.15f,0);flat(.02f,.33f,1-t/2);flat(.2f,.33f,.49f);
                bow(.33f,.7275f,.26f,.2725f,90,-90);stroke(.38f,.48f,.64f,0,T);foot(.68f,0,.2f);break;
            case 'T':stroke(.35f,0,.35f,1,T);foot(.35f,0);flat(.03f,.67f,1-t/2);
                stroke(.05f,.78f,.045f,1,.05f);stroke(.65f,.78f,.655f,1,.05f);break;
        }
        pen+=wide(text[i])*tall+gap;
    }
}

inline void basilica(Mesh& m) {
    // Grey limestone under grey green copper, as on the west front.
    constexpr C wall=0x9e988e,roof=0x4e5755;
    const size_t first=m.v.size();
    auto hood=[&](V p,V normal,float half,float rise){
        V u=cross(normal,y),a=p-u*half,b=p+u*half,c=p+y*rise;
        m.tri(a,b,c,0xac9c85,.18f);
        m.beam(a,b,.24f,cream,.31f);
        for(V end:{a,b}){
            m.beam(end,c,.32f,cream,.34f);
            m.beam(end+y*.21f,c+y*.21f,.18f,slate,.12f);
            m.quad(end,c,c-normal*1.27f,end-normal*1.27f,roof,.07f);
        }
    };
    // Round copper shell, 48 by 24 with shared normals. High byte 32 keeps
    // those normals through the map transform. Twelve standing ribs.
    auto cupola=[&](V c,float r,float h,float top,float rib){
        auto at=[&](int i,int j){
            float a=i*PI/24,b=j*top/24;
            return Vertex{c+y*(h*sinf(b))+ray(a)*(r*cosf(b)),roof|0x20000000u,
                norm(ray(a)*(cosf(b)/r)+y*(sinf(b)/h)),.14f};
        };
        for(int i=0;i<48;i++)for(int j=0;j<24;j++){
            Vertex q[]={at(i,j),at(i,j+1),at((i+1)%48,j+1),at((i+1)%48,j)};
            for(int k:{0,1,2,0,2,3})m.v.push_back(q[k]);
            if(i%4==0&&j%2==0)m.beam(q[0].p,at(i,j+2).p,rib,slate,.1f);
        }
    };
    // Window frame on a wall: moulded jambs, sill on two consoles, cornice
    // and an optional gable. p is the middle of the wall at height zero.
    auto surround=[&](V p,V n,float half,float foot,float top,bool gable){
        V u=cross(n,y);
        auto bar=[&](float at,float h,float w,float tall,float out,C c){
            m.prism(p+u*at+y*h+n*(out*.5f),u*(w*.5f),y*(tall*.5f),n*(out*.5f),c,.31f);
        };
        for(float s:{-1.f,1.f}){
            bar(s*half,(foot+top)*.5f,.62f,top-foot,.42f,cream);
            bar(s*(half-.06f),(foot+top)*.5f,.26f,top-foot,.56f,pale);
            bar(s*(half-.1f),foot-.62f,.5f,.75f,.5f,stone);
        }
        bar(0,foot-.12f,2*half+1.15f,.32f,.85f,pale);
        bar(0,top+.18f,2*half+.9f,.42f,.6f,cream);
        bar(0,top+.5f,2*half+1.4f,.24f,.95f,pale);
        if(gable)hood(p+y*(top+.66f)+n*.8f,n,half+.72f,1.12f);
    };
    // Flat leading just in front of the glass of a round-headed window.
    auto leading=[&](V p,V n,float r,float h){
        V u=cross(n,y);
        auto line=[&](V a,V b,V w){m.quad(a-w,b-w,b+w,a+w,0x23282c,0);};
        p+=n*.05f;
        for(float d:{-.36f,.36f})line(p+u*(r*d),p+u*(r*d)+y*(h+.8f*r),u*.055f);
        for(int k=1;k<=5;k++){V q=p+y*(h*k/5.f);line(q-u*(.86f*r),q+u*(.86f*r),y*.05f);}
    };
    // The nave block leaves a porch open behind the great west arch:
    // 15.4 m wide and as deep as the piers beside it.
    constexpr float porch=-35.2f,jamb=7.7f;
    auto block=[&](float h,float tall,float grow,C c,float g){
        float a=42+grow,b=28.5f+grow,in=porch+grow*.3f;
        m.box({(a+in)*.5f,h,0},{a-in,tall,2*b},c,g);
        for(float s:{-1.f,1.f})
            m.box({(in-a)*.5f,h,s*(b+jamb)*.5f},{in+a,tall,b-jamb},c,g);
    };
    block(14.56f,29.12f,0,wall,.25f);
    block(2,1.56f,.9f,cream,.36f);
    m.box({(porch-42)*.5f,26.8f,0},{42+porch,4.6f,2*jamb},wall,.25f);
    for(float h:{27.f,29.6f,31.f}) m.box({0,h,0},{85.8f,1.56f,58.6f},cream,.36f);
    // Four seamed copper roofs meet under the drum as a cross. a-b is the
    // eave and d-c the ridge. A low skirt drains the corners between them.
    auto copper=[&](V a,V b,V c,V d){
        V up=norm(cross(b-a,d-a));
        if(up.y<0)up=-up;
        m.quad(a,b,c,d,roof,.05f);
        int seams=int(length(b-a)/1.55f);
        V w=norm(b-a)*.07f;
        for(int i=1;i<seams;i++){
            V p=lerp(a,b,i/float(seams)),q=lerp(d,c,i/float(seams)),h=up*.17f;
            m.quad(p-w,p+h,q+h,q-w,roof,.05f);
            m.quad(p+w,q+w,q+h,p+h,roof,.05f);
        }
    };
    constexpr float eave=31.83f,flat=34.1f,ridge=40.4f,cx=3;
    for(float s:{-1.f,1.f}){
        copper({-42.5f,eave,28.9f*s},{42.5f,eave,28.9f*s},{33,flat,19.5f*s},{-33,flat,19.5f*s});
        copper({42.5f*s,eave,-28.9f},{42.5f*s,eave,28.9f},{33*s,flat,19.5f},{33*s,flat,-19.5f});
        m.quad({-33,flat,0},{33,flat,0},{33,flat,19.5f*s},{-33,flat,19.5f*s},roof,.05f);
        // Portico roof, at the pitch of its pediment.
        copper({-48.5f,29.55f,17.75f*s},{-14,29.55f,17.75f*s},{-14,36.75f,0},{-48.5f,36.75f,0});
        // Choir, hipped towards the back.
        copper({cx,eave,14*s},{42.3f,eave,14*s},{34,ridge,0},{cx,ridge,0});
        // Transept, closed by a stone gable over each side front.
        for(float d:{-1.f,1.f}){
            copper({cx+14*d,eave,28.7f*s},{cx+14*d,eave,0},{cx,ridge,0},{cx,ridge,28.7f*s});
            m.beam({cx+14*d,eave+.1f,28.9f*s},{cx,ridge+.1f,28.9f*s},.86f,cream,.3f);
        }
        m.tri({cx-14,eave,28.6f*s},{cx+14,eave,28.6f*s},{cx,ridge,28.6f*s},wall,.25f);
        m.rod({cx,35.1f,28.5f*s},{cx,35.1f,28.75f*s},1.5f,20,cream,.3f);
        m.rod({cx,35.1f,28.7f*s},{cx,35.1f,28.86f*s},1.12f,20,glass,.1f);
    }
    m.tri({42.3f,eave,-14},{42.3f,eave,14},{34,ridge,0},roof,.05f);
    for(float s:{-1.f,1.f}) {
        for(int j=-3;j<=4;++j) {
            V p{j*8.7f,0,28.61f*s};
            arch(m,p+y*10,x*(-s),2.4f,9.1f,.56f,true);
            leading(p+y*10,z*s,2.4f,9.1f);
            surround(p-z*(.11f*s),z*s,2.98f,9.8f,22.1f,j%2==0);
            m.box(p+y*14+x*4,{1.32f,25,1.62f},cream,.32f);
        }
        V p{-36,0,27*s};
        m.box(p+y*17.4f,{14,34.8f,13.7f},wall,.32f);
        arch(m,p-x*7.2f+y*6,-z,2.17f,5.21f,.76f,true);
        arch(m,p-x*7.2f+y*20,-z,2.06f,3.7f,.76f,true);
        leading(p-x*7.2f+y*6,-x,2.17f,5.21f);
        leading(p-x*7.2f+y*20,-x,2.06f,3.7f);
        surround(p-x*7,-x,2.75f,5.7f,13.55f,true);
        surround(p-x*7,-x,2.65f,19.7f,26.25f,false);
        for(float dy:{3.f,15.4f,17.f,29.7f})m.box(p+y*dy,{14.84f,.57f,14.38f},cream,.38f);
        for(float d:{-1.f,1.f}) {
            V q=p-x*7.19f+z*(5.49f*d);
            m.box(q+y*16,{.93f,29,1.26f},cream,.34f);
            for(int k=0;k<18;++k)
                m.box(q+y*(2.12f+k*1.59f),{1.09f,1.51f,1.56f},k%3?white:stone,.32f);
        }
        m.cyl(p+y*56.74f,1.91f,1.04f,2.63f,12,0x66543b,.2f);
        m.cyl(p+y*56.6f,2.26f,1.88f,.55f,12,0x8c7548,.22f);
        m.beam(p-x*4+y*59.43f,p+x*4+y*59.43f,.47f,shadow,.13f);
        m.box(p+y*42.4f,{10.69f,16.2f,10.65f},cream,.34f);
        for(float h:{2.f,31.4f,33.3f,34.7f,44.3f,50.98f,52.1f,64.6f})
            m.box(p+y*h,{13.92f,1.f,13.6f},pale,.39f);
        for(V n:{x,z,-x,-z}) {
            V u=cross(n,y);
            arch(m,p+n*5.43f+y*35.16f,u,2.28f,5.92f,.93f,true);
            arch(m,p+n*4.26f+y*52.49f,u,4.32f,6.7f,1.47f);
            hood(p+n*5.95f+y*43.76f,n,3.91f,1.46f);
            hood(p+n*6.85f+y*64.93f,n,6.08f,2.21f);
            V q=p+n*5.46f+y*47.62f;
            m.rod(q,q+n*.22f,1.948f,16,gold,.5f);
            m.rod(q+n*.21f,q+n*.37f,1.78f,24,0x191f26,.04f);
            q+=n*.42f;
            for(int j=0;j<12;++j) {
                V a=u*cosf(PI*j/6)+y*sinf(PI*j/6);
                m.beam(q+a*1.19f,q+a*1.65f,.185f,gold,.49f);
            }
            m.beam(q,q+y*1.08f+u*.42f,.141f,gold,.79f);
            m.beam(q,q-y*.16f-u*1.39f,.16f,gold,.83f);
            m.cyl(p+y*35+n*5+u*5,.61f,.53f,15.94f,7,pale,.42f);
            m.cyl(p+y*52+n*4.9f+u*4.9f,.8f,.69f,11.4f,7,cream,.4f);
            m.cyl(p+y*65+n*5+u*5,.44f,.027f,3.85f,6,cream,.45f);
        }
        m.cyl(p+y*65,6.13f,5.38f,4.51f,12,wall,.29f);
        m.cyl(p+y*69.4f,6.26f,6.11f,.61f,12,cream,.42f);
        cupola(p+y*70,5.71f,6.77f,1.45f,.16f);
        // Open lanterns rather than closed cylinders on both bell towers.
        m.cyl(p+y*76,2.49f,2.34f,.55f,16,slate,.18f);
        for(int j=0;j<8;j++){
            V d=x*cosf(j*PI/4)+z*sinf(j*PI/4);
            m.cyl(p+y*76.4f+d*1.68f,.24f,.19f,2.76f,6,roof,.13f);
            m.cyl(p+y*78.83f+d*1.68f,.29f,.32f,.29f,6,gold,.33f);
            V q=p+y*68.1f+d*5.78f;
            m.rod(q-d*.49f,q+d*.12f,.44f,9,0x282529,.09f);
        }
        m.cyl(p+y*79,2.51f,2.44f,.27f,16,slate,.14f);
        m.cyl(p+y*79,2.39f,.28f,3.09f,8,roof,.2f);
        crossTop(m,p+y*82,.97f);
    }
    for(int i:{-3,-2,2,3}) {
        V p{-45,1.16f,4.52f*i};
        m.cyl(p,1.41f,1.22f,25.1f,10,cream,.32f);
        m.cyl(p+y*24.56f,1.27f,1.91f,1.79f,10,pale,.42f);
    }
    {   // West arch: coffered barrel vault on imposts and free columns, a
        // marble doorway in the back wall and a gold mosaic filling the lunette.
        constexpr float r=5.6f,spring=18.6f,face=-45.6f,back=porch-.02f;
        constexpr C shade=0x847e73,marble=0x6d5049;
        auto at=[&](float a,float rad,float dx){return V{dx,spring+rad*sinf(a),rad*cosf(a)};};
        constexpr int n=24;
        for(int i=0;i<n;i++){
            float a=i*PI/n,b=(i+1)*PI/n;
            V p=at(a,r,face),q=at(b,r,face);
            m.quad(p,q,{face,26.3f,q.z},{face,26.3f,p.z},wall,.2f);
            // Archivolt with a stepped outer moulding.
            for(int k=0;k<2;k++){
                float lo=k?6.75f:r-.02f,hi=k?7.2f:6.75f,x0=face-(k?.46f:.3f);
                m.quad(at(a,lo,x0),at(b,lo,x0),at(b,hi,x0),at(a,hi,x0),k?pale:cream,.31f);
                m.quad(at(a,hi,x0),at(b,hi,x0),at(b,hi,face),at(a,hi,face),pale,.31f);
                m.quad(at(a,lo,x0),at(b,lo,x0),at(b,lo,face),at(a,lo,face),shade,.1f);
            }
            for(int j=0;j<6;j++){
                float x0=std::lerp(face,back,j/6.f),x1=std::lerp(face,back,(j+1)/6.f);
                bool rib=j==0||j==3||i%4==0;
                m.quad(at(a,r,x0),at(a,r,x1),at(b,r,x1),at(b,r,x0),rib?0x98928a:shade,.1f);
            }
        }
        m.box({face-.35f,25.1f,0},{.95f,2.3f,1.15f},pale,.31f);
        m.box({porch+.03f,10.1f,0},{.1f,17.2f,2*jamb},shade,.1f);
        m.box({-36.6f,1.36f,0},{2.9f,.3f,2*jamb},0x7d776c,.05f);
        for(float s:{-1.f,1.f}){
            m.quad({face,spring,r*s},{face,spring,(jamb+.1f)*s},{face,26.3f,(jamb+.1f)*s},{face,26.3f,r*s},wall,.2f);
            m.box({-43.6f,13.9f,s*(jamb+17)*.5f},{3.2f,24.8f,17-jamb},wall,.25f);
            m.rod({face+.1f,24.95f,6.75f*s},{face-.22f,24.95f,6.75f*s},.78f,20,pale,.31f);
            m.rod({face-.2f,24.95f,6.75f*s},{face-.3f,24.95f,6.75f*s},.55f,16,shade,.1f);
            m.box({(face+porch)*.5f,17.4f,6.62f*s},{porch-face+.2f,1.9f,2.46f},cream,.31f);
            m.box({(face+porch)*.5f,18.42f,6.57f*s},{porch-face+.7f,.36f,2.75f},slate,.12f);
            for(float dx:{-44.55f,-38.4f}){
                V p{dx,1.5f,6.3f*s};
                m.box(p+y*.95f,{1.9f,1.9f,1.9f},pale,.31f);
                m.cyl(p+y*1.9f,.92f,.78f,.4f,16,cream,.31f);
                m.cyl(p+y*2.3f,.76f,.66f,11.5f,16,cream,.31f);
                m.cyl(p+y*13.8f,.68f,1.08f,1.2f,16,pale,.31f);
            }
        }
        // Doorway: red marble frame, pale jambs, two bronze leaves and an
        // upper panel with a relief roundel between finials.
        auto slab=[&](float h,float tall,float half,float out,C c,float g=.1f){
            m.box({back-out*.5f,h,0},{out,tall,2*half},c,g);
        };
        slab(5.75f,8.5f,2.75f,.4f,marble);
        slab(5.45f,7.9f,2.2f,.52f,0x9f998e);
        slab(5.15f,7.3f,1.8f,.58f,0x2c2320,0);
        for(float s:{-1.f,1.f})for(int j=0;j<4;j++){
            V q{back-.6f,2.45f+1.78f*j,.88f*s};
            m.box(q,{.1f,1.66f,1.6f},0x5c4231,.1f);
            m.box(q-x*.07f,{.08f,1.2f,1.12f},0x463125,.1f);
        }
        slab(10.35f,.8f,3.05f,.75f,marble);
        slab(10.9f,.3f,3.3f,1.05f,0x9f998e);
        slab(12.9f,3.7f,1.95f,.45f,marble);
        slab(14.9f,.35f,2.3f,.75f,0x9f998e);
        m.rod({back-.4f,12.9f,0},{back-.56f,12.9f,0},1.3f,24,0x9f998e,.1f);
        m.rod({back-.5f,12.9f,0},{back-.62f,12.9f,0},1.02f,24,shade,.1f);
        for(float s:{-1.f,1.f}){
            m.cyl({back-.5f,11.05f,2.65f*s},.4f,.2f,1.1f,10,marble,.1f);
            m.sphere({back-.5f,12.4f,2.65f*s},{.27f,.36f,.27f},10,6,marble,.1f);
        }
        slab(spring-.3f,.6f,r,.5f,cream,.2f);
        // Gold mosaic in the lunette: Christ on clouds between two angels.
        // Flat outlines in units of the arch radius, one thin layer apart.
        using P=std::array<float,2>;
        auto put=[&](P p,int layer){return V{back-.05f-.035f*layer,spring+p[1]*r,p[0]*r};};
        auto shape=[&](std::initializer_list<P> edge,int layer,C c){
            P mid{};
            for(auto p:edge){mid[0]+=p[0]/edge.size();mid[1]+=p[1]/edge.size();}
            for(auto p=edge.begin();p!=edge.end();++p)
                m.tri(put(mid,layer),put(*p,layer),put(p+1==edge.end()?*edge.begin():p[1],layer),c,.3f);
        };
        auto oval=[&](float u,float v,float w,float h,float tilt,int layer,C c){
            auto rim=[&](int i){
                float q=i*PI/10,s=w*cosf(q),t=h*sinf(q);
                return put({u+s*cosf(tilt)-t*sinf(tilt),std::max(0.f,v+s*sinf(tilt)+t*cosf(tilt))},layer);
            };
            for(int i=0;i<20;i++)m.tri(put({u,std::max(0.f,v)},layer),rim(i),rim(i+1),c,.3f);
        };
        constexpr C leaf[]={0xb98a34,0xc6983f,0xad7f2d,0xcfa34a,0xbd8f38};
        for(int i=0;i<48;i++)for(int k=0;k<4;k++){
            float q=i*PI/48,w=(i+1)*PI/48,lo=k*.225f,hi=k==3?1.f:lo+.225f;
            V l=at(q,r*lo,back-.05f),o=at(w,r*lo,back-.05f);
            m.quad(l,o,at(w,r*hi,back-.05f),at(q,r*hi,back-.05f),leaf[(i*7+k*3+i/5)%5],.3f);
            if(k==3)m.quad(at(q,r*.925f,back-.09f),at(w,r*.925f,back-.09f),at(w,r,back-.09f),at(q,r,back-.09f),
                           i%4<2?0x3a4257:0x6b3a33,.12f);
        }
        for(int i=-6;i<=6;i++)oval(i*.145f,.015f,.11f,.085f+.03f*(i*i%3),0,1,i%2?0x8b98a3:0x76858f);
        oval(0,.66f,.155f,.155f,0,1,0xe6c878);
        oval(0,.665f,.068f,.088f,0,2,0x4b3527);
        oval(0,.66f,.048f,.064f,0,3,0xb58a69);
        shape({{-.05f,.58f},{-.13f,.54f},{-.35f,.50f},{-.38f,.40f},{-.20f,.42f},{-.16f,.36f},{-.22f,.03f},
               {.22f,.03f},{.16f,.36f},{.20f,.42f},{.38f,.40f},{.35f,.50f},{.13f,.54f},{.05f,.58f}},2,0x7a3a33);
        shape({{.0f,.57f},{.11f,.53f},{.16f,.36f},{.24f,.03f},{-.05f,.03f},{-.12f,.17f},{-.02f,.30f}},3,0x3b4d6d);
        for(int i=0;i<4;i++)shape({{-.10f+.07f*i,.33f},{-.09f+.07f*i,.33f},{-.12f+.09f*i,.05f},{-.14f+.09f*i,.05f}},4,i<1?0x5d2a26:0x2b3a55);
        for(float s:{-1.f,1.f}){
            oval(.40f*s,.46f,.035f,.045f,0,3,0xb58a69);
            float u=.62f*s;
            oval(u+.12f*s,.33f,.055f,.20f,-.42f*s,1,0xc3bba9);
            oval(u+.07f*s,.29f,.045f,.17f,-.20f*s,2,0xd8d1c1);
            oval(u-.02f*s,.47f,.085f,.085f,0,3,0xe6c878);
            oval(u-.02f*s,.47f,.042f,.052f,0,4,0xb58a69);
            shape({{u-.05f*s,.41f},{u-.17f*s,.36f},{u-.18f*s,.31f},{u-.08f*s,.30f},{u-.13f*s,.04f},
                   {u+.12f*s,.04f},{u+.07f*s,.30f},{u+.04f*s,.41f}},3,s<0?0x5d7463:0x7d6277);
        }
    }
    // Architrave, frieze with the red granite tablet, and cornice.
    m.box({-44.63f,27.65f,0},{7,2.9f,34.04f},cream,.32f);
    m.box({-44.63f,26.42f,0},{7.24f,.42f,34.28f},stone,.27f);
    m.box({-44.63f,26.82f,0},{7.44f,.26f,34.48f},pale,.4f);
    m.box({-48.15f,27.67f,0},{.16f,1.3f,23.2f},0x74504a,.1f);
    motto(m,{-48.27f,27.67f,0},.92f,20.3f,0xd9a845);
    m.tri({-47.84f,29,-17},{-47.84f,29,17},{-47.84f,36,0},wall,.31f);
    for(float s:{-1.f,1.f}) m.beam({-47.9f,29,s*17},{-47.9f,36,0},1.04f,cream,.44f);
    m.box({-47.92f,36.1f,0},{1.04f,.86f,.62f},cream,.44f);
    for(int i=0;i<7;++i) m.box({-43.f-i*.56f,1.39f-i*.21f,0},{10,.28f,35},stone,.27f);
    // Figures in the pediment.
    for(int i=-6;i<=6;++i) {
        float h=4.87f-.62f*abs(i);
        V p{-48.02f,29.14f,i*2.01f};
        // Robe, shoulders, head, and one arm that changes side.
        m.cyl(p,.62f,.40f,h*.50f,9,cream,.2f);
        m.cyl(p+y*(h*.50f),.40f,.55f,h*.20f,9,cream,.2f);
        m.cyl(p+y*(h*.70f),.55f,.16f,h*.08f,9,cream,.2f);
        m.sphere(p+y*(h*.86f),{.24f,.075f*h,.26f},9,6,pale,.2f);
        m.beam(p+y*(h*.70f)+z*(i%2?.5f:-.5f),p+y*(h*(.52f+.05f*(abs(i)%3)))+z*(i%2?1.05f:-1.05f),.2f,cream,.2f);
    }
    for(int i=-19;i<=19;++i)
        m.box({-48.12f,28.72f,i*.84f},{.6f,.5f,.47f},pale,.4f);
    for(int i=0;i<17;++i)for(int j=-13;j<=13;++j) {
        V p{-54.f-i*2,.039f,j*2.f};
        int ring=int(hypotf(i-8,j));
        m.box(p,{1.99f,.09f,1.99f},ring%5==0?0x766d62:(i+j)%2?0xb2a695:0xb9ad9b,.15f);
        if((i*19+j*13)%37==0) visitors(m,p+y*.05f,i+14+j);
    }
    V dome{3,0,0};
    m.cyl(dome+y*31,19.39f,18.84f,24.81f,24,wall,.31f);
    for(float h:{34.f,36.f,50.f,53.f,55.6f})
        m.cyl(dome+y*h,20.07f,20.21f,1.13f,24,cream,.41f);
    for(int i=0;i<24;++i) {
        float a=2*PI*(i+.5f)/24;
        V d=x*cosf(a)+z*sinf(a),u=cross(d,y);
        arch(m,dome+d*19.27f+y*37.39f,u,1.65f,8.23f,.55f,true);
        m.cyl(dome+d*19.49f+y*36.65f+u*2.51f,.54f,.46f,13.6f,7,cream,.44f);
    }
    // The high windows have narrow dark leadwork and a slightly cool sky reflection.
    for(int i=0;i<24;i++){
        float a=2*PI*(i+.5f)/24;
        V n=x*cosf(a)+z*sinf(a),u=cross(n,y);
        V q=dome+n*19.32f+y*37.49f;
        for(int j=-2;j<=2;j++){
            V v=q+u*(j*.54f);
            m.quad(v-u*.255f,v+u*.255f,v+u*.255f+y*8,v-u*.255f+y*8,
                   (i+j)%4?0x3e474d:0x48515a,.08f);
        }
        for(int j=0;j<7;j++)m.beam(q+y*(1.18f*j)+n*.06f-u*1.38f,q+y*(1.18f*j)+n*.06f+u*1.38f,.069f,0x272a2d);
    }
    m.cyl(dome+y*56.56f,17.32f,16.65f,5.07f,24,stone,.31f);
    for(int j=0;j<96;j++){
        float a=j*PI/48;
        V n=x*cosf(a)+z*sinf(a),u=cross(n,y);
        V q=dome+n*19.4f+y*56.67f;
        m.cyl(q,.21f,.18f,1.62f,5,j%4?stone:pale,.28f);
        m.beam(q+y*1.62f-u*.67f,q+y*1.62f+u*.67f,.29f,cream,.34f);
        if(j%12==0){
            V pane=dome+n*17.37f+y*57.45f;
            m.quad(pane-u*1.25f,pane+u*1.25f,pane+u*1.25f+y*3,pane-u*1.25f+y*3,0x35414a,.08f);
            hood(pane+y*3.26f+n*.23f,n,2.12f,1.16f);
            for(float d:{-1.f,1.f})m.cyl(pane+u*(1.4f*d),.21f,.18f,3.24f,6,cream,.34f);
        }
    }
    m.cyl(dome+y*61.27f,17.6f,17.22f,.81f,24,pale,.42f);
    cupola(dome+y*62,16.77f,20.54f,1.39f,.415f);
    m.cyl(dome+y*81.7f,5.51f,5.39f,1.4f,16,slate,.16f);
    for(int i=0;i<10;++i)
        m.cyl(dome+y*83+V{3.21f*cosf(i*PI/5),0,3.21f*sinf(i*PI/5)},.39f,.32f,5.48f,6,roof,.21f);
    m.cyl(dome+y*88.49f,4.17f,3.81f,.98f,12,slate,.21f);
    m.cyl(dome+y*89.39f,3.7f,.32f,3.5f,12,roof,.17f);
    crossTop(m,dome+y*92.9f,1.f);
    // The shared hill palette is warm. Bring its dressings to the same grey
    // stone here, with less of their own light so the relief stays readable.
    constexpr C dressed[][2]={{cream,0xa49e93},{stone,0x9e988c},{pale,0xaba599},{white,0x9f998e},
        {base,0x8b8579},{glass,0x2d3c49},{slate,0x414a48},{wall,wall},{0xac9c85,0x98928a}};
    for(size_t i=first;i<m.v.size();i++)for(auto& [from,to]:dressed)
        if(m.v[i].color==from){m.v[i].color=to;m.v[i].glow*=.45f;break;}
}
} // namespace hilltop

inline void buildSkyline(Mesh& m) {
    Mesh bastion,church,basilica;
    hilltop::terrace(bastion);
    hilltop::matthias(church);
    hilltop::basilica(basilica);
    m.append(bastion,{-345,59,-414});
    // The mapped chancel points ENE in the hill frame (OSM way 37135081).
    m.append(church,{-410,59,-410},1.515f);
    m.append(basilica,{720,9,-266});
}

namespace hilltop {
// Flat garden terrace where both stairs arrive, with a round pavilion. The
// podium stands on the arcade roof and on the level ground behind it.
inline void bazaarTerrace(Mesh& m) {
    constexpr C gravel=0xb59e81,hedge=0x435932,copper=0x77ada1;
    constexpr float top=39.14f;
    auto block=[&](float x0,float x1,float y0,float y1,float d0,float d1,C c,float g){
        m.box({(x0+x1)*.5f,(y0+y1)*.5f,285+(d0+d1)*.5f},{x1-x0,y1-y0,d1-d0},c,g);
    };
    block(-256,-245,12,38.6f,-23.5f,23.5f,stone,.14f);
    block(-245,-243.45f,26.9f,38.6f,-23.5f,23.5f,stone,.14f);
    block(-243.45f,-239.2f,26.9f,38.6f,-11.42f,11.42f,stone,.18f);
    for(int i=-1;i<=1;i++) arch(m,{-238.9f,27,285+7.f*i},z,2.55f,6.3f,.5f,true);
    // The slab leaves both stair runs open to the sky.
    block(-256.5f,-243.4f,38.6f,top,-24,24,pale,.2f);
    block(-243.4f,-238,38.6f,top,-11.42f,11.42f,pale,.2f);
    block(-256,-243.5f,top,top+.04f,-23.5f,23.5f,gravel,.05f);
    block(-243.5f,-238.4f,top,top+.04f,-11,11,gravel,.05f);
    auto rail=[&](V a,V b){
        int n=int(length(b-a)/1.1f);
        for(int i=0;i<=n;i++){
            V p=lerp(a,b,float(i)/n);
            m.box(p+y*.5f,{.28f,1,.28f},cream,.3f);
        }
        m.beam(a+y*1.1f,b+y*1.1f,.34f,pale,.35f);
    };
    auto at=[&](float u,float d){return V{u,top,285+d};};
    rail(at(-256.2f,-23.7f),at(-256.2f,23.7f));
    for(float s:{-1.f,1.f}){
        rail(at(-256.2f,23.7f*s),at(-243.7f,23.7f*s));
        rail(at(-243.7f,11.6f*s),at(-243.7f,23.7f*s));
        block(-254.6f,-245.2f,top,top+.55f,s>0?9.f:-20.f,s>0?20.f:-9.f,hedge,.05f);
        for(int i=0;i<5;i++)
            shrub(m,{-250,top+.5f,285+s*(10.3f+2.1f*i)},1.25f,1.25f,7100+i+(s>0?9:0),0xc84e65);
    }
    rail(at(-238.2f,-10.9f),at(-238.2f,10.9f));
    // Round pavilion in the middle.
    V o{-249.4f,top,285};
    m.cyl(o,4.7f,4.7f,.45f,20,stone,.2f);
    for(int i=0;i<8;i++){
        float a=2*PI*i/8+PI/8;
        V p=o+V{cosf(a)*3.6f,.45f,sinf(a)*3.6f};
        m.cyl(p,.46f,.42f,.3f,8,stone,.3f);
        m.cyl(p+y*.3f,.31f,.26f,4.3f,8,cream,.34f);
        m.cyl(p+y*4.6f,.3f,.5f,.35f,8,pale,.35f);
    }
    m.cyl(o+y*5.4f,4.25f,4.25f,.7f,20,cream,.32f);
    m.cyl(o+y*6.1f,4.6f,4.6f,.28f,20,pale,.38f);
    float r=3.95f,h=6.38f;
    for(float next:{3.7f,3.15f,2.25f,1.05f,.2f}){
        float rise=next<.5f?.42f:.6f;
        m.cyl(o+y*h,r,next,rise,20,copper,.12f);
        r=next;h+=rise;
    }
    m.sphere(o+y*(h+.35f),{.34f,.42f,.34f},7,4,gold,.5f);
}
inline void bazaar(Mesh& m) {
    constexpr C brick=0xa55536;
    // The Ybl arcades sit at the foot of the existing lower castle terrace.
    m.box({-238,11.4f,285},{14.1f,5.4f,245},0xbdaa91,-4);
    m.box({-238,20.16f,285},{13.98f,12.2f,245},0xd4c7b6,.22f);
    m.box({-237.83f,26.52f,285},{14.89f,.58f,246},cream,.34f);
    m.box({-237.83f,26.89f,285},{14.21f,.19f,244},0xb49b76,.12f);
    m.box({-236.5f,17.95f,285},{15.76f,.28f,248},cream,.31f);
    for(float h:{18.61f,24.86f,25.83f,27.89f})
        m.box({-230.53f,h,285},{1.29f,.32f,244},cream,.39f);
    m.box({-230.87f,25.46f,285},{.57f,.44f,244},brick,.35f);
    for(int i=-19;i<=19;++i) {
        V p{-230.83f,18.74f,285.f+6.1f*i};
        arch(m,p,z,1.93f,3.61f,.63f,true);
        m.box(p+V{.08f,1.8f,0},{.13f,3.6f,2.78f},i%6?0x344049:0x826045,i%6?.07f:.46f);
        // Concentric brick archivolts, pale beading, and a timber fanlight.
        V spring=p+x*.49f+y*3.61f;
        for(int j=0;j<18;j++){
            auto ray=[](int k){return y*sinf(k*PI/18)+z*cosf(k*PI/18);};
            V a=ray(j),b=ray(j+1);
            for(int k=0;k<3;k++){
                float r=1.65f+.166f*k;
                m.quad(spring+a*r,spring+b*r,spring+b*(r+.16f),spring+a*(r+.16f),
                       k==1?pale:j%4?brick:0x944732,.21f);
            }
            if(j%3==0)m.beam(spring,spring+a*1.64f,.081f,0x69402e,.12f);
        }
        for(float s:{-1.f,1.f})
            m.box(p+V{.18f,1.8f,s*.68f},{.126f,3.6f,.11f},0x744932,.13f);
        m.box(p+V{.22f,3.14f,0},{.14f,.13f,3.67f},brick,.22f);
        m.box(p+V{.26f,3.61f,0},{.14f,.19f,3.86f},brick,.29f);
        m.box(p+V{.41f,5.69f,0},{.29f,.77f,.46f},brick,.31f);
        for(int j=0;j<10;++j)
            m.box(p+V{.44f,.33f+j*.61f,3.05f},{.79f,.576f,1.44f},j%2?stone:cream,.31f);
        for(int j=-3;j<=3;++j)
            m.box(p+V{.31f,8.56f,j*.871f},{.48f,.84f,.23f},cream,.36f);
        if(i%3==0) {
            m.box(p+V{.91f,3.9f,3.05f},{.37f,.63f,.36f},0xffdf93,2.2f);
            m.cyl(p+V{.91f,4.24f,3.05f},.33f,.05f,.31f,5,slate,.14f);
        }
    }
    // Rusticated arch pavilions, roof pergolas and double stairs.
    uint32_t roseSeed=5294;
    for(float s:{-1.f,1.f}) {
        V p{-234,26.92f,285+61.5f*s};
        m.box(p-y*3.87f,{8.6f,8.43f,14.3f},stone,.31f);
        arch(m,p-x*1.14f,z,4.96f,.89f,7.2f);
        // Ochre mosaic spandrels above the large glazed portal.
        V spring=p+x*2.58f+y*.89f;
        for(int j=0;j<24;j++){
            auto ray=[](int k){return y*sinf(k*PI/24)+z*cosf(k*PI/24);};
            V a=ray(j),b=ray(j+1);
            for(int k=0;k<4;k++){
                float r=4.32f+.18f*k;
                m.quad(spring+a*r,spring+b*r,spring+b*(r+.175f),spring+a*(r+.175f),
                       k%2?pale:k?brick:0x713626,.23f);
            }
            if(j==11||j==12)continue;
            V a1=spring+a*5.06f,b1=spring+b*5.06f;
            m.quad(a1,b1,b1+y*(spring.y+6.21f-b1.y),a1+y*(spring.y+6.21f-a1.y),
                   j%5?0xc4a46f:0xb38a59,.25f);
        }
        for(int k=-12;k<=12;k++)
            m.box(p+x*4.4f+y*7.32f+z*(k*.54f),{.37f,.32f,.3f},brick,.23f);
        for(float d:{-1.f,1.f}) {
            V pier=p+z*d*5.79f;
            m.box(pier-y*.55f,{8.36f,16.52f,2.23f},cream,.36f);
            m.box(pier+y*7.96f,{8.76f,.41f,2.83f},pale,.41f);
            m.box(pier+y*8.27f,{8.91f,.31f,2.96f},stone,.3f);
            m.cyl(pier+y*8.38f,.94f,.71f,.77f,7,base,.3f);
            m.sphere(pier+y*9.33f,{.72f,.84f,.62f},7,4,slate,.14f);
            m.box(pier+y*3.51f+x*4.18f,{.29f,1.69f,.86f},brick,.33f);
            m.box(pier+y*3.51f+x*4.37f,{.13f,1.15f,.51f},gold,.73f);
            for(int j=0;j<13;++j) {
                V q=p+z*d*(6.93f+j*.87f);
                m.box(q+y*4.47f,{8.46f,.18f,.19f},white,.37f);
                if(j%4==0) {
                    m.cyl(q+x*2.96f,.229f,.17f,4.42f,7,cream,.37f);
                    m.cyl(q-x*2.96f,.229f,.17f,4.42f,7,cream,.37f);
                }
            }
            for(float a:{-1.f,1.f}) m.box(p+V{2.96f*a,4.29f,12*d},{.32f,.19f,10.9f},stone,.31f);
        }
        m.box(p+y*7.67f,{8.74f,.67f,14.47f},cream,.38f);
        m.box(p+y*8.59f,{8.53f,.89f,13.91f},stone,.32f);
        m.box(p+y*9.11f,{8.91f,.22f,14.53f},pale,.42f);
        m.box(p+V{4.36f,-4.59f,0},{.14f,6.06f,5.92f},0x623d2a,.22f);
        m.box(p+V{4.4f,-1.01f,0},{.48f,.51f,8.11f},white,.44f);
        m.box(p+V{4.49f,-4.49f,0},{.2f,6.08f,.14f},brick,.31f);
        V a{-240.67f,26.86f,285+39.4f*s};
        V b{-240.67f,39.09f,285+11.42f*s};
        for(int i=0;i<62;++i) {
            V t=lerp(a,b,(i+.5f)/62);
            m.box({t.x,t.y-.45f,t.z},{5.31f,1.1f,.461f},i%2?cream:stone,.12f);
        }
        for(float f:{-1.f,1.f}) {
            V add{2.68f*f,1.f,0};
            m.beam(a+add,b+add,.46f,pale,.46f);
            for(int i=0;i<=20;++i) {
                V t=lerp(a,b,i/20.f)+add;
                m.box(t-y*.48f,{.38f,1.14f,.36f},cream,.36f);
                if(i%4==0) m.cyl(t+y*.26f,.176f,.217f,.35f,7,0xffdb91,2.31f);
            }
        }
        for(int j=0;j<7;++j) {
            float v=285+(45+j*10.f)*s;
            if(fabsf(v-p.z)<20) continue;
            m.box({-236,27.35f,v},{6,.74f,9},0x577035,.12f);
            for(int i=-3;i<=3;++i)for(int k=-1;k<=1;++k){
                C rose=k==0?0xffe5c1:j%2?0xc84e65:0xe6857e;
                shrub(m,{-236.f+1.62f*k,27.7f,v+1.18f*i},1.05f,k?.97f:1.28f,++roseSeed,rose);
            }
        }
    }
    bazaarTerrace(m);
}

inline void incline(Mesh& m) {
    constexpr float grade=47.4f/82.f;
    constexpr C rail=0x26413a,lamp=0xffdc9c;
    auto onLine=[&](float u,float v,float h=0) {return V{-302+u,59-grade*u+h,51+v};};
    for(float s:{-1.f,1.f}) {
        for(int i=0;i<41;++i) {
            V p=onLine(i*2+1,5.89f*s);
            m.prism(p-y*.62f,{1,-grade,0},{0,1.01f,0},{0,0,.83f},i%2?0xb6745b:0xa36450,.11f);
            m.prism(p+y*.46f,{1,-grade,0},{0,.11f,0},{0,0,.89f},0xc4b094,.24f);
            if(i%2==1&&i!=29&&i!=11) {
                V l=p+y*.65f;
                m.cyl(l,.32f,.279f,.31f,6,rail,.23f);
                m.cyl(l+y*.29f,.202f,.211f,.31f,6,lamp,1.61f);
                m.cyl(l+y*.58f,.302f,.049f,.18f,6,rail,.17f);
            }
        }
        // Walkways tie the two overhead trusses into masonry landings.
        for(float t:{21.f,60.f}) {
            V a=onLine(t,5.56f*s,6.31f);
            for(int j=0;j<4;++j)
                m.box(a+V{0,-5.6f+j*.54f,s*(1.82f+3.6f*j)},{3.61f,10.84f-j*1.08f,3.62f},
                      j%2?0x92735c:0xad8565,.17f);
            m.box(a+V{0,-.16f,s*6.4f},{3.43f,.5f,12.9f},0xb8a380,.29f);
            for(float d:{-1.f,1.f}) {
                m.box(a+V{1.51f*d,1.22f,s*6.44f},{.132f,.152f,12.97f},rail,.17f);
                for(int j=0;j<16;++j)
                    m.box(a+V{1.51f*d,.67f,s*.83f*j},{.12f,1.24f,.12f},rail,.14f);
            }
            m.beam(a+V{1.83f,-.4f,0},a+V{1.83f,-.4f,s*12.93f},.259f,cream,.33f);
            for(int j=0;j<3;++j) {
                V k=a+V{1.86f,-5.95f,s*(2.12f+4.13f*j)};
                arch(m,k,z,1.67f,2.64f,.27f,true);
                m.box(k+y*2.93f+x*.26f,{.216f,.36f,.21f},lamp,1.64f);
            }
            for(int j=0;j<25;++j)
                m.box(a+V{-j*.45f,-.41f,s*12.81f},{.47f,.81f,3.22f},j%2?stone:base,.26f);
        }
    }
    // A walled cutting: ballast under the track, brick either side with a
    // level coping on each bay, so the top steps down the hill.
    for(int i=0;i<41;++i) {
        float u=i*2+1;
        m.prism(onLine(u,0,-.1f),{1,-grade,0},{0,.12f,0},{0,0,6.7f},0x6c635a,.06f);
        for(float s:{-1.f,1.f}) {
            m.prism(onLine(u,7.05f*s,.9f),{1,-grade,0},{0,2,0},{0,0,.42f},i%2?0xa9644d:0x9d5a46,.11f);
            m.box(onLine(u,7.05f*s,3.25f),{1.55f,.72f,.98f},0xa9644d,.11f);
            m.box(onLine(u,7.05f*s,3.7f),{1.75f,.2f,1.14f},0xc4b094,.24f);
        }
    }
    // Iron lattice girders below the two footbridges.
    for(float t:{21.f,60.f}) for(float d:{-1.05f,1.05f}) {
        V o=onLine(t,0,6.31f)+V{d,0,0};
        m.box(o+V{0,-1.05f,0},{.14f,.14f,13.4f},rail,.17f);
        for(int j=-6;j<6;++j) {
            float a=j*1.11f,b=a+1.11f;
            m.beam(o+V{0,-.18f,a},o+V{0,-1.05f,b},.09f,rail,.15f);
            m.beam(o+V{0,-1.05f,a},o+V{0,-.18f,b},.09f,rail,.15f);
        }
    }
    // Masonry side wings at the upper station frame the existing iron canopy.
    for(float s:{-1.f,1.f}) {
        V p=onLine(-2.6f,s*8.7f);
        m.box(p+y*2.64f,{7.91f,5.84f,6.01f},0xc48754,.26f);
        m.box(p+y*5.71f,{8.31f,.37f,6.68f},cream,.38f);
        m.box(p+y*6.13f,{7.92f,.56f,6.52f},0x835744,.26f);
        m.box(p+y*6.54f,{8.32f,.29f,6.67f},cream,.36f);
        arch(m,p+x*4.01f+y*.81f,z,1.63f,2.73f,.47f,true);
        m.box(p+x*4.11f+y*2.07f,{.15f,2.53f,2.57f},0xe7a85e,.72f);
        for(int j=-1;j<=1;++j) m.box(p+V{4.28f,2.07f,j*.87f},{.14f,2.51f,.11f},rail,.08f);
        m.cyl(p+y*6.66f,4.56f,.15f,2.42f,4,0x415963,.18f);
        m.cyl(p+y*9.04f,.152f,.04f,.8f,6,gold,.42f);
        for(float d:{-1.f,1.f}) m.box(p+V{3.97f,2.82f,2.74f*d},{.42f,5.51f,.44f},cream,.33f);
    }
}
} // namespace hilltop

inline void hillGardens(Mesh& m) {
    using namespace hilltop;
    incline(m);
    uint32_t state=1741;
    auto rnd=[&](){state=1664525*state+1013904223;return float(state>>8)/16777216.f;};

    for(int i=0;i<348;++i) {
        // Keep the root line within the graded strip of the cable slope.
        float u=3+81*rnd(),v=51+((i%2)?1:-1)*(7.48f+31*rnd());
        float w=fabsf(v-51);
        if((fabsf(u-21)<3.9f||fabsf(u-60)<3.9f)&&w<21) continue;
        // Keep the lower approach to the bridges open. Short, loose
        // understory near the tracks frames the view uphill.
        float h=std::min(5.4f+8.9f*rnd(),1.34f*(w-6.55f));
        bool approach=u>39 && v>51 && w<.51f*(u-38)+7;
        if(approach)h=std::min(h,3.2f+.09f*(u-39));
        V p{-302+u,58.4f-.58f*u,v};
        if(h<3.6f)shrub(m,p,1.48f,h,state);
        else avenueTree(m,p,h,state,w<20 && u>36);
        if(w<32 && i%2==0)
            shrub(m,p+V{.7f,-.39f,v>51?1.16f:-1.16f},1.43f,2.1f,state^0xba71u);
        if(w<17.5f&&i%3==0) {
            m.sphere(p+y*1.67f,{.21f,.25f,.212f},6,3,0xffd08c,1.87f);
        }
    }
}
} // namespace scene
