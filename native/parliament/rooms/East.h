#pragma once
#include "Geometry.h"

// Kossuth tér. Native Parliament coordinates, the square lies toward -Z.
// Photo studies by Zairon and Yelkrokoyade.
namespace scene::east {
constexpr C stone=0xdcd5c8,trim=0xeee8dc,shade=0xc6bdaa,deep=0x968b7b,
    brass=0xbb9159,glass=0x1a2126,iron=0x23292c,oak=0x39261c,veneer=0x583924;
inline void ring(Mesh& m,V p,float r,float width,C color,int n=16){
    V q=p+V{r,0,0};
    for(int i=1;i<=n;i++){
        float t=i*2*PI/n;
        V b=p+V{r*cosf(t),r*sinf(t),0};
        m.beam(q,b,width,color,.13f);q=b;
    }
}
inline void relief(Mesh& m,V p,float r){
    m.rod(p+V{0,0,.055f},p,r,16,shade,.08f);
    ring(m,p,r,.078f*r,trim);
    for(int i=0;i<6;i++){
        float t=i*PI/3;
        V u{r*cosf(t),r*sinf(t),0},v{-u.y*.211f,u.x*.211f,0};
        V c=p+u*.415f-V{0,0,.103f};
        V a=p+u*.39f+v,b=p+u*.39f-v,d=p+u*.91f;
        m.tri(p,a,c,stone,.18f);m.tri(a,d,c,trim,.23f);
        m.tri(d,b,c,stone,.2f);m.tri(b,p,c,trim,.24f);
    }
    m.sphere(p-V{0,0,.085f},{r*.16f,r*.16f,.089f},7,4,trim,.21f);
}
inline void pier(Mesh& m,float x){
    for(float dx:{0.f,-.351f,.351f}){
        float z=dx?-67.744f:-67.973f,r=dx?.187f:.358f;
        auto drum=[&](float y,float a,float b,float h,C c){
            m.cyl({x+dx,y,z},r*a,r*b,h,16,c,.178f);
        };
        drum(1.039f,1.44f,1.44f,.45f,stone);
        drum(1.489f,1.443f,1.103f,.212f,trim);
        drum(1.701f,1.128f,1.128f,.143f,shade);
        drum(1.844f,1.22f,1.f,.11f,trim);
        for(int i=0;i<9;i++)drum(1.954f+i*.678f,1,1,.678f,i%3?stone:0xe0d9cc);
        drum(8.056f,1,1.21f,.078f,trim);
        drum(8.134f,1.126f,1.419f,.428f,shade);
        if(!dx)for(int i=0;i<11;i++){
            float t=i*PI/10;V u{cosf(t),0,-sinf(t)};
            V p{x,8.184f,z};
            m.rod(p+u*.39f,p+u*.531f+V{0,.27f,0},.066f,6,trim,.191f);
            m.sphere(p+u*.536f+V{0,.267f,0},{.083f,.097f,.079f},7,4,stone,.19f);
        }
        drum(8.562f,1.426f,1.623f,.101f,trim);
        drum(8.663f,1.573f,1.573f,.092f,stone);
    }
}
inline void doorway(Mesh& m,float x){
    auto box=[&](float u,float y,float d,float w,float h,float l,C c,float g=.024f){
        m.box({x+u,y,-67-d},{w,h,l},c,g);
    };
    // Tall glazed oak leaves inside the shadow of the porte-cochère.
    box(0,5.025f,.502f,4.68f,7.818f,.129f,0x291e1a);
    box(0,1.223f,.641f,4.648f,.233f,.522f,shade,.1f);
    for(int i=0;i<4;i++){
        float u=(i-1.5f)*.97f;
        box(u,3.417f,.586f,.947f,4.171f,.057f,oak);
        box(u,4.133f,.623f,.776f,2.43f,.032f,glass);
        for(float a:{-.355f,0.f,.355f})box(u+a,4.126f,.653f,.052f,2.458f,.051f,veneer);
        for(float h:{3.137f,4.619f,5.267f})box(u,h,.648f,.806f,.049f,.052f,oak);
        for(float h:{1.78f,2.477f}){
            box(u,h,.638f,.766f,.612f,.091f,veneer);
            box(u,h,.689f,.668f,.506f,.049f,0x39251c);
            box(u,h,.712f,.565f,.388f,.069f,oak);
            for(float a:{-1.f,1.f})for(float b:{-1.f,1.f})
                m.beam({x+u+a*.253f,h,-67.753f},{x+u,h+b*.168f,-67.753f},.021f,veneer);
        }
        box(u,6.98f,.589f,.883f,2.818f,.083f,glass);
        for(int j=-2;j<=2;j++)box(u+j*.169f,6.98f,.659f,.023f,2.804f,.038f,iron);
        for(float h:{5.649f,7.882f,8.321f})
            box(u,h,.677f,.934f,.094f,.074f,oak);
        ring(m,{x+u,8.07f,-67.723f},.154f,.018f,brass,12);
    }
    box(0,5.487f,.667f,3.926f,.141f,.139f,veneer);
    for(float s:{-1.f,1.f}){
        for(float h:{2.335f,2.697f})box(s*.102f,h,.729f,.057f,.052f,.152f,brass,.16f);
        m.cyl({x+s*.102f,2.29f,-67.812f},.024f,.024f,.455f,8,brass,.17f);
        // Ornamental wrought-iron folding screens parked against the reveals.
        for(int i=0;i<6;i++){
            float u=s*(1.48f+i*.119f);
            box(u,3.321f,1.107f,.033f,4.244f,.043f,iron);
            m.cyl({x+u,5.443f,-68.107f},.052f,0,.203f,6,iron,.024f);
            if(i%2==0)for(float y:{2.233f,4.867f})
                ring(m,{x+u+s*.057f,y,-68.127f},.104f,.023f,iron,10);
        }
        for(float y:{1.34f,2.094f,2.367f,4.741f,5.023f,5.369f})
            box(s*1.789f,y,1.114f,.721f,.046f,.063f,iron);
        box(s*2.083f,4.95f,.729f,.252f,7.67f,.417f,0x403733);
        box(s*2.207f,4.95f,.76f,.157f,7.65f,.534f,deep,.1f);
        // Radiating lights and nested limestone mouldings.
        auto curve=[&](float t,float r,float d){
            return V{x+s*r*cosf(t),8.741f+(r+.147f)*sinf(t)*(.818f+.182f*(1-cosf(t))),-67-d};
        };
        V o{x,8.741f,-67.628f};
        for(int j=0;j<24;j++){
            float a=j*PI/48,b=(j+1)*PI/48;
            V p=curve(a,2.173f,.628f),q=curve(b,2.173f,.628f);
            if(s>0)m.tri(o,q,p,glass);else m.tri(o,p,q,glass);
            if(j%3==0)m.beam(o,curve(a,2.172f,.697f),.038f,veneer,.052f);
            for(int k=0;k<4;k++){
                float r=2.154f+.158f*k,d=.771f+k*.184f;
                V u=curve(a,r,d),v=curve(b,r,d),w=curve(a,r+.16f,d+.18f),l=curve(b,r+.16f,d+.18f);
                m.quad(u,w,l,v,j%4==0?stone:0xe1d8ca,.14f);
                m.beam(u,v,.094f,k%2?trim:stone,.226f);
                if(k==2)m.sphere((u+v)*.5f-V{0,0,.054f},{.051f,.051f,.05f},6,4,shade,.12f);
            }
            V u=curve(a,2.802f,1.503f),v=curve(b,2.802f,1.503f);
            V U=u,W=v;U.y=13.028f-1.137f*fabsf(u.x-x);W.y=13.028f-1.137f*fabsf(v.x-x);
            m.quad(u,v,W,U,stone,.195f);
            m.quad(U,W,W+V{0,0,1.09f},U+V{0,0,1.09f},shade,.12f);
        }
        V a{x+s*2.791f,9.82f,-68.539f},b{x,13.032f,-68.539f};
        m.beam(a,b,.152f,trim,.22f);
        m.beam(a-V{0,.181f,0},b-V{0,.181f,0},.058f,shade,.14f);
        for(int j=1;j<9;j++){
            V u=lerp(a,b,j/9.f);
            m.cyl(u,.081f,0,.214f,6,stone,.18f);
            m.sphere(u+V{s*.056f,.098f,0},{.071f,.057f,.072f},6,4,trim,.21f);
        }
    }
    // Limestone spandrel behind the carved portal.
    box(0,11.292f,.432f,5.422f,4.345f,.14f,stone,.161f);
    box(0,8.696f,.697f,4.291f,.174f,.172f,oak);
    ring(m,{x,9.137f,-67.707f},.379f,.049f,veneer);
    relief(m,{x,12.14f,-68.563f},.313f);
    m.cyl({x,13.017f,-68.53f},.122f,0,.477f,8,trim,.228f);
}
inline void lion(Mesh& m,float s){
    // Verdigris is deepest between locks. The nose, brow and claws have
    // exposed patches of warmer metal where the casting has worn smooth.
    constexpr C bronze=0x394c46,patina=0x62766a,fur=0x2b3934,low=0x1a2623,worn=0x957546;
    V o{s*9.42f,1.57f,-69.986f};
    auto lump=[&](float x,float y,float z,float w,float h,float d,C c){
        m.sphere(o+V{x,y,z},{w,h,d},14,9,c,.041f);
    };
    lump(0,.543f,.271f,.459f,.506f,.701f,bronze);
    lump(0,.967f,-.103f,.436f,.675f,.481f,bronze);
    lump(0,1.329f,-.184f,.511f,.523f,.519f,fur);
    lump(0,1.672f,-.316f,.491f,.504f,.445f,bronze);
    lump(0,1.724f,-.568f,.301f,.326f,.294f,patina);
    lump(0,1.689f,-.768f,.117f,.175f,.133f,bronze);
    lump(0,1.491f,-.804f,.172f,.101f,.157f,low);
    lump(0,1.438f,-.786f,.158f,.081f,.149f,patina);
    lump(0,1.656f,-.917f,.118f,.062f,.074f,low);
    lump(0,1.689f,-.957f,.086f,.027f,.033f,worn);
    auto lock=[&](V a,V b,V c,float width,C color){
        // Follow a bent centre line with a crescent cross section.
        V direction=norm(c-a),side=norm(cross(direction,{0,0,1})),front=cross(side,direction);
        auto vertex=[&](int j,int k){
            float t=j/4.f;
            float r=width*(.37f+.62f*sinf(t*PI)+.13f*cosf(t*PI));
            if(j==4)r=.005f;
            V pt=a*((1-t)*(1-t))+b*(2*t*(1-t))+c*(t*t);
            float phi=k*PI/3.f+t*.72f;
            return pt+(side*cosf(phi)+front*(.73f*sinf(phi)))*r;
        };
        for(int j=0;j<4;j++)for(int k=0;k<6;k++)
            m.quad(vertex(j,k),vertex(j,k+1),vertex(j+1,k+1),vertex(j+1,k),k==2?bronze:color,.041f);
    };
    for(int i=-4;i<=4;i++){
        float a=i*.103f;
        lock(o+V{a*.61f,1.241f,-.597f},o+V{a,1.162f,-.699f},o+V{a*.79f,.73f+.053f*abs(i),-.477f},.105f,i%2?bronze:fur);
    }
    for(float d:{-1.f,1.f}){
        lump(d*.357f,.471f,.438f,.234f,.44f,.432f,bronze);
        lump(d*.422f,.105f,.176f,.159f,.092f,.306f,patina);
        lump(d*.246f,.858f,-.286f,.162f,.443f,.217f,bronze);
        V a=o+V{d*.256f,.712f,-.333f},b=o+V{d*.298f,.192f,-.536f};
        m.rod(a,b,.128f,10,bronze,.038f);
        lump(d*.298f,.141f,-.551f,.162f,.131f,.207f,bronze);
        for(int i=-1;i<=1;i++)lump(d*.3f+.088f*i,.094f,-.699f,.066f,.074f,.111f,patina);
        lump(d*.332f,1.967f,-.452f,.113f,.156f,.097f,fur);
        lump(d*.325f,1.976f,-.51f,.064f,.094f,.051f,low);
        lump(d*.129f,1.755f,-.812f,.074f,.061f,.049f,low);
        lump(d*.136f,1.751f,-.843f,.038f,.027f,.024f,patina);
        lump(d*.154f,1.817f,-.792f,.132f,.046f,.065f,bronze);
        lump(d*.084f,1.568f,-.848f,.109f,.093f,.119f,patina);
        lump(d*.073f,1.646f,-.975f,.031f,.018f,.021f,low);
        lump(d*.153f,1.77f,-.847f,.042f,.014f,.021f,worn);
        lump(d*.134f,1.752f,-.861f,.017f,.018f,.009f,low);
        lump(d*.136f,1.48f,-.747f,.13f,.143f,.134f,bronze);
        for(int i=-1;i<=1;i++)
            lock(o+V{d*.303f+i*.088f,.119f,-.749f},o+V{d*.303f+i*.088f,.107f,-.823f},
                 o+V{d*.303f+i*.088f,.042f,-.841f},.028f,worn);
        for(int i=0;i<5;i++){
            float f=i*.056f;
            lock(o+V{d*(.164f+f),1.82f,-.635f},o+V{d*(.485f+f*.27f),1.461f,-.774f+f*.39f},
                 o+V{d*(.255f+f*.89f),1.132f+.26f*f,-.621f+f*.31f},.105f,i%2?fur:bronze);
            lock(o+V{d*(.024f+f),1.945f,-.649f},o+V{d*(.134f+f),2.244f,-.48f},
                 o+V{d*(.206f+f),1.867f,-.127f},.094f,i%2?bronze:fur);
        }
        // Layered, tapering locks follow the cheek and shoulder ridge.
        for(int j=0;j<4;j++)for(int i=0;i<7;i++){
            float t=.37f+i*.382f;
            float y=1.973f-j*.216f+.043f*cosf(i*4+j);
            float r=(j?.518f:.434f)+.017f*sinf(i*2+j);
            V p=o+V{d*r*sinf(t),y,-.231f-r*cosf(t)};
            V q=p+V{d*.034f,-.165f,.031f};
            V u=q+V{-d*.071f,-.157f-.071f*sinf(i*3+j),.086f};
            lock(p,q+V{d*.061f,.015f,.017f},u,.104f,(j+i)%3?fur:bronze);
        }
    }
    V p=o+V{0,.48f,.821f};
    for(int i=1;i<=18;i++){
        float t=i*PI/18;
        V q=o+V{s*.641f*sinf(t*.73f),.101f+.379f*expf(-t*3),.095f+.787f*cosf(t)};
        m.rod(p,q,.043f,7,bronze,.03f);p=q;
    }
}
inline void flank(Mesh& m,float s){
    float x=s*9.42f;
    auto slab=[&](float y,float w,float h,float d,C c){
        m.box({x,y,-69.676f},{w,h,d},c,.17f);
    };
    slab(.597f,1.76f,1.194f,4.22f,stone);
    slab(.133f,1.931f,.244f,4.37f,shade);
    slab(1.192f,1.872f,.148f,4.364f,trim);
    slab(1.306f,1.953f,.113f,4.448f,stone);
    m.box({x,1.443f,-69.986f},{1.474f,.16f,2.141f},shade,.117f);
    m.box({x,1.535f,-69.986f},{1.307f,.08f,2.059f},0x374542,.038f);
    lion(m,s);
    float z=-68.19f;
    auto casting=[&](float y,float a,float b,float h,C c=iron,float g=.041f){
        m.cyl({x,y,z},a,b,h,12,c,g);
    };
    casting(1.35f,.359f,.301f,.226f);
    casting(1.576f,.302f,.149f,.73f);
    casting(2.303f,.158f,.084f,2.561f);
    for(float y:{1.599f,2.283f,2.454f,3.75f,4.683f})casting(y,.197f,.177f,.08f);
    casting(4.812f,.123f,.267f,.351f);
    casting(5.164f,.201f,.414f,.543f,0xd6d2bf,1.09f);
    casting(5.707f,.414f,.312f,.293f,0xd6d2bf,1.09f);
    casting(6,.49f,.461f,.081f);
    casting(6.081f,.433f,.215f,.242f);
    casting(6.323f,.218f,.141f,.168f);
    casting(6.49f,.156f,.169f,.043f);
    casting(6.531f,.141f,.051f,.205f);
    casting(6.733f,.062f,0,.257f);
    for(float y:{1.661f,2.347f,4.742f,5.074f})casting(y,.176f,.176f,.032f,brass,.117f);
    for(float y:{5.168f,5.704f,5.975f})casting(y,y<5.2f?.28f:.453f,y<5.2f?.28f:.456f,.055f);
    for(int i=0;i<8;i++){
        V d{cosf(i*PI/4),0,sinf(i*PI/4)},p{x,5.168f,z};
        V b=p+d*.448f+V{0,.921f,0},c=p+d*.252f+V{0,1.276f,0};
        m.beam(b,c,.043f,iron);
        m.cyl(b,.043f,0,.187f,6,iron);
        m.cyl(c,.049f,0,.339f,6,iron);
        m.beam(p+d*.131f-V{0,.472f,0},p+d*.308f-V{0,.07f,0},.038f,iron);
        m.beam(p+d*.23f,p+V{0,.554f,0}+d*.421f,.031f,iron);
        m.beam(p+V{0,.554f,0}+d*.421f,p+V{0,.849f,0}+d*.334f,.031f,iron);
    }
    // Side balconies and the paired projecting national and European flags.
    float u=s*11.2f;
    for(float hand:{-1.f,1.f}){
        V a{u+hand*1.212f,7.972f,-67.332f};
        m.beam(a,a+V{0,1.313f,-.959f},.256f,stone,.153f);
        for(int i=0;i<4;i++)
            m.box(a+V{0,.311f*i,-.191f*i},{.327f+.037f*i,.155f,.368f+.187f*i},i%2?shade:stone,.158f);
    }
    for(float h:{9.37f,10.32f})
        m.box({u,h,-67.844f},{3.31f,.151f,1.372f},trim,.235f);
    for(int i=-6;i<=6;i++)
        m.cyl({u+.23f*i,9.426f,-68.38f},.064f,.069f,.866f,8,stone,.17f);
    V p{u,10.864f,-67.679f},q{u+s*.81f,13.111f,-71.088f};
    m.rod(p,q,.039f,9,iron,.03f);
    m.sphere(q,{.082f,.082f,.082f},8,6,brass,.19f);
    auto flag=[&](float a,float b){
        return q+V{s*3.21f*a,-1.635f*b-.736f*a+.135f*sinf(7*a+b),-.21f*a+.268f*sinf(a*8+b*.72f)};
    };
    for(int j=0;j<9;j++)for(int i=0;i<24;i++){
        V a=flag(i/24.f,j/9.f),b=flag((i+1)/24.f,j/9.f);
        V c=flag((i+1)/24.f,(j+1)/9.f),d=flag(i/24.f,(j+1)/9.f);
        C col=s<0?(j<3?0xb5233c:j<6?0xf8f4e7:0x245e45):0x1a397a;
        m.quad(a,b,c,d,col,.044f);
    }
    if(s>0)for(int i=0;i<12;i++){
        float a=i*PI/6;
        m.sphere(flag(.5f+.147f*cosf(a),.5f+.275f*sinf(a)),{.046f,.046f,.043f},6,4,0xeac851,.12f);
    }
}
// Small robed figures above the shared portal columns.
inline void niche(Mesh& m,float s){
    V o{s*2.8f,10.173f,-68.392f};
    auto profile=[&](float y,float r,float rr,float h,C c){
        m.cyl(o+V{0,y,0},r,rr,h,10,c,.157f);
    };
    m.box(o+V{0,1.073f,.747f},{.351f,3.406f,1.014f},stone,.13f);
    m.box(o+V{0,-.243f,.491f},{.473f,.314f,.906f},stone,.136f);
    m.box(o+V{0,2.367f,.463f},{.555f,.389f,.91f},stone,.151f);
    profile(-.721f,.118f,.284f,.418f,shade);
    profile(-.303f,.284f,.363f,.159f,stone);
    profile(-.144f,.386f,.386f,.133f,trim);
    profile(0,.296f,.177f,1.042f,stone);
    profile(1.042f,.177f,.235f,.353f,stone);
    profile(1.395f,.235f,.098f,.075f,trim);
    profile(1.467f,.097f,.106f,.124f,shade);
    m.sphere(o+V{0,1.652f,-.031f},{.139f,.193f,.152f},10,7,stone,.18f);
    m.sphere(o+V{0,1.644f,-.183f},{.033f,.057f,.035f},6,4,trim,.174f);
    for(int j=0;j<10;j++){
        V d=yawed({0,0,1},j*PI/5);
        m.rod(o+d*.273f+V{0,.045f,0},o+d*.151f+V{0,.924f,.018f},.041f,6,j%2?trim:stone,.18f);
    }
    for(float k:{-1.f,1.f}){
        V a=o+V{k*.203f,1.339f,0},b=o+V{k*.343f,1.033f,-.137f};
        V c=o+V{k*.101f,s==k?1.35f:.977f,-.254f};
        m.rod(a,b,.099f,8,stone,.171f);
        m.rod(b,c,.071f,8,stone,.171f);
        m.sphere(c,{.062f,.089f,.07f},7,4,trim,.173f);
        m.sphere(o+V{k*.059f,1.694f,-.158f},{.033f,.011f,.017f},6,3,deep,.089f);
    }
    profile(2.127f,.309f,.426f,.284f,stone);
    profile(2.414f,.427f,.398f,.132f,trim);
    profile(2.546f,.398f,.18f,.303f,stone);
    for(int i=0;i<9;i++){
        V d=yawed({0,0,.328f},i*2*PI/9);
        m.cyl(o+d+V{0,1.975f,0},.018f,.102f,.297f,6,trim,.189f);
    }
}
inline void build(Mesh& m){
    for(float x:{-5.6f,0.f,5.6f})doorway(m,x);
    for(float s:{-1.f,1.f}){
        for(float x:{2.8f,8.4f})pier(m,s*x);
        flank(m,s);
        niche(m,s);
    }
}
}
