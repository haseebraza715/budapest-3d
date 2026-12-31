#pragma once
#include "Geometry.h"

namespace scene {
namespace shipping {
constexpr C enamel=0xf6f8f4, navy=0x162f4b, teak=0xba7745, mahogany=0x733327,
            steel=0xbabec2, glass=0x284e55, lamp=0xffdc94;

// Shared seated and standing anatomy, in metres relative to the hip.
inline void guest(Mesh& m,V p,int id,float yaw,bool seated){
    constexpr C coats[]={0x984438,0x496273,0xd9caba,0x305958,0x374050,0xbc8c52,0x763948,0xb0bdca,0x493d47};
    constexpr C tones[]={0xe3b08c,0xbd825f,0xf2c19b,0x955738,0xd0966f};
    constexpr C locks[]={0x382725,0x74422a,0xb19367,0x251e1c,0x8c8074,0x542c21};
    constexpr C jeans[]={0x314357,0x393535,0x48576a,0x796653};
    const C coat=coats[id%9],skin=tones[id%5],hair=locks[id%6],pants=jeans[id%4];
    float lean=seated?.065f+.046f*sinf(id):.014f;
    float rise=.544f+.032f*cosf(4.f*id), turn=.67f*sinf(id*2.1f);
    Mesh b;
    auto limb=[&](V a,V z,float ra,float rz,C color){
        V axis=norm(z-a),x=norm(cross(axis,{1,0,0}));
        b.tube(a-axis*.018f,z+axis*.015f,ra,rz,5,color,0,x,cross(x,axis));
    };
    for(float s:{-1.f,1.f}){
        float shift=s*.085f*sinf(id+1);
        V knee=seated?V{s*.118f,.02f,.39f}:V{s*.112f,-.405f,.048f+shift};
        V ankle=seated?V{s*.132f,-.421f,.431f+shift}:V{s*.136f,-.804f,shift};
        limb({s*.089f,.025f,0},knee,.109f,.083f,pants);
        limb(knee,ankle,.083f,.059f,pants);
        b.box(ankle+V{0,-.031f,.052f},{.119f,.088f,.243f},id%3?0x342d2a:0xd7cebe,0,s*.13f);
        V elbow{s*.228f,rise-.288f,lean+.04f+shift*.4f};
        V hand=seated?V{s*.119f,.16f,lean+.29f}:V{s*.244f,-.004f,.125f+shift};
        if(id%4==1 && s>0)hand={.141f,rise-.086f,lean+.248f};
        limb({s*.162f,rise-.04f,lean},elbow,.084f,.064f,coat);
        limb(elbow,hand,.067f,.041f,coat);
        b.sphere(hand+norm(hand-elbow)*.041f,{.046f,.06f,.055f},5,3,skin);
    }
    struct Ring{float y,x,z,d;};
    auto loft=[&](Ring lo,Ring hi,C color,bool head){
        auto point=[&](Ring r,int k){
            float a=k*PI/4;
            V q{r.x*sinf(a),r.y,r.z*cosf(a)+r.d};
            return head?yawed(q,turn)+V{0,rise,lean+.019f}:q;
        };
        for(int i=0;i<8;i++)
            b.quad(point(lo,i),point(lo,i+1),point(hi,i+1),point(hi,i),color);
    };
    Ring hem={-.046f,.189f,.132f,0},waist={.184f,.165f,.114f,lean*.3f},
         shoulder={rise-.056f,.227f,.137f,lean},collar={rise+.02f,.085f,.076f,lean};
    loft(hem,waist,coat,false);loft(waist,shoulder,coat,false);loft(shoulder,collar,coat,false);
    b.cyl({0,rise,lean+.014f},.068f,.059f,.123f,6,skin);
    Ring jaw={.076f,.054f,.056f,.038f},cheek={.165f,.092f,.108f,.009f},
         brow={.244f,.095f,.114f,0},crown={.293f,.081f,.094f,-.012f};
    loft(jaw,cheek,skin,true);loft(cheek,brow,skin,true);
    loft(brow,crown,hair,true);loft(crown,{.322f,0,0,-.01f},hair,true);
    auto face=[&](float x,float y,float z){return yawed({x,y,z},turn)+V{0,rise,lean+.019f};};
    for(int i=-2;i<2;i++){
        auto back=[&](int k,bool top){
            float a=k*PI/4;
            return face(.101f*sinf(a),top?.258f:(id%3?.123f:-.023f),-.129f*cosf(a)-.008f);
        };
        b.quad(back(i,false),back(i+1,false),back(i+1,true),back(i,true),hair);
    }
    for(float s:{-1.f,1.f}){
        b.tri(face(.016f*s,.197f,.114f),face(.051f*s,.199f,.099f),face(.035f*s,.188f,.106f),0x3d302b);
        b.tri(face(.016f*s,.156f,.108f),face(0,.153f,.138f),face(0,.196f,.114f),skin);
    }
    b.tri(face(-.023f,.131f,.101f),face(.023f,.131f,.101f),face(0,.123f,.108f),0x945547);
    m.append(b,p+V{0,seated?.036f:.879f,0},yaw);
}
inline void passenger(Mesh& m,V p,int i){
    guest(m,p,i+17,i%3==1?PI*(i<3?1.f:0.f):(i%3?1.32f:-1.32f),false);
}
inline void sitter(Mesh& m,V p,int id,float yaw){
    guest(m,p,id,yaw,true);
}
inline void ensign(Mesh& m,V p){
    m.cyl(p,.033f,.022f,1.85f,6,steel);
    C stripes[]={0x28785a,enamel,0xce283b};
    for(int i=0;i<3;i++){
        auto point=[&](int j,int k){return p+V{.134f*sinf(k*2.f),1.13f+j*.198f-.024f*k,-.26f*k};};
        for(int k=0;k<4;k++)m.quad(point(i,k),point(i+1,k),point(i+1,k+1),point(i,k+1),stripes[i],.08f);
    }
}
inline void lifebuoy(Mesh& m,V p){
    auto q=[&](int k){return p+V{0,.316f*sinf(k*PI/8),.316f*cosf(k*PI/8)};};
    for(int j=0;j<16;j++)m.beam(q(j),q(j+1),.132f,j%4==0?enamel:0xe84523,.1f);
}
constexpr C petrol=0x459e99, brass=0xdaaa61;
inline void cleat(Mesh& m,V p){
    m.box(p+V{0,.025f,0},{.23f,.05f,.49f},navy);
    for(float z:{-.13f,.13f}){
        m.cyl(p+V{0,.05f,z},.075f,.075f,.17f,8,steel);
        m.cyl(p+V{0,.22f,z},.107f,.107f,.036f,8,steel);
    }
}
// Painted DUNA lettering, facing astern.
inline void sternBoard(Mesh& m,V p,float scale){
    m.box(p,{3.4f*scale,.89f*scale,.083f},petrol);
    auto line=[&](float x,float y,float u,float v,C c=brass){
        m.beam(p+V{-x*scale,y*scale,-.055f},p+V{-u*scale,v*scale,-.055f},.062f*scale,c,.3f);
    };
    for(float y:{-.368f,.368f})line(-1.62f,y,1.62f,y);
    for(float x:{-1.32f,-.6f,.12f})line(x,-.235f,x,.235f);
    line(-1.32f,.235f,-1.02f,.235f);line(-1.02f,.235f,-.9f,.116f);
    line(-.9f,.116f,-.9f,-.116f);line(-.9f,-.116f,-1.02f,-.235f);
    line(-1.02f,-.235f,-1.32f,-.235f);line(-.6f,-.235f,-.18f,-.235f);
    line(-.18f,-.235f,-.18f,.235f);line(.12f,.235f,.54f,-.235f);
    line(.54f,-.235f,.54f,.235f);line(.84f,-.235f,1.065f,.235f);
    line(1.065f,.235f,1.29f,-.235f);line(.919f,-.08f,1.211f,-.08f);
}
inline Mesh makeBoat(bool launch){
    Mesh m;
    const float half=launch?6.5f:19.f,beam=launch?2.f:4.f,deck=launch?.88f:1.61f;
    const C rail=launch?steel:enamel;
    // Loft a sequence of waterline sections, narrowing the keel before the bow.
    constexpr float station[]={-1,-.96f,-.86f,-.64f,-.35f,0,.25f,.48f,.63f,.76f,.87f,.95f,1};
    constexpr float breadth[]={.69f,.87f,.97f,.99f,1,1,1,.99f,.93f,.8f,.57f,.29f,0};
    auto path=[&](int i,float s,float y,float b=1.f){
        float t=station[i];
        return V{breadth[i]*beam*s*b,y+std::max(0.f,t-.63f)*deck*.52f,
                 t*half-(1-b)*std::max(0.f,t)*.26f*half};
    };
    auto guard=[&](V a,V b,float h,bool post){
        for(float y:{h*.43f,h})m.beam(a+V{0,y,0},b+V{0,y,0},.055f,rail);
        if(post)m.beam(a,a+V{0,h,0},.055f,rail);
    };
    struct Band{float y,r;C c;};
    const Band bands[]={{-.81f,.67f,0x852d26},{.06f,.86f,navy},{.18f,.91f,launch?mahogany:enamel},
        {.6f,.991f,launch?teak:petrol},{.69f,1,launch?mahogany:enamel},{.91f,1,navy},{1,1,enamel}};
    for(float s:{-1.f,1.f}){
        for(int i=0;i<12;i++){
            for(int j=0;j<6;j++){
                auto q=[&](int k,int r){return path(k,s,bands[r].y*deck,bands[r].r);};
                m.quad(q(i,j),q(i+1,j),q(i+1,j+1),q(i,j+1),bands[j].c);
                if(i==0)m.quad(q(i,j),q(i,j+1),path(0,0,bands[j+1].y*deck),path(0,0,bands[j].y*deck),bands[j].c);
            }
            m.quad(path(i,s,-.81f*deck,.67f),path(i+1,s,-.81f*deck,.67f),
                   path(i+1,0,-.81f*deck,.67f),path(i,0,-.81f*deck,.67f),0x852d26);
            V a=path(i,s,deck),b=path(i+1,s,deck);
            m.quad(a,b,path(i+1,0,deck),path(i,0,deck),teak);
            m.beam(a,b,.115f,enamel,.07f);
            if(!launch){
                m.beam(path(i,s,deck*.86f),path(i+1,s,deck*.86f),.081f,0x27323a);
                if(i>=2&&i<=7){
                    auto skinPoint=[&](float y){
                        float r=.91f+.081f*(y/deck-.18f)/.42f;
                        return lerp(path(i,s,y,r),path(i+1,s,y,r),.55f)+V{s*.009f,0,0};
                    };
                    V center=skinPoint(.8f);
                    V tangent=norm(b-a);
                    for(int k=0;k<10;k++){
                        auto rim=[&](int j,float r){
                            float w=j*PI*.2f;
                            return skinPoint(.8f+r*sinf(w))+tangent*(r*cosf(w));
                        };
                        m.quad(rim(k,.146f),rim(k+1,.146f),rim(k+1,.109f),rim(k,.109f),steel);
                        m.tri(center,rim(k,.109f),rim(k+1,.109f),0x253741);
                    }
                }
            }
            if(!launch||i>=6)guard(a,b,launch?.36f:.89f,true);
        }
        m.cyl({s*beam*.87f,deck+.085f,half*.61f},.101f,.082f,.17f,6,s>0?0xe7291f:0x23df94,3.f);
    }
    if(launch){
        // Low wraparound windshield, upholstered benches and striped foredeck.
        for(float s:{-1.f,1.f}){
            m.box({s*1.51f,1.12f,-1.49f},{.61f,.46f,6.3f},mahogany);
            m.box({s*1.52f,1.4f,-1.49f},{.66f,.15f,6.3f},enamel);
            m.box({s*1.76f,1.54f,-1.49f},{.14f,.27f,6.3f},enamel);
            V a{s*1.71f,1.13f,2.86f},b{s*1.54f,1.97f,2.3f},c{s*1.72f,1.33f,.08f};
            m.tri(a,b,c,glass);
            m.quad(a,b,{0,2.04f,2.34f},{0,1.13f,2.94f},glass);
            m.beam(a,b,.072f,steel);m.beam(b,c,.082f,steel);
            m.beam(b,{0,2.04f,2.34f},.08f,steel);
            m.box({s*.88f,1.03f,2.36f},{1.76f,.32f,1.06f},mahogany);
            m.box({s*1.09f,1.19f,2.32f},{.84f,.08f,.21f},lamp,.88f);
            m.box({s*1.82f,1.07f,-2.34f},{.045f,.09f,5.48f},lamp,.81f);
        }
        m.beam({0,2.04f,2.34f},{0,1.13f,2.94f},.06f,steel);
        m.box({0,1.05f,-5.01f},{2.91f,.39f,.86f},mahogany);
        m.box({0,1.32f,-5.03f},{2.96f,.18f,.95f},enamel);
        m.box({0,1.56f,-5.44f},{2.9f,.41f,.17f},enamel);
        for(int j=-6;j<=6;j++){
            float z=5.95f-std::abs(j)*.31f;
            m.beam({j*.246f,.895f,3},{j*.246f,.895f,4.09f},.022f,mahogany);
            m.beam({j*.246f,.895f,4.09f},{j*.246f,.895f+.071f*(z-4.09f),z},.022f,mahogany);
        }
        sternBoard(m,{0,.52f,-6.54f},.49f);
        for(float side:{-1.f,1.f}){
            cleat(m,{side*1.16f,.88f,3.54f});
            cleat(m,{side*1.1f,.88f,-5.98f});
            for(int j=0;j<8;j++){
                float z=-4.23f+.69f*j;
                m.box({side*1.667f,1.597f,z},{.134f,.248f,.636f},0xd2c6ab);
                m.box({side*1.51f,1.485f,z},{.543f,.046f,.634f},0xeaddc5);
            }
            for(int j=0;j<3;j++)
                sitter(m,{side*1.44f,1.509f,-3.75f+j*1.35f},j+(side>0?3:0),-side*PI*.5f);
            m.cyl({side*.68f,deck,1.07f},.127f,.094f,.42f,10,steel);
            m.box({side*.68f,1.344f,1.07f},{.68f,.152f,.591f},enamel);
            m.box({side*.68f,1.61f,.81f},{.675f,.464f,.121f},mahogany);
            sitter(m,{side*.68f,1.42f,1.09f},side>0?1:4,0);
        }
        m.rod({.68f,1.58f,1.7f},{.68f,1.18f,2.05f},.052f,8,steel);
        for(int i=0;i<16;i++){
            auto rim=[](int n){float a=n*PI/8;return V{.68f+.198f*cosf(a),1.58f+.148f*sinf(a),1.7f+.13f*sinf(a)};};
            m.beam(rim(i),rim(i+1),.031f,mahogany);
            if(i%4==0)m.beam(rim(i),{.68f,1.58f,1.7f},.021f,steel);
        }
        ensign(m,{0,deck,-6.09f});
        return m;
    }
    guard({-2.77f,deck,-19},{2.77f,deck,-19},.88f,true);
    // Raked saloon glazing sweeps around both ends of the cabin.
    auto pane=[&](V a,V b){
        auto inset=[](V v){return V{v.x*.935f,3.942f,v.z*.976f};};
        V c=inset(b),d=inset(a);
        m.quad(a,b,b-V{0,.56f,0},a-V{0,.56f,0},enamel);
        m.quad(a,b,c,d,glass);
        // Grade the tint from dark water to reflected sky across each raked pane.
        float f=.5f+.5f*sinf(a.z*1.24f+a.x);
        auto strip=[&](float lo,float hi,C lower,C upper,float glow){
            V offset=norm(V{a.x,0,a.z-std::clamp(a.z,-13.79f,12.53f)})*.022f;
            auto point=[&](float u,float v){return lerp(lerp(a,b,u),lerp(d,c,u),v)+offset;};
            size_t start=m.v.size();
            m.quad(point(.022f,lo),point(.978f,lo),point(.978f,hi),point(.022f,hi),lower,glow);
            for(size_t k=start;k<m.v.size();k++)if(m.v[k].p.y>2.15f+1.792f*(lo+hi)*.5f)m.v[k].color=upper;
        };
        strip(.025f,.42f,0x1f323c,0x425861,.09f);
        strip(.42f,.805f,0x425861,f>.8f?0x8f8776:0x657d87,.13f+.34f*f*f);
        strip(.822f,.971f,0x8296a0,0x354851,.12f);
        m.beam(a,d,.087f,enamel);
        m.beam(a,b,.108f,petrol);
        m.beam(lerp(a,d,.95f),lerp(b,c,.95f),.054f,lamp,.75f);
    };
    sternBoard(m,{0,1.01f,-19.05f},.88f);
    for(int k=-19;k<=19;k++){
        float x=.19f*k;
        // The plywood bed closes the seams. Only the top of each plank is visible.
        constexpr C timber[]={0xad7c54,0xb1835e,0xbf916b,0xb88965,0xc3956d};
        for(int j=0;j<8;j++){
            float z=-16.41f+(k+19)%4*.93f+(j-1)*4.39f;
            float a=std::max(-16.41f,z),b=std::min(14.22f,z+4.38f);
            if(b<=a)continue;
            m.quad({x-.092f,4.41f,a},{x-.092f,4.41f,b},{x+.092f,4.41f,b},{x+.092f,4.41f,a},
                   timber[(k*k+17*j+31*(k+19)+j*j)%5]);
        }
    }
    m.box({0,4.13f,-1.13f},{7.78f,.39f,31.01f},enamel);
    m.box({0,4.36f,-1.13f},{7.53f,.08f,30.8f},0x674531);
    m.box({0,3.99f,-1.13f},{7.82f,.12f,31.05f},navy);
    for(float s:{-1.f,1.f}){
        for(int j=0;j<14;j++){
            float z=-13.79f+1.88f*j;
            pane({s*3.51f,2.15f,z},{s*3.51f,2.15f,z+1.88f});
            if(j%3==0){
                m.rod({s*3.94f,1.68f,z},{s*4.067f,1.22f,z+.12f},.026f,6,steel);
                m.cyl({s*4.067f,.43f,z+.12f},.126f,.126f,.79f,10,navy);
                for(float y:{.49f,1.08f})m.cyl({s*4.067f,y,z+.12f},.13f,.13f,.061f,10,steel);
            }
        }
        for(float e:{-1.f,1.f}){
            float z=e>0?12.53f:-13.79f;
            auto bend=[&](int j){float a=j*PI/12;return V{s*3.51f*cosf(a),2.15f,z+e*1.802f*sinf(a)};};
            for(int j=0;j<6;j++)pane(bend(j),bend(j+1));
            cleat(m,{s*1.67f,e>0?1.79f:deck,e>0?15.79f:-17.63f});
            m.rod({s*3.67f,5.372f,e>0?14.16f:-16.44f},{0,5.372f,e>0?14.16f:-16.44f},.057f,10,mahogany);
        }
        m.rod({s*3.67f,5.372f,-16.44f},{s*3.67f,5.372f,14.16f},.057f,10,mahogany);
        for(int i=0;i<21;i++){
            V base{s*3.67f,4.409f,-16.44f+i*1.53f};
            m.cyl(base,.089f,.066f,.086f,8,brass);
            if(i%3==0)m.cyl(base+V{0,.1f,0},.061f,.06f,.092f,8,lamp,1.15f);
        }
        for(int i=0;i<20;i++)guard({s*3.67f,4.4f,-16.44f+i*1.53f},{s*3.67f,4.4f,-14.91f+i*1.53f},.95f,true);
        for(int i=-3;i<=3;i++)guard({i*1.04f-.52f,4.4f,s>0?14.16f:-16.44f},
                                       {i*1.04f+.52f,4.4f,s>0?14.16f:-16.44f},.95f,true);
        for(float p:{-11.f,8.f})lifebuoy(m,{s*3.75f,4.94f,p});
        for(int j=0;j<9;j++){
            float z=j*1.72f-11.4f;
            if(j%3!=1){
                sitter(m,{s*1.46f,4.898f,z},j+(s>0?0:9),.18f*s);
                if(j%2==0&&j!=6)sitter(m,{s*2.42f,4.898f,z},j+(s>0?12:19),-.22f*s);
            }
            m.box({s*2.02f,4.62f,z},{2.26f,.43f,.56f},navy);
            m.box({s*2.02f,4.84f,z},{2.34f,.11f,.61f},teak);
            m.box({s*2.02f,5.12f,z-.25f},{2.31f,.42f,.105f},teak);
        }
        for(int i=0;i<5;i++)m.box({s*3.33f,5.54f,-12.6f+i*3.55f},{.102f,2.32f,.1f},enamel);
        m.box({s*3.26f,6.6f,-5.61f},{.085f,.08f,14.2f},lamp,1.23f);
    }
    // Curved panoramic canopy with transverse ribs and paired reading lights.
    auto roof=[](int i,int j){
        float a=(i-5)*.224f;
        return V{3.88f*sinf(a),6.02f+1.13f*cosf(a),-12.63f+j*1.775f};
    };
    for(int j=0;j<=8;j++){
        for(int i=0;i<10;i++){
            m.beam(roof(i,j),roof(i+1,j),.09f,enamel);
            if(j<8){
                // Tint follows the curvature of the glazed canopy. Smooth
                // the reflection through the pane but keep the steel ribs crisp.
                auto paneVertex=[&](int u,int v){
                    float a=(u-5)*.224f;
                    V n=norm(V{1.13f*sinf(a),3.88f*cosf(a),0});
                    constexpr C tint[]={0x304b55,0x4e6974,0x8096a2,0x879da6,0x597783,0x466370};
                    return Vertex{roof(u,v),tint[abs(u-5)],n,.06f+.025f*cosf(j*.8f)};
                };
                Vertex a=paneVertex(i,j),b=paneVertex(i+1,j),c=paneVertex(i+1,j+1),d=paneVertex(i,j+1);
                m.v.insert(m.v.end(),{a,b,c,a,c,d});
            }
        }
        if(j%2==0)for(int i:{2,8})
            m.cyl(roof(i,j)-V{0,.091f,0},.133f,.084f,.074f,8,lamp,1.34f);
    }
    for(int i:{0,2,5,8,10})m.beam(roof(i,0),roof(i,8),.104f,enamel);
    // Raised wheelhouse forward of the open passenger deck.
    m.box({0,4.87f,7.44f},{4.08f,.94f,3.38f},enamel);
    m.box({0,5.9f,7.44f},{4.11f,1.21f,3.46f},glass);
    for(float s:{-1.f,1.f}){
        for(int j=-2;j<=2;j++)m.box({j*.993f,5.9f,7.44f+s*1.75f},{.079f,1.23f,.08f},enamel);
        // Split bridge windows, brass door rails and a dark rubber sill.
        for(int j=-1;j<=1;j++){
            float z=7.44f+j*1.119f;
            m.box({s*2.061f,5.92f,z},{.026f,1.04f,1.056f},0x3f5866,.092f);
            m.box({s*2.082f,6.246f,z},{.023f,.32f,1.052f},0x7b939e,.107f);
            m.box({s*2.089f,5.91f,z+.54f},{.06f,1.21f,.048f},enamel);
            m.box({s*2.052f,4.89f,z},{.041f,.67f,1.055f},0xd2dcd9);
        }
        for(int j=-2;j<=1;j++){
            float x=(j+.5f)*.993f;
            m.box({x,6.25f,7.44f+s*1.741f},{.92f,.39f,.03f},0x6b858d,.17f);
            m.beam({x-.31f,5.4f,7.44f+s*1.79f},{x+.159f,6.15f,7.44f+s*1.79f},.028f,navy);
        }
        m.box({s*2.08f,5.35f,7.44f},{.074f,.081f,3.54f},navy);
        m.box({s*2.07f,5.63f,7.45f},{.036f,.08f,3.4f},lamp,.68f);
    }
    m.box({0,6.55f,7.44f},{4.51f,.19f,3.94f},enamel);
    for(float side:{-1.f,1.f}){
        V antenna{1.59f*side,6.646f,6.22f};
        m.cyl(antenna,.089f,.05f,.18f,8,steel);
        m.beam(antenna,antenna+V{0,1.51f,-.196f},.024f,navy);
        m.cyl({1.82f*side,6.65f,8.85f},.132f,.124f,.15f,8,navy);
        m.cyl({1.82f*side,6.8f,8.85f},.103f,.091f,.11f,8,side>0?0x46dc91:0xff5243,1.36f);
    }
    m.cyl({0,6.64f,7.42f},.24f,.17f,.52f,8,navy);
    m.box({0,7.22f,7.42f},{1.76f,.162f,.24f},enamel);
    m.cyl({0,7.29f,7.42f},.07f,.065f,.12f,6,lamp,2.4f);
    for(int i=0;i<6;i++){
        float z=i<3?-13.8f:10.2f;
        passenger(m,{(i%3-1)*2.94f,4.4f,z+(i%2)*.11f},i);
    }
    ensign(m,{0,4.42f,-16.42f});
    return m;
}
} // namespace shipping
inline void addBoat(Mesh& m,int kind,V pos,float yaw){
    static const Mesh tour=shipping::makeBoat(false), launch=shipping::makeBoat(true);
    m.append(kind==0?tour:launch,pos,yaw);
}
} // namespace scene
