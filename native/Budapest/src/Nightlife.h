#pragma once
#include "Geometry.h"
#include "Foliage.h"
#include "People.h"

namespace scene {
namespace evening {
constexpr V ship{-168,9.4f,2843},garden{1104,9.18f,400},up{0,1,0};
constexpr C black=0x181c25,white=0xeee8d7,iron=0x39444c,wood=0x895333,teal=0x248478,
            rose=0xf62d65,honey=0xffad44,ice=0x479eee,plum=0x8051ed;
constexpr C paint[]={0xb74038,0x397e84,0x299282,0xf49a44,0x864768,0xe5b23c,0x589439,0x745658};
constexpr C skin[]={0xc5855c,0x8c5339,0xe4a779,0xe6b48e,0xa36447,0x6f422d};
struct Studio {
    Mesh& m;
    unsigned seed=3822;
    float rnd(){seed=seed*1664525u+1013904223u;return float(seed>>8)/16777216.f;}
    C color(){return paint[int(rnd()*8)];}
    void box(V p,float w,float h,float d,C c,float g=0,float yaw=0){
        m.box(p,{w,h,d},c,g,yaw);
    }
    // Letter strokes in a local display plane. A matching tube makes the sign
    // readable from the walkways as well as from across the Danube.
    void sign(V o,float yaw,const char* word,float size,C c){
        V u=yawed({1,0,0},yaw);
        int n=0;while(word[n])n++;
        for(int j=0;j<n;j++){
            V p=o+u*((j-(n-1)*.5f)*size*.87f);
            auto line=[&](float x,float y,float w,float h){
                m.beam(p+(u*x+up*y)*size,p+(u*w+up*h)*size,.094f*size,c,1.46f);
            };
            int mask=0;
            switch(word[j]){
                case 'A':line(-.306f,0,0,1);line(0,1,.306f,0);line(-.181f,.418f,.181f,.418f);break;
                case '3':mask=31;break;
                case '8':mask=127;break;
                case 'S':mask=93;break;
                case 'Z':mask=17;line(-.295f,0,.295f,1);break;
                case 'I':mask=17;line(0,0,0,1);break;
                case 'M':mask=106;line(-.3f,1,0,.54f);line(.3f,1,0,.54f);break;
                case 'P':mask=103;break;
                case 'L':mask=112;break;
                case 'K':mask=96;line(-.3f,.44f,.285f,1);line(-.173f,.55f,.3f,0);break;
                case 'E':mask=117;break;
                case 'R':mask=103;line(0,.5f,.3f,0);break;
                case 'T':mask=1;line(0,0,0,1);break;
            }
            if(mask&1)line(-.3f,1,.3f,1);
            if(mask&2)line(.3f,1,.3f,.5f);
            if(mask&4)line(-.3f,.5f,.3f,.5f);
            if(mask&8)line(.3f,.5f,.3f,0);
            if(mask&16)line(-.3f,0,.3f,0);
            if(mask&32)line(-.3f,.5f,-.3f,0);
            if(mask&64)line(-.3f,1,-.3f,.5f);
        }
    }
    void festoon(V a,V b,float sag,int steps,bool rainbow){
        V prev=a;
        for(int i=1;i<=steps;i++){
            float u=float(i)/steps;
            V p=lerp(a,b,u)-up*(4*u*(1-u)*sag);
            m.beam(prev,p,.026f,black);
            if(i<steps){
                C c=rainbow&&i%4!=0?(i%3==0?ice:i%3==1?rose:honey):0xffbc70;
                m.cyl(p-up*.084f,.051f,.047f,.097f,5,iron,.06f);
                m.sphere(p-up*.162f,{.081f,.108f,.081f},6,3,c,1.17f);
            }
            prev=p;
        }
    }
    void rail(V a,V b,int count,C c){
        for(float h:{.54f,1.11f})m.beam(a+up*h,b+up*h,.062f,c,.075f);
        for(int j=0;j<=count;j++){
            V p=lerp(a,b,float(j)/count);
            m.beam(p,p+up*1.14f,.076f,c);
        }
    }
    void guest(V p,float yaw,int id,float time,bool sitting){
        people::draw(m,p,yaw,id,time,sitting?people::Pose::Seat:people::Pose::Dance);
    }
    void table(V p,int id,bool guests){
        float a=rnd()*3;
        m.cyl(p,.26f,.076f,.73f,7,iron,.066f);
        m.cyl(p+up*.73f,.604f,.604f,.079f,10,id%2?wood:color(),.21f);
        for(int j=0;j<3;j++){
            V q=p+yawed({0,0,.36f},a+j*2.09f)+up*.81f;
            m.cyl(q,.069f,.085f,.213f,6,j%2?0xbd6328:0x649c8b,.26f);
            m.cyl(q+up*.213f,.079f,.079f,.021f,6,0xffde9c,.9f);
        }
        for(int j=0;j<3;j++){
            float yaw=a+j*2.094f;
            V chair=p+yawed({0,0,-1.01f},yaw);
            C c=color();
            m.cyl(chair,.155f,.066f,.436f,5,iron);
            box(chair+up*.439f,.516f,.079f,.491f,c,.2f,yaw);
            box(chair+yawed({0,.661f,-.235f},yaw),.474f,.386f,.08f,c,.16f,yaw);
            if(guests&&j!=2)guest(chair,yaw,id*4+j,0,true);
        }
    }
    // A folded blade catches light along the midrib and droops at its tip.
    void leaf(V root,V tip,V span,float arch,C c,float light){
        V mid=lerp(root,tip,.48f)+up*arch;
        V ridge=mid+up*(.41f*length(span));
        m.quad(root,mid-span,tip,ridge,c,light);
        m.quad(root,ridge,tip,mid+span,c,light*.57f);
    }
    void plant(V p,float h){
        m.cyl(p,h*.132f,h*.178f,h*.28f,10,0x915037,.10f);
        V base=p+up*(h*.28f);
        m.cyl(base-up*(h*.024f),h*.193f,h*.193f,h*.037f,10,0xb06a44,.15f);
        m.cyl(base,h*.174f,h*.174f,h*.014f,10,0x39281f);
        shrub(m,base,h*.28f,h*.46f,seed);
        constexpr C green[]={0x3c8753,0x529c54,0x83ae48,0x377a51};
        for(int j=0;j<9;j++){
            float a=j*2.4f+rnd()*.48f,lift=.14f+.51f*rnd();
            V out=yawed({0,0,h},a),side=yawed({h,0,0},a);
            V tip=base+up*(lift*h)+out*(.55f-.49f*lift);
            V elbow=lerp(base,tip,.43f)+up*(.14f*h);
            m.beam(base,elbow,h*.009f,0x476b35,.16f);
            leaf(elbow,tip,side*.071f,h*.083f,green[j%4],.36f);
            for(float s:{-1.f,1.f})
                leaf(elbow,lerp(elbow,tip,.64f)+side*(.131f*s)-up*(.11f*h),
                     (out-side*s)*.031f,h*.049f,green[(j+1)%4],.27f);
        }
    }
    void bar(V p,float yaw,float span){
        auto at=[&](float x,float y,float z){return p+yawed({x,y,z},yaw);};
        auto part=[&](float y,float z,float w,float h,float d,C c,float g=0.f){
            box(at(0,y,z),w,h,d,c,g,yaw);
        };
        part(.523f,.09f,span,1.045f,.675f,wood,.12f);
        part(1.09f,.135f,span+.33f,.128f,.97f,0xca8842,.21f);
        part(.94f,.446f,span,.041f,.069f,honey,.93f);
        part(1.6f,-1.66f,span,3.2f,.24f,0x462f26,.09f);
        part(3.34f,-.64f,span+.41f,.28f,2.67f,0x6e432b,.17f);
        for(float s:{-1.f,1.f})box(at(s*(span*.5f-.11f),1.63f,.183f),.18f,3.26f,.18f,iron,.17f,yaw);
        for(int j=0;j<3;j++){
            float y=1.23f+.625f*j;
            part(y,-1.39f,span,.085f,.532f,wood,.15f);
            part(y+.054f,-1.39f,span-.149f,.056f,.25f,j==1?rose:honey,.89f);
            for(int i=0;i<28;i++){
                float h=.17f+rnd()*.151f;
                V q=at((i-13.5f)*span/29,y+.098f,-1.23f);
                C c=color();
                m.cyl(q,.052f,.052f,h*.77f,6,c,.29f);
                m.cyl(q+up*(h*.77f),.052f,.021f,h*.23f,6,c,.29f);
                m.cyl(q+up*h,.021f,.021f,.081f,6,c,.29f);
                m.cyl(q+up*(h*.18f),.055f,.055f,h*.38f,6,i%3?0xdac49a:0x583635,.23f);
                m.cyl(q+up*(h+.081f),.024f,.024f,.016f,6,iron,.27f);
            }
        }
        for(int i=0;i<6;i++){
            V seat=at((i-2.5f)*span/6.37f,0,1.06f);
            m.cyl(seat,.17f,.055f,.72f,6,iron);
            m.cyl(seat+up*.71f,.236f,.236f,.123f,8,color(),.18f);
            if(i%2==0){
                guest(seat+up*.242f,yaw+PI+.21f,i+22,0,true);
                m.cyl(at((i-2.5f)*span/6.37f,1.15f,.44f),.076f,.085f,.23f,7,honey,.64f);
            }
        }
        // Brass taps, drip trays and worn timber counter fronts.
        for(float s:{-1.f,1.f}){
            float x=s*span*.25f;
            box(at(x,1.163f,.16f),.65f,.022f,.36f,iron,.23f,yaw);
            m.cyl(at(x,1.16f,.06f),.043f,.043f,.47f,8,0xc88739,.27f);
            m.rod(at(x-.29f,1.63f,.06f),at(x+.29f,1.63f,.06f),.052f,8,0xc88739,.32f);
            for(int j=-1;j<=1;j++){
                V q=at(x+j*.186f,1.63f,.06f);
                m.beam(q,q+up*.161f,.03f,iron,.29f);
                m.sphere(q+up*.16f,{.05f,.073f,.05f},6,4,j?black:white,.21f);
                m.beam(q,at(x+j*.186f,1.54f,-.074f),.028f,iron,.32f);
            }
        }
        for(int j=0;j<44;j++)
            box(at((j-21.5f)*span/44,.46f,.44f),span/46,.91f,.03f,j%3?0x70442e:0x4b322b,.12f,yaw);
        guest(at(.41f,0,-.74f),yaw,29,0,false);
        for(int i=0;i<4;i++){
            V p0=at((i-1.5f)*span*.22f,2.58f,.26f);
            m.beam(p0,p0+up*.641f,.032f,iron);
            m.cyl(p0-up*.166f,.233f,.094f,.216f,9,0x996337,.31f);
            m.sphere(p0-up*.196f,{.119f,.123f,.119f},6,4,0xffbb64,1.27f);
        }
    }
    void booth(V p,bool boat){
        // Two flight cases with aluminum edging, recessed handles and latches.
        for(float s:{-1.f,1.f}){
            V t=p+V{s*.575f,0,.32f};
            for(float x:{-.42f,.42f})for(float z:{-.21f,.21f})
                m.cyl(t+V{x,0,z},.069f,.069f,.11f,7,black);
            box(t+up*.48f,1.14f,.76f,.69f,boat?0x242031:0x523524,.08f);
            for(float y:{.116f,.72f,.85f})box(t+up*y,1.15f,.029f,.712f,iron,.24f);
            for(float x:{-.55f,.55f}){
                box(t+V{x,.48f,.35f},.034f,.75f,.038f,iron,.26f);
                box(t+V{x*.71f,.72f,.36f},.087f,.117f,.028f,0x8c8c90,.18f);
            }
            box(t+V{0,.44f,.35f},.29f,.14f,.02f,black);
            box(t+V{0,.44f,.37f},.22f,.025f,.02f,iron,.24f);
            V deck=p+V{s*.43f,.88f,.22f};
            box(deck,.4f,.095f,.48f,black,.16f);
            m.cyl(deck+up*.046f,.113f,.113f,.022f,20,ice,.76f);
            m.cyl(deck+up*.067f,.1f,.1f,.01f,20,iron);
            box(deck+V{0,.061f,.169f},.173f,.035f,.086f,ice,.67f);
            for(int i=0;i<5;i++)box(deck+V{.15f,.056f,(i-2)*.063f},.03f,.02f,.03f,i?rose:honey,.91f);
        }
        box(p+V{0,.905f,.211f},.43f,.09f,.45f,black);
        for(int i=-2;i<=2;i++)for(int j=0;j<6;j++)
            m.cyl(p+V{i*.076f,.951f,.05f+j*.064f},.014f,.014f,.024f,6,j%2?iron:honey,.38f);
        // Monitor laptop, headphones and loose patch leads.
        box(p+V{.83f,.883f,.22f},.34f,.025f,.24f,iron);
        box(p+V{.83f,1.014f,.34f},.34f,.25f,.023f,0x81828c,.18f);
        box(p+V{.83f,1.014f,.356f},.055f,.048f,.01f,white,.44f);
        people::draw(m,p-V{0,0,.191f},0,12,0,people::Pose::Rest);
        for(float s:{-1.f,1.f}){
            V ear=p+V{s*.103f,1.638f,-.138f};
            m.sphere(ear,{.037f,.067f,.056f},8,6,black,.13f);
            m.beam(ear,ear+up*.124f,.026f,iron,.26f);
            m.beam(ear+up*.124f,p+V{0,1.793f,-.138f},.026f,iron,.26f);
            for(int j=0;j<3;j++){
                V prev=p+V{s*(.32f+j*.06f),.94f,.463f};
                for(int i=1;i<=16;i++){
                    float u=i/16.f;
                    V q=prev;
                    q.x=p.x+s*(.32f+j*.06f+.57f*u);
                    q.y=p.y+.94f-(.19f+j*.088f)*sinf(PI*u);
                    q.z=p.z+.463f+.32f*sinf(PI*u);
                    q.y=std::max(q.y,q.z<p.z+.68f?p.y+.88f:p.y);
                    m.beam(prev,q,.014f,j==1?0x973442:black);
                    prev=q;
                }
            }
        }
    }
    void stage(V p,bool boat){
        box(p+up*.313f,11.6f,.626f,4.69f,0x121018,.03f);
        box(p+V{0,3.21f,-2.19f},11.42f,5.4f,.239f,0x18101f,.04f);
        // Gathered velvet with alternating folds under the back lights.
        for(int i=0;i<84;i++){
            V a=p+V{(i-42)*.135f,.62f,-2.06f+(i%2)*.13f};
            V b=a+V{.135f,0,i%2?-.13f:.13f};
            float edge=fabsf(i-41.5f)/42;
            C velvet=boat?0x292055:0x621a2a;
            C spill=boat?(i<42?0x973e9f:0x364cba):0xa44028;
            float fold=i%2?.48f:1.f;
            auto curtain=[&](V q,float y){
                return Vertex{q+up*y,y==0?spill:velvet,norm(cross(b-a,up)),
                              fold*(y==0?.16f+.44f*edge:.18f)};
            };
            Vertex l=curtain(a,0),r=curtain(b,0),tl=curtain(a,5.26f),tr=curtain(b,5.26f);
            m.v.insert(m.v.end(),{l,r,tr,l,tr,tl});
        }
        sign(p+V{0,3.06f,-1.83f},0,boat?"A38":"SZIMPLA KERT",boat?1.06f:.47f,boat?0xffb9ac:honey);
        if(!boat){
            // Salvaged frames, torn flyers and hand-painted zigzags on the side flats.
            for(float side:{-1.f,1.f}){
                V origin=p+V{side*4.03f,.7f,-1.765f};
                box(origin+up*1.98f,2.36f,3.92f,.14f,0x5e3528,.21f);
                for(int j=0;j<55;j++){
                    float angle=.21f*sinf(j*13.7f);
                    V center=origin+V{.91f*sinf(j*11.73f),.37f+3.23f*(.5f+.5f*cosf(3.27f*j)),.084f+j*.003f};
                    V u=V{cosf(angle),sinf(angle),0}*(.12f+.052f*(j%3));
                    V v=V{-sinf(angle),cosf(angle),0}*(.16f+.064f*(j%4));
                    V offset{0,0,.001f};
                    C ink=paint[(j*5+int(side)+8)%8];
                    m.quad(center-u-v,center+u-v*.89f,center+u+v,center-u+v,ink,.31f);
                    V line=center+v*.62f+offset;
                    m.quad(line-u*.8f,line+u*.8f,line+u*.8f+v*.17f,line-u*.8f+v*.17f,white,.35f);
                    V motif=center-v*.13f+offset;
                    m.tri(motif-u*.75f,motif+u*.75f,motif+v*.63f,black,.17f);
                }
                for(int j=0;j<34;j++){
                    auto stroke=[&](float i){return origin+V{.86f*sinf(.53f*i)*side,
                        .5f+i*.084f+.31f*cosf(i*1.43f),.29f};};
                    m.beam(stroke(j),stroke(j+1),.047f,j%8<5?0xeab369:0x583e42,.36f);
                }
            }
        }
        booth(p+up*.63f,boat);
        for(float s:{-1.f,1.f}){
            // Flown arrays above paired bass cabinets, steel suspension and front wedges.
            V stack=p+V{4.48f*s,.63f,1.21f};
            for(int i=0;i<2;i++){
                V q=stack+up*(.32f+.65f*i);
                box(q,1.13f,.64f,.79f,black,.065f);
                for(float x:{-.267f,.267f}){
                    V d=q+V{x,0,.402f};
                    m.rod(d,d+V{0,0,.012f},.231f,18,iron,.16f);
                    m.rod(d,d+V{0,0,.021f},.204f,18,0x0c0d13,.08f);
                }
                for(int k=-11;k<=11;k++)box(q+V{k*.045f,0,.434f},.013f,.55f,.019f,0x292734,.19f);
            }
            for(float x:{-.33f,.33f})m.beam(stack+V{x,3.58f,0},stack+V{x,5.41f,0},.034f,iron);
            for(int i=0;i<6;i++){
                V t=stack+V{0,2.29f+i*.241f,.012f*i*(5-i)};
                box(t,.83f,.234f,.475f,black,.05f);
                box(t+V{0,0,.242f},.77f,.19f,.01f,0x33313c,.12f);
                box(t+V{0,-.034f,.252f},.056f,.036f,.012f,white,.25f);
            }
            V wedge=p+V{1.69f*s,.81f,1.91f};
            m.prism(wedge,{.34f,0,0},{0,.12f,-.08f},{0,.13f,.195f},black,.09f);
            V mic=p+V{2.41f*s,.63f,1.16f};
            for(int i=0;i<3;i++)m.beam(mic+up*.19f,mic+yawed({0,0,.312f},i*2.094f),.028f,iron,.17f);
            m.beam(mic,mic+up*1.32f,.026f,iron,.23f);
            V boom=mic+V{-.42f*s,1.57f,0};
            m.beam(mic+up*1.32f,boom,.024f,iron,.23f);
            m.rod(boom,boom+V{0,.025f,-.169f},.029f,8,black);
            m.sphere(boom+V{0,.025f,-.169f},{.042f,.042f,.042f},7,4,iron,.21f);
            for(float x:{5.09f,5.51f}){
                box(p+V{s*x,3.3f,1.31f},.073f,5.43f,.075f,iron,.18f);
                box(p+V{s*x,3.49f,-1.83f},.043f,4.72f,.061f,boat?plum:honey,.79f);
            }
            for(int i=0;i<9;i++){
                V a=p+V{s*(i%2?5.09f:5.51f),.63f+i*.59f,1.31f};
                m.beam(a,a+V{s*(i%2?.42f:-.42f),.59f,0},.043f,iron,.13f);
            }
            for(int i=0;i<5;i++){
                V lamp=p+V{s*(1.86f+i*.65f),.67f,-1.53f};
                m.rod(lamp,lamp+up*.21f,.131f,9,iron,.18f);
                m.cyl(lamp+up*.21f,.113f,.113f,.022f,9,boat?plum:honey,1.52f);
            }
        }
        for(float z:{1.31f,-2.22f}){
            for(float y:{5.84f,6.12f})box(p+V{0,y,z},11.41f,.067f,.07f,iron,.22f);
            for(int i=0;i<36;i++){
                V q=p+V{(i-18)*.316f,i%2?5.84f:6.12f,z};
                m.beam(q,q+V{.316f,i%2?.28f:-.28f,0},.032f,iron,.21f);
            }
        }
        box(p+V{0,6.23f,-.45f},11.92f,.117f,4.32f,boat?0x30303b:0x573027,.06f);
        for(int i=-4;i<=4;i++)box(p+V{i*1.23f,.5f,2.36f},.37f,.024f,.04f,boat?plum:honey,.63f);
    }
    void a38(){
        constexpr V o{-168,0,2860};
        auto at=[&](float x,float y,float z){return o+V{x,y,z};};
        // The long converted freight hull tapers into a flared bow.
        constexpr float z[]={-43,-40,-35,-31,28,37,41,43};
        constexpr float beam[]={.62f,4.28f,8.16f,9.51f,9.51f,8.68f,6.75f,2.13f};
        for(float s:{-1.f,1.f}){
            for(int i=0;i<7;i++){
                auto edge=[&](int j,float h,float w){return at(s*beam[j]*w,h,z[j]);};
                m.quad(edge(i,-.52f,.74f),edge(i+1,-.52f,.74f),edge(i+1,2.93f,1),edge(i,2.93f,1),0x162d43,.066f);
                m.quad(edge(i,2.93f,1),edge(i+1,2.93f,1),edge(i+1,4.05f,1),edge(i,4.05f,1),white,.16f);
                m.quad(edge(i,4.05f,1),edge(i+1,4.05f,1),edge(i+1,4.05f,0),edge(i,4.05f,0),0x755344,.12f);
                m.beam(edge(i,2.89f,1),edge(i+1,2.89f,1),.064f,0x699eaf,.64f);
                if(i!=3)rail(edge(i,4.05f,1),edge(i+1,4.05f,1),3,white);
            }
            for(int j=0;j<13;j++){
                V p=at(s*9.48f,2.05f,-29+j*4.44f);
                m.rod(p,p+V{s*.16f,0,0},.29f,9,iron,.13f);
                m.rod(p,p+V{s*.21f,0,0},.19f,9,j%4?0xe9b270:0x7197ac,.53f);
            }
            rail(at(s*9.47f,4.05f,-31),at(s*9.47f,4.05f,-26),3,white);
            rail(at(s*9.47f,4.05f,-22),at(s*9.47f,4.05f,20),20,white);
            rail(at(s*9.47f,4.05f,24),at(s*9.47f,4.05f,28),2,white);
            constexpr C steel=0x202a31;
            rail(at(s*7.98f,9.4f,-26),at(s*7.98f,9.4f,19),21,steel);
            // Panoramic restaurant glazing framed by ribbed timber end bays.
            for(int j=0;j<19;j++){
                float z0=-24.2f+j*2.3f;
                V p=at(s*7.59f,6.77f,z0);
                if(j<3||j>15){
                    box(p,.27f,3.26f,2.28f,0xbc8954,.14f);
                    for(int k=-3;k<=3;k++)box(p+V{s*.16f,0,k*.32f},.057f,3.21f,.045f,0x805236,.13f);
                }else{
                    box(p,.19f,3.15f,2.26f,j%4?0x385769:0x4b6674,.11f);
                    box(p+V{.11f*s,.92f,0},.04f,.98f,2.24f,0x74909d,.13f);
                    box(p+V{.14f*s,.41f,0},.08f,.075f,2.29f,steel);
                    box(p+V{.12f*s,-.75f,0},.035f,.45f,2.21f,j%3?0xca8b50:0x60808e,.26f);
                    box(p+V{.11f*s,0,1.13f},.14f,3.25f,.083f,steel);
                }
                box(at(s*7.61f,4.57f,z0),.17f,1.01f,2.22f,0x224a6f,.12f);
            }
            for(int i=0;i<3;i++){
                V p=at(s*7.86f,9.4f,-20+i*15.9f);
                m.beam(p,p+up*4.57f,.119f,white,.26f);
                if(i<2)festoon(p+up*4.54f,p+up*4.54f+V{0,0,15.9f},1.14f,13,false);
                if(s>0&&i>0)festoon(p+up*4.53f,p+up*4.53f+V{-15.72f,0,0},1.14f,16,true);
            }
            V q=at(s*7.92f,6.73f,-4.73f);
            box(q,.23f,3.39f,5.32f,0x152539,.09f);
            sign(q+V{.21f*s,-.826f,0},s*PI*.5f,"A38",1.65f,0xff6856);
            for(float z0:{-26.f,19.f})rail(at(s*7.99f,9.4f,z0),at(s*2.09f,9.4f,z0),4,white);
        }
        // Close each end with the same flare and rubbing strip as the sides.
        for(int j:{0,7}){
            float w=j?beam[j]:-beam[j];
            auto end=[&](float x,float y){return at(x,y,z[j]);};
            m.quad(end(-w*.74f,-.52f),end(w*.74f,-.52f),end(w,2.93f),end(-w,2.93f),0x162d43,.066f);
            m.quad(end(-w,2.93f),end(w,2.93f),end(w,4.05f),end(-w,4.05f),white,.16f);
            m.beam(end(-w,2.89f),end(w,2.89f),.064f,0x699eaf,.64f);
            rail(end(-w,4.05f),end(w,4.05f),j?3:1,white);
        }
        box(at(0,6.59f,-3.5f),15.13f,5.16f,45.03f,0x344451,.065f);
        box(at(0,8.79f,-3.5f),15.95f,.92f,45.05f,white,.19f);
        box(at(0,9.29f,-3.5f),16.2f,.22f,45.18f,0x533635,.057f);
        // Staggered narrow deck boards on the exposed bow. The boards
        // sit below the animated light pools and share the deck's elevation.
        constexpr C planks[]={0x623f36,0x4c3432,0x65433c,0x5c3934,0x573b38};
        for(int j=0;j<196;j++){
            float z0=-25.86f+j*.229f;
            for(int i=-3;i<=3;i++){
                float x=i*3.25f+(j%3-1)*1.05f;
                float left=std::max(-7.98f,x-1.619f),right=std::min(7.98f,x+1.619f);
                if(right<=left)continue;
                C tone=planks[(i*7+j*13+j/4+50)%5];
                m.quad(at(left,9.402f,z0),at(left,9.402f,z0+.217f),
                       at(right,9.402f,z0+.217f),at(right,9.402f,z0),tone,.065f);
            }
        }
        for(float z0:{-24.f,22.f}){
            V a=at(-33.f,4.76f,z0),b=at(-9.23f,4.052f,z0);
            m.prism((a+b)*.5f-up*.142f,(b-a)*.5f,up*.161f,{0,0,1.87f},iron,.12f);
            for(float s:{-1.f,1.f}){
                V offset{0,0,s*1.77f};
                rail(a+offset,b+offset,9,white);
                m.beam(a+offset,b+offset,.14f,honey,1.71f);
            }
        }
        for(float s:{-1.f,1.f}){
            float start=s>0?19:-26;
            for(int i=0;i<24;i++){
                V step=at(0,9.289f-i*.219f,start+s*(i+.5f)*.314f);
                box(step,3.92f,.25f,.35f,iron,.18f);
                box(step+V{0,.101f,s*.163f},3.86f,.043f,.038f,white,.41f);
            }
            for(float x:{-1.95f,1.95f})rail(at(x,9.4f,start),at(x,4.05f,start+s*7.54f),9,white);
        }
        for(float z0:{-35.f,31.5f})for(float s:{-1.f,1.f}){
            table(at(s*3.46f,4.05f,z0),int(z0+48+s),true);
            plant(at(s*5.62f,4.05f,z0+1),1.82f);
        }
        stage(ship,true);
        // Pitched white canvas over open steel portal frames.
        constexpr C frame=0x202632;
        constexpr float pitch=3.84f;
        for(int j=0;j<=6;j++){
            V peak=ship+V{0,7.68f,-2.69f+j*pitch};
            for(float side:{-1.f,1.f}){
                V eave=peak+V{side*7.55f,-1.6f,0};
                V next{0,0,pitch};
                V low=peak-up*1.28f;
                m.beam(eave,peak,.124f,frame,.18f);
                m.beam(eave,low,.096f,frame,.16f);
                m.beam(eave,eave-up*6.08f,.154f,frame,.15f);
                m.beam(eave-up*1.06f,lerp(eave,low,.15f),.1f,frame,.16f);
                for(int i=0;i<6;i++){
                    V a=lerp(eave,i%2?low:peak,i/6.f);
                    V b=lerp(eave,i%2?peak:low,(i+1)/6.f);
                    m.beam(a,b,.075f,frame,.14f);
                }
                if(j<6){
                    // Sagging cable looms and bay lights under the steel canopy.
                    V hook=lerp(eave,low,.31f)-up*.065f;
                    auto cable=[&](int k){
                        return hook+V{0,-.36f*sinf(k*PI/8),pitch*k/8};
                    };
                    for(int k=0;k<8;k++)m.beam(cable(k),cable(k+1),.026f,iron,.13f);
                    for(int k:{2,6}){
                        V fitting=cable(k),lens=fitting+V{-.11f*side,-.29f,.04f};
                        m.rod(fitting,lens,.113f,7,black,.13f);
                        m.rod(lens,lens+V{-.01f*side,-.032f,0},.091f,8,
                              (j+k/2)%3==0?rose:(j%2?honey:ice),1.15f);
                    }
                    V a=eave+up*.08f,b=peak+up*.08f;
                    m.quad(a,b,b+next,a+next,j%2?0xefe8d8:0xe5e2da,.13f);
                    m.beam(eave,eave+next,.16f,frame,.13f);
                    if(side>0)m.beam(peak,peak+next,.12f,frame,.14f);
                    m.rod(eave-up*.22f,eave-up*.22f+next,.106f,9,0xd8cfba,.14f);
                }
            }
            m.beam(peak,peak-up*1.28f,.078f,frame);
        }
        // Raised aft service trunk with twin exhausts, clear of the staircase.
        V trunk=at(-4.41f,9.4f,17.37f);
        box(trunk+up*1.47f,3.42f,2.94f,2.96f,white,.14f);
        box(trunk+up*3.01f,3.65f,.17f,3.15f,iron,.13f);
        for(float s:{-1.f,1.f}){
            V pipe=trunk+V{.47f*s,3.04f,0};
            m.cyl(pipe,.226f,.226f,1.99f,10,black,.12f);
            m.rod(pipe+up*1.97f,pipe+V{0,2.43f,.31f},.227f,10,black,.12f);
            for(int j=0;j<7;j++)box(trunk+V{s*1.72f,1.36f+j*.126f,0},.062f,.079f,1.69f,iron,.11f);
        }
        bar(at(0,9.41f,14.51f),PI,9.94f);
        for(float s:{-1.f,1.f}){
            V a=at(s*7.87f,13.98f,11.8f),b=at(s*7.87f,13.98f,-4.1f),c=at(0,14.42f,16.35f);
            m.tri(a,b,c,0xe8ddbd,.14f);
            m.beam(a,c,.056f,white,.17f);
            m.beam(b,c,.056f,white,.17f);
            m.beam(c,at(0,12.62f,16.35f),.106f,iron,.11f);
        }
        for(float s:{-1.f,1.f}){
            for(int i=0;i<4;i++)table(at(s*6.09f,9.4f,-10+i*5.23f),i+(s>0?13:2),i!=1);
            plant(at(s*6.13f,9.4f,14.6f),2.49f);
            // Low troughs between the cafe tables, below the view over the rail.
            for(int j=0;j<3;j++){
                V p=at(s*7.38f,9.4f,-7.38f+5.23f*j);
                box(p+up*.18f,.53f,.36f,1.49f,wood,.12f);
                box(p+up*.34f,.58f,.07f,1.55f,iron,.16f);
                for(int k=-1;k<=1;k++){
                    V root=p+V{0,.37f,.44f*k};
                    shrub(m,root,.37f,.41f,2601+17*j+k,k?0:0xc65855);
                    for(int i=0;i<6;i++){
                        float angle=i*2.4f+j;
                        leaf(root,root+yawed({0,.25f+.13f*(i%3),.29f},angle),
                             yawed({.072f,0,0},angle),.15f,i%2?0x439564:0x71a747,.24f);
                    }
                }
            }
        }
        // Antenna mast and taut stays over the sun deck.
        V base=at(0,4.03f,37);
        m.cyl(base,.22f,.109f,14,8,white,.13f);
        m.sphere(base+up*14,{.21f,.21f,.21f},7,4,rose,2.53f);
        for(float s:{-1.f,1.f}){
            m.beam(base+up*12,base+V{s*6.03f,0,-2.92f},.058f,white,.09f);
            m.beam(base+up*11,base+V{2.6f*s,11,0},.17f,white,.23f);
            for(float x:{.73f,2.07f}){
                V lamp=base+V{x*s,10.77f,0};
                box(lamp,.35f,.45f,.31f,iron,.16f);
                box(lamp+V{0,0,-.17f},.29f,.34f,.045f,0xfed79d,.66f);
            }
        }
    }
    void trabant(V p){
        // A cut-open painted car with bench seats and a picnic tabletop.
        box(p+up*.444f,1.76f,.353f,4.12f,teal,.16f);
        for(float s:{-1.f,1.f}){
            box(p+V{0,.672f,s*1.519f},1.778f,.59f,1.075f,s>0?0xb64931:0xc99438,.21f);
            box(p+V{0,.613f,s*.74f},1.44f,.119f,.446f,0x734637,.17f);
            for(float q:{-1.f,1.f}){
                V hub=p+V{.81f*q,.331f,1.413f*s};
                m.rod(hub,hub+V{q*.172f,0,0},.347f,12,black,.07f);
                m.rod(hub,hub+V{q*.19f,0,0},.22f,12,s>0?white:rose,.22f);
                m.rod(hub,hub+V{q*.215f,0,0},.081f,8,iron,.22f);
                m.sphere(p+V{q*.644f,.776f,s*2.066f},{.132f,.136f,.061f},7,4,s>0?honey:rose,.89f);
                for(int j=0;j<21;j++){
                    V e=p+V{.906f*q,.693f+.261f*rnd(),s*(1.061f+.966f*rnd())};
                    m.box(e,{.037f,.11f,.157f},color(),.35f);
                }
            }
        }
        for(float s:{-1.f,1.f}){
            V nose=p+V{0,.49f,2.082f*s};
            box(nose,1.84f,.091f,.106f,0xa9a196,.24f);
            box(nose+up*.211f,.911f,.213f,.051f,black,.1f);
            for(int i=0;i<6;i++)box(nose+V{0,.126f+i*.033f,.037f*s},.894f,.011f,.019f,iron,.28f);
            box(nose+V{0,-.008f,s*.067f},.51f,.116f,.029f,white,.19f);
            for(int i=0;i<7;i++)box(nose+V{(i-3)*.055f,-.008f,s*.084f},.029f,.081f,.01f,black);
            for(int i=0;i<42;i++){
                V q=p+V{s*.889f,.337f+rnd()*.246f,rnd()*3.84f-1.92f};
                box(q,.024f,.065f+rnd()*.081f,.076f+rnd()*.13f,color(),.21f);
            }
            box(p+V{0,.851f,s*.961f},1.47f,.43f,.132f,0x6c3329,.16f);
            guest(p+V{.34f*s,.181f,.668f*s},s>0?PI:0,s>0?31:24,0,true);
            m.cyl(p+V{s*.519f,1.107f,.131f},.043f,.05f,.17f,9,honey,.41f);
        }
        box(p+up*1.045f,1.86f,.115f,.651f,0xb17642,.24f);
        for(float s:{-1.f,1.f})box(p+V{.724f*s,.796f,0},.095f,.44f,.126f,iron);
    }
    void kert(){
        auto at=[](float x,float y,float z){return garden+V{x,y,z};};
        auto building=[&](float x,float z,float w,float d,float h,C c){
            box(at(x,h*.5f-.14f,z),w,h+.34f,d,c,-2);
            box(at(x,h-.27f,z),w+1,.54f,d+1,white,.09f);
            box(at(x,h+.43f,z),w+.77f,.86f,d+.77f,0x59443b,-4);
            for(int j=0;j<3;j++)box(at(x+w*(rnd()-.5f),h+1.79f,z),1.47f,2.09f,1.14f,0x946356,-5);
        };
        for(float s:{-1.f,1.f}){
            // The buildings outside the courtyard come from the street map.
            building(26*s,11,28,33,13+s*2,0xaa927c);
            box(at(s*11.97f,3.76f,11),.37f,7.72f,33,0x9d6346,-5);
            box(at(s*10.65f,4.24f,11),3.24f,.33f,32,wood,.18f);
            if(s<0){
                rail(at(-9.1f,4.41f,-4),at(-9.1f,4.41f,20.55f),22,iron);
                rail(at(-9.1f,4.41f,21.65f),at(-9.1f,4.41f,26),4,iron);
            }else rail(at(9.1f,4.41f,-4),at(9.1f,4.41f,26),26,iron);
            for(int j=0;j<8;j++){
                float z=-3.42f+j*4.16f;
                box(at(9.13f*s,2.11f,z),.217f,4.28f,.22f,iron,.14f);
                box(at(11.69f*s,5.99f,z),.28f,3.06f,1.83f,color(),.14f);
                box(at(11.51f*s,6.18f,z),.11f,2.46f,1.41f,black);
                for(float q:{-1.f,1.f})box(at(11.41f*s,6.18f,z+q*.327f),.07f,2.24f,.54f,
                                             j%3?0xffc170:0x623b32,.63f);
                plant(at(9.61f*s,4.43f,z+(j==7?.31f:1.48f)),1.52f+rnd()*1.05f);
                for(int k=0;k<6;k++){
                    V p=at(s*8.94f,4.29f,z+(k-2.5f)*.42f+rnd()*.18f);
                    if(s<0&&p.z-garden.z>20.1f&&p.z-garden.z<22.f)continue;
                    shrub(m,p,.44f,.42f+.21f*(k%3),seed);
                }
            }
            for(int j=0;j<25;j++){
                float z=-2.4f+27*rnd(),y=1.23f+1.49f*rnd();
                box(at(s*11.72f,y,z),.099f,.81f,.63f,color(),.15f);
                for(int k=0;k<4;k++)box(at(s*11.66f,y+k*.091f,z),.032f,.057f,.39f,honey,.31f);
            }
            bar(at(s*8.81f,0,9.1f),-s*PI*.5f,7.32f);
            plant(at(s*7.51f,0,4.61f),3.39f);
            for(float z:{-.72f,15.4f,20.41f,24.04f})table(at(s<0&&z>14&&z<22?-5.76f:s*6.59f,0,z),int(z+31+s),true);
        }
        building(0,-13,25,16.99f,13,0xbf9966);
        building(0,35,25,15.04f,14,0xb99477);
        box(at(0,-.094f,11.5f),25,.188f,32.04f,0x443534,.045f);
        box(at(0,4.53f,-4.41f),24.05f,9.21f,.26f,0x9e7150,-5);
        box(at(0,4.46f,27.44f),24.05f,8.9f,.38f,0x956344,-5);
        box(at(0,2.36f,27.16f),8.92f,4.73f,.3f,iron,.12f);
        sign(at(0,5.31f,27.12f),PI,"SZIMPLA KERT",1.05f,rose);
        for(float side:{-1.f,1.f}){
            for(int j=0;j<4;j++)box(at(side*(.67f+1.09f*j),2.11f,26.95f),.91f,3.91f,.16f,
                                       side>0?0xff993f:0x9a4055,.36f);
        }
        stage(garden,false);
        // Old paving and patches of exposed brick below the galleries.
        for(int j=0;j<51;j++)for(int i=0;i<24;i++){
            V q=at(-12+i+(j%2)*.5f,.003f,-4.47f+j*.62f);
            m.quad(q,q+V{.98f,0,0},q+V{.98f,0,.598f},q+V{0,0,.598f},
                   j%3?0x564541:0x624d45,.015f+.066f*rnd());
        }
        for(float side:{-1.f,1.f}){
            for(int i=0;i<21;i++){
                V q=at(side*11.746f,.49f+3.12f*rnd(),-2+26*rnd());
                for(int j=0;j<17;j++)
                    box(q+V{0,(j/6)*.106f,(j%6)*.222f+(j/6%2)*.11f},.056f,.094f,.207f,
                        j%3?0x693b31:0x985139,.09f);
            }
            for(int i=0;i<17;i++){
                if(side<0&&i==14)continue;
                V q=at(side*9.08f,5.44f,-3.6f+i*1.71f);
                for(int j=0;j<5;j++)box(q+V{0,-.53f,j*.31f},.031f,1.05f,.034f,iron,.17f);
                for(int j=0;j<3;j++){
                    V stem=q+V{-.24f*side,-.49f,j*.41f};
                    int count=4+int(rnd()*10);
                    for(int k=0;k<count;k++){
                        V tip=stem+V{.21f*rnd()-.105f,-.154f,.24f*rnd()-.12f};
                        m.beam(stem,tip,.016f,0x3f5627,.13f);
                        for(float d:{-1.f,1.f}){
                            V end=tip+V{-.13f*side,-.083f-.051f*(k%3),.18f*d};
                            leaf(stem,end,{.048f*side,.061f,.074f*d},.014f,
                                 k%3?0x38854e:0x7ca94b,.35f);
                        }
                        stem=tip;
                    }
                }
            }
        }
        // Faceted mirror balls and salvaged lamps suspended between the balconies.
        for(int j=0;j<7;j++){
            V anchor=at((j%2?4.84f:-4.84f)+rnd(),8.05f,1.09f+4.68f*(j%5)+.33f);
            V center=anchor-up*(3.76f+rnd());
            m.beam(anchor,center,.021f,iron);
            if(j%3==0){
                auto tile=[&](int u,int v){
                    float a=u*PI/14,b=v*PI/14;
                    return center+V{cosf(a)*cosf(b),sinf(b),sinf(a)*cosf(b)}*.447f;
                };
                for(int i=0;i<28;i++)for(int k=-7;k<7;k++)
                    m.quad(tile(i,k),tile(i+1,k),tile(i+1,k+1),tile(i,k+1),
                           i%3?0x85939e:0xe7cbaf,rnd()<.07f?1.78f:rnd()*.31f);
            }else{
                m.cyl(center,.394f,.21f,.432f,12,color(),.51f);
                for(int i=0;i<24;i++){
                    V a=center+yawed({0,0,.388f},i*PI/12);
                    m.beam(a,a-up*(.106f+rnd()*.085f),.024f,honey,.46f);
                }
                m.sphere(center,{.136f,.14f,.136f},7,5,honey,1.42f);
            }
        }
        // Flea-market chairs and old records strung from the gallery.
        // Keep the open centre for the dancers and the aisle to the stairs.
        for(float side:{-1.f,1.f}){
            for(int j=0;j<4;j++){
                float z=3.8f+5.74f*j;
                V a=at(side*9.07f,5.44f,z);
                V b=at(side*3.6f,8.05f,1.42f+4.68f*(j+1)-.1f*side);
                V q=lerp(a,b,.42f)-up*1.47f;
                m.beam(a,q,.027f,iron);
                m.beam(q,b,.027f,iron);
                if(j%2){
                    float yaw=side*(.48f+j*.32f);
                    auto local=[&](float x,float y,float d){return q+yawed({x,y,d},yaw);};
                    C enamel=side<0?0x36a6a1:0xcd5543;
                    for(float x:{-.32f,.32f})for(float d:{-.32f,.32f}){
                        m.beam(local(x,-.64f,d),local(x,0,d),.045f,iron,.21f);
                        m.beam(local(x,0,d),q+up*.08f,.028f,iron);
                        if(d<0)m.beam(local(x,0,d),local(x,.62f,d),.052f,enamel,.32f);
                    }
                    box(q,.71f,.08f,.71f,enamel,.31f,yaw);
                    for(int k=0;k<3;k++)box(local(0,.29f+k*.14f,-.32f),.67f,.101f,.074f,enamel,.29f,yaw);
                }else{
                    for(int k=-1;k<=1;k++){
                        V c=lerp(a,q,.79f+k*.21f)-up*(.38f+.23f*(k+1));
                        m.beam(lerp(a,q,.79f+k*.21f),c,.016f,iron);
                        m.rod(c,c+V{0,0,.029f},.31f,16,black,.11f);
                        m.rod(c,c+V{0,0,.04f},.126f,12,k?honey:rose,.41f);
                    }
                }
            }
        }
        // Sticker-covered iron stairs beside the bar.
        for(int i=0;i<24;i++){
            V q=at(-8.21f,(i+1)*.1835f,14.1f+i*.286f);
            box(q,1.44f,.09f,.296f,iron,.2f);
            if(i%2==0)m.beam(q+V{.69f,0,0},q+V{.69f,1.05f,0},.055f,iron,.18f);
            for(int j=0;j<4;j++)box(q+V{.73f,0,.071f*j-.108f},.038f,.083f,.056f,color(),.35f);
        }
        for(float x:{-8.91f,-7.52f}){
            V q=at(x,.18f,14.1f);
            m.beam(q,q+V{0,4.22f,6.58f},.157f,iron,.15f);
            m.beam(q+up*1.05f,q+V{0,5.27f,6.58f},.072f,wood,.31f);
        }
        box(at(-8.32f,4.34f,21.12f),1.74f,.15f,.84f,wood,.18f);
        trabant(at(-2.18f,0,16.88f));
        table(at(2.41f,0,19.32f),6,true);
        table(at(-2.67f,0,22.26f),21,true);
        unsigned saved=seed;
        table(at(-5.22f,0,10.52f),22,false);
        table(at(5.33f,0,12.02f),24,false);
        table(at(5.51f,0,6.28f),25,false);
        seed=saved;
        // Second-hand television sets, a hanging bicycle, cloth canopies and a cinema screen.
        box(at(0,9.67f,-4.25f),12.61f,5.9f,.16f,black);
        box(at(0,9.67f,-4.12f),12.07f,5.53f,.11f,0x3c2542,.24f);
        for(int i=0;i<80;i++){
            float angle=2*PI*i/80;
            V dir{cosf(angle),sinf(angle),0};
            float reach=std::min(5.86f/(fabsf(dir.x)+.001f),2.67f/(fabsf(dir.y)+.001f));
            V c=at(0,9.67f,-4.03f);
            m.beam(c+dir*.84f,c+dir*reach,.044f,i%3?rose:honey,.44f);
        }
        m.rod(at(0,9.67f,-4.11f),at(0,9.67f,-3.95f),1.34f,32,honey,.86f);
        for(int j=0;j<20;j++){
            float a=-6.f+j*.621f;
            V base=at(a,6.93f,-3.83f);
            box(base+up*.21f,.63f,.43f,.067f,0x211c2e,.21f);
            m.tri(base+V{-.31f,.43f,0},base+V{.31f,.43f,0},base+up*(.55f+rnd()*.89f),0x211c2e,.21f);
        }
        for(int i=0;i<5;i++){
            V p=at(-7.31f,1+i*.737f,1.366f+i*.12f);
            box(p,.95f,.716f,.69f,i%2?wood:teal,.24f);
            box(p+V{-.059f,0,.347f},.65f,.483f,.063f,i%2?plum:ice,.78f);
            m.sphere(p+V{.343f,.136f,.37f},{.072f,.072f,.072f},5,3,white,.17f);
        }
        box(at(-7.31f,.326f,1.36f),1.48f,.658f,1.39f,wood,.13f);
        V bike=at(-5.52f,4.32f,15.7f);
        for(float s:{-1.f,1.f}){
            V hub=bike+V{s*.841f,0,0};
            for(int i=0;i<16;i++){
                auto point=[&](int k){return hub+V{cosf(k*PI/8)*.564f,sinf(k*PI/8)*.564f,0};};
                m.beam(point(i),point(i+1),.081f,teal,.37f);
                if(i%2==0)m.beam(hub,point(i),.019f,white,.19f);
            }
            V top=hub+V{-.27f*s,.887f,0};
            m.beam(hub,top,.068f,honey,.61f);
            m.beam(top,bike,.066f,honey,.54f);
            m.beam(top,top+up*2.816f,.038f,iron);
            m.beam(hub,bike,.041f,teal,.39f);
            m.beam(top,top+up*.22f,.049f,iron,.26f);
            if(s<0)box(top+up*.24f,.379f,.093f,.161f,0x50342a,.19f);
            else m.beam(top+V{0,.21f,-.36f},top+V{0,.21f,.36f},.044f,iron,.25f);
        }
        m.beam(bike+V{-.57f,.887f,0},bike+V{.57f,.887f,0},.082f,honey,.44f);
        for(int i=0;i<6;i++){
            float z=1.09f+4.68f*i;
            V a=at(-11.79f,8.05f,z),b=at(11.79f,8.05f,z+.66f);
            m.beam(a,b,.149f,0x775035,.12f);
            festoon(a,b,1.33f+rnd(),25,i%3==1);
            for(int j=0;j<5;j++){
                V p=lerp(a,b,.11f+.19f*j)-up*(2.02f+rnd());
                m.beam(p,lerp(a,b,.11f+.19f*j),.028f,black);
                m.cyl(p-up*.415f,.331f,.174f,.471f,8,color(),.36f);
                m.sphere(p-up*.45f,{.118f,.142f,.118f},7,4,0xffc06e,1.18f);
            }
            V tip=lerp(a,b,.5f)+V{0,1.34f,5.73f};
            if(i<5){
                m.tri(a,tip,a+V{0,0,4.68f},i%2?0xae5344:0xb7903f,.19f);
                m.tri(b,tip,b+V{0,0,4.68f},i%2?0x367371:0xa46a39,.19f);
                m.beam(tip,tip+V{0,-1.34f,-1.05f},.069f,iron);
            }
        }
    }
    void dance(V p,float time,int offset){
        for(int i=0;i<22;i++){
            float x=((i%5)-2)*1.43f+.53f*sinf(i*3.77f+offset),z=3.69f+i/5*1.67f+.45f*cosf(7.4f*i);
            guest(p+V{x,0,z},PI+.656f*sinf(i*4.27f+offset),i+offset,time,false);
        }
        for(int j=0;j<6;j++){
            V source=p+V{(j-2.5f)*1.78f,5.81f,1.39f};
            float phase=time*1.24f+offset+j*2.66f;
            V hit=p+V{4.1f*sinf(phase),.009f+.002f*j,7.65f+3.81f*cosf(phase*.73f)};
            C c=offset==18?(j%3==0?plum:j%3==1?ice:rose):(j%3==0?honey:j%3==1?teal:rose);
            V spot=source+norm(hit-source)*.53f;
            m.rod(source,spot,.24f,7,iron,.174f);
            m.rod(spot,spot+norm(hit-source)*.052f,.189f,9,c,1.38f);
            // Fade each pool into the actual deck or paving colour. Stretch
            // along the projection direction as the moving head tilts.
            V axis=hit-source;
            axis.y=0;
            float reach=.89f+.059f*length(axis);
            axis=norm(axis);
            V across=cross(axis,up)*.86f;
            float power=.23f+.044f*sinf(phase*3);
            C floor=offset==18?0x533635:0x594742;
            Vertex center{hit,c,up,power};
            auto rim=[&](int i,float r,C tone,float glow){
                float a=2*PI*i/20;
                return Vertex{hit+(axis*(reach*cosf(a))+across*sinf(a))*r,tone,up,glow};
            };
            Vertex inner=rim(0,.48f,c,power*.54f),outer=rim(0,1,floor,.05f);
            for(int i=1;i<=20;i++){
                Vertex next=rim(i,.48f,c,power*.54f),edge=rim(i,1,floor,.05f);
                m.v.insert(m.v.end(),{center,inner,next,inner,outer,edge,inner,edge,next});
                inner=next;outer=edge;
            }
            if(offset!=18||j!=2)continue;
            for(int i=-2;i<=2;i++){
                V aim=p+V{3.91f*sinf(phase)+i*1.34f,3.27f+.39f*cosf(phase+.4f*i),13.67f};
                m.beam(spot,aim,.007f,c,.88f);
            }
        }
    }
};
} // namespace evening

inline void nightlife(Mesh& m){
    evening::Studio city{m};
    city.a38();
    city.kert();
}
inline void dancing(Mesh& m,float seconds){
    evening::Studio crowd{m};
    crowd.dance(evening::ship,seconds,18);
    crowd.dance(evening::garden,seconds,41);
}
} // namespace scene
