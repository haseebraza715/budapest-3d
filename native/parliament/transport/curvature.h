#pragma once
#include "Geometry.h"
#include <array>
#include <algorithm>
#include <cassert>
#include <cstdio>
namespace scene::museum {
// All authoring methods can emit flat triangles. Reassemble tangent fans at
// coincident corners, but leave crisp profile edges and material seams intact.
inline void curvature(Mesh& m,int id){
 struct Key { int32_t x,y,z,tag; auto operator<=>(const Key&)const=default; };
 struct Entry {Key k; unsigned index;};
 std::vector<Entry> groups;
 groups.reserve(m.v.size());
 auto quant=[](float f){return int32_t(lroundf(f*40000));};
 for(unsigned i=0;i<m.v.size();i++){
   const Vertex& v=m.v[i];
   if(v.glow<0||v.glow>=1.5f)continue;
   V p=v.p;
   if(id==6&&p.y<2.5f&&fabsf(p.x)<2.1f&&fabsf(p.z)<1.3f)continue;
   groups.push_back({{quant(p.x),quant(p.y),quant(p.z),int32_t(lroundf(4*v.glow))},i});
 }
 std::sort(groups.begin(),groups.end(),[](const Entry& a,const Entry& b){return a.k<b.k;});
 unsigned count=0;
 for(size_t i=0,j;i<groups.size();i=j){
   j=i+1;while(j<groups.size()&&groups[j].k==groups[i].k)++j;
   if(j==i+1||j>i+196)continue;
   V normals[196];
   float corners[196];
   for(size_t d=i;d<j;d++){
      unsigned u=groups[d].index,h=u-u%3;
      Vertex& v=m.v[u];
      V a=norm(m.v[h+(u+1)%3].p-v.p),b=norm(m.v[h+(u+2)%3].p-v.p);
      normals[d-i]=v.n;corners[d-i]=acosf(std::clamp(dot(a,b),-.99999f,.99999f));
   }
   for(size_t d=i;d<j;d++){
      Vertex& v=m.v[groups[d].index];
      V smooth{};
      float threshold=(v.glow==.75f||v.glow==.5f)?.803f:.516f;
      if(id==2&&fabsf(v.p.x)<.55f&&fabsf(v.p.z)<.55f)threshold=.39f;
      for(size_t h=0;h<j-i;h++)if(dot(v.n,normals[h])>=threshold)smooth+=normals[h]*corners[h];
      if(dot(smooth,smooth)>.00001f){
         V normal=norm(smooth);
         assert(std::isfinite(normal.y)&&dot(normal,v.n)>.31f);
         if(dot(v.n,normal)<.99997f){v.n=normal;count++;}
      }
   }
 }
 fprintf(stderr,"Smoothed %u corners in room %d\n",count,id);
}
}
