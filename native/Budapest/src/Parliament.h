#pragma once
#include "Geometry.h"

namespace scene {
namespace orszaghaz {
constexpr C stone=0xc5bdaf, trim=0xe9e1d1, shadow=0x8f8275, light=0xffdfa2,
            occupiedGlass=0x19232e, iron=0x26272c, copper=0x475a55, tile=0x6e3834, gold=0xeab05e;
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
    void rose(float x,float y,float z,float r)const{
        // A limestone wheel with eight separate lights around the blue centre.
        auto at=[&](float a,float scale,float dz){
            return p(x+cosf(a)*r*scale,y+sinf(a)*r*scale,z+dz);
        };
        for(int i=0;i<8;i++){
            float a=i*PI/4,b=a+PI/8,c=a+PI/4;
            m.quad(p(x,y,z+.045f),at(a,1.17f,.045f),at(b,1.17f,.045f),at(c,1.17f,.045f),trim,.22f);
            m.tri(p(x,y,z+.07f),at(a,.31f,.07f),at(c,.31f,.07f),0x132941);
            auto petal=[&](float angle,float scale){return at(a+angle,scale,.07f);};
            V left=petal(-.29f,.72f),right=petal(.29f,.72f);
            m.quad(petal(0,.39f),left,petal(0,.96f),right,0x203957);
            if(r>.5f){
                m.tri(left,petal(-.2f,.91f),petal(0,.96f),0x203957);
                m.tri(right,petal(0,.96f),petal(.2f,.91f),0x203957);
            }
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
        arch(x,y,z,w,h,.19f,.23f,0x453338,0);
        float gap=w*.92f/count,hh=h-(count>1?w*.38f:.42f);
        unsigned hash=uint32_t(seed)*2654435769u;
        hash ^= hash>>16;
        float g=hash%29==0?.52f+.095f*(hash%4):0;
        constexpr C glass[]={0x19222c,0x26282f,0x131a22,0x2b282a};
        if(h>4){
            box(x,y-.095f,z+.14f,w+.57f,.19f,.58f,stone);
            pane(x,y-.31f,z+.02f,w+.35f,.12f,shadow);
        }
        for(int i=0;i<count;i++){
            float u=x+(i-(count-1)*.5f)*gap;
            arch(u,y+.09f,z+.04f,gap*.77f,hh,.07f,.05f,g?occupiedGlass:glass[(hash+i)%4],g,2);
            pane(u,y+.47f*hh,z+.11f,gap*.8f,.105f,iron);
            if(h>4){
                for(float j:{.23f,.72f})pane(u,y+j*hh,z+.12f,gap*.76f,.052f,iron);
                if(i>0)box(u-gap*.5f,y+hh*.48f,z+.13f,.115f,hh*.96f,.24f);
            }
            if(count==1)pane(u,y+.09f,z+.11f,.085f,hh-.15f,iron);
        }
        if(count>=2&&h>w*1.3f)rose(x,y+h-w*.22f,z+.06f,w*.145f);
    }
    void rail(float y,float z,float w,int n)const{
        box(0,y,z,w,.33f,.8f);
        box(0,y+1.05f,z,w,.19f,.43f);
        for(int i=0;i<=n;i++){
            float x=(float(i)/n-.5f)*w;
            box(x,y+.56f,z,i%6?.14f:.31f,.9f,i%6?.17f:.31f,stone);
        }
    }
    void gable(float x,float y,float z,float w,float h)const{
        V a=p(x-w*.5f,y,z),b=p(x+w*.5f,y,z),c=p(x,y+h,z),back=p(x,y+h,z-4);
        m.tri(a,b,c,stone,.22f);
        for(V v:{a,b}){
            m.quad(v,c,back,v+yawed({0,0,-4},angle),tile,.06f);
            m.beam(v,c,.29f,trim,.29f);
            for(int i=1;i<6;i++)m.cyl(lerp(v,c,i/6.f),.14f,.06f,.38f,4,trim,.22f);
        }
        rose(x,y+.35f*h,z+.03f,.15f*w);
        m.cyl(c,.21f,.075f,1.23f,6,trim,.35f);
        m.cyl(c+V{0,1,0},.19f,0,.46f,5,gold,.44f);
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
    void bay(float x,float w,int i,bool portal)const{
        if(portal){
            // Carved reveals and doors are built by entrance::build.
            return;
        }
        for(float k:{-.14f,.14f})pane(x+w*k,1.51f,.05f,.19f*w,1.12f,iron);
        window(x,4.3f,.06f,w*.51f,4.3f,2,i+19);
        for(int j=-1;j<=1;j++){
            float a=x+.21f*w*j;
            pane(a,10.47f,.07f,.16f*w,2.5f,iron);
            if((i+9)%19==0)pane(a,10.61f,.1f,.124f*w,2.13f,occupiedGlass,.62f);
        }
    }
};

// Small spire carried on a square or octagonal pier.
inline void pinnacle(Mesh& m,V t,float r,float h,bool pale){
    auto layer=[&](float y,float a,float b,float d,C c,float g){
        m.cyl(t+V{0,y*h,0},r*a,r*b,d*h,8,c,g);
    };
    layer(0,1,1,.29f,stone,.2f);
    layer(.26f,1.16f,1,.045f,trim,.34f);
    layer(.305f,1,.14f,.51f,pale?stone:tile,pale?.18f:.07f);
    layer(.62f,.55f,.054f,.32f,pale?stone:iron,.09f);
    layer(.92f,.12f,0,.08f,gold,.45f);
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
    // 0 residential wing, 1 riverside arcade, 2 central loggia, 3 main entrance, 4 end pavilion
    float w=width/n;
    bool deep=style==2;
    f.box(0,.73f,.16f,width,1.45f,.64f,shadow,.12f);
    for(float y:{3.39f,9.49f,13.85f,24.4f,25.94f}){
        if(style==1&&y==9.49f)continue;
        f.box(0,y,.11f,width+.12f,.3f,.62f,stone,.18f);
        if(y>12)f.box(0,y+.29f,.23f,width+.24f,.23f,.88f,trim,.3f);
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
        if(style==1){
            // Glazed oak doors opposite the stairs and at the side entrances.
            constexpr float back=-3.f;
            f.pane(x,3.47f,back+.04f,w,9.69f,0x786d60,.02f);
            f.box(x,13.41f,.52f,w,.52f,2.1f);
            f.box(x,9.37f,back+.11f,w,.21f,.22f,stone,.045f);
            int bay=abs(i-n/2);
            if(bay<=1||bay==5){
                f.arch(x,3.47f,back+.09f,2.96f,5.72f,.23f,.19f,0x201d1b,0);
                for(float side:{-1.f,1.f}){
                    float u=x+side*.71f;
                    f.pane(u,3.47f,back+.13f,1.38f,4.08f,0x533635);
                    f.pane(u,4.71f,back+.17f,1.09f,2.66f,0x19222c);
                    f.pane(u,4.71f,back+.19f,.075f,2.66f,iron);
                    f.pane(u,3.64f,back+.17f,1.09f,.86f,0x39261c);
                    f.box(x+side*.16f,4.84f,back+.24f,.055f,.52f,.12f,gold,.12f);
                }
                f.box(x,7.58f,back+.19f,2.96f,.13f,.2f,0x533635,0);
            }else{
                f.box(x,4.39f,back+.11f,w,.26f,.22f,shadow,.08f);
            }
            for(float s:{-.5f,.5f}){
                if(s<0&&i>0)continue;
                V t=f.p(x+w*s,3.34f,1.23f);
                f.m.cyl(t,.48f,.31f,6.5f,8,stone,.23f);
                f.m.cyl(t+V{0,6.31f,0},.35f,.61f,.48f,8,trim,.31f);
            }
            f.vault(x,10.15f,w-.54f,2.7f,1.61f);
            for(float k:{-1.f,1.f}){
                f.rose(x+k*w*.37f,12.54f,1.75f,.39f);
                f.box(x+k*w*.45f,6.73f,.34f,.49f,6.76f,.59f,shadow,.1f);
            }
            f.box(x,9.76f,1.13f,.09f,1.92f,.09f,iron,0);
            f.m.cyl(f.p(x,8.39f,1.13f),.12f,.24f,.46f,6,light,1.38f);
            f.m.cyl(f.p(x,8.85f,1.13f),.29f,.04f,.21f,6,iron);
        }else f.bay(x,w,seed,style==3&&abs(i-n/2)<=1);
        if(deep){
            f.arch(x,14.46f,.045f,w*.94f,10.4f,.1f,.44f,0x342d2b,.028f);
            f.window(x,16.04f,.18f,w*.56f,7.83f,3,i);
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
                f.rose(x+side*w*.388f,23.46f,1.24f,.44f);
                f.box(x+side*w*.43f,18.12f,.64f,.19f,5.91f,.28f,shadow,.11f);
            }
            for(int j=-2;j<=2;j++)
                f.arch(x+j*.88f,26.53f,.11f,.62f,1.73f,.12f,.15f,j?shadow:iron,0);
        }else{
            // The pavilions have paired lights, the long wings have three.
            f.arch(x,15.12f,.035f,w*.785f,9.02f,.18f,.29f,
                   seed%3?0x635748:0x685b50,.061f,5);
            if(style==4){
                for(int j:{-1,1})f.window(x+j*.68f,15.38f,.1f,1.12f,5.91f,1,seed*3+j);
                f.rose(x,22.29f,.16f,.65f);
            }else{
                for(int j=-1;j<=1;j++)
                    f.window(x+j*w*.249f,15.38f,.1f,w*.185f,j?6.46f:7.09f,1,seed*3+j);
                f.rose(x,23.29f,.16f,.49f);
                for(float k:{-1.f,1.f})f.rose(x+k*w*.208f,22.42f,.17f,.31f);
            }
            if(style==1){
                // Slender colonnettes and carved capitals separate the three lancets.
                for(float side:{-1.f,1.f}){
                    float axis=x+side*w*.1245f;
                    f.box(axis,18.46f,.34f,.145f,6.3f,.28f,trim,.18f);
                    f.box(axis,21.55f,.35f,.32f,.26f,.37f,stone,.2f);
                }
            }
            f.pane(x,25.02f,.045f,w*.88f,.67f,0x746151);
            for(int j=-2;j<=2;j++)f.pane(x+j*w*.176f,25,.07f,.19f,.77f,trim,.23f);
        }
        if(style==1&&abs(i-n/2)==2){
            // The twin projecting bays mark the ends of each three-arch entrance.
            f.box(x,14.51f,1.24f,w-.18f,26.86f,.98f,stone,.18f);
            f.arch(x,3.36f,1.76f,3.46f,9.92f,.47f,.58f,0x372f2c,.025f,6);
            f.window(x,3.57f,1.82f,2.16f,7.49f,2,seed);
            f.window(x,15.36f,1.8f,2.78f,8.61f,2,seed+6);
            for(float y:{3.16f,13.8f,14.47f,24.59f,27.91f})
                f.box(x,y,1.78f,w,.31f,.91f);
            for(int j=-2;j<=2;j++)f.arch(x+j*.77f,25.1f,1.81f,.48f,2.21f,.09f,.14f,iron,0);
            f.gable(x,28.05f,1.94f,w,6.14f);
            for(float side:{-1.f,1.f}){
                float axis=x+side*(w*.5f-.27f);
                f.box(axis,14.47f,1.82f,.45f,27.02f,.82f,trim,.2f);
                pinnacle(f.m,f.p(axis,27.69f,1.86f),.46f,5.43f,true);
            }
        }else if(style==4){
            if(i==0||i==n-1)f.gable(x,26.27f,.25f,w*.97f,3.96f);
            else f.dormer(x,26.76f,.29f,1.73f);
        }else if(deep||style==3||i==n/2||(style==1&&i%8==3)){
            f.gable(x,deep?28.37f:26.27f,.25f,w*.98f,deep?4.2f:4.94f);
        }else{
            V a=f.p(x-w*.469f,26.19f,.15f),b=f.p(x+w*.469f,26.19f,.15f);
            V c=f.p(x,style==1?31.35f:29.67f,-.61f);
            f.m.tri(a,b,c,i%3?0x59302d:0x62352f,.06f);
            if(style==1){
                V ridge=f.p(x,32.91f,-5.1f);
                f.m.tri(a,c,ridge,0x47292b,.04f);
                f.m.tri(b,c,ridge,0x753b36,.06f);
                f.m.beam(c,ridge,.13f,copper);
                f.m.cyl(c,.115f,.04f,.95f,5,iron);
            }else f.dormer(x,26.76f,.29f,1.73f);
            f.m.beam(a,c,.23f,copper); f.m.beam(b,c,.23f,copper);
        }
    }
    for(int i=0;i<=n;i++){
        float x=(i-n*.5f)*w;
        if(style==3&&fabsf(x)<9){
            f.box(x,18.1f,.28f,.48f,16.64f,.69f,stone,.2f);
            f.box(x,9.29f,.86f,.97f,1.07f,1.35f,stone,.16f);
        }else if(deep){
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
            f.box(x,2.68f,.6f,.47f,.16f,.44f,light,2.1f);
        }
        pinnacle(f.m,f.p(x,deep?25.12f:25.73f,.21f),.32f,deep?5.74f:3.78f,true);
    }
}
// The two limestone octagonal turrets frame the seven river-facing arches.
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
        m.beam(edge.p(0,55,2.5f),edge.p(0,68,.24f),.145f,stone,.18f);
    }
    ring(26,4.91f,4.88f,.4f,trim);ring(29,4.83f,4.79f,.39f,trim);
    ring(38.78f,4.97f,4.65f,.52f,trim);ring(45.38f,4.07f,4.09f,.39f,trim);
    ring(51.49f,3.36f,3.35f,.32f,trim);ring(54.8f,2.68f,2.56f,.36f,trim);
    ring(55,2.51f,.14f,13.81f,stone,.18f);
    for(int i=1;i<=11;i++)ring(55+i*1.1f,2.71f-.19f*i,2.64f-.19f*i,.14f,stone);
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
        f.rose(0,47.4f,15.1f,1.64f);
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
    ring(77.41f,1.45f,.13f,13.18f,iron,.05f);
    for(int i=0;i<12;i++)ring(77.71f+i,1.7f-i*.105f,1.58f-i*.105f,.17f,iron,.03f);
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

// Kossuth tér. The walk's East.h proportions with city-scale carving.
namespace entrance {
constexpr C shade=0xa69b8a,deep=0x776d63,brass=0xbb9159,glass=0x1a2126,oak=0x39261c,veneer=0x583924;
inline void pier(Mesh& m,float x){
    for(float dx:{0.f,-.351f,.351f}){
        float z=dx?-67.744f:-67.973f,r=dx?.187f:.358f;
        auto drum=[&](float y,float a,float b,float h,C c){
            m.cyl({x+dx,y,z},r*a,r*b,h,8,c,.178f);
        };
        drum(1.039f,1.44f,1.44f,.45f,stone);
        drum(1.489f,1.443f,1.103f,.212f,trim);
        drum(1.701f,1.128f,1.128f,.143f,shade);
        drum(1.70f,1,1,6.356f,stone);
        drum(8.056f,1,1.21f,.078f,trim);
        drum(8.134f,1.126f,1.419f,.428f,shade);
        drum(8.562f,1.426f,1.623f,.101f,trim);
        drum(8.663f,1.573f,1.573f,.092f,stone);
    }
}
inline void doorway(Mesh& m,float x){
    auto box=[&](float u,float y,float d,float w,float h,float l,C c,float g=.024f){
        m.box({x+u,y,-67-d},{w,h,l},c,g);
    };
    // Tall glazed oak leaves inside the shadow of the porte-cochère.
    box(0,5.025f,.502f,4.68f,7.818f,.129f,0x291e1a);
    box(0,1.223f,.641f,4.648f,.233f,.522f,shade,.1f);
    for(int i=0;i<4;i++){
        float u=(i-1.5f)*.97f;
        box(u,3.417f,.586f,.947f,4.171f,.057f,oak);
        box(u,4.133f,.623f,.776f,2.43f,.032f,glass);
        for(float a:{-.355f,0.f,.355f})box(u+a,4.126f,.653f,.052f,2.458f,.051f,veneer);
        for(float h:{3.137f,4.619f,5.267f})box(u,h,.648f,.806f,.049f,.052f,oak);
        for(float h:{1.78f,2.477f}){
            box(u,h,.638f,.766f,.612f,.091f,veneer);
        }
        box(u,6.98f,.589f,.883f,2.818f,.083f,glass);
    }
    box(0,5.487f,.667f,3.926f,.141f,.139f,veneer);
    for(float s:{-1.f,1.f}){
        for(float h:{2.335f,2.697f})box(s*.102f,h,.729f,.057f,.052f,.152f,brass,.16f);
        m.cyl({x+s*.102f,2.29f,-67.812f},.024f,.024f,.455f,8,brass,.17f);
        box(s*2.083f,4.95f,.729f,.252f,7.67f,.417f,0x403733);
        box(s*2.207f,4.95f,.76f,.157f,7.65f,.534f,deep,.1f);
        // Radiating lights and nested limestone mouldings.
        auto curve=[&](float t,float r,float d){
            return V{x+s*r*cosf(t),8.741f+(r+.147f)*sinf(t)*(.818f+.182f*(1-cosf(t))),-67-d};
        };
        V o{x,8.741f,-67.628f};
        for(int j=0;j<10;j++){
            float a=j*PI/20,b=(j+1)*PI/20;
            V p=curve(a,2.173f,.628f),q=curve(b,2.173f,.628f);
            if(s>0)m.tri(o,q,p,glass);else m.tri(o,p,q,glass);
            if(j%3==0)m.beam(o,curve(a,2.172f,.697f),.038f,veneer,.052f);
            for(int k=0;k<4;k++){
                float r=2.154f+.158f*k,d=.771f+k*.184f;
                V u=curve(a,r,d),v=curve(b,r,d),w=curve(a,r+.16f,d+.18f),l=curve(b,r+.16f,d+.18f);
                m.quad(u,w,l,v,j%4==0?stone:0xd1c7b9,.14f);
                m.beam(u,v,.094f,k%2?trim:stone,.226f);
            }
            V u=curve(a,2.802f,1.503f),v=curve(b,2.802f,1.503f);
            V U=u,W=v;U.y=13.028f-1.137f*fabsf(u.x-x);W.y=13.028f-1.137f*fabsf(v.x-x);
            m.quad(u,v,W,U,stone,.195f);
            m.quad(U,W,W+V{0,0,1.09f},U+V{0,0,1.09f},shade,.12f);
        }
        V a{x+s*2.791f,9.82f,-68.539f},b{x,13.032f,-68.539f};
        m.beam(a,b,.152f,trim,.22f);
        m.beam(a-V{0,.181f,0},b-V{0,.181f,0},.058f,shade,.14f);
    }
    // Limestone spandrel behind the carved portal.
    box(0,11.292f,.432f,5.422f,4.345f,.14f,stone,.161f);
    box(0,8.696f,.697f,4.291f,.174f,.172f,oak);

    // Heraldic shields in low relief, striped field and double cross.
    auto arms=[&](float u,float y,float d,float r){
        auto pt=[&](float a,float b,float z=0.f){return V{x+u+r*a,y+r*b,-67-d-z};};
        for(float k:{-1.f,1.f}){
            V a=pt(k,.92f),b=pt(k,-.38f),c=pt(0,-1.28f);
            m.quad(pt(0,.92f),a,b,c,shade,.11f);
            m.beam(a,b,.09f,trim,.17f);
            m.beam(b,c,.09f,trim,.17f);
        }
        m.beam(pt(-1,.92f),pt(1,.92f),.09f,trim,.17f);
        for(float h:{-.36f,.05f,.46f})m.beam(pt(.12f,h,.045f),pt(.84f,h,.045f),.074f,stone,.18f);
        m.beam(pt(-.46f,-.58f,.045f),pt(-.46f,.70f,.045f),.085f,trim,.19f);
        for(float h:{0.f,.4f})m.beam(pt(-.77f,h,.05f),pt(-.16f,h,.05f),.082f,trim,.19f);
    };
    arms(0,12.03f,1.57f,.38f);
    for(float s:{-1.f,1.f})arms(s*1.42f,12.97f,.54f,.46f);
    m.cyl({x,13.017f,-68.53f},.122f,0,.477f,8,trim,.228f);
}
inline void lion(Mesh& m,float s){
    // Verdigris is deepest between locks. The nose, brow and claws have
    // exposed patches of warmer metal where the casting has worn smooth.
    constexpr C bronze=0x394c46,patina=0x62766a,fur=0x2b3934,low=0x1a2623,worn=0x957546;
    V o{s*9.42f,1.57f,-69.986f};
    auto lump=[&](float x,float y,float z,float w,float h,float d,C c){
        m.sphere(o+V{x,y,z},{w,h,d},8,5,c,.041f);
    };
    lump(0,.543f,.271f,.459f,.506f,.701f,bronze);
    lump(0,.967f,-.103f,.436f,.675f,.481f,bronze);
    lump(0,1.329f,-.184f,.511f,.523f,.519f,fur);
    lump(0,1.672f,-.316f,.491f,.504f,.445f,bronze);
    lump(0,1.724f,-.568f,.301f,.326f,.294f,patina);
    lump(0,1.689f,-.768f,.117f,.175f,.133f,bronze);
    lump(0,1.491f,-.804f,.172f,.101f,.157f,low);
    lump(0,1.438f,-.786f,.158f,.081f,.149f,patina);
    lump(0,1.656f,-.917f,.118f,.062f,.074f,low);
    lump(0,1.689f,-.957f,.086f,.027f,.033f,worn);
    for(float d:{-1.f,1.f}){
        lump(d*.357f,.471f,.438f,.234f,.44f,.432f,bronze);
        lump(d*.422f,.105f,.176f,.159f,.092f,.306f,patina);
        lump(d*.246f,.858f,-.286f,.162f,.443f,.217f,bronze);
        V a=o+V{d*.256f,.712f,-.333f},b=o+V{d*.298f,.192f,-.536f};
        m.rod(a,b,.128f,10,bronze,.038f);
        lump(d*.298f,.141f,-.551f,.162f,.131f,.207f,bronze);
        for(int i=-1;i<=1;i++)lump(d*.3f+.088f*i,.094f,-.699f,.066f,.074f,.111f,patina);
        lump(d*.332f,1.967f,-.452f,.113f,.156f,.097f,fur);
        lump(d*.325f,1.976f,-.51f,.064f,.094f,.051f,low);
        lump(d*.129f,1.755f,-.812f,.074f,.061f,.049f,low);
        lump(d*.136f,1.751f,-.843f,.038f,.027f,.024f,patina);
        lump(d*.154f,1.817f,-.792f,.132f,.046f,.065f,bronze);
        lump(d*.084f,1.568f,-.848f,.109f,.093f,.119f,patina);
        lump(d*.073f,1.646f,-.975f,.031f,.018f,.021f,low);
        lump(d*.153f,1.77f,-.847f,.042f,.014f,.021f,worn);
        lump(d*.134f,1.752f,-.861f,.017f,.018f,.009f,low);
        lump(d*.136f,1.48f,-.747f,.13f,.143f,.134f,bronze);

        for(int j=0;j<6;j++){
            float t=j*.42f;
            lump(d*.43f*sinf(t),1.68f-.16f*sinf(t),-.29f-.39f*cosf(t),.139f,.39f,.151f,fur);
            lump(d*.38f*sinf(t),1.37f-.18f*sinf(t),-.22f-.37f*cosf(t),.128f,.31f,.156f,bronze);
        }
    }
}
inline void flank(Mesh& m,float s){
    float x=s*9.42f;
    auto slab=[&](float y,float w,float h,float d,C c){
        m.box({x,y,-69.676f},{w,h,d},c,.17f);
    };
    slab(.597f,1.76f,1.194f,4.22f,stone);
    slab(.133f,1.931f,.244f,4.37f,shade);
    slab(1.192f,1.872f,.148f,4.364f,trim);
    slab(1.306f,1.953f,.113f,4.448f,stone);
    m.box({x,1.443f,-69.986f},{1.474f,.16f,2.141f},shade,.117f);
    m.box({x,1.535f,-69.986f},{1.307f,.08f,2.059f},0x374542,.038f);
    lion(m,s);
    float z=-68.19f;
    auto casting=[&](float y,float a,float b,float h,C c=iron,float g=.041f){
        m.cyl({x,y,z},a,b,h,8,c,g);
    };
    casting(1.35f,.359f,.301f,.226f);
    casting(1.576f,.302f,.149f,.73f);
    casting(2.303f,.158f,.084f,2.561f);
    for(float y:{1.599f,2.283f,2.454f,3.75f,4.683f})casting(y,.197f,.177f,.08f);
    casting(4.812f,.123f,.267f,.351f);
    casting(5.164f,.201f,.414f,.543f,0xd6d2bf,1.09f);
    casting(5.707f,.414f,.312f,.293f,0xd6d2bf,1.09f);
    casting(6,.49f,.461f,.081f);
    casting(6.081f,.433f,.215f,.242f);
    casting(6.323f,.218f,.141f,.168f);
    casting(6.49f,.156f,.169f,.043f);
    casting(6.531f,.141f,.051f,.205f);
    casting(6.733f,.062f,0,.257f);
    for(float y:{1.661f,2.347f,4.742f,5.074f})casting(y,.176f,.176f,.032f,brass,.117f);
    for(float y:{5.168f,5.704f,5.975f})casting(y,y<5.2f?.28f:.453f,y<5.2f?.28f:.456f,.055f);
    // Side balconies and the paired projecting national and European flags.
    float u=s*11.2f;
    for(float hand:{-1.f,1.f}){
        V a{u+hand*1.212f,7.972f,-67.332f};
        m.beam(a,a+V{0,1.313f,-.959f},.256f,stone,.153f);
        for(int i=0;i<4;i++)
            m.box(a+V{0,.311f*i,-.191f*i},{.327f+.037f*i,.155f,.368f+.187f*i},i%2?shade:stone,.158f);
    }
    for(float h:{9.37f,10.32f})
        m.box({u,h,-67.844f},{3.31f,.151f,1.372f},trim,.235f);
    for(int i=-6;i<=6;i++)
        m.cyl({u+.23f*i,9.426f,-68.38f},.064f,.069f,.866f,8,stone,.17f);
    V p{u,10.864f,-67.679f},q{u+s*.81f,13.111f,-71.088f};
    m.rod(p,q,.039f,9,iron,.03f);
    m.sphere(q,{.082f,.082f,.082f},8,6,brass,.19f);
    auto flag=[&](float a,float b){
        return q+V{s*3.21f*a,-1.635f*b-.736f*a+.135f*sinf(7*a+b),-.21f*a+.268f*sinf(a*8+b*.72f)};
    };
    for(int j=0;j<9;j++)for(int i=0;i<12;i++){
        V a=flag(i/12.f,j/9.f),b=flag((i+1)/12.f,j/9.f);
        V c=flag((i+1)/12.f,(j+1)/9.f),d=flag(i/12.f,(j+1)/9.f);
        C col=s<0?(j<3?0xb5233c:j<6?0xf8f4e7:0x245e45):0x1a397a;
        m.quad(a,b,c,d,col,.044f);
    }
    if(s>0)for(int i=0;i<12;i++){
        float a=i*PI/6;
        m.sphere(flag(.5f+.147f*cosf(a),.5f+.275f*sinf(a)),{.046f,.046f,.043f},6,4,0xeac851,.12f);
    }
}
inline void build(Mesh& m){
    for(float x:{-5.6f,0.f,5.6f})doorway(m,x);
    for(float s:{-1.f,1.f}){
        for(float x:{2.8f,8.4f})pier(m,s*x);
        flank(m,s);
    }
}
 } // namespace entrance
} // namespace orszaghaz

