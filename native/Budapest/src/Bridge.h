#pragma once
#include "Geometry.h"
#include "BridgeEnds.h"

namespace scene {
// Sidewalk widens out over the cutwater to skirt each stone pylon.
inline float bridgeWalk(float x) {
    return 6.15f + 2.8f * std::clamp((15.f - fabsf(fabsf(x)-101.f))*.1f,0.f,1.f);
}

namespace chainbridge {
constexpr C iron=0x364448, patina=0x59696c, rim=0x929c99, dark=0x202c30;
constexpr C limestone=0xcac0ae, trim=0xe3d5bf, ashlar=0xa59885, recess=0x6b5d4e;
constexpr C bulb=0xffdf9e;
constexpr float lit=.26f;

inline void lantern(Mesh& m,V p) {
    // Joined octagonal castings. Only the exposed faces need triangulation.
    auto ring=[&](float r,int i) {
        float a=(i+.5f)*PI/4;
        return p+V{r*cosf(a),0,r*sinf(a)};
    };
    float radius=.267f;
    auto turn=[&](float h,float r,C c,float g=0) {
        for(int i=0;i<8;++i){
            V rise{0,h,0};
            m.quad(ring(radius,i),ring(radius,i+1),ring(r,i+1)+rise,ring(r,i)+rise,c,g);
        }
        radius=r;
        p.y+=h;
    };
    turn(.11f,.267f,dark);
    turn(.08f,.178f,patina);
    turn(.41f,.134f,iron);
    turn(.08f,.19f,dark);
    turn(.05f,.19f,rim);
    turn(.12f,.098f,iron);
    turn(.81f,.066f,iron);
    turn(.06f,.127f,patina);
    turn(.06f,.102f,dark);
    // Splayed iron supports beneath the glass.
    for(int i=0;i<8;i+=2) {
        V a=ring(.092f,i),b=ring(.25f,i)+V{0,.22f,0};
        V c=ring(.21f,i)+V{0,.34f,0};
        m.beam(a,b,.039f,iron);
        m.beam(b,c,.045f,patina);
    }
    turn(.29f,.072f,dark);
    turn(.065f,.227f,iron);
    turn(.055f,.225f,patina);
    for(int i=0;i<8;++i){
        V a=ring(.211f,i),b=ring(.328f,i)+V{0,.574f,0};
        V u=norm(ring(.1f,i+2)-p)*.017f;
        m.quad(a-u,b-u,b+u,a+u,dark);
    }
    turn(.574f,.314f,0xffe6ad,2.9f);
    turn(.055f,.356f,dark);
    turn(.05f,.344f,patina);
    turn(.12f,.174f,iron);
    turn(.087f,.105f,iron);
    turn(.055f,.119f,rim);
    turn(.055f,.045f,dark);
    turn(.17f,0,iron);
}

inline void lion(Mesh& m,float end,float side) {
    V base{end*193.f,11.8f,side*4.5f};
    auto slab=[&](float y,float x,float z,C c) {
        m.box(base+V{0,y/2,0},{x,y,z},c,.18f);
        base.y+=y;
    };
    slab(.34f,5.1f,1.8f,ashlar);
    slab(.18f,4.94f,1.84f,trim);
    slab(1.94f,4.58f,1.75f,limestone);
    slab(.15f,4.81f,1.82f,ashlar);
    slab(.19f,5.08f,1.87f,trim);
    slab(.14f,4.74f,1.80f,ashlar);
    auto carve=[&](float x,float y,float z,float a,float b,float c,C col=limestone) {
        m.sphere(base+V{x*end,y,z},{a,b,c},8,5,col,.19f);
    };
    carve(-.54f,.61f,0,1.57f,.59f,.64f);
    carve(.58f,.87f,0,.79f,.86f,.74f);
    carve(.9f,1.32f,0,.69f,.9f,.74f,ashlar);
    for(float s:{-1.f,1.f}) {
        carve(-1.32f,.52f,.43f*s,.76f,.45f,.34f);
        carve(-.91f,.19f,.56f*s,.81f,.17f,.23f);
        carve(1.13f,.28f,.48f*s,.92f,.26f,.23f);
        carve(1.87f,.19f,.48f*s,.34f,.19f,.25f,trim);
        for(int i=0;i<4;++i)
            carve(.68f+.15f*i,1.12f+.13f*i,.6f*s,.21f,.66f-.08f*i,.16f,0xbfb19e);
        carve(1.07f,1.97f,.41f*s,.19f,.24f,.16f);
    }
    carve(1.25f,1.59f,0,.58f,.55f,.54f,trim);
    carve(1.65f,1.33f,0,.28f,.18f,.29f,recess);
    for(float s:{-1.f,1.f}) {
        carve(1.7f,1.48f,.15f*s,.23f,.18f,.19f,limestone);

        carve(1.64f,1.86f,.24f*s,.14f,.08f,.19f);
    }
    carve(1.91f,1.59f,0,.1f,.078f,.15f,0x887968);
    // Locks sweep down from the crown and curl away from the cheeks.
    auto point=[&](V p){return base+V{end*p.x,p.y,p.z};};
    auto lock=[&](V a,V b,V c,float r,C col){
        auto section=[&](V p,float w,int j) {
            float t=2*PI*j/5;
            return point(p+V{w*cosf(t),0,w*sinf(t)});
        };
        for(int j=0;j<5;++j) {
            V l=section(b,r,j),q=section(b,r,j+1);
            m.quad(section(a,.54f*r,j),section(a,.54f*r,j+1),q,l,col,.14f);
            m.tri(l,q,point(c),col,.13f);
        }
    };
    for(float s:{-1.f,1.f}){
        for(int j=0;j<9;++j){
            float t=j*.26f-.41f;
            float x=.85f-.74f*sinf(t),z=s*.675f*cosf(t);
            float y=1.58f-.09f*cosf(2*t);
            lock({x+.14f,y+.37f,z*.77f},{x,y-.07f,z},
                 {x-.21f,y-.61f-.14f*(j%2),z*.93f},.18f,j%2?0xc1b6a4:0xb9ae9c);
            lock({x+.08f,y-.11f,z*.9f},{x-.09f,y-.43f,z*.96f},
                 {x-.31f,.52f+.13f*(j%2),z*.75f},.16f,j%2?ashlar:0xc4b8a5);
        }
        for(int j=0;j<6;++j){
            float a=.24f*j;
            float z=.55f*s*sinf(a),y=1.62f+.55f*cosf(a);
            lock({1.33f,y-.12f,z},{1.08f,y+.045f,z*1.18f},
                 {.56f,y-.16f,z*1.25f},.151f,j%2?limestone:0xbeb4a5);
        }
        carve(1.20f,1.992f,.44f*s,.073f,.118f,.093f,0x928675);
        carve(1.55f,1.46f,.336f*s,.204f,.22f,.148f);
        carve(1.716f,1.736f,.228f*s,.096f,.072f,.116f,0x867c6c);
        carve(1.792f,1.727f,.219f*s,.041f,.045f,.053f,recess);
        carve(1.94f,1.59f,.098f*s,.071f,.045f,.044f,recess);
        m.cyl(point({1.822f,1.25f,.195f*s}),.012f,.042f,.133f,6,trim,.15f);
        for(int j=-1;j<=1;++j)
            carve(2.078f,.146f,.49f*s+.141f*j,.194f,.134f,.086f);
    }
    carve(1.674f,1.67f,0,.232f,.212f,.15f);
    carve(1.708f,1.16f,0,.237f,.129f,.26f);
    // Recessed panels and projecting stone mouldings on the plinth.
    for(float s:{-1.f,1.f}){
        V center=base+V{0,-1.46f,s*.885f};
        m.box(center,{4.12f,1.47f,.035f},ashlar,.13f);
        m.box(center+V{0,0,.018f*s},{3.96f,1.32f,.04f},limestone,.16f);
        for(float d:{-1.f,1.f})
            m.box(center+V{0,d*.75f,0},{4.23f,.069f,.084f},trim,.19f);
    }

}

inline void cutwater(Mesh& m,float x) {
    // Rounded masonry ends step back to meet the wider pedestrian landings.
    auto ring=[&](float y,float a,float b,float radius,int i) {
        float t=PI*(i%8)/7.f;
        float s=i<8?1.f:-1.f;
        return V{x+s*a*cosf(t),y,s*(b-radius+radius*sinf(t))};
    };
    float h=-2.f,w=5.85f,l=15.f,r=4.2f;
    int row=0;
    auto course=[&](float top,float a,float b,float radius,C c,bool cap=false) {
        // Split the long flanks into staggered blocks, keeping joints continuous
        // around the curved nose. The low courses catch rust and splash stains.
        constexpr C wet[]={0x93806a,0x9b8874,0x867864,0x957d61,0x8a755f};
        constexpr C dry[]={0xb5a590,0xbda98f,0xaf9b84,0xb2a38e,0xa69680};
        bool blocks=(row>=2 && row<=5) || (row>=9 && row<=13);
        for(int i=0;i<16;++i) {
            int j=(i+1)%16;
            V u=ring(top,a,b,radius,i),v=ring(top,a,b,radius,j);
            V lo=ring(h,w,l,r,i),hi=ring(h,w,l,r,j);
            if(blocks) {
                int count=i%8==7?11:1;
                auto joint=[&](int k){
                    return k==0?0.f:k==count?1.f:(k+(row%2?.22f:-.22f))/count;
                };
                for(int k=0;k<count;++k) {
                    float start=joint(k),end=joint(k+1);
                    V a0=lerp(lo,hi,start),a1=lerp(lo,hi,end);
                    V b0=lerp(u,v,start),b1=lerp(u,v,end);
                    int shade=(row*3+i*3+k*7)%5;
                    C stone=row==2?wet[shade]:dry[shade];
                    if(row<=5 && (i%8==0 || i%8==6))
                        stone=row==2?0x90654a:0xa27b5d;
                    V t0=lerp(b0,a0,.037f),t1=lerp(b1,a1,.037f);
                    m.quad(a0,a1,t1,t0,stone,.07f);
                    m.quad(t0,t1,b1,b0,0x7a6e60,.06f);
                }
            } else m.quad(lo,hi,v,u,c,.07f);
            if(cap) m.tri({x,top,0},u,v,c,.09f);
        }
        ++row;
        h=top; w=a; l=b; r=radius;
    };
    course(.65f,5.61f,14.8f,4.12f,0x756e64);
    course(.89f,5.47f,14.66f,4.f,0x998676);
    for(int i=1;i<=4;++i)
        course(.89f+i*1.f,5.47f-.1f*i,14.66f-.11f*i,4.f,i%2?0xafa08b:0xb9a991);
    course(5.21f,4.87f,13.85f,4.f,0xb4a48f);
    course(5.3f,4.85f,11.61f,2.f,ashlar);
    course(5.79f,4.79f,10.6f,1.f,limestone);
    for(int i=1;i<=5;++i)
        course(5.79f+.86f*i,4.79f-.09f*i,10.6f-.14f*i,1.f,i%2?ashlar:0xb8aa98);
    course(10.33f,4.57f,10.22f,1.f,trim);
    course(10.53f,4.54f,10.19f,1.f,ashlar,true);
    m.box({x,10.91f,0},{8.55f,.8f,19.9f},limestone,.15f);
    // The path steps outside the tower over a fan of iron corbels.
    for(float s:{-1.f,1.f}) {
        m.box({x,10.97f,s*10.08f},{9.93f,.46f,.26f},patina,.09f);
        m.box({x,10.71f,s*10.08f},{9.93f,.092f,.31f},dark,.09f);
        for(int j=-7;j<=7;++j) {
            float a=x+.65f*j;
            m.beam({a,10.33f,s*9.72f},{a,10.78f,s*10.15f},.19f,iron);
            m.box({a,10.87f,s*10.21f},{.21f,.35f,.16f},iron,.08f);
        }
    }
}

inline void crest(Mesh& m,float x,float d) {
    // Crown, heraldic stripes, double cross and the carved foliage on either side.
    auto p=[&](float f,float y,float z){return V{x+d*f,26.28f+y,z*d};};
    auto bar=[&](float f,float y,float z,float h,float w,C c) {
        m.box(p(f,y,z),{.06f,h,w},c,.32f);
    };
    m.box(p(.11f,-.89f,0),{.47f,.16f,1.98f},trim,lit);
    m.box(p(.17f,-.74f,0),{.35f,.15f,1.84f},ashlar,lit);
    m.box(p(.13f,0,0),{.28f,1.28f,1.23f},trim,lit);
    bar(.28f,.01f,0,1.13f,1.1f,recess);
    for(int i=0;i<4;++i) bar(.32f,.49f-i*.285f,-.28f,.125f,.5f,trim);
    bar(.32f,.06f,.28f,.89f,.065f,trim);
    bar(.33f,.31f,.28f,.072f,.29f,trim);
    bar(.33f,.06f,.28f,.072f,.42f,trim);
    m.sphere(p(.15f,.8f,0),{.22f,.34f,.49f},9,4,limestone,.38f);
    bar(.35f,.76f,0,.12f,1.f,trim);
    m.beam(p(.15f,1.08f,.03f),p(.15f,1.34f,-.1f),.062f,trim,lit);
    m.beam(p(.15f,1.16f,-.12f),p(.15f,1.24f,.06f),.058f,trim,lit);
    for(float s:{-1.f,1.f}) {
        for(int i=0;i<5;++i){
            float a=.43f*i;
            V b=p(.12f,-.84f+.185f*i,s*(.92f+.25f*sinf(a)));
            m.beam(b,b+V{0,.13f+.092f*i,d*s*(.56f-.086f*i)},.145f,trim,.23f);
        }
        m.beam(p(.17f,-.71f,.49f*s),p(.17f,-.31f,1.14f*s),.11f,limestone,.23f);
    }
}

inline void tower(Mesh& m,float x) {
    cutwater(m,x);
    constexpr C rock[]={0xd5cdbd,0xbfb6a5,0xccc3b1,0xd5c9b6,0xc9c1b4};
    constexpr float spring=20.95f,R=3.32f;
    auto band=[&](float y,float h,float depth,float width,C color) {
        m.box({x,y,0},{depth,h,width},color,lit);
    };
    for(float s:{-1.f,1.f}) {
        // Separate courses on the legs, dark mortar visible at the joints.
        m.box({x,16.125f,5.57f*s},{6.89f,9.65f,3.95f},ashlar,lit);
        for(int i=0;i<13;++i) {
            float inset=std::max(0,i-6)*.016f;
            float y=11.525f+.725f*i;
            m.box({x,y,(5.6f-inset)*s},{7.25f-2*inset,.71f,3.96f},rock[i%5],lit);
            for(float d:{-1.f,1.f}) {
                float a=x+d*(3.63f-inset);
                float b=4.9f+.81f*(i%3);
                m.box({a,y,s*(b+3.62f-inset)*.5f},{.056f,.703f,b-3.64f+inset},rock[(i+1)%5],lit);
                m.box({a,y,s*(b+7.58f-inset)*.5f},{.056f,.703f,7.55f-inset-b},rock[(i+3)%5],lit);
            }
        }
        m.box({x,12.07f,s*5.68f},{7.7f,1.36f,4.09f},ashlar,lit);
        m.box({x,12.86f,s*5.67f},{7.88f,.22f,4.13f},trim,lit);
        m.box({x,16.05f,s*5.68f},{7.83f,.22f,4.13f},ashlar,lit);
        m.box({x,16.29f,s*5.68f},{8.14f,.27f,4.16f},trim,lit);
        m.box({x,16.5f,s*5.63f},{7.82f,.15f,4.16f},limestone,lit);
        for(int i=0;i<10;++i) {
            float z=3.63f-.063f*std::max(0,i-5),y=11.95f+.947f*i;
            m.box({x,y,s*(z+.46f)},{7.64f,.915f,.92f},rock[(i+2)%5],lit);
            for(float d:{-1.f,1.f})
                m.box({x+d*3.84f,y,s*(z+.46f)},{.13f,.71f,.71f},i%2?trim:limestone,.26f);
        }
    }
    // Barrel vault cut through the full depth. Springing and voussoirs share the radius.
    constexpr int n=17;
    auto arch=[&](float angle,float radius,float depth) {
        return V{x+depth,spring+radius*sinf(angle),radius*cosf(angle)};
    };
    for(int i=0;i<n;++i) {
        float a=i*PI/n,b=(i+1)*PI/n;
        V u=arch(a,R,-3.5f),v=arch(b,R,-3.5f),off{7,0,0};
        m.quad(u,u+off,v+off,v,i%2?ashlar:0xbba990,.16f);
        for(float d:{-1.f,1.f}) {
            V p=arch(a,R,3.5f*d),q=arch(b,R,3.5f*d);
            m.quad(p,q,{q.x,25.48f,q.z},{p.x,25.48f,p.z},limestone,lit);
            float height=i==n/2?1.28f:(i%2?.93f:1.09f);
            float outer=R+height, face=i==n/2?4.12f:3.84f;
            auto block=[&](float t,float r){return arch(t,r,d*face);};
            V c=block(a+.004f,R),e=block(b-.004f,R);
            V f=block(b-.004f,outer),g=block(a+.004f,outer);
            m.quad(c,e,f,g,ashlar,.22f);
            for(auto edge:{std::pair{c,e},std::pair{e,f},std::pair{f,g},std::pair{g,c}}) {
                V k{d*(3.48f-face),0,0};
                m.quad(edge.first,edge.second,edge.second+k,edge.first+k,ashlar,.18f);
            }
            V k{d*.055f,0,0};
            // Tool-cut border and raised, split-face limestone on the arch.
            for(int j=0;j<4;j++)for(int l=0;l<3;l++){
                auto sample=[&](int row,int col){
                    float t=(row+.5f)/5.f,s=(col+.5f)/4.f;
                    return block(std::lerp(a+.02f,b-.02f,t),R+.13f+(height-.26f)*s)+k;
                };
                V a0=sample(j,l),a1=sample(j+1,l),a2=sample(j+1,l+1),a3=sample(j,l+1);
                V relief=(a0+a1+a2+a3)*.25f+V{d*(.038f+.011f*((i*13+j*3+l)%5)),0,0};
                m.tri(a0,a1,relief,ashlar,.16f);
                m.tri(a1,a2,relief,rock[(i+j)%5],.22f);
                m.tri(a2,a3,relief,rock[(j+l)%5],.21f);
                m.tri(a3,a0,relief,rock[(l+i)%5],.20f);
            }
            m.quad(block(a+.02f,R+.12f)+k,block(b-.02f,R+.12f)+k,
                   block(b-.02f,outer-.12f)+k,block(a+.02f,outer-.12f)+k,rock[(i+2)%5],.29f);
        }
    }
    for(float s:{-1.f,1.f}) {
        m.box({x,23.21f,s*5.38f},{7.f,4.54f,4.12f},limestone,lit);
        for(int i=0;i<6;++i)
            m.box({x,21.33f+.75f*i,5.395f*s},{7.05f,.736f,4.11f},rock[i%5],lit);
        // Stagger the ashlar joints around the river-facing return walls.
        for(int i=0;i<21;++i){
            float y=i<13?11.525f+.725f*i:21.33f+.75f*(i-13);
            if(y<13 || (y>15.9f && y<16.6f)) continue;
            float edge=i<13?7.58f-.016f*std::max(0,i-6):7.45f;
            float w=i<13?3.625f-.016f*std::max(0,i-6):3.51f;
            for(int j=0;j<4;++j){
                float joint=i%2?.32f:-.32f;
                float a=j==0?-w:(j-2)*w*.5f+joint;
                float b=j==3?w:(j-1)*w*.5f+joint;
                m.box({x+(a+b)*.5f,y,s*edge},{b-a-.026f,i<13?.697f:.718f,.085f},
                      rock[(3*i+j)%5],.17f);
            }
        }
        // Carved tablet with a recessed border below the entablature.
        auto tablet=[&](float offset,float width,float h,C c) {
            m.box({x,26.64f,s*offset},{width,h,.09f},c,.18f);
        };
        tablet(7.48f,5.83f,1.71f,ashlar);
        tablet(7.55f,5.68f,1.56f,trim);
        tablet(7.61f,5.45f,1.35f,0xbdb4a4);
        for(int j=-3;j<=3;++j)
            m.box({x+j*.946f,25.61f,s*7.58f},{.84f,.14f,.38f},limestone,.18f);
    }
    for(int i=0;i<4;++i)
        band(25.78f+.63f*i,.64f,7.02f,14.87f,rock[i]);
    band(28.02f,.21f,7.45f,15.24f,ashlar);
    band(28.22f,.2f,7.76f,15.54f,trim);
    band(28.87f,1.14f,7.47f,15.24f,ashlar);
    for(float d:{-1.f,1.f}) {
        // Lion mask at the keystone below the crowned shield.
        auto relief=[&](float f,float y,float z,V size,C col) {
            m.sphere({x+d*f,y,z},size,7,4,col,.19f);
        };
        relief(4.21f,24.95f,0,{.233f,.39f,.365f},ashlar);
        relief(4.375f,24.98f,0,{.199f,.286f,.285f},limestone);
        for(float side:{-1.f,1.f}) {
            relief(4.534f,25.03f,.129f*side,{.052f,.041f,.052f},recess);
            relief(4.523f,25.12f,.142f*side,{.079f,.051f,.129f},trim);
            relief(4.55f,24.892f,.073f*side,{.099f,.091f,.089f},trim);
            for(int j=0;j<4;++j){
                float t=.54f*j;
                relief(4.312f,24.94f+.335f*cosf(t),side*.332f*sinf(t+.25f),
                       {.106f,.144f,.093f},j%2?trim:limestone);
            }
        }
        relief(4.627f,24.972f,0,{.069f,.055f,.072f},ashlar);
        relief(4.501f,24.76f,0,{.088f,.076f,.14f},limestone);
        crest(m,x+3.57f*d,d);
        for(float s:{-1.f,1.f}) {
            // Recessed saddle pockets with continuous steel into both chain rows.
            m.box({x+3.54f*d,26.66f,s*4.45f},{.11f,2.05f,1.08f},dark,.08f);
            for(float y:{27.04f,26.18f})
                m.box({x+3.79f*d,y,s*4.45f},{.66f,.384f,.715f},iron,.08f);
            for(float k:{-1.f,1.f}) {
                m.box({x+3.61f*d,26.66f,s*4.45f+.636f*k},{.22f,2.16f,.188f},trim,.18f);
                m.box({x+3.64f*d,26.66f+1.075f*k,s*4.45f},{.28f,.124f,1.58f},ashlar,.18f);
            }
            m.box({x+3.68f*d,14.49f,s*5.8f},{.18f,1.97f,1.55f},recess,.09f);
            m.box({x+3.79f*d,14.49f,s*5.8f},{.06f,1.86f,1.45f},0x455351,.13f);
            for(int i=0;i<7;++i)
                m.box({x+3.83f*d,14.94f-i*.15f,s*5.8f},{.022f,.032f,i==0?.55f:1.06f},0xc6b18b,.26f);
        }
        // Fluted pilasters alternate with rosettes under the dentil cornice.
        for(int k=0;k<2;++k) {
            int count=k?4:9;
            V dir=k?V{0,0,d}:V{d,0,0};
            V across=k?V{1,0,0}:V{0,0,1};
            V origin=V{x,28.87f,0}+dir*(k?7.7f:3.82f);
            auto size=[=](float a,float b,float c){return k?V{c,b,a}:V{a,b,c};};
            for(int i=0;i<=count;++i) {
                V p=origin+across*((i-count*.5f)*1.63f);
                m.box(p,size(.35f,1.04f,.31f),limestone,lit);
                m.box(p+V{0,.38f,0},size(.47f,.25f,.47f),trim,lit);
                m.box(p-V{0,.44f,0},size(.41f,.15f,.4f),trim,lit);
                if(i==count) continue;
                V f=p+across*.815f;
                m.box(f,size(.22f,.87f,1.21f),0xb6a590,lit);
                for(int j=0;j<8;++j) {
                    float a=PI*j/4;
                    V u=f+dir*.18f,v=u+across*(.265f*cosf(a))+V{0,.265f*sinf(a),0};
                    V w=across*(.049f*sinf(a))-V{0,.049f*cosf(a),0};
                    m.quad(u-w,u+w,v+w,v-w,iron,.15f);
                }
                // Dark iron flowers set into the stone frieze.
                for(int j=0;j<12;++j) {
                    auto border=[&](int index,float r){
                        float a=PI*index/6;
                        return f+dir*.145f+across*(r*cosf(a))+V{0,r*sinf(a),0};
                    };
                    m.quad(border(j,.31f),border(j+1,.31f),border(j+1,.245f),border(j,.245f),dark,.1f);
                    m.tri(f+dir*.145f,border(j,.245f),border(j+1,.245f),patina,.13f);
                }
                m.sphere(f+dir*.21f,size(.085f,.102f,.102f),6,3,iron,.19f);
            }
            for(int i=-2*count;i<=2*count;++i)
                m.box(origin+dir*.36f+across*(i*.415f)+V{0,.92f,0},size(.36f,.34f,.2f),trim,.34f);
        }
    }
    band(29.51f,.2f,8.32f,16.13f,limestone);
    band(29.72f,.24f,8.54f,16.3f,recess);
    band(29.98f,.3f,8.97f,16.77f,trim);
    band(30.21f,.18f,9.26f,17.f,ashlar);
    band(30.44f,.31f,9.57f,17.38f,limestone);
    band(30.68f,.19f,9.98f,17.75f,trim);
    band(31.58f,1.65f,7.43f,15.f,limestone);
    band(31.6f,1.54f,7.85f,11.91f,trim);
    band(32.42f,.22f,7.96f,15.48f,ashlar);
    band(32.66f,.28f,8.4f,15.91f,trim);
    band(32.83f,.11f,8.44f,15.94f,0x7d7564);
    for(float s:{-1.f,1.f}) for(int i=-5;i<=5;++i)
        m.box({x+s*4.55f,30.85f,1.64f*i},{.17f,.14f,.16f},bulb,2.f);
    m.rod({x,24.3f,0},{x,20.56f,0},.03f,5,dark);
    for(float s:{-1.f,1.f})
        m.rod({x,21.31f,0},{x,19.98f,.29f*s},.018f,5,dark);
    lantern(m,{x,17.26f,0});
}

// Four faces are enough for a lamp this small. The low glow keeps it out of
// the street lamp map, so the deck is not lit twice.
inline void glowlamp(Mesh& m,V p,float r,float side){
    const V tip=p+V{0,0,r*side},u{r,0,0},v{0,r,0};
    const V rim[]={p-u-v,p+u-v,p+u+v,p-u+v};
    for(int k=0;k<4;k++)m.tri(rim[k],rim[(k+1)%4],tip,bulb,1.96f);
}
inline void chains(Mesh& m,float s) {
    float z=s*4.45f;
    auto segment=[&](float start,float end,int count,bool middle) {
        auto profile=[=](float i) {
            float u=i/count;
            float x=start+(end-start)*u;
            float y=middle?14.9f+12.14f*(x*x)/(97.f*97.f):27.04f-u*(21.7f-6.64f*u);
            return V{x,y,z};
        };
        // Paired chains have staggered pin locations. The shorter last eye
        // bars on the bottom row terminate inside each saddle.
        for(int row=0;row<2;++row) {
            V drop{0,row*.86f,0};
            V a=profile(0)-drop;
            for(int i=1;i<=count+row;++i) {
                V b=profile(std::min(float(count),i-row*.5f))-drop;
                V h=norm(V{a.y-b.y,b.x-a.x,0});
                if(h.y<0)h=-h;
                V half=(b-a)*.5f;
                m.prism(a+half,half,h*.191f,{0,0,.358f},i%2?patina:0x526265,.09f);
                // The upper and lower faces expose a stack of narrow eye
                // bars. A deep joint separates each bright rolled edge.
                for(int j=-3;j<=3;j++){
                    V l=h*.202f+V{0,0,.098f*j},w{0,0,.032f};
                    m.quad(a+l-w,b+l-w,b+l+w,a+l+w,rim,.08f);
                    m.quad(a+l+w,b+l+w,b+l+w*2,a+l+w*2,dark,.03f);
                }
                m.rod(b-V{0,0,.415f},b+V{0,0,.415f},.288f,8,iron,.08f);
                for(float d:{-1.f,1.f}) {
                    V pin=b+V{0,0,d*.446f},u{.116f,0,0},v{0,.116f,0};
                    // Recessed nut under a six-sided cap, with one bright bevel.
                    for(int j=0;j<6;j++){
                        auto edge=[&](int k){return u*cosf(k*PI/3)+v*sinf(k*PI/3);};
                        m.tri(pin+edge(j),pin+edge(j+1),pin+V{0,0,d*.041f},j<3?rim:patina,.09f);
                    }
                    if(b.y>13.68f)
                        m.beam({b.x,12.94f,b.z+d*.41f},b+V{0,0,d*.41f},.067f,patina,.08f);
                }
                if(!row) {
                    m.beam(a+V{0,.91f,.33f*s},b+V{0,.91f,.33f*s},.032f,rim);
                    m.beam(b+V{0,0,.33f*s},b+V{0,.93f,.33f*s},.039f,iron);
                    m.box(b+V{0,.36f,.33f*s},{.17f,.19f,.17f},bulb,3.2f);
                    m.box(a+half+V{0,.242f,0},{.124f,.137f,.126f},bulb,2.8f);
                    // Close the gaps so the chain reads as one line of light.
                    for(float u:{.25f,.75f})glowlamp(m,lerp(a,b,u)+V{0,.27f,.33f*s},.085f,s);
                }
                a=b;
            }
        }
    };
    segment(-97,97,54,true);
    for(float d:{-1.f,1.f}) segment(d*105,d*187,23,false);
}

inline void sidewalk(Mesh& m,float s) {
    // Piecewise straight sections keep kerb, pedestrian rail and deck aligned at bends.
    constexpr float corners[]={-199,-116,-106,-96,-86,86,96,106,116,199};
    for(int i=0;i<9;++i) {
        float a=corners[i],b=corners[i+1];
        auto p=[=](float x,float y,float off) {return V{x,y,s*(bridgeWalk(x)+off)};};
        auto strip=[&](float y,float left,float right,float h,C col,float g=0){
            V c=p(a,y,left),d=p(b,y,left),w{0,0,(right-left)*s},v{0,h,0};
            m.quad(c,c+w,d+w,d,col,g);
            m.quad(c+v,c+w+v,d+w+v,d+v,col,g);
            m.quad(c+w,d+w,d+w+v,c+w+v,col,g);
            m.quad(c,d,d+v,c+v,col,g);
        };
        strip(11.21f,-1.21f,1.23f,.49f,iron);
        strip(11.7f,-1.22f,1.17f,.1f,0xa89987);
        strip(11.37f,1.22f,1.28f,.12f,patina);
        strip(11.79f,1.f,1.21f,.16f,dark);
        strip(12.82f,1.05f,1.17f,.095f,patina);
        strip(12.96f,1.01f,1.2f,.076f,iron);
        strip(11.79f,-1.21f,-1.04f,.14f,iron);
        strip(12.82f,-1.2f,-1.09f,.094f,iron);
        // One small lamp every metre, facing the river.
        for(int j=0,n=int(lroundf(b-a));j<n;j++)glowlamp(m,p(a+(j+.5f)*(b-a)/n,11.64f,1.285f),.075f,s);
        int count=int(ceilf((b-a)/1.8f));
        for(int j=0;j<count;++j) {
            float x=a+j*(b-a)/count+(i==0&&j==0?.08f:0.f),q=a+(j+1)*(b-a)/count;
            for(float k:{-1.15f,1.11f}) m.box(p(x,12.36f,k),{.095f,1.15f,.09f},iron);
            for(float d:{0.f,1.f}) {
                float y=11.92f+d*.94f;
                V f=p(x,y,1.11f),t=p(q,24.78f-y,1.11f);
                V k{0,.066f,0};
                m.quad(f,t,t+k,f+k,patina);
            }
            // Roundels in the outer railing, aligned to each angled section.
            auto circle=[&](int l,float radius) {
                float t=l*PI/5;
                return p(.5f*(x+q)+radius*cosf(t),12.418f+radius*sinf(t),1.137f);
            };
            for(int l=0;l<10;++l)
                m.quad(circle(l,.224f),circle(l+1,.224f),circle(l+1,.177f),circle(l,.177f),iron);
            m.box(p(x,12.91f,1.11f),{.135f,.117f,.158f},patina);
            if(fabsf(fabsf(x)-101.f)>5 && fabsf(x)<198.9f) {
                m.beam({x,9.98f,s*4.49f},p(x,11.22f,.98f),.17f,iron);
                m.box(p(x,11.48f,1.26f),{.116f,.45f,.08f},rim);
            }
        }
    }
    for(float d:{-1.f,1.f}) {
        m.box({d*101,11.31f,s*6.28f},{29,.74f,2.72f},iron);
        lion(m,d,s);
    }
}

inline void truss(Mesh& m,float s) {
    float z=s*4.45f;
    auto span=[&](float a,float b,int count) {
        auto chord=[&](float y,float h,float w,C c) {
            m.box({(a+b)*.5f,y,z},{b-a,h,w},c,.07f);
        };
        chord(10.24f,.62f,.53f,iron);
        chord(10.02f,.12f,.68f,patina);
        chord(11.68f,.4f,.82f,iron);
        chord(12.99f,.32f,.62f,iron);
        chord(13.16f,.09f,.85f,patina);
        chord(12.81f,.07f,.72f,rim);
        for(int i=0;i<count;++i) {
            float x=a+(b-a)*i/count,q=a+(b-a)*(i+1)/count;
            m.box({x,11.7f,z},{.18f,2.81f,.52f},patina);
            m.box({x,12.57f,z},{.39f,.52f,.58f},iron);
            for(float d:{-1.f,1.f}) {
                float k=z+.22f*d;
                m.beam({x,11.77f,k},{q,12.89f,k},.14f,patina);
                m.beam({x,12.92f,k+.09f*d},{q,11.82f,k+.09f*d},.119f,iron);
                for(int j=0;j<3;++j) {
                    V p{x,12.4f+.16f*j,z+.307f*d},u{.035f,0,0},v{0,.035f,0};
                    m.quad(p-u,p+v,p+u,p-v,rim);
                }
            }
        }
    };
    span(-97,97,106);
    span(-187,-105,46);
    span(105,187,46);
    for(int i=-11;i<=11;++i) {
        float x=i*16.72f;
        if(abs(i)==6) continue;
        // Lamps sit inboard of the chain and clear the pedestrian corridor.
        lantern(m,{x,13.18f,3.89f*s});
        m.box({x,13.095f,4.03f*s},{.69f,.19f,.91f},iron);
    }
}
} // namespace chainbridge

inline void buildBridge(Mesh& m) {
    using namespace chainbridge;
    m.box({0,11.15f,0},{398,.74f,9.94f},dark);
    m.box({0,11.54f,0},{398,.12f,7.49f},0x55565a);
    for(int i=-52;i<=52;++i)
        m.box({3.6f*i,10.53f,0},{.34f,.72f,10.f},iron);
    for(int j=-19;j<=19;++j)
        m.box({10.f*j,11.608f,0},{5.3f,.016f,.139f},0xe5e0c9);
    for(float s:{-1.f,1.f}) {
        m.box({0,11.61f,s*3.418f},{398,.02f,.11f},0xc8c6bd);
        m.box({0,11.62f,s*4.065f},{398,.36f,.93f},0x9d998e);
        // The lower quay road runs through the stone end on both banks.
        constexpr bridgeends::Stone stone{ashlar,limestone,0x776c5d,0x83796b,trim,.08f};
        const float bank=s<0?-199.f:187.f,river=s<0?-182.4f:199.f;
        const bridgeends::Opening road=s<0?bridgeends::Opening{-193.6f,-185.2f,4.79f,6.7f,9.85f}:
                                           bridgeends::Opening{189.8f,198.2f,4.79f,6.7f,9.85f};
        bridgeends::block(m,bank,river,7.62f,-1.16f,11.18f,{road},stone);
        for(float d:{-1.f,1.f})bridgeends::parapet(m,s<0?-198.9f:187.f,s<0?-187.f:198.9f,11.18f,7.74f*d,stone);
        tower(m,101.f*s);
        chains(m,s);
        truss(m,s);
        sidewalk(m,s);
    }
}
} // namespace scene
