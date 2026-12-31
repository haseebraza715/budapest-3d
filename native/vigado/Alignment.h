#pragma once
#include "Geometry.h"

namespace scene::korzo {
constexpr V zero={350.7f,9.32f,337.9f};
constexpr float angle=.38f;
inline V world(V p){return zero+yawed(p,angle);}
inline V local(V p){return yawed(p-zero,-angle);}
}
