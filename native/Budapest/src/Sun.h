#pragma once
#include "Geometry.h"
namespace scene {
// A late-summer daylight arc at Budapest's latitude in local scene time.
// +X is east, +Z south. The same direction drives sky, water and surfaces.
inline V sunDirection(float hour){
    constexpr float phi=47.50f*PI/180.f,dec=.024f;
    float t=(hour-12.96f)*PI/12.f;
    return norm({-sinf(t)*cosf(dec),
                 sinf(phi)*sinf(dec)+cosf(phi)*cosf(t)*cosf(dec),
                 sinf(phi)*cosf(t)*cosf(dec)-cosf(phi)*sinf(dec)});
}
inline float sunRamp(float lo,float hi,float v){
    float t=std::clamp((v-lo)/(hi-lo),0.f,1.f);
    return t*t*(3-2*t);
}
struct Daylight {
    V sun,shadow;
    float day,twilight,lights,key;
    explicit Daylight(float hour){
        sun=sunDirection(hour);
        day=sunRamp(-.135f,.22f,sun.y);
        twilight=sunRamp(-.26f,-.045f,sun.y)*(1-sunRamp(.015f,.26f,sun.y));
        lights=1-sunRamp(-.08f,.055f,sun.y);
        // The wide shadow is cached while the sun moves within one increment.
        key=sun.y<-.049f ? -1.f : hour*12.f;
        shadow=sunDirection(key<0?17.9f:key/12.f);
        shadow.y=std::max(.115f,shadow.y);
        shadow=norm(shadow);
    }
};
}
