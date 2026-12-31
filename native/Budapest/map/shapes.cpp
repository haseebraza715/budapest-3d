// Measure projected roof and upper wall geometry in the exact in-game coordinates.
#include "Scene.h"
#include <cstdio>
using namespace scene;
using namespace scene::geo;
int main(int argc,char**argv){
 if(argc!=2)return 2;
 auto write=[&](const char* name,Mesh& m, Placement site, float theta,V centre,float h){
    FILE* f=fopen((std::string(argv[1])+"-"+name+".f32").c_str(),"wb");
    if(!f)throw std::runtime_error("footprints output");
    for(size_t i=0;i<m.v.size();i+=3){
        if(m.v[i].glow< -19.5f)continue;
        float y=0;V p[3];
        for(int k=0;k<3;k++){
            V v=m.v[i+k].p;
            p[k]=site(centre)+yawed(v,site.angle+theta);
            y+=p[k].y;
        }
        if(y<=h*3)continue;
        for(auto a:p){float pair[]={a.x,a.z};fwrite(pair,sizeof(float),2,f);}
    }
    fclose(f);m.v.clear();
 };
 Mesh m;
 buildCastle(m);write("buda",m,royal,PI*.5f,royal.origin+V{0,59,0},73);
 buildHotel(m);write("hotel",m,hotel,0,{},19);
 campus::Detail{m}.science(true);write("north",m,elte,PI*.5f,northBlock,18);
 campus::Detail{m}.science(false);write("south",m,elte,PI*.5f,southBlock,18);
 buildParliament(m);write("square",m,parl,-PI*.5f,parl.origin+V{0,10.15f,0},23);
}
