#pragma once
#include "Carving.h"
#include "Geometry.h"

// Upper House Lounge. +Z toward the observer at the south doorway.
namespace scene::lounge {
constexpr C gilt=0xd7ac60,light=0xffdf9f,ochre=0x97622d,pink=0xe09277,
    wall=0xe6d6ba,grey=0xb8b5ad,blue=0x38749b,ruby=0x921f30,
    dark=0x55121e,oak=0x68372a,ink=0x292627,petrol=0x183941;
constexpr float metal=.25f,wood=.5f,granite=.75f,fabric=1.f,lit=1.5f;
constexpr V up{0,1,0},front{0,0,1},right{1,0,0};
inline V radial(float angle){return {cosf(angle),0,sinf(angle)};}
inline void band(Mesh& m,V a,V b,float width,C col,float g=metal){
    V d=norm(V{a.y-b.y,b.x-a.x,0})*(width/2);
    m.quad(a-d,b-d,b+d,a+d,col,g);
}
inline void circle(Mesh& m,V p,float r,C c,float tag,int n=16){
    for(int j=0;j<n;j++){
        float a=j*2*PI/n,b=(j+1)*2*PI/n;
        m.tri(p,p+V{r*cosf(a),r*sinf(a),0},p+V{r*cosf(b),r*sinf(b),0},c,tag);
    }
}
// Sections in bottom-to-top order. Share radial normals along a smooth
// circumference, but keep a sharp break where the moulding changes slope.
struct Section {float y,r,depth=0,x=0,z=0;};
inline void turn(Mesh& m,V p,int n,C c,float tag,std::initializer_list<Section> sections,float folds=0){
    auto at=[&](Section s,float t){
        float f=1+folds*cosf(t*8+1.9f*s.y);
        return p+V{s.x+s.r*f*cosf(t),s.y,s.z+(s.depth?s.depth:s.r)*f*sinf(t)};
    };
    for(auto b=sections.begin()+1;b!=sections.end();++b){
        Section a=*(b-1);
        for(int i=0;i<n;i++){
            float t=2*PI*i/n,u=2*PI*((i+1)%n)/n;
            V A=at(a,t),B=at(*b,t),D=at(a,u),E=at(*b,u);
            if(folds||n<10||a.r==0||b->r==0){m.quad(A,B,E,D,c,tag);continue;}
            auto normal=[&](float angle,V axis){
                V tangent=at(a,angle+.02f)-at(a,angle-.02f);
                return norm(cross(axis,tangent));
            };
            V h=normal(t,B-A),k=normal(u,E-D);
            m.v.insert(m.v.end(),{{A,c,h,tag},{B,c,h,tag},{E,c,k,tag},
                                  {A,c,h,tag},{E,c,k,tag},{D,c,k,tag}});
        }
    }
}
// Raised, folded leaves. Contrasting facets remain legible high on the vault.
inline void leaf(Mesh& m,V a,V b,V side,V lift,C c=gilt){
    V center=lerp(a,b,.58f),v=center+lift;
    m.tri(a,center+side,v,c,metal);m.tri(v,center+side,b,light,metal);
    m.tri(a,v,center-side,ochre,metal);m.tri(v,b,center-side,c,metal);
}
inline void flower(Mesh& m,V p,V u,V v,V n,int count=6){
    for(int j=0;j<count;j++){
        float t=2*PI*j/count;
        leaf(m,p,p+u*cosf(t)+v*sinf(t),(v*cosf(t)-u*sinf(t))*.225f,n);
    }
}
inline void rug(Mesh& m){
    m.box({0,-.063f,0},{10.4f,.12f,28},0x927553,granite);
    // Photo-mapped weave, tessellated for the baked window light.
    for(int i=-6;i<6;++i)for(int j=-16;j<16;++j){
        V p{4.42f*i/6,.005f,13.98f*j/16},a=right*(4.42f/6),b=front*(13.98f/16);
        m.quad(p,p+b,p+a+b,p+a,fabsf(i+.5f)<3.1f||fabsf(i+.5f)>4.3f?blue:0xb4aaa0,fabric);
    }
}
inline void post(Mesh& m,V p){
    turn(m,p,9,gilt,metal,{{.009f,.091f},{.034f,.097f},{.045f,.064f},{.062f,.051f},{.079f,.019f},
        {.755f,.015f},{.768f,.038f},{.781f,.023f},{.819f,.041f},{.868f,0}});
}
inline void rope(Mesh& m,V a,V b,float sag){
    V p=a+up*.775f;
    for(int j=1;j<=10;j++){
        float t=j*.1f;
        V q=lerp(a,b,t)+up*(.775f-4*t*(1-t)*sag);
        m.beam(p,q,.028f,ruby,fabric);p=q;
    }
}
inline void divan(Mesh& m,V p){
    for(int i=0;i<12;i++)
        turn(m,p+radial(i*PI/6)*1.34f,7,oak,wood,{{.008f,.024f},{.094f,.041f},{.153f,.036f}});
    turn(m,p,64,oak,wood,{{.125f,0},{.125f,1.462f},{.181f,1.486f},{.208f,1.48f}});
    turn(m,p,64,ruby,fabric,{{.201f,1.477f},{.25f,1.502f},{.394f,1.532f},{.444f,1.526f},
        {.486f,1.497f},{.533f,1.388f},{.547f,1.195f},{.521f,.837f},{.463f,.733f}});
    turn(m,p,64,0xb53941,fabric,{{.404f,1.531f},{.413f,1.542f},{.43f,1.535f},{.432f,1.523f}});
    turn(m,p,56,0x801927,fabric,{{.48f,.91f},{.58f,.90f},{1.205f,.703f},{1.267f,.677f}});
    turn(m,p,56,petrol,fabric,{{1.24f,.691f},{1.358f,.653f},{1.396f,.593f},{1.4f,.431f}});
    turn(m,p,48,oak,wood,{{1.39f,.49f},{1.427f,.534f},{1.466f,.517f},{1.466f,0}});
    turn(m,p,48,gilt,metal,{{1.419f,.531f},{1.431f,.543f},{1.443f,.528f}});
    // The braid crosses the boundary between green leather and red velvet.
    auto stitch=[&](float a,float h){return p+radial(a)*(.697f-.3f*h)+up*(1.244f+h);};
    for(int i=0;i<18;i++)for(float s:{-1.f,1.f}){
        for(int j=0;j<8;j++){
            float a=(i+j/8.f)*PI/9,b=a+PI/72;
            V v=stitch(a,.046f*s*sinf(18*a)),w=stitch(b,.046f*s*sinf(18*b));
            m.quad(v,w,w+up*.012f,v+up*.012f,light,metal);
            if(j==1||j==5){
                leaf(m,v,stitch(a+.074f,.075f*s),up*.017f,radial(a)*.009f,light);
                leaf(m,v,stitch(a-.06f,.066f*s),up*.012f,radial(a)*.007f);
                leaf(m,v,stitch(a+.059f,.004f*s),up*.014f,radial(a)*.008f,light);
            }
            if(j==2&&s>0){
                V t=radial(a+PI/2);
                flower(m,stitch(a,.003f),t*.038f,up*.029f,radial(a)*.014f,5);
            }
        }
    }
    for(int i=0;i<96;i++){
        float a=i*PI/48;
        V v=p+radial(a)*1.482f+up*.142f,w=p+radial(a+PI/48)*1.482f+up*.142f;
        leaf(m,v,(v+w)*.5f+up*.055f,(w-v)*.104f,radial(a)*.015f,ochre);
    }
}
inline void chimney(Mesh& m,V p){
    turn(m,p,8,gilt,metal,{{-.049f,.033f},{-.027f,.076f},{.009f,.06f}});
    turn(m,p,9,0xf4e8cb,1.75f,{{0,.055f},{.045f,.083f},{.094f,.074f},{.147f,.031f},{.165f,0}});
}
inline void chandelier(Mesh& m,float z){
    V p{0,0,z};
    divan(m,p);
    turn(m,p,18,gilt,metal,{{1.464f,.13f},{1.52f,.145f},{1.554f,.109f},{1.63f,.094f},
        {1.683f,.068f},{2.813f,.068f},{2.832f,.114f},{2.896f,.099f},{2.977f,.188f},
        {3.029f,.14f},{3.14f,.094f},{3.603f,.066f},{4.77f,.036f}});
    for(int j=0;j<12;j++){
        V d=radial(j*PI/6);
        m.rod(p+d*.069f+up*1.614f,p+d*.069f+up*2.838f,.008f,4,light,metal);
    }
    for(int k=0;k<3;k++){
        int n=14-4*k;
        float r=1.018f-.324f*k,h=3.40f+.448f*k;
        V o=p+up*h;
        // Circular pierced brass galleries, carrying side globes and flame shades.
        for(float y:{-.115f,.115f})
            turn(m,o+up*y,n*3,gilt,metal,{{-.025f,r-.023f},{-.018f,r+.022f},{.016f,r+.022f},{.026f,r-.023f}});
        for(int i=0;i<n;i++){
            float a=(i+k*.391f)*2*PI/n;
            V d=radial(a),t=radial(a+PI*.5f),q=o+d*r,stanchion=o+radial(a+PI/n)*r;
            m.rod(stanchion-up*.125f,stanchion+up*.13f,.019f,5,gilt,metal);
            // Cut-glass pendants hang clear of the lower brass moulding.
            V hook=stanchion-up*.133f;
            float drop=k?.18f:(i%2?.29f:.36f);
            m.rod(hook,hook-up*.044f,.006f,4,ochre,metal);
            auto facet=[&](int j){return hook+radial(a+j*PI/3)*.048f-up*(drop*.66f);};
            for(int j=0;j<6;j++){
                V b=facet(j),c=facet(j+1);
                m.tri(hook-up*.04f,b,c,j%2?0xb7d4db:0x819da9,1.25f);
                m.tri(b,hook-up*drop,c,j%2?0xe6f4ed:0x94b6c2,1.25f);
            }
            if(!k){
                m.sphere(q,{.099f,.1f,.099f},9,6,0xf4e8cb,1.75f);
                if(i%2==0)m.sphere(o+d*.668f-up*.307f,{.097f,.096f,.097f},8,5,0xf4e4c9,1.75f);
            }
            for(float s:{-1.f,1.f}){
                leaf(m,stanchion-up*.092f,stanchion+up*.097f+t*(s*.102f),t*.022f,d*.037f);
                leaf(m,stanchion+up*.092f,stanchion-up*.097f+t*(s*.102f),t*.026f,d*.034f);
            }
            V prev=o-up*.435f;
            for(int j=1;j<=6;j++){
                float b=j*PI/12;
                V v=o+d*(r*sinf(b))-up*(.114f+.321f*cosf(b));
                m.beam(prev,v,.026f,gilt,metal);prev=v;
            }
            V elbow=q+up*.127f;
            m.rod(q,elbow,.013f,5,gilt,metal);
            m.beam(elbow,elbow-d*.061f+up*.092f,.035f,gilt,metal);
            chimney(m,elbow-d*.061f+up*.116f);
        }
    }
    chimney(m,p+up*4.795f);
    for(int j=0;j<6;j++){
        auto point=[&](int i){return p+radial((i+.5f)*PI/3)*1.993f;};
        post(m,point(j));rope(m,point(j),point(j+1),.334f);
    }
}
// Polychrome figures representing different trades. Their weight rests
// on one leg. The head and carried object turn independently of the hips.
inline void statue(Mesh& m,int k){
    constexpr C colors[]={0xa38676,0x768880,0xb18b70,0x84919b,0xb9a887,0x967a75,0x81979b};
    const C robe=colors[k%7],linen=k%4==2?0x958475:0xe9d6b6,skin=0xd3c3ad;
    const bool skirt=k%3!=0;
    float shift=k%2?.026f:-.026f;
    int trade=k%5;
    turn(m,{},14,ink,0,{{0,0},{0,.202f},{.04f,.223f},{.071f,.203f},{.071f,0}});
    for(float s:{-1.f,1.f}){
        V foot{s*.084f,.112f,s*shift},knee{s*.068f,.417f,.035f+s*shift};
        m.sphere(foot+front*.046f,{.05f,.042f,.108f},7,4,ink,0);
        m.rod(foot,knee,.042f,6,skirt?skin:oak,0);
        if(!skirt)turn(m,foot,19,linen,0,{{.139f,.044f},{.161f,.068f,.064f,0,.01f},
            {.19f,.065f,.059f,0,.016f},{.247f,.078f,.075f,0,.019f},
            {.324f,.086f,.083f,0,.027f},{.473f,.091f,.1f,-s*.014f},
            {.51f,.083f,.093f,-s*.025f},{.555f,.057f,.071f,-s*.041f}},.062f);
    }
    if(skirt){
        turn(m,{},32,robe,0,{{.222f,.19f,.151f},{.255f,.199f,.157f},{.485f,.161f,.144f,shift},
            {.604f,.139f,.134f,shift},{.69f,.098f,.081f,shift}},.055f);
        turn(m,{},32,ochre,metal,{{.249f,.20f,.158f},{.272f,.198f,.158f}},.056f);
        for(int i=0;i<9;i++){
            float a=(i+.5f)*PI/9;
            V d=radial(a),t=radial(a+PI/2);
            V base=V{shift*.12f,.281f,0}+V{d.x*.192f,0,d.z*.152f}*(1.037f+.081f*cosf(8*a+.56f));
            flower(m,base+up*.028f,t*.019f,up*.03f,d*.009f,5);
            leaf(m,base+up*.044f,base+up*.091f-d*.013f,t*.01f,d*.009f);
        }
        if(k%2){
            for(int i=-5;i<5;i++){
                auto a=[&](float t,float f){return V{shift+t*(.1f+f*.051f),
                    .674f-f*(.224f-.083f*t*t+.056f*t),(.117f+.057f*f)*(1-.44f*t*t)+.012f*cosf(16*t)};};
                float x=i*.2f;
                m.quad(a(x,0),a(x,1),a(x+.2f,1),a(x+.2f,0),linen,0);
            }
        }
    }
    turn(m,{},18,skirt?colors[(k+3)%7]:robe,0,{{.605f,.108f,.099f,shift},
        {.682f,.106f,.094f,shift},{.798f,.136f,.105f,0,.005f},{.878f,.155f,.116f,0,.012f},
        {.957f,.154f,.085f},{1.011f,.049f,.056f}});
    turn(m,{},16,oak,wood,{{.623f,.138f,.12f,shift},{.648f,.127f,.112f,shift},{.679f,.118f,.102f,shift}});
    m.cyl({0,.961f,0},.048f,.041f,.102f,8,skin);
    for(float s:{-1.f,1.f}){
        V sh{s*.145f,.914f,0},e{s*(.188f+.009f*(k%4)),.744f,.034f};
        bool raised=s>0?(trade==0||trade==3):(trade==1);
        V w=raised?V{s*.264f,.949f,.161f}:V{s*.175f,.543f,.098f};
        if(trade==2||trade==4)w={s*.087f,.742f,.174f};
        if(raised)e+=right*(s*.042f)+up*.045f;
        else if(trade==0 || trade==3){
            if(k%2){
                e+=right*(s*.091f);
                w={s*.14f,.639f,.065f};
            }
        }
        V axis=norm(e-sh),u=norm(cross(axis,front));
        V top=sh-axis*.026f,crease=lerp(sh,e,.53f),cuff=e-axis*.016f;
        for(int i=0;i<14;i++){
            auto fold=[&](int j){
                float a=j*PI/7;
                return (u*cosf(a)+cross(u,axis)*sinf(a))*(j%2?.95f:1.05f);
            };
            V a=fold(i),b=fold(i+1);
            m.quad(top+a*.048f,top+b*.048f,crease+b*.066f,crease+a*.066f,linen,0);
            m.quad(crease+a*.066f,crease+b*.066f,cuff+b*.046f,cuff+a*.046f,linen,0);
        }
        m.sphere(sh,{.067f,.063f,.069f},9,5,linen,0);
        m.sphere(e,{.053f,.048f,.054f},8,4,linen,0);
        m.tube(cuff,e,.054f,.055f,10,k%3?robe:ochre,0,u,cross(u,axis));
        V arm=norm(w-e),v=norm(cross(arm,right));
        m.tube(e,w,.038f,.022f,9,skin,0,v,cross(v,arm));
        carving::hand(m,w,s,1.f,skin,raised||trade==2||trade==4);
        if(raised){
            V a=w+up*.262f;
            m.rod(w-up*.848f,a,.011f,6,oak,wood);
            m.beam(a-right*.109f,a+right*.11f,.022f,ink);
            if(trade==1)for(int j=-3;j<4;j++)m.beam(a+right*(j*.033f),a+right*(j*.033f)-front*.066f,.011f,ink);
        }
        m.tri({s*.08f,.978f,.056f},{0,.83f,.127f},{s*.013f,.962f,.092f},linen,0);
        m.rod({s*.091f,.954f,.068f},{0,.832f,.126f},.007f,5,ochre,metal);
    }
    if(trade==2){
        m.box({0,.792f,.194f},{.316f,.024f,.16f},oak,wood);
        m.box({0,.819f,.197f},{.297f,.03f,.151f},linen);
        m.box({0,.841f,.194f},{.316f,.014f,.16f},robe,wood);
        m.rod({-.157f,.815f,.116f},{-.157f,.815f,.272f},.032f,8,robe,wood);
    }
    if(trade==4)turn(m,{0,.754f,.204f},10,petrol,0,{{0,.047f},{.068f,.091f},{.119f,.038f},{.135f,.048f}});
    for(int i=0;i<4;i++)m.sphere({shift*std::max(0.f,1-i/3.f),.69f+i*.04f,.101f+.005f*i},{.011f,.012f,.008f},5,3,gilt,metal);
    Mesh head;
    C hair=k%4==1?0x91806d:0x695c50;
    turn(head,{},20,skin,0,{{0,.028f,.036f,0,.039f},{.032f,.057f,.062f,0,.021f},
        {.07f,.075f,.08f,0,.011f},{.095f,.072f,.079f,0,.004f},{.136f,.075f,.081f},{.171f,.04f}});
    turn(head,{},18,hair,0,{{.059f,.081f,.061f,0,-.044f},{.13f,.085f,.093f,0,-.012f},
        {.17f,.073f,.084f},{.196f,.042f},{.20f,0}});
    for(float s:{-1.f,1.f}){
        head.sphere({s*.072f,.07f,.002f},{.013f,.023f,.012f},5,3,skin);
        head.sphere({s*.031f,.086f,.078f},{.014f,.005f,.005f},6,3,linen);
        head.sphere({s*.031f,.086f,.082f},{.005f,.005f,.003f},6,3,ink);
        band(head,{s*.011f,.097f,.083f},{s*.039f,.102f,.07f},.007f,hair,0);
        band(head,{s*.039f,.102f,.07f},{s*.051f,.098f,.059f},.006f,hair,0);
        head.sphere({s*.068f,.113f,.015f},{.017f,.034f,.029f},6,4,hair,0);
        for(int j=0;j<4;j++){
            V p{s*(.014f+j*.016f),.144f-.003f*j,.068f-.007f*j};
            head.sphere(p,{.021f,.022f,.022f},6,4,hair,0);
        }
        if(!skirt)head.sphere({s*.022f,.047f,.087f},{.027f,.008f,.008f},5,3,hair);
    }
    turn(head,{},7,skin,0,{{.053f,.009f,.007f,0,.089f},{.061f,.014f,.014f,0,.093f},{.099f,.008f,.011f,0,.078f}});
    if(!skirt&&k%2==0)turn(head,{},10,hair,0,{{-.029f,0,0,0,.05f},{.008f,.045f,.039f,0,.044f},{.031f,.059f,.063f,0,.021f}});
    if(skirt&&k%4==1)turn(head,{},12,linen,0,{{.113f,.084f,.08f,0,-.01f},{.154f,.095f,.108f},{.202f,.067f,.08f},{.211f,0}});
    head.sphere({0,.035f,.084f},{.022f,.005f,.005f},5,3,0x996e5b);
    if(!skirt&&k%2)turn(head,{},10,ink,0,{{.125f,.135f},{.136f,.141f},{.139f,.085f},{.209f,.074f},{.22f,0}});
    if(skirt)head.sphere({0,.095f,-.099f},{.059f,.065f,.048f},7,4,k%2?linen:hair);
    m.append(head,{0,1.026f,.004f},(trade-2)*.194f);
}
inline void shrine(Mesh& m,V p){
    turn(m,p,8,ochre,metal,{{0,0},{0,.242f},{.063f,.252f},{.219f,.165f},{.381f,.148f},{.427f,.166f},{.766f,.017f},{.839f,0}});
    for(int i=0;i<8;i++){
        float a=i*PI/4;
        V d=radial(a),t=radial(a+PI/2),q=p+d*.238f;
        V finial=q+up*.052f;
        turn(m,finial,5,gilt,metal,{{0,.043f},{.128f,.029f},{.148f,.036f},{.261f,0}});
        m.beam(q,p+d*.158f+up*.43f,.026f,gilt,metal);
        m.beam(p+d*.158f+up*.43f,p+up*.795f,.019f,light,metal);
        turn(m,q,6,light,metal,{{-.165f,0},{-.123f,.043f},{-.085f,.023f},{.034f,.029f}});
        V niche=p+radial(a+PI/8)*.152f+up*.22f;
        m.tri(niche-t*.042f,niche+t*.042f,niche+up*.129f,oak);
        m.beam(niche-t*.042f,niche+up*.129f,.014f,gilt,metal);
        m.beam(niche+t*.042f,niche+up*.129f,.014f,gilt,metal);
        flower(m,niche+up*.154f,t*.046f,up*.048f,d*.016f,4);
        V prev=q-up*.109f;
        for(int j=1;j<=5;j++){
            V v=p+lerp(d,radial(a+PI/4),j*.2f)*.238f+up*(.11f*sinf(j*PI/5)-.109f);
            m.beam(prev,v,.024f,gilt,metal);prev=v;
        }
    }
}
inline void bench(Mesh& m,float x){
    // Continuous sections through the sprung seat, welting and sloped back.
    auto pad=[&](float half,C c,std::initializer_list<V> profile){
        V a=V{x,0,0}+*profile.begin();
        for(auto it=profile.begin()+1;it!=profile.end();it++){
            V b=V{x,0,0}+*it;
            m.quad(a-right*half,a+right*half,b+right*half,b-right*half,c,fabric);
            for(float s:{-half,half})m.tri(V{x+s,0,0}+*profile.begin(),a+right*s,b+right*s,c,fabric);
            a=b;
        }
    };
    for(float off:{-1.392f,0.f,1.392f})for(float z:{.305f,.819f})
        turn(m,{x+off,0,z},7,oak,wood,{{.009f,.022f},{.18f,.03f},{.26f,.073f}});
    m.box({x,.256f,.564f},{3.015f,.083f,.653f},0xb87641,wood);
    pad(1.494f,ruby,{{0,.296f,.283f},{0,.296f,.886f},{0,.361f,.92f},{0,.441f,.903f},{0,.484f,.835f},
        {0,.496f,.606f},{0,.47f,.313f},{0,.296f,.283f}});
    pad(1.494f,0x821a2b,{{0,.412f,.206f},{0,.413f,.45f},{0,.883f,.387f},{0,1.09f,.364f},
        {0,1.224f,.349f},{0,1.25f,.196f},{0,.412f,.206f}});
    m.box({x,1.197f,.345f},{3.01f,.145f,.056f},petrol,fabric);
    m.box({x,1.317f,.302f},{3.095f,.115f,.216f},oak,wood);
    m.box({x,1.389f,.302f},{3.169f,.036f,.278f},0x955331,wood);
    for(int i=0;i<27;i++){
        V p{x-1.44f+i*.11f,1.14f,.385f};
        flower(m,p,right*.061f,up*.032f,front*.008f,4);
    }
    for(float s:{-1.f,1.f}){
        V p{x+1.461f*s,.452f,.429f};
        V a=p+up*.298f;
        for(int i=1;i<=8;i++){
            float t=i*PI/16;
            V b=p+front*(.431f*sinf(t))+up*(.298f*cosf(t));
            m.quad(a,b,b-up*(b.y-.439f),a-up*(a.y-.439f),dark,fabric);
            m.beam(a,b,.062f,ruby,fabric);a=b;
        }
    }
}
inline void pier(Mesh& m,int j,int offset){
    float x=j*4.f-14;
    V p{x,0,.743f};
    m.box(p+up*.079f,{.866f,.15f,.805f},ochre,metal);
    turn(m,p,24,gilt,metal,{{.151f,.408f},{.196f,.419f},{.237f,.365f},{.273f,.376f},{.311f,.34f}});
    turn(m,p,32,j%2?pink:0xd88c76,granite,{{.303f,.349f},{2.203f,.333f},{4.35f,.311f},{5.612f,.294f}});
    turn(m,p,24,gilt,metal,{{2.132f,.337f},{2.149f,.352f},{2.181f,.343f},{2.218f,.354f},{2.231f,.335f}});
    turn(m,p,20,ochre,metal,{{5.586f,.295f},{5.61f,.324f},{5.651f,.316f},{5.853f,.408f},{5.921f,.421f}});
    for(int i=0;i<16;i++){
        float a=i*PI/8;
        V u=radial(a),v=radial(a+PI/2);
        V b=p+u*.317f+up*5.638f,c=p+u*.424f+up*5.874f;
        leaf(m,b,c,v*.063f,u*.068f);
        for(float s:{-1.f,1.f})leaf(m,b+up*.049f,c+v*(s*.096f)-up*.058f,v*.032f,u*.062f);
        if(i%2==0)m.sphere(c,{.061f,.069f,.053f},7,4,gilt,metal);
    }
    for(int i=0;i<5;i++){
        float w=.824f+i*.052f;
        m.box(p+up*(5.912f+i*.057f),{w,.058f,w},i%2?ochre:gilt,metal);
    }
    for(float s:{-1.f,1.f}){
        if(fabsf(x+s*.48f)>14)continue;
        V q=p+right*(s*.413f)+front*.207f;
        turn(m,q,12,gilt,metal,{{.028f,.157f},{.139f,.154f},{.198f,.094f},{.239f,.105f},
            {.267f,.083f},{2.015f,.067f},{2.087f,.094f},{2.148f,.171f},{2.163f,.195f},{2.205f,.241f},{2.232f,.242f},{2.232f,0}});
        turn(m,q,12,0xeac997,granite,{{.268f,.087f},{2.022f,.071f}});
        for(int i=0;i<8;i++){
            float a=i*PI/4;
            V d=radial(a);
            leaf(m,q+d*.081f+up*2.036f,q+d*.184f+up*2.155f,radial(a+PI/2)*.05f,d*.031f);
        }
        Mesh figure;statue(figure,2*j+(s>0)+offset);
        m.append(figure,q+up*2.231f,s*.827f,1.093f);
        shrine(m,q+up*3.837f);
    }
}
inline void lancet(Mesh& m,float u){
    m.box({u,3.749f,.045f},{1.26f,2.935f,.08f},0xdcecec,lit);
    V o{u,5.215f,.09f};
    for(float s:{-1.f,1.f}){
        V a=o+right*(s*.638f);
        for(int i=1;i<=12;i++){
            float t=i*PI/24;
            V b=o+V{s*.638f*cosf(t),.931f*sinf(t)*(1-.21f*cosf(t)),0};
            m.tri(o,a,b,0xc8dfe9,lit);
            band(m,a+front*.019f,b+front*.019f,.102f,ink,wood);
            band(m,a+front*.023f,b+front*.023f,.021f,gilt);
            a=b;
        }
        m.box({u+s*.628f,3.76f,.109f},{.061f,3.003f,.072f},ink,wood);
        m.box({u+s*.26f,3.76f,.102f},{.009f,2.962f,.009f},ink,0);
    }
    for(int j=0;j<6;j++)m.box({u,2.604f+j*.472f,.113f},{1.237f,.019f,.018f},ink,0);
}
inline void side(Mesh& m,int offset=0){
    m.box({0,5.1f,-.12f},{28,10.2f,.24f},wall);
    m.box({0,1.08f,.061f},{28,2.16f,.122f},grey,granite);
    for(float y:{.115f,2.115f,2.273f})m.box({0,y,.142f},{28,.092f,.14f},ochre,metal);
    for(int j=0;j<246;j++){
        float x=j*.114f-13.97f;
        m.box({x,2.193f,.18f},{.06f,.128f,.071f},gilt,metal);
        flower(m,{x,2.001f,.136f},right*.059f,up*.067f,front*.012f,4);
    }
    for(int i=-3;i<=3;i++){
        float x=i*4.f;
        // Recessed, dark tympanum behind the paired lancets and the oculus.
        V spring{x,5.172f,.022f};
        m.box({x,3.725f,.009f},{2.866f,2.904f,.022f},0x593937,wood);
        for(float s:{-1.f,1.f}){
            V p=spring+right*(1.44f*s);
            for(int n=1;n<=18;n++){
                float a=n*PI/36;
                V q=spring+V{1.44f*s*cosf(a),2.008f*sinf(a)*(1-.18f*cosf(a)),0};
                m.tri(spring,p,q,0x553534,wood);
                V tangent=norm(q-p),normal=V{tangent.y*s,-tangent.x*s,0};
                band(m,p+front*.021f,q+front*.021f,.129f,0x48271d,wood);
                band(m,p+front*.039f,q+front*.039f,.032f,gilt);
                V a1=p+normal*.101f+front*.081f,b1=q+normal*.101f+front*.081f;
                m.beam(a1,b1,.058f,ochre,metal);
                if(n%2)flower(m,(a1+b1)*.5f+front*.031f,normal*.077f,tangent*.078f,front*.024f);
                p=q;
            }
            V capital{x+s*1.661f,5.901f,.192f};
            m.box(capital+up*.137f,{.469f,.122f,.21f},gilt,metal);
            m.box(capital+up*.231f,{.531f,.078f,.255f},ochre,metal);
            for(int k=-2;k<=2;k++){
                V u=capital+right*(k*.082f)+front*.059f;
                leaf(m,u-up*.094f,u+up*.092f+front*.04f,right*.046f,front*.065f);
            }
        }
        turn(m,{x,2.265f,.117f},10,0x744335,wood,{{0,.091f},{.091f,.071f},{2.804f,.063f},{2.93f,.097f},{2.969f,0}});
        for(int k=0;k<26;k++){
            V a{x-.058f,2.382f+k*.101f,.162f};
            band(m,a,a+V{.116f,.073f,.003f},.017f,0xd29964);
        }
        for(float s:{-1.f,1.f}){
            lancet(m,x+s*.725f);
            m.box({x+s*1.667f,4.204f,.097f},{.397f,3.86f,.209f},pink,granite);
        }
        V o{x,6.269f,.091f};
        circle(m,o,.445f,ink,wood,28);
        circle(m,o+front*.01f,.389f,gilt,metal,28);
        circle(m,o+front*.018f,.358f,0xd4ecff,lit,28);
        for(int j=0;j<10;j++){
            float a=j*PI/5;
            band(m,o+front*.029f,o+V{.355f*cosf(a),.355f*sinf(a),.029f},.014f,ink,0);
        }
        circle(m,o+front*.034f,.109f,0xfadfb1,lit);
        bench(m,x);
        for(float s:{-1.f,1.f})post(m,{x+1.334f*s,0,1.66f});
        rope(m,{x-1.334f,0,1.66f},{x+1.334f,0,1.66f},.401f);
        if(i<3)rope(m,{x+1.334f,0,1.66f},{x+2.666f,0,1.66f},.233f);
    }
    for(int j=0;j<8;j++)pier(m,j,offset);
}
inline void portal(Mesh& m){
    m.box({0,5.35f,-.12f},{10.4f,10.7f,.24f},0x988449);
    V o{0,4.312f,.244f};
    m.box({0,2.155f,.121f},{4.64f,4.31f,.242f},0x261914,wood);
    circle(m,{0,8.91f,.03f},.571f,ochre,metal,32);
    circle(m,{0,8.91f,.066f},.512f,ink,0,32);
    for(int j=-5;j<=5;j++)
        m.box({0,8.91f+j*.081f,.077f},{.933f-.0175f*j*j,.016f,.019f},0x4b3935,0);
    for(int j=-3;j<=3;j++){
        float x=.632f*j;
        m.box({x,2.135f,.253f},{.568f,4.149f,.018f},0x231e1d,1.25f);
        for(float y:{.176f,2.49f,4.191f})m.box({x,y,.277f},{.66f,.097f,.092f},oak,wood);
        for(float s:{-1.f,1.f})
            m.box({x+s*.294f,2.13f,.275f},{.055f,4.246f,.074f},oak,wood);
        if(abs(j)>1)m.box({x,1.34f,.279f},{.475f,1.918f,.023f},0xb59a73,fabric);
    }
    m.box({0,5.088f,.303f},{.759f,.766f,.057f},0x472c23,wood);
    circle(m,{0,5.088f,.346f},.326f,ochre,metal,28);
    circle(m,{0,5.088f,.351f},.292f,0x917f62,0,28);
    for(int i=0;i<12;i++){
        float a=i*PI/6;
        V o1{0,5.088f,.36f},d{cosf(a),sinf(a),0};
        band(m,o1+d*.217f,o1+d*.272f,.017f,ink,0);
    }
    band(m,{0,5.088f,.364f},{-.139f,5.175f,.364f},.028f,ink,0);
    band(m,{0,5.088f,.364f},{.178f,5.224f,.364f},.018f,ink,0);
    for(float s:{-1.f,1.f}){
        // The dark glazed fanlight reflects secondary arches and a clock.
        for(int i=0;i<=2;i++){
            float x=.632f*i*s;
            float a=acosf(fabsf(x)/2.318f);
            float h=3.43f*sinf(a)*(1-.205f*cosf(a));
            m.box({x,4.311f+.5f*h,.26f},{.036f,h,.028f},0x4a3428,wood);
        }
        V a0{o.x,o.y,.269f};
        for(int i=1;i<=19;i++){
            float a=i*PI/38;
            V b0{1.268f*s*(1-cosf(a)),o.y+2.031f*sinf(a),.269f};
            band(m,a0,b0,.031f,0x593827,wood);
            a0=b0;
        }
        V prev=o+right*(s*2.318f);
        for(int j=1;j<=36;j++){
            float a=j*PI/72;
            V q=o+V{s*2.318f*cosf(a),3.43f*sinf(a)*(1-.205f*cosf(a)),0};
            m.tri(o,prev,q,0x251e1c,1.25f);
            V tangent=norm(q-prev),n{tangent.y*s,-tangent.x*s,0};
            band(m,prev+front*.014f,q+front*.014f,.542f,0x724021,0);
            for(float v:{-.254f,-.184f,.102f,.245f}){
                V depth=n*v+front*.044f;
                m.beam(prev+depth,q+depth,.067f,gilt,metal);
            }
            V center=(prev+q)*.5f+front*.071f;
            flower(m,center-n*.033f,tangent*.081f,n*.132f,front*.031f,7);
            if(j%2)for(float k:{-.88f,0.f,.88f})
                leaf(m,center+n*.232f,center+n*(.464f-.067f*fabsf(k))+tangent*(k*.156f),tangent*.06f,front*.087f);
            prev=q;
        }
        for(float v:{2.163f,2.372f,2.525f}){
            V p{s*v,0,.298f};
            turn(m,p,11,gilt,metal,{{0,.151f},{.144f,.149f},{.216f,.096f},{4.183f,.096f},{4.286f,.169f},{4.366f,.152f}});
        }
        m.box({s*3.519f,1.061f,.078f},{2.017f,2.097f,.145f},grey,granite);
        m.box({s*3.519f,2.133f,.12f},{2.037f,.121f,.189f},ochre,metal);
        for(int i=-7;i<=7;i++)flower(m,{s*3.519f+.138f*i,2.128f,.219f},right*.062f,up*.051f,front*.021f);
        V p{s*3.34f,2.411f,.412f};
        circle(m,p-front*.389f,.195f,ochre,metal,20);
        flower(m,p-front*.368f,right*.199f,up*.199f,front*.062f,10);
        m.beam(p-front*.403f,p,.089f,ochre,metal);
        m.cyl(p,.049f,.028f,.518f,9,gilt,metal);
        for(int j=-2;j<=2;j++){
            V q=p+right*(j*.197f)+up*(.575f-.145f*abs(j));
            m.beam(p,q,.031f,gilt,metal);
            chimney(m,q);
        }
    }
}
inline V arch(float a,float z,float inset=0){
    return {(4.49f-inset)*sinf(a),6.125f+(4.375f-inset)*cosf(a),z};
}
inline void vault(Mesh& m){
    constexpr float crown=.541f;
    for(int i=-9;i<9;i++){
        float a=crown*i/9,b=crown*(i+1)/9;
        for(int j=-14;j<14;j++)
            m.quad(arch(a,j),arch(b,j),arch(b,j+1),arch(a,j+1),0x826c5e,-1);
    }
    // Broad transverse ribs. The embossed centre band has its own giltwork
    // material. The folded petals and projecting lips catch light separately.
    for(int k=0;k<=7;k++){
        float z=4*k-14;
        for(int i=-27;i<27;i++){
            float a=i*PI/54,b=(i+1)*PI/54;
            V p=arch(a,z,.153f),q=arch(b,z,.153f),u=front*.168f;
            m.quad(p-u,q-u,q+u,p+u,ochre,-2);
            for(float s:{-1.f,1.f}){
                V w=u*s;
                m.quad(p+w,q+w,arch(b,z)+w,arch(a,z)+w,gilt,metal);
                m.beam(p+w,q+w,.047f,light,metal);
            }
            float t=(a+b)*.5f;
            V n{-sinf(t),-cosf(t),0};
            flower(m,(p+q)*.5f+n*.005f,(q-p)*.444f,front*.129f,n*.027f,8);
        }
    }
    for(float s:{-1.f,1.f}){
        for(float a:{crown,crown+.074f}){
            V p=arch(s*a,0,.05f);
            m.beam(p-front*14,p+front*14,.094f,gilt,metal);
        }
        for(int j=-3;j<=3;j++){
            float z=j*4.f;
            // Semicircular side openings intersect the barrel on two
            // curves per bay. Both shells use the same intersection vertices.
            auto seam=[&](float t){return s*acosf(.786f*cosf(t));};
            auto base=[&](float t){return z+2*sinf(t);};
            for(int i=-14;i<14;i++){
                float a=i*PI/28,b=(i+1)*PI/28;
                V p=arch(seam(a),base(a)),q=arch(seam(b),base(b));
                for(int l=0;l<9;l++){
                    auto pt=[&](float t,int l){return arch(s*crown+(seam(t)-s*crown)*l/9,base(t));};
                    m.quad(pt(a,l),pt(a,l+1),pt(b,l+1),pt(b,l),0x8f4d39,-3);
                }
                V A{s*5.205f,p.y,p.z},B{s*5.205f,q.y,q.z};
                m.quad(p,q,B,A,0x775141,-3);
                m.beam(p,q,.086f,gilt,metal);
                V tangent=norm(q-p),lift=norm(V{-s,-cosf(a),-sinf(a)});
                leaf(m,p+lift*.042f,q+lift*.042f,norm(cross(tangent,lift))*.054f,lift*.045f,light);
                for(float x:{4.472f,5.124f}){
                    V u{s*x,p.y,p.z},v{s*x,q.y,q.z};
                    V offset=V{0,-cosf(a),-sinf(a)}*.088f;
                    m.quad(u+offset-right*.116f,v+offset-right*.116f,v+offset+right*.116f,u+offset+right*.116f,ochre,-2);
                    for(float d:{-.121f,.121f})
                        m.beam(u+right*d+offset,v+right*d+offset,.045f,gilt,metal);
                    flower(m,(u+v)*.5f+offset,right*.102f,(v-u)*.44f,offset*.28f,6);
                }
            }
            // Longitudinal gilded ribbon on each side of the painted crown.
            V p=arch(s*(crown+.037f),z,.036f);
            V across=norm(arch(s*(crown+.08f),z)-p),n=norm(V{-p.x,6.125f-p.y,0});
            V w=across*.16f;
            m.quad(p-w-front*2,p+w-front*2,p+w+front*2,p-w+front*2,ochre,-2);
            for(int i=-7;i<=7;i++)flower(m,p+front*(i*.265f),across*.109f,front*.119f,n*.032f,8);
        }
    }
}
inline void build(Mesh& m){
    rug(m);
    Mesh door;
    portal(door);
    for(float s:{-1.f,1.f}){
        Mesh longWall;
        side(longWall,s>0?16:0);
        m.append(longWall,{s*5.2f,0,0},-s*PI/2);
        m.append(door,{0,0,s*14.f},s>0?PI:0);
        chandelier(m,s*5.8f);
    }
    vault(m);
}
}
