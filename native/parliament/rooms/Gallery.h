#pragma once
#include "Stairs.h"

// Díszfolyosó. Thomas Roessler's 2011 corridor view (Commons 165455589)
// and the close-up Cigar holders inside Parliament (17546499840).
namespace scene::gallery {
using namespace scene::stairs;
constexpr C wine=0x8c1f3a,jasper=0xd98b72,wood=0x59321f,bone=0xe3cb9f;
constexpr float bay=31.6f/8;
struct Corridor : Hall {
    void light(float z){
        V p{0,4.28f,z};
        turn(p,.315f,2.56f,.016f,.016f,0x513928,.25f,7);
        turn(p,-.224f,.828f,.038f,.034f,amber);
        for(float y:{-.197f,-.125f,.364f,.492f,.597f,2.608f}){
            turn(p,y,.044f,.066f,.048f,old);
            turn(p,y+.044f,.025f,.047f,.071f,gleam);
        }
        for(float h:{-.092f,.075f})hoop(p+Y*h,.499f,.027f,36,gold);
        for(int j=0;j<24;j++){
            V d=yawed(X,j*PI/12),a=p+d*.484f;
            V t=cross(Y,d);
            for(float s:{-1.f,1.f}){
                leaf(a-Y*.076f,Y*.151f+t*(s*.061f),t*.013f,d*.019f);
                leaf(a+Y*.079f,-Y*.152f+t*(s*.061f),t*.014f,d*.015f);
            }
            if(j%3==0){
                rule(a-Y*.111f,a+Y*.094f,.022f,gold);
                rule(a-Y*.097f,p-Y*.097f,.023f,old);
            }
        }
        for(int j=0;j<4;j++){
            V d=yawed(X,j*PI/2+.61f),q=p+d*.418f;
            rule(q+Y*.048f,p+Y*.530f,.014f,old);
            turn(q,.043f,.083f,.029f,.062f,gold);
            turn(q,.127f,.023f,.074f,.065f,gleam);
            m.sphere(q+Y*.256f,{.131f,.134f,.131f},12,8,0xfff6e8,3.f);
            turn(q,-.153f,.072f,.066f,.046f,old);
            turn(q,-.236f,.083f,.113f,.055f,0xe2ded3,2.f,12);
            for(int i=0;i<12;i++){
                V a=yawed(X,i*PI/6),b=yawed(X,(i+1)*PI/6);
                m.tri(q+a*.113f-Y*.232f,q+(a+b)*.062f-Y*.261f,q+b*.113f-Y*.232f,bone,2.f);
            }
            m.sphere(q-Y*.266f,{.056f,.088f,.056f},9,6,0xffefd6,3.5f);
        }
        turn(p,-.302f,.103f,.009f,.061f,gold);
    }
    // Ferramenta, lead and jewel inlays on different depth planes.
    void leaded(V p,V axis,float r,float h){
        V n=cross(axis,Y);
        auto at=[&](float a,float y,float d=0.f){return p+axis*a+Y*y+n*d;};
        auto lozenge=[&](V center,float w,float h,C c,float tag){
            m.quad(center+axis*w,center+Y*h,center-axis*w,center-Y*h,c,tag);
        };
        panel(at(0,h/2),axis*r,Y*(h/2),0xeaf6ff,1.5f);
        for(int i=0;i<18;i++){
            auto arc=[&](int k,float R,float depth){return at(R*cosf(k*PI/18),h+R*sinf(k*PI/18),depth);};
            V a=arc(i,r,0),b=arc(i+1,r,0);
            m.tri(at(0,h),a,b,0xe8f0f7,1.5f);
            m.quad(a,b,b+n*.133f,a+n*.133f,0x562e27,.5f);
            m.quad(a+n*.133f,b+n*.133f,arc(i+1,r+.084f,.133f),arc(i,r+.084f,.133f),wood,.5f);
            rule(arc(i,r+.043f,.131f),arc(i+1,r+.043f,.131f),.029f,amber);
        }
        for(int i=-2;i<=2;i++){
            float x=i*r/3;
            rule(at(x,0,.019f),at(x,h+sqrtf(r*r-x*x),.019f),.009f,slate,0);
            for(int j=1;j<8;j++){
                if(j==4)continue;
                V q=at(x,j*h/8,.032f);
                lozenge(q,.035f,.049f,ink,0);
                lozenge(q+n*.003f,.023f,.034f,0xc9e5ef,1.5f);
            }
        }
        for(int j=0;j<=8;j++){
            float y=j*h/8;
            rule(at(-r,y,.03f),at(r,y,.03f),j%4?.009f:.044f,ink,0);
        }
        for(int s:{-1,1}){
            rule(at(s*r,0),at(s*r,h),.062f,oak,.5f);
            panel(at(s*(r-.061f),h/2,.044f),axis*.042f,Y*(h/2),0x486438,1.5f);
            for(int k=0;k<14;k++){
                V v=at(s*(r-.061f),h*(k+.5f)/14,.048f);
                lozenge(v,.041f,.073f,ink,0);
                lozenge(v+n*.005f,.032f,.061f,k%2?0xeeb624:0x8a1624,1.5f);
            }
            rule(at(s*(r-.11f),0,.045f),at(s*(r-.11f),h,.045f),.013f,ink,0);
        }
        for(float y:{.143f,h-.136f}){
            const bool lower=y<h/2;
            panel(at(0,y,.06f),axis*r,Y*.131f,ink);
            for(float s:{-1.f,1.f}){
                panel(at(0,y+s*.089f,.064f),axis*r,Y*.014f,lower?0xefbe35:0xc7c083,1.5f);
                panel(at(0,y+s*.116f,.064f),axis*r,Y*.009f,0xadc8ad,1.5f);
                rule(at(-r,y+.132f*s,.073f),at(r,y+.132f*s,.073f),.02f,slate,0);
            }
            for(int i=-2;i<=2;i++){
                V a=at(i*r*.377f,y,.069f);
                for(float s:{-1.f,1.f}){
                    V v=a+axis*(s*.112f);
                    panel(v,axis*.009f,(Y+axis*s)*.119f,lower?0x419ab3:0x7299ac,1.5f);
                }
                lozenge(a,.105f,.074f,lower?0xf30e26:0x90b3bd,1.5f);
                lozenge(a+n*.004f,.061f,.064f,ink,0);
                lozenge(a+n*.008f,.055f,.054f,lower?0x116a47:0xd4ece6,1.5f);
                lozenge(a+n*.012f,.023f,.024f,ink,0);
                if(lower){
                    lozenge(a+n*.016f,.009f,.011f,0x1c894d,1.5f);
                    for(float s:{-1.f,1.f}){
                        lozenge(a+n*.016f+Y*(s*.031f),.009f,.012f,ink,0);
                        lozenge(a+n*.016f+axis*(s*.031f),.012f,.009f,ink,0);
                    }
                }
            }
        }
    }
    void rests(float z){
        // Two banks of fifteen flutes, with the central flat divider and
        // round number plaques.
        V q{-2.603f,1.073f,z};
        m.box(q,{.389f,.036f,1.868f},0x966132,.25f);
        m.box(q+Y*.034f,{.37f,.057f,.137f},0x8f634b,1.25f);
        m.box(q+Y*.063f,{.37f,.009f,.14f},0xb7a790,1.25f);
        for(float s:{-1.f,1.f}){
            V v=q+Z*(s*.068f)+Y*.063f;
            rule(v-X*.183f,v+X*.184f,.009f,gleam);
        }
        rule(q+X*.192f+Y*.063f-Z*.068f,q+X*.192f+Y*.063f+Z*.068f,.009f,gold);
        rule(q+X*.193f-Z*.933f+Y*.004f,q+X*.193f+Z*.933f+Y*.004f,.008f,gleam);
        for(int j=0;j<30;j++){
            V a=q+Z*((14.5f-j)*.057f+(j<15?.069f:-.069f));
            auto pt=[&](int i){
                float t=PI*i/8;
                return a+Z*(.0285f*cosf(t))+Y*(.068f-.028f*sinf(t));
            };
            for(int i=0;i<8;i++){
                V b=pt(i),c=pt(i+1);
                m.quad(b-X*.179f,c-X*.179f,c+X*.194f,b+X*.194f,i==3||i==4?0xc59454:0xf0cf8f,.25f);
                m.quad(b+X*.194f,c+X*.194f,V{c.x+.194f,a.y+.015f,c.z},V{b.x+.194f,a.y+.015f,b.z},0xbf8c4e,.25f);
            }
            V face=a+X*.197f+Y*.024f;
            for(int i=0;i<10;i++){
                auto edge=[&](int k){return (Z*cosf(k*PI/5)+Y*sinf(k*PI/5))*.017f;};
                V u=edge(i),v=edge(i+1);
                m.quad(face+u,face+v,face+v*.8f+X*.002f,face+u*.8f+X*.002f,gleam,.25f);
                m.tri(face+X*.002f,face+v*.8f+X*.002f,face+u*.8f+X*.002f,0x614930,0);
            }
            constexpr int digits[]={63,6,91,79,102,109,125,7,127,111};
            for(int k=(j<9);k<2;k++){
                int num=k?(j+1)%10:(j+1)/10;
                V p=face+X*.004f-Z*(j<9?0.f:k?.0054f:-.0054f);
                for(int u=0;u<7;u++)if(digits[num]&(1<<u)){
                    constexpr int off[]={0,1,1,0,-1,-1,0},height[]={2,1,-1,-2,-1,1,0};
                    bool h=off[u]==0;
                    panel(p-Z*(off[u]*.0032f)+Y*(height[u]*.0041f),-Z*(h?.0034f:.0009f),Y*(h?.0009f:.0044f),0xffeeb5);
                }
            }
        }
    }
    // Rolled edges on the seat and back. Keep the dark seam between cushions.
    void upholstery(V p,float len,int count,int side){
        V interior=X*float(-side);
        m.box(p+Y*.296f,{.564f,.08f,len},0x874d2e,.5f);
        rule(p+interior*.28f-Z*(len/2)+Y*.329f,p+interior*.28f+Z*(len/2)+Y*.329f,.018f,0x9c673c,.5f);
        float span=len/count;
        for(int i=0;i<=count;i++){
            V a=p+Z*(span*i-len*.5f);
            for(int s:{-1,1}){
                V foot=a+X*(s*.224f);
                turn(foot,0,.185f,.021f,.036f,0x743f27,.5f,7);
                turn(foot,.184f,.074f,.035f,.067f,0x995f3a,.5f,7);
            }
            if(i==count)break;
            V c=a+Z*(span*.5f),w=Z*(span*.5f-.006f);
            struct Point{float x,y;};
            auto pad=[&](std::initializer_list<Point> contour,C color){
                auto pt=[&](Point v){return c+interior*v.x+Y*v.y;};
                V o=pt(*contour.begin()),last=o;
                for(auto it=contour.begin()+1;it!=contour.end();it++){
                    V v=pt(*it);
                    m.quad(last-w,last+w,v+w,v-w,color,1);
                    for(float s:{-1.f,1.f})m.tri(o+w*s,last+w*s,v+w*s,color,1);
                    last=v;
                }
            };
            pad({{-.256f,.333f},{.253f,.333f},{.289f,.363f},{.294f,.421f},{.273f,.467f},
                 {.214f,.487f},{.021f,.496f},{-.254f,.464f},{-.256f,.333f}},i%2?wine:0x842035);
            pad({{-.284f,.392f},{-.119f,.441f},{-.148f,.625f},{-.195f,.848f},
                 {-.226f,.919f},{-.303f,.93f},{-.284f,.392f}},0x67172c);
        }
        V rail=p-interior*.153f+Y*.863f;
        rule(rail-Z*(len*.51f),rail+Z*(len*.51f),.074f,wood,.5f);
        for(int s:{-1,1}){
            V a=rail+interior*.044f+Y*(s*.023f);
            rule(a-Z*(len*.5f),a+Z*(len*.5f),.008f,0xdcab83);
        }
        int n=int(len/.084f);
        for(int j=0;j<n;j++){
            V v=rail+interior*.045f+Z*(((j+.5f)/n-.5f)*len);
            panel(v,(Y+Z)*.012f,(Y-Z)*.012f,0xcf9660,.25f);
        }
    }
    void chair(V p){
        for(float x:{-.215f,.213f})for(float z:{-.198f,.198f}){
            V a=p+X*x+Z*z;
            rule(a,a+Y*(x<0?.941f:.443f),.042f,0x8e5638,.5f);
            if(x<0)turn(a,.926f,.058f,.033f,.023f,amber,.25f,6);
        }
        m.box(p+Y*.387f,{.466f,.057f,.45f},0x8b502c,.5f);
        m.box(p+Y*.449f,{.463f,.08f,.445f},wine,1);
        m.box(p-X*.205f+Y*.777f,{.084f,.306f,.439f},0x711629,1);
    }
    void reveal(float center){
        for(int k:{-1,1})leaded({-2.843f,1.14f,center+k*.719f},-Z,.652f,2.89f);
        for(int k=-1;k<=1;k++){
            V p{-2.721f,1.055f,center+k*1.422f};
            m.box(p+Y*.036f,{.211f,.068f,.218f},old,.25f);
            turn(p,.067f,.019f,.12f,.119f,0xf0cb84,.25f,16);
            turn(p,.086f,.035f,.119f,.087f,0xc08d50,.25f,16);
            turn(p,.121f,.019f,.087f,.106f,gold,.25f,16);
            turn(p,.14f,.024f,.106f,.086f,0xebcc89,.25f,16);
            turn(p,.162f,2.628f,.086f,.079f,0x533038,.75f,14);
            // The dark stone shafts have pale, fine diagonal veins.
            for(int i=0;i<12;i++){
                float y=.277f+i*.209f;
                for(int j=-3;j<3;j++){
                    auto at=[&](float a){
                        float t=a*PI/7;
                        return p+(X*cosf(t)+Z*sinf(t))*(.0877f-y*.0026f)+Y*(y+a*.017f);
                    };
                    V u=at(j),v=at(j+1);
                    m.quad(u,v,v+Y*.006f,u+Y*.006f,0xb78965,.75f);
                }
            }
            turn(p,2.78f,.041f,.082f,.097f,gold);
            turn(p,2.821f,.108f,.096f,.139f,amber);
            for(int i=-2;i<=2;i++){
                V d=yawed(X,PI*i/5);
                leaf(p+d*.094f+Y*2.819f,Y*.114f+d*.041f,cross(d,Y)*.046f,d*.026f);
            }
            m.box(p+Y*2.956f,{.263f,.06f,.278f},gold,.25f);
        }
        for(float s:{-1.f,1.f}){
            V q{-2.677f,2.62f,center+s*1.531f};
            m.box(q,{.452f,3.167f,.142f},0xdbccb4,.75f);
            rule(q+X*.222f-Y*1.554f,q+X*.222f+Y*1.58f,.037f,0xd3ba92,.75f);
        }
        // Set the pair of openings under a single arch with a glazed eye.
        V a{-2.805f,4.092f,center};
        for(int i=0;i<26;i++){
            auto at=[&](int j,float r){float t=j*PI/26;return a+Z*(r*cosf(t))+Y*(r*.995f*sinf(t));};
            V u=at(i,1.465f),v=at(i+1,1.465f);
            m.tri(a-X*.053f,u-X*.053f,v-X*.053f,0x543026,.5f);
            m.quad(u,v,v+X*.303f,u+X*.303f,0xb29273,.75f);
            m.quad(u+X*.303f,v+X*.303f,at(i+1,1.591f)+X*.303f,at(i,1.591f)+X*.303f,0x713f29,.5f);
            rule(at(i,1.524f)+X*.304f,at(i+1,1.524f)+X*.304f,.034f,amber);
        }
        V o=a+Y*.809f+X*.143f;
        for(int i=0;i<24;i++){
            auto at=[&](int j,float r){float t=j*PI/12;return o+Z*(r*cosf(t))+Y*(r*sinf(t));};
            V u=at(i,.419f),v=at(i+1,.419f);
            m.tri(o,u,v,i%2?0x98b7bf:0xf7e8cf,1.5f);
            m.quad(u,v,v+X*.086f,u+X*.086f,wood,.5f);
            rule(u+X*.088f,v+X*.088f,.039f,ochre);
            if(i%2)rule(o+X*.017f,u+X*.017f,.012f,ink,0);
        }
        rosette(o+X*.041f,-Z,Y,.113f,8);
        m.box({-2.655f,.993f,center},{.539f,.127f,3.216f},0xa47244,.5f);
        for(float y:{.944f,1.051f})rule({-2.38f,y,center-1.617f},{-2.38f,y,center+1.617f},.019f,amber);
        rests(center);
        upholstery({-2.361f,0,center},2.543f,3,-1);
    }
    void parquet(){
        // Alternate banks of five-to-one staves. Clip each stave at the
        // margin of the long runner instead of stacking whole floor tiles.
        constexpr C timber[]={0xb08a63,0xc19b74,0xb9906a,0xc7a07a,0xb58e60,0xbc9469,0xb28f70};
        m.box({0,-.112f,0},{6.2f,.222f,32},0x865e43,.5f);
        for(int s:{-1,1}){
            auto stave=[&](int x,int z,int w,int h){
                int a=std::max(0,x),b=std::min(15,x+w),c=std::max(0,z),d=std::min(260,z+h);
                if(a>=b||c>=d)return;
                V p{s*(1.073f+(a+b)*.061f),.001f,(c+d-260)*.061f};
                unsigned hash=(unsigned(x)*73856093u)^(unsigned(z)*19349663u)^(s==1?83492791u:0u);
                panel(p,X*(.061f*(b-a)-.0008f),-Z*(.061f*(d-c)-.0008f),timber[hash%7],.5f);
            };
            for(int z=-4;z<260;z++)for(int x=z%10-10;x<=15;x+=10){
                stave(x,z,5,1);stave(x-1,z,1,5);
            }
        }
        for(int i=0;i<8;i++)m.box({0,.008f,(i-3.5f)*bay},{2.15f,.012f,bay},wine,1);
    }
    // The transverse and longitudinal vaults share their diagonal seams.
    // Each web curves into the adjacent wall instead of ending in a flat strip.
    void vault(float center){
        V p{0,4.33f,center};
        for(int s:{-1,1})for(int k:{-1,1}){
            auto web=[&](float t){return p+V{2.896f*s*sinf(t),2.884f*cosf(t),k*bay*.5f*sinf(t)};};
            for(int j=0;j<14;j++){
                float t=j*PI/28,u=(j+1)*PI/28;
                V a=web(t),b=web(u);
                V wallA{2.904f*s,a.y,a.z},wallB{2.904f*s,b.y,b.z};
                V faceA{a.x,a.y,center+k*bay*.5f},faceB{b.x,b.y,center+k*bay*.5f};
                m.quad(a,b,wallB,wallA,0x75412e);
                m.quad(a,b,faceB,faceA,0x846044);
                auto inside=[&](float x){return V{-.711f*s*sinf(x),-cosf(x),-.699f*k*sinf(x)};};
                V d=inside(t),e=inside(u);
                V tangent=norm(cross(b-a,d));
                m.quad(a+d*.076f-tangent*.056f,b+e*.076f-tangent*.056f,
                       b+e*.076f+tangent*.056f,a+d*.076f+tangent*.056f,0x9c7854,.75f);
                for(float sign:{-1.f,1.f}){
                    V v=tangent*(sign*.056f);
                    m.quad(a+v,b+v,b+v+e*.076f,a+v+d*.076f,0x57362a,.5f);
                    rule(a+v+d*.079f,b+v+e*.079f,.023f,0xd8ae68);
                }
                V w=wallA-X*(s*.108f),q=wallB-X*(s*.108f);
                rule(w,q,.097f,oak,.5f);
                rule(w-X*(s*.056f),q-X*(s*.056f),.022f,amber);
            }
        }
        turn(p,2.722f,.099f,.193f,.269f,old,.25f,16);
        turn(p,2.684f,.051f,.149f,.192f,amber,.25f,16);
        rosette(p+Y*2.681f,X,Z,.169f,9);
    }
    void rib(float z){
        auto arc=[&](int i,float r){float a=i*PI/28;return V{r*cosf(a),4.33f+r*sinf(a),z};};
        for(int i=0;i<28;i++){
            for(float k:{-1.f,1.f}){
                V a=arc(i,2.642f)+Z*(k*.111f),b=arc(i+1,2.642f)+Z*(k*.111f);
                m.quad(a,b,arc(i+1,2.917f)+Z*(k*.111f),arc(i,2.917f)+Z*(k*.111f),0x895636,.5f);
                m.quad(a,b,arc(i+1,2.642f),arc(i,2.642f),0xbe9164,.75f);
                rule(a,b,.036f,0xe2c18a);
                rule(arc(i,2.744f)+Z*(k*.124f),arc(i+1,2.744f)+Z*(k*.124f),.03f,old);
            }
            rosette((arc(i,2.635f)+arc(i+1,2.635f))*.5f,norm(arc(i+1,1)-arc(i,1)),-Z,.064f,5);
        }
        for(int s:{-1,1}){
            V p{2.753f*s,0,z};
            m.box(p+Y*2.033f,{.438f,4.059f,.602f},jasper,.75f);
            for(float y:{.056f,.181f,.242f,3.978f,4.235f,4.298f})
                m.box(p+Y*y,{.526f,.066f,.702f},y<1?amber:gold,.25f);
            m.box(p+Y*4.346f,{.644f,.061f,.806f},0xf6d296,.25f);
            for(float t:{-1.f,1.f}){
                V a=p+Z*(t*.268f)-X*(s*.219f);
                m.box(a+Y*2.119f,{.029f,3.672f,.062f},0xe4a688,.75f);
            }
            turn(p,4.011f,.212f,.298f,.376f,amber,.25f,8);
            for(int i=-4;i<=4;i++){
                V d=yawed(X*s,PI*i/8),x=cross(d,Y),q=p-d*.294f+Y*4.004f;
                leaf(q,Y*.2f-d*.081f,x*.066f,-d*.061f);
                leaf(q+Y*.041f,Y*.139f-d*.09f+x*.067f,x*.031f,-d*.057f);
                if(i%2==0)m.sphere(q+Y*.166f-d*.113f,{.046f,.05f,.046f},6,4,gleam,.25f);
            }
        }
    }
    void door(V p,V x){
        V n=cross(x,Y),spring=p+Y*3.082f;
        panel(p+Y*1.548f,x*1.208f,Y*1.548f,0x301c19,.5f);
        for(int s:{-1,1}){
            V leafCenter=p+x*(s*.51f)+n*.055f;
            panel(leafCenter+Y*1.546f,x*.483f,Y*1.507f,0x4d291d,.5f);
            V glass=leafCenter+Y*1.779f+n*.006f;
            panel(glass,x*.368f,Y*1.107f,0x9b8971,1);
            for(int i=-9;i<10;i++){
                V a=glass+x*(i*.037f)+n*.003f;
                m.quad(a-x*.016f-Y*1.09f,a-x*.016f+Y*1.09f,a+n*.009f+Y*1.09f,a+n*.009f-Y*1.09f,0x847462,1);
            }
            border(glass+n*.021f,x*.372f,Y*1.11f,.048f,wood);
            border(glass+n*.055f,x*.399f,Y*1.142f,.011f,0xb47c43);
            border(leafCenter+Y*.35f+n*.041f,x*.374f,Y*.191f,.044f,wood);
            V handle=p+x*(s*.114f)+Y*1.06f+n*.172f;
            rule(handle-n*.127f,handle,.033f,gold);
            rule(handle,handle+x*(s*.144f),.034f,amber);
            for(float dx:{1.055f,1.218f,1.379f}){
                V q=p+x*(s*dx)+n*.152f;
                turn(q,0,3.081f,.086f,.084f,dx>1.3f?amber:wood,dx>1.3f?.25f:.5f,10);
                for(float y:{.014f,.193f,2.827f,2.996f})turn(q,y,.082f,.124f,.108f,gold);
            }
            for(int i=0;i<16;i++){
                V a=p+x*(s*1.215f)+n*.247f+Y*(.293f+i*.158f);
                leaf(a,Y*.146f+x*(s*.059f),x*.039f,n*.033f);
                leaf(a,Y*.146f-x*(s*.059f),x*.039f,n*.031f);
            }
            auto arc=[&](int j,float r){return spring+x*(s*r*span(j/18.f))+Y*((r+.41f)*rise(j/18.f));};
            for(int j=0;j<18;j++){
                V a=arc(j,1.052f),b=arc(j+1,1.052f);
                m.tri(spring,a,b,0x2f221e,.5f);
                m.quad(a,b,b+n*.236f,a+n*.236f,wood,.5f);
                m.quad(a+n*.236f,b+n*.236f,arc(j+1,1.428f)+n*.236f,arc(j,1.428f)+n*.236f,0x553120,.5f);
                for(float r:{1.05f,1.152f,1.361f,1.422f}){
                    V v=n*.248f;
                    rule(arc(j,r)+v,arc(j+1,r)+v,r>1.35f?.039f:.031f,r>1.35f?gold:old);
                }
                rosette((arc(j,1.26f)+arc(j+1,1.26f))*.5f+n*.245f,x,Y,.095f,6);
            }
        }
        for(float y:{-.051f,.011f,.106f})
            rule(spring-x*1.402f+n*.162f+Y*y,spring+x*1.402f+n*.162f+Y*y,.082f,y>0?wood:amber,.5f);
        for(int j=-4;j<=4;j++){
            V a=spring+x*(j*.205f)+n*.162f;
            float param=acosf(cosf(1.21f)+fabsf(j*.205f)*(1-cosf(1.21f))/1.052f)/1.21f;
            rule(a,a+Y*(1.462f*rise(param)),.044f,wood,.5f);
        }
    }
    void buildRoom(){
        parquet();
        for(int s:{-1,1}){
            for(int i=0;i<8;i++)m.box({s*2.995f,3.66f,(i-3.5f)*bay},{.181f,7.52f,bay},0xc09270,.75f);
            m.box({0,3.66f,s*16.13f},{6.12f,7.54f,.42f},slate);

            rule({s*1.028f,.017f,-15.8f},{s*1.028f,.017f,15.8f},.006f,0xaf4a47,1);
        }
        for(int j=0;j<=8;j++){
            float z=-15.8f+j*bay;rib(z);
            if(j==8)break;
            float center=z+bay/2;
            if(j%2==1)light(center);
            vault(center);
            reveal(center);
            if(j>0)chair({-2.219f,0,z});
            if(j==1||j==4||j==6){
                door({2.808f,0,center},Z);
                m.box({1.942f,.009f,center},{1.76f,.012f,1.69f},wine,1);
            }else{
                V p{2.849f,2.69f,center};
                panel(p,Z*1.55f,Y*1.554f,0xe3cda9,.75f);
                for(float y:{.096f,.212f,.927f,1.07f,4.271f}){
                    V a{2.748f,y,center};
                    rule(a-Z*1.686f,a+Z*1.686f,.138f,y<1?oak:amber,y<1?.5f:.25f);
                }
                m.box({2.825f,.537f,center},{.131f,.642f,3.334f},0xa7554a,.75f);
                border(p-X*.046f,Z*1.47f,Y*1.48f,.066f,amber);
                if(j%2==0)upholstery({2.447f,0,center},2.11f,3,1);
                else{
                    V t{2.32f,0,center};
                    m.box(t+Y*.774f,{.946f,.044f,2.36f},0x945032,.5f);
                    m.box(t+Y*.742f,{.919f,.027f,2.319f},0x754026,.5f);
                    for(int b:{-1,1}){
                        V end=t+Z*(b*.97f);
                        rule(end-X*.409f+Y*.029f,end+X*.409f+Y*.029f,.04f,0xdaba82,1.25f);
                        for(int a:{-1,1}){
                            V foot=end+X*(a*.387f);
                            turn(foot,.029f,.704f,.022f,.026f,0xdaba82,1.25f);
                            turn(foot,.704f,.031f,.041f,.052f,old);
                        }
                    }
                }
            }
        }
        for(int i=-1;i<=1;i++){
            V p{i*1.589f,1.098f,-15.802f};
            leaded(p,X,.719f,3.196f);
            for(int j=0;j<17;j++){
                V a=p+Y*(1.762f+j*.078f)+Z*.127f;
                m.prism(a,X*.694f,Y*.02f+Z*.013f,Z*.013f,0x81523d,.5f);
            }
            for(int k:{-1,1}){
                V a=p+X*(k*.769f)+Z*.138f;
                turn(a,-1.05f,4.289f,.057f,.063f,oak,.5f,8);
                turn(a,3.123f,.15f,.058f,.082f,gold);
            }
        }
        m.box({0,.988f,-15.665f},{5.11f,.13f,.36f},oak,.5f);
        V seat{0,.343f,-15.416f};
        m.box(seat,{3.998f,.082f,.57f},wood,.5f);
        for(int i=-3;i<=3;i++){
            V q=seat+X*(i*.567f);
            m.box(q+Y*.115f,{.554f,.174f,.561f},wine,1);
            m.box(q+Y*.412f-Z*.221f,{.554f,.438f,.109f},0x711729,1);
            for(int s:{-1,1})turn(q+Z*(s*.211f),-.325f,.302f,.024f,.046f,wood,.5f,7);
        }
        // A continuation of the runner across the end landing.
        m.box({0,.0135f,-15.131f},{5.03f,.007f,1.054f},wine,1);
        door({0,0,15.851f},-X);
    }
};
inline void build(Mesh& m){Corridor c{{m}};c.buildRoom();}
}
