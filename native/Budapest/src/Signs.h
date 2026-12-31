#pragma once
#include "Geometry.h"
#include "Geo.h"
#include "Glyphs.h"
#include "Plates.h"

// Real letters for the browser city: one rectangle each, read from browser/signs.gz.
// Tags 28 to 31 mark them: 28 shop sign, 29 street name, 30 lit letter, 31 painted letter.
// The colour's top byte holds the picture cell and the corner.
// Only pack/export.cpp asks for these. The Mac app keeps its block letters.
namespace scene::signs {
constexpr float shopTag=28.f,plateTag=29.f,litTag=30.f,paintTag=31.f;
inline void card(Mesh& m,V p,V right,float w,float h,C ink,float tag,int cell){
    V x=right*(w*.5f),y{0,h*.5f,0};
    size_t first=m.v.size();
    m.quad(p-x-y,p+x-y,p+x+y,p-x+y,ink,tag);
    if(m.v.size()!=first+6)return;
    constexpr int corner[]={0,1,2,0,2,3};
    for(int i=0;i<6;i++)m.v[first+i].color=(ink&0xffffffu)|C(cell*4+corner[i])<<24;
}
inline int index(char32_t c){
    for(int i=0;letters[i];i++)if(letters[i]==c)return i;
    return -1;
}
// Centred on p, facing n. Capitals are cap metres tall and the line is at most width.
inline void text(Mesh& m,V p,V n,const char32_t* line,float width,float cap,C ink,float glow){
    V right{n.z,0,-n.x};
    float unit=cap/40.f,total=0;
    for(int i=0;line[i];i++){int k=index(line[i]);total+=(k<0?14.f:advance[k])*unit;}
    if(total<=0)return;
    float squeeze=std::min(1.f,width/total),pen=-total*squeeze*.5f;
    float tag=glow>=1.f?litTag:paintTag;
    for(int i=0;line[i];i++){
        int k=index(line[i]);
        float step=(k<0?14.f:advance[k])*unit*squeeze;
        // A cell is 48 by 64. The letter starts 4 in, its middle 2 below the cell's.
        if(k>=0)card(m,p+right*(pen+20.f*unit*squeeze)+V{0,2.f*unit,0},right,48*unit*squeeze,64*unit,ink,tag,k);
        pen+=step;
    }
}
// The plots of the hand built houses, as in map/prepare.py. No shops there.
inline bool bespoke(float x,float z){
    constexpr float plot[][5]={{175,-900.5f,145,302,-.1114f},{-308.9f,330.1f,213,333,.719f},{-653,-373,157,200,.44f},
        {790,-203,120,93,0},{1493,228,75,83,0},{918,1937,114,218,.66f},{1385,2728,142,180,.19f},{1431,2964,142,180,.19f},
        {1113,1427,105,173,.69f},{1160,1377,113,155,.69f},{643,1685,132,155,.117f},{-323,134,131,68,.288f},
        {-69.59f,452.94f,59,263,.356f}};
    for(auto& a:plot){
        float dx=x-a[0],dz=z-a[1],u=cosf(a[4]),v=sinf(a[4]);
        if(fabsf(dx*u-dz*v)<a[2]*.5f&&fabsf(dx*v+dz*u)<a[3]*.5f)return true;
    }
    return false;
}
// Flat ground floors near the river. A sign above every third shop window, on the same
// bay grid as the window shader, and only where the whole sign fits on its wall.
// Also collects points on the pavement for the weak light before the open shops.
inline void shopFronts(Mesh& m,std::vector<int>& lights){
    constexpr C boards[]={0x0d2b1f,0x450d0d,0x0a1738,0x0f0e0d,0xccb887};
    size_t end=m.v.size();
    for(size_t i=0;i+2<end;i+=3){
        Vertex a=m.v[i],b=m.v[i+1],top=m.v[i+2];
        int kind=int(lroundf(-a.glow));
        if(!(kind==1||kind==2||kind==3||kind==8||kind==10)||fabsf(a.glow+kind)>.3f)continue;
        // The first half of a wall: two ground corners, then one above 13 m.
        if(fabsf(a.n.y)>.1f||a.p.y>9.5f||b.p.y>9.5f||top.p.y<13.6f)continue;
        float length2=length(V{b.p.x-a.p.x,0,b.p.z-a.p.z});
        if(length2<3)continue;
        V mid=lerp(a.p,b.p,.5f),n=norm(V{a.n.x,0,a.n.z});
        if(std::min(fabsf(mid.x-geo::shore(-1,mid.z)),fabsf(mid.x-geo::shore(1,mid.z)))>850)continue;
        if(bespoke(mid.x,mid.z))continue;
        // The street side is the one whose road is nearer, within 10 m.
        float side=0;
        for(float reach:{2.f,6.f,10.f}){
            for(float s:{1.f,-1.f}){
                V f=mid+n*(s*reach);
                int gx=int(f.x+3072),gz=int(f.z+3584);
                if(gx<0||gz<0||gx>=8192||gz>=8192)continue;
                int land=geo::data().streets[size_t(gz)*8192+gx];
                if(side==0&&land>=3&&land<=5)side=s;
            }
        }
        if(side==0)continue;
        n=n*side;
        for(float s=1.8f;s<length2;s+=3.6f){
            V q=lerp(a.p,b.p,s/length2),f=q+n*1.7f;
            if((((uint32_t(int(q.x*7))*2654435761u)^(uint32_t(int(q.z*7))*2246822519u))>>16)%10<6){
                lights.push_back(int(lroundf(f.x)));lights.push_back(int(lroundf(f.z)));
            }
        }
        // Window spacing, as in browser/duna.wgsl. Walls tagged a quarter step off
        // a whole number also carry a width of their own, taken from the colour.
        float span=kind==1?3.64f:(kind==3?3.96f:3.32f);
        if(fabsf(a.glow+kind)>.1f){
            uint32_t house=((a.color&0xffffffu)*2654435761u)>>12;
            span+=-.25f+.6f*float(house%1000u)/1000.f;
        }
        // The shader measures along the wall with the packed normal. Round it the same way,
        // or the window grid slides by metres this far from the map's origin.
        V packed{float(lroundf(a.n.x*127)),0,float(lroundf(a.n.z*127))};
        V right=norm(V{packed.z,0,-packed.x})*side;
        float t0=dot(a.p,right),t1=dot(b.p,right),low=std::min(t0,t1),high=std::max(t0,t1);
        float half=std::min(1.36f,.41f*span);
        int line=int(lroundf(dot(V{a.p.x,0,a.p.z},n)*.5f));
        for(int bay=int(floorf(low/span+.31f));(bay+.19f)*span<high;bay++){
            float t=(bay+.19f)*span;
            if(((bay%3)+3)%3!=0||t-half<low+.08f||t+half>high-.08f)continue;
            uint32_t pick=((uint32_t(bay+65536)*2654435761u)^(uint32_t(line+65536)*2246822519u))>>9;
            V q=lerp(a.p,b.p,(t-t0)/(t1-t0));
            card(m,{q.x+n.x*.07f,13.21f,q.z+n.z*.07f},right,half*2,.42f,
                 boards[((pick*668265263u)>>13)%5],shopTag,int(pick%64u));
        }
    }
}
// Blue and white name plates, 3.4 metres up the corner walls.
inline void streetPlates(Mesh& m){
    for(const auto& s:plates){
        V n=norm(V{s.nx,0,s.nz}),right{n.z,0,-n.x};
        card(m,{s.x,geo::height(s.x,s.z)+3.4f,s.z},right,1.8f,.3f,0xffffff,plateTag,s.name);
    }
}
}
