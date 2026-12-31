#pragma once
#include "Tramway.h"

namespace scene::rail {
namespace permanentWay {
constexpr V up{0,1,0};
constexpr C railhead=0xb8b9b4, groove=0x383737, wire=0x393f40, mast=0x374c47;
inline bool waterfront(const Track& r,V p){
    return r.number==2 && p.z>-1130 && p.z<506;
}
struct Section{
    V p,side;
    V point(float x,float h)const{return p+side*x+up*h;}
};
inline Section section(const Track& r,float s){
    V f=r.at(s+1.92f)-r.at(s-1.92f);
    return {r.at(s),norm(cross(up,f))};
}
inline void span(Mesh& m,const Track& r,Section a,Section b,float wireY){
    bool detail=waterfront(r,a.p);
    float bed=r.number==2?-.098f:-.042f;
    auto strip=[&](float x,float h,float z,float y,C c){
        m.quad(a.point(x,h),b.point(x,h),b.point(z,y),a.point(z,y),c);
    };
    strip(-1.51f,bed,1.51f,bed,detail?0x807c72:0x797774);
    for(float q:{-1.f,1.f}){
        float x=.718f*q;
        // Dark flangeway on the inside, worn running surface and rusted lip.
        strip(x-q*.123f,bed+.007f,x+q*.105f,bed+.007f,groove);
        strip(x-q*.043f,0,x+q*.043f,0,railhead);
        if(a.p.x< -680.f){
            strip(q*1.51f,bed,q*1.51f,-.31f,0x5d5b56);
            strip(q*1.51f,bed,q*1.36f,bed+.008f,0xb7b1a4);
        }
        if(detail){
            strip(x-q*.043f,0,x-q*.043f,bed+.006f,0x483f39);
            strip(x+q*.043f,0,x+q*.043f,bed+.006f,0x645143);
            strip(q*1.508f,bed+.006f,q*1.375f,bed+.006f,0xb2aa98);
            strip(q*1.51f,bed,q*1.51f,-.249f,0x5c564c);
        }
    }
    // Two crossing ribbons keep the copper contact visible from above and below.
    strip(-.022f,wireY,.022f,wireY,wire);
    strip(0,wireY-.021f,0,wireY+.021f,wire);
    if(detail)strip(-.012f,wireY+.426f,.012f,wireY+.459f,0x545149);
}
inline bool clear(V p){
    // A pole on the inside of a bend can otherwise land in the opposite lane.
    for(const Track& t:network())for(V q:t.nodes){
        float x=p.x-q.x,z=p.z-q.z;
        if(x*x+z*z<2.78f*2.78f)return false;
    }
    return true;
}
inline void support(Mesh& m,const Track& r,Section a,float wireY){
    bool detail=waterfront(r,a.p);
    float off=-3.14f;
    if(!clear(a.point(off,0))){
        off=3.14f;
        if(!clear(a.point(off,0)))return;
    }
    V pole=a.point(off,0),t=cross(a.side,up);
    // Slender tapered shaft and triangulated bracket with a short dropper.
    V base=pole-up*.31f,top=pole+up*(wireY+.94f);
    int sides=detail?7:4;
    for(int j=0;j<sides;j++){
        auto edge=[&](int k){float v=k*2*PI/sides;return a.side*cosf(v)+t*sinf(v);};
        V l=edge(j),u=edge(j+1);
        m.quad(base+l*.105f,base+u*.105f,top+u*.058f,top+l*.058f,mast);
    }
    V head=a.point(0,wireY),arm=head+up*.584f;
    auto brace=[&](V l,V u,V w,C c){m.quad(l-w,l+w,u+w,u-w,c);};
    brace(pole+up*(wireY+.584f),arm+a.side*(off>0?-.28f:.28f),up*.044f,mast);
    brace(pole+up*(wireY-.067f),arm+a.side*(off*.372f),up*.033f,0x52645d);
    brace(head,arm,a.side*.023f,wire);
    if(detail){
        m.cyl(base,.207f,.154f,1.12f,6,mast);
        m.cyl(pole+up*.78f,.176f,.141f,.113f,6,0x54605a);
        m.cyl(head+up*.213f,.063f,.078f,.156f,5,0x79604e);
        m.beam(top-up*.068f,top+up*.042f,.158f,0x5e685e);
        brace(arm,pole+up*(wireY+.584f),t*.042f,0x53635f);
        for(float d:{-1.f,1.f}){
            V x=a.side*.125f,y=up*.089f,p=pole+up*1.63f+t*(d*.107f);
            m.quad(p-x-y,p+x-y,p+x+y,p-x+y,0xd0ab53);
        }
    }
}
inline void run(Mesh& m,const Track& r,float begin,float end){
    if(end<=begin+.02f)return;
    const float wireY=r.number==2?5.72f:5.555f;
    // Retain every tight curve, but merge straight sample runs. Distances
    // rather than node indices exclude duplicated stop locations.
    if(r.number!=2&&r.at(end).x< -1400){
        auto last=section(r,end),overrun=last;
        overrun.p+=norm(cross(last.side,up))*29.f;
        span(m,r,last,overrun,wireY);
    }
    float post=begin+14,slab=begin+2;
    Section a=section(r,begin);
    while(begin<end-.005f){
        float finish=std::min(end,begin+(waterfront(r,a.p)?12.f:32.f));
        while(finish-begin>2.1f){
            V b=r.at(finish);
            bool straight=true;
            for(auto it=std::upper_bound(r.dist.begin(),r.dist.end(),begin); it!=r.dist.end()&&*it<finish; ++it){
                V error=r.nodes[it-r.dist.begin()]-lerp(a.p,b,(*it-begin)/(finish-begin));
                if(dot(error,error)>.0025f){straight=false;break;}
            }
            if(straight)break;
            finish=(begin+finish)*.5f;
        }
        Section b=section(r,finish);
        span(m,r,a,b,wireY);
        if(post<finish){
            auto p=section(r,post);
            support(m,r,p,wireY);
            post+=waterfront(r,p.p)?34.f:52.f;
        }
        while(slab<finish){
            auto p=section(r,slab);
            if(waterfront(r,p.p)){
                V edge=p.side*1.374f,f=cross(p.side,up)*.018f,c=p.p-up*.094f;
                m.quad(c-edge-f,c+edge-f,c+edge+f,c-edge+f,0x4b4945);
                for(float q:{-1.f,1.f}){
                    V plate=c+p.side*(q*.718f)+up*.013f,x=p.side*.215f,w=f*5;
                    m.quad(plate-x-w,plate+x-w,plate+x+w,plate-x+w,0x534a42);
                }
            }
            slab+=4.8f;
        }
        begin=finish;
        a=b;
    }
}
inline void lane(Mesh& m,const Track& r){
    auto nearest=[&](float x,float z){return r.dist[r.closest(x,z)];};
    // End the two branches at their actual diverging switches in Újbuda.
    if(r.line==4){run(m,r,nearest(1072.41f,2548.36f),r.span());return;}
    if(r.line==5){run(m,r,0,nearest(992.69f,2609.57f));return;}
    if(r.number==2){
        float lo=r.line==1?nearest(2410.01f,3443.68f):0;
        float hi=r.line==1?nearest(322.63f,-1516.45f):r.span();
#ifdef DUNA_VIGADO
        auto boundary=[&](float z){
            V p=V{350.7f,9.32f,337.9f}+yawed({r.line==0?-6.67f:-3.33f,0,z},.38f);
            float s=nearest(p.x,p.z);
            return s+dot(p-r.at(s),norm(r.at(s+1)-r.at(s-1)));
        };
        float a=boundary(-80),b=boundary(80);
        run(m,r,lo,std::min(a,b));run(m,r,std::max(a,b),hi);
#else
        run(m,r,lo,hi);
#endif
        return;
    }
    // Stop at the outer ends of the existing bridge rails and contact lines.
    auto cut=[&](V p){
        float s=nearest(p.x,p.z);
        return s+dot(p-r.at(s),norm(r.at(s+1)-r.at(s-1)));
    };
    float d=r.line==3?1.f:-1.f;
    float a=cut(geo::margit({-231*d,9.074f,-1650+d*1.65f}));
    float b=cut(geo::margit({231*d,9.074f,-1650+d*1.65f}));
    float c=cut(geo::petofi({231*d,9.074f,2770-d*1.65f}));
    float e=cut(geo::petofi({-231*d,9.074f,2770-d*1.65f}));
    if(d<0){std::swap(a,c);std::swap(b,e);}
    run(m,r,0,a);run(m,r,b,c);run(m,r,e,r.span());
}
} // namespace permanentWay
inline void tracks(Mesh& m){
    for(auto& r:network())permanentWay::lane(m,r);
}
} // namespace scene::rail
