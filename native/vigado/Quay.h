#pragma once
#include "Alignment.h"
#include "City.h"
#include "Promenade.h"
#include "Streetcraft.h"
#include "Landing.h"
#include "VigadoHall.h"
#include "VigadoGarden.h"
#include "KorzoCafe.h"
#include "Tracks.h"
namespace scene::korzo {
inline void path(Mesh& m) {
 // The principal strip is laid in square granite flags. The dark strips are
 // inlays, not shadows. Model each stone with its own joints and variation.
 urban::RNG rng{553722};
 m.box({10.4f,-.12f,0},{21.4f,.215f,164},0x716962);
 m.box({44,-.16f,40},{46,.29f,80},0x958c80);
 constexpr C stones[]={0xb8ac99,0xc3b7a3,0xc9bcaa,0xcbbfac,0xbbae9a,0xb6ad9c,0xc2b4a1,0xb8ae9e,0xc1b29e};
 auto flag=[&](float x,float z,float w,float h,C c){
   float y=rng.f(-.0016f,.0016f);
   const float a=x+.002f,b=a+w-.004f,l=z+.002f,r=l+h-.004f;
   m.quad({a,y,l},{a,y,r},{b,y,r},{b,y,l},c,-15.f);
   if(x<12.5f&&fabsf(z)<55.f){
     m.quad({a,y,l},{b,y,l},{b,y-.012f,l-.002f},{a,y-.012f,l-.002f},0x837867);
     m.quad({a,y,r},{a,y,l},{a-.002f,y-.012f,l},{a-.002f,y-.012f,r},0x938779);
   }
 };
 for(int i=0;i<42;i++){
    bool dark=i==1||i==17||i==19||i==28||i==30;
    for(int j=-164;j<164;j++){
       float x=i*.5f,z=j*.5f;
       flag(x,z,.5f,.5f,dark?(rng()>.5f?0x575958:0x505352):stones[int(rng()*8.999f)]);
    }
 }
 for(int i=0;i<46;i++)for(int j=0;j<80;j++)flag(21+i,j,1,1,stones[int(rng()*8.999f)]);
 // Cast drainage channel with pairs of fine slots.
 for(int z=-79;z<=78;z++){
    m.box({.51f,.003f,z+.5f},{.107f,.015f,.996f},0x61594c);
    for(int i=0;i<23;i++)
       m.quad({.474f,.011f,z+i/23.f},{.474f,.011f,z+i/23.f+.015f},{.545f,.011f,z+i/23.f+.015f},{.545f,.011f,z+i/23.f},0x252524);
 }
 // Seeds, a few fallen leaves and chips around the edges.
 for(int i=0;i<1080;++i){
   V b{rng.f(.3,10),.006f,rng.f(-64,64)};
   if(i%3==0)b.x=rng.f(.32f,.86f);
   const V d=yawed({rng.f(.013,.086),0,0},rng()*PI*2),a={-d.z*.32f,.008f,d.x*.32f};
   const C colors[]={0x8c7939,0x95783e,0xba8c49,0x585434,0xad9767};
   C c=colors[i%5]; m.tri(b-d*.36f,b+a,b+d,c);m.tri(b-d*.36f,b+d,b+V{-a.x,.006f,-a.z},c);
 }
}
inline void lamp(Mesh& m,float z) {
 const V p={9.23f,0,z};
 constexpr C metal=0x323c3b;
 m.cyl(p,.162f,.132f,.38f,16,metal);
 m.cyl(p+V{0,.36f,0},.095f,.055f,4.04f,14,metal);
 for(float h:{.11f,.35f,.5f,3.72f,4.32f})m.cyl(p+V{0,h,0},.102f,.107f,.043f,16,0x59635b);
 m.cyl(p+V{0,4.3f,0},.049f,.011f,.44f,10,metal);
 for(float s:{-1.f,1.f}){
   const V c=p+V{0,4.06f,.31f*s};
   m.rod(p+V{0,3.97f,0},c,.025f,10,metal);
   m.sphere(c,{.235f,.235f,.235f},18,10,0xeae1c7,.75f);
   m.cyl(c+V{0,.205f,0},.102f,.043f,.052f,14,metal);
 }
}
inline void canopy(Mesh& m){
 urban::RNG rng{344};
 foliage::lowTreeDetail=false;
 int j=0;
 for(float z:{-77.f,-68.f,-58.f,-48.f,-38.f,-28.f,-18.f,-8.f,3.4f,12.f,21.5f,30.7f,37.f,48.f,58.f,68.f,78.f}){
   const V foot={7.56f+rng.f(-.17,.12),.018f,z};
   // Individual radial grilles over a recessed earth cut.
   m.box(foot,{1.65f,.022f,1.65f},0x5a5141);
   for(float side:{-1.f,1.f})for(V offset:{V{.838f*side,0,0},V{0,0,.838f*side}}){
      m.box(foot+offset,{offset.x?.043f:1.72f,.044f,offset.x?1.72f:.043f},0x9f9176);
   }
   for(int b=0;b<69;++b) {
     float a=b*(2*PI/69.f);
     V d={cosf(a),0,sinf(a)};const float e=.81f/std::max(fabsf(d.x),fabsf(d.z));
     m.beam(foot+d*.31f+V{0,.016f,0},foot+d*e+V{0,.016f,0},.016f,0x302f2c);
   }
   for(float r:{.34f,.48f,.675f,.8f}){
      V q={r,.016f,0};
      for(int i=0;i<36;i++){V next=yawed(q,PI/18);m.beam(foot+q,foot+next,.019f,0x36332e);q=next;}
   }
   const int seeds[]={16,19,13,28,32,14,39,40,41,6,11};
   size_t first=m.v.size();
   foliage::grow(m,foot,rng.f(8.4f,11.7f),seeds[j%11]+139*j,foliage::Detail::close);++j;
   for(size_t i=first;i<m.v.size();++i){
      auto& v=m.v[i];
      if(v.glow> -19.5f){v.glow=-14.75f;v.color=((v.color&0xfefefe)>>1)+0x17100c;}
   }
 }
 for(int z=-64;z<=64;z+=16)if(z!=0)lamp(m,z);
}
inline void build(Mesh& w){
 Mesh m;
 path(m);
 landing(m);
 canopy(m);
 streetcraft::build(m);
 Mesh princess;
 riverwalk::princess(princess);
 m.append(princess,{-191.f,1.09f-5.815f,-410.f});
 korzocafe::build(m);
 vigadotracks::build(m);
 w.append(m,zero,angle);
 vigadohall::build(w);
 vigadogarden::build(w);
}
}