inline void buildParliament(Mesh& m){
    using namespace orszaghaz;
    auto block=[&](float x,float z,float w,float d,float h,float rise,float cut,bool arcade=false){
        if(arcade){
            // Set the wall back three metres. The landing runs to the top stair.
            m.box({x,h*.5f,z-1.5f},{w,h,d-3},stone,.18f);
            m.box({x,1.735f,z+3.36f},{w,3.47f,4.72f},stone,.14f);
            m.box({x,(h+13.16f)*.5f,z+2.5f},{w,h-13.16f,3},stone,.16f);
        }else m.box({x,h*.5f,z},{w,h,d},stone,.18f);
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
        block(s*64.45f,33,77.1f,8,26.4f,5.6f,3.6f,true);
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
            wall({m,{x,0,z+(z>0?11.5f:-11.5f)},z>0?0.f:PI},24,5,4);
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
                if((j+k)%4==1)f.pane(k*3.62f,4.21f+j*5.06f,.12f,1.46f,3.04f,occupiedGlass,.5f);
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
    entrance::build(m);
    for(int i=0;i<9;i++){
        float h=(9-i)*.15f;
        m.box({0,h*.5f,-67.18f-i*.48f},{19+i*.44f,h,.51f},stone,.18f);
    }
    for(float s:{-1.f,1.f}){
        wall({m,{s*26.5f,0,-61},PI},25,5,0);
        wall({m,{s*39,0,-53.5f},s*PI/2},15,3,0);
        for(float x:{13.f,37.6f})pinnacle(m,{s*x,25.75f,-60},1.95f,16.88f,false);
    }
    cupola(m);
}
} // namespace scene
