#pragma once
#include "Foliage.h"
#include <string_view>

namespace scene {
namespace campus {
constexpr C trim=0xe6d3b1, ivory=0xf2e4ca, ochre=0xbca17f, brick=0x997c69,
            glass=0x2d3c49, frame=0x403732, clay=0xa02f32, amber=0xffcf85, slate=0x45444a;
struct Detail {
    Mesh& m;
    void rect(float x,float y,float z,float w,float h,C c,float g=0)const{
        m.quad({x-w/2,y,z},{x+w/2,y,z},{x+w/2,y+h,z},{x-w/2,y+h,z},c,g);
    }
    void bar(float x,float y,float z,float w,float h,float d,C c=trim,float g=.09f)const{
        m.box({x,y,z},{w,h,d},c,g);
    }
    // Compact enamel lettering. Lower case a/e/o/u encode Á, É, Ö and Ű.
    void lettering(float x,float y,float z,float h,std::string_view text,C ink)const{
        static constexpr std::string_view alphabet="ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        static constexpr unsigned char strokes[][5]={
            {126,9,9,9,126},{127,73,73,73,54},{62,65,65,65,34},{127,65,65,34,28},
            {127,73,73,73,65},{127,9,9,9,1},{62,65,73,73,58},{127,8,8,8,127},
            {65,65,127,65,65},{32,64,65,63,1},{127,8,20,34,65},{127,64,64,64,64},
            {127,2,12,2,127},{127,4,8,16,127},{62,65,65,65,62},{127,9,9,9,6},
            {62,65,81,33,94},{127,9,25,41,70},{38,73,73,73,50},{1,1,127,1,1},
            {63,64,64,64,63},{31,32,64,32,31},{127,32,24,32,127},{99,20,8,20,99},
            {3,4,120,4,3},{97,81,73,69,67}};
        float u=h/7;
        x-=(text.size()*6.f-1)*u*.5f;
        for(char c:text){
            auto index=alphabet.find(c>='a'?char(c-'a'+'A'):c);
            if(index!=alphabet.npos){
                for(int i=0;i<5;i++)for(int j=0;j<7;j++)
                    if((strokes[index][i]>>j)&1)rect(x+u*(i+.5f),y+(6-j)*u,z,u,u,ink,.38f);
                if(c=='o')for(int i:{1,3})rect(x+u*(i+.5f),y+7.5f*u,z,u,u,ink,.38f);
                if(c=='u')for(float k:{0.f,2.f})m.beam({x+u*(k+1),y+7.5f*u,z},{x+u*(k+2),y+8.7f*u,z},.76f*u,ink,.38f);
                if(c=='a'||c=='e')m.quad({x+2*u,y+7.4f*u,z},{x+3*u,y+7.4f*u,z},
                    {x+4*u,y+8.6f*u,z},{x+3*u,y+8.6f*u,z},ink,.38f);
            }
            x+=6*u;
        }
    }
    void roundel(float x,float y,float z,float r,C border,C centre)const{
        auto at=[&](int i,float t){return V{x+r*t*cosf(i*PI/12),y+r*t*sinf(i*PI/12),z};};
        for(int i=0;i<24;i++){
            m.quad(at(i,.75f),at(i,1),at(i+1,1),at(i+1,.75f),border,.11f);
            m.tri({x,y,z},at(i,.75f),at(i+1,.75f),centre,.065f);
        }
    }
    void flags(float gap,float y,float z)const{
        for(int j=-1;j<=1;j++){
            V a{gap*j,y,z},tip=a+V{j*1.2f,4,2.5f};
            m.beam(a,tip,.084f,0x90795b);
            m.sphere(tip,{.135f,.135f,.135f},6,4,amber,.22f);
            constexpr C hu[]={0xbd2430,0xfff8e8,0x287552};
            auto point=[&](int i,float k){return tip+(a-tip)*(.033f+k*.101f)
                +V{i*.34f,-i*.076f,.16f*sinf(i*1.54f)+i*.13f};};
            for(int i=0;i<8;i++)for(int k=0;k<3;k++)
                m.quad(point(i,k),point(i+1,k),point(i+1,k+1),point(i,k+1),j?0x264883:hu[k],.16f);
            if(j==0)continue;
            // Both faces follow the folds of the blue cloth. Each of the
            // twelve five-pointed stars stays upright around the circle.
            for(int star=0;star<12;star++){
                float angle=star*PI/6,u=4+1.28f*sinf(angle),v=1.5f-.99f*cosf(angle);
                for(float side:{-1.f,1.f}){
                    auto cloth=[&](float i,float k){
                        int panel=int(i);
                        return lerp(point(panel,k),point(panel+1,k),i-panel)+V{0,0,side*.021f};
                    };
                    auto tipAt=[&](int n){
                        float r=n%2?.083f:.22f;
                        return cloth(u+r*sinf(n*PI/5),v-r*.78f*cosf(n*PI/5));
                    };
                    for(int n=0;n<10;n++)m.tri(cloth(u,v),tipAt(n),tipAt(n+1),0xffd338,.18f);
                }
            }
        }
    }
    void arch(float x,float y,float z,float w,float h,float rim,C edging,C pane,float g=0,int n=7)const{
        float r=w*.5f,top=y+h-r;
        rect(x,y,z,w,h-r,pane,g);
        auto point=[&](int i,float dr){return V{x+(r+dr)*cosf(i*PI/n),top+(r+dr)*sinf(i*PI/n),z+dr*.65f};};
        for(int i=0;i<n;i++){
            m.tri({x,top,z},point(i,0),point(i+1,0),pane,g);
            m.quad(point(i,0),point(i,rim),point(i+1,rim),point(i+1,0),edging,.13f);
        }
        for(float s:{-1.f,1.f})rect(x+s*(r+rim*.5f),y,z+.04f,rim,h-r,edging,.1f);
    }
    void window(float x,float y,float z,float w,float h,int seed,C edge=trim)const{
        unsigned value=uint32_t(seed)*2246822519u+uint32_t(int(x*31))*1597334677u+uint32_t(int(y*13))*2246822519u;
        value^=value>>16;
        bool on=value%11<2;
        constexpr C unlit[]={0x485058,0x313b46,0x393e43,0x57616a};
        constexpr C lit[]={amber,0xf3ba83,0xf9dfa3,0xd9c5a2};
        arch(x,y,z+.085f,w,h,.18f,edge,on?lit[value%4]:unlit[value%4],on?.12f+.036f*(value%5):0,9);
        // Return the jambs to the dark inner sash. Keep the two sides at
        // different luminance, even when the opening is in deep shade.
        const float spring=y+h-w*.5f;
        for(float side:{-1.f,1.f}){
            float q=x+side*w*.5f;
            m.quad({q,y,z+.09f},{q,spring,z+.09f},{q,spring,z+.26f},{q,y,z+.26f},
                   side<0?0x826d56:0x554738);
            rect(q+.084f*side,y,z+.26f,.17f,spring-y,edge);
            rect(q-.065f*side,y,z+.108f,.128f,spring-y,0x29292b);
            m.quad({q,y,z+.26f},{q,spring,z+.26f},{q+.17f*side,spring,z+.1f},{q+.17f*side,y,z+.1f},edge);
        }
        m.quad({x-w*.5f,y,z+.09f},{x+w*.5f,y,z+.09f},{x+w*.5f,y,z+.33f},{x-w*.5f,y,z+.33f},edge);
        rect(x,y-.115f,z+.33f,w+.36f,.125f,edge);
        rect(x,y-.18f,z+.065f,w+.29f,.073f,0x756048);
        if(w>1.5f)for(int j=-2;j<=2;j++){
            float a=.48f*j;
            V base{x,spring,z+.164f},tip=base+V{sinf(a)*w*.49f,cosf(a)*w*.49f,0};
            V span{.029f*cosf(a),-.029f*sinf(a),0};
            m.quad(base-span,base+span,tip+span,tip-span,frame);
        }
        rect(x,y+h-w*.5f-.24f,z+.123f,w,.24f,0x493a31);
        for(float k:{-1.f,1.f})rect(x+k*w*.28f,y,z+.137f,.055f,h-w*.5f,frame);
        if(value%3==1)rect(x,y+h-w*.5f-.74f,z+.13f,w,.68f,0xa89679,.07f);
        rect(x,y,z+.156f,.11f,h,frame);
        rect(x,y+h-w*.5f,z+.165f,w,.123f,frame);
        rect(x,y+h*.39f,z+.165f,w,.097f,frame);
    }
    void column(float x,float y,float z,float r,float h)const{
        bar(x,y+.46f,z,r*2.76f,.92f,r*2.76f);
        m.cyl({x,y+.86f,z},r*1.32f,r,.45f,10,ivory,.19f);
        m.cyl({x,y+1.31f,z},r,.84f*r,h-2.08f,10,ivory,.23f);
        m.cyl({x,y+h-.77f,z},r*.84f,r*1.41f,.53f,10,trim,.2f);
        bar(x,y+h-.13f,z,r*2.96f,.3f,r*2.96f,ivory,.24f);
    }
    void rail(float x,float y,float z,float w,int n)const{
        bar(x,y,z,w,.26f,.62f);
        bar(x,y+1.03f,z,w,.24f,.61f);
        for(int j=0;j<=n;j++)bar(x+(j*1.f/n-.5f)*w,y+.49f,z,.21f,.93f,.29f);
    }
    void roof(float x,float y,float z,float w,float d,float h,float inset,C c)const{
        auto q=[&](float a,float b,float u){return V{x+a*(w*.5f-inset*u),y+h*u,z+b*(d*.5f-inset*u)};};
        for(float s:{-1.f,1.f}){
            m.quad(q(s,-1,0),q(s,1,0),q(s,1,1),q(s,-1,1),c,-4);
            m.quad(q(-1,s,0),q(1,s,0),q(1,s,1),q(-1,s,1),c,-4);
            for(float k:{-1.f,1.f})m.beam(q(s,k,0),q(s,k,1),.18f,0x5b635d);
        }
        bar(x,y+h,z,w-2*inset+.2f,.31f,d-2*inset+.2f,c,.02f);
    }
    // Small lozenges laid on the sloped planes of the glazed ceramic roofs.
    void lozenges(V a,V b,V rise,int nx,int ny,bool market)const{
        V dx=(b-a)/nx,dy=rise/ny;
        for(int i=0;i<nx;i++)for(int j=0;j<ny;j++){
            V p=a+dx*(i+.5f)+dy*(j+.5f);
            C col=market?((i+j)%2?0x526653:0xb98943):((i+j)%2?0xffebba:0x5c816c);
            m.quad(p+dx*.48f,p+dy*.49f,p-dx*.48f,p-dy*.49f,col,.04f);
            if((i+j)%2==0){
                V q=p+V{0,.058f,0};
                m.quad(q+dx*.18f,q+dy*.23f,q-dx*.18f,q-dy*.23f,market?0x883f20:ivory);
            }
        }
    }
    // Follow the hip inwards on each course, including the two long returns.
    void tiledRoof(float x,float y,float z,float w,float d,float h,float inset,C c,int rows,float pitch,bool market)const{
        roof(x,y,z,w,d,h,inset,c);
        for(V out:{V{0,0,1},V{1,0,0},V{0,0,-1},V{-1,0,0}}){
            V across{out.z,0,-out.x};
            float span=out.z?w:d,depth=out.z?d:w;
            V rise=V{0,h,0}-out*inset;
            V base=V{x,y+.055f,z}+out*(depth*.5f+.045f);
            for(int j=0;j<rows;j++){
                V a=base+rise*(j/float(rows));
                float width=span-2*inset*(j+1)/rows;
                V edge=across*(width*.5f);
                lozenges(a-edge,a+edge,rise/rows,std::max(1,int(width/pitch)),1,market);
            }
        }
    }
    void wing(float x,float z,float w,float h,int count,bool customs)const{
        // Rusticated corner blocks and a continuous stone basement.
        if(customs){
            for(float k:{-1.f,1.f})for(int j=0;j<35;j++)
                bar(x+k*(w/2-.42f),.39f+j*.605f,z+.27f,j%2?1.17f:.81f,.49f,.56f,trim);
            for(int i=0;i<14;i++)rect(x,.5f+i*.5f,z+.034f,w,.042f,0x886750);
        }
        float step=w/count;
        bar(x,h/2,z-9.5f,w,h,19,customs?ochre:brick,-4);
        for(float y:{.71f,7.73f,14.32f,h-1.85f,h-.21f})
            bar(x,y,z-9.5f,w+.42f,.33f,19.82f,y>15?ivory:trim);
        for(int i=0;i<count;i++){
            float u=x+(i-(count-1)*.5f)*step;
            if(customs){
                rect(u,.89f,z+.09f,2.52f,.58f,frame);
                for(int k=-3;k<=3;k++)rect(u+.34f*k,.89f,z+.14f,.067f,.58f,trim);
                for(float k:{-1.f,1.f})m.beam({u,19.98f,z+.43f},{u+2*k,19.36f,z+.43f},.21f,ivory);
            }
            window(u,1.68f,z,step*.52f,4.34f,i);
            for(int k=0;k<2;k++){
                float y=8.78f+6.32f*k;
                if(customs)for(float s:{-1.f,1.f})window(u+s*.72f,y,z,1.21f,3.85f,i+k*38);
                else window(u,y,z,step*.54f,3.55f,i+k*38);
                bar(u,y-.12f,z+.17f,step*.72f,.26f,.55f);
                if(k==0||!customs)bar(u,y+4.23f,z+.17f,step*.78f,.27f,.67f);
            }
            bar(u+step*.5f,13.9f,z+.15f,.43f,12.3f,.4f,customs?trim:0xba8868);
            for(int j=-1;j<=1;j++)bar(u+j*step/3,h-.69f,z+.22f,.45f,.78f,.64f,ivory);
        }
        if(!customs&&w>20)roof(x,h,z-9.5f,w,19,4.98f,6.73f,0x984734);
    }
    void portico(float width,float z,bool customs)const{
        int n=customs&&width>20?9:3;
        float gap=width/n,H=customs?9.74f:7.86f;
        for(int i=0;i<n;i++){
            float x=(i-(n-1)*.5f)*gap;
            arch(x,.58f,z+.05f,gap*.8f,H-.89f,.41f,ivory,0x342726);
            if(!customs){
                for(float side:{-1.f,1.f}){
                    float center=x+side*1.02f;
                    rect(center,.66f,z+.16f,1.96f,4.43f,0x70462d);
                    for(int k=0;k<3;k++){
                        rect(center,.81f+1.39f*k,z+.19f,1.69f,1.22f,0x35251c);
                        rect(center,.89f+1.39f*k,z+.21f,1.5f,1.07f,k?0x4f5b60:0x533021);
                    }
                    bar(x+.22f*side,2.4f,z+.31f,.07f,.69f,.13f,0xb79144);
                }
                for(int k=-3;k<=3;k++)
                    m.beam({x,5.18f,z+.29f},{x+2.25f*sinf(.39f*k),5.18f+2.25f*cosf(.39f*k),z+.29f},.066f,0x765436);
            }
            if(customs){
                rect(x,.64f,z+.14f,2.87f,4.62f,0x614235);
                for(int j=-1;j<=1;j++)for(int k=0;k<4;k++){
                    rect(x+j*.85f,.83f+k*1.03f,z+.17f,.69f,.89f,0x39241e);
                    rect(x+j*.85f,.92f+k*1.03f,z+.19f,.52f,.71f,0x543426);
                }
                for(float k:{-1.f,1.f})bar(x+k*1.63f,2.93f,z+.29f,.32f,4.79f,.49f,trim);
                bar(x,5.26f,z+.28f,4,.32f,.71f,ivory);
                for(int k=-3;k<=3;k++)m.beam({x,7.19f,z+.28f},{x+2*sinf(.43f*k),7.19f+2*cosf(.43f*k),z+.28f},.065f,frame);
                for(float k:{-1.f,1.f})m.beam({x,6.28f,z+.28f},{x+1.81f*k,5.31f,z+.28f},.28f,trim,.12f);
            }
            rect(x,.61f,z+.22f,.108f,H-1,frame);
            rect(x,H-gap*.43f,z+.21f,gap*.8f,.15f,frame);
        }
        for(int i=0;i<=n;i++)column(gap*(i-n*.5f),.53f,z+1.57f,.48f,H-.47f);
        bar(0,H,z+1,width+2,.75f,3.2f,ivory,.22f);
        rail(0,H+.47f,z+2.37f,width+1,n*8);
        for(int j=0;j<4;j++)bar(0,.072f*(4-j),z+2.58f+.48f*j,width+3,.144f*(4-j),.51f);
    }
    void academicBlock(float x,float z,float w,float d,float h,C c)const{
        bar(x,h/2,z,w,h,d,c,-1);
        bar(x,h-.26f,z,w+.64f,.61f,d+.64f,trim,.06f);
        roof(x,h,z,w,d,5.4f,std::min(w,d)*.36f,slate);
    }
    void bme()const{
        // BME K, a recessed brick front between the two patterned corner roofs.
        for(float s:{-1.f,1.f}){
            wing(s*53,-7.9f,56,22.16f,13,false);
            wing(s*90,-3.4f,18.2f,25.36f,3,false);
            for(int i=-1;i<=1;i++)bar(s*90+i*6,13.1f,-3.23f,.28f,23.2f,.42f,trim);
            tiledRoof(s*90,25.4f,-13,18.31f,19.3f,7.8f,6.25f,0xb15c31,5,1.42f,false);
            // White stone caps rise above the glazed corner pavilions.
            for(float edge:{-1.f,1.f}){
                V base{s*90+edge*2.85f,33.28f,-9.96f};
                m.cyl(base,.36f,.21f,1.13f,8,trim);
                m.sphere(base+V{0,1.21f,0},{.31f,.32f,.31f},8,4,ivory);
            }
            for(int j=0;j<13;j++){
                float x=s*(27.2f+j*4.29f);
                bar(x,22.42f,-8.21f,.41f,.91f,.54f,trim);
                bar(x,27.27f,-14.81f,.18f,.73f,.23f,0x567364);
            }
            for(int j=0;j<9;j++){
                float x=s*(28.5f+j*6);
                bar(x,24,-10.12f,1.82f,1.96f,2.71f,slate);
                arch(x,23.25f,-8.71f,1.27f,1.46f,.13f,trim,glass);
            }
            academicBlock(s*90,-58,18,72,22.4f,brick);
            academicBlock(s*27,-59,15,78,21.8f,brick);
            academicBlock(s*66,-123,66,26,18.9f,ochre);
            bar(s*21,12.6f,-10,9.3f,25.2f,24.5f,ivory,.18f);
            for(float y:{1.2f,7.78f,14.7f,21.6f,25.1f})bar(s*21,y,-10,10,.43f,25.29f);
            for(int i=-1;i<=1;i++){
                for(int j=0;j<3;j++)window(s*21+i*1.91f,2.61f+j*6.28f,2.26f,1.21f,3.68f,i+j+1);
                for(float j:{-.49f,.49f})window(s*21+i*2.5f+j,22.16f,2.26f,.62f,2.21f,7);
            }
            tiledRoof(s*21,25.4f,-2.21f,9.7f,9.76f,8.19f,4.57f,clay,7,1,false);
            for(float k:{-1.f,1.f})for(int j=0;j<28;j++)
                bar(s*21+k*4.12f,.5f+j*.76f,2.42f,j%2?.94f:.61f,.66f,.52f,trim);
            bar(s*21,28.03f,.85f,1.69f,2.38f,1.58f,ivory);
            m.cyl({s*21,33.59f,-2.21f},.29f,0,2.56f,6,slate);
            window(s*21,27.38f,1.67f,1.1f,1.84f,33);
        }
        academicBlock(0,-93,199,21,21.8f,brick);
        academicBlock(0,-47,46,42,22.4f,ochre);
        bar(0,11.82f,-13,33,23.64f,26,ivory,.2f);
        bar(0,4.12f,1,32.94f,8.24f,2.4f,ivory,.16f);
        portico(17.52f,2.2f,false);
        for(float s:{-1.f,1.f})for(int i=-1;i<=1;i++)window(s*12.54f+i*1.55f,2.14f,2.2f,1.02f,3.38f,i+7);
        for(int i=-2;i<=2;i++){
            float u=i*6.02f;

            arch(u,9.56f,.24f,4.73f,9.77f,.35f,trim,glass,0,16);
            for(int j=-3;j<=3;j++){
                float phi=j*.389f;
                m.beam({u,16.97f,.39f},{u+2.34f*sinf(phi),16.97f+2.34f*cosf(phi),.39f},.075f,0x876648);
            }
            for(int j=-2;j<=2;j++)for(int k=0;k<4;k++)
                rect(u+j*.88f,9.81f+k*1.82f,.28f,.8f,1.63f,(j+k+i)%3?0x43525a:0x596369);
            for(float side:{-1.f,1.f}){
                float edge=u+side*2.39f;
                bar(edge,13.21f,1.25f,.25f,7.51f,2.17f,trim);
                for(int j=0;j<7;j++)bar(edge,9.93f+j*1.08f,2.39f,.32f,.94f,.31f,ivory);
            }
            for(int k=-1;k<=1;k++)rect(u+k*1.06f,9.56f,.32f,.14f,9.35f,frame);
            for(int k=0;k<4;k++)rect(u,11.07f+k*1.82f,.32f,4.63f,.12f,frame);
        }
        for(int i=0;i<=5;i++)column((i-2.5f)*6.02f,8.54f,2.51f,.63f,13.53f);
        // Carved foliate capitals, shadowed abacus and dentil course.
        for(int i=0;i<=5;i++){
            float x=(i-2.5f)*6.02f;
            for(int j=0;j<9;j++){
                float a=j*PI/8;
                V p{x,20.64f,2.51f},v{cosf(a),0,sinf(a)};
                m.tri(p+v*.58f,p+v*.9f+V{-.19f*sinf(a),.98f,.19f*cosf(a)},
                      p+v*.95f+V{.19f*sinf(a),.98f,-.19f*cosf(a)},0xc4a780);
            }
            m.cyl({x,20.61f,2.51f},.68f,.68f,.18f,12,trim);
        }
        for(int j=-30;j<=30;j++)bar(j*.53f,21.47f,3.22f,.29f,.33f,.38f,trim);
        bar(0,22.2f,1,33,1.29f,4.68f,ivory,.24f);
        rail(0,22.9f,3.1f,33,49);
        roof(0,23.5f,-10,34,26,8.82f,7.38f,clay);
        lozenges({-10,30.61f,-2.84f},{10,30.61f,-2.84f},{0,1.5f,-1.25f},15,1,false);
        for(int i=-2;i<=2;i++){
            float x=i*6.02f;
            arch(x,23.51f,3.14f,1.72f,1.37f,.21f,ivory,glass);
            rect(x,23.51f,3.21f,.09f,1.32f,trim);
            rect(x,24.11f,3.21f,1.51f,.08f,trim);
        }
        for(int i=-1;i<=1;i++){
            bar(i*6.17f,27.26f,-.88f,2.96f,1.88f,2.71f,trim);
            rect(i*6.17f,26.53f,.54f,2.47f,1.47f,glass);
            bar(i*6.17f,28.29f,-.88f,3.44f,.39f,3.08f,slate);
        }
        lettering(0,21.87f,4.62f,.65f,"BUDAPESTI MuSZAKI eS GAZDASaGTUDOMaNYI EGYETEM",0x62482c);
        flags(6.1f,9.42f,4.89f);
        for(int j=-11;j<=11;j++){
            bar(j*.85f,32.63f,-4.33f,.21f,.89f,.23f,0x577565);
            m.cyl({j*.85f,33.04f,-4.33f},.19f,0,.56f,6,0x66836b);
        }
        for(float k:{-1.f,1.f}){
            V p{k*10.68f,.23f,5.3f};
            bar(p.x,.82f,p.z,1.65f,1.64f,1.92f,trim);
            m.cyl(p+V{0,1.39f,0},.55f,.32f,2.35f,9,ivory,.12f);
            m.sphere(p+V{0,4.05f,0},{.35f,.46f,.36f},9,6,trim,.12f);
            m.beam(p+V{0,3.54f,0},p+V{.63f*k,2.42f,.31f},.29f,ivory);
        }
        // Neighbouring faculties and the library come from the mapped footprints.
    }
    void curtain(float width,float h,bool north,bool front,unsigned face)const{
        int count=int(width/2.65f);
        float pitch=width/count;
        C red=north?0xb8684d:0x8c352a;
        rect(0,0,.04f,width,h,red,-4);
        if(north)rect(0,11,.11f,width,h-11,0x374250);
        for(int i=0;i<count;i++){
            float x=(i-(count-1)*.5f)*pitch;
            int period=front?count/2:count;
            int idx=i%period;
            bool pilaster=(idx<period/4||idx>=period-period/4)&&idx%2==0;
            if(pilaster){
                bar(x,18,.68f,pitch-.09f,15,1.36f,north?0xbb694d:0xad5541,-4);
                bar(x,25.52f,.63f,pitch,.16f,1.49f,0xaba7a0);
            }
            if(pilaster&&front)for(int j=1;j<15;j++){
                rect(x,10.53f+j,1.372f,pitch-.1f,.036f,0x7d3c32);
                rect(x+pitch*.44f,10.53f+j,1.377f,.12f,.93f,0x994632);
            }
            if(north)rect(x+pitch*.5f,11,.27f,.092f,h-11,0xb6b9b7);
            if(i%2==0&&std::abs(x)>9){
                rect(x,1.67f,.12f,pitch*.84f,6.56f,glass);
                rect(x,4.89f,.17f,pitch*.84f,.17f,0x7d868a);
            }
            for(int j=0;j<6;j++){
                if(pilaster&&j<4)continue;
                unsigned r=uint32_t(i+j*87)*2654435769u;
                r^=r>>16;
                constexpr C reflected[]={0x1c2835,0x293944,0x354856,0x485c6d,0x718699,0x9dabb7,0xb4c0c8};
                C c=reflected[(j+int(r%2)+int(1.1f*sinf(x*.16f))+1)*6/8];
                if(north&&j>=4&&(idx<period/4||idx>=period-period/4))c=reflected[r%3];
                float y=11.49f+3.93f*j;
                float w=pitch*(north?.94f:.69f),height=north?2.59f:2.41f;
                // Tag 26 keeps the daytime reflection and fades in warm light
                // with the street lamps. Give each elevation its own pattern.
                unsigned room=(r^(face*2246822519u))*1597334677u;
                bool lit=(room>>16)%6==0;
                rect(x,y,.21f,w,height,c,lit?26.f:.016f);
                // Reflected strip sky above the opening light, with the
                // neighbouring slab edge visible through the lower pane.
                if(north){
                    rect(x,y+1.93f,.233f,w,.65f,reflected[std::min(6,j+1)],lit?26.f:.017f);
                    rect(x,y+.05f,.237f,w,.16f,0x222e38);
                    rect(x,y-.098f,.33f,w,.098f,0x889399);
                    if(front)rect(x+.58f,y+1.91f,.335f,.055f,.66f,0xa1abad);
                }else if(front){
                    rect(x,y+.12f,.23f,w,.12f,0x322d2c);
                    rect(x,y+height-.12f,.23f,w,.12f,0x51453d);
                }
                if(r%4==0){
                    float shade=.47f+.26f*(r%7);
                    rect(x,y+height-shade,.245f,w,shade,r%3?0xb6b8b1:0x8b9798);
                }
                rect(x,y,.31f,.076f,height,0x34434c);
                rect(x,y+1.86f,.32f,w,.082f,0x303d45);
                if(!north)bar(x,y-.07f,.29f,w+.18f,.14f,.58f,0x92827b);
                if(r%17==3){
                    rect(x+.45f,y,.35f,.45f,.25f,0x925c42);
                    rect(x+.45f,y+.25f,.35f,.55f,.4f,0x445939);
                }
            }
        }
        if(north)for(int i=0;i<6;i++){
            bar(0,11.f+i*3.93f,.25f,width,.1f,.09f,0x9ba9af);
            bar(0,14.11f+i*3.93f,.25f,width,.1f,.09f,0x9ba9af);
        }
        for(int i=0;i<=count;i+=4){
            float x=i*pitch-width*.5f;
            bar(x,5.3f,.34f,.45f,10.6f,.8f,red,-4);
        }
        bar(0,.48f,.35f,width,.89f,.73f,0x93877c);
        bar(0,h-.26f,.54f,width+.95f,.57f,1.21f,0xaeb7b9);
        if(!front)return;
        bar(0,5.48f,2.88f,17.82f,.84f,.39f,0x203b53);
        lettering(0,5.25f,3.12f,.45f,north?"ELTE   eSZAKI ToMB":"ELTE   DeLI ToMB",ivory);
        bar(0,10.56f,.33f,width,.57f,.78f,ivory);
        for(int k=-1;k<=1;k++){
            arch(k*5.34f,.07f,.24f,4.71f,9.6f,.28f,0xcf8667,glass);
            rect(k*5.34f,.09f,.35f,.14f,9.45f,0x938578);
            rect(k*5.34f,5.68f,.35f,4.64f,.16f,0x938578);
            for(float s:{-1.f,1.f}){
                rect(k*5.34f+s*.89f,.18f,.81f,1.72f,3.12f,0x96714e,.33f);
                rect(k*5.34f+s*.27f,1.04f,.89f,.086f,1.26f,ivory);
                bar(k*5.34f+s*1.81f,1.67f,.81f,.12f,3.32f,.24f,frame);
            }
            bar(k*5.34f,5.91f,1.45f,5.08f,.31f,2.95f,0x4e5051);
            bar(k*5.34f,5.74f,2.76f,4.64f,.09f,.14f,amber,1.31f);
        }
    }
    void science(bool north)const{
        const auto firstBuildingVertex=m.v.size();
        // ELTE local grid. +z faces the river. Plan coordinates (m) rounded
        // from OSM r6907943 and w243289124, © OpenStreetMap contributors.
        // The façade and roof levels are inferred, including the roof lights.
        float h=north?34.72f:35.21f;
        C tile=north?0x949fa7:0xcf8c63,wall=north?0xa95c43:0x9d4432;
        auto mass=[&](float l,float r,float a,float b,float y){
            bar((l+r)*.5f,y*.5f,(a+b)*.5f,r-l,y,b-a,wall,-4);
        };
        auto shell=[&](float l,float r,float a,float b,float y,float rise){
            mass(l,r,a,b,y);
            float w=r-l,d=b-a,x=(l+r)*.5f,z=(a+b)*.5f;
            float e=std::min({6.f,w*.27f,d*.27f});
            roof(x,y,z,w+.38f,d+.38f,rise,e,tile);
            bar(x,y+rise+.16f,z,w-2*e+.42f,.22f,d-2*e+.42f,north?0x858e90:0xbb805d,-4);
            for(int k=0;k<int((w-2*e)/2.26f);k++){
                float u=l+e+.8f+2.26f*k;
                for(float s:{-1.f,1.f})m.beam({u,y+.03f,z+s*(d*.5f+.19f)},
                    {u,y+rise+.08f,z+s*(d*.5f-e+.19f)},.072f,north?0x687682:0x965b46);
            }
            if(w>28)for(int j=-1;j<=1;++j){
                float u=x+.275f*w*j;
                bar(u,y+rise+.57f,z,6.9f,.69f,2.65f,0x405462);
                for(int i=-2;i<=2;i++)bar(u+i*1.36f,y+rise+.96f,z,.1f,.11f,2.69f,0xabb2b1);
            }
        };
        auto face=[&](float x,float z,float w,float angle,bool entrance){
            Mesh side;
            Detail{side}.curtain(w,h,north,entrance,(north?3u:0u)+(entrance?0u:angle<0?1u:2u));
            m.append(side,{x,0,z},angle);
        };
        // Lower sunken façades in the slots between wings and on the rear
        // laboratory block. Set the reveal behind the thin lintel strips.
        auto windows=[&](float x,float z,float w,float angle,float top){
            auto point=[&](float u,float y,float t){
                return V{x,y,z}+yawed({u,0,t},angle);
            };
            auto pane=[&](float u,float y,float width,float height,float t,C c){
                auto p=[&](float a,float b){return point(u+a*width,y+b*height,t);};
                m.quad(p(-.5f,0),p(.5f,0),p(.5f,1),p(-.5f,1),c);
            };
            int bays=std::max(1,int(w/2.85f));
            float pitch=w/bays;
            for(int row=0;5.8f+3.9f*row<top;row++){
                float y=2.7f+3.9f*row;
                pane(0,y-.14f,w,.14f,.19f,0x948d85);
                for(int i=0;i<bays;i++){
                    float u=(i+.5f)*pitch-w*.5f;
                    C c=(i*23+row*17)%9<3?0x4b5b64:0x283944;
                    pane(u,y,pitch*.75f,2.15f,.085f,c);
                    pane(u,y+1.54f,pitch*.76f,.095f,.12f,0x7a8587);
                }
            }
        };
        // The long riverside row has a lower central atrium between two
        // flanking labs. Its inset roof is covered, unlike the rear courts.
        float l=north?-51.15f:-43.f,r=north?52.f:55.25f;
        float front=north?53.62f:49.94f,back=north?-10.7f:-7.4f;
        float a=back+17.5f,b=front-20.5f;
        shell(l,r,b,front,h,north?4.25f:5.23f);
        shell(l,r,back,a,h-.18f,north?3.4f:4.69f);
        shell(l,l+18,a,b,h,3.23f);
        shell(r-18,r,a,b,h,3.23f);
        mass(l+18,r-18,a,b,18.9f);
        float mid=(l+r)*.5f,z=(a+b)*.5f;
        shell(mid-5.1f,mid+5.1f,a,b,30.76f,2.1f);
        for(float s:{-1.f,1.f}){
            float x=mid+s*((r-l)*.25f-6.5f),w=(r-l)*.5f-23.2f;
            windows(x,a,w,0,h);
            windows(x,b,w,PI,h);
            bar(x,19.1f,z,w-.25f,.37f,b-a-.32f,0x596c74);
            for(int j=0;j<=9;j++){
                float u=x+(j*.1f-.5f)*w;
                bar(u,19.35f,z,.15f,.23f,b-a,0x919fa2);
            }
            for(int j=-3;j<=3;j++)bar(x,19.38f,z+j*(b-a)/7,w,.22f,.13f,0x78858a);
        }
        face(mid,front,r-l,0,true);
        face(l,(front+back)*.5f,front-back,-PI/2,false);
        face(r,(front+back)*.5f,front-back,PI/2,false);
        windows(mid,back,r-l,PI,h);
        // Projecting stair towers at the upstream corner.
        if(north){
            shell(52,58.48f,26.3f,53.43f,h,2.5f);
            windows(58.48f,39.86f,27.1f,PI/2,h);
            windows(55.24f,53.43f,6.48f,0,h);
            for(float x:{-41.7f,49.1f}){
                bar(x,h+1.49f,53.5f,18.25f,3.06f,.42f,0x36414f);
                for(int i=-4;i<=4;i++)bar(x+i*2.22f,h+1.49f,53.5f,.12f,3.11f,.49f,0x9ea6a9);
            }
        }else{
            shell(40,62.27f,49.94f,56.2f,h,2.4f);
            shell(55.25f,62.27f,33.2f,49.94f,h,2.36f);
            windows(62.27f,44.7f,23,PI/2,h);
            windows(51.14f,56.2f,22.27f,0,h);
            // The riverside elevation continues its window grid over the doors.
        }
        if(north){
            // Two actual open courtyards. The eastern edge is the rear wall
            // of the riverside row. The longer link runs toward Petőfi híd.
            shell(-51.5f,45.1f,-46.72f,-26,h-3.72f,3.12f);
            shell(-7,56.9f,-51.3f,-46.72f,h-3.72f,1.26f);
            mass(-51.5f,-31.7f,-26,back,h-4);
            mass(-31.7f,.2f,-26,-17.7f,h-4);
            mass(.2f,6,-26,back,h-4);
            mass(25.6f,52,-18.53f,back,h-4);
            mass(38.7f,45.1f,-26,-18.53f,h-4);
            shell(45.1f,56.9f,-46.72f,-34.6f,h-5,2.1f);
            shell(52,104,-18.9f,-4.35f,11.4f,1.43f);
            windows(78,-4.35f,52,0,11.4f);
            windows(78,-18.9f,52,PI,11.4f);
            windows(56.75f,-34.6f,23,0,29.72f);
            windows(45.1f,-26.56f,15.9f,PI/2,30.7f);
            windows(52,-14.62f,7.68f,PI/2,30.7f);
            auto cap=[&](float x,float z,float w,float d){
                bar(x,h-3.86f,z,w,.31f,d,0x767f86,-4);
                for(int j=-1;j<=1;j++)bar(x+w*.26f*j,h-3.64f,z,.12f,.18f,d,0xa7acac);
            };
            cap(-41.6f,-18.35f,19.8f,15.3f);
            cap(-15.75f,-21.85f,31.9f,8.3f);
            cap(3.1f,-18.35f,5.8f,15.3f);
            cap(38.8f,-14.61f,26.4f,7.82f);
            cap(41.9f,-22.265f,6.4f,7.47f);
            windows(-15.7f,-17.7f,31.8f,0,h-4);
            windows(22.4f,-26,32.4f,0,h-4);
            windows(-3.2f,-46.72f,96.4f,PI,h-4);
            windows(-51.5f,-28.7f,36,-PI/2,h-4);
            windows(25,-51.3f,63.8f,PI,h-4);
            m.cyl({-7,0,-56},3.28f,3.28f,31.6f,18,0x80412e,-4);
            bar(-7,15.6f,-53.6f,6.3f,31.2f,5.4f,wall,-4);
        }else{
            // The south plan is an H with a single central connector.
            shell(-49.4f,61.9f,-39.7f,-20.12f,h-4.3f,4.55f);
            shell(-49.1f,17.3f,-49.8f,-39.7f,h-4.3f,3.2f);
            shell(-5.25f,17.45f,-20.12f,back,h-7,2.15f);
            windows(6.25f,-20.12f,111,0,h-4.3f);
            windows(-15.9f,-49.8f,66.4f,PI,h-4.3f);
            windows(-49.4f,-30,19.5f,-PI/2,h-4.3f);
            windows(61.9f,-30,19.5f,PI/2,h-4.3f);
            for(float x:{-34.f,-20.f,-6.f,5.f})
                bar(x,15.32f,-52,8.4f,30.64f,5.3f,wall,-4);
        }
        // The two diagonal rear boundaries are clipped by adjacent paths.
        auto wedge=[&](V a,V b,V c,float height){
            V rise{0,height,0};
            m.tri(a+rise,b+rise,c+rise,tile,-4);
            for(auto e:{std::pair{a,b},std::pair{b,c},std::pair{c,a}})
                m.quad(e.first,e.second,e.second+rise,e.first+rise,wall,-4);
        };
        if(north){
            wedge({-46.4f,0,-46.72f},{-7,0,-61},{-7,0,-46.72f},30.9f);
            wedge({56.9f,0,-46},{68.42f,0,-34.6f},{56.9f,0,-34.6f},29.72f);
            wedge({104,0,-13.6f},{112.57f,0,-4.8f},{104,0,-4.35f},11.4f);
        }else{
            wedge({17.3f,0,-53.25f},{63.8f,0,-39.7f},{17.3f,0,-39.7f},30.92f);
        }
        if(north)for(int j=0;j<2;j++){
            float x=j?-41.6f:42.6f,r=j?4.22f:6.32f;
            V p{x,37.89f,18.2f};
            m.cyl(p,r,r,4.86f,32,0xb1b5b7,.12f);
            m.cyl(p+V{0,2.23f,0},r+2,r+2,.39f,32,0x505965);
            m.sphere(p+V{0,4.81f,0},{r+.23f,r+.57f,r+.23f},32,16,j?0xf2f0e4:0xb6b4b0,.22f);
            for(int i=0;i<24;i++){
                V a=p+yawed({0,2.52f,r+1.89f},i*PI/12),b=p+yawed({0,2.52f,r+1.89f},(i+1)*PI/12);
                m.beam(a,a+V{0,1.24f,0},.09f,frame);
                m.beam(a+V{0,1.19f,0},b+V{0,1.19f,0},.09f,frame);
            }
            for(float s:{-1.f,1.f})for(int i=0;i<18;i++){
                auto q=[&](int a){return p+V{r*s*.26f,4.81f+(r+.51f)*sinf(a*PI/18),(r+.18f)*cosf(a*PI/18)};};
                m.beam(q(i),q(i+1),.16f,0x8b8f92);
            }
        }
        // The measured plans were digitised around the campus grid at
        // (1385,2728), z=2990. The shared scene anchors use z=3116 and
        // (1409,2845). Register the local mesh once, preserving camera anchors.
        constexpr V planOrigin={-6.56796f,0,-.993892f};
        for(auto i=firstBuildingVertex;i<m.v.size();++i)m.v[i].p+=planOrigin;
    }
    void allegory(float x,float z,int pose)const{
        // Four balcony figures with a staff, book, globe or raised scroll.
        V p{x,10.94f,z};
        bar(x,10.73f,z,1,.46f,.92f,trim);
        float lean=pose%2?.095f:-.095f;
        m.cyl(p,.43f,.23f,1.39f,8,ivory,.15f);
        m.cyl(p+V{0,1.36f,0},.23f,.38f,.72f,8,ivory,.16f);
        m.cyl(p+V{0,2.08f,0},.38f,.15f,.19f,8,trim,.14f);
        m.sphere(p+V{lean,2.49f,.04f},{.23f,.32f,.24f},8,5,trim,.14f);
        for(int k=-2;k<=2;k++){
            V foot=p+V{k*.15f,.04f,.42f-.032f*k*k};
            m.tri(foot,foot+V{.12f,0,-.042f},p+V{k*.07f+lean,1.55f,.23f},0xbda989,.12f);
        }
        for(float s:{-1.f,1.f}){
            V shoulder=p+V{s*.31f,2,0},elbow=p+V{s*.5f,1.6f,.16f};
            V hand=p+V{s*.27f,1.57f,.48f};
            if(pose==0&&s>0)hand=p+V{.63f,1.96f,.24f};
            if(pose==2&&s<0)hand=p+V{-.45f,1.18f,.17f};
            if(pose==3&&s<0){
                elbow=p+V{-.63f,2.14f,.12f};
                hand=p+V{-.72f,2.57f,.24f};
            }
            m.rod(shoulder,elbow,.14f,6,ivory,.1f);
            m.rod(elbow,hand,.106f,6,trim,.1f);
        }
        if(pose==0)m.cyl(p+V{.63f,0,.24f},.063f,.063f,2.94f,6,ochre);
        if(pose==1)bar(x,12.71f,z+.45f,.67f,.52f,.14f,ochre);
        if(pose==2)m.sphere(p+V{.34f,1.88f,.44f},{.31f,.31f,.31f},8,5,ochre);
        if(pose==3)m.rod(p+V{-.95f,2.56f,.24f},p+V{-.52f,2.65f,.24f},.11f,6,ochre);
    }
    void corvinus()const{
        constexpr float half=85,depth=56,inner=half-19,back=depth-17;
        // Inner elevations face the court. Keep the reveals and sills shallow
        // so the windows remain visible from the narrow space between roofs.
        auto elevation=[&](float x,float z,float width,float angle){
            Mesh wall;
            Detail d{wall};
            int bays=int(width/4.5f);
            for(float y:{7.73f,14.32f,21.71f})d.bar(0,y,0,width,.28f,.6f);
            for(int i=0;i<bays;i++)for(int j=0;j<3;j++){
                float u=width*((i+.5f)/bays-.5f),y=1.75f+j*6.41f;
                d.rect(u,y,.05f,2.54f,4.24f,trim);
                d.rect(u,y+.15f,.09f,2.21f,3.9f,(i+3*j)%7?glass:0x786755);
                d.rect(u,y+.15f,.13f,.1f,3.9f,frame);
                d.rect(u,y+2.92f,.14f,2.21f,.13f,frame);
                d.rect(u,y-.12f,.21f,2.83f,.19f,ivory);
            }
            m.append(wall,{x,0,z},angle);
        };
        for(float s:{-1.f,1.f}){
            wing(s*(half+25)*.5f,-3,half-25,22,11,true);
            Mesh side;
            Detail{side}.wing(0,0,depth-3,22,9,true);
            Detail{side}.portico(16,0,true);
            for(int i=0;i<4;i++)Detail{side}.allegory((i-1.5f)*5.33f,2.37f,i);
            m.append(side,{s*half,0,-(depth+3)*.5f},s*PI/2);
            elevation(s*inner,-(back+22)*.5f,back-22,-s*PI/2);
            elevation(s*(inner+25)*.5f,-22,inner-25,PI);
        }
        bar(0,11,-depth+8.5f,2*inner,22,17,ochre,-4);
        elevation(0,-back,2*inner,0);
        elevation(0,-depth,2*half,PI);
        elevation(0,-26,50,PI);
        Mesh rear;
        Detail{rear}.portico(16,0,true);
        for(int i=0;i<4;i++)Detail{rear}.allegory((i-1.5f)*5.33f,2.37f,3-i);
        m.append(rear,{0,0,-depth},PI);
        // Three continuous loops share their corners at each hip and valley.
        auto loop=[](float x,float front,float rear,float y){
            return std::array<V,4>{{{-x,y,front},{x,y,front},{x,y,rear},{-x,y,rear}}};
        };
        auto eave=loop(half,-3,-depth,22),ridge=loop(half-9.5f,-12.5f,-depth+8.5f,27);
        auto court=loop(inner,-22,-back,22);
        for(int i=0;i<4;i++){
            int j=(i+1)%4;
            m.quad(eave[i],eave[j],ridge[j],ridge[i],slate,-4);
            m.quad(ridge[i],ridge[j],court[j],court[i],slate,-4);
            m.beam(ridge[i],ridge[j],.24f,0x625f5c);
        }
        bar(0,12,-13,50,24,26,ochre,-4);
        portico(47.76f,0,true);
        for(float y:{10.f,16.44f,23.4f})bar(0,y,.14f,51,.59f,1.36f,ivory,.2f);
        for(int i=-4;i<=4;i++){
            float x=i*5.34f;
            for(int k=0;k<=1;k++){
                float y=11.12f+k*6.17f;
                for(float s:{-1.f,1.f})window(x+s*.85f,y,.06f,1.49f,3.64f,i+k*8);
                bar(x,y+4.15f,.19f,4.3f,.36f,.71f);
            }
            for(float s:{-1.f,1.f})m.beam({x,22.4f,.43f},{x+s*2.06f,21.42f,.43f},.28f,ivory,.2f);
            for(int j=-2;j<=2;j++)bar(x+j*.94f,22.96f,.36f,.29f,.61f,.83f);
        }
        for(int i=0;i<10;i++)allegory((i-4.5f)*5.34f,2.37f,i%4);
        flags(5.34f,11.54f,2.59f);
        for(float s:{-1.f,1.f}){
            for(int j=0;j<35;j++)
                bar(s*24.52f,.48f+j*.655f,.2f,j%2?1.25f:.87f,.48f,.65f,trim);
            for(int j=0;j<4;j++){
                float x=s*(29+j*14.6f);
                bar(x,25.6f,-12,1.52f,5.21f,2.11f,ochre,-4);
                bar(x,28.21f,-12,1.93f,.32f,2.45f,trim);
            }
        }
        bar(0,9.68f,2.68f,15.47f,.91f,.22f,0x4e3a2c);
        lettering(0,9.41f,2.82f,.53f,"BUDAPESTI CORVINUS EGYETEM",0xf4d293);
        for(int j=-37;j<=37;j++)bar(j*.66f,23.65f,.73f,.24f,.39f,.65f,trim);
        rail(0,24.1f,.21f,50,77);
        for(int i=-5;i<=5;i++)bar(i*4.88f,24.61f,.21f,.67f,1.39f,.82f,ivory);
        for(float s:{-1.f,1.f})rail(s*(half+25)*.5f,22.03f,-3,half-25,73);
        roof(0,24,-14,50,28,5.63f,9,slate);
    }
    void market()const{
        const auto first=m.v.size();
        constexpr C yellow=0xddae71, red=0xb85838;
        bar(0,7.74f,-71,71,15.48f,142,yellow,-4);
        tiledRoof(0,15.5f,-71,72,143,6.75f,8.42f,0x825034,10,.85f,true);
        bar(0,11.5f,-69,24.48f,23,145,yellow,-4);
        for(float s:{-1.f,1.f}){
            V a{12.24f*s,23,3.5f},b{0,28,3.5f};
            m.quad(a,b,b-V{0,0,145},a-V{0,0,145},0x73544a,-4);
            m.beam(a,b,.53f,trim,.19f);
            m.tri(a,b,{0,23,3.5f},yellow,-4);
            m.tri(a-V{0,0,145},b-V{0,0,145},{0,23,-141.5f},yellow,-4);
            for(int i=0;i<3;i++){
                float x=s*(15.16f+4.5f*i);
                window(x,.46f,0,2.71f,6.85f,i,red);
                window(x,9.1f,0,2.31f,4.5f,i+6,red);
            }
            bar(22*s,8.64f,.27f,21,.61f,.94f,red);
            bar(22*s,15.03f,.23f,21,.62f,.81f,red);
            bar(31.44f*s,8.33f,-3.65f,8.76f,16.66f,12.8f,yellow,-4);
            bar(31.44f*s,16.54f,-3.65f,9.33f,.82f,13.47f,trim);
            tiledRoof(31.44f*s,16.88f,-3.65f,9.28f,13.49f,9.72f,4.54f,0x805037,8,.625f,true);
            for(float k:{-1.f,1.f})m.cyl({31.44f*s,26.56f,-3.65f+k*2.12f},.18f,0,1.29f,6,trim);
            window(31.44f*s,.32f,2.76f,3.02f,6.64f,5,red);
            window(31.44f*s,8.04f,2.76f,2.91f,4.64f,16,red);
            for(int j=-1;j<=1;j++)window(31.44f*s+j*1.54f,13.32f,2.76f,1.21f,2.53f,j+1);
            for(int j=0;j<18;j++){
                float z=-4.4f-7.8f*j;
                bar(s*35.77f,8,z,.82f,16,.75f,red);
                bar(s*35.61f,7.95f,z-3.7f,.17f,9.07f,4.6f,glass);
                bar(s*35.73f,7.95f,z-3.7f,.21f,.34f,4.76f,yellow);
                bar(s*35.73f,7.95f,z-3.7f,.21f,9.24f,.24f,yellow);
                if(j%2==0)bar(0,27.81f,z,7,.47f,4.16f,glass);
            }
        }
        for(float s:{-1.f,1.f}){
            for(int j=0;j<23;j++){
                float y=.51f+j*.97f;
                rect(s*11.26f,y,3.61f,1.87f,.26f,j%3?0xc78959:red,-4);
                if(j<15){
                    rect(s*19.44f,y,.06f,14.26f,.26f,0xc78c59,-4);
                    rect(s*31.44f,y,2.82f,8.69f,.26f,0xc78c59,-4);
                }
            }
            for(int i=0;i<4;i++){
                float x=s*(12.91f+i*4.5f);
                bar(x,4.29f,.37f,.61f,8.59f,.86f,red,-4);
                bar(x,5.81f,.43f,.94f,.36f,1.14f,trim);
            }
            for(int i=0;i<25;i++){
                float x=s*(12.49f+i*.57f);
                bar(x,14.56f,.32f,.33f,.62f,.66f,0xe4b579);
            }
            for(int j=0;j<3;j++){
                float x=s*(15.16f+j*4.5f);
                arch(x,.39f,.37f,2.96f,6.72f,.41f,red,0x382825,.04f,14);
                rect(x,1.53f,.46f,2.48f,3.75f,0x70513f,.15f);
                for(int k=-2;k<=2;k++)rect(x+k*.49f,1.53f,.51f,.074f,3.75f,frame);
                bar(x,1.27f,.52f,3.13f,.41f,1.14f,red);
            }
            bar(s*11.63f,12,3.69f,.62f,24,.49f,yellow,-4);
            bar(s*11.63f,23.44f,3.56f,1.73f,.54f,1.63f,trim);
            m.cyl({s*11.63f,23.69f,3.56f},.63f,.23f,1.11f,8,trim,.13f);
            m.sphere({s*11.63f,24.97f,3.56f},{.29f,.35f,.29f},8,5,ivory,.15f);
            // Two-colour brick diamonds below the stringcourse of each arcade.
            for(int i=0;i<11;i++){
                V p{s*(13.07f+i*1.32f),7.66f,.54f},a{.64f,0,0},b{0,.63f,0};
                m.quad(p-a,p-b,p+a,p+b,red);
                p.z+=.03f;
                m.quad(p-a*.68f,p-b*.68f,p+a*.68f,p+b*.68f,yellow);
                rect(p.x,p.y-.1f,p.z+.03f,.2f,.2f,red);
            }
            roundel(s*10.44f,21.85f,3.82f,.64f,red,frame);
            roundel(s*4.47f,20.76f,3.85f,1.21f,0x873a24,glass);
            for(int j=0;j<19;j++){
                V a=lerp({s*12.24f,22.37f,3.74f},{0,27.37f,3.74f},j/19.f);
                bar(a.x,a.y,a.z,.38f,.59f,.53f,red);
            }
        }
        for(int j=0;j<63;j++){
            auto point=[](float i,float r){return V{cosf(i*PI/63)*r,14.81f+sinf(i*PI/63)*r,3.81f};};
            m.quad(point(j,9.83f),point(j,10.43f),point(j+.84f,10.43f),point(j+.84f,9.83f),j%2?red:0x9a492b,.09f);
        }
        for(int j=0;j<57;j++){
            float t=(j+.5f)*PI/57;
            V p{10.07f*cosf(t),14.81f+10.07f*sinf(t),4.13f};
            V a{.12f*sinf(t),-.12f*cosf(t),0},b{.21f*cosf(t),.21f*sinf(t),0};
            m.quad(p-a-b,p+a-b,p+a+b,p-a+b,0xe0ba80);
        }
        bar(0,27.37f,3.51f,3.55f,1.83f,1.42f,trim);
        for(int j=-1;j<=1;j++)m.cyl({j*1.41f,28.22f,3.51f},.34f,.06f,j?1.11f:1.79f,8,ivory,.18f);
        roundel(0,27.33f,4.27f,.84f,0xb38243,red);
        arch(0,8.64f,3.56f,19.62f,15.98f,.67f,yellow,red,0,38);
        for(int j=-1;j<=1;j++){
            float x=j*5.67f,w=j?4.6f:5.78f,h=j?9.19f:13.55f;
            arch(x,9.74f,3.66f,w,h,.29f,0x823d29,glass,.09f,12);
            for(int k=-2;k<=2;k++)rect(x+k*w*.169f,9.77f,3.78f,.088f,h-.83f,frame);
            for(int k=1;k<(j?6:9);k++)rect(x,9.73f+k*1.39f,3.78f,w,.1f,frame);
            arch(j*8.26f,.17f,3.72f,j?2.72f:7.f,7.57f,.44f,ivory,0x271f20);
        }
        for(float s:{-1.f,1.f}){
            bar(s*4.17f,4.13f,4.18f,.87f,8.26f,1.41f,ivory);
            bar(s*4.17f,8.16f,4.18f,1.34f,.49f,1.73f,trim);
        }
        bar(0,9.04f,4.2f,8.11f,1.93f,1.13f,ivory);
        bar(0,9.04f,4.79f,6.91f,1.23f,.15f,0x6b3228);
        lettering(0,8.59f,4.92f,.38f,"VaSaRCSARNOK",0xffdb97);
        lettering(0,9.12f,4.92f,.35f,"KoZPONTI",0xffdb97);
        for(int j=-6;j<=6;j++){
            rect(j*.47f,.32f,3.83f,.41f,3.72f,0x9f6946,.22f);
            rect(j*.47f,1.52f,3.86f,.41f,.13f,frame);
        }
        // The recessed entrance fanlight follows the iron gate below.
        for(int j=-8;j<=8;j++){
            float u=j*.379f;
            float hh=sqrtf(3.43f*3.43f-u*u);
            rect(u,4.24f,3.91f,.059f,hh,0x796b5c,.16f);
        }
        for(float side:{-1.f,1.f}){
            float x=side*8.26f;
            for(int j=-3;j<=3;j++)rect(x+j*.34f,.26f,3.89f,.059f,5.79f,0x695341,.13f);
            rect(x,3.69f,3.95f,2.67f,.16f,0x90745a);
            for(int j=0;j<14;j++){
                float y=.69f+.51f*j;
                rect(side*4.17f,y,4.902f,.845f,.046f,0xac9168);
                rect(side*4.17f,y+.08f,4.903f,.62f,.38f,0xe7d3ac);
            }
            // Brick and buff stone voussoirs around the tower openings.
            for(float y:{5.45f,11.22f})for(int k=0;k<21;k++){
                auto point=[&](int j,float d){
                    return V{side*31.44f+cosf(j*PI/21)*d,y+sinf(j*PI/21)*d,3.07f};
                };
                m.quad(point(k,1.53f),point(k,1.96f),point(k+1,1.96f),point(k+1,1.53f),
                       k%3?0x9c4026:0xe0ae67);
            }
        }
        for(int j=-10;j<=10;j++)bar(j*.41f,7.91f,4.55f,.22f,.42f,.91f,trim);
        for(int j=-1;j<=1;j++){
            float x=j*5.67f,w=j?4.6f:5.78f;
            for(int k=0;k<6;k++)for(int i=-2;i<=2;i++)
                rect(x+i*w*.169f,9.86f+k*1.39f,3.74f,w*.153f,1.19f,(i+2*k+12)%4?0x4c5660:0x6a6460,.11f);
        }
        // Fit the two arcades and towers to the 60 m frontage, keeping the
        // central gable, clock and entrance arches at their original scale.
        constexpr float gable=12.24f,scale=(30-gable)/(31.44f+8.76f*.5f-gable);
        for(auto i=first;i<m.v.size();i++){
            auto& v=m.v[i];
            if(fabsf(v.p.x)<=gable)continue;
            v.p.x=copysignf(gable+(fabsf(v.p.x)-gable)*scale,v.p.x);
            v.n=norm({v.n.x/scale,v.n.y,v.n.z});
        }
        for(int i=0;i<20;i++){
            float a=PI*i/10,b=PI*(i+1)/10;
            m.tri({0,21.56f,3.88f},{cosf(a)*.82f,21.56f+sinf(a)*.82f,3.88f},
                 {cosf(b)*.82f,21.56f+sinf(b)*.82f,3.88f},ivory,.67f);
        }
        // Tags 26.5 and 27 mark the hour and minute hands. Store each vertex's
        // offset from the axle in centimetres in RG, biased by 128. This lets
        // all three renderers rotate in the dial plane after city placement.
        auto hand=[&](float tag,float z,float width,float reach){
            auto begin=m.v.size();
            m.quad({-width,21.49f,z},{width,21.49f,z},
                   {width,21.56f+reach,z},{-width,21.56f+reach,z},frame,tag);
            for(auto i=begin;i<m.v.size();i++){
                auto& v=m.v[i];
                v.color=(C(128+lroundf(v.p.x*100))<<16)|(C(128+lroundf((v.p.y-21.56f)*100))<<8);
            }
        };
        hand(26.5f,3.93f,.06f,.50f);
        hand(27,3.96f,.04f,.70f);
    }
};
struct Grounds {
    Mesh& m;
    unsigned seed=1387922;
    float random(){seed=1664525*seed+1013904223;return (seed>>8)*(1.f/16777216);}
    void tree(float x,float z){
        float h=5.5f+random()*5.7f;
        // Reserve detailed forks for the promenade and Fővám Square.
        bool front=x>0 ? x<252 || z<1840 : x>-254 && (z>2900 || fabsf(z-2150)<115);
        if(x< -400)distantTree(m,{x,9,z},h,seed);
        else avenueTree(m,{x,9,z},h,seed,front);
    }
    void lamp(float x,float z){
        V p{x,9,z};
        m.box(p+V{0,2.2f,0},{.112f,4.4f,.112f},0x373834);
        m.cyl(p+V{0,4.36f,0},.17f,.33f,.63f,6,amber,2.17f);
        m.cyl(p+V{0,4.99f,0},.41f,0,.31f,6,frame);
    }
    void bench(float x,float z){
        for(float s:{-1.f,1.f})m.box({x,9.25f,z+s*.87f},{.58f,.5f,.16f},frame);
        for(int i=0;i<4;i++){
            m.box({x+.16f*i,9.52f,z},{.14f,.09f,2.36f},0x956039);
            m.box({x-.05f,9.69f+.14f*i,z},{.09f,.12f,2.36f},0x956039);
        }
    }
    void garden(float x,float z,float w,float d,int count){
        m.box({x,9,z},{w,.21f,d},0x748946,-6);
        // Break the lawn edge into overlapping drifts behind the benches.
        if(x>-300 && d>30){
            uint32_t border=seed;
            for(int i=0;i<d-4;i++){
                float t=i-d*.5f+2;
                float wave=sinf(.23f*t);
                if(wave<-.68f)continue;
                V root{x+w*.5f-2.28f-.83f*wave,9.09f,z+t};
                C bloom=z<2650?0xde775d:0xb198d2;
                shrub(m,root,1.18f,1.13f+.32f*wave,++border,wave>.24f?bloom:0);
            }
        }
        for(int i=0;i<count;i++)tree(x+(random()-.5f)*(w-8),z+(random()-.5f)*(d-8));
    }
    void place(){
        m.box({-377,8.94f,2240},{283,.18f,678},0xae9f89,-5);
        m.box({-404,8.94f,3140},{330,.18f,558},0xb4a692,-5);
        for(float s:{-1.f,1.f}){
            garden(-254,2150+s*65,21,95,10);
            garden(-332,2150+s*58,41,34,5);
            for(int j=0;j<5;j++)lamp(-239-6*j,2150+s*14);
            for(int j=0;j<8;j++)lamp(-269,2150+s*(26+j*12));
            garden(-420,2150+s*53,25,72,8);
        }
        for(float s:{-1.f,1.f}){
            for(int i=0;i<6;i++)bench(-242,2150+s*(21+i*12));
            for(float z:{3002.f,3227.f}){
                for(int i=0;i<5;i++)bench(-245,z+s*(16+i*13));
                for(int i=0;i<8;i++){
                    V p{-284.f+1.36f*i,9.07f,z+s*10.2f};
                    for(float k:{-1.f,1.f})m.beam(p+V{0,0,.39f*k},p+V{0,.91f,.39f*k},.065f,slate);
                    m.beam(p+V{0,.91f,-.39f},p+V{0,.91f,.39f},.065f,slate);
                }
            }
        }
        for(int j=0;j<13;j++)garden(-254,2281+j*23,22,20,3);
        for(int j=0;j<5;j++)garden(-254,1915+j*20,19,17,4);
        garden(-487,2164,30,365,31);
        for(float z:{3002.f,3227.f}){
            for(float s:{-1.f,1.f}){
                garden(-269,z+s*51,41,79,13);
                garden(-522,z+s*61,61,83,8);
                for(int j=0;j<6;j++)lamp(-247-10*j,z+8*s);
                for(int j=0;j<6;j++)lamp(-288,z+(17+j*12)*s);
            }
            garden(-445,z,31,63,6);
        }
        // Narrow planted courts. Preserve the northern service wing and
        // the two through paths flanking the south connector.
        garden(-367,3018.57f,6,29,2);
        garden(-371,2985.57f,11,17,2);
        garden(-367,3223.57f,8.5f,31,3);
        garden(-367,3268.57f,8.5f,31,3);
        garden(-470,2873,135,16,12);
        garden(-273,2873,45,16,5);
        for(float z:{3116.f,3358.f})garden(-415,z,266,21,21);
        m.box({353,8.99f,1925},{232,.16f,228},0xc5b395,-5);
        for(int i=0;i<10;i++){
            lamp(247,1834+19*i);
            if(i<4||i>6)tree(243,1830+19*i);
            tree(332,1849+17*i);
            lamp(337,1855+17*i);
        }
        for(int i=0;i<11;i++){
            lamp(255+19*i,1824);
            if(i<6||i>8)tree(262+19*i,1833);
        }
        for(int i=0;i<12;i++){
            V q{346,9,1866.f+i*10};
            m.box(q+V{0,.5f,0},{3,1,4.2f},0x835937);
            for(float s:{-1.f,1.f})for(float k:{-1.f,1.f})
                m.box(q+V{1.32f*s,1.35f,1.94f*k},{.082f,2.7f,.082f},frame);
            for(int k=0;k<7;k++)m.box(q+V{0,2.81f,(k-3)*.77f},{4.84f,.24f,.77f},k%2?ivory:i%2?clay:0x286651);
            for(int k=-2;k<=2;k++){
                m.box(q+V{0,1.03f,k*.71f},{2.68f,.27f,.67f},0xb38050);
                for(int a=-3;a<=3;a++)for(int b=-1;b<=1;b++)
                    m.sphere(q+V{a*.37f,1.23f+.07f*random(),k*.71f+b*.19f},{.15f,.13f,.13f},5,3,
                          (k+i)%3==0?0xcc4432:((k+i)%3==1?0xf1b339:0x73913f),.16f);
            }
            m.box(q+V{0,2.59f,0},{2.4f,.19f,.18f},amber,1.6f);
        }
    }
};
} // namespace campus

inline void buildUniversities(Mesh& m){
    campus::Grounds{m}.place();
    Mesh local;
    campus::Detail d{local};
    auto add=[&](float x,float z,float a){m.append(local,{x,9,z},a);local.v.clear();};
    d.bme();add(-271,2150,PI/2);
    d.science(true);add(-351,3002,PI/2);
    d.science(false);add(-351,3227,PI/2);
    d.corvinus();add(256,1930,-PI/2);
    d.market();add(392,1850,PI);
}
} // namespace scene
