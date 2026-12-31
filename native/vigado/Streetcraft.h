#pragma once
#include "Geometry.h"
#include <initializer_list>
#include <utility>

// Danube promenade. Local +x faces Pest, +z heads downstream. All dimensions in metres.
// Cast iron railings, lamps and seating along the Danube promenade.
namespace scene::streetcraft {
constexpr C iron=0x233941, lip=0x40535a, recess=0x182a30, verdigris=0x304b50;
struct Ring {float y,r; C c=iron; float light=0;};

// The upper point specifies the finish of the band beneath it. Only skin the
// outside of the casting so that stacked mouldings do not add hidden caps.
inline void casting(Mesh& m,V base,int n,std::initializer_list<Ring> profile){
    V last{1,0,0};
    for(int i=1;i<=n;++i){
        float a=i*2*PI/n;
        V next=i==n?V{1,0,0}:V{cosf(a),0,-sinf(a)};
        auto p=profile.begin();
        for(auto q=p+1;q!=profile.end();p=q++){
            V b=base+V{0,p->y,0},t=base+V{0,q->y,0};
            m.quad(b+last*p->r,b+next*p->r,t+next*q->r,t+last*q->r,q->c,q->light);
        }
        last=next;
    }
}
inline void post(Mesh& m,float z){
    V b{0,0,z};
    casting(m,b,10,{
        {.515,.092},{.59,.092},{.598,.085,lip},{.604,.077,recess},{.62,.077},
        {.647,.047,verdigris},{.66,.045},{.672,.062,lip},{.683,.048,recess},
        {.704,.056},{.716,.074},{.767,.074},{.778,.081,lip},{.788,.059},
        {.801,.062,lip},{.811,.049},{.98,.043},{.998,.055,verdigris},
        {1.006,.071,lip},{1.016,.068,recess},{1.067,.068},{1.075,.073,lip},
        {1.088,.054},{1.095,.054,verdigris},{1.11,.022},{1.124,.021,recess},
        {1.135,.044},{1.174,.052,verdigris},{1.205,.041},{1.23,0,lip}});
    for(int i=0;i<8;++i){
        float a=i*PI*.25f;
        V d{cosf(a),0,-sinf(a)};
        m.box(b+d*.046f+V{0,.895f,0},{.011,.172,.012},i%3?iron:verdigris,0,a);
        if(i%4==2)continue;
        for(float y:{.744f,1.045f})
            m.sphere(b+d*.069f+V{0,y,0},{.014,.015,.014},5,3,verdigris);
    }
}
inline void baluster(Mesh& m,float z){
    casting(m,{0,0,z},6,{
        {.628,0},{.644,.018},{.662,.01,lip},{.669,.022},{.693,.022},
        {.714,.042},{.769,.042},{.785,.021,verdigris},{1.002,.021},
        {1.019,.044},{1.075,.044},{1.089,.026,lip},{1.109,.026},
        {1.118,.017},{1.137,.019,verdigris},{1.148,0,lip}});
}
inline void lantern(Mesh& m,float z){
    V b{0,0,z};
    casting(m,b,12,{
        {.516,.177},{.604,.177},{.635,.13,lip},{.65,.151},{.69,.151},
        {.72,.12},{.86,.096},{.9,.134},{.947,.138,verdigris},{.97,.12},
        {1.08,.12},{1.105,.148},{1.132,.147,lip},{1.156,.102},{1.24,.083},
        {1.31,.137},{1.36,.149},{1.408,.131,verdigris},{1.45,.085},
        {1.46,.105},{1.485,.105,lip},{1.502,.074},{1.58,.073},
        {1.59,.083,lip},{1.607,.073},{3.33,.057},{3.361,.091},
        {3.38,.092,lip},{3.39,.064},{3.46,.086},{3.5,.187},
        {3.524,.187,lip},{3.555,.092},{3.62,.054},{3.68,.066},{3.73,.115}});
    for(int j=0;j<12;++j){
        float a=j*PI/6;
        V d{cosf(a),0,-sinf(a)};
        m.sphere(b+d*.129f+V{0,1.347f,0},{.028,.055,.028},6,4,j%3?iron:lip);
        m.beam(b+d*.073f+V{0,1.6f,0},b+d*.056f+V{0,3.343f,0},.012,verdigris);
    }
    // Narrow warm core and cooler upper facets below the pierced crown.
    casting(m,b,6,{{3.709,.148},{3.76,.166},{3.786,.154,lip},
        {3.854,.168,0xb2a693,1.25},{4.22,.256,0xefe2c8,3.75},
        {4.355,.285,0xc7beac,2.25},{4.371,.302},{4.398,.301,lip},
        {4.421,.267},{4.452,.274,verdigris},{4.55,.112},{4.577,.125,lip},
        {4.59,.091},{4.661,.092},{4.68,.104,lip},{4.705,.063},{4.731,0}});
    for(int j=0;j<6;++j){
        V d=yawed({1,0,0},j*PI/3);
        m.beam(b+d*.155f+V{0,3.755f,0},b+d*.294f+V{0,4.402f,0},.032,recess);
        for(auto [r,y]:{std::pair{.279f,4.418f},std::pair{.092f,4.679f}}){
            casting(m,b+d*r+V{0,y,0},5,{{0,.028},{.032,.019},{.067,.035,lip},{.14,0}});
        }
    }
    casting(m,b,8,{{4.711,.03},{4.778,.042,verdigris},{4.84,0}});
}
inline void railing(Mesh& m){
    // Dressed limestone blocks, a recessed joint and a darker splash course.
    constexpr C stone[]={0xb1a48f,0xb8ab97,0xafa28f,0xc0b39e,0xb4a690};
    for(int i=0;i<100;++i){
        float z=-69.3f+i*1.4f;
        m.box({0,.047f,z},{.421,.11,1.4},0x716b61);
        m.box({0,.26f,z},{.391,.34,1.394},stone[i*17%5]);
        m.box({0,.472f,z},{.46,.096,1.396},stone[(i*i+3*i+1)%5]);
    }
    m.box({0,.255,0},{.377,.496,140},0x524f47);
    for(int i=-7;i<7;++i)
        for(float y:{.744f,1.05f})m.rod({0,y,i*10.f},{0,y,i*10.f+10},.03,8,iron);
    // Double drop spindles hang free of the stone. Keep a shorter bay for the bronze.
    for(int sign:{-1,1}){
        float a=.54f;
        post(m,a*sign);
        for(int j=1;j<=35;++j){
            float t=j<5?.54f+j*(9.46f/5):j*2.f;
            for(float u:{.3333f,.6667f})baluster(m,sign*(a+u*(t-a)));
            if(j%10==5 && j<35)lantern(m,t*sign);
            else post(m,sign*(j==35?69.91f:t));
            a=t;
        }
    }
}

// Bent flat bar, extruded across the seat. Share one cross-section at each bend.
inline void strap(Mesh& m,V p,std::initializer_list<V> path,float w=.021f){
    V depth{0,0,.014f},a,b;
    for(auto q=path.begin();q!=path.end();++q){
        V dir=(q+1==path.end()?*q:q[1])-(q==path.begin()?*q:q[-1]);
        V side=norm(cross(depth,dir))*(w*.5f);
        V l=p+*q+side,r=p+*q-side;
        if(q!=path.begin()){
            m.quad(a+depth,l+depth,l-depth,a-depth,0xe4e1d5);
            m.quad(b-depth,r-depth,r+depth,b+depth,0xa8a8a0);
            m.quad(a+depth,b+depth,r+depth,l+depth,0xd8d8d1);
            m.quad(a-depth,l-depth,r-depth,b-depth,0xd2d0c6);
        }
        a=l;b=r;
    }
}
inline void bench(Mesh& m,float z,int index){
    constexpr C paint[]={0x4d3b34,0x59433b,0x574640,0x513c32,0x422f29,0x5f4c40};
    V origin{6,0,z};
    for(int i=0;i<4;++i){
        V p=origin+V{0,0,(i-1.5f)*.64f};
        for(int s:{-1,1}){
            float x=.26f*s;
            strap(m,p,{{x,0},{.97f*x,.17},{.87f*x,.285},{.70f*x,.355},{.53f*x,.403}},.027);
            m.box(p+V{x,.009f,0},{.059,.018,.053},0x98958b);
        }
        m.box(p+V{0,.385f,0},{.30,.029,.047},0xb7b6ab);
        strap(m,p,{{-.23,.264},{-.189,.307},{-.129,.33},{.11,.33},{.176,.303},{.226,.267}});
        strap(m,p,{{-.313,.395},{-.265,.436},{-.135,.41},{.034,.393},{.144,.403},
            {.2,.443},{.244,.525},{.286,.709},{.342,.918}},.029);
        strap(m,p,{{.263,.618},{.235,.653},{.187,.675},{.137,.686},{-.19,.686},
             {-.24,.675},{-.277,.649},{-.299,.604},{-.298,.558},{-.278,.518},
             {-.238,.49},{-.175,.481},{-.124,.506},{-.083,.553},{-.044,.607}},.019);
        strap(m,p,{{.253,.6},{.177,.554},{.076,.523},{-.028,.523},{-.114,.563},{-.194,.634}},.014);
        m.box(p+V{-.041f,.701f,0},{.323,.024,.046},paint[(index+i)%6]);
    }
    for(float x:{-.17f,.103f})
        m.box(origin+V{x,.404f-.02f*(x>0),0},{.032,.03,1.924},0xaba9a0);
    for(int i=0;i<3;++i){
        V center=origin+V{0,0,(i-1)*.64f};
        auto slat=[&](int k,float x,float y,float w,float angle){
            V u{cosf(angle),sinf(angle),0},v{-u.y,u.x,0},t=center+V{x,y,0};
            m.prism(t,u*(.5f*w),v*.017f,{0,0,.312},paint[(i+index+5*k)%6]);
            // Exposed wood at the edges of the painted boards.
            for(float s:{-1.f,1.f}){
                m.prism(t+v*.0174f+u*(s*(w*.5f-.002f)),u*.0016f,v*.0006f,{0,0,.305},0x997b5b);
                if(k==0||k>=6){
                    V pin=t+v*.017f+V{0,0,.279f*s};
                    m.rod(pin,pin+v*.004f,.007,6,0x988e7f);
                }
            }
        };
        slat(0,-.307,.43,.08,.85);
        slat(1,-.24,.46,.078,-.13);
        slat(2,-.151,.447,.078,-.13);
        slat(3,-.063,.435,.078,-.1);
        slat(4,.024,.43,.078,0);
        slat(5,.112,.438,.078,.15);
        slat(6,.265,.725,.066,1.32);
        slat(7,.295,.838,.129,1.32);
    }
}
inline void bin(Mesh& m,float z){
    V b{6,0,z};
    casting(m,b,16,{{0,.193},{.076,.193},{.095,.159,lip},{.18,.19},
        {.676,.208,recess},{.703,.231},{.73,.231,lip},{.742,.212},
        {.742,.183,verdigris},{.574,.177,0x121a1b},{.573,0,0x0e1214}});
    for(int j=0;j<24;++j){
        float a=j*PI/12;
        V d=yawed({1,0,0},a);
        m.prism(b+d*.202f+V{0,.43f,0},d*.009f,V{0,.26f,0}+d*.009f,cross(d,{0,1,0})*.018f,
            j%5?verdigris:iron);
    }
    for(float y:{.19f,.641f})
        casting(m,b,16,{{y,.221},{y+.03f,.221},{y+.034f,.203,lip}});
}
inline void build(Mesh& local){
    railing(local);
    for(int s:{-1,1}){
        for(int j=0;j<5;++j)bench(local,s*(6.f+10*j),j+(s>0));
        for(float z:{13.f,33.f})bin(local,z*s);
    }
}
} // namespace scene::streetcraft
