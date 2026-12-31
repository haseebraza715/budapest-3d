#pragma once
#include "Geo.h"
#include "Foliage.h"

namespace scene {
inline void quayLife(Mesh& m){
    // Stationing follows the western track. The grey area between the
    // platform and the parapet carries traffic on Széchenyi rakpart.
    auto along=[](float q){return norm(geo::quayPath(q+1,-1)-geo::quayPath(q-1,-1));};
    auto point=[&](float q,float r,float y){
        V p=geo::quayPath(q,-1),d=along(q);
        return V{p.x-r*d.z,y,p.z+r*d.x};
    };
    auto place=[&](const Mesh& obj,float q,float r,float y,float angle=0.f){
        V d=along(q);
        m.append(obj,point(q,r,y),atan2f(d.x,d.z)+angle);
    };
    constexpr C iron=0x2a3d39,edge=0x486057,rubber=0x252426,metal=0x999990;
    // Finish the garden walk at the stop, leaving breaks at the access road.
    for(int q=-265;q<-177;q++){
        auto strip=[&](float a,float b,float h,float k,C c){
            m.quad(point(q,a,h),point(q+1,a,h),point(q+1,b,k),point(q,b,k),c);
        };
        strip(3.68f,6.f,9.072f,9.072f,0xb6aa97);
        strip(6.f,6.19f,9.072f,9.072f,q%4?0xc8bbaa:0xb5aa9b);
        strip(6.19f,6.19f,9.072f,8.99f,0x877f77);
        strip(6.19f,6.48f,9.012f,9.012f,0x706e68);
    }
    // Worn centre strokes and slotted gulley covers. Stop before the junction.
    for(int q=-478;q<-184;q++){
        float lane=9.92f+.46f*geo::blend((q+287)/40.f)-.4f*geo::blend((q+228)/31.f);
        if((q+480)%7<3){
            m.quad(point(q,lane-.057f,9.018f),point(q+1,lane-.057f,9.018f),
                   point(q+1,lane+.057f,9.018f),point(q,lane+.057f,9.018f),q%5?0xc0bbac:0xb7b3ac);
        }
        if(q%23==0){
            Mesh drain;
            drain.box({0,0,0},{.32f,.028f,.62f},0x41413d);
            for(int j=-5;j<=5;j++)drain.box({0,.017f,.05f*j},{.273f,.009f,.025f},0x77746b);
            place(drain,q,q<-265?6.72f:6.40f,9.011f);
        }
    }
    // Ribbed litter baskets and small cast bollards share the railing paint.
    Mesh bin,post;
    bin.cyl({},.18f,.18f,.095f,16,iron);
    bin.cyl({0,.087f,0},.209f,.241f,.695f,16,0x1d2825);
    for(int i=0;i<20;i++){
        float a=i*PI/10;
        V d{cosf(a),0,sinf(a)};
        bin.beam(d*.21f+V{0,.089f,0},d*.243f+V{0,.778f,0},.042f,i%5?edge:iron);
    }
    for(float y:{.09f,.748f})bin.cyl({0,y,0},y<.2f?.24f:.268f,y<.2f?.24f:.268f,.049f,20,iron);
    bin.cyl({0,.796f,0},.21f,.21f,.004f,20,0x141716);
    for(float s:{-1.f,1.f})bin.box({s*.237f,.887f,0},{.047f,.242f,.068f},iron);
    bin.cyl({0,.978f,0},.282f,.145f,.078f,20,edge);
    post.cyl({},.119f,.092f,.154f,10,iron);
    post.cyl({0,.154f,0},.081f,.057f,.604f,10,iron);
    for(float h:{.145f,.726f})post.cyl({0,h,0},.096f,.09f,.037f,10,edge);
    post.sphere({0,.806f,0},{.077f,.078f,.077f},10,5,iron);
    for(float q:{-453.f,-396.f,-340.f,-303.f,-250.f,-181.f})place(bin,q,4.24f,9.072f);
    for(float q:{-261.f,-258.f,-255.f,-246.f,-243.f,-198.f,-195.f,-192.f,-189.f,-186.f,-183.f,-180.f})
        place(post,q,5.88f,9.072f);

    // A pair of rounded concrete flower bowls near the platform approach.
    uint32_t seed=127842;
    auto rnd=[&](){seed=1664525u*seed+1013904223u;return float(seed>>8)/16777216.f;};
    for(float q:{-189.5f,-185.8f,-253.f,-248.f}){
        Mesh pot;
        pot.cyl({},.36f,.37f,.083f,18,0x80786a);
        pot.cyl({0,.08f,0},.37f,.67f,.39f,18,0xbca990);
        pot.cyl({0,.47f,0},.688f,.686f,.057f,18,0xd5c4a9);
        pot.cyl({0,.526f,0},.61f,.61f,.006f,18,0x4d3829);
        for(int i=0;i<28;i++){
            float a=i*2.4f,r=.104f*sqrtf(i);
            V root{r*cosf(a),.53f,r*sinf(a)};
            float h=.79f-r+.18f*rnd();
            shrub(pot,root,.248f,h,seed,i%3?0:i%2?0xd85657:0xead3a0);
        }
        place(pot,q,4.45f,9.072f);
    }

    // Bikes face local +Z. Each is chained to a steel hoop parallel to
    // the tracks and leaves the river-side walking strip unobstructed.
    auto bike=[&](float q,C paint,bool low){
        Mesh b;
        V rear{0,.345f,-.52f},front{0,.345f,.55f},crank{0,.3f,-.065f};
        V seat{0,.78f,-.215f},head{0,.77f,.363f};
        for(V hub:{rear,front}){
            auto rim=[&](float a,float r,float x){return hub+V{x,r*sinf(a),r*cosf(a)};};
            for(int i=0;i<24;i++){
                float a=i*PI/12,c=(i+1)*PI/12;
                b.quad(rim(a,.345f,-.02f),rim(a,.345f,.02f),rim(c,.345f,.02f),rim(c,.345f,-.02f),rubber);
                for(float x:{-.02f,.02f}){
                    b.quad(rim(a,.345f,x),rim(c,.345f,x),rim(c,.311f,x),rim(a,.311f,x),rubber);
                    b.quad(rim(a,.311f,x),rim(c,.311f,x),rim(c,.297f,x),rim(a,.297f,x),metal);
                }
                b.tri(hub+V{i%2?.026f:-.026f,0,0},rim(a,.308f,0),rim(a+.021f,.308f,0),0x858881);
            }
            b.rod(hub-V{.066f,0,0},hub+V{.066f,0,0},.028f,8,metal);
        }
        b.rod(crank,seat,.026f,8,paint);
        b.rod(crank,head-V{0,.111f,0},.024f,8,paint);
        b.rod(low?lerp(crank,seat,.38f):seat,head,.022f,8,paint);
        b.rod(head-V{0,.122f,0},head+V{0,.263f,0},.024f,8,metal);
        b.rod(seat,seat+V{0,.142f,-.039f},.022f,8,metal);
        b.sphere(seat+V{0,.15f,-.018f},{.097f,.043f,.143f},10,5,0x492f24);
        for(float s:{-1.f,1.f}){
            V side{.057f*s,0,0};
            b.beam(rear+side,seat,.022f,paint);
            b.beam(rear+side,crank,.023f,paint);
            b.beam(front+side,head-V{0,.11f,0},.031f,paint);
            V grip=head+V{.286f*s,.281f,-.116f};
            b.rod(head+V{0,.244f,0},grip,.017f,6,metal);
            b.rod(grip,grip-V{.118f*s,0,-.028f},.024f,6,rubber);
            V pedal=crank+V{.074f*s,.14f*s,.079f*s};
            b.beam(crank,pedal,.024f,metal);
            b.box(pedal+side,{.121f,.03f,.073f},rubber);
            b.rod({-.164f,0,.393f*s},{-.164f,.724f,.393f*s},.028f,8,edge);
            b.rod({-.164f,.724f,.393f*s},{-.164f,.804f,.315f*s},.028f,8,edge);
        }
        b.rod({-.164f,.804f,-.315f},{-.164f,.804f,.315f},.028f,8,edge);
        for(int i=0;i<12;i++){
            auto link=[](int j){float a=j*PI/6;return V{-.076f+.155f*cosf(a),.736f+.119f*sinf(a),-.207f};};
            b.beam(link(i),link(i+1),.023f,0x262728);
        }
        place(b,q,4.23f,9.072f,low?PI:0.f);
    };
    bike(-197.7f,0x2c827f,true);
    bike(-194.9f,0x993f2a,false);
    bike(-321.625f,0xb67733,true);
    bike(-377.875f,0x284557,false);
    bike(-433.7f,0x6a8863,true);
}
}
