#pragma once
#include "Geometry.h"
#include <vector>

// Stone bridge ends with real openings for the roads and paths below.
// Local axes: x along the bridge, z across it.
namespace scene {
namespace bridgeends {
struct Opening {float a,b,floor,spring,crown;};
struct Stone {C face,light,joint,inside,trim;float glow;};

inline void quad(Mesh& m,V p,V q,V r,V s,V out,C c,float g=0){
    if(dot(cross(q-p,r-p),out)<0)std::swap(q,s);
    m.quad(p,q,r,s,c,g);
}
// A solid block from x0 to x1 and -half to half, pierced by arches along z.
inline void block(Mesh& m,float x0,float x1,float half,float foot,float top,
                  const std::vector<Opening>& arches,Stone c,float course=.94f){
    constexpr int steps=14;
    auto rim=[](const Opening& o,int k,float grow=0.f){
        float t=PI*k/steps,w=(o.b-o.a)*.5f;
        return V{(o.a+o.b)*.5f-(w+grow)*cosf(t),o.spring+(o.crown-o.spring+grow)*sinf(t),0};
    };
    // Half width of an opening at one height, including its ring of arch stones.
    auto reach=[](const Opening& o,float y,float grow){
        float w=(o.b-o.a)*.5f;
        if(y<o.floor-.01f)return -1.f;
        if(y<o.spring)return w+(grow>0?.12f:0.f);
        float u=(y-o.spring)/(o.crown-o.spring+grow);
        return u>=1?-1.f:(w+grow)*sqrtf(1-u*u);
    };
    for(float s:{-1.f,1.f}){
        const float z=s*half;
        const V out{0,0,s};
        auto at=[&](float x,float y,float lift=0.f){return V{x,y,z+s*lift};};
        auto plain=[&](float a,float b,float y,float Y){
            if(b>a&&Y>y)quad(m,at(a,y),at(b,y),at(b,Y),at(a,Y),out,c.face,c.glow);
        };
        float from=x0;
        for(auto& o:arches){
            plain(from,o.a,foot,top);from=o.b;
            plain(o.a,o.b,foot,o.floor);
            for(int k=0;k<steps;k++){
                V p=rim(o,k),q=rim(o,k+1);
                quad(m,at(p.x,p.y),at(q.x,q.y),at(q.x,top),at(p.x,top),out,c.face,c.glow);
            }
            // Arch stones alternate in tone and stand proud of the wall.
            const float deep=std::min(.78f,(o.b-o.a)*.11f);
            for(int k=0;k<steps;k++){
                const bool key=k==steps/2-1||k==steps/2;
                const float lift=key?.24f:.13f,grow=key?deep*1.28f:deep;
                V p=rim(o,k),q=rim(o,k+1),P=rim(o,k,grow),Q=rim(o,k+1,grow);
                C tone=key?c.trim:k%2?c.light:c.trim;
                quad(m,at(p.x,p.y,lift),at(q.x,q.y,lift),at(Q.x,Q.y,lift),at(P.x,P.y,lift),out,tone,c.glow);
                quad(m,at(P.x,P.y),at(Q.x,Q.y),at(Q.x,Q.y,lift),at(P.x,P.y,lift),P-V{(o.a+o.b)*.5f,o.spring,0},tone,c.glow);
                quad(m,at(p.x,p.y),at(q.x,q.y),at(q.x,q.y,lift),at(p.x,p.y,lift),V{(o.a+o.b)*.5f,o.spring,0}-p,c.joint,c.glow);
            }
            for(float e:{-1.f,1.f}){
                const float x=e<0?o.a:o.b;
                m.box({x+e*.36f,o.spring-.12f,z+s*.02f},{.86f,.27f,.36f},c.trim,c.glow);
                m.box({x+e*.33f,o.floor+.3f,z+s*.02f},{.66f,.7f,.28f},c.light,c.glow);
            }
        }
        plain(from,x1,foot,top);
        // Stone lines, with staggered upright joints. They stop at each arch.
        int row=0;
        for(float y=foot+course;y<top-.4f;y+=course,row++){
            auto run=[&](float a,float b){
                if(b-a<.25f)return;
                quad(m,at(a,y-.03f,.012f),at(b,y-.03f,.012f),at(b,y+.03f,.012f),at(a,y+.03f,.012f),out,c.joint,c.glow);
                for(float x=(floorf(a/2.3f)+(row%2?.5f:1.f))*2.3f;x<b-.2f;x+=2.3f)
                    if(x>a+.2f)quad(m,at(x-.025f,y,.012f),at(x+.025f,y,.012f),at(x+.025f,std::min(top,y+course),.012f),at(x-.025f,std::min(top,y+course),.012f),out,c.joint,c.glow);
            };
            float a=x0;
            for(auto& o:arches){
                float r=std::max(reach(o,y,.8f),reach(o,std::min(y+course,top),.8f));
                if(r<0)continue;
                const float mid=(o.a+o.b)*.5f;
                run(a,mid-r-.06f);a=mid+r+.06f;
            }
            run(a,x1);
        }
        m.box({(x0+x1)*.5f,top-.16f,z+s*.1f},{x1-x0+.36f,.32f,.42f},c.trim,c.glow);
        m.box({(x0+x1)*.5f,top-.45f,z+s*.05f},{x1-x0+.2f,.2f,.26f},c.light,c.glow);
    }
    for(auto& o:arches){
        for(int k=0;k<steps;k++){
            V p=rim(o,k),q=rim(o,k+1),w{0,0,half};
            quad(m,p-w,q-w,q+w,p+w,V{(o.a+o.b)*.5f,o.spring,0}-p,c.inside,c.glow*.6f);
        }
        for(float e:{-1.f,1.f}){
            const float x=e<0?o.a:o.b;
            quad(m,{x,o.floor-.4f,-half},{x,o.floor-.4f,half},{x,o.spring,half},{x,o.spring,-half},{-e,0,0},c.inside,c.glow*.6f);
        }
    }
    for(float e:{-1.f,1.f}){
        const float x=e<0?x0:x1;
        quad(m,{x,foot,-half},{x,foot,half},{x,top,half},{x,top,-half},{e,0,0},c.face,c.glow);
        for(float y=foot+course;y<top-.4f;y+=course)
            quad(m,{x+e*.012f,y-.03f,-half},{x+e*.012f,y-.03f,half},{x+e*.012f,y+.03f,half},{x+e*.012f,y+.03f,-half},{e,0,0},c.joint,c.glow);
        m.box({x+e*.08f,top-.16f,0},{.38f,.32f,2*half+.6f},c.trim,c.glow);
    }
    quad(m,{x0,top,-half},{x1,top,-half},{x1,top,half},{x0,top,half},{0,1,0},c.trim,c.glow);
}
// A stone balustrade between two end posts, at one side of the deck.
inline void parapet(Mesh& m,float x0,float x1,float y,float z,Stone c){
    const float mid=(x0+x1)*.5f,len=x1-x0;
    m.box({mid,y+.13f,z},{len,.26f,.42f},c.light,c.glow);
    m.box({mid,y+1.07f,z},{len,.18f,.4f},c.trim,c.glow);
    const int n=std::max(2,int(len/.52f));
    for(int i=1;i<n;i++){
        const float x=x0+len*i/n;
        m.cyl({x,y+.26f,z},.115f,.075f,.36f,5,c.light,c.glow);
        m.cyl({x,y+.62f,z},.075f,.115f,.36f,5,c.light,c.glow);
    }
    for(float x:{x0+.36f,x1-.36f}){
        m.box({x,y+.72f,z},{.74f,1.44f,.62f},c.face,c.glow);
        m.box({x,y+1.52f,z},{.9f,.17f,.78f},c.trim,c.glow);
    }
}
} // namespace bridgeends
} // namespace scene
