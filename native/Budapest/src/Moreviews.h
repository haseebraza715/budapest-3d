#pragma once
#include "Flight.h"
namespace scene {
// Fixed inspection cameras can be repeated in both builds at the same time and pose.
constexpr int studyCount=44;
inline Flight study(int index){
    using namespace geo;
    Flight s;s.select(0);s.custom=true;s.time=2;
    auto local=[&](int view,auto place,V eye,V target,float lens,float h){
        s.current=view;s.setHour(h);s.manual={place(eye),place(target),lens};
    };
    auto zoom=[&](int view,float t,float start,float fov,float h){
        auto c=shot(view,.333f,t);s.current=view;s.setHour(h);s.time=t;
        s.manual={lerp(c.eye,c.aim,start),c.aim,fov};
    };
    auto world=[&](int view,V eye,V target,float lens,float h){
        s.current=view;s.setHour(h);s.manual={eye,target,lens};
    };
    switch(index){
        case 0:local(4,walk,{194.74f,6.17f,83.1f},{191.59f,5.86f,82.68f},37,10.3f);break;
        case 1:local(20,a38,{-167.7f,10.97f,2844.23f},{-168,10.6f,2847.7f},49,21);break;
        case 2:local(19,ruin,{1100.5f,10.81f,407},{1104,10.29f,404},43,21);break;
        case 3:local(15,cable,{-220,36,64},{-260,37,51},33,9.8f);break;
        case 4:zoom(4,17,-.25f,33,16.8f);break;
        case 5:zoom(4,17,-.25f,33,20.3f);break;
        case 6:local(14,market,{372,17,1796},{391,23,1857},47,16.2f);break;
        case 7:local(10,bme,{-166,20,2164},{-274,28,2150},32,9.2f);break;
        case 8:zoom(12,46,.29f,27,15.12f);break;
        case 9:zoom(5,39,.36f,25,17.2f);break;
        case 10:zoom(2,4,.26f,26,16.7f);break;
        case 11:zoom(1,0,.54f,26,17.3f);break;
        case 12:local(1,parl,{158,19,-888},{225,25,-909},25,16.4f);break;
        case 13:local(1,parl,{132,45,-832},{251,73,-840},22,17.35f);break;
        case 14:local(2,chain,{-123,25,2.9f},{-102,26,0},22,16.85f);break;
        case 15:local(11,elte,{-193,24,2977},{-350,28,2995},26,9.3f);break;
        case 16:local(17,bastion,{-194,107,-365},{-400,103,-409},19,9.22f);break;
        case 17:local(1,parl,{158,19,-888},{225,25,-909},25,19.88f);break;
        case 18:zoom(3,11,.27f,22,9.1f);break;
        case 19:{
            float t=14.46f;
            auto car=[&](V p){return streetcar(0,t)+yawed(p,tramAngle(0,t));};
            s.current=4;s.time=t;s.setHour(16.7f);
            s.manual={car({-4.25,2.68f,20.23f}),car({0,2.67f,13.25f}),23};break;
        }
        case 20:local(4,walk,{193.98f,6.21f,82.06f},{191.51f,6.09f,82.62f},28,16.65f);break; // Banks of the Danube
        case 21:local(20,a38,{-167.66f,10.91f,2845.11f},{-168.02f,10.83f,2847.64f},31,21);break; // A38 at night
        case 22:local(15,cable,{-235,36,66},{-264,38,68},32,9.32f);break; // Castle Hill canopy
        case 23:local(10,bme,{-213,21,2122},{-270,24,2134},20,9.3f);break; // Műegyetem windows
        case 24:local(11,elte,{-268,29,3010},{-350,31,2997},58,10.2f);break; // North Building · ELTE
        case 25:local(16,hotel,{-166,33,1877},{-270,27,1825},32,9.23f);break; // Gellért Baths
        case 26:world(22,{861,79,1280},{365,78,1337},29,9.26f);break; // Gellért Hill from Pest
        case 27:local(22,gell,{-303,221,1448},{-479,128,1250},33,9.4f);break; // Citadella
        case 28:world(8,{316,34,1015},{150,52,1043},27,9.36f);break; // Gellért waterfall
        case 29:zoom(25,2,.14f,31,17.16f);break; // St Stephen’s Basilica
        case 30:zoom(9,3,.21f,28,9.17f);break; // Liberty Bridge
        case 31:zoom(23,6,-.22f,36,15.8f);break; // Margaret Bridge
        case 32:zoom(26,6,.18f,27,16.35f);break; // Corvinus University
        case 33:world(16,{818,95,1656},{716,9,1591},46,9.8f);break; // Szent Gellért tér
        case 34:world(4,{0,0,0},{0,0,0},45,15.7f);s.manual.eye={edge(1,162,5.2f),7.82f,162};s.manual.aim={edge(1,115,11),5,115};break; // Jane Haining rakpart
        case 35:world(14,{965,57,1328},{1084,10,1291},43,15.5f);break; // Fővám tér
        case 36:world(2,{edge(-1,-535,5.1f),7.4f,-535},{edge(-1,-474,10.3f),6,-474},47,10.27f);break; // Lower Buda quay
        case 37:zoom(8,2,0,38,18.32f);break; // Gellért · panorama
        case 38:world(4,{929,83,345},{983,9,174},42,15.8f);break; // Pest streets
        case 39:world(4,{edge(1,-815,3.1f),6.77f,-815},{edge(1,-870,12),5.8f,-870},40,19.82f);break; // Pest at dusk
        case 40:local(22,gell,{-305,154,1389},{-395,148,1322},19,9.64f);break; // Liberty Statue
        case 41:world(3,{97,35,491},{-70,25,453},30,9.4f);break; // Várkert Bazár
        case 42:world(8,{742,46,1084},{422,30,896},32,15.75f);break; // Elisabeth Bridge
        case 43:world(0,{933,237,1746},{318,40,539},39,17.61f);break; // Budapest · riverside
    }
    return s;
}
}
