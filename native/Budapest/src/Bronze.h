#pragma once
#include "Geometry.h"
// Smooth cast figures. A figure is a distance function made from tapered limbs
// that melt together. `cast` walks a small grid and skins it with one shared
// vertex per cell, so the result is light and has continuous normals.
namespace scene::bronze {
struct Limb {V a,b;float ra,rb,melt;};
inline float blend(float a,float b,float k){
    float h=std::max(k-fabsf(a-b),0.f)/k;
    return std::min(a,b)-h*h*k*.25f;
}
inline float limb(V p,const Limb& s){
    V d=s.b-s.a;
    float t=std::clamp(dot(p-s.a,d)/std::max(1e-6f,dot(d,d)),0.f,1.f);
    return length(p-lerp(s.a,s.b,t))-std::lerp(s.ra,s.rb,t);
}
inline float egg(V p,V c,V r){
    V q{(p.x-c.x)/r.x,(p.y-c.y)/r.y,(p.z-c.z)/r.z},g{q.x/r.x,q.y/r.y,q.z/r.z};
    float k=length(q);
    return k<1e-4f?-std::min({r.x,r.y,r.z}):k*(k-1)/length(g);
}
template<size_t N>inline float figure(V p,const Limb (&limbs)[N],float d=1e3f){
    for(const auto& s:limbs)d=blend(d,limb(p,s),s.melt);
    return d;
}
inline C tone(C a,C b,float f){
    C c=0;f=std::clamp(f,0.f,1.f);
    for(int s:{0,8,16})c|=C(std::lerp(float((a>>s)&255),float((b>>s)&255),f))<<s;
    return c;
}
// Verdigris: pale where rain runs, dark in the folds and undersides.
template<class F>inline C patina(V p,V n,F shape){
    float open=std::clamp(shape(p+n*.34f)/.34f,0.f,1.f);
    float run=.5f+.5f*sinf(p.z*5.3f+1.7f*sinf(p.y*.9f)+p.x*3.1f);
    return tone(0x364d40,0x8ab098,.12f+.62f*open*open+.24f*n.y+.14f*run);
}
template<class F,class Paint>inline void cast(Mesh& m,V at,V lo,V hi,float h,F shape,Paint paint,float glow=-.001f){
    int nx=int((hi.x-lo.x)/h)+2,ny=int((hi.y-lo.y)/h)+2,nz=int((hi.z-lo.z)/h)+2;
    auto id=[&](int i,int j,int k){return (i*ny+j)*nz+k;};
    auto spot=[&](int i,int j,int k){return lo+V{i*h,j*h,k*h};};
    std::vector<float> f(size_t(nx)*ny*nz);
    for(int i=0;i<nx;i++)for(int j=0;j<ny;j++)for(int k=0;k<nz;k++)f[id(i,j,k)]=shape(spot(i,j,k));
    std::vector<int> slot(f.size(),-1);
    std::vector<Vertex> skin;
    for(int i=0;i+1<nx;i++)for(int j=0;j+1<ny;j++)for(int k=0;k+1<nz;k++){
        V sum{};int hits=0;
        for(int e=0;e<12;e++){
            int axis=e/4,u=e&1,v=(e>>1)&1;
            int a[3]={0,0,0};a[(axis+1)%3]=u;a[(axis+2)%3]=v;
            int b[3]={a[0],a[1],a[2]};b[axis]=1;
            float p=f[id(i+a[0],j+a[1],k+a[2])],q=f[id(i+b[0],j+b[1],k+b[2])];
            if((p<0)==(q<0))continue;
            sum+=lerp(spot(i+a[0],j+a[1],k+a[2]),spot(i+b[0],j+b[1],k+b[2]),p/(p-q));hits++;
        }
        if(!hits)continue;
        V p=sum/float(hits);
        constexpr float e=.012f;
        V n=norm(V{shape(p+V{e,0,0})-shape(p-V{e,0,0}),shape(p+V{0,e,0})-shape(p-V{0,e,0}),shape(p+V{0,0,e})-shape(p-V{0,0,e})});
        p-=n*std::clamp(shape(p),-.4f*h,.4f*h);
        slot[id(i,j,k)]=int(skin.size());
        skin.push_back({at+p,paint(p,n),n,glow});
    }
    for(int i=1;i+1<nx;i++)for(int j=1;j+1<ny;j++)for(int k=1;k+1<nz;k++)for(int axis=0;axis<3;axis++){
        int s[3]={0,0,0};s[axis]=1;
        if((f[id(i,j,k)]<0)==(f[id(i+s[0],j+s[1],k+s[2])]<0))continue;
        int u[3]={0,0,0},v[3]={0,0,0};u[(axis+1)%3]=1;v[(axis+2)%3]=1;
        int q[4]={slot[id(i,j,k)],slot[id(i-u[0],j-u[1],k-u[2])],
                  slot[id(i-u[0]-v[0],j-u[1]-v[1],k-u[2]-v[2])],slot[id(i-v[0],j-v[1],k-v[2])]};
        if(q[0]<0||q[1]<0||q[2]<0||q[3]<0)continue;
        for(auto t:{std::array{0,1,2},std::array{0,2,3}}){
            Vertex a=skin[q[t[0]]],b=skin[q[t[1]]],c=skin[q[t[2]]];
            if(dot(cross(b.p-a.p,c.p-a.p),a.n+b.n+c.n)<0)std::swap(b,c);
            m.v.push_back(a);m.v.push_back(b);m.v.push_back(c);
        }
    }
}

// A head with brow, eyes, nose, lips and chin, facing +x. About 1.5 units tall.
inline void head(Mesh& m,V at,V centre,float size,float tip,float grid,bool longHair){
    auto shape=[=](V p){
        V q=(p-centre)/size,r=q;
        q={q.x*cosf(tip)+q.y*sinf(tip),q.y*cosf(tip)-q.x*sinf(tip),q.z};
        float d=egg(q,{0,0,0},{.55f,.74f,.5f});
        d=blend(d,egg(q,{.22f,-.36f,0},{.32f,.34f,.33f}),.2f);
        d=blend(d,limb(q,{{.45f,-.6f,0},{.46f,-.59f,0},.11f,.11f,0}),.14f);          // chin
        d=blend(d,limb(q,{{.47f,.17f,-.17f},{.47f,.17f,.17f},.09f,.09f,0}),.16f);     // brow
        for(float s:{-1.f,1.f}){
            V e{q.x,q.y,q.z*s};
            d=-blend(-d,length(e-V{.59f,.03f,.2f})-.085f,.12f);                       // eye socket
            d=blend(d,egg(e,{.475f,.02f,.2f},{.08f,.05f,.1f}),.03f);                  // eye
            d=blend(d,egg(e,{.35f,-.2f,.26f},{.15f,.16f,.13f}),.14f);                 // cheek
        }
        d=blend(d,limb(q,{{.53f,.12f,0},{.64f,-.15f,0},.055f,.075f,0}),.08f);         // nose
        d=blend(d,egg(q,{.525f,-.32f,0},{.09f,.04f,.17f}),.04f);                      // lips
        d=blend(d,egg(q,{.505f,-.41f,0},{.09f,.045f,.13f}),.04f);
        float wave=.045f*sinf(15*q.y+5*fabsf(q.z)+4*q.x);
        d=std::min(d,egg(q,{-.16f,.17f,0},{.61f,.68f,.62f})+wave);                    // hair
        if(longHair)d=blend(d,egg(q,{-.52f,-.22f,0},{.34f,.42f,.42f})+wave,.12f);
        d=blend(d,limb(r,{{-.18f,-1.2f,0},{-.1f,-.5f,0},.35f,.31f,0}),.12f);           // neck
        return d*size;
    };
    V half{1.2f*size,1.05f*size,.85f*size};
    cast(m,at,centre-half,centre+half,grid,shape,[&](V p,V n){return patina(p,n,shape);});
}

// Left of the monument: a striding figure lifts a torch in both hands.
inline void torchBearer(Mesh& m,V at){
    constexpr Limb body[]={
        {{0,2.75f,-.24f},{.62f,1.6f,-.36f},.36f,.24f,.22f},{{.62f,1.6f,-.36f},{.42f,.24f,-.4f},.23f,.13f,.1f},{{.4f,.2f,-.4f},{.88f,.13f,-.42f},.14f,.09f,.1f},
        {{0,2.75f,.24f},{-.2f,1.45f,.36f},.36f,.24f,.22f},{{-.2f,1.45f,.36f},{-.72f,.26f,.4f},.23f,.13f,.1f},{{-.72f,.22f,.4f},{-.26f,.13f,.45f},.14f,.09f,.1f},
        {{0,2.8f,0},{.1f,3.5f,0},.42f,.36f,.3f},{{.1f,3.5f,0},{.16f,4.15f,0},.38f,.44f,.3f},{{.14f,4.35f,-.52f},{.14f,4.35f,.52f},.25f,.25f,.25f},
        {{.17f,4.4f,0},{.24f,4.85f,0},.17f,.15f,.12f},
        {{.14f,4.42f,.58f},{.34f,5.15f,.82f},.21f,.16f,.14f},{{.34f,5.15f,.82f},{.56f,5.98f,.42f},.16f,.1f,.08f},
        {{.14f,4.42f,-.58f},{.4f,5.1f,-.62f},.21f,.16f,.14f},{{.4f,5.1f,-.62f},{.58f,5.72f,.12f},.16f,.1f,.08f},
        {{.56f,5.98f,.42f},{.58f,6.1f,.32f},.13f,.13f,.08f},{{.58f,5.72f,.12f},{.58f,5.8f,.24f},.13f,.13f,.08f}};
    auto shape=[&](V p){
        float d=figure(p,body);
        // Cloth from the hips, blown back in long folds.
        float fold=.055f*sinf(9*p.z+3.2f*p.y+4*p.x);
        d=blend(d,limb(p,{{-.12f,2.85f,.05f},{-1.12f,.8f,0},.42f,.34f,0})+fold,.2f);
        d=blend(d,limb(p,{{.1f,2.8f,-.1f},{.2f,2.f,.1f},.46f,.3f,0})+fold,.15f);
        // Torch: a tapered shaft and a flared bowl.
        d=std::min(d,limb(p,{{.56f,5.35f,.28f},{.6f,6.75f,.28f},.07f,.11f,0}));
        d=blend(d,egg(p,{.61f,6.9f,.28f},{.27f,.2f,.27f}),.1f);
        return d;
    };
    cast(m,at,{-1.75f,.02f,-1.2f},{1.3f,7.3f,1.3f},.105f,shape,[&](V p,V n){return patina(p,n,shape);});
    head(m,at,{.26f,5.12f,0},.46f,.3f,.05f,false);
    auto flame=[](V p){
        p-=V{.61f,6.98f,.28f};
        float t=std::clamp(p.y/1.35f,0.f,1.f),s=.1f*sinf(5.2f*p.y)*t;
        float r=.27f*powf(std::max(0.f,1-t),.75f)*(1+.16f*sinf(5*atan2f(p.z,p.x)+4*p.y));
        return std::max(length(V{p.x-s,0,p.z+.7f*s})-r,std::max(-p.y,p.y-1.33f))*.75f;
    };
    cast(m,at,{.1f,6.85f,-.25f},{1.15f,8.5f,.8f},.095f,flame,[](V p,V){return tone(0xe58a2e,0xffd884,(p.y-6.9f)/1.1f);},.7f);
}

// Right of the monument: a hero with one fist raised holds a dragon by the neck.
inline void dragonSlayer(Mesh& m,V at){
    constexpr Limb hero[]={
        {{-.1f,2.8f,-.25f},{.2f,1.6f,-.62f},.36f,.24f,.22f},{{.2f,1.6f,-.62f},{-.2f,.26f,-.78f},.23f,.13f,.1f},{{-.2f,.2f,-.78f},{.26f,.13f,-.84f},.14f,.09f,.1f},
        {{-.1f,2.8f,.25f},{.62f,2.1f,.5f},.36f,.25f,.22f},{{.62f,2.1f,.5f},{.4f,1.05f,.55f},.23f,.14f,.1f},{{.4f,1.02f,.55f},{.82f,.98f,.58f},.14f,.1f,.1f},
        {{-.1f,2.85f,0},{.08f,3.5f,0},.41f,.36f,.3f},{{.08f,3.5f,0},{.24f,4.15f,0},.38f,.45f,.3f},{{.24f,4.32f,-.54f},{.24f,4.32f,.54f},.26f,.26f,.25f},
        {{.27f,4.4f,0},{.4f,4.85f,.03f},.17f,.15f,.12f},
        {{.22f,4.4f,-.6f},{.05f,5.1f,-1.02f},.22f,.17f,.14f},{{.05f,5.1f,-1.02f},{.24f,5.95f,-.86f},.17f,.11f,.08f},{{.24f,6.02f,-.86f},{.27f,6.12f,-.86f},.17f,.16f,.06f},
        {{.24f,4.36f,.6f},{.72f,3.72f,.98f},.22f,.17f,.14f},{{.72f,3.72f,.98f},{1.16f,3.1f,.74f},.17f,.12f,.08f}};
    constexpr Limb beast[]={
        {{-1.35f,.16f,-1.05f},{-1.55f,.3f,-.2f},.05f,.17f,.12f},{{-1.55f,.3f,-.2f},{-1.1f,.45f,.75f},.17f,.32f,.18f},
        {{-1.1f,.45f,.75f},{-.1f,.55f,1.15f},.32f,.45f,.2f},{{-.1f,.55f,1.15f},{.8f,.55f,.85f},.45f,.42f,.2f},
        {{.8f,.55f,.85f},{1.3f,1.3f,.55f},.4f,.27f,.18f},{{1.3f,1.3f,.55f},{1.22f,2.45f,.68f},.26f,.18f,.14f},{{1.22f,2.45f,.68f},{1.3f,3.f,.72f},.18f,.2f,.1f},
        {{1.3f,3.05f,.72f},{1.95f,3.2f,.7f},.23f,.1f,.1f},{{1.32f,2.92f,.72f},{1.82f,2.78f,.7f},.15f,.06f,.05f},
        {{1.2f,3.2f,.62f},{.92f,3.55f,.54f},.08f,.02f,.04f},{{1.2f,3.2f,.84f},{.95f,3.55f,.96f},.08f,.02f,.04f},
        {{.55f,.5f,1.2f},{.95f,.12f,1.5f},.2f,.1f,.12f},{{-.6f,.45f,1.2f},{-.5f,.12f,1.6f},.2f,.1f,.12f}};
    auto shape=[&](V p){
        float d=figure(p,hero);
        d=blend(d,limb(p,{{-.1f,2.85f,0},{.12f,2.35f,0},.44f,.34f,0})+.05f*sinf(11*p.z+3*p.y),.12f);
        float s=figure(p,beast)+.025f*sinf(15*(p.x+p.z)+6*p.y);
        // One ribbed wing, folded up behind the hero.
        V w=p-V{-.75f,.75f,1.05f};
        float u=w.y/2.3f;
        if(u>-.1f&&u<1.1f){
            float edge=.95f*(1-u)*(.55f+.45f*fabsf(sinf(1.4f+7*w.x)))+.1f;
            float wing=std::max({fabsf(w.z-.25f*u+.07f*sinf(8*w.x))-.065f,fabsf(w.x+.45f*u)-edge,-w.y,w.y-2.3f});
            s=blend(s,wing*.8f,.1f);
        }
        return std::min(d,s);
    };
    cast(m,at,{-2.1f,.02f,-1.5f},{2.2f,6.45f,1.95f},.108f,shape,[&](V p,V n){return patina(p,n,shape);});
    head(m,at,{.42f,5.12f,.03f},.46f,-.12f,.05f,false);
}

// The Liberty Statue: feet at the origin, river on +x. The palm leaf is separate.
inline void liberty(Mesh& m,V at){
    struct Hem {float y,x,depth,width;};
    constexpr Hem hems[]={{-.1f,-.42f,1.32f,1.38f},{.9f,-.4f,1.22f,1.3f},{2.6f,-.3f,1.16f,1.24f},{4.4f,-.12f,1.12f,1.26f},
        {5.7f,-.02f,1.04f,1.24f},{6.7f,.02f,.84f,1.02f},{7.25f,.04f,.74f,.9f},{7.9f,.08f,.84f,1.02f}};
    constexpr Limb upper[]={
        {{.06f,7.1f,0},{.12f,8.1f,0},.72f,.8f,.4f},{{.08f,8.75f,-.62f},{.08f,8.75f,.62f},.68f,.68f,.5f},
        {{.62f,8.62f,-.42f},{.66f,8.56f,-.42f},.36f,.36f,.3f},{{.62f,8.62f,.42f},{.66f,8.56f,.42f},.36f,.36f,.3f},
        {{.06f,9.2f,-.95f},{.06f,9.2f,.95f},.42f,.42f,.4f},{{.1f,9.3f,0},{.2f,10.1f,0},.36f,.31f,.2f}};
    auto shape=[&](V p){
        // Long folds gather at the belt and swing out at the hem.
        int k=0;while(k<6&&p.y>hems[k+1].y)k++;
        const Hem& a=hems[k];const Hem& b=hems[k+1];
        float t=std::clamp((p.y-a.y)/(b.y-a.y),0.f,1.f);
        t=t*t*(3-2*t);
        float cx=std::lerp(a.x,b.x,t),rx=std::lerp(a.depth,b.depth,t),rz=std::lerp(a.width,b.width,t);
        float dx=p.x-cx,ang=atan2f(p.z/rz,dx/rx);
        float loose=std::clamp((7.f-p.y)/4.5f,0.f,1.f);
        float pleat=sinf(13*ang+.34f*p.y)+.55f*sinf(7*ang-.21f*p.y+1.1f);
        float skirt=(sqrtf(dx*dx/(rx*rx)+p.z*p.z/(rz*rz))-1)*std::min(rx,rz)-.115f*loose*pleat;
        // The left knee shows through the cloth.
        skirt=blend(skirt,limb(p,{{.35f,5.6f,-.42f},{.78f,3.5f,-.45f},.55f,.4f,0}),.6f);
        float d=std::max(skirt,p.y-7.55f)*.8f;
        d=blend(d,figure(p,upper),.25f);
        d+=.03f*sinf(9*p.z+2.5f*p.y)*std::clamp((9.2f-p.y)*2,0.f,1.f)*(p.y>7.4f?1.f:0.f);
        // Belt.
        d=blend(d,std::max(fabsf(p.y-7.2f)-.24f,sqrtf((p.x-.04f)*(p.x-.04f)/(.95f*.95f)+p.z*p.z/(1.13f*1.13f))*.95f-.95f),.12f);
        for(float s:{-1.f,1.f}){
            V q{p.x,p.y,p.z*s};
            float arm=limb(q,{{.06f,9.25f,1.f},{.42f,11.45f,2.2f},.42f,.31f,0});
            arm=blend(arm,limb(q,{{.42f,11.45f,2.2f},{.42f,13.75f,2.75f},.29f,.17f,0}),.12f);
            arm=blend(arm,egg(q,{.42f,14.05f,2.82f},{.24f,.36f,.2f}),.12f);
            // Loose sleeve hanging from the raised arm.
            float sleeve=limb(q,{{.02f,9.35f,1.2f},{.3f,11.15f,2.2f},.52f,.56f,0});
            sleeve=blend(sleeve,limb(q,{{.18f,10.9f,2.25f},{-.35f,9.2f,2.05f},.5f,.2f,0}),.35f);
            sleeve+=.04f*sinf(6*q.z+4*q.y);
            d=blend(d,std::min(arm,sleeve),.22f);
        }
        return d;
    };
    cast(m,at,{-2.4f,-.04f,-3.4f},{1.8f,14.7f,3.4f},.19f,shape,[&](V p,V n){return patina(p,n,shape);});
    // The head has its own finer grid. She looks up and out over the river.
    head(m,at,{.3f,10.72f,0},1,.2f,.075f,true);
}
}
