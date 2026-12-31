#pragma once
#include "Geo.h"
// The river cliff of Gellért Hill: shared rock shapes, the cave church door
// and the monastery beside it. City coordinates, in metres.
namespace scene::cliff {
inline float sat(float x){return std::clamp(x,0.f,1.f);}
inline float soft(float x){x=sat(x);return x*x*(3-2*x);}
inline C mix(C a,C b,float f){
    C c=0;f=sat(f);
    for(int shift:{0,8,16})c|=C(std::lerp(float((a>>shift)&255),float((b>>shift)&255),f))<<shift;
    return c;
}
inline float grain(int x,int y,int z){
    uint32_t h=uint32_t(x)*374761393u+uint32_t(y)*668265263u+uint32_t(z)*2147483647u+912931u;
    h=(h^(h>>13))*1274126177u;h^=h>>16;
    return (h&0xffffff)/16777215.f;
}
inline float noise(V p){
    int x=int(floorf(p.x)),y=int(floorf(p.y)),z=int(floorf(p.z));
    float u=soft(p.x-x),v=soft(p.y-y),w=soft(p.z-z);
    auto row=[&](int j,int k){return std::lerp(grain(x,y+j,z+k),grain(x+1,y+j,z+k),u);};
    return std::lerp(std::lerp(row(0,0),row(1,0),v),std::lerp(row(0,1),row(1,1),v),w);
}
// Three octaves, centred on zero, roughly -1 to 1.
inline float rough(V p){return 1.1f*noise(p)+.58f*noise(p*2.13f+V{7,3,1})+.32f*noise(p*4.37f+V{2,9,5})-1.f;}

// Rock beds every four metres. Beds dip a little and wander along the face.
// Thickness varies up the face, and whole blocks have slipped.
inline float bed(V p){
    return (p.y+.035f*p.x-.02f*p.z+4.6f*noise(p*.05f)+1.9f*noise(p*.17f)+3.4f*noise({p.x*.01f,p.y*.15f,p.z*.01f}))/4;
}
inline float ledge(V p){
    float q=bed(p),f=q-floorf(q);
    float crisp=soft(.55f+.75f*rough(p*.055f+V{5,1,8}));
    return p.y+4*(soft((f-.26f)/.46f)-f)*(.2f+.8f*crisp);
}

// The cave church door, and the monastery front along the riverside road.
constexpr V door{657.86f,18.f,1566.37f},out{.7867f,0,.6174f},span{-.6174f,0,.7867f};
// The monastery stands on its mapped plot, OSM 1235815446.
constexpr uint32_t cloisterPlot=1235815446u;
constexpr V cloister{628.4f,9.f,1502.6f},east{.7744f,0,-.6327f},along{.6327f,0,.7744f};
inline float across(V a,V b){return a.x*b.x+a.z*b.z;}

// Distance to the edge of the rock shoulder which carries the hill out to the
// church. Negative on top of the rock, positive on the ground around it.
inline float shoulder(V p){
    p.y=0;
    V q=p-V{634,0,1540};
    float r=length(q),e=sqrtf(q.x*q.x/(32*32)+q.z*q.z/(40*40));
    float knoll=r<1?-32:r*(1-1/e);
    // The spine climbs west, back into the hill.
    constexpr V a{628,0,1541},b{564,0,1549};
    float t=sat(across(p-a,b-a)/across(b-a,b-a));
    float spine=length(p-lerp(a,b,t))-(29+7*t);
    float k=soft(.5f+.5f*(spine-knoll)/14);
    float d=std::lerp(spine,knoll,k)-14*k*(1-k)*.5f;
    d+=2.6f*rough(p*.085f)+1.1f*rough(p*.23f);
    // Stay clear of the road, and leave a pocket for the monastery.
    d=std::max(d,across(p-V{646,0,1500},V{.8534f,0,-.5213f})+3);
    float bay=1-soft((fabsf(across(p-cloister,along))-16.5f)/13);
    d=std::max(d,std::lerp(-40.f,across(p-cloister,east)+9.5f,bay));
    // The church front is one upright face.
    float u=fabsf(across(p-door,span)),w=across(p-door,out);
    float face=(1-soft((u-8)/6))*(1-soft((fabsf(w)-16)/8));
    return std::lerp(d,w+.5f,face);
}
// Height of the top of the shoulder.
inline float crest(V p){
    p.y=0;
    float west=sat((628-p.x)/70);
    return 33.f+17*west*west+1.5f*west+5.4f*rough(p*.062f)+2.1f*rough(p*.19f);
}

// 1 on open rock, 0 on the dressed face around the church door.
inline float wild(V p){
    float u=fabsf(across(p-door,span)),w=fabsf(across(p-door,out));
    return 1-(1-soft((u-7.5f)/3))*(1-soft((w-7)/4))*(1-soft((p.y-29.5f)/3));
}
// Upright ribs and clefts, stretched down the face. 0 in a cleft, 1 on a rib.
inline float rib(V p){
    V q{p.x*.062f,p.y*.017f,p.z*.062f};
    float broad=1-fabsf(rough(q)),narrow=1-fabsf(rough(q*2.9f+V{4,8,2}));
    return sat(.66f*broad+.34f*narrow);
}
// Metres of rock added along the outward direction.
inline float relief(V p){
    float r=rib(p);
    return 3*(1.6f*r-.75f)+1.25f*(.6f-fabsf(rough(V{p.x*.21f,p.y*.09f,p.z*.21f})))+.55f*rough(V{p.x*.55f,p.y*.3f,p.z*.55f});
}

// Stone arch and glazed screen, set back inside the rock.
inline void church(Mesh& m){
    constexpr V up{0,1,0};
    constexpr C pale=0xd8ccb2,shade=0xb9ab8f,iron=0x312b23;
    constexpr int n=20;
    auto arch=[&](int k,float r,float back){
        float a=PI*k/n;
        return door-out*back+span*(r*cosf(a))+up*(1.6f*r*sinf(a));
    };
    for(int j=0;j<n;j++){
        C c=j%2?pale:shade;
        m.quad(arch(j,5.1f,-.55f),arch(j+1,5.1f,-.55f),arch(j+1,6.5f,-.55f),arch(j,6.5f,-.55f),c,.06f);
        m.quad(arch(j,6.5f,-.55f),arch(j+1,6.5f,-.55f),arch(j+1,6.7f,1.6f),arch(j,6.7f,1.6f),shade,.02f);
        m.quad(arch(j,5.1f,-.55f),arch(j,5.f,3.4f),arch(j+1,5.f,3.4f),arch(j+1,5.1f,-.55f),0x8f8269,.02f);
        m.quad(arch(j,5.f,2.7f),arch(j+1,5.f,2.7f),arch(j+1,4.45f,2.7f),arch(j,4.45f,2.7f),pale,.04f);
        m.tri(door-out*3.2f,arch(j,5.f,3.2f),arch(j+1,5.f,3.2f),0x243341,.12f);
    }
    // Mullions, a transom and the double door.
    for(int j=-3;j<=3;j++){
        float u=j*1.22f,h=1.6f*sqrtf(std::max(0.f,4.7f*4.7f-u*u));
        V p=door-out*3.05f+span*u;
        m.beam(p,p+up*h,.17f,iron);
    }
    m.beam(door-out*3.f-span*4.6f+up*3.1f,door-out*3.f+span*4.6f+up*3.1f,.24f,iron);
    for(float s:{-1.f,1.f})
        m.prism(door-out*2.95f+span*(s*.61f)+up*1.5f,span*.55f,up*1.5f,out*.06f,0x96714e);
    // Low parapet on the terrace, open towards the steps.
    constexpr V hub{door.x,18.1f,door.z};
    for(int j=0;j<22;j++){
        auto rim=[&](int k){float a=-.46f*PI+k*.92f*PI/22;return hub+out*(9.75f*cosf(a))+span*(9.75f*sinf(a));};
        if(j>17)continue;
        V a=rim(j),b=rim(j+1);
        m.beam(a+up*.95f,b+up*.95f,.3f,pale,.05f);
        m.cyl(a,.15f,.12f,.9f,6,shade);
    }
    // The white cross stands on the crag above the door.
    V foot=door-out*9+span*-6.5f;
    foot.y=crest(foot)-1.2f;
    m.cyl(foot,2.4f,1.35f,3.6f,9,0xb9ab8f,-6);
    foot.y+=3.3f;
    m.beam(foot,foot+up*9.4f,.65f,0xfff7da,.34f);
    m.beam(foot+up*6.2f-span*2.8f,foot+up*6.2f+span*2.8f,.65f,0xfff7da,.34f);
}

// The Pauline monastery: pale stone, a steep hall roof and small spired towers.
inline void monastery(Mesh& m){
    constexpr V up{0,1,0};
    constexpr C wall=0xd6cab0,trim=0xe6dcc6,plinth=0xa99c82,slate=0x66736b,pane=0x243341;
    const float yaw=atan2f(-along.z,along.x);
    auto at=[&](float u,float y,float back){return cloister+along*u+up*y-east*back;};
    auto box=[&](float u,float y,float back,V s,C c,float g=.05f){m.box(at(u,y+s.y*.5f,back),s,c,g,yaw);};
    // An arched light with a sill. `side` turns it to the end walls.
    auto window=[&](float u,float y,float back,float w,float h,int side=0){
        V a=side?-east*float(side):along,n=side?along*float(side):east;
        V p=at(u,y,back)+n*.05f;
        m.quad(p-a*w,p+a*w,p+a*w+up*h,p-a*w+up*h,pane,.1f);
        for(int k=0;k<6;k++){
            auto rim=[&](int i,float r){float t=PI*i/6;return p+up*h+a*(r*cosf(t))+up*(r*sinf(t));};
            m.tri(p+up*h,rim(k,w),rim(k+1,w),pane,.1f);
            m.quad(rim(k,w)+n*.12f,rim(k,w+.24f)+n*.12f,rim(k+1,w+.24f)+n*.12f,rim(k+1,w)+n*.12f,trim,.08f);
        }
        for(float s:{-1.f,1.f})m.beam(p+a*(s*(w+.12f))+n*.06f,p+a*(s*(w+.12f))+up*h+n*.06f,.24f,trim,.08f);
        m.beam(p-a*(w+.35f)+n*.14f,p+a*(w+.35f)+n*.14f,.3f,trim,.08f);
        m.beam(p+n*.05f,p+up*(h+w*.9f)+n*.05f,.09f,0x6e6047);
    };
    auto spire=[&](float u,float y,float back,float w,float h){
        V tip=at(u,y+h,back);
        for(int k=0;k<4;k++){
            auto corner=[&](int i){return at(u,y,back)+yawed({w,0,0},yaw+PI*.25f+i*PI*.5f)*1.4142f;};
            m.tri(corner(k),corner(k+1),tip,slate,.02f);
        }
        m.beam(tip-up*.3f,tip+up*1.5f,.13f,0xb9a25e);
    };
    auto tower=[&](float u,float back,float w,float h,float roof){
        box(u,-.6f,back,{w,h+.6f,w},wall);
        box(u,-.6f,back,{w+.5f,2.1f,w+.5f},plinth,.02f);
        for(float y:{h-5.1f,h-.35f})box(u,y,back,{w+.5f,.4f,w+.5f},trim,.08f);
        for(float s:{-1.f,1.f})for(float t:{-1.f,1.f})
            m.cyl(at(u+s*w*.44f,h,back+t*w*.44f),.36f,.05f,2.f,6,trim,.06f);
        spire(u,h+.05f,back,w*.5f,roof);
        float front=back-w*.5f;
        for(float s:{-1.f,1.f})window(u+s*w*.21f,h-4.1f,front,w*.11f,2.3f);
        for(int s:{-1,1})window(u+s*w*.5f,h-4.1f,back,w*.13f,2.3f,s);
        for(float y=3.4f;y<h-7;y+=4.3f)window(u,y,front,.5f,1.7f);
    };
    // Hall, with buttresses between tall paired lights.
    box(0,-.6f,5.6f,{21,14.4f,9.4f},wall);
    box(0,-.6f,5.5f,{21.4f,2.1f,9.8f},plinth,.02f);
    for(float y:{4.9f,13.4f})box(0,y,5.5f,{21.3f,.36f,9.8f},trim,.08f);
    for(int i=-2;i<=2;i++){
        float u=i*3.9f;
        for(float s:{-1.f,1.f})window(u+s*.74f,6.6f,.9f,.52f,3.9f);
        if(i)window(u,2.1f,.9f,.62f,1.4f);
        if(i<2){box(u+1.95f,-.4f,.65f,{.62f,11.6f,.9f},wall);box(u+1.95f,11.2f,.7f,{.8f,.35f,.8f},trim);}
    }
    // Round-headed entrance and steps.
    m.prism(at(0,1.7f,.82f),along*.95f,up*1.7f,east*.1f,0x96714e);
    window(0,3.35f,.86f,.95f,.02f);
    for(int k=0;k<3;k++)box(0,-.5f,.1f-k*.42f,{3.6f-.1f*k,1.05f-.3f*k,.5f},trim,.04f);
    // Steep roof, a stepped river gable and dormers.
    constexpr float eave=13.7f,ridge=20.2f;
    V a=at(-10.7f,eave,.5f),b=at(10.7f,eave,.5f),c=at(10.7f,ridge,5.6f),d=at(-10.7f,ridge,5.6f);
    m.quad(a,b,c,d,slate,.02f);
    m.quad(b-east*10.2f,a-east*10.2f,d,c,slate,.02f);
    m.beam(d,c,.3f,trim,.05f);
    for(int j=0;j<7;j++)box(0,eave-.1f+j*.98f,1.35f,{7.6f-1.02f*j,1.f,1.4f},wall);
    for(int j=0;j<7;j++)for(float s:{-1.f,1.f})box(s*(3.62f-.51f*j),eave+.85f+j*.98f,1.35f,{.62f,.2f,1.6f},trim,.08f);
    for(float s:{-1.f,0.f,1.f})window(s*1.45f,eave+.7f,.65f,.42f,s==0?2.7f:1.5f);
    // End towers, a taller one at the church side, and a slim stair turret.
    tower(-12.9f,3.9f,5.4f,18.2f,6.6f);
    tower(13.1f,4.1f,6.2f,22.6f,8.4f);
    V stair=at(8.6f,13.f,1.9f);
    m.cyl(stair,1.25f,1.25f,7.4f,10,wall,.05f);
    m.cyl(stair+up*7.4f,1.5f,1.5f,.35f,10,trim,.08f);
    m.cyl(stair+up*7.75f,1.45f,.04f,5.f,10,slate,.02f);
    for(float t:{-.7f,.7f})window(8.6f+t*1.f,17.2f,.86f,.24f,1.2f);
}
}
