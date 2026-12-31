#include "bvh.h"
using namespace optics;
struct Cell{V skyDir{},bounce{};float sky=0,lamp=0,occ=0,litBounce=0;};
struct Link{int index;V weight;};
struct Voxel{uint8_t a,b,c,d;};
uint8_t quantize(float x){return uint8_t(clamp(x*255.f+.5f,0.f,255.f));}
uint8_t encode(float x){return quantize(sqrtf(max(.0f,x)));}
struct Transport{
 Tree scene;
 Box box;
 V cell,inv;
 vector<Cell> map3;
 int at(V p)const{
   V c=product(p-box.lo,inv);
   return clamp(int(c.x),0,W-1)+W*(clamp(int(c.y),0,H-1)+H*clamp(int(c.z),0,D-1));
 }
 V pos(int k)const{return box.lo+product(cell,{.5f+k%W,.5f+(k/W)%H,.5f+k/(W*H)});}
 void bake(int id,int count){
    scene.load(count);box=scene.nodes[0].bounds;
    // Lower and upper room wings occupy one shared world-space light volume.
    box.lo=box.lo-white*.075f;box.hi=box.hi+white*.075f;
    cell=product(box.hi-box.lo,{1.f/W,1.f/H,1.f/D});inv=recip(cell);
    map3.resize(N);
    vector<Link> paths(N*rays);
    V dirs[8][rays];
    for(int j=0;j<8;j++)for(int k=0;k<rays;k++){
       float y=1-2*(k+.5f)/rays,r=sqrtf(1-y*y),az=k*2.39996323f+j*.803f;
       dirs[j][k]={r*cosf(az),y,r*sinf(az)};
    }
    parallel(N,[&](int ix){
       V p=pos(ix);Cell& c=map3[ix];
       for(int k=0;k<rays;k++){
          V d=dirs[(ix^(ix/W)^(ix/(W*H)))&7][k];
          float t=110.f;int h=scene.trace(p,d,t);
          Link& out=paths[ix*rays+k];out={-1,{}};
          if(h<0)continue;
          const Tri& a=scene.tr[h];
          c.occ+=1.f/(1.f+2.03f*t*t);
          if(a.g==6){
             float w=min(1.f,.23f+.87f*lum(a.c));
             c.sky+=w;c.skyDir+=d*w;continue;
          }
          if(a.g>6)continue;
          V n=dot(d,a.ng)>0?-a.ng:a.ng;
          float cosine=max(.15f,-dot(n,d));
          V hit=p+d*t+n*.31f;
          float fade=clamp(t*3.8f,.15f,1.f)*(.75f+.25f*cosine);
          V albedo=.76f*product(a.c,a.c)+a.c*.24f;
          out={at(hit),albedo*(fade/rays)};
       }
       c.skyDir=c.skyDir/(c.sky+1.6f);c.sky/=rays;c.occ/=rays;
       // The filaments subtend tiny angles. Sample the real emitting surfaces
       // explicitly and cast a finite shadow ray to the selected lamp cluster.
       for(const auto& l:scene.lamps){
          V delta=l.p-p;float d2=dot(delta,delta);
          if(d2>196.f||l.area<.00081f*d2)continue;
          float dist=sqrtf(d2),end=dist-.36f,visibility=1;
          if(end>.01f&&scene.trace(p,delta/dist,end,true)>=0)visibility=.072f;
          c.lamp+=visibility*l.area/(.72f+d2);
       }
    });
    vector<Cell> state=map3;
    // Two applications of the measured diffuse transport operator.
    for(int pass=0;pass<2;pass++){
       parallel(N,[&](int ix){
          V s{};float warm=0;
          for(int k=0;k<rays;k++){
             const Link& l=paths[ix*rays+k];if(l.index<0)continue;
             const auto& from=state[l.index];
             s+=product(l.weight,white*from.sky+from.bounce);
             warm+=lum(l.weight)*(from.lamp+from.litBounce);
          }
          map3[ix].bounce=s;map3[ix].litBounce=warm;
       });
       state=map3;
    }
    // One tent kernel removes sampling noise while preserving room-scale gradients.
    for(int stride:{1,W,W*H}){
       int span=stride==1?W:stride==W?H:D;
       for(int i=0;i<N;i++){
          int k=(i/stride)%span;
          auto& a=state[k?i-stride:i];auto& b=state[i];auto& d=state[k<span-1?i+stride:i];
          auto& c=map3[i];
          c.sky=.25f*(a.sky+2*b.sky+d.sky);
          c.skyDir=.25f*(a.skyDir+2*b.skyDir+d.skyDir);
          c.bounce=.25f*(a.bounce+2*b.bounce+d.bounce);
          c.lamp=.25f*(a.lamp+2*b.lamp+d.lamp);
          c.litBounce=.25f*(a.litBounce+2*b.litBounce+d.litBounce);
          c.occ=.17f*(a.occ+d.occ)+.66f*b.occ;
       }
       state=map3;
    }
    vector<Voxel> result(N*3);
    double sky=0,lamp=0,bled=0;int count2=0;
    for(int i=0;i<N;i++){
       const Cell& c=map3[i];V b=c.bounce;
       int row=i/W*3*W+i%W;
       result[row]={encode(c.sky*2.04f),encode(c.lamp*1.42f),quantize(c.occ),encode(c.litBounce*3.7f)};
       result[row+W]={encode(b.x*6.f),encode(b.y*6.f),encode(b.z*6.f),255};
       result[row+2*W]={quantize(.5f+.5f*c.skyDir.x),quantize(.5f+.5f*c.skyDir.y),quantize(.5f+.5f*c.skyDir.z),255};
       if(c.occ<.42f){sky+=c.sky;lamp+=c.lamp;bled+=lum(c.bounce);count2++;}
    }
    fwrite(result.data(),4,result.size(),stdout);
    assert(count2>0&&sky>0&&bled>0);
    fprintf(stderr,"room %d  %zu triangles  %zu lamp groups  sky %.4f  lamp %.4f  bounce %.5f\n",id,scene.tr.size(),scene.lamps.size(),sky/count2,lamp/count2,bled/count2);
    fflush(stdout);
 }
 void reflection(V center){
    vector<Voxel> env(EW*EH);
    parallel(EH,[&](int y){
       float b=((y+.5f)/EH-.5f)*PI;
       for(int x=0;x<EW;x++){
          float a=((x+.5f)/EW-.5f)*2*PI;
          V d{cosf(b)*sinf(a),sinf(b),cosf(b)*cosf(a)};
          float t=100.f;int h=scene.trace(center,d,t);V rgb{.17f,.13f,.08f};float day=.25f;
          if(h>=0){
             auto& tri=scene.tr[h];
             V n=dot(d,tri.ng)>0?-tri.ng:tri.ng;
             auto& l=map3[at(center+t*d+n*.37f)];
             if(tri.g>6){rgb=V{3.1f,2.32f,1.51f};day=0;}
             else if(tri.g==6){rgb=product(tri.c,{2.28f,2.41f,2.58f});day=1;}
             else{
                float sun=sqrtf(l.sky+.5f*lum(l.bounce)),lam=sqrtf(l.lamp+l.litBounce);
                day=sun/(sun+lam+.085f);rgb=product(tri.c,V{.23f,.188f,.16f}+V{1.23f,1.42f,1.63f}*sun+V{1.14f,.79f,.49f}*lam);
             }
          }
          env[y*EW+x]={encode(rgb.x*.31f),encode(rgb.y*.31f),encode(rgb.z*.31f),quantize(day)};
       }
    });
    fwrite(env.data(),4,env.size(),stdout);
 }
};
int main(int argc,char** argv){
 if(argc!=9)return 2;
 auto start=chrono::steady_clock::now();
 int id=atoi(argv[1]),count=atoi(argv[2]);
 if(id<1||id>7||count<3||count%3)return 2;
 Transport b;b.bake(id,count);
 for(int k=3;k<9;k+=3)b.reflection({float(atof(argv[k])),float(atof(argv[k+1])),float(atof(argv[k+2]))});
 V left=b.box.lo,right=b.box.hi;
 fwrite(&left,sizeof(V),1,stdout);fwrite(&right,sizeof(V),1,stdout);
 fprintf(stderr,"%.2f s\n",chrono::duration<float>(chrono::steady_clock::now()-start).count());
}
