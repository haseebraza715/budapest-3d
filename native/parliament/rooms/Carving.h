#pragma once
#include "Geometry.h"

namespace scene::carving {
// Fingers curl round a staff, or relax below the palm of a free hand.
inline void hand(Mesh& m,V p,float side,float size,C stone,bool grip){
    auto at=[&](float x,float y,float z){return p+V{x*side,y,z}*size;};
    m.sphere(p,V{.027f,.033f,.021f}*size,9,5,stone);
    for(int j=0;j<4;j++){
        float u=(j-1.5f)*.012f,l=j==0?.029f:j==2?.042f:.036f;
        V a=grip?at(.018f,u,.01f):at(u,-.019f,.006f);
        V b=grip?at(-.003f,u,.026f):at(1.1f*u,-.019f-l*.53f,.014f);
        V c=grip?at(-l*.56f,u,.009f):at(u,-.019f-l,.002f);
        m.rod(a,b,.0066f*size,5,stone);
        m.rod(b,c,.0057f*size,5,stone);
    }
    m.rod(at(-.018f,.012f,.006f),grip?at(.008f,.018f,.025f):at(-.034f,-.014f,.016f),.009f*size,6,stone);
}
}
