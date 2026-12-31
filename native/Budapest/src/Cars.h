#pragma once
#include "Geometry.h"

// Passenger cars for every road, facing local +Z with the driver on the left (+X).
namespace scene {
namespace riverwalk {
// Marks for the shaders, carried in the glow channel. Real lamps stay far below 24.
constexpr float paintMark=24,cabinMark=24.25f,wheelMark=24.5f,paneMark=25.25f;
constexpr float wheelRadius=.33f;
struct Build {
    float half,width,belt,roof,nose;        // half length, half width, window sill, roof, front edge
    float axle;                             // half wheelbase, one wheel mark each
    float shield,brow,back,tail;            // z of the windscreen foot and top, rear window top and foot
    float post,inset,lean;                  // door post, shoulder and roof set-in
    bool cargo;
};
constexpr Build builds[]={
    {1.86f,.835f,.93f,1.47f,.73f,1.23f, .99f,.36f,-1.31f,-1.70f,-.38f,.075f,.19f,false},
    {2.30f,.900f,.92f,1.46f,.71f,1.37f,1.13f,.44f,-1.72f,-2.11f,-.34f,.080f,.20f,false},
    {2.42f,.945f,1.06f,1.96f,.90f,1.52f,1.83f,1.16f,-2.27f,-2.33f,.22f,.035f,.09f,true}};
inline int buildOf(C paint){
    if(paint==0xe1e2e3||paint==0xd8d6ca)return 2;
    return paint==0x466782||paint==0xdeb322||paint==0x262b32?1:0;
}
// A grid of points with one shared normal per point, so the shell looks round.
struct Shell {
    int rows,cols;
    std::vector<V> p,n;
    Shell(int r,int c):rows(r),cols(c),p(size_t(r)*c),n(size_t(r)*c){}
    V& at(int i,int j){return p[size_t(i)*cols+j];}
    V& normal(int i,int j){return n[size_t(i)*cols+j];}
    // Turn every normal away from the inside point.
    void smooth(V inside){
        for(int i=0;i+1<rows;i++)for(int j=0;j+1<cols;j++){
            V a=cross(at(i+1,j+1)-at(i,j),at(i+1,j)-at(i,j+1));
            if(dot(a,at(i,j)-V{inside.x,inside.y,inside.z>90?at(i,j).z:inside.z})<0)a=-a;
            for(int k=0;k<4;k++)normal(i+k%2,j+k/2)+=a;
        }
        for(auto& a:n)a=norm(a);
    }
    template<class Tone>void put(Mesh& m,Tone tone,float g)const{
        for(int i=0;i+1<rows;i++)for(int j=0;j+1<cols;j++){
            const size_t a=size_t(i)*cols+j,q[]={a,a+cols,a+cols+1,a,a+cols+1,a+1};
            const C c=tone(i,j);
            for(int t=0;t<2;t++){
                V area=cross(p[q[3*t+1]]-p[q[3*t]],p[q[3*t+2]]-p[q[3*t]]);
                if(dot(area,area)<1e-12f)continue;
                for(int k=0;k<3;k++)m.v.push_back({p[q[3*t+k]],c,n[q[3*t+k]],c==0x293039?0:g});
            }
        }
    }
};
// Seats, dashboard and a driver. The glass is left out of the mesh: the shader adds
// its reflection to everything behind it, so nothing has to be blended.
inline void cabin(Mesh& m,const Build& b,int kind,C paint){
    constexpr C shell=0x24272c,dash=0x1a1c20;
    const C seat=kind==1?0x5a5148:kind==2?0x3a4656:0x3c3f46;
    const float g=cabinMark,w=b.width-.115f,hip=b.brow-.30f,up=kind==2?.20f:0.f,rear=kind==2?b.post-.04f:b.tail+.03f,front=b.shield-.01f,sill=b.belt-.012f;
    auto ball=[&](V c,V r,int n,int k,C tone){
        Shell s(k+1,n+1);
        for(int i=0;i<=k;i++)for(int j=0;j<=n;j++){
            const float u=PI*(float(i)/k-.5f),v=2*PI*(j%n)/n;
            const V d{cosf(u)*sinf(v),sinf(u),cosf(u)*cosf(v)};
            s.at(i,j)=c+V{d.x*r.x,d.y*r.y,d.z*r.z};s.normal(i,j)=norm(V{d.x/r.x,d.y/r.y,d.z/r.z});
        }
        s.put(m,[&](int,int){return tone;},g);
    };
    auto limb=[&](V a,V c,float r,C tone){
        const V y=norm(c-a),x=norm(cross(y,V{.3f,1,.2f})),z=cross(x,y);
        for(int i=0;i<6;i++){
            auto rim=[&](V p,int j){const float t=j%6*PI/3;return p+(x*cosf(t)+z*sinf(t))*r;};
            m.quad(rim(a,i),rim(a,i+1),rim(c,i+1),rim(c,i),tone,g);
        }
    };
    m.quad({-w,.36f+up,rear},{w,.36f+up,rear},{w,.36f+up,front},{-w,.36f+up,front},shell,g);
    for(float s:{-1.f,1.f})m.quad({s*w,.36f+up,rear},{s*w,.36f+up,front},{s*w,sill,front},{s*w,sill,rear},shell,g);
    m.quad({-w,.36f+up,front},{w,.36f+up,front},{w,sill,front},{-w,sill,front},dash,g);
    const float wall=kind==2?b.roof-.10f:sill,rx=b.width-b.lean-.02f;
    m.quad({-w,.36f+up,rear},{w,.36f+up,rear},{kind==2?rx:w,wall,rear},{kind==2?-rx:-w,wall,rear},shell,g);
    m.quad({-rx,b.roof-.10f,rear+.35f*(kind!=2)},{rx,b.roof-.10f,rear+.35f*(kind!=2)},{rx,b.roof-.10f,b.brow},{-rx,b.roof-.10f,b.brow},0x8b8983,g);
    m.box({0,b.belt-.10f,front-.21f},{2*w,.19f,.42f},dash,g);
    for(float s:{-1.f,1.f}){
        const V p{s*.37f,.52f+up,hip};
        m.box(p,{.48f,.17f,.50f},seat,g);
        m.prism(p+V{0,.34f,-.295f},{.235f,0,0},{0,.29f,-.045f},{0,.01f,.062f},seat,g);
        m.box(p+V{0,.725f,-.355f},{.25f,.16f,.085f},seat,g);
    }
    if(kind!=2){
        const float z=std::max(hip-.98f,rear+.32f);
        m.box({0,.52f,z},{2*w-.10f,.17f,.46f},seat,g);
        m.prism({0,.80f,z-.26f},{w-.05f,0,0},{0,.235f,-.03f},{0,.01f,.06f},seat,g);
    }
    const unsigned who=paint*2654435761u;
    auto person=[&](float x,bool drives,unsigned id){
        constexpr C skin[]={0xd9a27c,0xc98e68,0xe3b492,0xa8714e},hair[]={0x2b211c,0x6b4a30,0x8f8a84,0x191719};
        constexpr C shirts[]={0x7f2f33,0x33475f,0xc9c3b6,0x3f5a46,0x8a6b45,0x2a2d33};
        const C face=skin[(id>>13)&3],coat=shirts[(id>>9)%6];
        const V p{x,up,hip};
        ball(p+V{0,.80f,-.10f},{.205f,.29f,.125f},10,5,coat);
        limb(p+V{0,1.03f,-.10f},p+V{0,1.16f,-.075f},.052f,face);
        ball(p+V{0,1.215f,-.060f},{.078f,.118f,.098f},10,6,face);
        ball(p+V{0,1.245f,-.082f},{.088f,.105f,.100f},10,5,hair[(id>>5)&3]);
        for(float s:{-1.f,1.f}){
            const V shoulder=p+V{s*.185f,.99f,-.10f},elbow=p+V{s*.25f,.76f,.10f},hand=drives?p+V{s*.145f,.90f,.335f}:p+V{s*.10f,.66f,.26f};
            limb(shoulder,elbow,.056f,coat);limb(elbow,hand,.046f,coat);
            ball(hand,{.045f,.05f,.05f},6,3,face);
        }
        if(!drives)return;
        const V hub=p+V{0,.875f,.375f},r{.185f,0,0},t{0,.165f,-.075f};
        for(int i=0;i<12;i++){
            auto rim=[&](int j,float k){return hub+(r*cosf(j*PI/6)+t*sinf(j*PI/6))*k;};
            m.quad(rim(i,1.f),rim(i+1,1.f),rim(i+1,.84f),rim(i,.84f),0x0d0e10,g);
        }
        m.beam(hub-r*.86f,hub+r*.86f,.04f,0x0d0e10,g);
    };
    person(.37f,true,who);
    if(paint==0x466782||paint==0xe1e2e3)person(-.37f,false,who*31u+977u);
}
inline Mesh car(C paint){
    Mesh a;
    const int kind=buildOf(paint);
    const Build& b=builds[kind];
    constexpr C tire=0x1b1c20,trim=0x293039,chrome=0xa9b0b6,dark=0x101216;
    constexpr int slices=16,rows=6;
    // Sixteen slices: three round each end, four over each wheel, two along the doors.
    std::array<float,slices+1> z;
    const float over=b.half-b.axle-.39f;
    for(int s:{-1,1}){
        const float end[]={b.half,b.half-.30f*over,b.half-.68f*over,b.axle+.39f,b.axle+.27f,b.axle,b.axle-.27f,b.axle-.39f};
        for(int k=0;k<8;k++)z[s<0?k:slices-k]=s*end[k];
    }
    z[8]=0;
    auto section=[&](int i,int k){
        const float q=z[i],u=fabsf(q)/b.half,reach=fabsf(fabsf(q)-b.axle);
        const int e=std::min(i,slices-i);
        const float w=b.width*(1-.022f*u*u)*(e==0?.80f:e==1?.935f:e==2?.985f:1.f);
        const float low=reach<.385f?wheelRadius+sqrtf(.39f*.39f-reach*reach):reach<.395f?.235f:.205f+(e==0?.035f:0);
        float top=b.belt;
        if(q>b.shield)top=std::lerp(b.belt,b.nose,powf((q-b.shield)/(b.half-b.shield),1.5f));
        if(q<b.tail&&e<2)top-=e?.012f:.05f;
        const float y1=low+.022f,y4=top-.042f;
        const float x[]={w-.085f,w-.012f,w,w-.004f,w-.028f,w-b.inset};
        const float y[]={low,y1,std::lerp(y1,y4,.36f),std::lerp(y1,y4,.72f),y4,top};
        return V{x[k],y[k],q};
    };
    // The point of the painted side at a length and a height.
    auto skin=[&](float s,float q,float y,float out){
        int i=0;while(i<slices-1&&z[i+1]<q)i++;
        const float t=std::clamp((q-z[i])/(z[i+1]-z[i]),0.f,1.f);
        V last=lerp(section(i,0),section(i+1,0),t);
        for(int k=1;k<rows;k++){
            V next=lerp(section(i,k),section(i+1,k),t);
            if(y<=next.y||k==rows-1){last=lerp(last,next,std::clamp((y-last.y)/std::max(.001f,next.y-last.y),0.f,1.f));break;}
            last=next;
        }
        return V{s*(last.x+out),y,q};
    };
    auto side=[&](float s,float q0,float q1,float y0,float y1,int steps,C c,float g=0,float out=.006f){
        for(int i=0;i<steps;i++){
            const float f=std::lerp(y0,y1,float(i)/steps),h=std::lerp(y0,y1,float(i+1)/steps);
            a.quad(skin(s,q0,f,out),skin(s,q1,f,out),skin(s,q1,h,out),skin(s,q0,h,out),c,g);
        }
    };
    auto shoulder=[&](float s,float q){
        int i=0;while(i<slices-1&&z[i+1]<q)i++;
        V p=lerp(section(i,rows-1),section(i+1,rows-1),std::clamp((q-z[i])/(z[i+1]-z[i]),0.f,1.f));
        return V{s*p.x,p.y,q};
    };
    for(float s:{-1.f,1.f}){
        Shell wall(slices+1,rows);
        for(int i=0;i<=slices;i++)for(int k=0;k<rows;k++){V p=section(i,k);p.x*=s;wall.at(i,k)=p;}
        wall.smooth({0,.55f,99});
        for(int k=0;k<rows;k++){wall.normal(0,k)=norm(wall.normal(0,k)+V{0,0,-.9f});wall.normal(slices,k)=norm(wall.normal(slices,k)+V{0,0,.9f});}
        wall.put(a,[&](int,int k){return k?paint:trim;},paintMark);
    }
    // Closed ends, bonnet and tail. Both share the shoulder line of the sides.
    for(int i:{0,slices}){
        const float s=i?1.f:-1.f;
        Shell face(rows,4);
        for(int k=0;k<rows;k++)for(int j=0;j<4;j++){
            V p=section(i,k);const float t=1-j*2/3.f;
            face.at(k,j)={p.x*t,p.y,p.z+s*.035f*(1-t*t)};
        }
        face.smooth({0,.5f,0});
        face.put(a,[&](int k,int){return k?paint:trim;},paintMark);
    }
    auto lid=[&](std::vector<float> q,float crown){
        Shell top(int(q.size()),5);
        for(size_t i=0;i<q.size();i++)for(int j=0;j<5;j++){
            const float t=1-j*.5f;V p=shoulder(1,q[i]);
            const float end=fabsf(q[i])>b.half-.01f?.2f:1.f;
            top.at(int(i),j)={p.x*t,p.y+crown*end*(1-t*t),q[i]+(end<1?copysignf(.035f*(1-t*t),q[i]):0)};
        }
        top.smooth({0,-9,99});
        top.put(a,[&](int,int){return paint;},paintMark);
    };
    {
        std::vector<float> front{b.shield},rear;
        for(float q:z){if(q>b.shield+.02f)front.push_back(q);if(q<b.tail-.02f)rear.push_back(q);}
        rear.push_back(b.tail);
        lid(front,.05f);lid(rear,.012f);
    }
    // Roof, pillars and open window frames.
    const float rx=b.width-b.lean;
    auto eave=[&](float q){const float u=(q-b.back)/(b.brow-b.back)*2-1;return b.roof-.045f-.045f*u*u;};
    {
        Shell roof(6,5);
        for(int i=0;i<6;i++)for(int j=0;j<5;j++){
            const float q=std::lerp(b.back,b.brow,i/5.f),t=1-j*.5f;
            roof.at(i,j)={rx*t,eave(q)+.045f*(1-t*t),q};
        }
        roof.smooth({0,0,99});
        roof.put(a,[&](int,int){return paint;},paintMark);
    }
    for(float s:{-1.f,1.f}){
        const V foot=shoulder(s,b.shield),heel=shoulder(s,b.tail);
        const V brow{s*rx,eave(b.brow),b.brow},back{s*rx,eave(b.back),b.back};
        for(int i=0;i<5;i++){
            const float q=std::lerp(b.back,b.brow,i/5.f),r=std::lerp(b.back,b.brow,(i+1)/5.f);
            a.quad({s*rx,eave(q),q},{s*rx,eave(r),r},{s*(rx+.012f),eave(r)-.055f,r},{s*(rx+.012f),eave(q)-.055f,q},paint,paintMark);
        }
        const V in{-s*.055f,0,0};
        auto post=[&](V low,V high,float w0,float w1,C c,float g){a.quad(low,low+V{0,0,w0},high+V{0,0,w1},high,c,g);};
        post(foot,brow,-.11f,-.07f,paint,paintMark);
        a.quad(foot,foot+in,brow+in,brow,paint,paintMark);
        const float d=b.cargo?0:kind==0?.30f:.12f;
        if(!b.cargo){
            post(heel,back,d+.04f,d,paint,paintMark);
            a.quad(heel,heel+in*1.6f,back+in*1.6f,back,paint,paintMark);
        }
        const float mid=b.post;
        V low=shoulder(s,mid),high{s*(rx+.008f),eave(mid)-.04f,mid};
        post(low,high,.09f,.075f,trim,0);
        if(b.cargo)for(int i=0;i<3;i++){
            const float q=std::lerp(b.tail,mid,i/3.f),r=std::lerp(b.tail,mid,(i+1)/3.f),Q=std::max(q,b.back),R=std::max(r,b.back);
            a.quad(shoulder(s,q),shoulder(s,r),{s*rx,eave(R),R},{s*rx,eave(Q),Q},paint,paintMark);
        }else if(kind==1){
            const float q=mid-.93f;
            post(shoulder(s,q),{s*(rx+.006f),eave(q)-.04f,q-.03f},.065f,.055f,trim,0);
        }
        a.beam(foot,heel,.024f,trim);
    }
    {   // Windscreen header and the frame of the rear window or doors.
        const V x{rx,0,0},f{0,eave(b.brow),b.brow},r{0,eave(b.back),b.back},drop=norm(shoulder(0,b.shield)-f)*.06f;
        a.quad(f-x,f+x,f+x+drop,f-x+drop,paint,paintMark);
        const V sill=shoulder(1,b.tail),slope=V{0,sill.y,sill.z}-r;
        if(b.cargo){
            a.quad(r-x,r+x,sill,{-sill.x,sill.y,sill.z},paint,paintMark);
            for(float s:{-1.f,1.f}){
                V p=r+slope*.18f+V{s*.10f,0,-.012f},q=p+V{s*.56f,0,0},down=slope*.52f;
                a.quad(p,q,q+down,p+down,0x1e2b33,paneMark);
            }
            a.box({0,.80f,-b.half-.022f},{.022f,1.0f,.03f},trim);
        }else a.quad(r-x,r+x,r+x+slope*.13f,r-x+slope*.13f,paint,paintMark);
    }
    // Lamps wrap round the corners. Grille, intake and plates sit on the ends.
    for(float s:{-1.f,1.f}){
        const float e=b.half,h=b.nose-.058f,l=b.nose-.155f,w=section(slices,2).x;
        side(s,z[slices-2],z[slices-1],l+.012f,h,1,0xfff2d7,1.65f);
        side(s,z[slices-1],e,l,h,1,0xfff2d7,1.65f);
        a.quad({s*w*.98f,l,e+.012f},{s*w*.60f,l+.012f,e+.036f},{s*w*.60f,h-.012f,e+.036f},{s*w*.98f,h,e+.012f},0xfff2d7,1.65f);
        const float t=b.belt-(b.cargo?.10f:.075f),u=t-(b.cargo?.34f:.17f);
        side(s,z[1],z[2],u,t,1,0xbd1c19,.93f);
        side(s,z[0],z[1],u,t,1,0xe32624,1.68f);
        a.quad({s*w*.98f,u,-e-.012f},{s*w*(b.cargo?.80f:.62f),u,-e-.032f},{s*w*(b.cargo?.80f:.62f),t,-e-.032f},{s*w*.98f,t,-e-.012f},0xe32624,1.68f);
        a.box({s*.29f,b.nose-.12f,e+.036f},{.54f,.016f,.012f},chrome);
        for(float k:{-1.f,1.f}){
            const float py=k>0?.40f:b.cargo?.46f:.52f;
            if(s>0){
                a.box({0,py,k*(e+.044f)},{.50f,.112f,.014f},0xe4ded4);
                a.box({-.226f*k,py,k*(e+.053f)},{.045f,.108f,.008f},0x27477c);
            }
        }
        // Door gaps, handles and mirrors.
        const float edge=b.shield-.13f;
        side(s,edge-.007f,edge+.007f,.28f,b.belt-.05f,3,dark,0,.008f);
        side(s,b.post+.03f,b.post+.044f,.23f,b.belt-.02f,4,dark,0,.004f);
        if(!b.cargo&&kind==1)side(s,b.post-.90f,b.post-.886f,.45f,b.belt-.02f,3,dark,0,.004f);
        if(b.cargo)side(s,-1.02f,-1.006f,.76f,b.belt-.02f,2,dark,0,.004f);
        for(float q:{b.post+.17f,b.post-.76f}){
            if(q<b.post&&kind!=1)continue;
            V p=skin(s,q,b.belt-.115f,.012f);a.box(p,{.028f,.030f,.17f},chrome);
        }
        const V m=shoulder(s,b.shield-.21f);
        const float reach=b.cargo?.08f:.115f;
        a.box(m+V{s*reach,.085f,0},{.15f,b.cargo?.20f:.115f,.09f},paint,paintMark);
        a.box(m+V{s*reach,.085f,-.048f},{.125f,b.cargo?.17f:.088f,.008f},0x6f8390);
        a.box(m+V{s*.03f,.045f,0},{.08f,.03f,.05f},trim);
        // Dark wheel housings close the view under the car.
        const float h2=b.width-.25f;
        const float far=b.axle+.38f;
        a.quad({s*h2,.17f,-far},{s*h2,.17f,far},{s*h2,b.belt-.21f,far},{s*h2,b.belt-.21f,-far},dark);
        for(float k:{-1.f,1.f}){
            const V hub{s*(b.width-.022f),wheelRadius,k*b.axle};
            constexpr int n=16;
            const float mark=wheelMark+.25f*kind;
            auto rim=[&](float i,float r,float x){return hub+V{s*x,sinf(i*2*PI/n)*r,cosf(i*2*PI/n)*r};};
            Shell tread(3,n+1);
            for(int j=0;j<=n;j++){const float i=float(j%n);tread.at(0,j)=rim(i,.315f,-.20f);tread.at(1,j)=rim(i,wheelRadius,-.02f);tread.at(2,j)=rim(i,.215f,.004f);}
            for(int j=0;j<=n;j++)for(int i=0;i<3;i++)tread.normal(i,j)=norm(V{s*(i==2?2.f:i==1?.25f:0.f),0,0}+(tread.at(i,j)-hub-V{(tread.at(i,j)-hub).x,0,0})*(1/.33f));
            tread.put(a,[&](int,int){return tire;},mark);
            for(int j=0;j<n;j++){
                a.quad(rim(j,.218f,.006f),rim(j+1,.218f,.006f),rim(j+1,.188f,-.004f),rim(j,.188f,-.004f),chrome,mark);
                a.tri(rim(0,0,-.035f),rim(j,.214f,-.02f),rim(j+1,.214f,-.02f),dark,mark);
            }
            for(int j=0;j<5;j++){
                const float q=j*n/5.f;
                a.quad(rim(q-1.6f,.055f,.0f),rim(q-.62f,.192f,-.004f),rim(q+.62f,.192f,-.004f),rim(q+1.6f,.055f,.0f),chrome,mark);
            }
            for(int j=0;j<6;j++)a.tri(rim(0,0,.012f),rim(j*n/6.f,.062f,.004f),rim((j+1)*n/6.f,.062f,.004f),0x8d959b,mark);
        }
    }
    {
        const float e=b.half+.037f,h=b.nose-.075f,l=b.nose-.165f,w=section(slices,2).x*.57f;
        a.quad({-w,l,e},{w,l,e},{w,h,e},{-w,h,e},trim);
        a.quad({-w*1.1f,.255f,e+.003f},{w*1.1f,.255f,e+.003f},{w*1.02f,.325f,e+.003f},{-w*1.02f,.325f,e+.003f},dark);
    }
    cabin(a,b,kind,paint);
    if(paint==0xdeb322){
        for(float s:{-1.f,1.f})for(int j=0;j<22;j++){
            const float q=-.95f+j*.087f,y=.655f+.062f*(j&1);
            side(s,q,q+.087f,y,y+.062f,1,tire);
        }
        a.box({0,b.roof+.075f,-.10f},{.47f,.151f,.21f},0xffc323,.73f);
        a.box({0,b.roof+.079f,.012f},{.34f,.071f,.021f},tire);
    }
    return a;
}
// The native live pass: roll the wheels and remember where the headlamps are.
struct Headlamp {V p;float yaw;};
inline std::vector<Headlamp>& headlamps(){static std::vector<Headlamp> all;return all;}
inline void drive(Mesh& m,const Mesh& car,V p,float yaw,float travelled,float scale=1){
    const size_t from=m.v.size();
    m.append(car,p,yaw,scale);
    const float roll=fmodf(travelled/wheelRadius,2*PI),c=cosf(roll),s=sinf(roll);
    for(size_t i=0;i<car.v.size();i++){
        const auto& v=car.v[i];
        if(v.glow<wheelMark||v.glow>25.f)continue;
        const V axle{0,wheelRadius,copysignf(builds[int((v.glow-wheelMark)*4+.5f)].axle,v.p.z)},q=v.p-axle;
        m.v[from+i].p=p+yawed(axle+V{q.x,q.y*c-q.z*s,q.z*c+q.y*s},yaw)*scale;
        m.v[from+i].n=yawed({v.n.x,v.n.y*c-v.n.z*s,v.n.z*c+v.n.y*s},yaw);
    }
    headlamps().push_back({p,yaw});
}
} // namespace riverwalk
} // namespace scene
