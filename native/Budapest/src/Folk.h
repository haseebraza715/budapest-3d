#pragma once
// Ten detailed bodies for people close to the camera. All geometry is built
// here from profiles and patches. Vertices carry a palette slot and a two-bone
// binding, so the browser can dress and pose one mesh in many ways.
#include "Geometry.h"
#include <functional>
#include <map>
#include <tuple>

namespace scene::folk {
struct Vert { float x,y,z; int8_t nx,ny,nz,gain; uint8_t mat,bones,weight,part; };
static_assert(sizeof(Vert)==20);
// The order of these three lists is shared with browser/folk.js.
enum Mat{skin,hair,top,legs,shoe,sole,lining,trim,lip,white,iris,brow,jaw,gold,tie,felt,band,bag,belt,bagFlap};
enum Bone{pelvis,chest,head,upperL,foreL,upperR,foreR,thighL,shinL,footL,thighR,shinR,footR};
enum Part{body,hatPart,bagPart,tiePart,bracelet,longHair,midHair,bun,earring};
enum Outfit{jacket,coat,suit,tee,sleeveless,dress};
struct Kind{bool female;Outfit outfit;float jaw,nose,brow,build;};
// Five men and five women. browser/folk.js picks one from the wearer's clothes.
constexpr Kind kinds[10]={
    {false,jacket,1.f,1.f,1.f,1.f},{false,jacket,1.08f,1.16f,1.15f,1.04f},{false,coat,.97f,1.08f,.9f,1.f},
    {false,suit,1.03f,.94f,1.f,1.01f},{false,tee,1.05f,1.02f,1.1f,.97f},
    {true,jacket,.93f,.86f,.8f,1.f},{true,coat,.9f,.9f,.75f,1.f},{true,dress,.88f,.8f,.72f,.97f},
    {true,sleeveless,.91f,.84f,.78f,.98f},{true,tee,.95f,.92f,.85f,1.02f}};

struct Bind{int a,b;float w;}; // w is the share of bone b
struct Point{V p;int mat;Bind bind;float gain=1;V out{0,0,0};};
struct Model{std::vector<Vert> v;std::vector<uint16_t> i;};

inline float smooth(float a,float b,float x){float t=std::clamp((x-a)/(b-a),0.f,1.f);return t*t*(3-2*t);}
inline float bell(float x,float w){return expf(-(x*x)/(w*w));}

// A grid of points with smooth shared normals. Repeated positions (seams and
// colour borders) share one normal, so borders stay crisp in colour only.
inline void surface(Model& m,int rows,int cols,bool closed,const std::function<Point(int,int)>& at,int part=body){
    std::vector<Point> g(rows*cols);
    for(int r=0;r<rows;r++)for(int c=0;c<cols;c++)g[r*cols+c]=at(r,c);
    using Key=std::array<int,3>;
    auto key=[](V p){return Key{int(lroundf(p.x*20000)),int(lroundf(p.y*20000)),int(lroundf(p.z*20000))};};
    std::map<Key,V> normals;
    const int span=closed?cols:cols-1;
    auto face=[&](int a,int b,int c){
        V n=cross(g[b].p-g[a].p,g[c].p-g[a].p);
        if(dot(n,n)<1e-16f)return;
        V hint=g[a].out+g[b].out+g[c].out;
        if(dot(n,hint)<0)n=-n;
        for(int k:{a,b,c}){auto& s=normals[key(g[k].p)];s+=n;}
    };
    for(int r=0;r+1<rows;r++)for(int c=0;c<span;c++){
        int a=r*cols+c,b=r*cols+(c+1)%cols,d=a+cols,e=b+cols;
        face(a,b,e);face(a,e,d);
    }
    size_t base=m.v.size();
    for(auto& q:g){
        V n=normals.count(key(q.p))?normals[key(q.p)]:q.out;
        n=norm(n);
        auto s8=[](float x){return int8_t(std::clamp(lroundf(x*127),-127L,127L));};
        m.v.push_back({q.p.x,q.p.y,q.p.z,s8(n.x),s8(n.y),s8(n.z),int8_t(std::clamp(lroundf(q.gain*100),0L,127L)),
            uint8_t(q.mat),uint8_t(q.bind.a|q.bind.b<<4),uint8_t(lroundf(std::clamp(q.bind.w,0.f,1.f)*255)),uint8_t(part)});
    }
    for(int r=0;r+1<rows;r++)for(int c=0;c<span;c++){
        unsigned a=base+r*cols+c,b=base+r*cols+(c+1)%cols,d=a+cols,e=b+cols;
        auto tri=[&](unsigned x,unsigned y,unsigned z){
            auto p=[&](unsigned k){return V{m.v[k].x,m.v[k].y,m.v[k].z};};
            V n=cross(p(y)-p(x),p(z)-p(x));
            if(dot(n,n)<1e-16f)return;
            m.i.push_back(x);m.i.push_back(y);m.i.push_back(z);
        };
        tri(a,b,e);tri(a,e,d);
    }
}

// One horizontal ring of a lofted limb or trunk.
struct Row{float y,rx,front,back,zc;};
inline Row sample(const std::vector<Row>& t,float y){
    if(y<=t.front().y)return {y,t.front().rx,t.front().front,t.front().back,t.front().zc};
    for(size_t k=1;k<t.size();k++)if(y<=t[k].y){
        auto& a=t[k-1];auto& b=t[k];float u=(y-a.y)/std::max(1e-6f,b.y-a.y);
        return {y,std::lerp(a.rx,b.rx,u),std::lerp(a.front,b.front,u),std::lerp(a.back,b.back,u),std::lerp(a.zc,b.zc,u)};
    }
    auto& b=t.back();return {y,b.rx,b.front,b.back,b.zc};
}
// Point on a squared-off ellipse. e below one makes flatter fronts and sides.
inline V ring(const Row& r,float angle,float e,float x=0){
    float s=sinf(angle),c=cosf(angle);
    float sx=copysignf(powf(fabsf(s),e),s),cz=copysignf(powf(fabsf(c),e),c);
    return {x+r.rx*sx,r.y,r.zc+cz*(c>0?r.front:r.back)};
}
inline float frontZ(const Row& r,float x,float e){
    float u=std::min(1.f,fabsf(x)/std::max(1e-5f,r.rx));
    return r.zc+r.front*powf(std::max(0.f,1-powf(u,2/e)),e/2);
}
// A flat strip that hugs a surface: each section is a left and a right edge.
inline void strip(Model& m,const std::vector<std::array<Point,2>>& s,int part=body){
    surface(m,int(s.size()),2,false,[&](int r,int c){Point p=s[r][c];if(dot(p.out,p.out)==0)p.out={0,0,1};return p;},part);
}
// A tube along a path, used for fingers, straps and rims.
inline void tube(Model& m,const std::vector<V>& path,const std::vector<float>& rx,const std::vector<float>& rz,
                 int sides,const std::vector<int>& mat,const std::vector<Bind>& bind,int part=body){
    int n=int(path.size());
    surface(m,n,sides,true,[&](int r,int c){
        float a=c*2*PI/sides;
        V along=norm(path[std::min(r+1,n-1)]-path[std::max(r-1,0)]);
        V u=norm(cross(along,fabsf(along.z)>.9f?V{0,1,0}:V{0,0,1})),v=norm(cross(u,along));
        V out=u*(cosf(a)*rx[r])+v*(sinf(a)*rz[r]);
        return Point{path[r]+out,mat[r],bind[r],1,u*cosf(a)+v*sinf(a)};
    },part);
}
inline void ellipsoid(Model& m,V c,V r,int cols,int rows,int mat,Bind bind,int part=body,float gain=1){
    surface(m,rows,cols,true,[&](int j,int i){
        float a=i*2*PI/cols,b=PI*(float(j)/(rows-1)-.5f);
        V d{sinf(a)*cosf(b),sinf(b),cosf(a)*cosf(b)};
        return Point{c+V{d.x*r.x,d.y*r.y,d.z*r.z},mat,bind,gain,d};
    },part);
}

constexpr float headY=1.597f,headZ=.035f;

inline void addHead(Model& m,const Kind& k){
    const float j=k.jaw;
    // y is measured from the centre of the skull.
    const std::vector<Row> shape={
        {-.117f,.000f,.000f,.000f,.050f},{-.113f,.016f*j,.022f,.010f,.050f},{-.104f,.033f*j,.038f,.026f,.040f},
        {-.092f,.047f*j,.056f,.046f,.025f},{-.076f,.057f*j,.070f,.060f,.015f},{-.058f,.064f*j,.081f,.066f,.010f},
        {-.040f,.069f,.086f,.080f,.006f},{-.022f,.073f,.089f,.090f,.002f},{-.004f,.074f,.089f,.096f,0},
        {.012f,.075f,.088f,.099f,0},{.030f,.076f,.093f,.100f,0},{.050f,.076f,.094f,.099f,0},
        {.072f,.072f,.087f,.092f,0},{.092f,.062f,.072f,.078f,0},{.108f,.045f,.050f,.056f,0},
        {.119f,.025f,.027f,.031f,0},{.124f,0,0,0,0}};
    const float ys[]={-.117f,-.113f,-.106f,-.098f,-.090f,-.082f,-.074f,-.068f,-.063f,-.058f,-.053f,-.048f,-.043f,
        -.037f,-.031f,-.025f,-.018f,-.011f,-.004f,.003f,.010f,.018f,.026f,.036f,.048f,.062f,.078f,.093f,.108f,.119f,.124f};
    // Sculpted relief: sockets, brow ridge, nose, mouth, chin and cheekbones.
    auto relief=[&](float x,float y){
        float d=0;
        for(float s:{-1.f,1.f}){
            d-=.0085f*bell(x-s*.030f,.0125f)*bell(y-.001f,.0105f);
            d+=.0024f*bell(x-s*.047f,.016f)*bell(y+.022f,.018f);
        }
        d+=.0036f*k.brow*bell(y-.019f,.008f)*bell(x,.050f);
        float ridge=y>.016f?0:y>-.028f?std::lerp(.15f,1.f,smooth(.016f,-.028f,y)):smooth(-.042f,-.030f,y);
        d+=.0215f*k.nose*ridge*bell(x,.0072f+.0045f*smooth(-.008f,-.030f,y));
        d+=.0042f*bell(y+.0535f,.0042f)*bell(x,.019f)+.0040f*bell(y+.0645f,.0042f)*bell(x,.017f);
        d-=.0030f*bell(y+.059f,.0022f)*bell(x,.022f);
        d+=.0046f*bell(y+.094f,.012f)*bell(x,.022f);
        return d;
    };
    auto zAt=[&](float x,float y){Row r=sample(shape,y);return frontZ(r,x,.92f)+relief(x,y)+headZ;};
    const int cols=40,rows=int(std::size(ys));
    const Bind h{head,head,0};
    surface(m,rows,cols,true,[&](int ri,int c){
        float phi=c*2*PI/cols,a=phi-.46f*sinf(phi); // denser columns across the face
        Row r=sample(shape,ys[ri]);
        V p=ring(r,a,.92f);
        float fw=std::max(0.f,cosf(a));
        p.z+=relief(p.x,r.y)*fw;
        V out{sinf(a),(r.y>.07f?1.2f:r.y<-.09f?-.8f:0),cosf(a)};
        int mat=skin;
        if(r.y<-.046f&&cosf(a)>-.25f&&!(r.y>-.072f&&r.y<-.046f&&fabsf(p.x)<.022f))mat=jaw;
        float gain=1;
        for(float s:{-1.f,1.f}){
            gain-=.10f*bell(p.x-s*.030f,.013f)*bell(r.y-.005f,.009f)*fw;
            gain-=.22f*bell(p.x-s*.0085f,.0055f)*bell(r.y+.036f,.0045f)*fw;
        }
        if(r.y<-.095f)gain*=.88f;
        return Point{{p.x,p.y+headY,p.z+headZ},mat,h,gain,out};
    });
    auto facePoint=[&](float x,float y,float lift,int mat,float gain=1){
        return Point{{x,y+headY,zAt(x,y)+lift},mat,h,gain,{x*6,0,1}};
    };
    const float thick=k.female?.0022f:.0036f;
    for(float s:{-1.f,1.f}){
        const float cx=s*.030f;
        const float depth=zAt(cx,.001f)+.0050f;
        auto eyePoint=[&](float x,float y,float lift,int mat,float gain=1){
            return Point{{x,y+headY,depth-9.f*(x-cx)*(x-cx)+lift},mat,h,gain,{(x-cx)*12,0,1}};
        };
        std::vector<std::array<Point,2>> eye,lid,brows;
        for(int i=0;i<=8;i++){
            float t=i/8.f,x=cx+(t-.5f)*.029f,arc=sinf(PI*t);
            eye.push_back({eyePoint(x,.001f+.0058f*arc,0,white,.92f),eyePoint(x,.001f-.0046f*arc,0,white,.88f)});
            lid.push_back({eyePoint(x,.0016f+.0078f*arc,.0010f,brow,.8f),eyePoint(x,.0008f+.0054f*arc,.0012f,brow,.8f)});
            float bx=cx+(t-.5f)*.038f+s*.002f,by=.0195f+.0050f*sinf(PI*std::min(1.f,t*.95f))-(s<0?.0016f*(1-t):.0016f*t);
            float w=thick*(.35f+.65f*sinf(PI*(.12f+.76f*t)));
            brows.push_back({facePoint(bx,by+w,.0030f,brow),facePoint(bx,by-w*.45f,.0030f,brow)});
        }
        strip(m,eye);strip(m,lid);strip(m,brows);
        // Iris and pupil, clipped by the lids.
        for(auto [radius,mat,lift,gain]:{std::tuple{.0058f,int(iris),.0007f,1.f},std::tuple{.0027f,int(iris),.0013f,.3f}}){
            float ix=cx-s*.0012f;
            surface(m,2,11,false,[&](int r,int c){
                float a=c*2*PI/10,u=r?radius:0;
                return eyePoint(ix+cosf(a)*u,std::clamp(.0012f+sinf(a)*u,-.0034f,.0060f),lift,mat,gain);
            });
        }
        // Ears.
        ellipsoid(m,{s*.0755f,headY-.010f,headZ-.006f},{.0085f,.024f,.016f},8,6,skin,h);
        ellipsoid(m,{s*.0825f,headY-.009f,headZ-.003f},{.0022f,.012f,.008f},8,4,skin,h,body,.72f);
        ellipsoid(m,{s*.078f,headY-.043f,headZ-.004f},{.0045f,.0085f,.0045f},8,5,gold,h,earring);
    }
    // Lips follow the sculpted mouth.
    std::vector<std::array<Point,2>> upper,lower,line;
    const float full=k.female?1.16f:.92f;
    for(int i=0;i<=10;i++){
        float t=i/10.f,u=2*t-1,x=u*.0215f,open=1-u*u;
        float mid=-.0588f+.0012f*u*u;
        float bow=.0062f*full*open*(1-.28f*bell(u,.22f));
        upper.push_back({facePoint(x,mid+bow,.0016f,lip,.9f),facePoint(x,mid,.0022f,lip,.82f)});
        lower.push_back({facePoint(x,mid,.0022f,lip),facePoint(x,mid-.0074f*full*open,.0016f,lip,1.07f)});
        line.push_back({facePoint(x,mid+.0008f*open,.0028f,lip,.45f),facePoint(x,mid-.0008f*open,.0028f,lip,.45f)});
    }
    strip(m,upper);strip(m,lower);strip(m,line);

    // Hair: a cap over the skull, lifted from a hairline that drops to the nape.
    auto hairline=[&](float a){
        a=fabsf(atan2f(sinf(a),cosf(a)))*180/PI;
        const float deg[]={0,30,52,72,88,104,125,150,180},y[]={.066f,.060f,.042f,.026f,.020f,-.012f,-.046f,-.064f,-.070f};
        for(int i=1;i<9;i++)if(a<=deg[i])return std::lerp(y[i-1],y[i],(a-deg[i-1])/(deg[i]-deg[i-1]));
        return y[8];
    };
    const int hc=36,hr=10;
    surface(m,hr,hc,true,[&](int ri,int c){
        float a=c*2*PI/hc,t=float(ri)/(hr-1);
        float ragged=(.0045f*sinf(9*a+9*k.jaw)+.0030f*sinf(17*a))*bell(t,.22f);
        float y=std::lerp(hairline(a),.1245f,powf(t,.9f))+ragged;
        Row r=sample(shape,std::min(y,.121f));
        float side=k.nose>.99f||(k.female&&k.jaw>.91f)?1.f:-1.f;
        float parting=bell(sinf(a)-.42f*side,.10f)*std::max(0.f,cosf(a)+.2f)*smooth(.35f,.8f,t);
        float sweep=std::max(0.f,-side*sinf(a))*std::max(0.f,cosf(a))*bell(t-.42f,.3f);
        float th=.0022f+.0090f*smooth(0,.3f,t)+.0045f*sinf(3*a+(k.female?1.f:2.6f))*sinf(PI*t)+.0024f*sinf(11*a+5*t)*t
            +.0085f*sweep-.0065f*parting;
        float close=1-smooth(.82f,1.f,t);
        r.rx=r.rx*close+th*close;r.front=r.front*close+th*close;r.back=r.back*close+(th+.002f)*close;r.y=y+th*t*.85f;
        V p=ring(r,a,.93f);
        float strand=.92f+(.24f*sinf(15*a+7.f*t)+.10f*sinf(7*a-11*t))*(1-t*.35f)-.3f*parting+.18f*sweep;
        return Point{{p.x,p.y+headY,p.z+headZ},hair,h,strand,{sinf(a),t*1.4f,cosf(a)}};
    });
    // Long and shoulder-length hair are the same curtain at two lengths.
    for(auto [part,depth]:{std::pair{int(longHair),1.f},std::pair{int(midHair),.55f}}){
        const int sc=19,sr=9;
        surface(m,sr,sc,false,[&](int ri,int c){
            float a=(88+184.f*c/(sc-1))*PI/180,t=float(ri)/(sr-1);
            float v=.040f-.300f*depth*t,sh=std::max(0.f,-v-.10f);
            float rx=.084f+.012f*sinf(PI*t)-.022f*t*t,rz=.106f+.040f*smooth(0,.16f,-v)+.030f*sh;
            float wave=.004f*sinf(9*a+7*t);
            V p{(rx+wave)*sinf(a),headY+v+(t>.99f?.018f*sinf(5*a):0),headZ+(rz+wave)*cosf(a)};
            return Point{p,hair,{head,chest,.75f*smooth(.08f,.22f,-v)},.86f+.2f*sinf(17*a+3*t),{sinf(a),0,cosf(a)}};
        },part);
    }
    ellipsoid(m,{0,headY+.028f,headZ-.118f},{.047f,.043f,.042f},14,9,hair,h,bun,.92f);
    // Brimmed hat with a band.
    const std::vector<std::array<float,4>> hat={ // y, x radius, z radius, material
        {.074f,.137f,.156f,felt},{.080f,.139f,.158f,felt},{.085f,.101f,.119f,felt},{.085f,.099f,.117f,band},
        {.104f,.096f,.114f,band},{.104f,.096f,.114f,felt},{.160f,.087f,.103f,felt},{.178f,.074f,.090f,felt},{.172f,0,0,felt}};
    surface(m,int(hat.size()),24,true,[&](int ri,int c){
        float a=c*2*PI/24;auto& q=hat[ri];
        return Point{{q[1]*sinf(a),headY+q[0]+(ri<2?.006f*sinf(a)*sinf(a):0),headZ-.004f+q[2]*cosf(a)},int(q[3]),h,1,
            {sinf(a),ri>=6?1.f:ri<1?-1.f:.2f,cosf(a)}};
    },hatPart);
}

inline Model build(int index){
    const Kind k=kinds[index];
    const bool f=k.female;
    const Outfit o=k.outfit;
    const float b=k.build;
    const bool open=o==jacket||o==coat||o==suit;
    Model m;
    // Trunk profile from the crotch to under the jaw.
    std::vector<Row> trunk=f?std::vector<Row>{
        {.828f,0,0,0,0},{.846f,.085f,.060f,.066f,0},{.872f,.138f,.084f,.096f,0},{.925f,.170f,.098f,.116f,0},
        {.985f,.150f,.092f,.096f,0},{1.060f,.119f,.086f,.079f,0},{1.140f,.127f,.093f,.082f,0},
        {1.215f,.145f,.121f,.089f,0},{1.265f,.152f,.132f,.092f,0},{1.320f,.157f,.112f,.091f,0},
        {1.362f,.166f,.096f,.090f,0},{1.405f,.160f,.078f,.083f,0},{1.440f,.112f,.062f,.070f,0},
        {1.468f,.060f,.050f,.056f,0},{1.500f,.042f,.043f,.044f,.004f},{1.545f,.040f,.042f,.040f,.012f}}
      :std::vector<Row>{
        {.828f,0,0,0,0},{.846f,.085f,.062f,.066f,0},{.872f,.136f,.088f,.094f,0},{.925f,.162f,.104f,.110f,0},
        {.985f,.153f,.101f,.099f,0},{1.060f,.141f,.100f,.089f,0},{1.140f,.151f,.108f,.096f,0},
        {1.230f,.170f,.120f,.105f,0},{1.310f,.186f,.122f,.108f,0},{1.370f,.197f,.109f,.104f,0},
        {1.410f,.188f,.091f,.095f,0},{1.442f,.142f,.072f,.082f,0},{1.470f,.077f,.058f,.064f,0},
        {1.500f,.054f,.052f,.052f,.004f},{1.545f,.050f,.050f,.047f,.012f}};
    const float ease=open?.009f:.002f; // cloth thickness over the body
    const float hem=o==suit?.868f:.900f;
    for(auto& r:trunk)if(r.y>.83f&&r.y<1.45f){r.rx*=b;r.front*=b;r.back*=b;}
    auto cloth=[&](float y){
        Row r=sample(trunk,y);
        float add=y<hem||y>1.455f?0:ease;
        if(open&&y>=hem&&y<1.02f){float flare=1-smooth(hem,1.02f,y);add+=.009f*flare;
            r.rx=std::max(r.rx,sample(trunk,.925f).rx*.99f*flare+r.rx*(1-flare));
            r.back=std::max(r.back,sample(trunk,.925f).back*flare+r.back*(1-flare));}
        r.rx+=add;r.front+=add;r.back+=add;return r;
    };
    auto trunkBind=[&](float y){
        if(y>1.44f)return Bind{chest,head,.9f*smooth(1.47f,1.545f,y)};
        return Bind{pelvis,chest,smooth(.99f,1.17f,y)};
    };
    // Rows with a colour border appear twice so the border stays sharp.
    struct Level{float y;int mat;float gain;};
    std::vector<Level> levels;
    auto run=[&](int mat,std::initializer_list<float> ys,float gain=1){for(float y:ys)levels.push_back({y,mat,gain});};
    run(legs,{.828f,.846f,.872f,.899f});
    if(open){
        run(legs,{hem});run(trim,{hem,hem+.016f},.92f);
        run(top,{hem+.016f,.940f,.985f,1.030f,1.070f,1.110f});
    }else if(o==dress){run(top,{.899f,.940f,.985f,1.025f});run(belt,{1.025f,1.055f});run(top,{1.055f,1.110f});}
    else{run(legs,{.940f,.985f,1.005f});run(belt,{1.005f,1.030f});run(top,{1.030f,1.070f,1.110f});}
    run(top,{1.150f,1.190f,1.230f,1.265f,1.300f,1.340f,1.375f});
    if(o==dress||o==sleeveless){run(top,{1.398f});run(skin,{1.398f,1.415f,1.440f,1.468f,1.500f,1.545f});}
    else{run(top,{1.405f,1.440f,1.462f});run(open?lining:trim,{1.462f,1.480f},open?1.f:.95f);run(skin,{1.480f,1.500f,1.545f});}
    const int cols=36;
    surface(m,int(levels.size()),cols,true,[&](int ri,int c){
        auto lv=levels[ri];
        float a=c*2*PI/cols;
        Row r=cloth(lv.y);
        V p=ring(r,a,.82f);
        float gain=lv.gain;
        if(lv.mat==top){
            // Soft folds gather at the waist and under the arms.
            float fold=sinf(a*7+lv.y*53)*bell(lv.y-1.05f,.07f)+.7f*sinf(a*5-lv.y*67)*bell(lv.y-1.30f,.05f);
            gain*=1+.045f*fold;p.x*=1+.012f*fold;p.z*=1+.012f*fold;
        }
        int mat=lv.mat;
        if(mat==lining&&cosf(a)<.80f){mat=top;gain*=.9f;}
        if(lv.y<.9f)gain*=.93f;
        return Point{p,mat,trunkBind(lv.y),gain,{sinf(a),lv.y>1.42f?.7f:lv.y<.86f?-.8f:0,cosf(a)}};
    });
    auto onChest=[&](float x,float y,float lift,int mat,float gain=1){
        Row r=cloth(y);
        return Point{{x,y,frontZ(r,x,.82f)+lift},mat,trunkBind(y),gain,{x*3,0,1}};
    };
    // A wide patch needs points across it, or it would cut through the body.
    auto panel=[&](float y0,float y1,int ny,const std::function<float(float)>& lx,const std::function<float(float)>& rx,
                   float lift,int mat,int part=body,float gain=1){
        surface(m,ny,7,false,[&](int r,int c){
            float y=std::lerp(y0,y1,float(r)/(ny-1));
            float x=std::lerp(lx(y),rx(y),c/6.f);
            return onChest(x,y,lift,mat,gain);
        },part);
    };
    if(open){
        const float low=o==coat?1.150f:o==suit?1.090f:1.130f,high=1.466f;
        const float wide=f?.047f:.056f;
        auto vee=[&](float y){return .004f+wide*smooth(low,high,y);};
        panel(low,high,12,[&](float y){return -vee(y);},[&](float y){return vee(y);},.0045f,lining);
        panel(1.10f,1.455f,10,[](float){return -.011f;},[](float){return .011f;},.0085f,tie,tiePart);
        panel(1.425f,1.458f,3,[](float y){return -.018f+(1.458f-y)*.16f;},[](float y){return .018f-(1.458f-y)*.16f;},.012f,tie,tiePart,.82f);
        for(float s:{-1.f,1.f}){
            // Lapel with a notch, and a turned shirt collar.
            std::vector<std::array<Point,2>> lapel,flap;
            const float ys[]={low,low+.07f,low+.14f,low+.21f,1.375f,1.382f,1.400f,1.430f,1.460f};
            const float ws[]={.004f,.018f,.029f,.040f,.047f,.026f,.040f,.026f,.010f};
            for(int i=0;i<9;i++){
                float y=ys[i],x=vee(y);
                lapel.push_back({onChest(s*(x-.002f),y,.0095f,top,1.24f),onChest(s*(x+ws[i]),y,.0060f,top,.84f)});
            }
            strip(m,lapel);
            flap.push_back({onChest(s*.006f,1.470f,.011f,lining,1.04f),onChest(s*(wide*.86f),1.468f,.009f,lining,1.04f)});
            flap.push_back({onChest(s*.022f,1.438f,.012f,lining,.93f),onChest(s*(wide*.80f),1.446f,.010f,lining,.93f)});
            strip(m,flap);
            // Pocket flap and a welt seam down the front.
            panel(.993f,1.012f,2,[&,s](float){return s*.070f-.034f;},[&,s](float){return s*.070f+.034f;},.0045f,trim);
        }
        panel(hem+.016f,low,8,[](float){return -.0022f;},[](float){return .0022f;},.0030f,trim,body,.75f);
        for(float y:{low-.028f,low-.105f,low-.182f}){
            Point c=onChest(.013f,y,.006f,trim,.7f);
            ellipsoid(m,c.p,{.0085f,.0085f,.0045f},8,5,trim,c.bind,body,.62f);
        }
    }else if(o==tee){
        panel(1.452f,1.461f,2,[](float){return -.045f;},[](float){return .045f;},.0030f,trim);
        panel(1.305f,1.318f,2,[](float){return -.100f;},[](float){return -.045f;},.0030f,trim);
    }else if(o==dress){
        panel(1.385f,1.398f,2,[](float){return -.105f;},[](float){return .105f;},.0030f,trim);
    }
    // Coat tails and dress skirts hang from the waist and follow the thighs.
    if(o==coat||o==dress){
        const bool isCoat=o==coat;
        const float from=1.045f,to=isCoat?.475f:.560f;
        Row waist=cloth(from),hips=cloth(.925f);
        const int sr=12,sc=19;
        for(int side:{-1,1}){
            surface(m,sr,sc,false,[&](int ri,int c){
                float t=float(ri)/(sr-1),y=std::lerp(from,to,t);
                float a=side*(isCoat?.012f+(PI-.012f)*c/(sc-1):PI*c/(sc-1));
                float u=smooth(from,.925f,y),down=std::max(0.f,(.925f-y)/(.925f-to));
                Row r{y,std::lerp(waist.rx,hips.rx,u)+(isCoat?.012f:.008f)+(isCoat?.020f:.060f)*down,
                    std::lerp(waist.front,hips.front,u)+(isCoat?.016f:.018f)+(isCoat?.022f:.074f)*down,
                    std::lerp(waist.back,hips.back,u)+(isCoat?.016f:.008f)+(isCoat?.034f:.064f)*down,0};
                V p=ring(r,a,.86f);
                float fold=sinf(a*(isCoat?6:9)+.6f)*down;
                p.x*=1+.025f*fold;p.z*=1+.025f*fold;
                float follow=smooth(.99f,.66f,y);
                follow*=isCoat?.93f:.95f*std::min(1.f,fabsf(p.x)/std::max(.001f,r.rx)*2.6f);
                Bind bd=trunkBind(y);
                if(y<.99f)bd={pelvis,side<0?thighL:thighR,follow};
                bool edge=ri>=sr-2;
                return Point{p,edge?trim:top,bd,1+.06f*fold,{sinf(a),0,cosf(a)}};
            });
        }
    }
    // Arms, hands, legs and shoes.
    const float shoulder=f?.164f:.190f;
    const float limb=(f?.84f:1.f)*(.5f+.5f*b);
    for(float s:{-1.f,1.f}){
        const int up=s<0?upperL:upperR,fore=s<0?foreL:foreR;
        const bool sleeved=open||o==tee;
        struct A{float y,r,x;int mat;float gain;};
        std::vector<A> arm;
        auto add=[&](float y,float r,int mat,float gain=1){
            float x=y>1.37f?-.012f*smooth(1.37f,1.405f,y):0;
            arm.push_back({y,r*limb,shoulder+x,mat,gain});
        };
        const float pad=open?.0085f:0;
        const int upperMat=sleeved?top:skin;
        add(1.405f,0,upperMat);add(1.396f,.030f+pad,upperMat);add(1.376f,.046f+pad,upperMat);add(1.340f,.052f+pad,upperMat);
        add(1.280f,.050f+pad,upperMat);add(1.215f,.046f+pad,upperMat);
        if(o==tee){
            add(1.165f,.047f,top);add(1.150f,.0475f,trim);add(1.150f,.041f,skin);add(1.110f,.039f,skin);
            add(1.065f,.038f,skin);add(1.010f,.041f,skin);add(.940f,.035f,skin);add(.870f,.028f,skin);add(.807f,.025f,skin);
        }else{
            const int mat=open?top:skin;
            const float loose=open?pad:0;
            add(1.140f,.041f+loose,mat,open?.95f:1);add(1.095f,.038f+loose,mat,open?.9f:1);add(1.065f,.039f+loose,mat);
            add(1.030f,.040f+loose,mat,open?.93f:1);add(.960f,.037f+loose,mat);add(.900f,.031f+loose,mat);
            if(open){add(.850f,.029f+pad,top);add(.850f,.031f+pad,trim);add(.828f,.031f+pad,trim);add(.828f,.024f,skin);}
            else add(.850f,.026f,skin);
            add(.807f,.024f,skin);
        }
        auto armBind=[&](float y){
            if(y>1.30f)return Bind{up,chest,.72f*smooth(1.31f,1.41f,y)};
            return Bind{up,fore,smooth(1.115f,1.015f,y)};
        };
        surface(m,int(arm.size()),16,true,[&](int ri,int c){
            float a=c*2*PI/16;auto q=arm[ri];
            float crease=q.mat==top?.05f*sinf(a*3+q.y*90)*bell(q.y-1.065f,.05f):0;
            V p{s*q.x+q.r*sinf(a),q.y,q.r*1.04f*cosf(a)};
            return Point{p,q.mat,armBind(q.y),q.gain+crease,{sinf(a),q.y>1.39f?1.f:0,cosf(a)}};
        });
        // Palm, four fingers curling gently inward, and an opposed thumb.
        const float wx=s*shoulder,hs=f?.9f:1.f;
        const Bind hand{fore,fore,0};
        const std::vector<std::array<float,3>> palm={{.812f,.0155f,.0225f},{.792f,.0165f,.033f},{.768f,.0145f,.040f},{.742f,.0115f,.038f},{.734f,.004f,.030f}};
        surface(m,int(palm.size()),12,true,[&](int ri,int c){
            float a=c*2*PI/12;auto& q=palm[ri];
            V n{sinf(a),0,cosf(a)};
            return Point{{wx+n.x*q[1]*hs,q[0],n.z*q[2]*hs},skin,hand,1,n};
        });
        for(int j=0;j<4;j++){
            const float len=(j==0?.066f:j==2?.078f:j==3?.074f:.056f)*hs;
            const float z=(j-1.5f)*.0188f*hs;
            std::vector<V> path;
            for(int i=0;i<4;i++){float t=i/3.f;path.push_back({wx-s*.026f*t*t,.744f-len*t,z*(1+.12f*t)});}
            tube(m,path,{.0095f*hs,.0092f*hs,.0083f*hs,.0030f},{.0095f*hs,.0090f*hs,.0080f*hs,.0030f},8,
                 {skin,skin,skin,skin},{hand,hand,hand,hand});
        }
        tube(m,{{wx,.790f,.024f*hs},{wx-s*.008f,.762f,.047f*hs},{wx-s*.016f,.736f,.055f*hs},{wx-s*.020f,.720f,.057f*hs}},
             {.0135f,.0115f,.0098f,.0030f},{.0135f,.0110f,.0095f,.0030f},8,{skin,skin,skin,skin},{hand,hand,hand,hand});
        if(s>0)tube(m,{{wx,.830f,0},{wx,.820f,0}},{.0290f*limb,.0290f*limb},{.0300f*limb,.0300f*limb},16,
                    {gold,gold},{hand,hand},bracelet);

        // Leg: thigh, knee, calf and ankle.
        const int th=s<0?thighL:thighR,sh=s<0?shinL:shinR,ft=s<0?footL:footR;
        const bool bare=o==dress;
        std::vector<Row> leg=f?std::vector<Row>{
            {.064f,.034f,.036f,.036f,0},{.130f,.033f,.035f,.036f,0},{.250f,.043f,.044f,.050f,-.002f},
            {.350f,.051f,.050f,.064f,-.006f},{.430f,.046f,.049f,.050f,0},{.491f,.045f,.053f,.046f,.002f},
            {.560f,.050f,.056f,.053f,0},{.660f,.062f,.066f,.066f,0},{.780f,.073f,.076f,.078f,0},
            {.880f,.076f,.078f,.082f,0},{.940f,.066f,.066f,.072f,0}}
          :std::vector<Row>{
            {.064f,.044f,.047f,.047f,0},{.130f,.045f,.048f,.049f,0},{.250f,.050f,.051f,.058f,-.002f},
            {.350f,.058f,.058f,.069f,-.006f},{.430f,.054f,.058f,.058f,0},{.491f,.054f,.063f,.054f,.002f},
            {.560f,.058f,.066f,.060f,0},{.660f,.068f,.074f,.072f,0},{.780f,.078f,.083f,.083f,0},
            {.880f,.080f,.085f,.087f,0},{.940f,.072f,.074f,.078f,0}};
        if(bare)for(auto& r:leg){r.rx*=.92f;r.front*=.92f;r.back*=.92f;}
        const float ly[]={.064f,.082f,.082f,.130f,.200f,.270f,.350f,.420f,.462f,.491f,.520f,.565f,.660f,.750f,.820f,.880f,.940f};
        surface(m,int(std::size(ly)),18,true,[&](int ri,int c){
            float a=c*2*PI/18,y=ly[ri];
            Row r=sample(leg,y);
            const bool cuff=ri<=1&&!bare&&!f;
            if(cuff){r.rx+=.003f;r.front+=.003f;r.back+=.003f;}
            V p=ring(r,a,.95f,s*.092f);
            float gain=cuff?.82f:1;
            if(!bare){ // creases at knee and ankle, and a soft press line
                gain+=.06f*sinf(y*150+a*2)*bell(y-.49f,.04f)+.05f*sinf(y*170-a*2)*bell(y-.13f,.035f);
                gain+=.05f*bell(atan2f(sinf(a),cosf(a)),.16f);
            }
            Bind bd=y>.70f?Bind{th,pelvis,.55f*smooth(.82f,.93f,y)}:Bind{th,sh,smooth(.545f,.437f,y)};
            return Point{p,legs,bd,gain,{sinf(a),0,cosf(a)}};
        });
        // Shoe: a rounded upper on a separate sole, heel to toe along z.
        const float fs=f?.90f:1.f,x=s*.092f;
        const Bind foot{ft,ft,0};
        const std::vector<std::array<float,3>> last={ // z, half width, height of upper
            {-.066f,.012f,.030f},{-.058f,.036f,.072f},{-.034f,.047f,.093f},{0,.048f,.100f},{.030f,.050f,.083f},
            {.062f,.054f,.059f},{.100f,.056f,.047f},{.140f,.051f,.039f},{.164f,.037f,.029f},{.176f,.008f,.012f}};
        surface(m,int(last.size()),16,true,[&](int ri,int c){
            auto& q=last[ri];float a=c*2*PI/16,cs=cosf(a),sn=sinf(a);
            float yy=-.010f+(cs>0?q[2]*cs:.006f*cs);
            V p{x+q[1]*fs*copysignf(powf(fabsf(sn),.7f),sn),yy,q[0]*fs};
            return Point{p,shoe,foot,cs>.8f&&ri>2&&ri<6?.82f:1,{sn,cs,ri<2?-1.f:ri>7?1.f:0}};
        });
        surface(m,int(last.size())+2,16,true,[&](int ri,int c){
            int i=std::clamp(ri-1,0,int(last.size())-1);
            auto& q=last[i];float a=c*2*PI/16,cs=cosf(a),sn=sinf(a);
            float cap=ri==0||ri==int(last.size())+1?0:1;
            V p{x+cap*(q[1]+.004f)*fs*copysignf(powf(fabsf(sn),.6f),sn),-.018f+.0095f*cap*copysignf(powf(fabsf(cs),.4f),cs),q[0]*fs*1.02f};
            return Point{p,sole,foot,1,{sn,cs,ri<2?-1.f:ri>8?1.f:0}};
        });
        if(o!=dress)for(int i=0;i<3;i++){
            float z=(.040f+.019f*i)*fs,y=-.010f+std::lerp(.083f,.059f,smooth(.030f,.062f,z/fs))-.002f*i;
            tube(m,{{x-.018f,y-.004f,z},{x,y+.002f,z},{x+.018f,y-.004f,z}},{.0022f,.0022f,.0022f},{.0022f,.0022f,.0022f},5,
                 {sole,sole,sole},{foot,foot,foot});
        }
    }
    // Backpack with shoulder straps and a front pocket.
    {
        const float back=-(cloth(1.23f).back)-.004f;
        const Bind bd{chest,chest,0};
        const std::vector<std::array<float,3>> pack={{1.055f,0,0},{1.068f,.088f,.040f},{1.110f,.108f,.060f},{1.200f,.106f,.062f},{1.300f,.096f,.052f},{1.350f,.070f,.034f},{1.366f,0,0}};
        surface(m,int(pack.size()),20,true,[&](int ri,int c){
            float a=c*2*PI/20,sn=sinf(a),cs=cosf(a);auto& q=pack[ri];
            V p{q[1]*copysignf(powf(fabsf(sn),.6f),sn),q[0],back-.058f+q[2]*copysignf(powf(fabsf(cs),.6f),cs)};
            return Point{p,ri>=4?bagFlap:bag,bd,1,{sn,ri>=4?1.f:ri<2?-1.f:0,cs}};
        },bagPart);
        const std::vector<std::array<float,3>> pocket={{1.078f,0,0},{1.086f,.074f,.012f},{1.110f,.080f,.020f},{1.175f,.078f,.020f},{1.195f,.068f,.012f},{1.203f,0,0}};
        surface(m,int(pocket.size()),18,true,[&](int ri,int c){
            float a=c*2*PI/18,sn=sinf(a),cs=cosf(a);auto& q=pocket[ri];
            V p{q[1]*copysignf(powf(fabsf(sn),.45f),sn),q[0],back-.112f+q[2]*copysignf(powf(fabsf(cs),.6f),cs)};
            return Point{p,bagFlap,bd,ri>=4?1.12f:1.f,{sn,ri>=4?1.f:ri<2?-1.f:0,cs}};
        },bagPart);
        for(float s:{-1.f,1.f}){
            std::vector<V> path={{s*.070f,1.335f,back-.050f},{s*.098f,1.405f,back-.008f}};
            const float top_=cloth(1.445f).rx;
            path.push_back({s*std::min(.112f,top_*.86f),1.458f,-.012f});
            for(float y:{1.415f,1.340f,1.250f,1.150f}){
                float x=s*(f?.092f:.108f);
                path.push_back({x,y,frontZ(cloth(y),x,.82f)+.010f});
            }
            path.push_back({s*cloth(1.09f).rx*.93f,1.090f,.012f});
            std::vector<float> w(path.size(),.0145f),t(path.size(),.006f);
            std::vector<int> mt(path.size(),bag);
            std::vector<Bind> bn(path.size(),bd);
            tube(m,path,t,w,6,mt,bn,bagPart);
        }
    }
    addHead(m,k);
    return m;
}
} // namespace scene::folk
