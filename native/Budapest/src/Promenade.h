#pragma once
#include "Traffic.h"
#include "Geo.h"
#include "Streets.h"
#include "People.h"
#include "Cars.h"

namespace scene {
namespace riverwalk {
constexpr C iron=0x324044, wood=0x975934, bronze=0x55473a;
inline void bench(Mesh& m,V p,float side){
    for(float k:{-1.f,1.f}){
        V t=p+V{0,0,.85f*k};
        m.box(t+V{0,.25f,0},{.4f,.5f,.087f},iron);
        m.beam(t+V{side*.2f,.1f,0},t+V{side*.41f,1.02f,0},.074f,iron);
    }
    for(int i=-1;i<=1;i++){
        m.box(p+V{i*.181f,.49f,0},{.165f,.076f,2.25f},wood);
        m.box(p+V{side*(.336f+.03f*i),.837f+.146f*i,0},{.06f,.128f,2.25f},wood);
    }
}
inline void rail(Mesh& m,float side,float z){
    V p{191*side,4.86f,z};
    // Open the rail where a ship's bridge lands. It comes ashore at a slant, so the
    // opening runs further downstream. Mesh z is city z / .862 (see geo::walk).
    float from=z-5.76f,to=z+5.76f,lo=to,hi=to;
    bool open=false;
    for(auto& b:berths)if(b.side==int(side)){
        float mouth=landingZ(b),s=(mouth-.75f)/.862f,t=(mouth+2.35f)/.862f;
        if(s<to&&t>from){lo=s;hi=t;open=true;}
    }
    for(float h:{.34f,.94f}){
        auto bar=[&](float s,float t){if(t-s>.05f)m.box(p+V{0,h,(s+t)*.5f-z},{.068f,.068f,t-s},iron);};
        bar(from,std::min(lo,to));bar(std::max(hi,from),to);
    }
    auto post=[&](float s){m.box(p+V{0,.49f,s-z},{.079f,1.03f,.079f},iron);};
    for(int j=-4;j<=4;j++){
        float s=z+j*1.44f;
        if(!open||s<lo-.2f||s>hi+.2f)post(s);
    }
    if(open&&lo>from)post(lo);
    if(open&&hi<to)post(hi);
}
inline void couple(Mesh& m,V p,float side,int id){
    for(int i=0;i<2;i++)
        people::draw(m,p+V{0,0,i*.68f},-side*PI*.5f+(i?-.18f:.18f),id+i,0,people::Pose::Rest);
}
inline void princessRail(Mesh& m,V p){
    constexpr C green=0x37534f,edge=0x61796b;
    // Jointed coping, recessed course and the returned low rail below the seat.
    for(int i=-5;i<=5;i++){
        V a=p+V{0,-.96f,i*1.06f};
        m.box(a+V{0,.115f,0},{.53f,.23f,1.053f},i%2?0xb6a58c:0xc3b59f);
        m.box(a+V{0,.301f,0},{.62f,.142f,1.052f},i%3?0xdbcbb2:0xd2c2ad);
    }
    m.rod(p+V{0,-.025f,-5.83f},p+V{0,-.025f,5.83f},.035f,12,green);
    m.rod(p+V{0,-.40f,-.46f},p+V{0,-.40f,.46f},.019f,8,green);
    for(float s:{-1.f,1.f}){
        V bend=p+V{0,-.327f,.526f*s};
        m.rod(p+V{0,-.40f,.46f*s},bend,.019f,8,green);
        m.rod(bend,p+V{0,-.327f,5.83f*s},.019f,8,green);
        for(int j=0;j<6;j++){
            V b=p+V{0,0,(.62f+1.015f*j)*s};
            auto band=[&](float y,float r,float r2,float h,C c){
                m.cyl(b+V{0,y,0},r,r2,h,10,c,.04f);
            };
            band(-.59f,.085f,.082f,.077f,green);
            band(-.513f,.088f,.045f,.073f,edge);
            band(-.44f,.046f,.033f,.45f,green);
            for(float y:{-.448f,-.346f,-.303f,-.063f,-.009f})
                band(y,.057f,.053f,.021f,edge);
            m.sphere(b+V{0,-.023f,0},{.063f,.053f,.063f},10,6,green);
            band(.017f,.046f,.022f,.034f,edge);
            m.sphere(b+V{0,.088f,0},{.042f,.051f,.042f},10,6,green);
            band(.118f,.034f,.002f,.05f,edge);
        }
    }
    // Inclined name plate. Each octal digit is a row of the engraving.
    V a=p+V{.218f,-.545f,0},up{-.866f,.5f,0},out{.5f,.866f,0},right{0,0,-1};
    m.prism(a,right*.238f,up*.077f,out*.011f,0xd8af69,.12f);
    constexpr int name[]={055655,072227,074717,055655,072227,065565,0225755,044447,055222,044447,0225755,057755,055222};
    for(int i=0;i<13;i++)for(int y=-1;y<5;y++)for(int x=0;x<3;x++)
        if(name[i]&(1<<((4-y)*3+2-x))){
            V c=a+out*.012f+right*((4*i+x-25)*.0079f)+up*((2-y)*.01f);
            V u=right*.004f,v=up*.005f;
            m.quad(c-u-v,c+u-v,c+u+v,c-u+v,0x523823);
        }
}
inline void princess(Mesh& m){
    V p{191,5.815f,410};
    princessRail(m,p);
    constexpr C cloth=0x63574f,fold=0x473f3b,rim=0x907961,skin=0x94785d,
                shadow=0x362c27,wear=0xb07738,shine=0xd69550;
    auto form=[&](std::initializer_list<people::Ring> shape){
        people::loft<16>(m,{0,0,-1},{1,0,0},shape,.11f);
    };
    auto oval=[&](V c,V r,C color){m.sphere(c,r,14,9,color,.11f);};
    auto ridge=[&](V a,V b,float r,C color){m.rod(a,b,r,8,color,.1f);};
    // Coat hangs behind the rail. The jersey gathers at the waist.
    form({{p+V{-.09f,-.37f,0},.31f,.084f,fold},{p+V{-.09f,.08f,0},.232f,.115f,fold},
          {p+V{-.11f,.487f,0},.241f,.086f,cloth},{p+V{-.08f,.61f,0},.105f,.076f,rim}});
    form({{p,.16f,.12f,fold},{p+V{.026f,.088f,0},.21f,.17f,cloth},
          {p+V{.016f,.191f,0},.155f,.132f,fold},{p+V{0,.221f,0},.169f,.151f,rim},
          {p+V{0,.25f,0},.146f,.123f,fold},{p+V{0,.294f,0},.162f,.145f,cloth},
          {p+V{0,.32f,0},.14f,.125f,fold},{p+V{-.023f,.479f,0},.199f,.146f,cloth},
          {p+V{-.02f,.56f,0},.158f,.112f,cloth},{p+V{0,.574f,0},.064f,.06f,rim}});
    m.cyl(p+V{.018f,.555f,0},.074f,.058f,.119f,12,bronze,.12f);
    V h=p+V{.043f,.736f,-.014f};
    oval(h-V{.032f,-.025f,0},{.112f,.132f,.105f},cloth);
    form({{h+V{.06f,-.117f,0},.028f,.023f,bronze},{h+V{.034f,-.093f,0},.066f,.069f,bronze},
          {h+V{.013f,-.035f,0},.093f,.096f,skin},{h+V{.012f,.011f,0},.092f,.094f,skin},
          {h+V{0,.063f,0},.089f,.101f,rim},{h+V{0,.098f,0},.068f,.078f,bronze}});
    ridge(h+V{.1f,.004f,0},h+V{.12f,-.039f,0},.012f,skin);
    oval(h+V{.12f,-.039f,0},{.014f,.01f,.019f},0xbb9469);
    oval(h+V{.104f,-.071f,0},{.008f,.009f,.025f},rim);
    for(float s:{-1.f,1.f}){
        auto face=[&](float x,float y,float z){return h+V{x,y,s*z};};
        oval(face(.009f,-.017f,.095f),{.019f,.034f,.014f},skin);
        oval(face(.097f,-.011f,.041f),{.009f,.011f,.022f},shadow);
        ridge(face(.11f,.014f,.018f),face(.086f,.02f,.065f),.008f,bronze);
        ridge(face(.108f,-.064f,0),face(.102f,-.059f,.028f),.004f,shadow);
        ridge(face(.094f,.087f,0),face(.045f,.025f,.089f),.02f,cloth);
        // Four swept tips on the small paper crown.
        for(float k:{-1.f,1.f}){
            V a=face(-.019f,.055f+.035f*k,.072f);
            V tip=face(-.036f,k>0?(s>0?.246f:.165f):-.044f,k>0?.227f:.287f);
            V mid=lerp(a,tip,.41f)+V{.013f,.018f,0};
            auto taper=[&](V u,V v,float r,float end){
                V dir=norm(v-u),x=norm(cross(dir,{0,1,0}));
                m.tube(u,v,r,end,10,cloth,.13f,x,cross(x,dir));
            };
            taper(a,mid,.045f,.024f);
            taper(mid,tip,.024f,.001f);
        }
        auto q=[&](float x,float y,float z){return p+V{x,y,z*s};};
        V shoulder=q(-.014f,.493f,.179f),elbow=q(-.034f,.247f,.309f),hand=q(.019f,.032f,.393f);
        ridge(shoulder,elbow,.067f,cloth);
        ridge(elbow,hand,.058f,cloth);
        oval(elbow,{.078f,.084f,.07f},fold);
        oval(hand,{.073f,.056f,.05f},skin);
        for(int i=0;i<4;i++)ridge(q(.062f,.047f,.365f+.018f*i),q(.079f,-.019f,.365f+.018f*i),.009f,rim);
        ridge(q(.036f,.603f,.084f),q(.065f,.512f,.221f),.049f,cloth);
        ridge(q(.065f,.512f,.221f),q(.112f,.131f,.203f),.033f,fold);
        ridge(q(.095f,.519f,.198f),q(.134f,.145f,.192f),.012f,rim);
        for(int i=0;i<4;i++)
            ridge(q(-.06f,.151f,.129f+.024f*i),q(-.02f,-.365f,.166f+.04f*i),.028f,cloth);
        float d=s>0?0:.062f;
        V knee=q(.342f-d,.015f+d,.218f),ankle=q(.295f-d,-.206f+d,.229f);
        ridge(q(.046f,.101f,.111f),knee,.097f,bronze);
        ridge(lerp(q(.046f,.101f,.111f),knee,.34f),knee,.098f,0xb07b43);
        ridge(knee,ankle,.072f,bronze);
        oval(knee,{.102f,.107f,.101f},wear);
        oval(knee+V{.048f,.058f,.017f*s},{.039f,.037f,.044f},shine);
        V toe=ankle+V{.11f,-.082f,.081f*s};
        ridge(ankle,toe,.06f,fold);
        oval(toe,{.077f,.052f,.059f},cloth);
    }
}
} // namespace riverwalk
inline void promenade(Mesh& m){
    for(float side:{-1.f,1.f}){
        for(int j=-17;j<=13;j++){
            if(!j)continue;
            float z=j*72.f+12;
            riverwalk::bench(m,{196.92f*side,4.76f,z},side);
            if(j%2){
                riverwalk::rail(m,side,z);
                riverwalk::couple(m,{191.59f*side,4.76f,z-1.64f},side,j+17);
            }
        }
    }
    Mesh upper;
    riverwalk::princess(upper);
    upper.box({194,4.786f,410},{6.30f,.144f,11.8f},0xc2b7a5);
    m.append(upper,geo::bronzeOffset,0);
}
template<class Visible> inline void strollers(Mesh& m,float t,Visible visible){
    Mesh people;
    people.v.reserve(30000);
    for(float side:{-1.f,1.f})for(int section:{0,1}){
        float start=section?76.f:-1260.f,extent=section?864.f:1190.f;
        auto position=[&](float u){
            return start+(u-floorf(u))*extent;
        };
        int id=section*12+(side>0?17:0);
        for(int j=0;j<10;j++){
            float dir=j%2?1.f:-1.f;
            float z=position((j+.48f+.26f*sinf(j*7.7f+id))*.1f+t*dir*1.31f/extent);
            float x=side*(dir>0?192.88f:194.34f);
            // Keep companions together as they cross the frame edge.
            if(!visible({x,5.76f,z},4.f))continue;
            people::draw(m,{x,4.76f,z},dir>0?0.f:PI,j+id,t*6.64f+j,people::Pose::Walk);
            if(j==4||j==8)people::draw(m,{x+.73f*side,4.76f,z+.14f},dir>0?0.f:PI,j+id+5,t*6.64f,people::Pose::Walk);
        }
        for(int j=0;j<2;j++){
            float dir=j?1.f:-1.f;
            float z=position(.31f+j*.48f+id*.048f+4.77f*dir*t/extent);
            float x=side*(j?196.17f:195.42f);
            if(visible({x,5.76f,z},4.f))
                chaintraffic::bicycle(people,{z,4.76f,-x},dir,t*6.2f+j,id+j);
        }
    }
    m.append(people,{},-PI/2);
}
inline void strollers(Mesh& m,float t){strollers(m,t,[](V,float){return true;});}
// Two opposing lanes follow the sloping bank. Interpolate the same surveyed
// ten-metre sections as the lower carriageway, keeping car bodies rigid.
template<class Visible> inline void quayTraffic(Mesh& m,float t,Visible visible){
    static const Mesh cars[]={riverwalk::car(0xa43128),riverwalk::car(0xd8d6ca),
        riverwalk::car(0x383f46),riverwalk::car(0x466782),riverwalk::car(0x9d9d9a),
        riverwalk::car(0xdeb322),riverwalk::car(0xe1e2e3),riverwalk::car(0x262b32)};
    for(int side:{-1,1})for(int dir:{-1,1}){
        const float lane=-1.62f*side*dir;
        auto road=[&](float z){
            float q=floorf(z*.1f)*10;
            return std::lerp(streets::axis(side,q,lane),streets::axis(side,q+10,lane),(z-q)*.1f);
        };
        constexpr int count=58;
        for(int j=0;j<count;j++){
            float gap=.305f*sinf(j*3.91f+side*4.87f)+.079f*sinf(j*.93f);
            float z=wrap((j+gap)*101.f+83.f*side+32.f*dir+t*dir*(10.8f+.46f*side*dir),count*101.f)-2490;
            V p{road(z),4.794f,z};
            if(!visible(p,4.f,17.f))continue;
            float yaw=atan2f(road(z+3)-road(z-3),6.f)+(dir<0?PI:0);
            unsigned seed=unsigned(j+62+side*11+dir*21)*2654435761u;
            riverwalk::drive(m,cars[seed>>29],p,yaw,t*(10.8f+.46f*side*dir)+j*3.1f,.89f+.15f*((seed>>17)&15)/15.f);
        }
    }
}
} // namespace scene
