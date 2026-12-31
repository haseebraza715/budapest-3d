#pragma once
#include "Geometry.h"

// Former Upper House. Local north (-z) is the rostrum wall.
// Reference views from Wikimedia Commons,
// Category:Debating_chamber_of_the_House_of_Magnates.
namespace scene::chamber {
constexpr C oak=0x975629, walnut=0x68351f, honey=0xbf7840, edge=0x502519,
    gold=0xe3b654, bronze=0x995e25, ivory=0xffda85, stone=0xd0ae7b,
    marble=0xad774f, red=0x772532, green=0x203e34, carpet=0x283b30;
constexpr float brass=.25f,wood=.5f,rock=.75f,cloth=1,glass=1.25f,lit=1.5f;

inline void strip(Mesh& m,V a,V b,float w,C c,float g=brass){
    V n=norm(V{a.y-b.y,b.x-a.x,0})*w*.5f;
    m.quad(a-n,b-n,b+n,a+n,c,g);
}
inline void disk(Mesh& m,V p,float r,C c,float g=brass,int count=12){
    V a=p+V{r,0,0};
    for(int i=1;i<=count;i++){
        float t=i*2*PI/count;
        V b=p+V{r*cosf(t),r*sinf(t),0};
        m.tri(p,a,b,c,g);a=b;
    }
}
inline void rosette(Mesh& m,V p,float r){
    disk(m,p,r,bronze);
    for(int i=0;i<8;i++){
        float a=i*PI/4;
        V u{cosf(a)*r,sinf(a)*r,0},v{-u.y*.2f,u.x*.2f,0};
        V q=p+V{0,0,.012f};
        m.quad(q,q+u*.52f-v,q+u*.95f,q+u*.52f+v,i%2?ivory:gold,brass);
    }
    disk(m,p+V{0,0,.025f},r*.24f,ivory,brass,6);
}
// Pointed two-centre heads with raised archivolts.
inline void arch(Mesh& m,V p,float r,float h,float w,C fill,int steps=8){
    for(float s:{-1.f,1.f}){
        V a=p+V{s*r,0,0};
        for(int i=1;i<=steps;i++){
            float t=i*PI/(2*steps);
            V b=p+V{s*r*cosf(t),h*sinf(t)*(.72f+.28f*(1-cosf(t))),0};
            if(fill){
                if(s>0)m.tri(p,a,b,fill,0);else m.tri(p,b,a,fill,0);
            }
            strip(m,a+V{0,0,.014f},b+V{0,0,.014f},w*1.8f,bronze);
            strip(m,a+V{0,0,.028f},b+V{0,0,.028f},w,gold);
            if(i%2==0&&steps>=7)
                disk(m,b+V{s*.62f*w,.76f*w,.043f},w*.47f,ivory,brass,6);
            a=b;
        }
    }
}
inline void pillar(Mesh& m,float x,float z,float y,float h,float r,C c){
    m.cyl({x,y,z},r,r*.91f,h,10,c,rock);
    for(float d:{y,y+h-.24f}){
        m.cyl({x,d,z},r*1.43f,r*1.36f,.092f,10,gold,brass);
        m.cyl({x,d+.091f,z},r*1.36f,r*.98f,.146f,8,bronze,brass);
    }
}
inline void wall(Mesh& m,bool front,bool rear=false){
    // Keep solid wall above, between and beside the two open gallery levels.
    auto course=[&](float low,float high){
        m.box({0,(low+high)*.5f,-.22f},{28,high-low,.44f},stone,rock);
    };
    course(0,front?7.33f:1.14f);
    if(!front)course(5.69f,7.33f);
    course(11.05f,19);
    for(float s:{-1.f,1.f})m.box({13*s,9.5f,-.226f},{2,19,.44f},stone,rock);
    for(float x:{-12.f,-4.f,4.f,12.f}){
        pillar(m,x,.61f,.03f,11.83f,.215f,marble);
        pillar(m,x,.57f,11.86f,5.16f,.18f,marble);
        m.box({x,12.24f,.61f},{.73f,.77f,.72f},stone,rock);
        for(float y:{6.9f,11.7f,16.87f})
            m.box({x,y,.62f},{.74f,.16f,.73f},gold,brass);
    }
    for(float x:{-13.f,13.f}){
        m.box({x,2,.07f},{1.47f,4,.14f},walnut,wood);
        for(float s:{-1.f,1.f}){
            m.box({x+s*.35f,1.96f,.152f},{.61f,3.7f,.08f},edge,wood);
            m.box({x+s*.35f,2.3f,.205f},{.49f,2.5f,.05f},walnut,wood);
            m.sphere({x+s*.094f,1.74f,.265f},{.045f,.063f,.066f},6,4,gold,brass);
        }
        arch(m,{x,3.94f,.24f},.77f,1.03f,.085f,walnut);
        rosette(m,{x,4.32f,.29f},.27f);
        // Shuttered side niches and the clustered moulding around the door.
        m.box({x,8.62f,.084f},{1.5f,3.27f,.156f},0x3b492d,wood);
        for(int j=0;j<4;j++)
            m.box({x,7.49f+j*.64f,.173f},{1.45f,.094f,.057f},0x78432a,wood);
        for(int hand:{-1,1}){
            V a{x+hand*.776f,7,.196f};
            m.cyl(a,.057f,.051f,3.248f,7,bronze,brass);
            m.beam({x+hand*.744f,4.01f,.257f},{x,5.461f,.257f},.097f,gold,brass);
            m.cyl({x+hand*.774f,.012f,.227f},.077f,.067f,4.39f,8,bronze,brass);
        }
        arch(m,{x,10.22f,.195f},.731f,.983f,.087f,0x835334);
        rosette(m,{x,10.44f,.236f},.26f);
    }
    for(float x:{-8.f,0.f,8.f}){
        // Recesses behind lower loggia and middle gallery.
        for(int k=0;k<2;k++){
            if(!k&&front)continue;
            float y=k?7.33f:1.14f, spring=k?9.43f:4.07f;
            float top=spring+1.62f;
            m.box({x,(top+y)*.5f,-1.74f},{8,top-y,.12f},k?0xb59b79:0xd0b38e);
            for(float h:{y,top})m.box({x,h,-.59f},{8,.085f,2.25f},walnut,wood);
            for(float s:{-1.f,1.f})
                m.box({x+s*3.905f,(top+y)*.5f,-.62f},{.19f,top-y,2.23f},stone);
            m.box({x,y+.47f,-1.63f},{7.8f,.94f,.11f},walnut,wood);
            m.box({x,y+.98f,-1.57f},{7.8f,.08f,.14f},honey,wood);
            m.box({x,spring+.29f,-1.61f},{7.8f,.15f,.18f},bronze,brass);
            for(int j=-1;j<=1;j++){
                float u=x+j*2.54f;
                m.box({u,spring-.13f,-1.595f},{.19f,.52f,.14f},0xc7ad86,1.75f);
                for(float side:{-1.f,1.f})
                    m.box({u+side*1.09f,(spring+y)*.5f,-1.58f},{.12f,spring-y+.53f,.18f},oak,wood);
                arch(m,{u,spring,.13f},1.27f,1.64f,.146f,0);
                arch(m,{u,spring,.212f},1.17f,1.33f,.046f,0,6);
                // Thick intrados and gilded gable. The shadow lining runs
                // behind both the curved head and the column capitals.
                for(int hand:{-1,1}){
                    auto curve=[&](float t,float depth){
                        float c=cosf(t*PI*.5f);
                        return V{u+hand*1.237f*c,spring+1.578f*sinf(t*PI*.5f)*(1-.28f*c),depth};
                    };
                    for(int l=0;l<9;l++){
                        float a=l/9.f,b=(l+1)/9.f;
                        V c=curve(a,.532f),d=curve(b,.532f);
                        m.quad(curve(a,-.42f),curve(b,-.42f),d,c,0x886a48);
                        m.quad(c,d,{d.x,top,d.z},{c.x,top,c.z},stone);
                        strip(m,c,d,.136f,bronze);
                        strip(m,c+V{0,.03f,.017f},d+V{0,.03f,.017f},.068f,gold);
                        if(l>=3){
                            auto peak=[&](V pt){return V{pt.x,spring+2.018f-fabsf(pt.x-u)*1.027f,.491f};};
                            m.quad(c,d,peak(d),peak(c),k?0xd1a359:0xc2a578,k?brass:rock);
                        }
                    }
                    m.box({u+hand*1.259f,(top+y)*.5f,.033f},{.05f,top-y,.95f},stone);
                    V start{u+hand*1.225f,spring+.773f,.543f},tip{u,spring+2.018f,.543f};
                    strip(m,start,tip,.119f,bronze);
                    strip(m,start+V{0,.032f,.011f},tip+V{0,.032f,.011f},.046f,ivory);
                    for(int l=0;l<5;l++){
                        V mid=lerp(start,tip,(l+.62f)/5.f);
                        V point=mid+V{hand*.083f,.137f,.041f};
                        V left{.069f*hand,-.069f,0};
                        m.tri(mid-left,point,mid+V{0,0,.067f},gold,brass);
                        m.tri(mid+left,point,mid+V{0,0,.067f},ivory,brass);
                    }
                    V stem{u+hand*1.235f,spring+.081f,.465f};
                    m.cyl(stem,.113f,.042f,1.13f,6,gold,brass);
                    m.cyl(stem+V{0,1.13f,0},.068f,0,.34f,6,ivory,brass);
                }
                rosette(m,{u,spring+1.754f,.571f},.109f);
            }
            for(float s:{-1.f,1.f})pillar(m,x+s*1.27f,.43f,y,spring-y+.12f,.162f,k?marble:green);
            if(!k){
                for(int j=0;j<3;j++){
                    // Leave the visitor aisle in front of the rear gallery clear.
                    float depth=rear?.828f-.267f*j:1.36f-.39f*j;
                    m.box({x,1.47f+.23f*j,depth},{7.57f,.46f,.21f},walnut,wood);
                    m.box({x,1.72f+.23f*j,depth},{7.61f,.052f,.26f},oak,wood);
                }
            }
        }
        for(float y:{6.58f,12.02f}){
            m.box({x,y,.565f},{7.88f,.86f,1.117f},walnut,wood);
            for(float sign:{-1.f,1.f}){
                m.box({x,y+.42f*sign,1.13f},{7.86f,.104f,.125f},gold,brass);
                m.box({x,y+.52f*sign,1.084f},{7.83f,.055f,.08f},ivory,brass);
            }
            for(int j=-5;j<=5;j++){
                V p{x+j*.674f,y,1.135f};
                for(int k=0;k<12;k++){
                    auto ray=[](int j){return V{cosf(j*PI/6),sinf(j*PI/6),0};};
                    V a=ray(k),b=ray(k+1);
                    m.quad(p+a*.332f,p+b*.332f,p+b*.294f+V{0,0,.059f},p+a*.294f+V{0,0,.059f},gold,brass);
                }
                rosette(m,p,.29f);
                if(y<7&&(!front||x!=0))
                    m.sphere(p+V{0,0,.115f},{.098f,.125f,.104f},6,4,0xeed9b1,1.75f);
            }
        }
        // Tall curtained clerestory with a bright traceried head.
        m.box({x,14.53f,.06f},{7.45f,3.98f,.108f},0xd9e5e7,lit);
        arch(m,{x,16.51f,.135f},3.76f,2.19f,.16f,0x54402c,13);
        for(int q=-1;q<=1;q++){
            V center{x+1.352f*q,17.32f+(q==0?.236f:0.f),.191f};
            disk(m,center,.546f,0x577266,glass,22);
            for(int k=0;k<8;k++){
                float a=PI*k/4;
                V v{cosf(a),sinf(a),0};
                strip(m,center+V{0,0,.1f},center+v*.542f+V{0,0,.1f},.044f,bronze);
            }
            rosette(m,center+V{0,0,.124f},.213f);
        }
        // The central lancet is larger than the two side lights.
        for(int side:{-1,1}){
            V root{x,16.463f,.166f};
            auto rim=[&](float t){
                return root+V{side*3.573f*cosf(t),2.032f*sinf(t)*(1-.28f*cosf(t)),0};
            };
            for(int j=0;j<15;j++){
                float a=j*PI/30,b=(j+1)*PI/30;
                V l=rim(a),r=rim(b);
                m.tri(root,l,r,0xb1c9c6,lit);
                V out{0,0,.159f};
                m.quad(l,r,r+out,l+out,0x59462c,rock);
                strip(m,l+out,r+out,.087f,gold);
            }
            m.box({x+side*.732f,17.547f,.218f},{.049f,1.846f,.04f},bronze,brass);
        }
        for(int j=-1;j<=1;j++){
            float u=x+2.44f*j;
            arch(m,{u,15.92f,.23f},1.2f,1.116f,.085f,0);
            for(float hand:{-1.f,1.f}){
                pillar(m,u+hand*1.116f,.275f,12.52f,3.44f,.046f,walnut);
                for(int q=0;q<8;q++){
                    float a=PI*q/8,b=PI*(q+1)/8;
                    V o{u+hand*.476f,16.28f,.278f};
                    strip(m,o+V{.452f*cosf(a),.501f*sinf(a),0},
                          o+V{.452f*cosf(b),.501f*sinf(b),0},.03f,gold);
                }
            }
            // Deep folds, rolled hems and a narrow sliver of daylight at the sill.
            auto drape=[&](int col,float v){
                float t=col/42.f;
                float angle=2*PI*(t*10+.082f*sinf(t*13+j)+.085f*v);
                float h=3.196f+.67f*sqrtf(std::max(0.f,1-(2*t-1)*(2*t-1)));
                float sag=.075f*cosf(angle)+.041f*cosf(t*19+u);
                return V{u+(t-.5f)*(2.265f-.135f*v),
                         12.638f+h*v+sag*(1-v),.295f+(.081f+.067f*(1-v))*cosf(angle)};
            };
            for(int k=0;k<42;k++){
                V l=drape(k,0),r=drape(k+1,0);
                V a=drape(k,.52f),b=drape(k+1,.52f);
                V c=drape(k,1),d=drape(k+1,1);
                C color=l.z+r.z>.513f?0x334c3d:0x213529;
                m.quad(l,r,b,a,color,cloth);
                m.quad(a,b,d,c,color,cloth);
                m.quad(l,r,r+V{0,.033f,.022f},l+V{0,.033f,.022f},0x475139,cloth);
            }
            if(!j)for(int k=-1;k<=1;k++){
                float a=u+k*1.25f;
                for(int i=0;i<18;i++){
                    float t=i*PI/9;
                    strip(m,{a+.61f*cosf(t),17.23f+.61f*sinf(t),.25f},
                          {a+.61f*cosf(t+PI/9),17.23f+.61f*sinf(t+PI/9),.25f},.067f,gold);
                }
            }
        }
        for(float s:{-1.f,1.f})pillar(m,x+s*1.22f,.35f,12.5f,3.66f,.099f,marble);
        for(int i=-7;i<=7;i++)
            m.box({x+i*.49f,11.387f,.543f},{.126f,.154f,.14f},gold,brass);
    }
}
inline void seat(Mesh& m,V p,float a,float w,int seed,bool first){
    V X=yawed({1,0,0},a),Z=yawed({0,0,1},a),Y{0,1,0};
    auto at=[&](float x,float y,float z){return p+X*x+Y*y+Z*z;};
    auto box=[&](float x,float y,float z,float W,float H,float D,C c,float g=wood){
        m.prism(at(x,y,z),X*(W*.5f),Y*(H*.5f),Z*(D*.5f),c,g);
    };
    C tone=seed%3==0?0x894919:seed%3==1?0x985425:0xa15e2c;
    // Recessed drawer, bottom rail, pilaster and curved brass pull.
    box(0,.432f,-.306f,w,.852f,.116f,walnut);
    box(0,.438f,-.371f,w-.074f,.628f,.033f,tone);
    box(0,.46f,-.397f,w-.141f,.507f,.021f,oak);
    box(0,.098f,-.331f,w,.12f,.153f,edge);
    box(0,.802f,-.311f,w,.083f,.325f,edge);
    box(0,.858f,-.315f,w-.014f,.051f,.356f,tone);
    box(0,.717f,-.239f,.11f,.037f,.026f,bronze,brass);
    box(0,.315f,-.235f,w-.143f,.48f,.025f,tone);
    // The writing leaves pivot on two short black brackets. Eight corners
    // make the bevel catch light even when viewed nearly edge-on.
    float width=w*.5f-.038f;
    for(int s:{-1,1})
        box(s*width*.71f,.907f,-.353f,.052f,.056f,.131f,0x351d12);
    V o=at(0,.93f,-.316f);
    V slope=Z-Y*.066f;
    auto corner=[&](int j,float inset){
        int k=j%8;
        float x=(k==0||k==1||k==4||k==5?width-.024f:width)-inset;
        float z=(k==0||k==1||k==4||k==5?.147f:.123f)-inset;
        return o+X*(k>0&&k<5?x:-x)+slope*(k<3||k==7?-z:z);
    };
    bool greenPad=!first&&((seed*43+17)%29<2);
    for(int j=0;j<8;j++){
        V u=corner(j,0),v=corner(j+1,0);
        V b=corner(j,.011f)+Y*.043f,c=corner(j+1,.011f)+Y*.043f;
        m.quad(u,v,v+Y*.029f,u+Y*.029f,walnut,wood);
        m.quad(u+Y*.029f,v+Y*.029f,c,b,honey,wood);
        m.tri(o+Y*.043f,b,c,first?0xa13e25:greenPad?0x284d3c:tone,greenPad||first?cloth:wood);
        m.tri(o,v,u,edge,wood);
    }
    // Double uprights and a raked back, with a wide cap and inset veneers.
    box(0,.223f,.153f,.164f,.446f,.222f,walnut);
    box(0,.437f,.131f,.557f,.093f,.419f,tone);
    box(0,.506f,.131f,.51f,.069f,.39f,0x64432c,cloth);
    V rake=Y+Z*.13f;
    auto panel=[&](float w,float h,float z,C c,float g){
        m.prism(at(0,.718f,z),X*w,rake*h,Z*.021f,c,g);
    };
    panel(.275f,.253f,.349f,walnut,wood);
    panel(.238f,.198f,.321f,0x63432f,cloth);
    panel(.21f,.199f,.372f,tone,wood);
    // Short capping rails conceal the joints between adjacent curved bays.
    m.prism(at(0,.896f,.391f),X*.277f,rake*.023f,Z*.027f,edge,wood);
    m.prism(at(0,.555f,.345f),X*.277f,rake*.019f,Z*.03f,edge,wood);
    box(0,.978f,.381f,.603f,.045f,.115f,honey);
    box(0,.947f,.381f,.591f,.026f,.109f,edge);
    for(float s:{-1.f,1.f}){
        box(s*.27f,.66f,.177f,.063f,.065f,.397f,honey);
        box(s*.27f,.565f,.069f,.043f,.183f,.055f,walnut);
        box(s*.27f,.705f,.164f,.072f,.035f,.327f,0x5d3b25,cloth);
        // Pierced metal plates at the ends of the seat backs.
        V c=at(s*.243f,.735f,.379f);
        auto grille=[&](float x,float y){return c+X*x+rake*y;};
        m.quad(grille(-.031f,-.114f),grille(.031f,-.114f),
               grille(.031f,.114f),grille(-.031f,.114f),0x372419,brass);
        for(int k=-2;k<=2;k++)for(int dir:{-1,1}){
            float y=.034f*k,z=.024f*dir;
            V off=Z*.003f;
            m.quad(grille(-.028f,y-z)+off,grille(.028f,y+z)+off,
                   grille(.028f,y+z+.006f)+off,grille(-.028f,y-z+.006f)+off,bronze,brass);
        }
    }
    V stud=at(0,.826f,.408f);
    for(int j=0;j<8;j++){
        auto atAngle=[&](int k){return X*cosf(k*PI/4)+rake*sinf(k*PI/4);};
        V u=atAngle(j),v=atAngle(j+1);
        m.quad(stud+u*.032f,stud+v*.032f,stud+v*.018f,stud+u*.018f,edge,wood);
        m.tri(stud+Z*.014f,stud+u*.018f,stud+v*.018f,j<4?ivory:bronze,brass);
    }
}
inline void tiers(Mesh& m){
    m.box({0,-.09f,0},{28,.18f,28},carpet,cloth);
    int id=0;
    for(int j=0;j<8;j++){
        float r=4+j*1.05f,h=.15f*(j+1);
        // U-shaped risers, including the central stair.
        for(float s:{-1.f,1.f}){
            m.box({s*(r+14)/2,h/2,-7.5f},{14-r,h,13},carpet,cloth);
            for(int i=0;i<8;i++)seat(m,{s*(r+.525f),h,-1.51f-i*.949f},s*PI/2,.94f,id++,!j);
        }
        auto polar=[](float r,float y,float a){return V{r*sinf(a),y,r*cosf(a)-1};};
        for(int i=-36;i<36;i++){
            float a=i*PI/72,b=(i+1)*PI/72;
            auto outer=[](float t){return std::min(14.f/std::max(.001f,fabsf(sinf(t))),15.f/std::max(.001f,fabsf(cosf(t))));};
            V p=polar(r,h,a),q=polar(r,h,b);
            m.quad(p,polar(outer(a),h,a),polar(outer(b),h,b),q,carpet,cloth);
            m.quad(p,q,q-V{0,.15f,0},p-V{0,.15f,0},0x192d21,cloth);
        }
        for(float s:{-1.f,1.f})for(int k=0;k<2;k++){
            float lo=k?.79f+.48f/r:.87f/r,hi=k?PI*.5f:.79f-.48f/r;
            int n=std::max(1,int((hi-lo)*r/.8f+.5f));
            float step=(hi-lo)/n;
            for(int i=0;i<n;i++){
                float a=s*(lo+(i+.5f)*step);
                seat(m,polar(r+.525f,h,a),a,2*(r+.195f)*tanf(step/2),id++,!j);
            }
        }
    }
}
inline void mural(Mesh& m,float x,int seed){
    m.box({x,4.825f,-13.775f},{7.51f,2.55f,.2f},bronze,brass);
    m.box({x,4.825f,-13.66f},{7.35f,2.39f,.041f},0xc19a69,-1);
    // The processional paintings sit behind carved double mouldings.
    for(float hand:{-1.f,1.f}){
        m.box({x,4.825f+hand*1.203f,-13.583f},{7.442f,.046f,.045f},gold,brass);
        m.box({x+hand*3.672f,4.825f,-13.583f},{.051f,2.391f,.046f},gold,brass);
        for(int k=-16;k<=16;k++){
            float u=x+.219f*k;
            disk(m,{u,4.825f+hand*1.239f,-13.567f},.028f,(k+seed)%2?ivory:gold,brass,5);
        }
    }

}
inline void dais(Mesh& m){
    for(float s:{-1.f,1.f}){
        mural(m,s*8,s>0?16:2);
        for(int i=0;i<16;i++){
            float x=s*(8.83f-i*.34f),h=.225f*(i+1);
            m.box({x,h/2,-12.55f},{.342f,h,2.2f},oak,wood);
            m.box({x,h+.025f,-12.55f},{.356f,.053f,2.23f},honey,wood);
            m.box({x,h*.5f,-11.39f},{.341f,h,.164f},walnut,wood);
            m.box({x,h*.5f,-11.29f},{.264f,h*.81f,.061f},oak,wood);
            // The tall oak screen slopes up beside the rostrum stairs.
            float y=h+.393f;
            m.box({x,y,-11.416f},{.345f,.958f,.113f},oak,wood);
            m.box({x,y,-11.349f},{.259f,.604f,.031f},walnut,wood);
            m.box({x,y,-11.337f},{.198f,.552f,.038f},0xa9612d,wood);
            arch(m,{x,y+.271f,-11.304f},.112f,.123f,.017f,walnut,5);
        }
        m.beam({s*9,.991f,-11.39f},{s*3.53f,4.61f,-11.39f},.133f,honey,wood);
        m.beam({s*9,.207f,-11.256f},{s*3.53f,3.824f,-11.256f},.116f,edge,wood);
        m.beam({s*9,.36f,-11.22f},{s*3.53f,3.977f,-11.22f},.138f,honey,wood);
        for(int i=0;i<=4;i++)m.box({s*(9-i*1.36f),.59f+i*.9f,-11.263f},{.072f,.933f,.072f},walnut,wood);
        // A parted velvet drape in the shadow of the projecting lectern.
        m.box({s*.504f,1.195f,-10.323f},{1.011f,2.39f,.044f},0x1f1010,cloth);
        auto velvet=[&](int j,float v){
            float u=j/32.f;
            float k=u*PI*9.2f+.31f*v;
            float edge=.113f*(1-v)*(1-v);
            return V{s*(edge+(1-edge)*u),2.45f*v,-10.062f+.062f*cosf(k)+.056f*(1-v)};
        };
        for(int j=0;j<32;j++)for(int k=0;k<5;k++){
            float a=k*.2f,b=(k+1)*.2f;
            V l=velvet(j,a),r=velvet(j+1,a);
            m.quad(l,r,velvet(j+1,b),velvet(j,b),l.z< -10.06f?0x350e1c:0x5b1324,cloth);
        }
        float x=s*1.65f;
        m.cyl({x,0,-9.5f},.038f,.028f,3.95f,9,gold,brass);
        m.cyl({x,3.95f,-9.5f},.081f,0,.214f,8,ivory,brass);
        m.cyl({x,0,-9.5f},.23f,.11f,.16f,10,bronze,brass);
        auto fold=[&](float u,float v){
            float k=5.71f*PI*u+.73f*v;
            float width=.071f+.62f*sqrtf(v);
            return V{x+s*(width*u+.028f*v*sinf(k)),
                     3.87f-v*(3.17f-.414f*u+.069f*cosf(k)),
                     -9.468f+v*.086f+(.021f+.067f*v)*cosf(k)};
        };
        for(int i=0;i<30;i++)for(int j=0;j<12;j++){
            float a=i/30.f,b=(i+1)/30.f,u=j/12.f,v=(j+1)/12.f;
            C c=s<0?0x193068:i<10?0xaa2531:i<20?0xf1e8cf:0x285941;
            m.quad(fold(a,u),fold(b,u),fold(b,v),fold(a,v),c,cloth);
        }
        if(s<0)for(int i=0;i<12;i++){
            float a=i*PI/6;
            float u=.5f+.285f*cosf(a),v=.61f+.091f*sinf(a);
            V mid=fold(u,v)+V{0,0,.012f};
            for(int j=0;j<10;j++){
                auto point=[&](int t){
                    float angle=PI*t/5;
                    float r=t%2?.014f:.039f;
                    return fold(u+r*sinf(angle)*1.57f,v-r*cosf(angle)*.366f)+V{0,0,.012f};
                };
                m.tri(mid,point(j),point(j+1),ivory,cloth);
            }
        }
    }
    m.box({0,1.84f,-12.29f},{7.14f,3.68f,3.27f},walnut,wood);
    m.box({0,4.12f,-10.67f},{7.16f,1.05f,.31f},oak,wood);
    for(int i=-4;i<=4;i++){
        float x=i*.775f;
        for(int j=0;j<4;j++){
            float y=.49f+j*.869f;
            m.box({x,y,-10.593f},{.719f,.828f,.137f},oak,wood);
            m.box({x,y,-10.513f},{.58f,.713f,.041f},walnut,wood);
            m.box({x,y,-10.482f},{.481f,.614f,.043f},oak,wood);
        }
        for(float s:{-1.f,1.f})for(float d:{-1.f,1.f})
            strip(m,{x+s*.333f,4.12f,-10.489f},{x,4.12f+d*.381f,-10.489f},.045f,honey,wood);
        rosette(m,{x,4.12f,-10.472f},.123f);
    }
    for(float y:{3.59f,4.683f})m.box({0,y,-10.658f},{7.37f,.121f,.556f},honey,wood);
    for(int i=-2;i<=2;i++){
        float x=i*1.39f;
        m.box({x,4.39f,-12.03f},{.794f,1.19f,.19f},edge,wood);
        m.box({x,4.49f,-11.922f},{.661f,1.013f,.13f},red,cloth);
    }
    // Projecting speaking desk above the centre doorway.
    m.box({0,3.131f,-10.133f},{3.06f,1.29f,1.12f},oak,wood);
    for(float s:{-1.f,1.f})m.box({s*1.252f,1.236f,-10.148f},{.544f,2.472f,1.086f},oak,wood);
    for(float y:{2.485f,3.775f})m.box({0,y,-10.1f},{3.25f,.135f,1.296f},honey,wood);
    for(int j=-2;j<=2;j++){
        float x=j*.543f;
        m.box({x,3,-9.552f},{.405f,.727f,.047f},walnut,wood);
        arch(m,{x,3.361f,-9.525f},.206f,.226f,.033f,walnut,5);
        rosette(m,{x,3.23f,-9.51f},.111f);
        for(int hand:{-1,1}){
            float u=x+hand*.223f;
            m.cyl({u,2.604f,-9.518f},.032f,.028f,.771f,7,honey,wood);
            m.cyl({u,2.563f,-9.518f},.054f,.033f,.104f,7,bronze,brass);
            for(int k=0;k<4;k++){
                V near{x,2.734f+k*.103f,-9.503f};
                strip(m,near,near+V{hand*.101f,.091f,0},.027f,honey,wood);
            }
        }
    }
    // The heraldic screen projects in front of the gallery moulding.
    size_t crest=m.v.size();
    for(int i=-3;i<=3;i++){
        float x=i*1.037f,h=i?6.384f:6.863f;
        m.box({x,5.3f,-13.61f},{1.023f,2.4f,.42f},i%2?0x786337:0x80512b);
        arch(m,{x,6.295f,-13.31f},.52f,h-5.74f,.086f,walnut);
        pillar(m,x-.511f,-13.225f,4.31f,2.034f,.075f,marble);
        C c=i%2?0x833533:0x294978;
        for(int hand:{-1,1}){
            V corner{x+.511f*hand,6.275f,-13.167f},top{x,h+.708f,-13.167f};
            m.beam(corner,top,.059f,gold,brass);
            for(int j=0;j<6;j++){
                V bud=lerp(corner,top,(j+.286f)/6);
                m.tri(bud,bud+V{.082f*hand,.136f,.047f},bud+V{-.038f*hand,.117f,0},ivory,brass);
            }
        }
        V p{x,i?5.668f:5.89f,-13.202f};
        m.quad(p+V{-.348f,-.136f,0},p+V{.348f,-.136f,0},p+V{.348f,.419f,0},p+V{-.348f,.419f,0},c,-1);
        m.tri(p+V{-.348f,-.136f,0},p+V{0,-.49f,0},p+V{.348f,-.136f,0},c,-1);
        if(i){
            rosette(m,p+V{0,.086f,.013f},.199f);
            for(int k=-1;k<=1;k++)
                disk(m,p+V{k*.144f,-.174f,.017f},.034f,ivory,brass,6);
        }
        else{
            for(int j=0;j<7;j++)m.box({-.171f,6.257f-j*.091f,-13.183f},{.33f,.092f,.019f},j%2?0xf1e2c1:0xa42720,-1);
            for(float y:{5.983f,6.111f})m.box({.17f,y,-13.163f},{.244f,.043f,.013f},ivory,brass);
            m.box({.17f,6.005f,-13.16f},{.045f,.464f,.014f},ivory,brass);
            m.box({0,6.381f,-13.126f},{.671f,.111f,.19f},gold,brass);
            for(int j=-2;j<=2;j++)disk(m,{j*.131f,6.496f-.015f*j*j,-13.036f},.085f,gold);
        }
    }
    for(size_t j=crest;j<m.v.size();j++)m.v[j].p.z+=.549f;
    V clock{0,9.258f,-13.569f};
    disk(m,clock,.627f,gold,brass,32);disk(m,clock+V{0,0,.016f},.563f,0xe2c38a,rock,32);
    for(int j=0;j<60;j++){
        V d{cosf(j*PI/30),sinf(j*PI/30),0};
        V center=clock+V{0,0,.037f};
        strip(m,center+d*(j%5?.499f:.46f),center+d*.544f,j%5?.011f:.022f,bronze);
    }
    for(int j=0;j<12;j++)disk(m,clock+V{.47f*cosf(j*PI/6),.47f*sinf(j*PI/6),.025f},.038f,walnut);
    strip(m,clock+V{0,0,.043f},clock+V{.152f,.34f,.043f},.048f,edge);
    strip(m,clock+V{0,0,.045f},clock+V{-.287f,.183f,.045f},.047f,edge);
}
inline void ceiling(Mesh& m){
    m.box({0,19.14f,0},{28,.28f,28},0x734323,wood);
    for(float x:{-12.f,-4.f,4.f,12.f}){
        for(int i=0;i<2;i++){
            auto rib=[&](float a,float y,float w,float h,C c){
                m.box(i?V{0,y,a}:V{a,y,0},i?V{28,h,w}:V{w,h,28},c,brass);
            };
            rib(x,18.72f,.63f,.53f,walnut);
            rib(x,18.45f,.2f,.12f,gold);
            for(float s:{-1.f,1.f}){
                rib(x+s*.29f,18.501f,.093f,.135f,ivory);
                V a=i?V{s*13.72f,15.3f,x}:V{x,15.3f,s*13.72f};
                for(int k=1;k<=12;k++){
                    float u=k*PI/24,t=s*(10.45f+3.27f*cosf(u)),y=15.3f+3.18f*sinf(u);
                    V b=i?V{t,y,x}:V{x,y,t};
                    m.beam(a,b,.215f,bronze,brass);
                    m.beam(a-V{0,.126f,0},b-V{0,.126f,0},.067f,ivory,brass);a=b;
                }
            }
        }
    }
    // Recessed red and olive ceiling coffers, with a sloping bed mould
    // beneath each raised border and a bronze grille under the light.
    V down{0,-1,0};
    for(int x=-8;x<=8;x+=8)for(int z=-8;z<=8;z+=8){
        V o{float(x),18.94f,float(z)};
        m.box(o-down*.025f,{2.92f,.036f,2.92f},0x322016,wood);
        for(int j=0;j<4;j++){
            auto p=[&](float a,float b,float y=0){return o+yawed({a,y,b},j*PI/2);};
            auto ledge=[&](float a,float b,float y,float h,C c){
                m.quad(p(-a,a,y),p(a,a,y),p(b,b,h),p(-b,b,h),c,brass);
            };
            ledge(3.71f,3.581f,-.446f,-.438f,gold);
            ledge(3.581f,3.271f,-.438f,-.13f,0x623219);
            ledge(3.271f,3.202f,-.13f,-.174f,ivory);
            ledge(3.202f,3.125f,-.174f,-.014f,bronze);
            ledge(3.125f,3.044f,-.014f,0,gold);
            for(int k=-7;k<=7;k++){
                float a=k*.449f;
                m.quad(p(a-.019f,3.577f,-.441f),p(a+.019f,3.577f,-.441f),
                       p(.914f*a+.019f,3.263f,-.137f),p(.914f*a-.019f,3.263f,-.137f),bronze,brass);
                V u=p(a,3.411f,-.289f);
                m.tri(p(a-.096f,3.443f,-.322f),p(a+.096f,3.443f,-.322f),u+down*.052f,0x956032,brass);
            }
            m.beam(p(0,3.007f),p(3.007f,0),.093f,gold,brass);
            ledge(1.54f,1.464f,-.036f,-.126f,honey);
            ledge(1.464f,1.376f,-.126f,-.126f,gold);
            ledge(1.376f,1.327f,-.126f,0,bronze);
            // Painted corner quatrefoils alternate with lozenge panels.
            bool diamond=(x==0)!=(z==0);
            for(int i=0;i<24;i++){
                auto radial=[&](float t){
                    float a=PI*t/12;
                    V d{cosf(a),0,sinf(a)};
                    return diamond?d/std::max(fabsf(d.x),fabsf(d.z)):d;
                };
                V center=p(2.188f,2.188f);
                V a=radial(i),b=radial(i+1);
                m.tri(center,center+a*.57f,center+b*.57f,0x51512d);
                m.quad(center+a*.57f,center+b*.57f,center+b*.614f+down*.043f,center+a*.614f+down*.043f,gold,brass);
                V u=center+down*.014f;
                m.tri(u+a*.121f,u+b*.121f,u+a*.473f,i%2?0x8a6d28:0x987038);
                m.tri(u+a*.516f,u+(a+b)*.203f,u+b*.49f,0xb18836);
            }
            for(int i=0;i<18;i++){
                auto ray=[&](int k,float r){
                    float t=k*PI/18;
                    return p(1.017f*cosf(t)*r,1.542f+.907f*sinf(t)*r);
                };
                V a=ray(i,1),b=ray(i+1,1);
                m.tri(p(0,1.541f),a,b,0x722d1c);
                m.quad(a,b,ray(i+1,1.05f)+down*.024f,ray(i,1.05f)+down*.024f,gold,brass);
                m.tri(ray(i,.16f)+down*.016f,ray(i+1,.59f)+down*.016f,
                      ray(i,.91f)+down*.016f,i%2?0xab7137:0xc78341);
            }
        }
        // Suspended basket chandelier. Brass rings support staggered
        // ranks of pearl bulbs and a central fluted finial.
        m.cyl(o+down*1.296f,.068f,.211f,1.296f,10,gold,brass);
        for(int k=0;k<3;k++){
            float r=1.117f-.323f*k;
            V hub=o+down*(.362f+.342f*k);
            int n=20-k*5;
            auto ray=[&](float i){return yawed({1,0,0},(i+.331f*k)*2*PI/n);};
            for(int i=0;i<n;i++){
                V dir=ray(i),a=hub+dir*r,b=hub+ray(i+1)*r;
                m.quad(a,b,b+down*.106f,a+down*.106f,i%2?bronze:gold,brass);
                m.quad(a+down*.106f,b+down*.106f,b-ray(i+1)*.063f+down*.106f,
                       a-dir*.063f+down*.106f,ivory,brass);
                if(i%2==0)m.beam(hub-down*.189f,a,.041f,gold,brass);
                V cup=a+down*.059f;
                V lamp=cup+dir*.083f+down*.088f;
                V radial=norm(lamp-cup),side=cross(dir,down),up=cross(side,radial);
                for(int t=0;t<6;t++){
                    auto rim=[&](int k){return side*cosf(k*PI/3)+up*sinf(k*PI/3);};
                    V l=rim(t),v=rim(t+1);
                    m.quad(cup+l*.034f,cup+v*.034f,lamp+v*.073f,lamp+l*.073f,bronze,brass);
                    m.quad(lamp+l*.073f,lamp+v*.073f,lamp+v*.091f+radial*.074f,
                           lamp+l*.091f+radial*.074f,0xffe2b1,1.75f);
                    m.tri(lamp+l*.091f+radial*.074f,lamp+v*.091f+radial*.074f,
                          lamp+radial*.173f,0xf3ead7,1.75f);
                }
            }
        }
        m.sphere(o+down*1.366f,{.127f,.141f,.127f},8,5,0xf1e5d2,1.75f);
    }
}
inline void build(Mesh& m){
    tiers(m);
    for(int j=0;j<4;j++){
        Mesh w;wall(w,j==0,j==2);
        m.append(w,yawed({0,0,-14},j*PI/2),j*PI/2);
    }
    dais(m);ceiling(m);
}
}
