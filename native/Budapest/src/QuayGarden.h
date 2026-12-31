#pragma once
#include "Geo.h"
#include "Foliage.h"

namespace scene {
inline void quayGardens(Mesh& m){
    // The upper pavement on the Pest side. All offsets measure from the
    // nearer track centre, positive towards the river. Railing at 3.65 m.
    auto along=[](float q){
        return norm(geo::quayPath(q+1,-1)-geo::quayPath(q-1,-1));
    };
    auto at=[&](float q,float offset,float h=0.f){
        auto p=geo::quayPath(q,-1),d=along(q);
        return V{p.x-d.z*offset,9.072f+h,p.z+d.x*offset};
    };
    // Match the existing rail-side slab. Keep the road visible beyond the
    // granite edging. The ground shader cuts the smaller paving joints.
    for(int q=-490;q<-265;q++){
        auto strip=[&](float s,float t,float a,float b,C c){
            m.quad(at(q,s,a),at(q+1,s,a),at(q+1,t,b),at(q,t,b),c);
        };
        strip(3.70f,4.66f,0,0,0x988e7e);
        strip(4.66f,4.77f,0,0,0x82796d);
        strip(4.77f,6.33f,0,0,0xb4a895);
        strip(6.33f,6.50f,0,0,q%3?0xc7baa4:0xbeb19e);
        strip(6.50f,6.53f,0,-.018f,0xb9ad9b);
        strip(6.53f,6.53f,-.018f,-.083f,0x8c8276);
    }
    for(int q:{-490,-265})
        m.quad(at(q,3.70f),at(q,6.5f),at(q,6.5f,-.08f),at(q,3.70f,-.08f),0x887f71);

    // Timber slats follow a shallow seat curve and a raked iron back.
    Mesh bench;
    constexpr C iron=0x284339;
    constexpr C wood[]={0xb16b37,0x95522b,0xa85d32,0xb97441,0xa46337};
    for(int i=0;i<5;i++){
        float x=(i-2)*.104f;
        bench.box({x,.444f+.36f*x*x,0},{.092f,.044f,2.04f},wood[i]);
        bench.prism({.216f+.018f*i,.521f+.09f*i,0},{.019f,-.004f,0},
                    {.008f,.039f,0},{0,0,1.02f},wood[4-i]);
    }
    for(float z:{-.81f,.81f}){
        for(float s:{-1.f,1.f}){
            bench.beam({s*.20f,.023f,z},{s*.117f,.39f,z},.055f,iron);
            bench.box({s*.2f,.018f,z},{.14f,.036f,.09f},iron);
        }
        bench.beam({-.26f,.399f,z},{.25f,.399f,z},.052f,iron);
        bench.beam({.237f,.39f,z},{.339f,.922f,z},.048f,iron);
        V prev{-.166f,.46f,z};
        for(int j=1;j<=7;j++){
            float a=PI*j/14;
            V p{-.166f-.064f*sinf(2*a)+.085f*(1-cosf(a)),.46f+.2f*sinf(a),z};
            bench.beam(prev,p,.032f,iron);
            prev=p;
        }
        bench.beam(prev,{.28f,.66f,z},.038f,iron);
    }

    uint32_t seed=478193;
    auto rnd=[&](){seed=1664525u*seed+1013904223u;return float(seed>>8)/16777216.f;};
    constexpr C flowers[]={0xc43438,0xdc5850,0xf2d9bd,0xbd303e,0x9d2931,0xe46761};
    constexpr C blades[]={0x879640,0xb5b863,0x65843a,0x99a754};
    for(int i=0;i<12;i++){
        float q=-481.f+i*18.75f;
        auto place=[&](const Mesh& piece,float station){
            auto d=along(station);
            m.append(piece,at(station,4.23f),atan2f(d.x,d.z));
        };
        place(bench,q);
        for(int s:{-1,1}){
            Mesh bed;
            // A recessed foot and narrow overhanging cap on each trough.
            bed.box({0,.04f,0},{.60f,.08f,3.68f},0x71695c);
            bed.box({0,.192f,0},{.70f,.254f,3.8f},0xb7a78d);
            bed.box({0,.32f,0},{.62f,.024f,3.72f},0x463628);
            for(int k:{-1,1}){
                bed.box({k*.335f,.33f,0},{.07f,.065f,3.84f},0xd0bfa3);
                bed.box({0,.33f,k*1.885f},{.60f,.065f,.07f},0xd0bfa3);
            }
            for(int j=0;j<12;j++){
                float z=(j-5.5f)*.30f;
                for(int row:{-1,1}){
                    V root{.137f*row,.328f,z+.052f*row+.08f*(rnd()-.5f)};
                    float h=.18f+.26f*rnd()+(row>0?.12f:0.f);
                    C bloom=rnd()<.32f?0:flowers[(i/2+j/5+(rnd()>.78f))%6];
                    shrub(bed,root,.225f,h,seed,bloom);
                }
                // Narrow arching blades and sunlit seed heads rise between
                // the broader flowers. Leave openings between the clumps.
                if(j%4==2)continue;
                for(int k=0;k<15;k++){
                    float a=2*PI*rnd(),h=.34f+.31f*rnd(),r=.085f+.17f*rnd();
                    V out{cosf(a),0,sinf(a)},side{-out.z,0,out.x};
                    V root=V{0,.33f,z}+out*.035f;
                    V mid=root+out*(r*.24f)+V{0,.76f*h,0},tip=root+out*r+V{0,h,0};
                    V w=side*.015f;
                    bed.quad(root-w,root+w,mid+w,mid-w,0x537337);
                    bed.tri(mid-w,mid+w,tip,blades[k%4]);
                    if(k%5==0)bed.tri(tip-w,tip+w,tip+out*.042f+V{0,.082f,0},0xc5b475);
                }
            }
            place(bed,q+4.05f*s);
        }
    }
}
} // namespace scene
