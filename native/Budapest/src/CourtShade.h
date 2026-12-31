#pragma once
#include "Geometry.h"
#include <cstddef>

#if defined(DUNA_COURT_BAKE)
#include <thread>
#include <atomic>

namespace scene::courtShade {
// Only the limestone and ashlar palettes from Skyline.h. This keeps visitors,
// stained glass, gilding, roof tiles, planted terraces and lights untouched.
inline bool masonry(const Vertex& v) {
    if(v.p.x>=-400 || v.glow<0 || v.glow>.51f)return false;
    switch(v.color){
        case 0xd7ccba:case 0xe7decd:case 0x938571:case 0xaea18e:case 0x928470:
        case 0x9a8b79:case 0xcfc4b2:case 0xd9cfbd:case 0xcabdac:case 0xc2b39e:
        case 0xa0917d:case 0xbbab96:case 0xd3c3ad:case 0xae9e88:case 0xb0a28d:
        case 0xb5ada0:case 0xbdb6a8:case 0xc3baac:case 0xb2a999:case 0xbab1a3:
        case 0xbab1a6:case 0x847969:case 0x8d7f6b:case 0x9f907c:case 0xb1a08b:
        case 0xcebfaa:case 0xb4a99b:case 0x9e9486:case 0x918676:case 0x857c6e:
        case 0xc4b9a7:case 0xbcad98:case 0x948a7c:case 0x9a9081:case 0xc1b8a9:
        case 0xc8c0b3:case 0xb3a48e:case 0xb6aa99:case 0xa79883:case 0xa19684:
        case 0x8a7c6b:case 0xcfc3ad:case 0xcec1ac:
        case 0xebdaba:case 0xd4c2a6:case 0xf2e6cf:case 0xab9274:case 0xe7dcc6:
        case 0xc5b29b:case 0xdac8ad:case 0xcebea9:case 0xd4c4ae:case 0xbeab95:
        case 0xd5bfa4:case 0xcdbba1:case 0xc3ae93:case 0xc8b399:case 0xd4c0a7:
        case 0xc4b299:case 0xcebea5:case 0xcabbaa:case 0xb5aa9b:case 0xbeb3a3:
        case 0xbcb09e:case 0xd0bda5:case 0xc4ae90:case 0xc4b29a:case 0xbea991:
        case 0xb8a188:case 0xb2a99a:return true;
        default:return false;
    }
}
inline float axis(V v,int i){return i==0?v.x:i==1?v.y:v.z;}
inline V low(V a,V b){return {std::min(a.x,b.x),std::min(a.y,b.y),std::min(a.z,b.z)};}
inline V high(V a,V b){return {std::max(a.x,b.x),std::max(a.y,b.y),std::max(a.z,b.z)};}
inline V mul(V a,V b){return {a.x*b.x,a.y*b.y,a.z*b.z};}
struct Bounds{
    V lo{1e7f,1e7f,1e7f},hi{-1e7f,-1e7f,-1e7f};
    void include(V p){lo=low(lo,p);hi=high(hi,p);}
    bool intersects(V o,V inv,float t) const {
        V a=mul(lo-o,inv),b=mul(hi-o,inv),s=low(a,b),e=high(a,b);
        return std::max(std::max(s.x,s.y),std::max(s.z,0.f))
             <=std::min(std::min(e.x,e.y),std::min(e.z,t));
    }
};
struct Face {
    V p,u,v,center;
    std::size_t index;
    void clip(V o,V ray,float& limit)const{
        V h=cross(ray,v),s=o-p;
        float det=dot(u,h);
        if(fabsf(det)<1e-9f)return;
        float a=dot(s,h)/det;
        if(a<0||a>1)return;
        V q=cross(s,u);
        float b=dot(ray,q)/det;
        if(b<0||a+b>1)return;
        float t=dot(v,q)/det;
        if(t>.003f&&t<limit)limit=t;
    }
};
struct Node {
    Bounds bounds;
    int first=0,count=0,left=0,right=0,split=0;
};
struct Tree {
    std::vector<Face> faces;
    std::vector<Node> nodes;
    int build(int start,int end,int depth=0){
        Node n;
        Bounds centers;
        for(int i=start;i<end;i++){
            auto& f=faces[i];
            centers.include(f.center);
            n.bounds.include(f.p);
            n.bounds.include(f.p+f.u);
            n.bounds.include(f.p+f.v);
        }
        int id=int(nodes.size());
        nodes.emplace_back();
        if(end-start<=6 || depth>=36){
            n.first=start;n.count=end-start;
        }else{
            V span=centers.hi-centers.lo;
            int k=span.x>span.y?0:1;
            if(span.z>axis(span,k))k=2;
            float plane=axis(centers.hi+centers.lo,k)*.5f;
            auto first=faces.begin();
            auto cut=std::partition(first+start,first+end,[&](const Face& f){return axis(f.center,k)<plane;});
            int mid=int(cut-first);
            if(mid==start||mid==end)mid=(start+end)/2;
            n.split=k;
            n.left=build(start,mid,depth+1);
            n.right=build(mid,end,depth+1);
        }
        nodes[id]=n;
        return id;
    }
    float hit(V o,V d) const {
        auto inv=[](float x){return fabsf(x)<1e-8f?copysignf(1e8f,x):1.f/x;};
        V recip{inv(d.x),inv(d.y),inv(d.z)};
        float limit=7.f;
        int stack[40]={0},top=1;
        while(top){
            const Node& n=nodes[stack[--top]];
            if(!n.bounds.intersects(o,recip,limit))continue;
            if(n.count){
                for(int i=n.first;i<n.first+n.count;i++)faces[i].clip(o,d,limit);
                if(limit<.095f)break;
            }else{
                bool flip=axis(d,n.split)<0;
                stack[top++]=flip?n.left:n.right;
                stack[top++]=flip?n.right:n.left;
            }
        }
        return limit;
    }
};

inline void tint(Vertex& v,float cover) {
    // Keep the same side of the cutoffs used in Materials.h::surfaceClass.
    int r=(v.color>>16)&255,g=(v.color>>8)&255,b=v.color&255;
    float factor=1.f-.355f*cover;
    if(g>=152)factor=std::max(factor,152.f/g);
    if(r>=146)factor=std::max(factor,146.f/r);
    auto channel=[&](int x){return C(x*factor+.5f);};
    v.color=(channel(r)<<16)|(channel(g)<<8)|channel(b);
    if(r>=210){
        float floor=v.glow>=.34f?.34f:0.f;
        v.glow=std::max(floor,v.glow*(.83f-.49f*cover));
    }
}
} // namespace scene::courtShade

