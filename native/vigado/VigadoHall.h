#pragma once
#include "Geometry.h"

// Pesti Vigadó, Vigadó tér 2. Local +X runs along the front towards the
// Marriott. +Z faces the Danube. Dimensions from way 24038230 and the
// front elevation photographed by PestBuda (DSC_9611, July 2021).
namespace scene::vigadohall {
struct Front {
    Mesh m;
    static constexpr C stone=0xc8b9a4, lime=0xe1d7c8, edge=0xf0e8dc, grey=0xa89a87,
        dark=0x776856, shadow=0x52483e, iron=0x302d2a, oak=0x462824, bronze=0x776048;
    static constexpr float pitch=4.78f, wing=21.77f, half=29.21f, middle=14.40f;
    void slab(float x,float y,float z,float w,float h,float d,C c,float g=0){
        m.box({x,y,z-d/2},{w,h,d},c,g);
    }
    void face(float x,float y,float z,float w,float h,C c,float g=0){
        float a=x-w/2,b=x+w/2,l=y-h/2,t=y+h/2;
        m.quad({a,l,z},{b,l,z},{b,t,z},{a,t,z},c,g);
    }
    void line(V a,V b,float w,C c){
        V d=norm(V{b.y-a.y,a.x-b.x,0})*(w/2);
        m.quad(a+d,b+d,b-d,a-d,c);
    }
    static V polar(V p,float r,float t){return p+V{r*cosf(t),r*sinf(t),0};}
    void ring(V p,float r,float R,C c,int n=12,float angle=2*PI){
        for(int j=0;j<n;++j){
            float a=j*angle/n,b=(j+1)*angle/n;
            m.quad(polar(p,r,a),polar(p,R,a),polar(p,R,b),polar(p,r,b),c);
        }
    }
    void diamond(V p,float r,C c,float w){
        for(int i=0;i<4;i++)line(polar(p,r,i*PI/2),polar(p,r,(i+1)*PI/2),w,c);
    }
    // Voussoirs, soffits and masonry above a true semicircular opening.
    void opening(float x,float bottom,float spring,float r,float top,float z,float deep,bool door){
        V o{x,spring,z},in{0,0,-deep};
        C masonry=door?0xb9a995:stone;
        for(int i=0;i<24;i++){
            float a=i*PI/24,b=(i+1)*PI/24;
            V p=polar(o,r,a),q=polar(o,r,b);
            m.quad(p,{p.x,top,z},{q.x,top,z},q,masonry);
            m.quad(p,q,q+in,p+in,door?0x65584b:0x837463);
            m.tri(o+in,p+in,q+in,door?0x403631:0x6a8796,door?.26f:.4f);
            if(i%3==1)line(polar(o,r+.09f,a)+V{0,0,.013f},polar(o,r+.34f,a)+V{0,0,.013f},.014f,grey);
        }
        for(int side:{-1,1}){
            V p{x+side*r,bottom,z},q=p+V{0,spring-bottom,0};
            m.quad(p,q,q+in,p+in,door?0x796954:0x918372);
            slab(p.x+side*.052f,(bottom+spring)/2,z+.08f,.105f,spring-bottom,.12f,lime);
        }
        for(float depth:{0.f,-.16f,-.32f}){
            V c=o+V{0,0,depth+.006f};
            ring(c,r-.044f,r+.033f,lime,24,PI);
            for(int i=0;i<24;i++){
                V a=polar(c,r-.044f,i*PI/24),b=polar(c,r-.044f,(i+1)*PI/24);
                m.quad(a,b,b-V{0,0,.065f},a-V{0,0,.065f},grey);
            }
        }
        ring(o+V{0,0,.032f},r+.06f,r+.11f,dark,24,PI);
        ring(o+V{0,0,.061f},r+.12f,r+.165f,lime,24,PI);
        ring(o+V{0,0,.018f},r+.35f,r+.38f,grey,24,PI);
        ring(o+in+V{0,0,.02f},r-.15f,r,door?iron:oak,24,PI);
    }
    void glazing(float x,float y,float z,bool end){
        constexpr float r=1.81f;
        float sill=end?11.54f:8.56f;
        opening(x,sill,y,r,20.45f+(end?.84f:0.f),z,.68f,false);
        z-=.68f;
        const float h=y-sill;
        // Lined curtains part around the reflected sky and chandelier.
        face(x,y-h/2,z,2*r,h,0x495968,.36f);
        for(float s:{-1.f,1.f}){
            for(int i=0;i<9;i++){
                auto pt=[&](int j,bool high){
                    return V{x+s*(r-j*(high?.178f:.069f)),high?y:sill,z+.018f};
                };
                C c=i%3==0?0x7893a1:i%3==1?0x90aab4:0x839fae;
                m.quad(pt(i,false),pt(i+1,false),pt(i+1,true),pt(i,true),c,.45f);
            }
            if(!end)for(int k=0;k<4;++k){
                float dx=s*(.14f+.082f*k);
                face(x+dx,y-4.21f+.11f*(k%2),z+.033f,.05f,.096f,0xffde99,2.2f);
            }
        }
        for(int i=-2;i<=2;i++){
            float u=x+i*r*.5f;
            slab(u,y-h/2,z+.123f,.106f,h,.10f,oak);
            face(u,y-h/2,z+.13f,.019f,h,0x825a4a);
            slab(u,y-.22f,z+.155f,.18f,.107f,.14f,bronze);
        }
        for(int i=0;i<= (end?4:6);i++)
            slab(x,y-h*i/(end?4:6),z+.15f,2*r,i%2?.038f:.102f,.105f,oak);
        V p{x,y+.91f,z+.092f};
        ring(p,.34f,.447f,oak,16);
        diamond(p,1.28f,oak,.108f);
        for(int s:{-1,1}){
            face(x+s*.91f,p.y,p.z,.089f,1.84f,oak);
            face(x,p.y+s*.91f,p.z,1.85f,.083f,oak);
        }
        for(int i=0;i<8;i++)line(polar(p,.40f,i*PI/4),polar(p,i%2?.905f:1.27f,i*PI/4),.07f,oak);
        if(!end){
            V head{x,y,z+.78f};
            ring(head,2.10f,2.38f,0xb4a38e,24,PI);
            ring(head,2.34f,2.39f,0x7e7267,24,PI);
            ring(head,2.365f,2.438f,0x596062,24,PI);
        }
    }
    void portal(float x,float z,bool end){
        const float h=end?4.81f:4.26f,r=1.88f,d=end?2.95f:2.24f;
        opening(x,0,h,r,7.74f,z,d,true);
        slab(x,.028f,z,2*r,.12f,d,0x908374);
        z-=d;
        face(x,h/2,z,2*r,h,0x403936,.35f);
        for(int j=-2;j<=2;j++){
            float u=x+.90f*j;
            slab(u,h/2,z+.115f,.115f,h,.12f,iron);
            if(j<2){
                face(u+.45f,1.54f,z+.02f,.821f,2.78f,j%2?0x553b25:0x383436,.68f);
                face(u+.45f,.30f,z+.03f,.78f,.48f,oak);
            }
        }
        for(float y:{.14f,.58f,2.87f,h})slab(x,y,z+.14f,2*r,.14f,.14f,iron);
        for(float side:{-1.f,1.f}){
            slab(x+.17f*side,1.27f,z+.24f,.038f,.67f,.064f,0xcda364);
            for(int j=0;j<3;j++){
                V p{x+side*(.74f*j),h+.18f,z+.084f};
                diamond(p,.50f,iron,.034f);
                if(j<2)diamond(p+V{0,.99f,0},.50f,iron,.034f);
            }
        }
    }
    void pillar(float x,float z,float y,float h,float r,C c){
        auto turn=[&](float base,float height,float a,float b,C col){
            m.cyl({x,y+base,z},r*a,r*b,height,12,col);
        };
        turn(0,.26f,1.38f,1.38f,grey);
        turn(.26f,.17f,1.38f,1.03f,lime);
        turn(.43f,h-1.18f,1.02f,.94f,c);
        turn(h-.8f,.11f,1.04f,1.04f,lime);
        turn(h-.69f,.44f,.95f,1.31f,stone);
        turn(h-.25f,.25f,1.35f,1.35f,lime);
        for(int j=-2;j<=2;j++){
            float a=j*.67f;
            m.cyl({x+sinf(a)*r,h+y-.63f,z+cosf(a)*r},r*.095f,r*.33f,.31f,5,lime);
        }
    }
    // Carved standing figures with drapery, plinth and bent arms.
    void figure(float x,float y,float z,int k){
        V p{x,y,z};float s=k%2?1.f:-1.f;
        auto q=[&](float u,float h,float d){return p+V{u*s,h,d};};
        m.cyl(p,.47f,.42f,.21f,9,grey);
        m.cyl(q(0,.2f,0),.38f,.24f,1.18f,9,lime);
        for(int j=-2;j<=2;j++){
            V a=q(j*.135f,.23f,.33f-.035f*j*j),b=q(j*.084f+.048f,1.37f,.17f-.019f*j*j);
            m.tri(a,a+V{.075f,0,0},b,stone);
            m.tri(a,a-V{.06f,.0f,.075f},b,edge);
        }
        m.cyl(q(0,1.3f,0),.23f,.337f,.61f,8,lime);
        m.cyl(q(0,1.89f,0),.305f,.126f,.18f,8,edge);
        m.sphere(q(.063f,2.2f,.03f),{.186f,.25f,.206f},7,5,stone);
        m.sphere(q(.068f,2.31f,-.044f),{.213f,.178f,.19f},7,4,grey);
        m.rod(q(.065f,2.2f,.165f),q(.089f,2.157f,.26f),.049f,5,lime);
        for(int j:{-1,1}){
            V elbow=q(j*.398f,1.49f,.085f),hand=q(j*(j<0?.11f:.46f),j<0?1.77f:1.23f,.32f);
            m.rod(q(j*.24f,1.84f,0),elbow,.125f,6,stone);
            m.rod(elbow,hand,.086f,6,lime);
            m.sphere(hand,{.092f,.123f,.088f},6,3,edge);
        }
    }
    void panel(float x,float y,float z,float w,float h,bool bust){
        face(x,y,z,w,h,grey);
        for(int s:{-1,1}){
            face(x+s*w*.464f,y,z+.04f,.077f,h,lime);
            face(x,y+s*h*.474f,z+.04f,w,.078f,lime);
        }
        V p{x,y,z+.051f};
        diamond(p,.49f*w,lime,.07f);
        ring(p,.286f*w,.35f*w,edge);
        if(bust){
            m.sphere(p+V{0,.078f,.048f},{.244f,.315f,.215f},8,5,stone);
            m.sphere(p+V{0,-.191f,.018f},{.348f,.122f,.195f},7,4,lime);
            m.sphere(p+V{0,.091f,.244f},{.054f,.079f,.064f},5,3,lime);
        }else ring(p,.085f*w,.19f*w,stone,8);
    }
    void balcony(float x,float z,float w,int n){
        slab(x,7.79f,z-.08f,w,.48f,1.48f,grey);
        slab(x,7.98f,z+.055f,w+.12f,.15f,1.66f,lime);
        slab(x,8.45f,z,w,.81f,.31f,stone);
        slab(x,8.86f,z+.082f,w+.1f,.105f,.42f,edge);
        for(int i=0;i<n;i++){
            float u=x+w*((i+.5f)/n-.5f);
            face(u,8.46f,z+.009f,.69f,.64f,grey);
            diamond({u,8.46f,z+.024f},.31f,lime,.049f);
            ring({u,8.46f,z+.029f},.117f,.186f,lime,8);
        }
    }
    void belt(float x,float w,float y,float z){
        slab(x,y,z+.19f,w,3.19f,.42f,lime);
        slab(x,y+1.49f,z+.36f,w,.173f,.51f,edge);
        slab(x,y+1.66f,z+.41f,w,.15f,.63f,grey);
        slab(x,y-1.49f,z+.32f,w,.18f,.48f,edge);
        int n=int(w/.34f);
        for(int i=0;i<n;i++)
            face(x+w*((i+.5f)/n-.5f),y-1.344f,z+.201f,.167f,.125f,grey);
    }
    void finial(float x,float y,float z,float r){
        V p{x,y,z};
        m.cyl(p,r,.67f*r,r*.92f,6,lime);
        m.cyl(p+V{0,r*.92f,0},r*.69f,0,1.33f*r,6,stone);
        diamond(p+V{0,.86f*r,.68f*r},.59f*r,grey,.067f);
        for(int s:{-1,1})ring(p+V{s*r*.58f,r*.59f,.69f*r},.181f*r,.33f*r,lime,7);
    }
    void center(){
        constexpr float z=-1.35f;
        slab(0,13.45f,z-2.28f,2*middle,27.6f,12,stone);
        for(int j:{-1,1})slab(middle*j,12.16f,z+.17f,.22f,24.5f,2.64f,grey);
        for(int i=-2;i<=2;i++){
            float x=i*pitch;
            portal(x,z,false);
            glazing(x,16.54f,z,false);
        }
        for(int i=0;i<6;i++){
            float x=(i-2.5f)*pitch;
            float w=i==0||i==5?middle-2*pitch-1.88f:pitch-3.76f;
            float u=i==0?-middle+w/2:i==5?middle-w/2:x;
            slab(u,3.73f,z,w,8.02f,2.34f,stone);
            slab(u,14.1f,z-.017f,w+.14f,12.70f,.8f,stone);
            pillar(x,z+.05f,0,5.94f,.427f,stone);
            m.cyl({x,5.94f,z+.05f},.538f,.538f,1.68f,10,lime);
            panel(x,6.73f,z+.604f,.62f,1.1f,false);
            pillar(x,z+.085f,8.51f,7.23f,.43f,stone);
            panel(x,16.6f,z+.23f,.68f,1.32f,false);
            figure(x,8.9f,z+.74f,i);
            m.cyl({x,7.89f,z+.74f},.60f,.59f,1.01f,10,lime);
        }
        balcony(0,z+1.14f,2*middle,30);
        belt(0,2*middle,21.9f,z);
        for(int i=0;i<12;i++)
            panel((i-5.5f)*2.45f,21.90f,z+.203f,1.65f,2.04f,i%3!=0);
        V p{0,21.94f,z+.37f};
        m.sphere(p,{.56f,.83f,.206f},10,6,stone);
        for(int i=-2;i<=2;i++)face(-.2f,p.y+i*.178f,p.z+.21f,.38f,.076f,lime);
        finial(0,22.58f,z+.33f,.31f);
        // Recessed attic with paired lights above the five large arches.
        slab(0,25.34f,z-2.10f,28,3.91f,.39f,0xdbcbb5);
        for(int i=-2;i<=2;i++){
            V a{i*4.41f,23.95f,z-2.072f};
            for(float r:{1.08f,1.24f,1.38f})ring(a,r,r+.09f,grey,14,PI);
            for(int sign:{-1,1})ring(a+V{sign*.41f,.109f,.024f},.28f,.39f,grey);
        }
        slab(0,26.82f,z-1.84f,28,.64f,.49f,lime);
        slab(0,27.22f,z-1.71f,28,.21f,.62f,grey);
        for(int j=-9;j<=9;j++)
            face(j*1.43f,26.8f,z-1.83f,1.13f,.33f,stone);
        for(int j=0;j<6;j++){
            float x=(j-2.5f)*4.45f;
            finial(x,23.57f,z+.1f,.567f);
            finial(x,27.31f,z-2.f,.379f);
        }
    }
    void tower(int s){
        float x=s*wing,w=2*(half-wing);
        slab(x,11.9f,-3.01f,w-.08f,25.9f,9.1f,stone);
        portal(x,0,true);
        glazing(x,17.48f,0,true);
        slab(x,9.63f,0,3.76f,3.82f,3.16f,grey);
        pillar(x,.07f,8.83f,2.59f,.17f,stone);
        for(int j:{-1,1}){
            float a=x+j*.89f;
            face(a,10.06f,.006f,1.18f,2.39f,oak);
            for(int k:{-1,1})face(a+k*.255f,10.10f,.024f,.445f,2.12f,0x526372,.23f);
            float u=x+j*(w/4+.94f);
            slab(u,10.18f,0,w/2-1.88f,22.21f,3.12f,0xb4a58f);
            // Individual limestone courses with staggered joints.
            constexpr C stones[]={0xcabda9,0xc3b5a1,0xcabca8,0xc5b7a4,0xc6b6a2,0xcfc1ac};
            float L=u-w/4+.94f,R=u+w/4-.94f;
            for(int row=0;row<36;row++){
                for(int k=-1;k<5;k++){
                    float a0=L+1.43f*k+(row%2)*.71f;
                    float l=std::max(L,a0),r=std::min(R,a0+1.43f);
                    if(r>l)face((l+r)/2,.30f+row*.59f,.009f,r-l-.014f,.575f,stones[(k+1+row*5+row/4+j*s+6)%6]);
                }
            }
            float u1=x+j*3.06f;
            pillar(u1,.24f,.018f,5.77f,.334f,stone);
            pillar(u1,.20f,10.9f,8.25f,.344f,stone);
            m.cyl({u1,18.96f,.2f},.55f,.56f,6.07f,8,lime);
            m.cyl({u1,24.83f,.2f},.72f,.69f,.31f,8,edge);
            figure(u1,25.11f,.24f,j);
            for(int k=0;k<4;k++)diamond({u1,19.6f+k*1.31f,.784f},.30f,grey,.057f);
            float b=x+6.74f*j;
            m.cyl({b,-.49f,0},.862f,.781f,8.43f,12,stone);
            m.cyl({b,7.86f,0},.825f,.794f,17.61f,14,lime);
            for(float h:{.5f,2.32f,7.65f,8.67f,11.24f,21.f,24.34f,25.38f}){
                m.cyl({b,h,0},.933f,.93f,.16f,14,grey);
                m.cyl({b,h+.16f,0},.93f,.89f,.132f,14,edge);
            }
            for(int k=0;k<10;k++){
                float a=k*PI*.2f;
                V p{b+.79f*cosf(a),25.65f,.79f*sinf(a)};
                m.cyl(p,.287f,.289f,.75f,6,lime);
                m.cyl(p+V{0,.75f,0},.30f,0,.34f,6,stone);
            }
            figure(b,8.94f,.73f,j);
            slab(u1,7.11f,.83f,.86f,.87f,.83f,stone);
            m.cyl({u1,6.11f,.46f},.22f,.554f,1.f,8,grey);
            panel(x+j*4.85f,22.81f,.223f,1.6f,1.99f,true);
        }
        slab(x,11.55f,.26f,4.6f,.27f,.47f,lime);
        for(int i=-5;i<=5;i++)ring({x+.315f*i,11.85f,.227f},.055f,.158f,lime,8);
        balcony(x,1.35f,w,17);
        belt(x,w,22.77f,0);
        panel(x,22.78f,.24f,2.13f,2.11f,true);
        for(int j:{-1,1})diamond({x+j*1.56f,22.78f,.3f},.86f,stone,.132f);
        V left{x-w/2,24.26f,0},right{x+w/2,24.26f,0},tip{x,28.48f,0};
        m.tri(left,right,tip,stone);
        for(V corner:{left,right}){
            for(float dy:{-.47f,-.31f,.022f})
                m.beam(corner+V{0,dy,.104f},tip+V{0,dy,.104f},dy==-.47f?.099f:.241f,dy==-.47f?grey:lime);
            m.quad(corner,tip,tip-V{0,0,11},corner-V{0,0,11},0x676766);
        }
        V eye{x,26.19f,.087f};
        ring(eye,0,.869f,shadow,20);
        ring(eye,.87f,1.11f,lime,20);
        ring(eye+V{0,0,.028f},.657f,.75f,edge,20);
        for(int j:{-1,1})for(float d:{-.28f,.28f})
            line(eye+V{-.496f,d-.496f*j,.043f},eye+V{.496f,d+.496f*j,.043f},.118f,lime);
        slab(x,28.49f,.25f,1.94f,.46f,1.11f,lime);
        finial(x,28.72f,.11f,.942f);
    }
    void shell(){
        // Survey offsets in the façade frame. Extrude the side streets and
        // the narrower east return independently of the carved river face.
        V path[]={{29.21f,0,0},{28.91f,0,-7.52f},{31.01f,0,-7.62f},
            {30.28f,0,-23.82f},{31.11f,0,-23.85f},{30.31f,0,-42.02f},
            {29.79f,0,-42.f},{29.64f,0,-45.37f},{16.32f,0,-45.17f},
            {15.22f,0,-57.41f},{-19.56f,0,-54.97f},{-19.04f,0,-42.76f},
            {-33.8f,0,-41.79f},{-33.22f,0,-25.59f},{-32.09f,0,-25.64f},
            {-31.48f,0,-8.52f},{-29.49f,0,-8.59f},{-29.21f,0,0}};
        V up{0,1,0},roof{0,24.19f,0};
        for(unsigned i=1;i<std::size(path);i++){
            V a=path[i-1],b=path[i],dir=norm(b-a),n=cross(dir,up);
            m.quad(b-up,a-up,a+roof,b+roof,stone);
            m.tri(a+roof,b+roof,{0,24.19f,-21},0x77716c);
            for(float h:{7.97f,20.79f,24.14f})
                m.beam(a+up*h,b+up*h,.34f,lime);
            int count=int(length(b-a)/3.3f);
            for(int j=0;j<count;j++){
                V p=lerp(a,b,(j+.5f)/count)+n*.105f;
                for(float h:{3.83f,11.34f,17.85f}){
                    V c=p+up*h,u=dir*.84f,v=up*1.71f;
                    m.quad(c+u-v,c-u-v,c-u+v,c+u+v,h>10?0x55616a:0x433730,.29f);
                    for(int s:{-1,1}){
                        m.beam(c+u*s-v,c+u*s+v,.18f,lime);
                        m.beam(c-u+v*s,c+u+v*s,.24f,lime);
                    }
                    m.beam(c-v,c+v,.072f,oak);
                    m.beam(c-u,c+u,.082f,oak);
                }
            }
        }
        // Long hipped slate roof over the auditorium, with smaller wings.
        auto hip=[&](float x,float z,float w,float d,float y,float h){
            V a{x-w,y,z},b{x+w,y,z},c{x+w,y,z-d},e{x-w,y,z-d};
            V l{x,y+h,z-w*.74f},r{x,y+h,z-d+w*.74f};
            m.tri(a,b,l,0x787675);m.tri(c,e,r,0x64696c);
            m.quad(b,c,r,l,0x6e7170);m.quad(e,a,l,r,0x6f7170);
            m.beam(l,r,.18f,0x898d8b);
            for(int s:{-1,1})for(int j=1;j<9;j++){
                V p=lerp(l,r,j*.1f);
                m.beam(p,{x+s*w,y,p.z},.089f,0x838682);
            }
        };
        slab(0,25.36f,-4.1f,27.96f,3.52f,37,stone);
        hip(0,-4.05f,14.03f,37.16f,27.11f,4.05f);
        for(int side:{-1,1})hip(side*wing,-7.62f,7.75f,33.96f,24.24f,4.15f);
    }
};
inline void build(Mesh& world){
    Front f;
    f.center();
    f.tower(-1);
    f.tower(1);
    f.shell();
    world.append(f.m,{433.9633f,9.32f,345.3807f},atan2f(-51.28733f,27.98499f));
}
}
