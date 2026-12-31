#pragma once
#include "Geometry.h"
#include "People.h"

#ifdef DUNA_GLYPHS
#include "Signs.h"
#endif
namespace scene {
namespace trams {
// Five rows of LED strokes, with a separate row for Hungarian accents.
inline void display(Mesh& m,V p,V n,const char32_t* text,float width,float height,
                    C ink=0xffae32,float glow=1.45f,bool backing=true){
    V u{n.z,0,-n.x};
    auto rect=[&](V c,float w,float h,C color,float g){
        V x=u*(w*.5f),y{0,h*.5f,0};
        m.quad(c-x-y,c+x-y,c+x+y,c-x+y,color,g);
    };
    if(backing)rect(p,width,height,0x14191c,.02f);
#ifdef DUNA_GLYPHS
    signs::text(m,p+n*.012f,n,text,width*.92f,height*.6f,ink,glow);
    return;
#endif
    int count=0;
    while(text[count])++count;
    float pitch=width*.92f/count,dy=height*.137f;
    for(int i=0;i<count;i++){
        char32_t c=text[i];
        bool acute=c==U'Á'||c==U'É'||c==U'Í'||c==U'Ó'||c==U'Ú';
        int bits=0;
        switch(c){
            case U'0':case U'O':case U'Ó':case U'Ö':bits=075557;break;
            case U'1':bits=026227;break;case U'2':bits=071747;break;
            case U'3':bits=071717;break;case U'4':bits=055711;break;
            case U'5':bits=074717;break;case U'6':bits=074757;break;
            case U'7':bits=071222;break;case U'8':bits=075757;break;case U'9':bits=075717;break;
            case U'A':case U'Á':bits=025755;break;case U'B':bits=065656;break;
            case U'C':bits=074447;break;case U'D':bits=065556;break;
            case U'E':case U'É':bits=074647;break;case U'F':bits=074644;break;
            case U'G':bits=074557;break;case U'H':bits=055755;break;
            case U'I':case U'Í':bits=072227;break;case U'J':bits=011152;break;
            case U'K':bits=055655;break;case U'L':bits=044447;break;
            case U'M':bits=057555;break;case U'N':bits=057775;break;
            case U'P':bits=075744;break;case U'R':bits=075765;break;
            case U'S':bits=074717;break;case U'T':bits=072222;break;
            case U'U':case U'Ú':bits=055557;break;case U'V':bits=055552;break;
            case U'Z':bits=071247;break;case U'Y':bits=055222;break;case U'-':bits=00700;break;
        }
        V base=p+u*((i-(count-1)*.5f)*pitch)+n*.009f;
        for(int y=-1;y<5;y++){
            int mask=y<0?(acute?2:c==U'Ö'?5:0):(bits>>(12-3*y))&7;
            for(int a=0;a<3;){
                if(!(mask&(4>>a))){++a;continue;}
                int b=a+1;
                while(b<3&&(mask&(4>>b)))++b;
                rect(base+u*((a+b-3)*pitch*.125f)+V{0,(1.8f-y)*dy,0},
                     (b-a)*pitch*.25f,dy*1.015f,ink,glow);
                a=b;
            }
        }
    }
}

inline void board(Mesh& m,V p,V n,const char32_t* route,const char32_t* terminal,float w){
    V u{n.z,0,-n.x};
    float digit=route[1]?.48f:.30f;
    display(m,p-u*((w-digit)*.5f),n,route,digit,.39f);
    display(m,p+u*(digit*.5f),n,terminal,w-digit,.39f);
}

// One cap on the outer face, none between adjoining tyre and hub sections.
inline void bogie(Mesh& t,float z,float radius){
    constexpr C iron=0x272629;
    t.box({0,.405f,z},{1.39f,.37f,2.38f},iron);
    for(float s:{-1.f,1.f}){
        t.box({s*.918f,.357f,z},{.107f,.14f,2.12f},0x474440);
        t.box({s*.7515f,.105f,z},{.096f,.085f,1.05f},iron);
        for(float d:{-.9f,.9f}){
            t.beam({s*.7515f,.135f,z+d*.425f},{s*.896f,.351f,z+d*.532f},.069f,iron);
            V p{0,radius,z+d};
            auto rim=[&](float x,float r,int i){
                return p+V{s*x,-r*cosf(PI*i/8),s*r*sinf(PI*i/8)};
            };
            // Inner flange clears the .7175 m gauge face.
            for(int i=0;i<16;i++){
                auto band=[&](float x,float r,float y,float b,C col){
                    t.quad(rim(x,r,i),rim(y,b,i),rim(y,b,i+1),rim(x,r,i+1),col);
                };
                band(.688f,radius+.023f,.708f,radius+.023f,0x49403a);
                band(.708f,radius,.808f,radius,0x948f83);
                band(.808f,radius,.816f,radius*.84f,0x655d50);
                t.tri(rim(.816f,radius*.84f,i+1),rim(.816f,radius*.84f,i),p+V{.823f*s,0,0},iron);
            }
            t.box(p+V{s*.939f,0,0},{.203f,.17f,.221f},0x45413d);
            t.rod(p+V{s*1.038f,0,0},p+V{s*1.068f,0,0},.071f,8,0x6c6155);
        }
    }
}

// Only the upper body is visible through the glass. Keep the seated riders
// light enough to reuse on every passing tram and the funicular.
inline void rider(Mesh& m,V hip,int seed,float yaw,bool driver=false){
    constexpr C jackets[]={0x394053,0x764e3c,0x586757,0x443e42,0xa0574b,0xa39e8e,0x324752};
    constexpr C complexions[]={0xbe8c70,0x986e58,0xd09b7e,0xae8068,0x805a48};
    constexpr C haircuts[]={0x302625,0x624535,0x282729,0x82776e,0x987357,0x432f29};
    C skin=complexions[seed%5],hair=haircuts[seed%6],coat=driver?0xa4b8c5:jackets[seed%7];
    float turn=yaw+(driver?-.06f:(seed%9-4)*.237f);
    float lean=driver?.053f:.025f*(seed%4),height=.474f+.018f*(seed%5);
    V shoulder=hip+yawed({0,height,lean},yaw),up{0,1,0};
    V head=shoulder+yawed({0,.176f,.032f},turn);
    V x=yawed({1,0,0},yaw),z=yawed({0,0,1},yaw);
    V right=yawed({1,0,0},turn),look=yawed({0,0,1},turn);
    float w=.173f+.009f*(seed%4);
    people::contour<7>(m,x,z,{{hip,.154f,.12f,coat},
        {shoulder-up*.088f,w,.129f,coat},{shoulder,w-.017f,.093f,coat},
        {shoulder+up*.033f,.073f,.066f,coat},{head-up*.048f,.046f,.05f,skin}},.16f);
    people::contour<8>(m,right,look,{{head-up*.109f+look*.032f,.045f,.058f,skin},
        {head-up*.023f,.082f,.105f,skin},{head+up*.047f,.081f,.102f,skin},
        {head+up*.097f,.065f,.071f,hair},{head+up*.12f,0,0,hair}},.18f);
    V collar=shoulder+up*.036f+z*.076f;
    for(float d:{-1.f,1.f}){
        V elbow=shoulder+x*(w*d)-up*.306f+z*.068f;
        V hand=shoulder+x*(.123f*d)-up*(driver?.224f:.407f)+z*.315f;
        m.beam(shoulder+x*(d*(w-.036f))-up*.054f,elbow,.098f,coat,.11f);
        m.beam(elbow,hand,.077f,coat,.12f);
        m.tri(collar+x*(d*.081f),collar,shoulder+z*.135f-up*.105f,driver?0xe4e1d8:0x393637,.12f);
        auto face=[&](float a,float b,float c){return head+right*(a*d)+up*b+look*c;};
        V tufts=face(.076f,-.028f,.007f);
        m.quad(face(0,.05f,-.104f),face(.063f,.052f,.066f),tufts,face(0,seed%3?-.078f:-.19f,-.098f),hair,.09f);
        m.tri(face(.019f,.003f,.102f),face(.047f,.005f,.085f),face(.033f,-.007f,.098f),0x413634);
        m.tri(face(0,.013f,.107f),face(.015f,-.034f,.094f),face(0,-.036f,.124f),skin,.16f);
        if(driver){
            m.tri(face(.016f,.024f,.103f),face(.054f,.019f,.077f),face(.04f,.013f,.092f),hair);
            m.tri(face(0,-.062f,.106f),face(.026f,-.06f,.091f),face(0,-.069f,.105f),0x864f42);
            m.rod(hand,hand+z*.086f,.038f,6,skin,.12f);
            m.tri(collar,shoulder+z*.145f-up*.21f,shoulder+x*(d*.024f)+z*.142f-up*.06f,0x374857);
        }
    }
}

// A finer matrix for lettering seen at platform distance. Combine adjacent
// lit cells into rectangles so a vertical stroke is still a single quad.
inline void lettering(Mesh& t,V p,V n,const char32_t* text,float w,float h,
                      C ink=0xffb747,float glow=1.48f,bool backing=true){
    using Rows=std::array<uint8_t,7>;
    auto glyph=[](char32_t c)->Rows{
        switch(c){
            case U'0':case U'O':case U'Ó':case U'Ö':return {14,17,17,17,17,17,14};
            case U'1':return {4,12,4,4,4,4,14};
            case U'2':return {14,17,1,2,4,8,31};
            case U'3':return {30,1,1,14,1,1,30};
            case U'4':return {2,6,10,18,31,2,2};
            case U'7':return {31,1,2,4,8,8,8};
            case U'A':case U'Á':return {14,17,17,31,17,17,17};
            case U'B':return {30,17,17,30,17,17,30};
            case U'C':return {14,17,16,16,16,17,14};
            case U'D':return {28,18,17,17,17,18,28};
            case U'E':case U'É':return {31,16,16,30,16,16,31};
            case U'F':return {31,16,16,30,16,16,16};
            case U'G':return {14,17,16,23,17,17,15};
            case U'H':return {17,17,17,31,17,17,17};
            case U'I':case U'Í':return {14,4,4,4,4,4,14};
            case U'J':return {7,2,2,2,2,18,12};
            case U'K':return {17,18,20,24,20,18,17};
            case U'M':return {17,27,21,21,17,17,17};
            case U'N':return {17,25,25,21,19,19,17};
            case U'P':return {30,17,17,30,16,16,16};
            case U'R':return {30,17,17,30,20,18,17};
            case U'S':return {15,16,16,14,1,1,30};
            case U'T':return {31,4,4,4,4,4,4};
            case U'U':return {17,17,17,17,17,17,14};
            case U'V':return {17,17,17,17,17,10,4};
            case U'Z':return {31,1,2,4,8,16,31};
            default:return {};
        }
    };
    V u{n.z,0,-n.x};
    if(backing){
        V x=u*(w*.5f),y{0,h*.5f,0};
        t.quad(p-x-y,p+x-y,p+x+y,p-x+y,0x191d20,.02f);
    }
#ifdef DUNA_GLYPHS
    signs::text(t,p+n*.012f,n,text,w*.95f,h*(backing?.6f:.8f),ink,glow);
    return;
#endif
    int count=0;
    while(text[count])++count;
    if(!count)return;
    float dx=w*.95f/(6*count),dy=h*(backing?.09f:.119f);
    for(int i=0;i<count;i++){
        auto c=text[i];Rows rows=glyph(c);
        V base=p+n*.009f+u*((6*i-3*count+.5f)*dx)+V{0,dy*(backing?3.01f:3.5f),0};
        auto cell=[&](int a,int b,float y,float end){
            V x=base+u*(a*dx),z=base+u*(b*dx),up{0,-dy*y,0},down{0,-dy*end,0};
            t.quad(x+down,z+down,z+up,x+up,ink,glow);
        };
        if(c==U'Ö'){cell(1,2,-1.7f,-.65f);cell(3,4,-1.7f,-.65f);}
        else if(c==U'Á'||c==U'É'||c==U'Í'||c==U'Ó')cell(2,4,-1.7f,-.65f);
        for(int y=0;y<7;y++)for(int a=0;a<5;a++){
            if(!(rows[y]&(16>>a)))continue;
            int b=a+1;
            while(b<5&&(rows[y]&(16>>b)))++b;
            int mask=(32>>a)-(32>>b),end=y;
            while(end<7&&(rows[end]&mask)==mask){rows[end]&=~mask;++end;}
            cell(a,b,y,end);
        }
    }
}

inline Mesh ganz(const char32_t* route,const char32_t* terminal,float wire){
    Mesh t;
    t.v.reserve(42500);
    const bool classic=route[0]==U'2'&&!route[1];
    const char32_t* fleet=classic?(terminal[0]==U'J'?U"1340":U"1344"):U"1324";
    constexpr C yellow=0xefa320, enamel=0xebe5d6, rubber=0x272729, steel=0x696762,
        chrome=0xbdb9ab, grey=0x989992, rust=0x884527;
    auto box=[&](float x,float y,float z,float w,float h,float l,C c,float g=0.f){
        t.box({x,y,z},{w,h,l},c,g);
    };
    auto strip=[&](float x,float y,float z,float h,float l,C c,float g=0.f){
        V a{x,y-h*.5f,z},b{0,h,0},d{0,0,copysignf(l*.5f,x)};
        t.quad(a-d,a-d+b,a+d+b,a+d,c,g);
    };
    // 26 m body, 2.30 m width, 1.80 m wheelbase. Three painted shells
    // sit above four bogies, the inner pair centred under the gangways.
    for(int k=-1;k<=1;k++){
        float z=k*8.29f,l=k?7.72f:8.02f;
        box(0,.514f,z,1.73f,.342f,l,rubber);
        box(0,.936f,z,2.28f,1.058f,l,yellow,.069f);
        box(0,2.84f,z,2.28f,.30f,l,enamel,.066f);
        // The aisle and seat plinths mask the top of the yellow skirt.
        box(0,1.464f,z,2.177f,.024f,l,0x4a4642,.17f);
        box(0,2.69f,z,2.05f,.024f,l,0x948571,.41f);
        // Shallow swept roof, continuous ventilated equipment shroud.
        for(float s:{-1.f,1.f}){
            auto slope=[&](float x,float y,float end,float top,C c){
                V a{s*x,y,z},b{s*end,top,z},d{0,0,l*.5f*s};
                t.quad(a-d,a+d,b+d,b-d,c);
            };
            for(float e:{-1.f,1.f}){
                float end=z+l*.5f*e;
                V a{s*1.14f,2.99f,end},b{s*1.042f,3.089f,end},c{s*.888f,3.314f,end};
                t.quad(a,b,c,{s*.888f,2.99f,end},grey);
            }
            slope(1.14f,2.99f,1.042f,3.089f,chrome);
            slope(1.042f,3.089f,.888f,3.314f,grey);
            box(1.13f*s,2.965f,z,.077f,.046f,l,steel);
            box(.539f*s,2.659f,z,.113f,.034f,l-.12f,0xffebc6,1.32f);
            box(.616f*s,2.474f,z,.034f,.035f,l-.23f,chrome,.25f);
            strip(s*1.144f,.44f,z,.066f,l,0xba731a);
        }
        box(0,3.15f,z,1.777f,.325f,l,0xaaa79d);
        box(0,3.37f,z,1.21f,.122f,2.64f,0x747572);
        for(int j=-4;j<=4;j++)box(0,3.449f,z+j*.28f,1.152f,.042f,.147f,grey);
    }
    for(float s:{-1.f,1.f}){
        box(0,1.784f,s*4.22f,2.067f,2.60f,.45f,rubber);
        for(int j=-2;j<=2;j++)box(0,1.797f,s*4.22f+.082f*j,2.202f,2.646f,.036f,0x53504c);
        for(float pivot:{4.21f,10.21f})bogie(t,s*pivot,.335f);
        int id=0;
        auto door=[&](float z,float w){
            // Four narrow folding leaves, paired pivots and kick sill.
            float a=w*.25f;
            strip(s*1.152f,1.54f,z,2.25f,w,rubber);
            for(int j=0;j<4;j++){
                float u=z+a*(j-1.5f);
                strip(s*1.16f,.97f,u,.971f,a-.027f,yellow,.077f);
                strip(s*1.16f,2.055f,u,1.199f,a-.027f,enamel,.071f);
                strip(s*1.168f,2.086f,u,.98f,a-.077f,rubber);
                strip(s*1.176f,2.086f,u,.925f,a-.124f,0x465153,.154f);
                strip(s*1.166f,1.472f,u,.048f,a-.027f,rust);
                if(j==1||j==2) strip(s*1.169f,.975f,u,.887f,.017f,chrome);
            }
            box(s*1.145f,.462f,z,.106f,.051f,w,chrome);
            for(float e:{-1.f,1.f}){
                box(s*1.127f,1.561f,z+e*w*.5f,.077f,2.237f,.036f,steel);
                strip(s*1.175f,1.356f,z+e*(w*.5f-.079f),.081f,.048f,0x594438);
            }
        };
        auto window=[&](float z,float w,bool ad){
            float x=s*1.089f;
            ++id;
            for(float e:{-1.f,1.f}){
                box(s*1.103f,2.077f,z+e*(w*.5f-.036f),.072f,1.228f,.071f,enamel,.074f);
                strip(s*1.148f,2.077f,z+e*(w*.5f-.093f),1.195f,.048f,rubber);
                strip(s*1.148f,2.077f+e*.571f,z,.053f,w-.226f,rubber);
                strip(s*1.153f,2.077f,z+e*(w*.5f-.122f),1.097f,.017f,chrome);
            }
            // Reflect the sky in the upper hopper and leave the seating
            // visible through the lower pane, including across the aisle.
            strip(s*1.131f,2.487f,z,.279f,w-.25f,id%3?0x61747d:0x71838c,.13f);
            box(x,2.334f,z,.113f,.047f,w-.21f,rubber);
            strip(s*1.153f,2.336f,z,.016f,w-.23f,chrome);
            strip(s*1.143f,2.48f,z,.278f,.037f,rubber);
            if(ad){
                float span=w-.191f;
                box(s*1.112f,2.477f,z,.102f,.338f,span,rubber);
                lettering(t,{s*1.17f,2.477f,z-s*.101f},{s,0,0},terminal,span-.202f,.316f);
                lettering(t,{s*1.17f,2.477f,z+s*(span*.5f-.101f)},{s,0,0},route,.202f,.316f);
            }
            strip(s*1.131f,1.564f,z,.081f,w-.251f,0x465153,.138f);
            strip(s*1.131f,2.264f,z,.102f,w-.251f,0x465153,.138f);
            int seed=id+int(s<0)*17+int(terminal[0])%13;
            int count=id%5==0?1:2;
            float facing=(s*z>0?1.f:-1.f);
            for(int i=0;i<count;i++){
                float u=z+(count==1?0:(i-.5f)*.71f);
                box(s*.827f,1.619f,u-.206f*facing,.426f,.302f,.071f,0x704639,.18f);
                V a{s*.61f,1.494f,u},b{s*1.033f,1.494f,u},d{0,0,.174f};
                t.quad(a-d,a+d,b+d,b-d,0x5d3e34,.18f);
                box(s*.827f,1.77f,u-.206f*facing,.394f,.042f,.08f,0x42332f,.13f);
            }
            if(seed%4){
                float u=z+(count==1?0:(seed%3?.356f:-.356f));
                rider(t,{s*.827f,1.404f,u},seed,facing<0?PI:0);
            }
            if(id%2==0)box(s*.616f,1.974f,z-.179f,.032f,1.006f,.032f,0xe8ac45,.3f);
        };
        door(0,1.46f);
        for(float q:{-1.f,1.f}){
            window(1.55f*q,1.64f,false);
            window(3.19f*q,1.64f,false);
            door(5.14f*q,1.42f);
            for(int j=0;j<3;j++)window((6.65f+1.6f*j)*q,1.6f,j==2&&q==s);
            door(11.4f*q,1.5f);
            for(int i=0;i<2;i++){
                float at=(i?8.25f:2.37f)*q,len=i?4.8f:3.28f;
                strip(s*1.152f,1.472f,at,.047f,len,rust);
                strip(s*1.149f,.729f,at,.062f,len,0x56473b);
                strip(s*1.154f,.748f,at,.023f,len,chrome);
                for(int j=-1;j<=1;j++){
                    float panel=at+j*len*.29f;
                    strip(s*1.146f,.57f,panel,.254f,.009f,0xac711e);
                    strip(s*1.146f,1.096f,panel,.661f,.009f,0xc88620);
                    strip(s*1.151f,1.323f,panel+.045f,.055f,.026f,0x694b2e);
                }
            }
        }
        lettering(t,{s*1.149f,1.126f,8.912f*s},{s,0,0},U"BUDAPEST",.932f,.132f,enamel,.17f,false);
        lettering(t,{s*1.149f,1.126f,-9.357f*s},{s,0,0},fleet,.424f,.166f,rubber,0,false);
    }
    for(float s:{-1.f,1.f}){
        // Local +Z is the leading end. Recess the glass and round the
        // shoulders where the tapered cab sweeps into the front.
        auto pos=[&](float x,float y,float z){return V{x*s,y,z*s};};
        auto block=[&](float x,float y,float z,float w,float h,float l,C c,float g=0.f){
            t.box(pos(x,y,z),{w,h,l},c,g);
        };
        auto plate=[&](float x,float y,float z,float w,float h,C c,float g=0.f){
            V p=pos(x,y,z),a{s*w*.5f,0,0},b{0,h*.5f,0};
            t.quad(p-a-b,p+a-b,p+a+b,p-a+b,c,g);
        };
        auto shell=[&](float y,float h,C c,float g,bool windows=false){
            V a=pos(1.14f,y,12.15f),b=pos(1.031f,y,12.913f);
            V r=pos(.989f,y,12.978f),d=pos(.913f,y,13.f),up{0,h,0};
            for(float q:{-1.f,1.f}){
                auto side=[&](V p,V end){
                    p.x*=q;end.x*=q;
                    if(q>0)t.quad(end,p,p+up,end+up,c,g);
                    else t.quad(p,end,end+up,p+up,c,g);
                };
                if(!windows)side(a,b);
                side(b,r);side(r,d);
            }
            V e=d;e.x*=-1;
            if(!windows)t.quad(e,d,d+up,e+up,c,g);
        };
        shell(.386f,1.079f,yellow,.083f);
        shell(1.465f,1.525f,enamel,.067f,true);
        for(float q:{-1.f,1.f}){
            auto rail=[&](float y,float end,float w,C c){
                t.beam(pos(q*1.139f,y,12.15f),pos(q*1.024f,end,12.922f),w,c);
            };
            rail(.737f,.737f,.052f,steel);
            rail(1.481f,1.481f,.057f,rust);
            rail(1.535f,1.535f,.052f,rubber);
            rail(2.081f,2.081f,.028f,steel);
            V pane=pos(1.115f*q,2.092f,12.217f),end=pos(1.018f*q,2.092f,12.892f);
            V head{0,.555f,0};
            t.quad(pane,end,end+head,pane+head,0x465153,.143f);
            V sill{0,-.627f,0};
            t.quad(pane+sill,end+sill,end+sill+V{0,.066f,0},pane+sill+V{0,.066f,0},rust);
            rail(2.646f,2.646f,.069f,rubber);
            rail(2.975f,2.975f,.049f,steel);
            V a=pos(1.14f*q,2.657f,12.15f),b=pos(1.031f*q,2.657f,12.913f),c{0,.333f,0};
            t.quad(a,b,b+c,a+c,enamel,.08f);
            block(.981f*q,2.07f,12.874f,.065f,1.182f,.102f,rubber);
            block(1.109f*q,2.061f,12.218f,.068f,1.187f,.096f,rubber);
            block(.9f*q,2.076f,12.976f,.059f,1.19f,.056f,rubber);
            for(float d:{-1.f,1.f})
                t.beam(pos(.812f*q,2.076f+d*.568f,12.981f),
                       pos(.9f*q,2.076f+d*.475f,12.981f),.047f,rubber);
            // Side mirror hung from the drip rail.
            t.beam(pos(1.01f*q,2.831f,12.842f),pos(1.295f*q,2.697f,12.606f),.034f,rubber);
            block(q*1.295f,2.464f,12.606f,.043f,.464f,.042f,rubber);
            block(q*1.295f,2.329f,12.603f,.151f,.285f,.083f,rubber);
            block(q*1.295f,2.329f,12.555f,.129f,.254f,.016f,0x71838c,.12f);
        }
        block(0,2.824f,12.87f,1.843f,.329f,.258f,enamel,.088f);
        block(0,2.981f,12.511f,2.078f,.091f,.753f,enamel);
        block(0,3.022f,12.526f,1.954f,.142f,.804f,chrome);
        block(0,3.15f,12.316f,1.7f,.149f,.332f,grey);
        block(0,1.483f,12.947f,1.855f,.041f,.098f,enamel);
        block(0,1.531f,12.968f,1.824f,.054f,.072f,rubber);
        block(0,2.634f,12.962f,1.83f,.062f,.079f,rubber);
        // Interior partition and timber instrument desk behind the wiper.
        block(0,2.073f,12.174f,2.139f,1.226f,.042f,0x39484e,.12f);
        for(float q:{-1.f,1.f})block(.629f*q,2.063f,12.207f,.037f,1.21f,.038f,0x857963,.12f);
        block(0,1.424f,12.586f,1.992f,.088f,.873f,0x544034,.18f);
        block(0,1.536f,12.789f,1.787f,.173f,.254f,0x9b7654,.24f);
        block(.163f,1.646f,12.756f,.747f,.059f,.16f,0x373a3a);
        block(.164f,1.759f,12.261f,.422f,.488f,.113f,0x33343a);
        if(s>0)rider(t,pos(.16f,1.398f,12.379f),12,0,true);
        // Side-lit destination blind and offset number box. Inset the sign
        // into the cab behind the wiper, just above the driver's eyes.
        block(0,2.46f,12.875f,1.739f,.371f,.072f,0x44423b,.11f);
        lettering(t,pos(-.058f,2.451f,12.923f),{0,0,s},terminal,1.585f,.314f);
        block(-.478f,2.917f,12.958f,.711f,.466f,.238f,enamel,.096f);
        plate(-.478f,2.917f,13.084f,.638f,.409f,rubber);
        if(classic){
            constexpr V two[]={{-.594f,2.994f,0},{-.562f,3.048f,0},{-.493f,3.067f,0},
                {-.417f,3.05f,0},{-.388f,2.994f,0},{-.409f,2.94f,0},
                {-.598f,2.78f,0},{-.361f,2.78f,0}};
            for(int j=1;j<8;j++)
                t.beam(pos(two[j-1].x,two[j-1].y,13.109f),pos(two[j].x,two[j].y,13.109f),
                       .041f,0xffb13a,1.84f);
        }else lettering(t,pos(-.478f,2.917f,13.095f),{0,0,s},route,.479f,.395f,0xffb13a,1.84f,false);
        plate(.452f,2.816f,13.012f,.475f,.159f,chrome);
        for(int j=0;j<5;j++)plate(.452f,2.76f+j*.028f,13.021f,.427f,.012f,steel);
        // Park the parallel wiper linkage clear of the illuminated type.
        for(float d:{0.f,.037f}){
            t.beam(pos(.41f+d,2.702f,13.024f),pos(.718f+d,2.613f,13.024f),.018f,rubber);
            t.beam(pos(.718f+d,2.613f,13.024f),pos(.798f+d,2.226f,13.024f),.018f,rubber);
        }
        t.beam(pos(.838f,2.441f,13.046f),pos(.744f,1.627f,13.046f),.023f,rubber);
        lettering(t,pos(0,1.298f,13.008f),{0,0,s},fleet,.578f,.191f,0x583a25,0,false);
        lettering(t,pos(-.564f,1.115f,13.007f),{0,0,s},U"BUDAPEST",.469f,.089f,enamel,.2f,false);
        lettering(t,pos(.525f,1.114f,13.007f),{0,0,s},U"BKK",.166f,.073f,enamel,.19f,false);
        for(int j=-1;j<=1;j++)plate(.687f,1.113f+j*.012f,13.008f,.151f,.008f,enamel,.19f);
        auto lens=[&](float x,float y,float z,float r,float depth,C c,float g=0.f){
            t.rod(pos(x,y,z),pos(x,y,z+depth),r,r>.1f?16:9,c,g);
        };
        for(float q:{-1.f,1.f}){
            lens(q*.771f,1.282f,12.99f,.069f,.042f,0x652d19);
            lens(q*.771f,1.282f,13.029f,.05f,.023f,s<0?0xf12717:0xbc4919,s<0?2.56f:.03f);
            plate(q*.779f-.012f,1.298f,13.06f,.024f,.014f,0xfdb980,.33f);
        }
        lens(0,.912f,12.992f,.146f,.057f,0x463934);
        lens(0,.912f,13.045f,.137f,.032f,chrome);
        lens(0,.912f,13.072f,.113f,.018f,s>0?0xffefcc:0x6e716c,s>0?3.95f:0);
        lens(0,.912f,13.086f,.069f,.01f,s>0?0xfffcde:0x454443,s>0?5.f:0);
        block(0,.724f,13.019f,1.976f,.059f,.065f,steel);
        plate(0,.736f,13.059f,1.974f,.021f,chrome);
        block(0,.482f,13.015f,1.871f,.18f,.071f,0x4e3828);
        block(0,.486f,13.053f,1.791f,.143f,.042f,enamel,.096f);
        lens(0,.637f,12.997f,.047f,.062f,0xa92519,s<0?1.97f:0);
        block(0,.342f,12.709f,1.998f,.105f,.66f,rubber);
        block(0,.306f,13.189f,.088f,.125f,.752f,steel);
        lens(0,.304f,13.438f,.148f,.172f,0x685849);
        lens(0,.304f,13.601f,.066f,.018f,0x272423);
    }
    // KCSV7 single-arm pantograph. Twin upper links return over the pivot.
    box(0,3.532f,0,1.247f,.151f,1.774f,0x615451);
    V base{0,3.651f,-.413f},elbow{0,4.62f,1.267f};
    t.beam(base,elbow,.096f,0x87352c);
    t.rod(base-V{.373f,0,0},base+V{.373f,0,0},.076f,8,steel);
    t.rod(elbow-V{.294f,0,0},elbow+V{.294f,0,0},.064f,8,steel);
    for(float q:{-1.f,1.f}){
        V knee=elbow+V{q*.229f,0,0},top{q*.381f,wire-.112f,0};
        t.beam(knee,top,.048f,0x79342a);
        t.beam(lerp(knee,top,.159f),base+V{q*.259f,0,.401f},.029f,0x5c4642);
        box(q*.381f,wire-.094f,0,.051f,.121f,.401f,steel);
        for(float s:{-1.f,1.f})
            t.beam({q*.743f,wire-.027f,s*.167f},{q*.956f,wire-.203f,s*.167f},.039f,rubber);
        box(0,wire-.025f,q*.167f,1.52f,.05f,.064f,rubber);
    }
    return t;
}
} // namespace trams

inline void addTram(Mesh& m, V pos, float yaw) {
    static const Mesh north=trams::ganz(U"2",U"JÁSZAI MARI TÉR",5.7f),
                      south=trams::ganz(U"2",U"KÖZVÁGÓHÍD",5.7f);
    m.append(cosf(yaw)<0?north:south,pos,yaw);
}

inline const Mesh& funicularPart(bool track){
    constexpr float grade=47.4f/82.f;
    constexpr C metal=0x274342,oak=0x80361d,cream=0xf5d79f,gilt=0xf3b24c,iron=0x24272a;
    static const Mesh line=[]{
        Mesh f;
        auto point=[](float s,float z,float h=0){return V{-302+s,59-grade*s+h,51+z};};
        auto strip=[&](float z,float h,float w,C color){
            f.beam(point(0,z,h),point(82,z,h),w,color);
        };
        for(int i=0;i<=88;i++)f.beam(point(i*82.f/88,-4.22f,.145f),point(i*82.f/88,4.22f,.145f),.25f,0x514033);
        for(float s:{-1.f,1.f}){
            for(float q:{-1.f,1.f})strip(s*2.19f+q*.752f,.312f,.163f,0x948377);
            strip(s*2.19f,.368f,.101f,iron);
            strip(s*4.64f,.181f,.638f,0xa26747);
            strip(s*4.62f,1.37f,.12f,metal);
            for(int i=0;i<=41;i++) f.beam(point(i*2,s*4.62f,.392f),point(i*2,s*4.62f,1.4f),.091f,metal);
        }
        for(float offset:{21.f,60.f}){
            // The narrow green footbridges crossing the incline.
            V o=point(offset,0,6.31f);
            f.box(o,{2.19f,.39f,11.16f},metal);
            for(float q:{-1.f,1.f}){
                f.box(o+V{0,-3.3f,q*5.09f},{2.2f,6.67f,.96f},0x92634a);
                f.box(o+V{q,1.3f,0},{.12f,.12f,11.03f},metal);
                for(int j=-5;j<=5;j++)f.beam(o+V{q,0,float(j)},o+V{q,1.3f,float(j)},.095f,metal);
                for(float s:{-1.f,1.f}){
                    V p=o+V{q,.11f,s*4.93f};
                    f.beam(p,p+V{0,2.32f,0},.151f,metal);
                    f.sphere(p+V{0,2.49f,0},{.27f,.32f,.27f},6,4,cream,2.21f);
                }
            }
        }
        for(float offset:{0.f,82.f}){
            V o=point(offset,0);
            float direction=offset>0?-1.f:1.f;
            float h=direction>0?5.99f:9.31f;
            for(float s:{-1.f,1.f}){
                for(float x:{.12f,3.1f,6.11f}){
                    V base=point(offset+direction*x,s*4.71f);
                    f.beam(base,o+V{x*direction,h,s*4.71f},.34f,metal);
                }
                V ridge=o+V{-1.9f*direction,h+1.86f,0},edge=o+V{-1.9f*direction,h,5.79f*s},run{8.71f*direction,0,0};
                f.quad(ridge,edge,edge+run,ridge+run,0x588481);
                f.beam(edge,edge+run,.27f,cream);
                for(float u:{0.f,1.f}){
                    f.beam(edge+run*u,ridge+run*u,.24f,metal);
                    f.beam(edge+run*u,edge+run*u+V{0,0,-5.79f*s},.21f,metal);
                }
                f.beam(o+V{0,h-.35f,4.43f*s},o+V{5.99f*direction,h-.35f,4.43f*s},.124f,cream,1.4f);
            }
        }
        return f;
    }();
    static const Mesh coach=[]{
        Mesh car;
        constexpr float length=2.36f;
        for(int i=-1;i<=1;i++){
            V p{i*length,-grade*length*i,0};
            auto part=[&](float x,float y,float z,float w,float h,float d,C c,float g=0.f){
                car.box(p+V{x,y,z},{w,h,d},c,g);
            };
            part(0,1.17f,0,2.34f,.386f,3.12f,iron);
            part(0,1.766f,0,2.349f,.834f,3.25f,oak,.091f);
            part(0,2.85f,0,1.262f,1.389f,1.56f,0x4e4740,.34f);
            part(0,3.631f,0,2.359f,.211f,3.22f,oak);
            part(0,3.781f,0,2.46f,.123f,3.55f,0xb1b0ae);
            part(0,3.897f,0,2.46f,.12f,2.2f,0xdad4c3);
            for(float s:{-1.f,1.f}){
                part(0,2.159f,s*1.621f,2.36f,.062f,.075f,gilt,.24f);
                part(0,1.471f,s*1.621f,2.36f,.062f,.075f,gilt,.22f);
                part(0,3.527f,s*1.621f,2.36f,.062f,.075f,gilt,.19f);
                for(float x:{-1.102f,0.f,1.102f})part(x,2.854f,s*1.564f,.147f,1.42f,.146f,oak,.086f);
                part(.92f,1.83f,s*1.621f,.059f,.695f,.078f,gilt,.21f);
                int seed=13+i*5+int(s);
                trams::rider(car,p+V{.68f*s,1.995f,s*1.10f},seed,.5f*PI*s);
                trams::rider(car,p+V{-.62f*s,2.074f,s*1.07f},seed+3,.5f*PI);
                part(0,3.387f,s*1.564f,2.19f,.213f,.035f,0x646c68,.18f);
                if((i>0&&s>0)||(i<0&&s<0)){
                    trams::rider(car,p+V{.87f*s,2.014f,.19f},seed+7,s*.5f*PI);
                    for(float edge:{-1.f,1.f})part(1.138f*s,2.854f,edge*1.514f,.163f,1.42f,.109f,oak);
                    part(1.123f*s,3.387f,0,.035f,.213f,3.08f,0x626e72,.18f);
                    for(int j=-1;j<=1;j++){
                        part(1.141f*s,2.854f,float(j),.178f,1.47f,.121f,oak,.12f);
                        part(1.189f*s,1.81f,j+.473f,.068f,.739f,.059f,gilt,.25f);
                        part(1.189f*s,1.81f,j-.473f,.068f,.739f,.059f,gilt,.25f);
                    }
                    for(float y:{1.46f,2.15f,2.43f,3.536f})part(1.195f*s,y,0,.087f,.065f,3.168f,gilt,.26f);
                    car.sphere(p+V{1.28f*s,1.704f,0},{.235f,.235f,.235f},8,4,cream,2.44f);
                }
            }
        }
        for(float s:{-1.f,1.f}){
            car.beam({-3.48f,3.176f,s*.752f},{3.48f,3.176f-grade*6.96f,s*.752f},.43f,iron);
            for(float x:{-2.82f,2.82f}){
                V center{x,.711f-x*grade,s*.752f};
                car.rod(center-V{0,0,.115f},center+V{0,0,.115f},.321f,9,iron);
            }
        }
        return car;
    }();
    return track?line:coach;
}
inline void addFunicular(Mesh& m,float seconds){
    constexpr float grade=47.4f/82.f;
    m.append(funicularPart(true));
    const Mesh& coach=funicularPart(false);
    float phase=std::clamp(1.18f*cosf((seconds+18.4f)*(2*PI/85.f)),-1.f,1.f);
    for(float side:{-1.f,1.f}){
        float s=41+side*37.33f*phase;
        m.append(coach,{-302+s,59-grade*s,51+side*2.19f});
    }
}
} // namespace scene
