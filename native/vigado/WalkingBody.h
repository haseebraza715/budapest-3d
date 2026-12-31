#pragma once
#include "Geometry.h"

namespace scene::walkingbody {
constexpr V up{0,1,0},forward{0,0,-1};
struct Last {float z,w,h,offset;};
// Sections from heel cup to toe bumper, measured relative to the ankle.
// A broader medial toe and a pinched arch distinguish the left and right shoes.
constexpr Last last[]={
    {-.075f,.016f,.089f,0},{-.067f,.038f,.116f,0},{-.045f,.049f,.121f,0},
    {-.009f,.052f,.12f,0},{.032f,.050f,.126f,.003f},{.061f,.051f,.121f,.004f},
    {.088f,.054f,.108f,.004f},{.119f,.059f,.093f,.002f},{.142f,.061f,.081f,0},
    {.167f,.060f,.075f,-.003f},{.189f,.053f,.070f,-.007f},{.207f,.038f,.061f,-.010f},
    {.218f,.017f,.048f,-.012f}};
inline V sneaker(Mesh& m,V ground,float side,float pitch,float turn){
    V x=yawed({1,0,0},turn),dir=yawed(forward,turn);
    V f=dir*cosf(pitch)+up*sinf(pitch),y=up*cosf(pitch)-dir*sinf(pitch);
    auto pt=[&](float u,float h,float v){return ground+x*u+y*h+f*v;};
    auto upper=[&](Last a,float t){
        float h=.034f+(a.h-.034f)*sqrtf(std::max(0.f,1-t*t));
        return pt(side*a.offset+t*(a.w-.004f),h,a.z);
    };
    constexpr C suede=0xbb8d60,cream=0xe8dec9,worn=0xcebb9d;
    constexpr float arcs[]={-1,-.91f,-.68f,-.35f,0,.35f,.68f,.91f,1};
    constexpr int count=sizeof(last)/sizeof(Last);
    for(int i=1;i<count;i++){
        Last a=last[i-1],b=last[i];
        for(int j=0;j<8;j++){
            float l=arcs[j],r=arcs[j+1];
            bool cap=i>=12||((i==10||i==11)&&(j<2||j>=6));
            bool eyestay=i>=5&&i<=8&&(j==2||j==5);
            C c=(i<=2||j==0||j==7||cap||eyestay)?suede:
                i<=4&&j>1&&j<6?0x59483a:i<=8&&i>4&&j>=3&&j<=4?0xd6c5a8:cream;
            m.quad(upper(a,l),upper(a,r),upper(b,r),upper(b,l),c);
        }
        for(int s:{-1,1}){
            auto rim=[&](Last section,int layer){
                constexpr float width[]={-.002f,.001f,.001f,.0008f,-.004f};
                constexpr float height[]={0,.007f,.012f,.029f,.034f};
                float lift=std::max(0.f,section.z-.165f)*.23f;
                return pt(side*section.offset+s*(section.w+width[layer]),
                          height[layer]+lift*(1-height[layer]/.034f),section.z);
            };
            constexpr C bands[]={0x604432,0xab8863,0xe9e1d2,0xcdbfa8};
            for(int j=0;j<4;j++){
                C col=(i==11||i==3)&&j==2?worn:bands[j];
                V l=rim(a,j),r=rim(b,j),u=rim(a,j+1),v=rim(b,j+1);
                if(s>0)m.quad(l,r,v,u,col);else m.quad(r,l,u,v,col);
            }
            if(i>=3&&i<=11){
                float t=(i<9?.68f:.91f)*s;
                m.quad(upper(a,t)+y*.001f,upper(b,t)+y*.001f,
                       upper(b,t-.032f*s)+y*.001f,upper(a,t-.032f*s)+y*.001f,0x957350);
            }
        }
    }
    for(int index:{0,count-1}){
        Last a=last[index];
        V center=pt(side*a.offset,index==0?.001f:.012f,a.z);
        for(int j=0;j<8;j++)m.tri(center,upper(a,arcs[j]),upper(a,arcs[j+1]),suede);
        for(int s:{-1,1})m.tri(center,center+x*(s*a.w),upper(a,s),worn);
    }
    // Waxed cotton laces follow the height of the padded tongue.
    auto lace=[&](V a,V b,float w,C c){
        V d=norm(cross(y,b-a))*w;
        m.quad(a-d,b-d,b+d,a+d,c);
    };
    auto eyelet=[&](int row,int s){
        float z=.051f+row*.0175f;
        return pt(.003f+s*(.023f+.0007f*row),.122f-.0087f*row,z);
    };
    for(int row=0;row<=5;row++)for(int s:{-1,1}){
        V hole=eyelet(row,s);
        m.quad(hole-x*.0045f,hole-f*.005f,hole+x*.0045f,hole+f*.005f,0x816343);
        if(row<5){
            V end=eyelet(row+1,-s),mid=lerp(hole,end,.5f)+y*(.008f+.0016f*s);
            lace(hole+y*.001f,mid,.0028f,0xfff3d9);
            lace(mid,end+y*.001f,.0028f,cream);
        }
    }
    for(int s:{-1,1}){
        V knot=pt(.003f,.138f,.055f),mid=pt(.033f*s,.134f,.065f),tip=pt(.042f*s,.126f,.052f);
        lace(knot,mid,.0026f,cream);lace(mid,tip,.0026f,worn);lace(tip,knot,.0026f,cream);
        lace(knot,pt(.026f*s,.121f,.094f),.0021f,cream);
    }
    for(int j=-2;j<=2;j++)for(int i=0;i<2;i++){
        V p=lerp(upper(last[8],j*.212f),upper(last[9],j*.212f),.38f+.40f*i)+y*.0007f;
        m.quad(p-x*.0018f,p-f*.0019f,p+x*.0018f,p+f*.0019f,0x9f896c);
    }
    return pt(0,.095f,0);
}

inline void denim(Mesh& m,V ankle,V knee,V hip,float side){
    // Variable section radii, off-axis folds and felled seams on both legs.
    struct Section {float t,w,d,tilt;C color;};
    constexpr C jean=0x395471,faded=0x4b6884,crease=0x2b435f;
    constexpr Section shape[]={
        {.012f,.059f,.061f,.005f,crease},{.056f,.061f,.064f,.004f,0x425f7c},
        {.078f,.060f,.064f,.004f,0x6b8092},{.086f,.057f,.06f,.004f,0x233c56},
        {.136f,.064f,.07f,-.011f,jean},{.185f,.055f,.061f,.002f,crease},
        {.216f,.059f,.064f,.009f,faded},{.301f,.054f,.06f,.004f,jean},
        {.57f,.066f,.072f,0,jean},{.76f,.069f,.074f,.006f,jean},
        {.85f,.066f,.074f,-.014f,0x334e6b},{.904f,.073f,.078f,-.013f,jean},
        {.94f,.067f,.075f,-.008f,crease},{1,.071f,.079f,.004f,faded},
        {1.07f,.074f,.082f,.009f,0x486785},{1.16f,.073f,.081f,.004f,jean},
        {1.43f,.083f,.093f,0,0x405f7c},{1.76f,.089f,.104f,0,jean},
        {1.93f,.091f,.107f,0,0x304b67},{2,.092f,.106f,0,crease}};
    V prev[10]{},next[10]{};
    for(auto r:shape){
        V center=r.t<=1?lerp(ankle,knee,r.t):lerp(knee,hip,r.t-1);
        V dir=norm(lerp(norm(knee-ankle),norm(hip-knee),std::clamp((r.t-.71f)*1.8f,0.f,1.f)));
        float waist=std::clamp((r.t-1.58f)/.42f,0.f,1.f);
        center.z+=waist*waist*.099f;
        dir=norm(lerp(dir,V{0,.18f,1},waist));
        V back=norm(cross({1,0,0},dir)),right=cross(dir,back);
        for(int i=0;i<10;i++){
            float a=i*(2*PI/10);
            next[i]=center+right*(r.w*sinf(a))+back*(r.d*cosf(a))+dir*(r.tilt*sinf(a)*side);
            if(next[i].y>.922f)next[i].y=.922f+.028f*tanhf((next[i].y-.922f)/.028f);
        }
        if(r.t>.012f){
            for(int i=0;i<10;i++){
                int j=(i+1)%10;
                C c=i==0||i==9?0x304860:r.color;
                m.quad(prev[i],prev[j],next[j],next[i],c);
            }
            int u=side>0?3:7;
            V offset=right*(side*.0015f);
            m.quad(prev[u]+offset,next[u]+offset,next[u]+offset+back*.003f,prev[u]+offset+back*.003f,0x8e846e);
        }
        for(int i=0;i<10;i++)prev[i]=next[i];
    }
    for(int i=0;i<10;i++)m.tri(hip+V{0,-.022f,.10f},prev[i],prev[(i+1)%10],0x25394b);
}
inline void stance(Mesh& m,float phase,float motion){
    // A curved jacket overlaps both thighs. The body leans back from the
    // camera so its front stays just below the straight-ahead field of view.
    struct Band {float h,w,r,z;C cloth;};
    const float shift=.016f*motion*sinf(phase),bob=.016f*motion*cosf(2*phase);
    const Band bands[]={{.814f,.174f,.118f,.17f,0x273446},{.884f,.192f,.129f,.154f,0x344759},
       {.925f,.208f,.147f,.155f,0x242626},{.944f,.213f,.153f,.154f,0x444545},
       {.964f,.217f,.147f,.154f,0x514d45},{1.014f,.213f,.147f,.151f,0x454844},
       {1.038f,.216f,.149f,.155f,0x57564e},{1.177f,.208f,.139f,.173f,0x55534b},
       {1.356f,.233f,.143f,.206f,0x5a584f},{1.452f,.216f,.129f,.225f,0x48473e},
       {1.48f,.173f,.092f,.238f,0x423f3b},{1.505f,.112f,.073f,.249f,0x302f2c}};
    auto contour=[&](int j,int k){
       auto [h,w,r,z,c]=bands[j];float a=k*PI/16;
       float creases=j>2?.004f*sinf(a*9+j*.65f):0;
       return V{shift+(w+creases)*sinf(a),h-bob,(z-.024f*motion)-(r+creases)*cosf(a)};
    };
    for(int j=1;j<12;++j){
       for(int k=0;k<32;++k)m.quad(contour(j-1,k),contour(j-1,k+1),contour(j,k+1),contour(j,k),bands[j].cloth);
       if(j>2){
          V off{0,0,-.005f};V a=contour(j-1,0)+off,b=contour(j,0)+off;
          m.beam(a,b,.012f,0x282c2b);
          m.beam(a+off,b+off,.004f,0xb69766);
          for(int s:{-1,1})m.beam(contour(j-1,5*s)+off,contour(j,5*s)+off,.003f,0x343831);
       }
    }
    for(int s:{-1,1}){
       V a=contour(4,6*s)+V{0,0,-.005f},b=contour(7,4*s)+V{0,0,-.008f};
       m.beam(a,b,.017f,0x383733);
       m.beam(a+V{0,0,-.007f},b+V{0,0,-.007f},.003f,0x9c886b);
    }
    // Close the collar and the lining. Both remain solid if the near
    // plane passes through the coat during a step on a tall phone screen.
    for(int j:{7,11})for(int k=0;k<32;++k)
       m.tri({shift,bands[j].h-bob,bands[j].z-.024f*motion},contour(j,k),contour(j,k+1),j==7?0x41423d:0x35322d);
    m.box(contour(6,0)+V{0,0,-.012f},{.016f,.038f,.006f},0xbea57b);
    for(float s:{-1.f,1.f}){
        float u=phase/(2*PI)+(s>0?.5f:0.f);u-=floorf(u);
        float swing=std::max(0.f,(u-.56f)/.44f);
        float travel=u<.56f?1-2*u/.56f:-cosf(PI*swing);
        float pitch=motion*sinf(PI*swing)*(-.15f+.26f*swing);
        float rise=motion*.118f*sinf(PI*swing);
        V foot{s*(.132f-.05f*motion),.002f+rise,
               (-.079f+s*.012f)*(1-motion)-motion*.308f*travel};
        V ankle=sneaker(m,foot,s,pitch,-s*(.147f-.075f*motion));
        V hip{s*.095f+.018f*motion*sinf(phase),.934f-.019f*motion*cosf(phase*2),.162f-.063f*motion};
        V axis=norm(ankle-hip);
        V bend=norm(forward-axis*dot(axis,forward)+V{.081f*s,0,0});
        float excess=std::max(.001f,.438f*.438f-dot(ankle-hip,ankle-hip)*.25f);
        V knee=lerp(hip,ankle,.51f)+bend*(.021f*(1-motion)+sqrtf(excess)*motion);
        denim(m,ankle,knee,hip,s);
    }
}
}
