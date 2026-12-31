#pragma once
#include "People.h"

// North terrace, seen from the pedestrian lane looking upstream.
// Keep the full deck within x=[10.8,18.5], z=[-67,-31] in promenade space.
namespace scene::korzocafe {
constexpr C iron=0x23383b,edge=0x405155,brass=0xb5925d,ivory=0xe9e0ce;
constexpr V up{0,1,0};

inline void parasol(Mesh& m,V p,int bay){
    // Chamfered corners and a shallow, slightly sagging fabric skirt.
    const float h=2.47f+.037f*sinf(bay*4.79f);
    constexpr V rim[]={{-2.93f,0,-2.35f},{-2.93f,0,0},{-2.93f,0,2.35f},
        {-2.50f,0,2.72f},{0,0,2.72f},{2.50f,0,2.72f},{2.93f,0,2.35f},
        {2.93f,0,0},{2.93f,0,-2.35f},{2.5f,0,-2.72f},{0,0,-2.72f},{-2.5f,0,-2.72f}};
    const C pine[]={0x165043,0x165047,0x164d44,0x154c45,0x194e44,0x164942};
    V peak=p+up*(h+1.06f);
    m.cyl(p,.35f,.29f,.09f,10,iron);
    m.cyl(p,.053f,.046f,h+1.16f,8,0x69432d);
    m.cyl(peak,.091f,.052f,.13f,8,brass);
    m.cyl(p+up*2.03f,.108f,.087f,.17f,8,iron);
    for(int i=0;i<12;i++){
        V a=rim[i],b=rim[(i+1)%12];
        V outer=p+a+up*h,mid=p+a*.47f+up*(h+.47f);
        m.beam(p+up*2.1f,mid-up*.046f,.031f,0x987349);
        m.beam(mid-up*.046f,outer-up*.059f,.035f,0x6e4930);
        m.beam(peak,mid,.031f,0x2b6356);
        m.beam(mid,outer,.021f,0x2b6356);
        if(i%3==1){
            V bulb=mid-up*.115f;
            m.cyl(bulb,.045f,.061f,.067f,6,iron);
            m.sphere(bulb,{.043f,.054f,.043f},6,3,0xffdfae,1.2f);
        }
        int count=length(b-a)<1?4:16;
        for(int j=0;j<count;j++){
            auto point=[&](int k,float radius){
                float u=k/float(count);
                return p+lerp(a,b,u)*radius+up*(h-(count==4?0.f:.073f*sinf(PI*u))+(radius<1?.47f:0));
            };
            V l=point(j,1),r=point(j+1,1);
            if(j%4==0){
                V u=point(j,.47f),v=point(j+4,.47f),e=point(j+4,1);
                C shade=pine[(bay+i+j/4)%6];
                m.tri(peak,u,v,shade);
                m.quad(u,l,e,v,shade);
                m.tri(peak-up*.014f,v-up*.014f,u-up*.014f,0x183d36);
                m.quad(u-up*.014f,v-up*.014f,e-up*.014f,l-up*.014f,0x194139);
            }
            V c=l-up*(.193f+.031f*fabsf(sinf(PI*j*.25f)));
            V d=r-up*(.193f+.031f*fabsf(sinf(PI*(j+1)*.25f)));
            m.quad(l,c,d,r,0x15453d);
            m.quad(c,d,d-up*.014f,c-up*.014f,0x649484);
        }
    }
}

// Pelargonium leaves are folded along their midrib. Use a different cluster
// direction on each stem so the same flowers don't repeat down the entire rail.
inline void flowers(Mesh& m,V p,V axis,V out,int seed){
    auto at=[&](float u,float y,float v){return p+axis*u+up*y+out*v;};
    for(int j=0;j<4;j++){
        float u=j*.223f-.333f;
        V base=at(u,.171f,0);
        m.sphere(base+up*.061f,{.125f,.082f,.102f},5,3,0x253d26);
        for(int k=0;k<10;k++){
            float a=2.39f*(j*10+k)+seed*1.73f;
            V d=axis*cosf(a)+out*sinf(a),t=cross(up,d)*.064f;
            V tip=base+d*(.146f+.046f*sinf(3*a))+up*(.054f+.141f*cosf(5*a));
            V ridge=lerp(base,tip,.66f)+up*.05f;
            V l=ridge-t-up*.035f,r=ridge+t-up*.035f;
            m.quad(base,l,tip,ridge,k%2?0x436535:0x31562e);
            m.quad(base,ridge,tip,r,k%3?0x274626:0x55733b);
        }
        for(int k=0;k<3;k++){
            float a=seed*4.73f+k*2.094f+j*2.39f;
            V head=base+(axis*cosf(a)+out*sinf(a))*.093f+up*(.173f+.058f*sinf(3.52f*a));
            m.beam(base,head,.009f,0x355327);
            float radius=.061f+.014f*cosf(3*a);
            m.sphere(head,{radius,radius*.81f,radius},5,3,k==2?0x941523:0xb61729);
            for(int t=0;t<5;t++){
                float phi=a+t*2*PI/5;
                V radial=axis*cosf(phi)+out*sinf(phi);
                V petal=head+radial*(radius*.72f)+up*(.026f+.012f*cosf(4.6f*phi));
                V side=cross(radial,up)*.032f;
                V tip=petal+radial*.026f+up*.008f;
                m.quad(tip,petal+side,head+up*.051f,petal-side,t%2?0xe63330:0xcc2029);
                m.tri(petal-side,petal+side,head-up*.041f,t%2?0xba1b26:0x981422);
            }
        }
    }
}
inline void screen(Mesh& m,V a,V b,int count,int seed){
    V step=(b-a)/float(count),axis=norm(step),out=cross(axis,up);
    m.beam(a+up*.14f,b+up*.14f,.029f,iron);
    m.beam(a+up*.802f,b+up*.802f,.044f,edge);
    for(int i=0;i<=count;i++){
        V p=a+step*i;
        if(i%2==0||i==count){
            m.cyl(p,.178f,.104f,.052f,8,iron);
            m.cyl(p+up*.052f,.047f,.025f,.879f,7,iron);
            m.sphere(p+up*.94f,{.049f,.061f,.049f},6,3,edge);
        }else m.beam(p+up*.14f,p+up*.797f,.033f,iron);
        if(i==count)break;
        m.beam(p+up*.14f,p+step+up*.80f,.043f,iron);
        m.beam(p+up*.80f,p+step+up*.14f,.043f,iron);
        V hub=p+step*.5f+up*.47f;
        m.rod(hub-out*.046f,hub+out*.046f,.064f,8,edge);
        if(count>8&&i%2==0)continue;
        V base=p+step*.5f+up*.825f;
        auto tray=[&](float h,float w,float d,float y,C c){
            m.prism(base+up*y,axis*(w/2),up*(h/2),out*(d/2),c);
        };
        tray(.172f,.83f,.235f,.086f,i%3?0x9c5034:0xa75e40);
        tray(.046f,.9f,.284f,.159f,0xb66948);
        tray(.012f,.846f,.254f,.184f,0x41291e);
        for(int side:{-1,1})m.prism(base+axis*(side*.328f)+up*.07f,axis*.016f,up*.105f,out*.147f,iron);
        flowers(m,base,axis,out,seed+i);
    }
}
inline void chair(Mesh& m,V p,float yaw,int id){
    V right=yawed({1,0,0},yaw),front=yawed({0,0,1},yaw);
    auto q=[&](float x,float y,float z){return p+right*x+up*y+front*z;};
    C frame=id%3?0xe6d9bf:0xd9ccae;
    for(float s:{-1.f,1.f}){
        m.beam(q(s*.229f,.012f,.207f),q(s*.191f,.464f,.158f),.034f,frame);
        m.beam(q(s*.227f,.012f,-.227f),q(s*.195f,.454f,-.162f),.037f,frame);
        m.beam(q(s*.195f,.45f,-.162f),q(s*.212f,.921f,-.244f),.041f,frame);
        m.beam(q(s*.193f,.453f,.16f),q(s*.195f,.453f,-.168f),.033f,frame);
    }
    m.box(q(0,.462f,.012f),{.449f,.048f,.429f},frame,0,yaw);
    m.box(q(0,.894f,-.248f),{.461f,.086f,.045f},frame,0,yaw);
    for(int i=-3;i<=3;i++)
        m.beam(q(.041f*i,.478f,-.176f),q(.052f*i,.854f,-.24f),.022f,frame);
    if(id>=0)people::draw(m,p,yaw,id,0,people::Pose::Seat);
}
inline void table(Mesh& m,V p,int id,int first,int second){
    // Linen drapes slightly past the top, cut short over seated knees.
    m.cyl(p,.271f,.21f,.041f,8,iron);
    m.cyl(p,.047f,.042f,.739f,7,iron);
    C cloth=id%4==0?0xecd6bd:id%4==1?0xe3bc9c:0xf2d4ba;
    m.box(p+up*.738f,{1.02f,.051f,.895f},cloth);
    for(int s:{-1,1}){
        for(int j=0;j<10;j++){
            auto hem=[&](int k,bool high){
                float z=.0895f*k-.4475f;
                float y=high?.763f:.554f-.187f*powf(fabsf(z/.4475f),3);
                return p+V{s*(high?.51f:.539f+.022f*sinf(k*2.2f)),y,z};
            };
            m.quad(hem(j,true),hem(j,false),hem(j+1,false),hem(j+1,true),j%3?cloth:people::shade(cloth,.96f));
        }
        for(int k=0;k<8;k++){
            auto hem=[&](int j,bool high){
                float x=.1275f*j-.51f;
                float y=high?.763f:.686f-.319f*powf(fabsf(x/.51f),6);
                return p+V{x,y,s*(high?.4475f:.466f+.012f*cosf(j*3))};
            };
            m.quad(hem(k,true),hem(k,false),hem(k+1,false),hem(k+1,true),cloth);
        }
        float twist=.086f*sinf(id*3.45f+s);
        int guest=s==1?first:second;
        chair(m,p+V{.037f*cosf(id+s),0,s*(guest<0?.688f:.754f)},(s>0?PI:0)+twist,guest);
        V plate=p+V{0,.764f,s*.258f};
        m.cyl(plate,.087f,.125f,.017f,12,ivory);
        m.cyl(plate+up*.017f,.091f,.092f,.003f,10,0xf8f4e8);
        for(int k:{-1,1})m.box(plate+V{k*.154f,.009f,0},{.014f,.012f,.184f},0xb8babe);
        m.box(plate+up*.033f,{.089f,.023f,.141f},id%3?0xead9bb:0x8f413a,0,.17f*s);
        V glass=p+V{.236f*s,.765f,.141f*s};
        m.cyl(glass,.037f,.036f,.007f,7,0xb9c9cc);
        m.cyl(glass,.005f,.005f,.069f,5,0xdadbd1);
        m.cyl(glass+up*.062f,.012f,.042f,.048f,7,id%3?0x7d3432:0xc38c46);
        m.cyl(glass+up*.11f,.042f,.037f,.039f,7,0x99b3b8);
        m.beam(glass+V{-.032f,.103f,0},glass+V{-.037f,.149f,0},.008f,0xfffbea,.53f);
    }
    V light=p+up*.765f;
    m.cyl(light,.041f,.052f,.081f,8,0x976740);
    m.cyl(light+up*.081f,.05f,.048f,.049f,8,0xffde8e,.62f);
    m.sphere(light+up*.14f,{.01f,.027f,.012f},5,3,0xffe1a2,2.14f);
}
inline void build(Mesh& local){
    V a{11.16f,0,-66.62f},b{11.16f,0,-31.38f};
    screen(local,a,b,30,83);
    screen(local,a+V{7.14f,0,0},a,6,26);
    screen(local,b,b+V{7.14f,0,0},6,45);
    constexpr int guests[][2]={{72,18},{-1,-1},{-1,-1},{56,37},
        {-1,-1},{91,-1},{-1,-1},{21,64},
        {-1,-1},{29,-1},{-1,-1},{85,43}};
    for(int i=0;i<6;i++){
        float z=-63.55f+i*5.82f;
        parasol(local,{15.39f,0,z},i);
        for(int j=0;j<2;j++){
            int index=i*2+j;
            float at=z+(j?1.43f:-1.43f);
            table(local,{12.60f,0,at},index,guests[index][0],guests[index][1]);
            table(local,{17.04f,0,at+.055f},index+12,index==11?93:-1,index==6?15:-1);
        }
    }
}
}
