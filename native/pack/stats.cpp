#include "Scene.h"
#include <cstdio>
using namespace scene;
namespace scene{
#include "partition.h"
}
int main(){
 Mesh m;size_t start=0;
 partition(m,[&](const char* s){
 int bins[8]={};
 for(size_t i=start;i<m.v.size();i+=3){
 auto v=&m.v[i];float a=.5*length(cross(v[1].p-v->p,v[2].p-v->p));
 int k=0;for(float cut:{.002f,.01f,.05f,.25f,1.f,4.f})if(a>=cut)++k;
 bins[k]++;if(v->glow< -19.5)bins[7]++;
 }
 printf("%-24s %8zu |",s,(m.v.size()-start)/3);for(int a:bins)printf(" %7d",a);puts("");start=m.v.size();
 });printf("total %zu\n",start/3);
}
