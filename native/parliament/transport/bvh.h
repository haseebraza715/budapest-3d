#pragma once
// CPU reference transport. The input is exactly the triangle stream used by
// the runtime, in room coordinates. No camera shots are used by this pass.
#include "Geometry.h"
#include <algorithm>
#include <atomic>
#include <cassert>
#include <chrono>
#include <cstdio>
#include <stdexcept>
#include <thread>
#include <map>
#include <fstream>
namespace optics {
using namespace scene;
using namespace std;
constexpr int W=40,H=36,D=64,N=W*H*D, rays=80, EW=384, EH=192;
struct Packed { V p; int8_t nx,ny,nz,g; uint8_t r,green,b,a; };
static_assert(sizeof(Packed)==20);
V product(V a,V b){return {a.x*b.x,a.y*b.y,a.z*b.z};}
V minimum(V a,V b){return {min(a.x,b.x),min(a.y,b.y),min(a.z,b.z)};}
V maximum(V a,V b){return {max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};}
float elem(V p,int k){return k==0?p.x:k==1?p.y:p.z;}
V recip(V p){auto r=[](float v){return 1.f/(fabsf(v)<1e-8f?copysignf(1e-8f,v):v);};return {r(p.x),r(p.y),r(p.z)};}
float lum(V c){return dot(c,{.25f,.63f,.12f});}
constexpr V white={1,1,1};
struct Box{
 V lo=white*1e8,hi=white*(-1e8);
 void add(V p){lo=minimum(lo,p);hi=maximum(hi,p);}
 void add(Box b){lo=minimum(lo,b.lo);hi=maximum(hi,b.hi);}
 float area() const{V s=hi-lo;return s.x*s.y+s.y*s.z+s.z*s.x;}
 bool hit(V o,V inv,float t)const{
    V a=product(lo-o,inv),b=product(hi-o,inv);
    V l=minimum(a,b),h=maximum(a,b);
    return max(max(l.x,l.y),max(l.z,0.f))<=min(min(h.x,h.y),min(h.z,t));
 }
};
struct Tri{
 V a,u,v,c,ng; int g;
 V center()const{return a+(u+v)*(1.f/3);}
 Box box()const{Box b;b.add(a);b.add(a+u);b.add(a+v);return b;}
 float test(V o,V d,float old)const{
    V h=cross(d,v);float f=dot(u,h);
    if(fabsf(f)<1.e-11f)return old;
    V s=o-a;
    float l=dot(s,h)/f;if(l<0||l>1)return old;
    V q=cross(s,u);
    float k=dot(d,q)/f;if(k<0||k+l>1)return old;
    float t=dot(v,q)/f;return t>.002f&&t<old?t:old;
 }
};
struct Node{Box bounds;int begin=0,count=0,left=-1,right=-1,axis=0;};
struct Lamp{V p={};float area=0;};
struct Tree{
 vector<Tri> tr;
 vector<Node> nodes;
 vector<Lamp> lamps;
 int build(int a,int b,int depth=0){
    int idx=int(nodes.size());nodes.push_back({});
    Node node; Box centers;
    for(int i=a;i<b;i++){node.bounds.add(tr[i].box());centers.add(tr[i].center());}
    if(b-a<=6||depth>=40){node.begin=a;node.count=b-a;nodes[idx]=node;return idx;}
    const int buckets=12;
    int axis=-1,cut=0;float best=1.e32f;
    for(int k=0;k<3;++k){
        float span=elem(centers.hi-centers.lo,k);if(span<.0001f)continue;
        Box parts[buckets],left;int cnt[buckets]={};float sums[buckets];
        for(int i=a;i<b;i++){
            int bucket=clamp(int(buckets*elem(tr[i].center()-centers.lo,k)/span),0,buckets-1);
            parts[bucket].add(tr[i].box());cnt[bucket]++;
        }
        int n=0;
        for(int i=0;i<buckets;i++){if(cnt[i])left.add(parts[i]);n+=cnt[i];sums[i]=n?left.area()*n:0;}
        Box right;n=0;
        for(int i=buckets-1;i>0;i--){
            if(cnt[i])right.add(parts[i]);
            n+=cnt[i];
            if(n&&n<b-a&&sums[i-1]+right.area()*n<best){
                best=sums[i-1]+right.area()*n;axis=k;cut=i;
            }
        }
    }
    if(axis<0){node.begin=a;node.count=b-a;nodes[idx]=node;return idx;}
    float plane=elem(centers.lo,axis)+elem(centers.hi-centers.lo,axis)*cut/buckets;
    auto m=int(partition(tr.begin()+a,tr.begin()+b,[&](const Tri&t){return elem(t.center(),axis)<plane;})-tr.begin());
    if(m==a||m==b)m=(a+b)/2;
    node.left=build(a,m,depth+1);node.right=build(m,b,depth+1);node.axis=axis;nodes[idx]=node;return idx;
 }
 int trace(V org,V d,float& limit,bool anyHit=false)const{
    V inv=recip(d);int stack[64]={0},ptr=1,hit=-1;
    while(ptr){
        const Node& n=nodes[stack[--ptr]];
        if(!n.bounds.hit(org,inv,limit))continue;
        if(n.count){
            for(int i=n.begin;i<n.begin+n.count;i++){
                 float t=tr[i].test(org,d,limit);
                 if(t<limit){if(anyHit)return i;hit=i;limit=t;}
            }
        }else{
            bool f=elem(d,n.axis)<0;
            stack[ptr++]=f?n.left:n.right;stack[ptr++]=f?n.right:n.left;
        }
    }
    return hit;
 }
 void load(int size){
    vector<Packed> buf(size);
    if(fread(buf.data(),20,size,stdin)!=size_t(size))throw runtime_error("Bad geometry");
    map<array<int,3>,Lamp> groups;
    for(int i=0;i<size;i+=3){
        const Packed& a=buf[i];
        V u=buf[i+1].p-a.p,v=buf[i+2].p-a.p;
        float area=length(cross(u,v))*.5f;
        if(area<.000004f)continue;
        Tri t{a.p,u,v,{a.r/255.f,a.green/255.f,a.b/255.f},norm(cross(u,v)),a.g};
        if(a.g>6){
            V p=t.center();
            auto& l=groups[{int(roundf(p.x*1.12f)),int(roundf(p.y*1.12f)),int(roundf(p.z*1.12f))}];
            l.p+=p*area;l.area+=area;
        }
        tr.push_back(t);
    }
    for(auto& [_,l]:groups)if(l.area>.002f)lamps.push_back({l.p/l.area,min(.85f,l.area)});
    nodes.reserve(tr.size());build(0,int(tr.size()));
 }
};
template<class F> void parallel(int n,F row){
  int workers=clamp(int(thread::hardware_concurrency())-1,2,8);
  atomic<int> next{0};vector<thread> jobs;
  for(int i=0;i<workers;i++)jobs.emplace_back([&](){
    for(int start;(start=next.fetch_add(8))<n;)for(int j=start;j<min(start+8,n);j++)row(j);
  });
  for(auto& t:jobs)t.join();
}
}
