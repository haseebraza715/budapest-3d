#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

namespace scene {
using C=uint32_t;
constexpr float PI=3.14159265358979323846f;
struct V {
    float x=0,y=0,z=0;
    constexpr V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
    constexpr V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
    constexpr V operator-()const{return {-x,-y,-z};}
    constexpr V operator*(float s)const{return {x*s,y*s,z*s};}
    constexpr V operator/(float s)const{return *this*(1.f/s);}
    V& operator+=(V v){return *this=*this+v;}
    V& operator-=(V v){return *this=*this-v;}
};
constexpr V operator*(float a,V b){return b*a;}
constexpr float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
constexpr V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float length(V a){return sqrtf(dot(a,a));}
inline V norm(V a){float s=length(a);return s<1e-10f?V{0,1,0}:a/s;}
inline V lerp(V a,V b,float t){return a+(b-a)*t;}
inline V yawed(V v,float a){float s=sinf(a),c=cosf(a);return {v.x*c+v.z*s,v.y,v.z*c-v.x*s};}
struct Vertex {V p; C color; V n; float glow;};
static_assert(sizeof(Vertex)==32);
struct Mesh {
    std::vector<Vertex> v;
    void tri(V a,V b,V c,C col,float g=0) {
        V n=cross(b-a,c-a);
        if(dot(n,n)<1e-15f) return;
        n=norm(n);
        v.push_back({a,col,n,g});v.push_back({b,col,n,g});v.push_back({c,col,n,g});
    }
    void quad(V a,V b,V c,V d,C col,float g=0){
        tri(a,b,c,col,g);tri(a,c,d,col,g);
    }
    void prism(V t,V x,V y,V z,C col,float g=0){
        V a=t-x-y-z,b=t+x-y-z,c=t+x-y+z,d=t-x-y+z;
        V k=y*2,e=a+k,f=b+k,h=c+k,j=d+k;
        quad(a,b,c,d,col,g);quad(e,j,h,f,col,g);
        quad(a,e,f,b,col,g);quad(b,f,h,c,col,g);quad(c,h,j,d,col,g);quad(d,j,e,a,col,g);
    }
    void box(V t,V sz,C col,float g=0,float yaw=0){
        prism(t,yawed({sz.x*.5f,0,0},yaw),{0,sz.y*.5f,0},yawed({0,0,sz.z*.5f},yaw),col,g);
    }
    void beam(V a,V b,float w,C col,float g=0){
        V z=norm(b-a),x=norm(cross(fabsf(z.y)>.98f?V{0,0,1}:V{0,1,0},z));
        prism((a+b)*.5f,x*(w*.5f),cross(z,x)*(w*.5f),(b-a)*.5f,col,g);
    }
    void tube(V a,V b,float r,float end,int steps,C col,float g,V x,V z){
        V prev=x;
        for(int i=1;i<=steps;++i){
            float ang=2*PI*i/steps;
            V dir=i==steps?x:x*cosf(ang)+z*sinf(ang);
            quad(a+prev*r,a+dir*r,b+dir*end,b+prev*end,col,g);
            if(r>0)tri(a,a+dir*r,a+prev*r,col,g);
            if(end>0)tri(b,b+prev*end,b+dir*end,col,g);
            prev=dir;
        }
    }
    void cyl(V p,float r,float end,float h,int sides,C col,float g=0){
        tube(p,p+V{0,h,0},r,end,sides,col,g,{1,0,0},{0,0,-1});
    }
    void rod(V a,V b,float r,int sides,C col,float g=0){
        V y=norm(b-a),x=norm(cross(y,fabsf(y.y)>.98f?V{0,0,1}:V{0,1,0}));
        tube(a,b,r,r,sides,col,g,x,cross(x,y));
    }
    void sphere(V t,V size,int slices,int stacks,C col,float g=0){
        auto p=[=](int i,int j){
            float a=2*PI*i/slices,b=PI*(float(j)/stacks-.5f);
            float u=(j==0||j==stacks)?0:cosf(b);
            return t+V{cosf(a)*u*size.x,sinf(b)*size.y,sinf(a)*u*size.z};
        };
        for(int i=0;i<slices;i++) for(int j=0;j<stacks;j++)
            quad(p(i,j),p(i,j+1),p(i+1,j+1),p(i+1,j),col,g);
    }
    void append(const Mesh& src,V t={},float yaw=0,float scale=1) {
        float c=cosf(yaw),s=sinf(yaw);
        auto rot=[=](V a){return V{c*a.x+s*a.z,a.y,c*a.z-s*a.x};};
        for(auto &q:src.v) v.push_back({t+rot(q.p)*scale,q.color,rot(q.n),q.glow});
    }
};
}
