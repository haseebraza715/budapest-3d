#pragma once
#include "Geo.h"

// Margaret Island: water tower, music fountain, flower beds, benches, lamps
// and runners. Positions are from OpenStreetMap, in metres on the city grid.
namespace scene {
namespace island {
struct Spot {float x,z;};
constexpr float ground=5.f;                       // flat top of the island
constexpr V towerFoot{497.4f,ground,-3474.8f};    // way 135302046, 57 m high
constexpr V fountain{98.5f,ground,-2202.9f};      // way 180740489, 36 m wide
constexpr V roundBed{80.8f,ground,-2130.f};       // way 282055111, clear of the kerb
constexpr Spot lampSpots[]={
   {34.4f,-1878.5f},{39.1f,-1912.4f},{33.6f,-1929.0f},{45.5f,-1945.7f},{41.3f,-1963.9f},
   {53.4f,-1979.2f},{49.7f,-2001.2f},{62.4f,-2018.8f},{58.1f,-2039.0f},{189.6f,-2273.2f},
   {210.8f,-2274.6f},{157.7f,-2292.1f},{178.0f,-2354.6f},{233.4f,-2389.1f},{121.9f,-2418.5f},
   {234.7f,-2435.4f},{74.3f,-2445.1f},{87.8f,-2461.7f},{237.5f,-2463.6f},{83.9f,-2483.9f},
   {249.5f,-2488.8f},{97.5f,-2498.5f},{262.9f,-2514.0f},{107.0f,-2537.3f},{276.4f,-2538.8f},
   {88.2f,-2540.2f},{102.6f,-2559.7f},{289.1f,-2563.4f},{115.8f,-2576.3f},{307.9f,-2594.7f},
   {72.7f,-2598.8f},{318.1f,-2608.9f},{242.8f,-2650.5f},{34.5f,-2651.2f},{116.9f,-2654.3f},
   {14.1f,-2657.2f},{-0.2f,-2660.3f},{352.7f,-2665.8f},{130.2f,-2670.4f},{74.3f,-2671.3f},
   {249.6f,-2676.7f},{371.6f,-2695.5f},{-75.6f,-2698.4f},{253.8f,-2701.9f},{31.3f,-2703.1f},
   {139.4f,-2709.1f},{247.4f,-2712.7f},{0.4f,-2719.3f},{-24.1f,-2724.4f},{152.0f,-2724.7f},
   {285.8f,-2725.9f},{394.3f,-2726.4f},{33.0f,-2726.8f},{258.1f,-2730.5f},{-67.1f,-2731.1f},
   {310.1f,-2734.1f},{334.2f,-2739.1f},{359.6f,-2742.6f},{149.4f,-2749.8f},{407.2f,-2751.8f},
   {262.0f,-2756.3f},{-59.6f,-2756.8f},{162.8f,-2769.3f},{424.7f,-2777.0f},{-52.1f,-2780.7f},
   {264.6f,-2784.8f},{159.9f,-2793.5f},{438.2f,-2800.4f},{-44.6f,-2803.6f},{174.1f,-2814.5f},
   {269.9f,-2817.9f},{449.0f,-2825.9f},{171.3f,-2839.0f},{-31.3f,-2844.9f},{456.9f,-2853.4f},
   {184.3f,-2856.9f},{282.6f,-2867.9f},{180.9f,-2877.3f},{455.8f,-2890.1f},{291.7f,-2894.1f},
   {194.8f,-2898.4f},{191.7f,-2919.5f},{301.3f,-2921.1f},{458.2f,-2930.9f},{-1.2f,-2931.9f},
   {205.6f,-2935.1f},{424.6f,-2941.5f},{401.3f,-2946.7f},{309.4f,-2948.1f},{459.8f,-2950.5f},
   {377.8f,-2952.9f},{352.1f,-2959.2f},{225.8f,-2961.6f},{10.4f,-2964.8f},{331.7f,-2967.3f},
   {217.3f,-2970.9f},{20.0f,-2989.3f},{227.9f,-3028.2f},{42.8f,-3050.5f},{52.4f,-3072.1f},
   {65.2f,-3104.7f},{519.4f,-3115.5f},{72.1f,-3121.4f},{79.7f,-3141.7f},{488.8f,-3146.2f},
   {458.4f,-3155.7f},{89.8f,-3163.4f},{426.8f,-3165.2f},{395.8f,-3175.7f},{100.6f,-3189.7f},
   {461.2f,-3193.7f},{468.0f,-3219.7f},{124.7f,-3243.2f},{315.4f,-3264.5f},{141.6f,-3278.5f},
   {312.8f,-3285.1f},{497.8f,-3303.7f},{329.1f,-3304.8f},{504.0f,-3322.1f},{164.9f,-3326.6f},
   {327.9f,-3330.4f},{342.3f,-3345.4f},{178.4f,-3354.4f},{610.3f,-3359.3f},{339.3f,-3365.2f},
   {354.0f,-3380.9f},{191.6f,-3382.5f},{205.1f,-3408.3f},{551.0f,-3409.0f},{359.8f,-3427.5f},
   {219.4f,-3433.7f},{374.8f,-3444.5f},{234.0f,-3460.9f},{368.8f,-3461.1f},{247.4f,-3485.2f},
   {515.8f,-3504.9f},{483.9f,-3509.2f},{261.4f,-3512.3f},{518.6f,-3535.1f},{485.9f,-3535.6f}
};
constexpr Spot benchSpots[]={
   {-5.1f,-1822.3f},{27.6f,-1823.4f},{-11.2f,-1832.2f},{44.1f,-1917.7f},{44.8f,-1923.6f},
   {46.2f,-1927.9f},{47.7f,-1932.7f},{88.9f,-1980.7f},{78.1f,-1982.2f},{84.0f,-1995.9f},
   {98.8f,-2001.8f},{91.4f,-2013.6f},{145.3f,-2074.8f},{149.5f,-2085.3f},{154.4f,-2097.1f},
   {158.8f,-2107.6f},{127.3f,-2180.9f},{-28.2f,-2194.0f},{-30.5f,-2194.2f},{77.1f,-2202.4f},
   {134.3f,-2202.4f},{77.3f,-2205.8f},{78.2f,-2209.0f},{-58.1f,-2217.1f},{-59.0f,-2220.7f},
   {111.1f,-2223.6f},{108.8f,-2224.7f},{105.8f,-2225.8f},{110.6f,-2226.4f},{102.8f,-2226.7f},
   {107.6f,-2227.5f},{104.9f,-2228.4f},{5.9f,-2247.6f},{4.8f,-2249.9f},{4.2f,-2252.5f},{4.7f,-2255.0f},
   {-50.9f,-2256.4f},{-47.7f,-2257.8f},{167.8f,-2257.9f},{-44.1f,-2259.2f},{131.6f,-2260.7f},
   {127.9f,-2261.4f},{123.9f,-2262.8f},{-18.5f,-2266.6f},{-21.3f,-2266.8f},{109.5f,-2267.6f},
   {193.0f,-2271.8f},{3.7f,-2272.8f},{185.1f,-2277.0f},{9.4f,-2282.3f},{-20.8f,-2284.1f},
   {174.3f,-2284.3f},{7.8f,-2286.0f},{-14.6f,-2286.6f},{5.3f,-2288.6f},{165.9f,-2289.4f},
   {-2.4f,-2290.0f},{154.3f,-2295.2f},{97.3f,-2300.6f},{85.8f,-2313.2f},{58.5f,-2315.1f},
   {65.2f,-2318.4f},{87.4f,-2320.4f},{67.0f,-2325.5f},{113.0f,-2337.9f},{126.0f,-2383.1f},
   {129.0f,-2393.4f},{132.1f,-2402.0f},{270.2f,-2518.5f},{270.2f,-2521.1f},{330.4f,-2619.6f},
   {333.0f,-2623.7f},{28.9f,-2648.9f},{169.0f,-2649.8f},{19.0f,-2651.4f},{10.1f,-2653.4f},
   {176.1f,-2655.3f},{-0.0f,-2656.2f},{191.6f,-2660.5f},{194.5f,-2667.2f},{-10.3f,-2669.9f},
   {204.1f,-2670.8f},{364.8f,-2674.2f},{209.3f,-2679.4f},{214.8f,-2679.8f},{217.8f,-2686.9f},
   {225.6f,-2688.8f},{419.5f,-2691.5f},{376.3f,-2692.4f},{230.0f,-2696.1f},{236.7f,-2696.7f},
   {240.0f,-2703.5f},{31.1f,-2711.8f},{429.8f,-2715.9f},{272.4f,-2716.5f},{-5.0f,-2717.0f},
   {29.0f,-2727.7f},{292.7f,-2728.2f},{315.6f,-2730.5f},{306.5f,-2732.8f},{330.0f,-2733.8f},
   {22.2f,-2735.4f},{438.3f,-2736.7f},{320.5f,-2736.8f},{335.7f,-2739.2f},{365.5f,-2743.5f},
   {261.7f,-2754.1f},{421.2f,-2764.0f},{426.8f,-2771.5f},{462.4f,-2796.0f},{263.0f,-2815.0f},
   {450.3f,-2817.5f},{452.2f,-2822.6f},{474.9f,-2826.4f},{458.7f,-2842.2f},{197.5f,-2855.0f},
   {462.1f,-2856.1f},{488.2f,-2858.4f},{463.1f,-2865.2f},{283.5f,-2871.9f},{462.6f,-2882.3f},
   {499.7f,-2888.5f},{463.0f,-2893.3f},{511.2f,-2918.2f},{207.7f,-2921.9f},{212.6f,-2934.2f},
   {447.7f,-2943.6f},{425.7f,-2947.9f},{221.2f,-2954.4f},{525.8f,-2957.0f},{329.5f,-2976.4f},
   {328.5f,-2979.2f},{230.8f,-2981.8f},{326.8f,-2982.5f},{419.9f,-2983.6f},{441.5f,-2994.6f},
   {312.9f,-2998.1f},{238.7f,-3007.6f},{451.3f,-3008.0f},{454.9f,-3019.0f},{246.1f,-3028.5f},
   {552.2f,-3030.9f},{458.6f,-3031.1f},{354.9f,-3038.2f},{462.4f,-3043.6f},{518.1f,-3044.2f},
   {254.6f,-3045.5f},{358.7f,-3049.8f},{499.1f,-3051.8f},{362.1f,-3061.5f},{497.5f,-3066.7f},
   {366.5f,-3075.2f},{255.7f,-3077.1f},{473.3f,-3078.4f},{477.1f,-3090.2f},{373.0f,-3095.9f},
   {482.0f,-3104.9f},{270.9f,-3107.3f},{377.0f,-3108.2f},{485.8f,-3118.2f},{380.8f,-3120.6f},
   {488.8f,-3127.8f},{384.9f,-3133.6f},{275.5f,-3139.7f},{389.2f,-3147.2f},{541.6f,-3154.1f},
   {187.3f,-3161.4f},{189.4f,-3164.2f},{289.7f,-3164.4f},{192.1f,-3168.0f},{194.4f,-3171.7f},
   {196.7f,-3174.5f},{198.3f,-3177.3f},{515.3f,-3194.3f},{308.7f,-3201.2f},{548.2f,-3202.0f},
   {513.3f,-3202.6f},{304.6f,-3203.2f},{314.6f,-3203.3f},{496.4f,-3208.0f},{317.4f,-3208.8f},
   {490.4f,-3209.9f},{484.7f,-3211.8f},{479.0f,-3213.4f},{316.6f,-3214.2f},{473.4f,-3215.2f},
   {311.6f,-3216.6f},{203.7f,-3221.0f},{206.5f,-3221.4f},{450.3f,-3222.7f},{201.8f,-3223.6f},
   {207.6f,-3224.4f},{203.8f,-3226.5f},{432.8f,-3228.3f},{214.5f,-3231.1f},{223.1f,-3234.2f},
   {533.8f,-3235.7f},{227.8f,-3238.8f},{229.9f,-3243.4f},{501.2f,-3315.9f},{426.6f,-3366.2f},
   {526.5f,-3367.9f},{528.4f,-3371.8f},{615.0f,-3389.0f},{549.2f,-3419.8f},{553.3f,-3430.7f},
   {676.9f,-3432.1f},{567.2f,-3456.5f},{706.8f,-3544.0f}
};
constexpr Spot loopSpots[]={
   {-99.5f,-2374.7f},{-98.2f,-2366.6f},{-97.2f,-2358.4f},{-98.6f,-2349.3f},{-98.8f,-2339.6f},
   {-95.3f,-2306.9f},{-91.5f,-2266.8f},{-89.5f,-2245.5f},{-83.0f,-2171.8f},{-71.2f,-2093.1f},
   {-46.5f,-1976.5f},{-44.9f,-1969.7f},{-25.1f,-1884.8f},{-21.9f,-1871.0f},{-17.2f,-1845.4f},
   {-11.9f,-1838.5f},{-8.4f,-1835.5f},{-4.8f,-1832.8f},{1.4f,-1829.0f},{7.1f,-1826.5f},{16.1f,-1824.6f},
   {22.4f,-1824.2f},{26.3f,-1825.5f},{31.0f,-1828.5f},{35.3f,-1831.5f},{40.3f,-1837.3f},
   {41.9f,-1841.2f},{44.6f,-1848.2f},{50.4f,-1865.1f},{53.7f,-1878.0f},{62.1f,-1909.6f},
   {69.2f,-1933.6f},{77.1f,-1957.6f},{88.4f,-1984.8f},{100.7f,-2010.5f},{126.7f,-2067.0f},
   {151.7f,-2119.8f},{185.6f,-2191.6f},{191.0f,-2203.2f},{203.4f,-2228.9f},{212.3f,-2248.0f},
   {214.5f,-2252.6f},{218.2f,-2261.3f},{221.4f,-2268.5f},{225.5f,-2275.4f},{228.2f,-2279.1f},
   {230.3f,-2281.9f},{234.9f,-2288.3f},{239.1f,-2295.2f},{245.1f,-2307.0f},{267.6f,-2351.1f},
   {277.0f,-2370.4f},{288.9f,-2395.0f},{307.7f,-2433.7f},{324.6f,-2473.3f},{345.2f,-2514.3f},
   {356.9f,-2540.6f},{358.8f,-2545.0f},{366.1f,-2561.1f},{369.2f,-2567.8f},{374.3f,-2579.2f},
   {379.7f,-2591.9f},{400.8f,-2641.5f},{412.9f,-2670.5f},{427.3f,-2704.6f},{444.9f,-2747.2f},
   {468.6f,-2806.0f},{490.2f,-2857.9f},{511.1f,-2912.6f},{516.5f,-2925.8f},{532.4f,-2969.1f},
   {553.4f,-3028.0f},{554.2f,-3030.4f},{562.7f,-3057.1f},{571.6f,-3085.0f},{587.8f,-3132.3f},
   {607.8f,-3190.2f},{624.2f,-3240.9f},{643.7f,-3305.6f},{655.8f,-3348.4f},{669.8f,-3397.3f},
   {677.6f,-3422.9f},{692.9f,-3482.2f},{697.1f,-3498.4f},{700.8f,-3511.5f},{710.2f,-3544.8f},
   {721.1f,-3591.4f},{726.7f,-3617.5f},{734.1f,-3651.9f},{748.3f,-3727.3f},{759.9f,-3780.1f},
   {763.2f,-3795.0f},{774.0f,-3867.0f},{778.4f,-3901.0f},{782.0f,-3928.1f},{788.3f,-3980.9f},
   {790.8f,-4000.7f},{794.1f,-4026.6f},{801.8f,-4082.7f},{802.1f,-4085.2f},{807.8f,-4130.5f},
   {810.4f,-4153.3f},{813.0f,-4176.8f},{815.3f,-4201.3f},{815.7f,-4205.3f},{815.8f,-4208.8f},
   {815.4f,-4211.0f},{814.6f,-4216.0f},{803.8f,-4219.1f},{778.6f,-4226.3f},{762.2f,-4231.9f}
};
// Beds of the rose garden, each a line of points.
inline const std::vector<std::vector<Spot>>& roseBeds(){
    static const std::vector<std::vector<Spot>> beds={
        {{376.6f,-3086.6f},{401.8f,-3163.6f},{439.7f,-3152.7f}},
        {{367.f,-3018.7f},{360.f,-3032.f},{375.f,-3080.5f}},
        {{377.6f,-3036.5f},{390.5f,-3075.6f}},
        {{486.f,-3137.4f},{461.f,-3060.3f}},
        {{431.9f,-2998.f},{444.6f,-3004.6f},{459.9f,-3053.3f}},
        {{447.f,-3065.4f},{459.4f,-3103.6f},{459.8f,-3111.f},{456.f,-3121.9f},{447.6f,-3130.3f}},
        {{392.7f,-3082.f},{405.f,-3120.f},{409.4f,-3127.f},{415.6f,-3132.2f},{425.f,-3135.4f},{434.2f,-3134.8f}}
    };
    return beds;
}
inline float gap(float x,float z,Spot a,Spot b){
    float dx=b.x-a.x,dz=b.z-a.z;
    float t=std::clamp(((x-a.x)*dx+(z-a.z)*dz)/(dx*dx+dz*dz),0.f,1.f);
    return hypotf(x-a.x-t*dx,z-a.z-t*dz);
}
// True where no tree may stand.
inline bool keepClear(float x,float z){
    if(hypotf(x-towerFoot.x,z-towerFoot.z)<15||hypotf(x-fountain.x,z-fountain.z)<27||
       hypotf(x-roundBed.x,z-roundBed.z)<25)return true;
    for(auto s:lampSpots)if(hypotf(x-s.x,z-s.z)<1.5f)return true;
    for(auto s:benchSpots)if(hypotf(x-s.x,z-s.z)<1.9f)return true;
    for(size_t i=1;i<std::size(loopSpots);i++)if(gap(x,z,loopSpots[i-1],loopSpots[i])<2.1f)return true;
    for(auto& bed:roseBeds())for(size_t i=1;i<bed.size();i++)if(gap(x,z,bed[i-1],bed[i])<3.5f)return true;
    return false;
}
// A band between two level circles, without lids.
inline void band(Mesh& m,V c,float r0,float y0,float r1,float y1,int n,C col,float g=0,float turn=0){
    auto at=[&](int i,float r,float y){float a=turn+2*PI*(i%n)/n;return c+V{r*cosf(a),y,r*sinf(a)};};
    for(int i=0;i<n;i++)m.quad(at(i,r0,y0),at(i,r1,y1),at(i+1,r1,y1),at(i+1,r0,y0),col,g);
}
inline void waterTower(Mesh& m){
    constexpr C stone=0xe3d8c0,pale=0xf0e8d6,shade=0xc3b69c,dark=0x35322d,glass=0x465153,roof=0x5f7f74;
    const V o=towerFoot,up{0,1,0};
    auto dir=[](float a){return V{cosf(a),0,sinf(a)};};
    // Flat panel on the outside of a round wall.
    auto panel=[&](float a,float r,float y,float w,float h,C col,float g=0){
        V d=dir(a),x{-d.z,0,d.x};V p=o+d*r+up*y;x=x*(w*.5f);
        m.quad(p-x,p+x,p+x+up*h,p-x+up*h,col,g);
    };
    band(m,o,11.5f,.05f,0,.06f,24,0xcfc3a4);
    band(m,o,8.7f,0,8.5f,.9f,16,shade);band(m,o,8.5f,.9f,7.4f,.9f,16,pale);
    // Ground floor: a drum with eight tall arches and a door.
    band(m,o,7.4f,.9f,7.4f,8.2f,16,stone,0,PI/16);
    band(m,o,7.4f,8.2f,8.1f,8.6f,16,pale,0,PI/16);band(m,o,8.1f,8.6f,8.1f,9.1f,16,pale,0,PI/16);
    band(m,o,8.1f,9.1f,3.3f,10.4f,16,roof,-4,PI/16);
    for(int i=0;i<8;i++){
        float a=i*PI/4,r=7.5f;
        panel(a,r,i==0?.9f:2.2f,2.f,i==0?3.7f:2.4f,i==0?0x5b4030:dark);
        V d=dir(a),x{-d.z,0,d.x},p=o+d*r+up*4.6f;
        for(int k=0;k<6;k++){
            auto arc=[&](int j,float q){float b=PI*j/6;return p+x*(q*cosf(b))+up*(q*sinf(b));};
            m.tri(p,arc(k,1.f),arc(k+1,1.f),dark);
            m.quad(arc(k,1.f)+d*.05f,arc(k,1.35f)+d*.05f,arc(k+1,1.35f)+d*.05f,arc(k+1,1.f)+d*.05f,pale);
        }
    }
    // The slim shaft holds the stairs. Eight pillars carry the tank.
    band(m,o,3.3f,9.6f,3.f,37.5f,16,stone);
    for(int i=0;i<11;i++)panel(i*PI/4+PI/8+.0f,3.32f-.028f*i*1.f,12.f+i*2.25f,.62f,1.5f,glass);
    for(int i=0;i<8;i++){
        float a=i*PI/4;V d=dir(a),x{-d.z,0,d.x};
        m.prism(o+d*6.35f+up*22.6f,x*.48f,up*14.2f,d*.62f,pale);
        for(float y:{18.f,27.5f}){
            V q=dir(a+PI/4);
            m.beam(o+d*6.3f+up*y,o+q*6.3f+up*y,.62f,stone);
            m.beam(o+d*3.f+up*y,o+d*6.2f+up*y,.5f,stone);
        }
        // Round arch between two pillars, just below the gallery.
        V e=o+d*6.35f,f=o+dir(a+PI/4)*6.35f;
        for(int k=0;k<6;k++){
            auto rib=[&](int j){float t=j/6.f;return lerp(e,f,t)+up*(33.6f+2.7f*sinf(PI*t));};
            V top=up*37.1f;V g=lerp(e,f,k/6.f)+top,h=lerp(e,f,(k+1)/6.f)+top;
            m.quad(rib(k),rib(k+1),h,g,pale);
        }
    }
    // Lookout gallery behind an open ring of columns.
    band(m,o,6.3f,36.8f,8.7f,38.4f,24,stone);band(m,o,8.7f,38.4f,8.7f,39.5f,24,pale);
    band(m,o,8.7f,39.5f,6.9f,39.4f,24,shade);band(m,o,6.9f,38.6f,6.9f,42.6f,16,glass,.2f);
    for(int i=0;i<16;i++){
        V d=dir(i*PI/8),x{-d.z,0,d.x};
        m.prism(o+d*8.25f+up*41.f,x*.2f,up*1.6f,d*.2f,pale);
    }
    // Tank with flat pilasters, small windows and a deep cornice.
    band(m,o,6.9f,42.4f,8.8f,42.6f,24,shade);band(m,o,8.8f,42.6f,8.8f,43.2f,24,pale);
    band(m,o,8.8f,43.2f,7.9f,43.4f,24,pale);band(m,o,7.9f,43.4f,7.9f,49.1f,24,stone);
    for(int i=0;i<12;i++){
        float a=i*PI/6;V d=dir(a),x{-d.z,0,d.x};
        m.prism(o+d*7.95f+up*46.2f,x*.34f,up*2.9f,d*.2f,pale);
        panel(a+PI/12,7.93f,45.f,1.05f,2.f,glass);
    }
    band(m,o,7.9f,49.1f,9.3f,49.8f,24,pale);band(m,o,9.3f,49.8f,9.3f,50.2f,24,pale);
    // Bell shaped copper roof, lantern and spire.
    constexpr float bell[][2]={{9.4f,50.2f},{7.2f,51.4f},{4.6f,52.3f},{2.5f,53.4f},{1.7f,54.f}};
    for(int k=0;k<4;k++)band(m,o,bell[k][0],bell[k][1],bell[k+1][0],bell[k+1][1],24,roof,-4);
    band(m,o,1.25f,54.f,1.25f,55.3f,8,pale);band(m,o,1.9f,55.3f,0,56.8f,8,roof,-4);
    m.beam(o+up*56.6f,o+up*59.4f,.14f,0x46493f);
}
inline C vary(C c,unsigned k){
    float t=.84f+.32f*float((k*2654435761u)>>24)/255.f;
    auto ch=[&](int s){return C(std::min(255.f,((c>>s)&255)*t))<<s;};
    return ch(16)|ch(8)|ch(0);
}
// A cluster of flowers on the leaf texture of the trees. The upper corners
// carry the flower colour and the lower ones the green of the stems.
inline void blossom(Mesh& m,V p,V along,V out,float w,float h,unsigned id,C col){
    V rise=norm(out*.95f+V{0,.62f,0})*h,n=norm(V{0,1,0}+out*.35f);
    float tile=-20.f-float(id*7%8);
    C top=vary(col,id),low=vary(0x4d6a34,id+5);
    V c=p+V{0,.05f,0};
    Vertex tl{c+rise-along*w,top,n,tile},tr{c+rise+along*w,top|0x01000000u,n,tile};
    Vertex br{c+along*w-rise*.12f,low|0x02000000u,n,tile},bl{c-along*w-rise*.12f,low|0x03000000u,n,tile};
    m.v.insert(m.v.end(),{tl,tr,br,tl,br,bl});
}
// Three leaning clusters fill one length of a bed.
inline void plant(Mesh& m,V p,V along,V out,float wide,unsigned id,C one,C two,int cards=3){
    float r=float((id*2246822519u)>>24)/255.f-.5f;
    blossom(m,p+along*(.2f*r)-out*(.02f*wide),along,out,.62f,wide*.6f,id,id%3?one:two);
    blossom(m,p-along*(.2f*r)+out*(.02f*wide),along,-out,.62f,wide*.6f,id+31,(id+1)%3?one:two);
    if(cards>2)blossom(m,p-out*(wide*.28f)+V{0,.1f,0},norm(along+out*r),out,.55f,wide*.42f,id+67,(id+2)%3?one:two);
}
inline void flowerRing(Mesh& m,V c,float r,float wide,C a,C b,int parts=1,float open=0){
    band(m,c,r-wide*.5f,.03f,r+wide*.5f,.035f,48,0x45602d);
    int n=int(2*PI*r/.82f);
    for(int i=0;i<n;i++){
        float t=float(i)/n*parts;t-=floorf(t);
        if(t<open)continue;
        float w=2*PI*i/n;V d{cosf(w),0,sinf(w)};
        plant(m,c+d*r+V{0,.03f,0},{-d.z,0,d.x},d,wide,unsigned(i),a,b);
    }
}
inline void musicFountain(Mesh& m){
    const V o=fountain;const V up{0,1,0};
    constexpr C rim=0xd9cfba,water=0x2b5058,jet=0xc4e6ee;
    band(m,o,18.2f,0,18.2f,.62f,40,rim);band(m,o,18.2f,.62f,17.3f,.62f,40,0xece4d3);
    band(m,o,17.3f,.62f,17.3f,.3f,40,rim);band(m,o,17.3f,.36f,0,.4f,40,water,.17f);
    band(m,o,6.1f,.4f,6.f,.85f,24,rim);band(m,o,6.f,.85f,5.5f,.85f,24,0xece4d3);band(m,o,5.5f,.75f,0,.78f,24,water,.17f);
    // Each jet is two crossed ribbons that widen as the water falls.
    auto stream=[&](V a,V b,float height,float width){
        V ahead=norm(b-a),side{-ahead.z,0,ahead.x};
        constexpr int n=8;
        auto at=[&](int k,V across){
            float t=float(k)/n;
            return lerp(a,b,t)+up*(4*height*t*(1-t))+across*(width*(.55f+1.25f*t));
        };
        for(V across:{side,norm(ahead*.6f+up*.6f)})
            for(int k=0;k<n;k++)m.quad(at(k,-across),at(k,across),at(k+1,across),at(k+1,-across),jet,.72f);
    };
    auto spot=[&](float r,float a,float y){return o+V{r*cosf(a),y,r*sinf(a)};};
    for(int i=0;i<24;i++){float a=i*PI/12;stream(spot(15.6f,a,.42f),spot(8.6f,a,.42f),i%2?3.4f:4.6f,.075f);}
    for(int i=0;i<12;i++){float a=(i+.5f)*PI/6;stream(spot(5.f,a,.8f),spot(1.6f,a,.8f),6.6f,.085f);}
    for(int i=0;i<8;i++){float a=(i+.25f)*PI/4;stream(spot(.25f,a,.8f),spot(3.1f,a,.8f),9.4f,.12f);}
    // Warm lights on the rim. They also feed the lamp light on the ground.
    for(int i=0;i<12;i++)m.box(spot(17.75f,i*PI/6+.13f,.72f),{.3f,.16f,.3f},0xffd9a0,2.6f);
    flowerRing(m,o,20.1f,1.5f,0xb93a38,0xd9a83a,8,.16f);
}
// Direction of the nearest path or road, for the front of a bench.
inline float facing(Spot s){
    auto& map=geo::data().streets;
    for(float r=1;r<9;r+=1)for(int k=0;k<24;k++){
        float a=k*PI/12;int i=int(s.x+r*sinf(a)+3072),j=int(s.z+r*cosf(a)+3584);
        if(i>=0&&j>=0&&i<8192&&j<8192&&map[size_t(j)*8192+i]>=3)return a;
    }
    return 0;
}
inline void furniture(Mesh& m){
    constexpr C iron=0x273335,wood=0x975934;
    for(auto s:lampSpots){
        V p{s.x,ground-.05f,s.z};
        band(m,p,.13f,0,.07f,4.f,4,iron);
        band(m,p,.13f,4.f,.27f,4.5f,4,0xffd294,3.5f);band(m,p,.36f,4.5f,0,4.78f,4,iron);
    }
    for(auto s:benchSpots){
        float a=facing(s);
        V f=yawed({0,0,1},a),x=yawed({1,0,0},a),p{s.x,ground,s.z},up{0,1,0};
        // Seat and back without the faces nobody sees.
        auto plank=[&](V c,V wide,V deep){
            V l=x*.9f;
            m.quad(c-l-wide,c+l-wide,c+l+wide,c-l+wide,wood);
            m.quad(c-l+wide,c+l+wide,c+l+wide-deep,c-l+wide-deep,wood);
            m.quad(c-l-wide-deep,c+l-wide-deep,c+l+wide-deep,c-l+wide-deep,wood);
        };
        plank(p+up*.5f,f*.23f,up*.07f);
        plank(p-f*.28f+up*.78f,up*.17f-f*.05f,f*.06f);
        for(float t:{-.7f,.7f}){V q=p+x*t;m.quad(q-f*.24f,q+f*.22f,q+f*.22f+up*.44f,q-f*.3f+up*.62f,iron);}
    }
}
inline void build(Mesh& m){
    waterTower(m);
    musicFountain(m);
    flowerRing(m,roundBed,15.6f,1.9f,0xb8323a,0xd2544e);
    flowerRing(m,roundBed,11.7f,1.9f,0xd9a83a,0xd28434);
    flowerRing(m,roundBed,7.8f,1.8f,0xe2d8cc,0xd3a0b0);
    flowerRing(m,roundBed,4.f,1.8f,0x79509a,0x9c6db2);
    constexpr C roses[]={0xc93347,0xe8a0ab,0xf2e6d0,0xe7bd55};
    unsigned id=0;
    for(auto& bed:roseBeds()){
        ++id;
        for(size_t i=1;i<bed.size();i++){
            V a{bed[i-1].x,ground,bed[i-1].z},b{bed[i].x,ground,bed[i].z};
            float len=length(b-a);V d=(b-a)/len,x{-d.z,0,d.x};
            V lift{0,.03f,0};
            m.quad(a-x*.75f+lift,b-x*.75f+lift,b+x*.75f+lift,a+x*.75f+lift,0x45602d);
            int n=std::max(1,int(len/1.15f));
            for(int k=0;k<n;k++)
                plant(m,lerp(a,b,(k+.5f)/n)+lift,d,x,1.5f,id*97+k,roses[(id+k/9)%4],roses[(id+k/9+1)%4],2);
        }
    }
    furniture(m);
}
// Runners. One light figure in eight steps of a stride, facing +z.
constexpr int runnerKinds=3,runnerSteps=8;
constexpr float strideLength=2.35f;
inline void runner(Mesh& m,int kind,float phase){
    constexpr C shirts[]={0xd9422f,0x2f8f9d,0xe8c83a},shorts[]={0x23272e,0x2b2f45,0x3a4a63};
    constexpr C skins[]={0xe0ac86,0xc98d66,0xecc1a0},hairs[]={0x3a2a20,0x6b4326,0x241d1a},shoes[]={0xf0f0ea,0xf07d3a,0x3f7fc4};
    const V up{0,1,0};
    auto tube=[&](V a,V b,float r,float q,C c,bool closed=false){
        V y=norm(b-a),x=norm(cross(fabsf(y.z)>.9f?up:V{0,0,1},y)),z=cross(x,y);
        a-=y*(r*.35f);b+=y*(q*.35f);
        constexpr int n=6;
        for(int i=0;i<n;i++){
            auto side=[&](int k){float t=2*PI*(k%n)/n;return x*cosf(t)+z*sinf(t);};
            V d=side(i),e=side(i+1);
            Vertex p{a+d*r,c,d,0},s{a+e*r,c,e,0},t{b+e*q,c,e,0},u{b+d*q,c,d,0};
            m.v.insert(m.v.end(),{p,s,t,p,t,u});
            if(closed){
                Vertex o{a-y*(r*.5f),c,-y,0},e{b+y*(q*.6f),c,y,0};
                m.v.insert(m.v.end(),{o,s,p,e,u,t});
            }
        }
    };
    // Smooth body of stacked ovals: {height, half width, half depth, forward}.
    auto body=[&](const float (*ring)[4],int count,V o,int n,C c,C under=0,int change=0){
        auto at=[&](int j,int i){float t=2*PI*(i%n)/n;return o+V{ring[j][1]*cosf(t),ring[j][0],ring[j][3]+ring[j][2]*sinf(t)};};
        auto normal=[&](int j,int i){float t=2*PI*(i%n)/n;int a=std::max(0,j-1),b=std::min(count-1,j+1);
            float rise=ring[b][0]-ring[a][0],taper=ring[a][1]-ring[b][1];
            return norm(V{cosf(t)*rise,taper,sinf(t)*rise});};
        for(int j=0;j+1<count;j++)for(int i=0;i<n;i++){
            C paint=j<change?under:c;
            Vertex p{at(j,i),paint,normal(j,i),0},s{at(j,i+1),paint,normal(j,i+1),0};
            Vertex t{at(j+1,i+1),paint,normal(j+1,i+1),0},u{at(j+1,i),paint,normal(j+1,i),0};
            m.v.insert(m.v.end(),{p,s,t,p,t,u});
        }
    };
    struct Leg {V knee,ankle,toe;};
    auto swing=[](float angle){return V{0,-cosf(angle),sinf(angle)};};
    Leg legs[2];float low=9;
    for(int k=0;k<2;k++){
        float f=phase+k*PI,thigh=.22f+.72f*cosf(f),bend=.22f+1.55f*std::max(0.f,-sinf(f-.45f));
        V knee=swing(thigh)*.44f,ankle=knee+swing(thigh-bend)*.43f;
        float pitch=std::clamp(thigh-bend+.25f,-1.2f,.45f);
        legs[k]={knee,ankle,ankle+V{0,sinf(pitch)*.17f-.03f,cosf(pitch)*.17f}};
        low=std::min({low,ankle.y-.05f,legs[k].toe.y});
    }
    V hip{0,.012f-low+.035f*fabsf(sinf(phase)),0};
    for(int k=0;k<2;k++){
        V o=hip+V{k?-.088f:.088f,0,0};
        V half=lerp(o,o+legs[k].knee,.62f);
        tube(o,o+legs[k].knee,.082f,.056f,skins[kind]);
        tube(o+up*.02f,half,.105f,.088f,shorts[kind]);
        tube(o+legs[k].knee,o+legs[k].ankle,.056f,.036f,skins[kind]);
        tube(o+legs[k].ankle-V{0,.015f,.04f},o+legs[k].toe,.045f,.034f,shoes[kind],true);
    }
    constexpr float torso[][4]={{-.07f,.12f,.09f,0},{.05f,.155f,.105f,0},{.22f,.132f,.092f,.03f},{.40f,.172f,.112f,.07f},{.50f,.16f,.09f,.085f},{.55f,.05f,.05f,.09f}};
    body(torso,6,hip,8,shirts[kind],shorts[kind],1);
    V neck=hip+V{0,.53f,.092f};tube(neck,neck+V{0,.1f,.02f},.05f,.047f,skins[kind]);
    V head=neck+V{0,.1f,.035f};
    constexpr float skull[][4]={{-.03f,.03f,.045f,.03f},{.03f,.066f,.082f,.015f},{.11f,.077f,.096f,0},{.19f,.06f,.078f,-.005f},{.235f,.012f,.014f,-.01f}};
    body(skull,5,head,8,skins[kind]);
    constexpr float cap[][4]={{.05f,.07f,.07f,-.035f},{.13f,.085f,.092f,-.018f},{.20f,.071f,.085f,-.012f},{.25f,.012f,.014f,-.014f}};
    body(cap,4,head,8,hairs[kind]);
    if(kind==1){float wag=.05f*sinf(2*phase);tube(head+V{0,.15f,-.1f},head+V{.4f*wag,.02f+wag,-.24f},.035f,.012f,hairs[kind]);}
    for(int k=0;k<2;k++){
        float s=k?-1.f:1.f,f=phase+(k?0:PI)+PI,angle=-.18f-.62f*cosf(f);
        V shoulder=hip+V{.175f*s,.46f,.08f},elbow=shoulder+norm(swing(angle)+V{.22f*s,0,0})*.28f;
        V hand=elbow+norm(swing(angle+1.65f)+V{-.28f*s,0,0})*.25f;
        tube(shoulder,lerp(shoulder,elbow,.45f),.058f,.052f,shirts[kind]);
        tube(shoulder,elbow,.045f,.036f,skins[kind]);tube(elbow,hand,.036f,.032f,skins[kind],true);
    }
}
// Closed running routes. Three lanes of the red stadium track, then the
// real running path round the southern end of the island, out and back.
struct Run {std::vector<V> p;std::vector<float> at;};
inline const std::vector<Run>& runs(){
    static const std::vector<Run> all=[](){
        std::vector<Run> list;
        auto close=[&](std::vector<V> p){
            p.push_back(p[0]);Run r;float d=0;
            for(size_t i=0;i<p.size();i++){if(i)d+=length(p[i]-p[i-1]);r.at.push_back(d);}
            r.p=std::move(p);list.push_back(std::move(r));
        };
        // Same shape as the track in Riverside.h. Athletes run anticlockwise.
        for(float radius:{36.6f,37.7f,38.8f}){
            std::vector<V> p;
            for(int half=0;half<2;half++)for(int i=0;i<=20;i++){
                float a=(half?PI:2*PI)-PI*i/20;
                float shift=half?45.f:-45.f;
                p.push_back(V{-8,5.105f,-2075}+yawed({cosf(a)*radius,0,sinf(a)*radius+shift},.12f));
            }
            close(p);
        }
        std::vector<V> out,back;
        constexpr int n=int(std::size(loopSpots));
        for(int i=0;i<n;i++){
            auto a=loopSpots[std::max(0,i-1)],b=loopSpots[std::min(n-1,i+1)];
            V d=norm(V{b.x-a.x,0,b.z-a.z}),side{-d.z,0,d.x},c{loopSpots[i].x,5.01f,loopSpots[i].z};
            out.push_back(c+side*.7f);back.push_back(c-side*.7f);
        }
        out.insert(out.end(),back.rbegin(),back.rend());close(out);
        return list;
    }();
    return all;
}
// Same spacing, speed and steps as appendRunners in browser/scene.js.
template<class Visible> void live(Mesh& m,float t,V eye,Visible visible){
    static const std::vector<Mesh> steps=[](){
        std::vector<Mesh> all(runnerKinds*runnerSteps);
        for(int i=0;i<int(all.size());i++)runner(all[i],i/runnerSteps,2*PI*(i%runnerSteps)/runnerSteps);
        return all;
    }();
    for(size_t k=0;k<runs().size();k++){
        auto& r=runs()[k];
        float total=r.at.back();int count=k<3?3:std::max(4,int(total/95));
        for(int i=0;i<count;i++){
            int seed=int(13*k)+7*i;
            float travel=t*(2.9f+.13f*(seed%6)),d=fmodf((i+.31f*sinf(seed*2.3f)+1)*total/count+travel,total);
            size_t j=std::upper_bound(r.at.begin()+1,r.at.end()-1,d)-r.at.begin();
            V a=r.p[j-1],b=r.p[j],p=lerp(a,b,(d-r.at[j-1])/std::max(.001f,r.at[j]-r.at[j-1]));
            if(length(p-eye)>760||!visible(p,1.6f))continue;
            int step=int(fmodf(travel*runnerSteps/strideLength+seed*3,float(runnerSteps)));
            m.append(steps[(seed%runnerKinds)*runnerSteps+step],p,atan2f(b.x-a.x,b.z-a.z));
        }
    }
}
} // namespace island
} // namespace scene
