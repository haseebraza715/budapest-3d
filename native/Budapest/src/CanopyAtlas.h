#pragma once
#include "Geometry.h"

namespace scene {
constexpr int canopyTile=512;

// A card represents a spray at the end of a limb. Channels are premultiplied
// light (170 = unity), leaf warmth, wood fraction, and cutout coverage.
inline std::vector<uint8_t> canopyPixels(){
    constexpr int n=canopyTile,stride=4*n;
    std::vector<uint8_t> atlas(stride*2*n*4);
    std::vector<int> depth(n*n);
    for(int tile=0;tile<8;++tile){
        uint8_t* image=atlas.data()+4*(tile%4*n+tile/4*n*stride);
        std::fill(depth.begin(),depth.end(),-1000);
        uint32_t seed=0xb137ad75u+0x9e3779b9u*tile;
        auto rnd=[&](float lo,float hi){
            seed=1664525u*seed+1013904223u;
            return lo+(hi-lo)*(float(seed>>8)/16777216.f);
        };
        auto dir=[](float a){return V{cosf(a),sinf(a),0};};
        auto jitter=[&](float s){return V{rnd(-s,s),rnd(-s,s),0};};
        // One local frame for the taper of a twig or the curved midrib of
        // a leaf. The two sides of a folded blade catch different light.
        // A pair of sparse and dense shoots for each leaf family.
        int family=tile/2;
        auto paint=[&](V a,V b,float radius,float tip,float light,float warmth,int layer){
            bool wood=tip>0;
            V axis=b-a;
            float len=length(axis);
            if(len<.1f)return;
            V u=axis/len,v{-u.y,u.x,0};
            float bend=wood?0:rnd(-.39f,.39f)*radius;
            float fold=wood?26:rnd(-42,42);
            float pad=radius+fabsf(bend)+1;
            int x0=std::max(6,int(std::min(a.x,b.x)-pad*fabsf(v.x)-1));
            int x1=std::min(n-7,int(std::max(a.x,b.x)+pad*fabsf(v.x)+1));
            int y0=std::max(6,int(std::min(a.y,b.y)-pad*fabsf(v.y)-1));
            int y1=std::min(n-7,int(std::max(a.y,b.y)+pad*fabsf(v.y)+1));
            float inv=1/len;
            for(int y=y0;y<=y1;++y)for(int x=x0;x<=x1;++x){
                V p{float(x)-a.x,float(y)-a.y,0};
                float t=dot(p,u)*inv;
                if(t<0||t>1)continue;
                float arch=t*(1-t)*4;
                float d=dot(p,v)-bend*arch;
                float width=radius+(tip-radius)*t;
                if(!wood){
                    // Rounded shoulders, fine saw teeth, and an acuminate tip.
                    float tooth=t*7+(d>0?.4f:0.f);
                    width=radius*sqrtf(arch)*(1.46f-1.13f*t)*
                          (.89f+.18f*(tooth-floorf(tooth)));
                    if(family==0){
                        // Three broad lobes with a longer centre point.
                        float side=t+(d>0?.03f:-.03f);
                        float lobe=std::max(0.f,1.f-8.f*fabsf(side-.46f));
                        width*=.83f+.41f*lobe+.20f*std::max(0.f,1-12*fabsf(side-.21f));
                    }else if(family==1)width*=1.10f-.26f*t;
                    else if(family==3)width*=.78f+.59f*t;
                }
                float alpha=std::min(1.f,width+.5f-fabsf(d));
                if(alpha<=0)continue;
                float shade=light+(d<0?fold:-fold);
                if(!wood){
                    float rib=std::max(0.f,1-fabsf(d)*1.35f);
                    float veins=t*5-fabsf(d)*.15f;
                    float ridge=fabsf(veins-floorf(veins)-.5f)*2;
                    shade+=52*(t-.5f)+rib*49+ridge*ridge*22-9;
                    shade+=16*std::max(0.f,1-width+fabsf(d));
                }
                auto* pixel=image+4*(y*stride+x);
                auto blend=[&](int k,float value){
                    pixel[k]=uint8_t(pixel[k]*(1-alpha)+std::clamp(value,0.f,255.f)*alpha+.5f);
                };
                blend(0,shade);blend(1,warmth);blend(2,wood?255:0);blend(3,255);
                if(alpha>.45f)depth[y*n+x]=layer;
            }
        };
        auto twig=[&](V a,V b,float start,float end,int layer){
            paint(a,b,start,end,rnd(90,152),128,layer);
        };

        // Separate the arch of the main shoot from the weight of the side
        // branches. Bring the outer knots forward before the central ones.
        constexpr float lean[]={-.12f,.14f,-.34f,.04f,.26f,-.18f,.36f,-.03f};
        float sweep=lean[tile];
        V stem[6]={{256,499,0}};
        for(int i=1;i<=5;++i){
            float h=(i-1)*82;
            stem[i]=V{256+sweep*h,435-h,0}+jitter(13);
            twig(stem[i-1],stem[i],3.7f-.53f*i,3.22f-.53f*i,0);
        }
        struct Knot{V p;float bearing;};
        std::array<Knot,25> knots;
        float phase=rnd(0,2*PI);
        for(int i=0;i<25;++i){
            float angle=phase+i*2.39996f;
            V offset=dir(angle)*sqrtf((24.5f-i)/25.f)*188+jitter(16);
            float gap=std::max(0.f,cosf(3.f*angle+phase));
            offset=offset*(1.f-.19f*gap*gap);
            V p{256+offset.x*(family==3?.80f:1.f)-sweep*offset.y*.5f,248+offset.y,0};
            if(family==2)p.y+=.0013f*offset.x*offset.x;
            float bearing=atan2f(offset.y*.7f-22,offset.x)+rnd(-.5f,.5f);
            knots[i]={p,bearing};
            int j=std::clamp(1+int((445-p.y)/90),1,4);
            V elbow=lerp(stem[j],p,.54f)+jitter(23);
            twig(stem[j],elbow,1.82f,1.2f,1);
            twig(elbow,p,1.3f,.8f,1);
        }
        int layer=2;
        for(auto [p,bearing]:knots){
            float light=190+(250-p.y)*.25f+rnd(-30,30);
            float hue=120+rnd(-53,53)+(tile%2?14:-8);
            int sprays=int(rnd(5,8))+(tile%2);
            for(int s=0;s<sprays;++s){
                float angle=bearing+s*2.39996f+rnd(-.52f,.52f);
                V from=p+jitter(7);
                V end=from+dir(angle)*rnd(46,90);
                end.x=std::clamp(end.x,38.f,473.f);
                end.y=std::clamp(end.y,38.f,473.f);
                V middle=lerp(from,end,.51f)+jitter(10);
                twig(p,middle,1.07f,.6f,layer);
                twig(middle,end,.68f,.35f,layer);
                float sun=light+rnd(-28,28);
                int count=int(rnd(10,16));
                for(int k=0;k<count;++k){
                    float t=(k+rnd(.1f,1))/count;
                    V a=t<.5f?lerp(p,middle,2*t):lerp(middle,end,2*t-1);
                    float yaw=angle+(k%2?1:-1)*rnd(.37f,1.73f);
                    V reach=dir(yaw)*rnd(16,31);
                    reach.y+=rnd(-2,6);
                    if(family==2)reach.y+=5.f;
                    float r=length(reach)*rnd(.18f,.388f);
                    if(family==0)r*=1.16f;
                    if(family==3)r*=.86f;
                    float shade=sun+59*(t-.5f)+rnd(-54,54);
                    float warmth=hue+rnd(-45,45)+.32f*(shade-175);
                    paint(a,a+reach,r,0,shade,warmth,++layer);
                }
            }
        }
        // Back leaves show through gaps in front sprays. Trace several short
        // offsets up the depth field to bake dappled light into the albedo.
        for(int y=6;y<n-6;++y)for(int x=6;x<n-6;++x){
            auto* pixel=image+4*(y*stride+x);
            if(!pixel[3])continue;
            int i=y*n+x,z=depth[i];
            float gain=1;
            // Tight contact under neighbouring leaf margins, with broader
            // penumbra where the occluder belongs to a higher spray.
            if(depth[i-2*n+3]>z+2)gain*=.83f;
            if(y>=17 && depth[i-16*n+5]>z+18)gain*=.87f;
            if(depth[i-3*n-2]>z+1)gain*=.64f;
            if(y>=11&&depth[i-11*n-4]>z+9)gain*=.73f;
            if(y>=26&&x>=12&&depth[i-26*n-12]>z+30)gain*=.67f;
            if(y>=49&&x>=18&&depth[i-49*n-18]>z+60)gain*=.8f;
            pixel[0]=uint8_t(pixel[0]*gain+.5f);
        }
    }
    return atlas;
}
} // namespace scene