namespace scene {
inline void shadeCourt(Mesh& m,std::size_t start){
    using namespace courtShade;
    Tree tree;
    for(std::size_t i=start;i+2<m.v.size();i+=3){
        auto v=&m.v[i];
        if(!masonry(v[0])||!masonry(v[1])||!masonry(v[2]))continue;
        V p=v[0].p,u=v[1].p-p,w=v[2].p-p;
        tree.faces.push_back({p,u,w,p+(u+w)/3.f,i});
    }
    if(tree.faces.empty())return;
    int total=int(tree.faces.size());
    tree.nodes.reserve(total);
    tree.build(0,total);
    constexpr int samples=16;
    V disk[samples];
    for(int i=0;i<samples;i++){
        float q=(i+.5f)/samples,r=sqrtf(q),a=i*2.399963f;
        disk[i]={r*cosf(a),r*sinf(a),sqrtf(1.f-q)};
    }
    std::atomic<int> next{0};
    auto bake=[&](){
        for(int first;(first=next.fetch_add(96))<total;){
            for(int i=first;i<std::min(first+96,total);i++){
                const auto& f=tree.faces[i];
                auto v=&m.v[f.index];
                V n=v[0].n;
                V u=norm(cross(n,fabsf(n.y)>.91f?V{0,0,1}:V{0,1,0}));
                V w=cross(n,u);
                for(int k=0;k<3;k++){
                    V inward=f.center-v[k].p;
                    V p=v[k].p+inward*std::min(.14f,.056f/std::max(.001f,length(inward)));
                    float best=samples;
                    // The mesh is double-sided. Keep the more exposed hemisphere.
                    for(float sign:{1.f,-1.f}){
                        float cover=0;
                        V facing=n*sign,origin=p+facing*.017f;
                        for(V s:disk){
                            float t=tree.hit(origin,u*s.x+w*s.y+facing*s.z);
                            if(t<7.f)cover+=.72f/(1.f+.85f*t*t)+.28f/(1.f+.073f*t*t);
                            if(cover>=best)break;
                        }
                        best=std::min(best,cover);
                        if(best==0)break;
                    }
                    tint(v[k],best/samples);
                }
            }
        }
    };
    std::vector<std::thread> workers;
    int count=std::clamp(int(std::thread::hardware_concurrency()),1,8);
    for(int i=1;i<count;i++)workers.emplace_back(bake);
    bake();
    for(auto& thread:workers)thread.join();
}
}
#else
namespace scene {inline void shadeCourt(Mesh&,std::size_t){}}
#endif
