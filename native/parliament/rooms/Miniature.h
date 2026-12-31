#pragma once
#include "Geometry.h"

namespace scene::miniature {
namespace orszaghaz {
constexpr C stone=0xc5bdaf, trim=0xe9e1d1, shadow=0x8f8275, light=0xffdfa2,
            iron=0x26272c, copper=0x475a55, tile=0x653735, gold=0xeab05e;
constexpr float drumZ=14.f;
struct Facade {
    Mesh& m;
    V o;
    float angle;
    V p(float x,float y,float z=0)const{return o+yawed({x,y,z},angle);}
    void box(float x,float y,float z,float w,float h,float d,C c=trim,float glow=.21f)const{
        m.box(p(x,y,z),{w,h,d},c,glow,angle);
    }
    void pane(float x,float y,float z,float w,float h,C c,float g=0)const{
        float a=x-w*.5f,b=x+w*.5f;
        m.quad(p(a,y,z),p(b,y,z),p(b,y+h,z),p(a,y+h,z),c,g);
    }
    // Moulded roundel. Each lobe is an arc flanked by two narrow cusps.
    void rose(float x,float y,float z,float r,int petals=6)const{
        int steps=r>.68f?8:r>.39f?5:3;
        auto radial=[&](float a,float scale,float dz){
            return p(x+r*scale*cosf(a),y+r*scale*sinf(a),z+dz*r);
        };
        for(int i=0;i<petals*steps;i++){
            auto point=[&](int j,int band){
                float a=PI*(2.f*j/steps+1)/petals;
                float t=2.f*(j%steps)/steps-1.f;
                float q=.52f+.33f*sqrtf(std::max(0.f,1-t*t));
                return radial(a,band==0?q:band==1?q+.076f:band==2?1.f:1.128f,
                              band==0?.012f:band==1?.168f:band==2?.101f:.196f);
            };
            m.tri(p(x,y,z+.012f*r),point(i,0),point(i+1,0),0x21222a);
            m.quad(point(i,0),point(i,1),point(i+1,1),point(i+1,0),shadow,.11f);
            m.quad(point(i,1),point(i,2),point(i+1,2),point(i+1,1),stone,.19f);
            if(steps==8)m.quad(point(i,2),point(i,3),point(i+1,3),point(i+1,2),trim,.24f);
        }
    }
    // Raised escutcheons on the Kossuth Square façade.
    void shield(float x,float y,float z,float r,int design)const{
        auto q=[&](float a,float b,float d){return p(x+r*a,y+r*b,z+r*d);};
        constexpr V edge[]={{-1,1,0},{1,1,0},{.96f,-.11f,0},{.67f,-.81f,0},
                            {0,-1.24f,0},{-.67f,-.81f,0},{-.96f,-.11f,0}};
        for(int i=0;i<7;i++){
            V a=edge[i],b=edge[(i+1)%7];
            m.tri(q(0,0,.42f),q(a.x,a.y,.31f),q(b.x,b.y,.31f),0xcfc7b9,.18f);
            m.quad(q(a.x,a.y,.31f),q(b.x,b.y,.31f),q(b.x,b.y,0),q(a.x,a.y,0),shadow,.1f);
            m.beam(q(a.x,a.y,.31f),q(b.x,b.y,.31f),r*.108f,trim,.24f);
        }
        for(int j=0;j<3;j++){
            float y0=.61f-j*.54f;
            if(design%3==0)m.beam(q(-.81f,y0,.405f),q(.81f,y0,.405f),r*.143f,trim,.22f);
            else if(design%3==1)m.cyl(q(.51f*(j-1),j==1?-.52f:.16f,.46f),r*.21f,r*.08f,r*.47f,5,trim,.21f);
            else m.beam(q(0,-.48f,.436f),q(.61f*(j-1),j==1?.78f:.26f,.436f),r*.16f,trim,.24f);
        }
    }
    // A recessed pointed opening. The inner and outer arch curves meet at a cusp.
    void arch(float x,float y,float z,float w,float h,float border,float depth,
              C col,float glow,int steps=3)const{
        float r=w*.5f,H=std::min(r*1.24f,h*.49f),s=y+h-H;
        pane(x,y,z,w,s-y,col,glow);
        for(float k:{-1.f,1.f}){
            auto curve=[&](int i,float dr,float dz){
                float t=i*1.22f/steps;
                float px=(cosf(t)-.34364575f)/.65635425f;
                return p(x+k*px*(r+dr),s+(H+dr)*sinf(t)/.93909936f,z+dz);
            };
            V a=p(x+k*r,y,z),b=p(x+k*(r+border),y,z+depth);
            if(border>0)m.quad(a,b,curve(0,border,depth),curve(0,0,0),k<0?shadow:stone,.15f);
            for(int i=0;i<steps;i++){
                V c=curve(i,0,0),d=curve(i+1,0,0);
                m.tri(p(x,s,z),c,d,col,glow);
                if(border>0)m.quad(c,d,curve(i+1,border,depth),curve(i,border,depth),trim,.2f);
            }
        }
    }
    void vault(float x,float y,float w,float rise,float depth)const{
        for(float k:{1.f,-1.f}){
            auto archPoint=[&](int j,float dr,float z){
                float a=j*.244f;
                return p(x+k*(cosf(a)-.34364575f)/.65635425f*(w*.5f+dr),y+(rise+dr)*sinf(a)/.93909936f,z);
            };
            for(int j=0;j<5;j++){
                V a=archPoint(j,0,depth),b=archPoint(j+1,0,depth);
                V c=archPoint(j,.28f,depth+.11f),d=archPoint(j+1,.28f,depth+.11f);
                V e=c,f=d;
                e.y=f.y=o.y+y+rise+.43f;
                m.quad(a,b,d,c,trim,.34f);
                m.quad(c,d,f,e,stone,.2f);
                m.quad(a,b,archPoint(j+1,0,.08f),archPoint(j,0,.08f),shadow,.07f);
            }
        }
    }
    void window(float x,float y,float z,float w,float h,int count,int seed)const{
        arch(x,y,z,w,h,.19f,.23f,0x3d3730,0,5);
        float gap=w*.92f/count,hh=h-(count>1?w*.38f:.42f);
        unsigned hash=uint32_t(seed)*2654435769u;
        hash ^= hash>>16;
        float g=hash%47==0?.54f+.083f*(hash%4):0;
        constexpr C glass[]={0x19222c,0x26282f,0x131a22,0x2b282a};
        constexpr C amber[]={0x51483e,0x433d38,0x4d453b};
        if(h>4){
            box(x,y-.095f,z+.14f,w+.57f,.19f,.58f,stone);
            pane(x,y-.31f,z+.02f,w+.35f,.12f,shadow);
        }
        for(int i=0;i<count;i++){
            float u=x+(i-(count-1)*.5f)*gap;
            arch(u,y+.09f,z+.04f,gap*.77f,hh,.07f,.05f,g?amber[hash%3]:glass[(hash+i)%4],g,2);
            pane(u,y+.47f*hh,z+.11f,gap*.8f,.092f,0x423932);
            pane(u,y+.095f,z+.113f,.046f,hh-.32f,0x493d35);
            if(h>4){
                for(float j:{.23f,.72f})pane(u,y+j*hh,z+.12f,gap*.76f,.052f,iron);
                if(i>0)box(u-gap*.5f,y+hh*.48f,z+.13f,.115f,hh*.96f,.24f);
            }
            if(h>4&&count==1&&w>1.f)for(float k:{-1.f,1.f}){
                float a=u+k*gap*.402f;
                box(a,y+hh*.43f,z+.153f,.071f,hh*.86f,.153f,0xa39889,.13f);
                box(a,y+hh*.865f,z+.167f,.159f,.127f,.219f,stone,.16f);
            }
        }
        if(count>=2&&h>w*1.3f)rose(x,y+h-w*.241f,z+.072f,w*.153f);
    }
    void rail(float y,float z,float w,int n)const{
        box(0,y,z,w,.33f,.8f);
        box(0,y+1.05f,z,w,.19f,.43f);
        for(int i=0;i<=n;i++){
            float x=(float(i)/n-.5f)*w;
            box(x,y+.56f,z,i%6?.14f:.31f,.9f,i%6?.17f:.31f,stone);
        }
    }
    // Coped gables with a recessed tympanum and two courses of carved crockets.
    void gable(float x,float y,float z,float w,float h,int face=0)const{
        V a=p(x-w*.5f,y,z),b=p(x+w*.5f,y,z),c=p(x,y+h,z),back=p(x,y+h,z-4);
        m.tri(a,b,c,stone,.22f);
        V forward=yawed({0,0,1},angle);
        for(float side:{-1.f,1.f}){
            V v=side<0?a:b;
            m.quad(v,c,back,v-forward*4,tile,.06f);
            V edge=yawed({side*h,.5f*w,0},angle)/sqrtf(h*h+w*w*.25f);
            V u=v-edge*.23f,t=c-edge*.23f;
            m.quad(u,t,t+forward*.14f,u+forward*.14f,shadow,.09f);
            m.beam(u+forward*.133f,t+forward*.133f,.092f,0xb1a698,.17f);
            m.beam(v+forward*.086f,c+forward*.086f,.214f,trim,.27f);
            m.beam(v+forward*.197f,c+forward*.197f,.069f,stone,.17f);
            int n=face?12:7;
            for(int i=1;i<n;i++){
                V k=lerp(v,c,float(i)/n)+forward*.062f;
                V tip=k+edge*.259f+V{0,.085f,0},nose=k+forward*.197f+edge*.136f;
                V tail=k+norm(c-v)*.18f;
                m.tri(k,nose,tip,stone,.18f);
                m.tri(tip,nose,tail,trim,.24f);
                m.tri(tip,tail,k,stone,.21f);
                if(face)m.cyl(tip-V{0,.049f,0},.083f,.026f,.117f,5,trim,.24f);
            }
        }
        if(face==1){
            // The end gables have a pair of lancets below an oculus.
            arch(x,y+.03f,z+.032f,1.54f,3.15f,.142f,.17f,shadow,.08f,6);
            for(float k:{-1.f,1.f}){
                arch(x+k*.333f,y+.05f,z+.093f,.545f,2.19f,.077f,.14f,iron,0,5);
                box(x+k*.657f,y+.94f,z+.186f,.112f,1.81f,.25f);
            }
            box(x,y+.734f,z+.209f,1.42f,.129f,.22f);
            rose(x,y+2.526f,z+.092f,.324f,6);
        }else if(face==3){
            shield(x,y+2.04f,z+.08f,.728f,0);
            arch(x,y+2.83f,z+.084f,1.106f,.652f,.12f,.164f,shadow,.1f,4);
            box(x,y+2.87f,z+.221f,1.27f,.15f,.278f);
            for(float k:{-1.f,1.f}){
                m.beam(p(x+k*.642f,y+2.47f,z+.203f),p(x+k*1.41f,y+1.49f,z+.142f),.27f,trim,.21f);
                m.sphere(p(x+k*.93f,y+2.38f,z+.253f),{.184f,.201f,.17f},7,4,stone,.2f);
            }
        }else if(face==4){
            for(int k=-2;k<=2;k++)
                arch(x+k*.698f,y+.114f,z+.071f,.512f,3.89f-1.18f*abs(k),.11f,.172f,iron,0,4);
        }else rose(x,y+.388f*h,z+.048f,face?.189f*w:.157f*w,4);
        if(face>0&&face<4){
            if(face>1)arch(x,y+.015f,z+.094f,.817f,.704f,.099f,.15f,0x363435,0);
            for(int k=-1;k<=1;k++)
                m.sphere(p(x+1.77f*k,y+(k?1.265f:4.08f),z+.083f),{.148f,.152f,.118f},8,4,shadow,.13f);
        }
        m.cyl(c,.213f,.078f,.635f,6,stone,.23f);
        m.cyl(c+V{0,.524f,0},.156f,.146f,.131f,6,trim,.29f);
        m.cyl(c+V{0,.655f,0},.101f,.026f,.415f,5,stone,.23f);
    }
    // Shallow hoods stand clear of the roof pitch, with a dark opening under each ridge.
    void dormer(float x,float y,float z,float w)const{
        float r=w*.5f;
        pane(x,y,z,w,1.27f,shadow,.08f);
        arch(x,y+.08f,z+.04f,w*.52f,1.09f,.11f,.12f,iron,0);
        V apex=p(x,y+2.12f,z),ridge=p(x,y+2.12f,z-2.6f);
        for(float k:{-1.f,1.f}){
            V a=p(x+k*r,y+1.27f,z),b=p(x+k*r,y+1.27f,z-2.6f);
            m.tri(a,apex,p(x,y+1.27f,z),stone,.17f);
            m.quad(a,b,ridge,apex,0x4b5454,.04f);
            m.quad(a,b,p(x+k*r,y,z-2.6f),p(x+k*r,y,z),shadow,.09f);
            m.beam(a,apex,.13f,trim,.19f);
        }
        box(x,y,z,w+.21f,.13f,.42f,copper,.05f);
    }
    void bay(float x,float w,int i)const{
        for(float k:{-.14f,.14f}){
            float a=x+w*k;
            pane(a,1.51f,.05f,.19f*w,1.12f,0x322c28);
            for(float offset:{-.055f,0.f,.055f})pane(a+offset*w,1.51f,.081f,.038f,1.12f,0x61594e);
        }
        pane(x,2.63f,.081f,w*.527f,.105f,shadow);
        window(x,4.3f,.06f,w*.51f,4.3f,2,i+19);
        for(int j=-1;j<=1;j++){
            float a=x+.21f*w*j;
            pane(a,10.47f,.07f,.16f*w,2.5f,iron);
            if((i+9)%19==0)pane(a,10.61f,.1f,.124f*w,2.13f,0x4c443a,.62f);
            pane(a,10.47f,.121f,.057f,2.5f,0x554638);
            pane(a,12.24f,.119f,.16f*w,.081f,0x66554a);
            for(float k:{-1.f,1.f})pane(a+k*.087f*w,10.47f,.135f,.059f,2.5f,0x978774,.12f);
        }
        box(x,10.397f,.135f,w*.656f,.144f,.354f,stone,.18f);
        box(x,13.076f,.129f,w*.644f,.155f,.32f,0xb7ab99,.149f);
    }
};

// Small spire carried on a square or octagonal pier.
inline void pinnacle(Mesh& m,V t,float r,float h,bool pale){
    // Consecutive uncapped rings eliminate the buried end faces on each shaft.
    int n=pale?(r<.25f?5:6):8;
    auto layer=[&](float y,float a,float b,float d,C c,float g){
        auto v=[&](int i,float s,float k){
            float angle=i*2*PI/n;
            return t+V{r*s*cosf(angle),k*h,-r*s*sinf(angle)};
        };
        for(int i=0;i<n;i++)m.quad(v(i,a,y),v(i+1,a,y),v(i+1,b,y+d),v(i,b,y+d),c,g);
    };
    layer(0,1,1,.26f,stone,.2f);
    layer(.26f,1,1.14f,.026f,trim,.27f);
    layer(.286f,1.14f,.94f,.024f,stone,.18f);
    if(pale){
        layer(.31f,.94f,.83f,.122f,trim,.24f);
        layer(.432f,.83f,1.04f,.039f,stone,.2f);
        layer(.471f,1.04f,.19f,.431f,trim,.24f);
        layer(.902f,.19f,0,.098f,stone,.23f);
    }else{
        layer(.31f,.94f,.445f,.292f,tile,.052f);
        layer(.602f,.445f,.51f,.021f,0x323d3f,.048f);
        layer(.623f,.51f,.235f,.137f,0x273336,.038f);
        layer(.76f,.235f,.047f,.2f,0x1b2429,.036f);
        layer(.96f,.047f,0,.04f,iron,.06f);
        for(int i=0;i<n;i++){
            V d=yawed({0,0,r},i*PI/4);
            m.beam(t+d*.934f+V{0,h*.31f,0},t+d*.451f+V{0,h*.604f,0},.089f,iron,.052f);
            m.beam(t+d*.5f+V{0,h*.623f,0},t+d*.139f+V{0,h*.86f,0},.075f,copper,.081f);
        }
    }
}
inline void roof(Mesh& m,float x,float z,float y,float w,float d,float rise,float cut,C color=tile){
    auto p=[=](float a,float b,float h){return V{x+a*(w*.5f-cut*h),y+rise*h,z+b*(d*.5f-cut*h)};};
    for(float k:{-1.f,1.f}){
        m.quad(p(k,-1,0),p(k,1,0),p(k,1,1),p(k,-1,1),color,.064f);
        m.quad(p(-1,k,0),p(1,k,0),p(1,k,1),p(-1,k,1),color,.064f);
        for(float t:{-1.f,1.f})m.beam(p(k,t,0),p(k,t,1),.24f,copper);
    }
    m.box({x,y+rise,z},{w-2*cut+.26f,.4f,d-2*cut+.26f},copper,.04f);
}
inline void wall(Facade f,float width,int n,int style){
    // 0 residential wing, 1 riverside arcade, 2 central loggia, 3 main entrance, 4 east gallery, 5 river pavilion
    float w=width/n;
    bool deep=style==2;
    f.box(0,.73f,.16f,width,1.45f,.64f,shadow,.12f);
    for(float y:{3.39f,9.49f,13.85f,24.4f,25.94f}){
        if(style==3&&y<10)continue;
        float span=style==3&&y<15?16.8f:width;
        f.box(0,y,.11f,span+.12f,.3f,.62f,stone,.18f);
        if(y>12)f.box(0,y+.29f,.23f,span+.24f,.23f,.88f,trim,.3f);
    }
    if(deep||style==1){
        // Shadow lines below the limestone string courses and the projecting gallery.
        for(float y:{13.85f,24.4f,25.94f}){
            f.pane(0,y-.49f,.46f,width,.32f,0x69594b,.035f);
            f.box(0,y-.17f,.48f,width,.13f,.46f,stone,.18f);
        }
    }
    if(deep)f.rail(14.11f,1.1f,width,n*11);
    if(style==1)f.rail(13.85f,1.25f,width,n*9);
    for(int i=0;i<n;i++){
        float x=(i-(n-1)*.5f)*w;
        int seed=i+int(f.o.x+f.o.z);
        bool projecting=style==1&&abs(i-n/2)==2;
        if(style==1&&!projecting){
            // The open colonnade has a continuous shaded wall behind the piers.
            // Only the central three bays in each wing have full-height openings.
            f.pane(x,3.48f,.04f,w,9.79f,0x231f1b,.018f);
            f.pane(x,3.52f,.065f,w,5.97f,i%3?0x463d34:0x403830,.04f);
            f.box(x,4.39f,.11f,w,.26f,.22f,0x736456,.06f);
            f.box(x,9.37f,.11f,w,.21f,.22f,0x65574c,.045f);
            if(abs(i-n/2)<=1)f.window(x,3.61f,.24f,w*.54f,6.98f,2,seed+1);
            f.box(x,13.41f,.52f,w,.52f,2.1f);
            for(float s:{-.5f,.5f}){
                if(s<0&&i>0)continue;
                V t=f.p(x+w*s,3.34f,1.23f);
                f.m.cyl(t,.49f,.431f,.725f,8,stone,.13f);
                f.m.cyl(t+V{0,.725f,0},.45f,.309f,.38f,8,trim,.17f);
                f.m.cyl(t+V{0,1.105f,0},.324f,.309f,5.225f,8,stone,.16f);
                for(float k:{-1.f,1.f}){
                    f.box(x+w*s+k*.267f,7.076f,1.346f,.188f,5.399f,.328f,stone,.16f);
                    f.box(x+w*s+k*.267f,9.825f,1.344f,.322f,.203f,.441f,trim,.19f);
                }
                f.m.cyl(t+V{0,6.31f,0},.35f,.61f,.48f,8,trim,.31f);
            }
            f.vault(x,10.15f,w-.54f,2.7f,1.61f);
            for(float k:{-1.f,1.f}){
                f.rose(x+k*w*.37f,12.54f,1.75f,.39f,4);
                f.box(x+k*w*.473f,6.602f,.762f,.224f,6.448f,1.415f,0x706355,.054f);
                f.box(x+k*w*.45f,6.73f,.34f,.49f,6.76f,.59f,shadow,.1f);
            }
            f.box(x,9.76f,1.13f,.09f,1.92f,.09f,iron,0);
            f.m.cyl(f.p(x,8.39f,1.13f),.12f,.24f,.46f,6,light,1.38f);
            f.m.cyl(f.p(x,8.85f,1.13f),.29f,.04f,.21f,6,iron);
        }else if(style!=3&&!projecting)f.bay(x,w,seed);
        else if(style==3&&abs(i-n/2)==2){
            f.window(x,2.42f,.082f,2.684f,4.24f,2,seed);
            f.window(x,7.07f,.155f,1.184f,2.056f,1,seed+1);
            f.arch(x,9.51f,.095f,2.343f,5.142f,.206f,.284f,shadow,.083f,7);
            f.window(x,9.58f,.179f,1.682f,4.869f,1,seed+3);
            for(float k:{-1.f,1.f}){
                f.box(x+k*1.244f,11.554f,.341f,.219f,4.004f,.388f);
                f.m.beam(f.p(x+k*1.591f,13.842f,.392f),f.p(x,15.482f,.392f),.156f,trim,.22f);
            }
        }
        if(deep){
            f.arch(x,14.46f,.045f,w*.94f,10.4f,.1f,.44f,0x342d2b,.028f);
            f.window(x,16.04f,.18f,w*.56f,6.75f,3,i+87);
            for(float k:{-1.f,1.f}){
                f.box(x+k*w*.464f,17.658f,.622f,.319f,6.615f,.998f,0x786958,.078f);
                f.box(x+k*w*.408f,17.667f,.48f,.21f,6.561f,.663f,0x685f54,.052f);
            }
            f.vault(x,20.93f,w-.59f,3.19f,1.1f);
            // Seven river loggias have a hanging lantern below the circular
            // headlight. Bronze stanchions continue down to the stone sill.
            f.box(x,20.48f,.91f,.052f,4.26f,.052f,iron,0);
            V lamp=f.p(x,17.58f,.91f);
            f.m.cyl(lamp,.14f,.24f,.63f,8,0xb98f58,.97f);
            f.m.cyl(lamp+V{0,.63f,0},.31f,.03f,.25f,8,iron);
            f.m.cyl(lamp-V{0,.18f,0},.044f,.23f,.19f,8,iron);
            for(float side:{-1.f,1.f})
                f.box(x+side*.18f,17.88f,.996f,.045f,.66f,.04f,iron,0);
            for(int j=-4;j<=4;j++)
                f.box(x+j*.55f,26.29f,.33f,.22f,.18f,.27f,trim,.21f);
            if(i%2==0){
                f.box(x,15.27f,.38f,1.78f,1.54f,.65f,0x553425,.04f);
                for(int j=-1;j<=1;j++)f.pane(x+j*.49f,14.69f,.73f,.36f,1.13f,0x835034,.1f);
                f.box(x,16.09f,.44f,2.04f,.16f,.86f,0x61402f,.07f);
            }
            for(float side:{-1.f,1.f}){
                f.rose(x+side*w*.388f,23.46f,1.24f,.44f,4);
                f.box(x+side*w*.43f,18.12f,.64f,.19f,5.91f,.28f,shadow,.11f);
            }
            for(int j=-2;j<=2;j++)
                f.arch(x+j*.88f,26.53f,.11f,.62f,1.73f,.12f,.15f,j?shadow:iron,0);
        }else if(style==3){
            // Kossuth tér elevation. Three pairs of main windows with
            // horizontal transoms. Short twin lights above the end balconies.
            if(abs(i-n/2)<2){
                for(int side:{-1,1}){
                    float a=x+1.116f*side;
                    f.arch(a,14.28f,.082f,1.89f,8.15f,.194f,.167f,0x362f2f,0,10);
                    f.arch(a,14.36f,.121f,1.733f,7.95f,.089f,.113f,0x26282f,0,10);
                    for(int j=-1;j<=1;j++)f.pane(a+j*.435f,14.391f,.192f,j==0?.082f:.032f,j==0?7.82f:7.124f,0x352a24);
                    for(int j=0;j<7;++j)f.pane(a,14.94f+j*1.022f,.203f,1.714f,j==6?.154f:.038f,0x382b24);
                    f.shield(a,12.283f,.245f,.434f,seed+side);
                    for(float k:{-1.f,1.f}){
                        f.box(a+k*.899f,17.938f,.292f,.111f,7.066f,.183f,stone,.18f);
                        f.box(a+k*.899f,21.461f,.294f,.194f,.141f,.252f,trim,.21f);
                    }
                }
                for(int k=-2;k<=2;k++)f.shield(x+.897f*k,23.389f,.087f,.312f,i+k);
                f.box(x,13.61f,.397f,w,.143f,.49f,trim);
                for(int j=-8;j<=8;j++){
                    f.box(x+.294f*j,14.15f,.388f,.094f,.84f,.115f,stone);
                    f.box(x+.294f*j,14.255f,.402f,.173f,.089f,.152f,trim);
                }
                f.box(x,14.59f,.414f,w,.12f,.44f,trim);
            }else{
                for(int k:{-1,1}){
                    float u=x+.87f*k;
                    f.window(u,18.74f,.098f,1.436f,3.437f,2,seed+k);
                    f.box(u,22.521f,.226f,1.871f,.164f,.359f,stone,.177f);
                    for(float side:{-1.f,1.f})
                        f.box(u+side*.879f,20.531f,.209f,.119f,3.871f,.3f,trim,.195f);
                }
                f.box(x,18.53f,.329f,4.72f,.145f,.41f,trim);
                for(int k=-2;k<=2;k++)if(k)f.shield(x+k*.947f,16.327f,.169f,.324f,k+i);
            }
            // Pierced rim under the spires, shallow decorative band and finials.
            f.pane(x,24.873f,.41f,w-.45f,.727f,shadow);
            for(int j=-8;j<=8;j++)f.box(x+j*.292f,25.23f,.45f,.11f,.822f,.187f,trim);
            f.box(x,25.626f,.483f,w,.122f,.284f,stone);
            for(int side:{-1,1}){
                float a=x+side*2.491f;
                f.box(a,18.466f,.378f,.186f,11.673f,.297f,trim);
            }
        }else if(style==4){
            // Paired lights facing the square, with a thin blind arcade along the eaves.
            for(int side:{-1,1}){
                float u=x+side*w*.191f;
                f.window(u,14.773f,.082f,1.562f,7.854f,1,seed+side);
                f.arch(u,14.66f,.037f,1.818f,8.163f,.162f,.223f,0x786858,.11f,6);
            }
            f.box(x,14.174f,.518f,w,.176f,.571f,stone);
            f.box(x,15.073f,.585f,w,.13f,.344f,trim);
            for(int j=-6;j<=6;j++)f.box(x+j*.33f,14.61f,.571f,.086f,.811f,.115f,stone,.157f);
            for(int j=-2;j<=2;j++)f.shield(x+j*.863f,23.547f,.136f,.267f,j+i);
            for(int j=-3;j<=3;j++)f.arch(x+j*.666f,24.721f,.131f,.453f,1.412f,.099f,.12f,iron,0,2);
        }else if(style==5){
            // The corner pavilions have five two-light bays, with a small
            // lancet frieze and the two outer gables tied into the turrets.
            f.window(x,15.097f,.062f,2.736f,8.651f,2,seed);
            for(int k=-2;k<=2;k++)
                f.arch(x+.721f*k,24.799f,.074f,.502f,1.995f,.101f,.191f,iron,0,3);
            f.box(x,26.954f,.364f,w,.228f,.648f);
            if(i==0||i==n-1)f.gable(x,27.061f,.396f,w,4.927f);
            else{
                f.dormer(x,29.024f,-1.115f,1.009f);
                f.box(x,27.215f,.262f,w,.137f,.404f,copper,.084f);
            }
        }else if(!projecting){
            // Three lancets share one pointed hood and a quatrefoil.
            f.arch(x,15.12f,.035f,w*.785f,9.02f,.18f,.29f,
                   seed%3?0x635748:0x685b50,.061f,5);
            for(int j=-1;j<=1;j++)
                f.window(x+j*w*.249f,15.38f,.1f,w*.185f,j?6.46f:7.09f,1,seed*3+j);
            if(style==1){
                // Slender colonnettes and carved capitals separate the three lancets.
                for(float side:{-1.f,1.f}){
                    float axis=x+side*w*.1245f;
                    f.box(axis,18.46f,.34f,.145f,6.3f,.28f,trim,.18f);
                    f.box(axis,21.55f,.35f,.32f,.26f,.37f,stone,.2f);
                }
            }
            f.rose(x,23.29f,.16f,.49f,4);
            for(float k:{-1.f,1.f})f.rose(x+k*w*.208f,22.42f,.17f,.31f,4);
            f.pane(x,25.02f,.045f,w*.88f,.67f,0x746151);
            for(int j=-2;j<=2;j++)f.pane(x+j*w*.176f,25,.07f,.19f,.77f,trim,.23f);
        }
        if(style==5)continue;
        if(projecting){
            // The twin projecting bays mark the ends of each three-arch entrance.
            f.box(x,14.51f,1.24f,w-.18f,26.86f,.98f,stone,.18f);
            f.arch(x,3.36f,1.76f,3.46f,9.92f,.47f,.58f,0x372f2c,.025f,6);
            f.window(x,3.57f,1.82f,2.16f,7.49f,2,seed);
            f.window(x,15.36f,1.8f,2.78f,8.61f,2,seed+6);
            for(float y:{3.16f,13.8f,14.47f,24.59f,27.91f})
                f.box(x,y,1.78f,w,.31f,.91f);
            for(int j=-2;j<=2;j++)f.arch(x+j*.77f,25.1f,1.81f,.48f,2.21f,.09f,.14f,iron,0);
            f.gable(x,28.05f,1.94f,w,6.14f,4);
            for(float side:{-1.f,1.f}){
                float axis=x+side*(w*.5f-.27f);
                f.box(axis,14.47f,1.82f,.45f,27.02f,.82f,trim,.2f);
                pinnacle(f.m,f.p(axis,27.69f,1.86f),.46f,5.43f,true);
            }
        }else if(deep||style==3||(style==0&&i==n/2)){
            int face=style==3?3-abs(i-n/2):0;
            f.gable(x,deep?28.37f:26.27f,style==3?.574f:.25f,w*.98f,style==3?5.514f:deep?4.2f:4.94f,face);
        }else{
            V a=f.p(x-w*.469f,26.19f,.15f),b=f.p(x+w*.469f,26.19f,.15f);
            V c=f.p(x,style==1?31.35f:29.67f,-.61f);
            f.m.tri(a,b,c,i%3?0x5d302c:0x62352f,.06f);
            if(style==1){
                V ridge=f.p(x,32.91f,-5.1f);
                f.m.tri(a,c,ridge,0x47292b,.04f);
                f.m.tri(b,c,ridge,0x753b36,.06f);
                f.m.beam(c,ridge,.13f,copper);
                f.m.cyl(c,.115f,.04f,.95f,5,iron);
                for(int j=1;j<7;j++){
                    V offset=yawed({0,0,.027f},f.angle);
                    V u=lerp(a,c,j/7.f)+offset,v=lerp(b,c,j/7.f)+offset;
                    f.m.quad(u,v,v+V{0,.043f,0},u+V{0,.043f,0},0x472627,.039f);
                }
            }else f.dormer(x,26.76f,.29f,1.73f);
            f.m.beam(a,c,.23f,copper); f.m.beam(b,c,.23f,copper);
        }
    }
    for(int i=0;i<=n;i++){
        float x=(i-n*.5f)*w;
        if(style==5){
            f.box(x,4.149f,.649f,.779f,8.298f,1.286f,stone,.136f);
            f.m.beam(f.p(x,8.122f,1.07f),f.p(x,10.916f,.3f),.576f,stone,.183f);
            f.box(x,7.968f,.793f,.948f,.221f,1.338f,trim,.184f);
        }
        if(deep){
            V t=f.p(x,14.36f,.92f);
            f.m.cyl(t,.34f,.29f,6.66f,8,trim,.32f);
            f.m.cyl(t+V{0,6.43f,0},.33f,.51f,.44f,8,trim,.35f);
        }else{
            f.box(x,16,.28f,.48f,20.84f,.69f,stone,.31f);
            f.box(x,5.55f,.34f,.74f,8.43f,.88f,stone,.25f);
            for(float y:{3.57f,9.81f,14.31f,24.09f}){
                f.box(x,y,.45f,.87f,.25f,1.01f);
                f.pane(x,y-.29f,.8f,.68f,.17f,shadow);
            }
            if(style!=3)f.box(x,2.68f,.6f,.47f,.16f,.44f,light,1.24f);
        }
        pinnacle(f.m,f.p(x,deep?25.12f:25.73f,.21f),.32f,deep?5.74f:3.78f,true);
    }
}
// The two white octagonal turrets frame the seven river-facing arches.
inline void tower(Mesh& m,float x){
    V t{x,0,49};
    auto ring=[&](float y,float r,float end,float h,C c,float g=.22f){
        m.cyl(t+V{0,y,0},r,end,h,8,c,g);
    };
    ring(25,4.49f,4.38f,14,stone);
    ring(39,3.86f,3.66f,6.62f,stone);
    ring(45.62f,2.98f,2.86f,6.1f,stone);
    ring(51.72f,2.37f,2.15f,3.4f,stone);
    for(int i=0;i<8;i++){
        float a=(i+.5f)*PI/4;
        Facade f{m,t,a};
        f.window(0,29.5f,4.19f,1.68f,7.83f,2,i);
        f.arch(0,40.4f,3.59f,1.22f,3.91f,.15f,.21f,iron,0);
        f.arch(0,46.81f,2.84f,.68f,3.62f,.11f,.14f,iron,0);
        f.arch(0,52.3f,2.24f,.64f,2.27f,.12f,.14f,iron,0);
        for(int j=-2;j<=2;j++)f.arch(.59f*j,26.58f,4.27f,.38f,1.96f,.07f,.1f,shadow,0,2);
        Facade edge{m,t,i*PI/4};
        edge.box(0,32.4f,4.46f,.44f,12,.49f);
        edge.box(0,42.3f,3.81f,.41f,6.8f,.5f);
        edge.box(0,48.73f,3.02f,.33f,5.96f,.4f);
        pinnacle(m,edge.p(0,37.7f,4.37f),.41f,5,true);
        pinnacle(m,edge.p(0,45.01f,3.52f),.31f,4.24f,true);
        pinnacle(m,edge.p(0,51.12f,2.73f),.26f,4.31f,true);
        m.beam(edge.p(0,55,2.5f),edge.p(0,68,.24f),.145f,trim,.32f);
    }
    ring(26,4.91f,4.88f,.4f,trim);ring(29,4.83f,4.79f,.39f,trim);
    ring(38.78f,4.97f,4.65f,.52f,trim);ring(45.38f,4.07f,4.09f,.39f,trim);
    ring(51.49f,3.36f,3.35f,.32f,trim);ring(54.8f,2.68f,2.56f,.36f,trim);
    ring(55,2.51f,.14f,13.81f,stone,.23f);
    for(int k=0;k<8;k++){
        V d=yawed({0,0,1},k*PI/4);
        for(int j=1;j<12;++j)
            m.cyl(t+d*(2.626f-.181f*j)+V{0,55+j*1.1f,0},.139f,.036f,.38f,5,trim,.261f);
    }
    for(int i=1;i<=11;i++)ring(55+i*1.1f,2.606f-.19f*i,2.558f-.19f*i,.093f,stone);
    ring(68.7f,.33f,.08f,3.4f,iron,.1f);
    m.sphere(t+V{0,69.61f,0},{.39f,.62f,.39f},8,4,gold,.53f);
}
inline void cupola(Mesh& m){
    V core{0,0,drumZ};
    auto ring=[&](float y,float r,float end,float h,C c,float g=.21f){
        m.cyl(core+V{0,y,0},r,end,h,16,c,g);
    };
    ring(24,16.4f,15.48f,21,stone);
    ring(45,15.21f,15.21f,9.2f,stone);
    ring(44.62f,15.98f,15.85f,.48f,trim);
    ring(49.92f,15.76f,15.8f,.49f,trim);
    ring(53.78f,15.69f,15.69f,.51f,trim);
    // Sixteen seams climb a rounded ogive to the openwork lantern.
    auto shell=[&](float a,float t,float dr){
        float r=14.94f*cosf(t*1.34f)+dr;
        return core+V{sinf(a)*r,54.15f+18.45f*sinf(t*1.21f),cosf(a)*r};
    };
    for(int i=0;i<16;i++){
        float a=i*PI/8;
        Facade f{m,core,a+PI/16},edge{m,core,a};
        f.window(0,30.8f,16.01f,3.38f,12.8f,3,i+9);
        f.rose(0,47.4f,15.1f,1.64f,8);
        f.gable(0,42.62f,16.34f,4.47f,2.89f);
        for(float side:{-1.f,1.f}){
            f.box(side*2.17f,37.21f,16.01f,.28f,11.2f,.93f);
            pinnacle(m,f.p(side*2.17f,42.52f,16.21f),.3f,3.28f,true);
        }
        for(int j=-2;j<=2;j++){
            f.arch(j*.965f,50.67f,15.06f,.64f,2.71f,.11f,.15f,iron,0);
            pinnacle(m,f.p(j*.965f,54.22f,14.91f),.15f,1.2f,true);
        }
        for(float k:{-1.f,1.f}){
            f.arch(k*2.18f,45.59f,15.03f,.61f,3.96f,.13f,.18f,shadow,.05f);
            edge.box(k*.42f,47.39f,15.81f,.19f,13.09f,.38f,stone);
        }
        edge.box(0,42.18f,15.77f,.72f,24.11f,.95f);
        edge.box(0,32.98f,19.32f,1.26f,12.66f,1.29f);
        m.beam(edge.p(0,38.82f,19.35f),edge.p(0,44.32f,15.78f),.89f,stone,.23f);
        edge.box(0,36.8f,17.52f,1.13f,1.02f,3.96f);
        pinnacle(m,edge.p(0,39.1f,19.34f),.59f,5.14f,true);
        pinnacle(m,edge.p(0,53.63f,15.62f),.57f,5.6f,true);
        for(int j=0;j<14;j++){
            float u=j/14.f,v=(j+1)/14.f;
            for(int k=0;k<4;k++){
                float b=a+k*PI/32,c=b+PI/32;
                m.quad(shell(b,u,0),shell(c,u,0),shell(c,v,0),shell(b,v,0),
                    k==0||k==3?0x502528:(i+j)%4?0x693033:0x703438,.076f);
                // Overlapped courses and narrow standing seams follow the curved shell.
                m.quad(shell(b,u,.034f),shell(c,u,.034f),shell(c,u+.005f,.035f),shell(b,u+.005f,.035f),0x602824,.044f);
                if(k)m.quad(shell(b,u,.025f),shell(b+.006f,u,.025f),
                            shell(b+.006f,v,.025f),shell(b,v,.025f),0x602c29,.05f);
            }
            m.beam(shell(a,u,.02f),shell(a,v,.02f),.59f,iron,.022f);
        }
        m.beam(shell(a,.08f,.19f),shell(a,.08f,.19f)+V{0,1.86f,0},.21f,copper);
        f.dormer(0,55.02f,14.92f,1.78f);
        // Raised straps and small gilded bosses break up the dark dome ribs.
        for(float t:{.17f,.38f,.59f,.78f}){
            V u=shell(a-.018f,t,.35f),v=shell(a+.018f,t,.35f);
            m.beam(u,v,.14f,copper,.14f);
            m.sphere(shell(a,t,.42f),{.112f,.145f,.112f},6,3,0xb29159,.27f);
        }
        V fin=shell(a,.86f,.06f);
        m.cyl(fin,.21f,.04f,1.54f,6,iron);
        m.cyl(fin+V{0,1.45f,0},.1f,0,.32f,5,gold,.5f);
        if(i%2==0){
            edge.box(0,74.62f,2.02f,.29f,3.8f,.29f,iron,.04f);
            edge.arch(0,73.86f,1.57f,.52f,1.99f,.08f,.12f,light,.53f);
            m.beam(edge.p(0,75.59f,2.12f),edge.p(0,78.3f,1.24f),.16f,iron);
            pinnacle(m,edge.p(0,75.57f,2.09f),.18f,1.96f,false);
        }
    }
    ring(71.3f,3.84f,3.6f,.68f,iron,.03f);
    ring(71.98f,2.49f,2.06f,1.37f,iron,.03f);
    ring(73.35f,2.65f,2.61f,.45f,iron,.04f);
    ring(73.8f,1.5f,1.35f,3.61f,iron,.04f);
    ring(77.41f,1.359f,.093f,13.18f,iron,.05f);
    for(int i=0;i<12;i++)ring(77.71f+i,1.438f-i*.097f,1.387f-i*.097f,.094f,iron,.03f);
    ring(90.59f,.18f,.085f,5.41f,iron,.04f);
    m.sphere(core+V{0,92.8f,0},{.37f,.51f,.37f},10,5,gold,.53f);
    m.box(core+V{0,94.77f,0},{1.39f,.105f,.105f},gold,.41f);
}
inline void chamber(Mesh& m,float x){
    V t{x,0,drumZ};
    m.box(t+V{0,20,0},{30,40,30},stone,.18f);
    m.box(t+V{0,39.8f,0},{31,.85f,31},trim,.28f);
    roof(m,x,drumZ,40,30,30,8.45f,5.42f);
    m.box(t+V{0,48.7f,0},{12.6f,.72f,12.6f},copper,.08f);
    // Hungarian tricolour over each chamber, with a slight fold at the fly.
    m.cyl(t+V{0,49,0},.105f,.068f,12.4f,6,iron);
    constexpr C stripes[]={0xc02938,0xf4eee3,0x286448};
    auto fabric=[&](int u,int v){
        float s=u/8.f;
        return t+V{3.36f*s,60.58f-.56f*v-.54f*s+.11f*sinf(7*s),.34f*sinf(9*s)};
    };
    for(int i=0;i<8;i++)for(int j=0;j<3;j++)
        m.quad(fabric(i,j),fabric(i+1,j),fabric(i+1,j+1),fabric(i,j+1),stripes[j],.035f);
    for(int j=0;j<4;j++){
        float a=j*PI/2;
        Facade f{m,t+yawed({0,0,15},a),a};
        for(int i=-2;i<=2;i++){
            f.window(4.61f*i,28,.04f,3.59f,9.53f,3,i+j);
            f.gable(i*4.61f,40,.08f,4.56f,3.34f);
        }
        f.rail(38.03f,.21f,24,46);
        V q=f.p(12.98f,26,-2.02f);
        m.box(q+V{0,7,0},{4.63f,14,4.63f},stone,.23f);
        pinnacle(m,q+V{0,11.6f,0},2.67f,22.4f,false);
        f.window(12.98f,29.7f,.36f,2.11f,7.2f,2,j);
        f.box(12.98f,37.43f,.25f,4.7f,.45f,.63f);
        for(int k=-2;k<=2;k++)f.arch(12.98f+k*.68f,38.22f,.5f,.39f,3.91f,.09f,.18f,iron,0);
        for(int k=-3;k<=3;k++)m.beam(f.p(k*2.94f,40.2f,0),f.p(k*2.94f,48.4f,-5.38f),.14f,0x6c392e,.05f);
        for(int k=-3;k<=3;k++)m.cyl(f.p(k*2.93f,48.31f,-5.41f),.104f,.06f,1.44f,4,iron);
        m.beam(f.p(-9,49.5f,-5.41f),f.p(9,49.5f,-5.41f),.09f,iron);
        for(float k:{-1.f,1.f})pinnacle(m,f.p(12.98f+k*1.94f,39,.06f),.39f,6.42f,true);
    }
}
} // namespace orszaghaz

inline void buildParliament(Mesh& m){
    using namespace orszaghaz;
    auto block=[&](float x,float z,float w,float d,float h,float rise,float cut){
        m.box({x,h*.5f,z},{w,h,d},stone,.18f);
        m.box({x,.54f,z},{w+1,1.08f,d+1},shadow,.15f);
        m.box({x,h-.08f,z},{w+.83f,.38f,d+.83f},trim,.25f);
        roof(m,x,z,h,w,d,rise,cut);
    };
    // OSM relation 3199085 in the local palace grid, +z toward the Danube.
    // The main spine stops at the two chambers. The outer courts are
    // single openings, not divided by the central corridor.
    block(0,14,86,12,29,5.7f,5.25f);
    block(0,11,30,36,28.4f,6.9f,6.6f);
    block(0,40.5f,38.5f,23,28.4f,5.2f,5);
    wall({m,{0,0,52},0},38.5f,7,2);
    block(0,-7,72,12,26.8f,6.2f,5.3f);
    for(float s:{-1.f,1.f}){
        block(22.55f*s,40.5f,6.6f,23,26.3f,2.9f,3.0f);
        wall({m,{s*22.55f,0,52},0},6.6f,1,0);
        // The returns of the loggia and corner pavilions become visible at
        // oblique angles after recessing the arcade behind their outer faces.
        wall({m,{s*25.85f,0,44.5f},s*PI/2},15,3,0);
        tower(m,s*22.55f);
        block(s*64.45f,33,77.1f,8,26.4f,5.6f,3.6f);
        wall({m,{s*64.45f,0,37},0},77.1f,15,1);
        block(s*91.5f,26.5f,23,5,26.4f,1.8f,2.f);
        block(s*69.5f,-4.5f,67,7,26.31f,5.1f,3.f);
        wall({m,{s*69.5f,0,-8},PI},67,13,0);
        block(s*92,2,23,6,26.31f,2.f,2.8f);
        block(s*123.5f,14.5f,19,15,25,6,6.f);
        wall({m,{s*133,0,14.5f},s*PI/2},15,3,0);
        for(float z:{35.5f,-6.5f}){
            float x=115*s;
            wall({m,{s*103,0,z>0?42.f:-13.f},-s*PI/2},10,2,0);
            block(x,z,24,23,27,8.54f,4.95f);
            block(s*120.5f,z>0?23:6,13,2,25,2,.85f);
            wall({m,{x,0,z+(z>0?11.5f:-11.5f)},z>0?0.f:PI},24,z>0?5:4,z>0?5:0);
            wall({m,{s*127,0,z},s*PI/2},23,4,0);
            for(float k:{-1.f,1.f})for(float j:{-1.f,1.f})
                pinnacle(m,{x+k*10.42f,25.88f,z+j*10.3f},1.73f,17.18f,false);
        }
        // Broad stairs to the river arcade, with sloped stone parapets.
        float entrance=s*64.45f;
        for(int j=0;j<21;j++){
            float h=(21-j)*.165f;
            m.box({entrance,h*.5f,38.74f+j*.39f},{15.5f,h,.41f},j%4?stone:0xbeb3a4,.09f);
        }
        for(float side:{-1.f,1.f}){
            float x=entrance+side*7.9f;
            m.beam({x,3.84f,38.64f},{x,.48f,46.91f},.63f,trim,.15f);
            m.box({x,.64f,46.88f},{1.05f,1.28f,1.05f},stone,.18f);
            m.box({x,1.32f,46.88f},{1.25f,.18f,1.25f},trim,.21f);
        }
        chamber(m,s*62);
        block(s*62,14,40,30,26.25f,2.7f,2);
        // Recessed lights and cornices on the inside faces of each court.
        for(auto band:{V{28.5f,-1,27},V{28.5f,8,27},V{28.5f,20,27},V{28.5f,29,27},V{97.5f,5,33},V{97.5f,24,33}}){
            float y=band.y;
            Facade f{m,{s*band.x,0,y},y==8||y==29||y==24?PI:0.f};
            f.box(0,15,.17f,band.z,.43f,.47f);
            f.box(0,23,.17f,band.z,.22f,.31f);
            for(int k=-3;k<=3;k++)for(int j=0;j<4;j++){
                f.pane(k*3.62f,4.1f+j*5.06f,.08f,1.73f,3.28f,iron);
                if((j+k)%4==1)f.pane(k*3.62f,4.21f+j*5.06f,.12f,1.46f,3.04f,light,.5f);
            }
        }
        for(float dx:{30.f,40.f,50.f,82.f,92.f,101.f})for(float z:{-4.5f,33.f}){
            m.box({s*dx,30,z},{2.73f,4.56f,3.48f},shadow,.13f);
            m.box({s*dx,32.31f,z},{3.06f,.37f,3.79f},stone,.18f);
            m.box({s*dx,32.56f,z},{2.89f,.16f,3.61f},copper,.04f);
        }
        block(s*26,-29.5f,12,33,26.36f,6.1f,5.2f);
        wall({m,{s*32,0,-29.5f},s*PI/2},33,6,0);
    }
    block(0,-29.5f,17,33,28.02f,7.82f,6.13f);
    block(0,-53.5f,78,15,26.31f,6.91f,5.07f);
    block(0,-56.5f,28,21,27.44f,7.56f,4.19f);
    wall({m,{0,0,-67},PI},28,5,3);
    for(float y:{35.281f,36.039f})m.box({0,y,-62.758f},{23.9f,.047f,.052f},iron);
    for(int j=-31;j<=31;j++){
        V p{j*.377f,35.173f,-62.758f};
        m.cyl(p,.019f,.019f,1.023f,4,iron);
        m.cyl(p+V{0,1.023f,0},.047f,0,.113f,4,iron);
    }
    for(int i=0;i<9;i++){
        float h=(9-i)*.15f;
        m.box({0,h*.5f,-67.18f-i*.48f},{19+i*.44f,h,.51f},stone,.18f);
    }
    for(float s:{-1.f,1.f}){
        wall({m,{s*26.5f,0,-61},PI},25,5,4);
        wall({m,{s*39,0,-53.5f},s*PI/2},15,3,0);
        // The east end pavilions terminate in steep truncated roofs with iron cresting.
        for(float x:{12.08f,36.42f}){
            float z=x<20?-61.83f:-56.24f;
            roof(m,s*x,z,26.36f,5.81f,9.34f,10.44f,1.831f);
            m.box({s*x,36.971f,z},{2.36f,.432f,5.846f},0x354345,.052f);
            for(float k:{-1.f,1.f}){
                for(float y:{37.39f,37.96f})m.box({s*x,y,z+k*2.842f},{2.32f,.062f,.056f},iron);
                for(int i=-4;i<=4;i++)
                    m.cyl({s*x+.276f*i,37.174f,z+k*2.842f},.033f,.018f,abs(i)==4?2.04f:.931f,4,iron);
            }
        }
    }
    cupola(m);
}
} // namespace scene::miniature
