#pragma once
#include "Carving.h"
#include "Geometry.h"

// Kupolacsarnok. Each bay looks into the centre (+z) before radial placement.
namespace scene::dome {
constexpr V Y{0,1,0},Z{0,0,1},X{1,0,0};
constexpr C brass=0xd5a04b,gilt=0xf3cc72,bronze=0x955f27,red=0x955b47,
  dark=0x502b21,stone=0xaa9072,shadow=0x3a211e,green=0x265044,ivory=0xe7d3a2;
constexpr float G=.25f,M=.75f,step=PI/8;
inline V vec(float a){return yawed(-Z,a);}
inline void panel(Mesh& m,float x,float y,float z,float w,float h,C c,float g=0){
 V a{x-w*.5f,y-h*.5f,z};
 m.quad(a,a+X*w,a+X*w+Y*h,a+Y*h,c,g);
}
inline void strip(Mesh& m,V a,V b,float w,C c,float g=G){
 V n=norm(cross(Z,b-a))*w*.5f;
 m.quad(a-n,b-n,b+n,a+n,c,g);
}
inline void jewel(Mesh& m,V p,float r,C c,float g=G){
 m.quad(p-X*r,p-Y*r,p+X*r,p+Y*r,c,g);
}
// A two-centred arch with a deep reveal and stepped archivolt.
inline void arch(Mesh& m,V p,float w,float h,float depth,float size,C fill,C wall,float top){
 for(int s:{-1,1}){
   auto point=[&](float t){return p+X*(s*w*(1.23f*cosf(t*1.3827f)-.23f))+Y*(1.018f*h*sinf(t*1.3827f));};
   int count=w>1?12:7;
   for(int j=0;j<count;++j){
     V a=point(float(j)/count),b=point(float(j+1)/count);
     if(fill)m.quad(a-Z*depth,b-Z*depth,{b.x,p.y,p.z-depth},{a.x,p.y,p.z-depth},fill);
     if(top>0)m.quad(a,b,{b.x,top,p.z},{a.x,top,p.z},wall,M);
     m.quad(a-Z*depth,a,b,b-Z*depth,j%2?0x71462d:0x805132,M);
     V d=Z*.012f;
     strip(m,a+d,b+d,size,bronze);
     strip(m,a+d*2,b+d*2,size*.72f,brass);
     strip(m,a+d*3,b+d*3,size*.25f,gilt);
   }
 }
}
inline void lancet(Mesh& m,float z,float y,float h,float width,int id){
 constexpr C hues[]={0x487cba,0x4d978c,0x9869ab,0x538cc1,0x8070ad};
 C color=hues[id%5];
 float w=width*.47f,head=y+h;
 for(int s:{-1,1}){
    float x=s*width*.52f;
    panel(m,x,y+h/2,z,w*2,h,color,1.5);
    for(int j=0;j<10;++j){
        float a=PI*j/10,b=PI*(j+1)/10;
        V o{x,head,z},p=o+V{w*cosf(a),w*sinf(a),0},q=o+V{w*cosf(b),w*sinf(b),0};
        m.tri(o,p,q,color,1.5);strip(m,p+Z*.024f,q+Z*.024f,.062,brass);
    }
    for(int k=-3;k<=3;++k){
        float u=x+k*w/3;
        if(abs(k)==3)panel(m,u,y+h/2,z+.01f,.094,h,color,1.5);
        panel(m,u,y+h/2,z+.025f,.018,h,shadow);
        panel(m,u,y+.24f,z+.013f,.079,.48,color,1.5);
    }
    for(int j=0;j<=10;++j){
        float t=y+h*j/10;
        panel(m,x,t,z+.032f,2*w,j%2?.018:.053,shadow);
        for(int k:{-1,1})jewel(m,{x+k*(w-.055f),t,z+.049f},.051,gilt);
    }
    for(int k:{-1,1})m.box({x+k*w,y+h/2,z+.047f},{.059,h,.116},dark,.5);
 }
 V o{0,head+w+.117f,z};
 for(int j=0;j<20;++j){
    V a=o+V{cosf(j*PI/10),sinf(j*PI/10),0}*(w*.65f);
    V b=o+V{cosf((j+1)*PI/10),sinf((j+1)*PI/10),0}*(w*.65f);
    m.tri(o,a,b,j%2?color:0xf8eacb,1.5);
    strip(m,a+Z*.02f,b+Z*.02f,.057,brass);
 }
}
// Polychrome carvings. The gathered tunics fall over the shoes while the
// mantle sweeps back from the brooch. Vary the turn of the head and wrists.
inline void monarch(Mesh& m,int id){
 constexpr C robes[]={0xb29d85,0x8c9184,0xab917b,0x979597,0xb5a28c};
 constexpr C mantles[]={0x897968,0x866d60,0x737b73,0x826c69};
 C robe=robes[id%5],cloak=mantles[id%4],skin=id%2?0xd5c4ab:0xcabb9f,
    hair=id%3?0x726456:0x92826e;
 V p{0,5.26f,0};
 auto point=[&](float x,float y,float z){return p+V{x,y,z};};
 auto form=[&](V a,V b,float r,float end,C c,int n=10){
    V d=norm(b-a),x=norm(cross(d,Z));
    m.tube(a,b,r,end,n,c,0,x,cross(x,d));
 };
 m.cyl(p-Y*.24f,.18f,.363f,.164f,12,bronze,G);
 m.cyl(p-Y*.076f,.367f,.362f,.043f,12,brass,G);
 m.cyl(p-Y*.033f,.362f,.34f,.033f,12,0xd5b27b,0);
 for(float k:{-1.f,1.f})
    m.sphere(point(k*.112f,.061f,.126f),{.092f,.067f,.153f},8,4,0x402820,0);
 float hand=id%2?1.f:-1.f;
 auto fall=[&](float u,float v){
    float a=u+hand*.092f*sinf(v*PI);
    float r=.193f+.082f*(1-v)+(.024f-.016f*v)*cosf(10*a+v*2+.35f*id);
    float h=.096f+.824f*v+(1-v)*(.024f*cosf(4*a)+.008f*sinf(a*9));
    return point(r*sinf(a)+.024f*hand*v,h,r*.857f*cosf(a)+.022f*sinf(PI*v));
 };
 for(int j=0;j<40;j++){
    float a=j*PI/20,b=(j+1)*PI/20;
    for(int l=0;l<6;l++){
       float t=l/6.f,v=(l+1)/6.f;
       m.quad(fall(a,t),fall(b,t),fall(b,v),fall(a,v),robe,0);
    }
    for(float y:{.015f,.086f}){
       V d=yawed(Z,a)*.004f;
       m.quad(fall(a,y)+d,fall(b,y)+d,fall(b,y+.019f)+d,fall(a,y+.019f)+d,brass,G);
    }
 }
 for(int i=-2;i<=2;i++){
    for(int j=0;j<6;j++){
       float a=.275f*i+.061f*(j%2),b=.166f+j*.138f;
       V d=yawed(Z,a)*.008f;
       m.quad(fall(a-.074f,b)+d,fall(a,b-.021f)+d,fall(a+.074f,b)+d,fall(a,b+.021f)+d,
              id%3?bronze:gilt,G);
    }
 }
 V hip=point(.024f*hand,.901f,.011f);
 form(hip,point(0,1.253f,0),.173f,.224f,robe,14);
 m.sphere(point(0,1.258f,0),{.274f,.129f,.19f},12,6,cloak,0);
 m.cyl(hip,.193f,.191f,.049f,16,bronze,G);
 m.box(hip+Z*.191f+Y*.025f,{.081f,.062f,.024f},brass,G);
 jewel(m,hip+Z*.204f+Y*.025f,.027f,0x772c24,1.25f);
 auto cape=[&](float u,float v){
    float a=.77f+u*(2*PI-1.54f);
    float b=a+hand*.203f*sinf(PI*v)+.092f*sinf(a*3)*v;
    float r=.299f+.028f*sinf(12*a+v*3)+.038f*powf(v,7);
    return point(sinf(b)*r,.13f+v*1.193f+.038f*cosf(a*4)*(1-v),cosf(b)*r*.851f-.021f);
 };
 for(int i=0;i<32;++i){
    float a=i/32.f,b=(i+1)/32.f;
    for(int j=0;j<7;j++){
       float v=j/7.f,w=(j+1)/7.f;
       m.quad(cape(a,v),cape(b,v),cape(b,w),cape(a,w),cloak,0);
       if(!i||i==31){
          float t=i?1:0;
          m.rod(cape(t,v),cape(t,w),.009f,5,brass,G);
       }
    }
 }
 // Collar and chain of office droop from the shoulders across the mantle.
 for(int j=-6;j<=6;j++){
    float u=j/6.f;
    V d=point(.205f*u,1.106f+.203f*u*u,.232f-.095f*u*u);
    m.sphere(d,{.017f,.022f,.015f},5,3,j%2?bronze:brass,G);
    if(!j){
       m.sphere(d-Y*.033f,{.042f,.055f,.024f},8,4,brass,G);
       m.sphere(d-Y*.033f+Z*.017f,{.023f,.031f,.014f},6,4,0x23473f,1.25f);
    }
 }
 m.cyl(point(0,1.284f,.029f),.091f,.081f,.152f,9,skin,0);
 float angle=.219f*sinf(id*4.1f);
 auto face=[&](float x,float h,float z){return point(0,1.478f,.064f)+yawed({x,h,z},angle);};
 // Sculpt the jaw, cheek, brow and temples from a series of oval sections.
 constexpr V rings[]={{.057f,-.127f,.081f},{.083f,-.079f,.102f},{.108f,-.023f,.115f},
                      {.105f,.014f,.108f},{.113f,.036f,.117f},{.108f,.092f,.11f},{.072f,.143f,.08f}};
 auto head=[&](int i,int j){
    V r=rings[j];float a=i*PI/10;
    return face(sinf(a)*r.x,r.y,cosf(a)*r.z);
 };
 for(int j=0;j<6;j++)for(int i=0;i<20;i++)
    m.quad(head(i,j),head(i+1,j),head(i+1,j+1),head(i,j+1),skin,0);
 V nose=face(0,-.026f,.161f);
 for(int s:{-1,1}){
    V brow=face(.021f*s,.031f,.116f),cheek=face(s*.023f,-.033f,.114f);
    m.tri(nose,brow,cheek,skin,0);
    m.tri(nose,brow,face(0,.031f,.12f),skin,0);
    m.sphere(face(s*.044f,.005f,.102f),{.024f,.009f,.009f},6,3,shadow,0);
    m.sphere(face(s*.042f,.004f,.108f),{.009f,.007f,.006f},5,3,0x8a6747,0);
    m.rod(face(s*.018f,.023f,.116f),face(s*.075f,.031f,.092f),.009f,5,hair,0);
    m.sphere(face(s*.106f,-.016f,.004f),{.022f,.037f,.021f},6,4,skin,0);
    for(int j=0;j<3;j++){
       V a=face(s*(.092f+.008f*j),.074f,.056f-j*.051f),b=a+V{.023f*s,-.105f,.012f};
       form(a,b,.033f,.031f,hair,6);
       form(b,b+V{-.015f*s,-.098f,.013f},.033f,.012f,hair,6);
    }
    if(id%4){
       form(face(s*.007f,-.044f,.127f),face(s*.078f,-.079f,.101f),.014f,.009f,hair,6);
       for(int j=0;j<3;j++){
          float x=s*(.012f+j*.029f);
          form(face(x,-.081f,.101f),face(x*.72f,-.195f+.022f*j-.032f*(id%2),.116f),.026f,.007f,hair,6);
       }
    }
 }
 m.rod(face(-.029f,-.065f,.109f),face(.029f,-.065f,.109f),.006f,6,0x71382b,0);
 V hat=face(0,.073f,0);
 m.sphere(hat+Y*.046f,{.111f,.086f,.113f},12,5,id%3?0x8d7069:hair,0);
 m.cyl(hat,.121f,.128f,.045f,14,brass,G);
 for(int j=0;j<8;j++){
    V d=yawed(Z,j*PI/4),q=hat+d*.124f;
    m.sphere(q+Y*.024f,{.012f,.016f,.012f},5,3,j%2?0x863832:0x344c48,1.25f);
    m.cyl(q+Y*.041f,.022f,.006f,j%2?.031f:.069f,5,gilt,G);
 }
 for(int s:{-1,1}){
    bool hold=s==hand;
    V handPt=point(s*(hold?.144f:.237f),hold?.992f:1.093f+.055f*(id%3),.324f);
    V elbow=point(s*.303f,1.008f,.142f),cuff=lerp(elbow,handPt,.767f);
    form(point(s*.217f,1.281f,.022f),elbow,.107f,.072f,cloak);
    form(elbow,cuff,.083f,.061f,robe);
    form(cuff,handPt,.039f,.033f,skin,7);
    m.rod(lerp(elbow,cuff,.848f),cuff,.072f,8,brass,G);
    carving::hand(m,handPt,s,1.47f,skin,hold||id%3==0);
    if(!hold&&id%3){
       V a=handPt+V{s*.044f,-.064f,-.065f},b=a+V{s*.052f,-.409f,-.118f};
       m.tri(handPt,a,b,cloak,0);
       m.tri(handPt,b,b-X*(s*.11f),robe,0);
       m.rod(handPt,b,.009f,5,bronze,G);
    }
    if(hold&&id%3){
       V c=handPt+Y*.088f;
       m.sphere(c,{.067f,.067f,.067f},10,6,bronze,G);
       m.cyl(c-Y*.006f,.069f,.069f,.012f,10,gilt,G);
       m.rod(c+Y*.065f,c+Y*.124f,.007f,5,gilt,G);
       m.rod(c+Y*.103f-X*.02f,c+Y*.103f+X*.02f,.006f,5,gilt,G);
    }else if(!hold&&id%3==0){
       V c=handPt+Y*.219f;
       m.rod(handPt-Y*.402f,c,.014f,6,brass,G);
       m.sphere(c,{.033f,.056f,.033f},8,4,brass,G);
    }
 }
}
// The lower arch has a pale carved fascia, a dentil course and inset
// rectangular coffers which follow the curved intrados around the reveal.
inline void moulding(Mesh& m,float z){
 for(int s:{-1,1}){
    auto arc=[&](float t,float offset,float depth){
        float a=t*1.3827f;
        return V{s*(1.719f+offset)*(1.23f*cosf(a)-.23f),5.157f+(2.115f+offset)*1.018f*sinf(a),z+depth};
    };
    for(int j=0;j<24;j++){
        float a=j/24.f,b=(j+1)/24.f;
        auto band=[&](float d,float w,C c,float front,float g=G){
            strip(m,arc(a,d,front),arc(b,d,front),w,c,g);
        };
        band(0,.211f,0xb69a78,.049f,M);
        band(-.098f,.027f,0x5d422e,.056f);
        band(.108f,.084f,0x503326,.058f);
        band(.182f,.074f,gilt,.069f);
        band(.231f,.028f,bronze,.06f);
        for(int k=0;k<2;k++){
            float t=(j+.24f+.5f*k)/24.f;
            V c=arc(t,.111f,.079f),u=norm(arc(t+.001f,.111f,0)-arc(t-.001f,.111f,0))*.019f;
            V v=norm(arc(t,.17f,0)-arc(t,.07f,0))*.041f;
            m.quad(c-u-v,c+u-v,c+u+v,c-u+v,ivory,G);
        }
        V p=arc(a,-.024f,-.285f),q=arc(b,-.024f,-.285f);
        for(float d:{0.f,.626f})m.quad(p-Z*d,q-Z*d,q-Z*d-Y*.013f,p-Z*d-Y*.013f,brass,G);
        if(j%2==0){
            V u=norm(q-p)*.022f;
            m.quad(p-u,p+u,p+u-Z*.64f,p-u-Z*.64f,brass,G);
            V c=q-Z*.306f,r=norm(q-p)*.084f;
            m.quad(c-r,c-Z*.181f,c+r,c+Z*.181f,bronze,G);
        }
    }
 }
}
inline void quatrefoil(Mesh& m,V p,float r,C c){
 for(int k=0;k<4;k++){
    float a=k*PI/2;
    V d{cosf(a),sinf(a),0},t{-d.y,d.x,0};
    V q=p+d*r,l=p+d*(r*.57f);
    m.quad(p,l+t*(.279f*r),q,l-t*(.279f*r),c,G);
 }
 jewel(m,p+Z*.003f,.192f*r,ivory);
}
inline void galleries(Mesh& m,float z){
 // Enamel friezes under the balcony and at the foot of the windows.
 panel(m,0,7.817f,z+.061f,3.89f,.237f,0xb69567,M);
 for(int j=-7;j<=7;j++){
    float x=j*.257f;
    quatrefoil(m,{x,7.814f,z+.082f},.116f,ivory);
    quatrefoil(m,{x,11.932f,z+.035f},.104f,gilt);
    V c{x,8.606f,z+.103f};
    for(int k:{-1,1})for(int s:{-1,1}){
        V d{.102f*s,.137f*k,0};
        strip(m,c+X*(s*.115f),c+Y*(.139f*k),.017f,ivory);
        strip(m,c+d,c+d*1.53f,.019f,bronze);
    }
    quatrefoil(m,c+Z*.011f,.086f,gilt);
 }
 for(int j=0;j<44;j++){
    float x=(j-21.5f)*.086f;
    panel(m,x,8.11f,z+.097f,.051f,.054f,gilt,G);
    panel(m,x,12.244f,z+.088f,.049f,.038f,gilt,G);
 }
 for(int j=-1;j<=1;j++){
    V base{j*1.121f,10.52f,z+.104f};
    // Three lobes cut into the tympanum; the central lobe springs above
    // two smaller shoulders and the cusps project into the dark gallery.
    for(int k=-1;k<=1;k++){
        V o=base+V{k*.315f,k?.008f:.247f,.043f};
        float r=k?.18f:.188f;
        for(int l=0;l<10;l++){
            auto pt=[&](int u){
                float a=PI*(u*.1f);
                if(!k)a=a*1.48f-.24f*PI;
                return o+V{cosf(a)*r,sinf(a)*r,0};
            };
            V a=pt(l),b=pt(l+1);
            strip(m,a,b,.059f,gilt);
            strip(m,a+Z*.007f,b+Z*.007f,.022f,ivory);
        }
    }
    for(int s:{-1,1}){
        V p=base+X*(s*.456f);
        m.cyl(p-Y*1.564f,.042f,.044f,1.558f,7,0x69433b,M);
        m.cyl(p-Y*.105f,.055f,.084f,.106f,7,gilt,G);
        for(int k=1;k<=6;k++){
            float t=k/7.f;
            V q=base+V{s*.561f*(1-t*t),.766f*t,.026f};
            jewel(m,q,.046f,brass);
        }
        V c=base+X*(s*.143f);
        m.tri(c-X*.041f,c+X*.041f,c-Y*.063f,gilt,G);
    }
    V o=base+Y*.738f;
    m.cyl(o,.032f,.022f,.226f,6,bronze,G);
    m.cyl(o+Y*.112f,.085f,.034f,.095f,6,brass,G);
    strip(m,o+Y*.205f-X*.053f,o+Y*.205f+X*.053f,.022f,gilt);
 }
 for(int s:{-1,1}){
    V p{1.518f*s,12.49f,z+.042f};
    m.cyl(p,.079f,.071f,6.45f,8,0x83603e,M);
    for(int i=0;i<25;i++){
        V q=p+Y*(i*.243f)+Z*.084f;
        strip(m,q-X*.058f,q+X*.058f+Y*.105f,.033f,gilt);
    }
    V p2{1.164f*s,12.467f,z+.013f};
    m.cyl(p2,.053f,.05f,5.187f,7,bronze,G);
    m.cyl(p2-Y*.146f,.013f,.064f,.154f,7,gilt,G);
    for(int k=0;k<9;k++){
        float y=12.55f+.584f*k;
        strip(m,{s*1.26f,y,z+.039f},{s*1.39f,y+.168f,z+.039f},.036f,gilt);
    }
 }
}
// One dark attendant flanks each side of the larger polychrome monarch.
// The three canopies share a spring line on the bundled pier shafts.
inline void canopy(Mesh& m,int id){
 for(int i=-1;i<=1;i++){
    float x=i*.381f,z=i?.355f:.533f;
    V base{x,5.088f,z};
    if(i){
        C cloth=(id+i)%3?0x41362c:0x35443e;
        m.cyl(base-Y*.195f,.096f,.215f,.218f,7,bronze,G);
        m.cyl(base,.151f,.106f,.791f,7,cloth,.5f);
        m.cyl(base+Y*.764f,.112f,.167f,.304f,7,cloth,.5f);
        m.sphere(base+Y*1.191f,{.104f,.145f,.12f},6,4,0x614a38,.5f);
        m.cyl(base+Y*1.272f,.118f,.07f,.101f,7,0x3c3024,.5f);
        m.cyl(base+Y*1.263f,.119f,.118f,.025f,8,bronze,G);
        m.cyl(base+Y*.796f,.131f,.132f,.038f,8,bronze,G);
        m.sphere(base+V{0,1.181f,.112f},{.016f,.029f,.025f},6,3,0x9d785b,M);
        m.sphere(base+V{0,1.089f,.078f},{.068f,.075f,.044f},7,4,0x49352b,.5f);
        for(int j=-2;j<=2;j++){
            V d=yawed(Z,j*.58f);
            m.rod(base+d*.151f+Y*.064f,base+d*.107f+Y*.775f,.012f,5,0x685244,.5f);
        }
        for(int s:{-1,1}){
            V a=base+V{s*.129f,1.046f,0},b=base+V{s*.154f,.871f,.081f};
            m.sphere(base+V{.04f*s,1.21f,.098f},{.021f,.008f,.011f},5,3,0x241713,.5f);
            m.sphere(base+V{.027f*s,.952f,.153f},{.041f,.037f,.03f},6,3,0x997859,M);
            m.rod(a,b,.061f,5,cloth,.5f);
            m.rod(b,base+V{.027f*s,.952f,.153f},.043f,5,0x6d4d35,.5f);
            m.beam(base+V{s*.079f,.086f,.125f},base+V{s*.031f,.761f,.093f},.021f,shadow,.5f);
        }
    }
    V p{x,i?6.534f:7.033f,z-.055f};
    float r=i?.209f:.286f;
    m.cyl(p,r,r+.039f,.146f,8,bronze,G);
    m.cyl(p+Y*.142f,r+.039f,r*.34f,.617f,8,brass,G);
    m.cyl(p+Y*.746f,r*.37f,.008f,i?.64f:.92f,7,gilt,G);
    for(int k=-2;k<=2;k++){
        V d=yawed(Z,k*PI/4),q=p+d*r;
        m.cyl(q-Y*.172f,.008f,.046f,.21f,5,bronze,G);
        m.cyl(q+Y*.059f,.051f,.008f,.518f,5,gilt,G);
        m.beam(q+Y*.117f,p+Y*.779f+d*(r*.301f),.037f,gilt,G);
        if(k<2){
            V mid=p+yawed(Z,(k+.5f)*PI/4)*r+Y*.081f;
            strip(m,q,mid,.047f,ivory);
            strip(m,mid,p+yawed(Z,(k+1)*PI/4)*r,.047f,ivory);
        }
    }
    V foot{x*.8f,3.48f,z-.11f};
    m.cyl(foot,.034f,.073f,1.34f,7,0xd8bc8b,M);
    m.cyl(foot-Y*.277f,.004f,.086f,.312f,7,bronze,G);
    m.cyl(foot+Y*1.265f,.082f,.139f,.155f,7,gilt,G);
 }
}

inline void capitals(Mesh& m,float z,bool glass){
 // Narrow paired shafts inside the reveals, stepped gilded abaci,
 // and stone joints across the main piers.
 for(int s:{-1,1}){
    V p{s*1.677f,0,z-.422f};
    for(float y:{.22f,.295f,4.91f,5.026f,5.14f}){
        m.box(p+Y*y,{.356f,.064f,1.088f},y>5?gilt:bronze,G);
    }
    for(int j=0;j<6;j++){
        V c=p+V{-s*.179f,4.852f,-.4f+.159f*j};
        V a=c+Y*.16f-X*(s*.065f);
        m.tri(c,a+Z*.063f,a-X*(s*.093f),brass,G);
        m.tri(c,a-X*(s*.093f),a-Z*.063f,gilt,G);
    }
    for(int j=0;j<3;j++){
        float x=s*(1.338f+.084f*j);
        V root{x,0,-13.674f};
        m.cyl(root,.046f,.042f,4.187f,7,j==1?bronze:0xc1a279,j==1?G:M);
        m.cyl(root+Y*4.122f,.06f,.079f,.107f,7,gilt,G);
    }

 }
 if(!glass){
    for(int s:{-1,1})for(int i=0;i<3;i++){
        V p{s*.685f,.71f+i*1.357f,-13.942f};
        for(int j:{-1,1}){
            strip(m,p+Y*(j*.482f)-X*.481f,p+Y*(j*.482f)+X*.481f,.041f,0x472515,.5f);
            strip(m,p+X*(j*.481f)-Y*.482f,p+X*(j*.481f)+Y*.482f,.041f,0x472515,.5f);
            strip(m,p+X*(j*.423f),p-Y*.423f,.023f,bronze);
            strip(m,p+X*(j*.423f),p+Y*.423f,.023f,bronze);
        }
        jewel(m,p+Z*.011f,.157f,0x784729,.5f);
        quatrefoil(m,p+Z*.019f,.156f,gilt);
    }
    m.box({0,4.195f,-13.787f},{2.766f,.122f,.162f},brass,G);
    for(int s:{-1,1}){
        V p{s*.136f,1.266f,-13.818f};
        m.cyl(p,.022f,.022f,.474f,7,brass,G);
        for(float h:{0.f,.474f})m.rod(p+Y*h,p+Y*h-Z*.17f,.029f,6,bronze,G);
    }
    V o{0,4.291f,-13.947f};
    for(int j=0;j<19;j++){
        float t=PI*j/18;
        V d=X*cosf(t)+Y*sinf(t);
        float r=1.08f+.108f*cosf(6*t);
        strip(m,o,o+d*r,.022f,bronze);
        jewel(m,o+d*r,.058f,gilt);
    }
 }else{
    for(int j=-1;j<=1;j++){
        V p{j*.828f,0,-13.84f};
        panel(m,p.x,.536f,p.z,.75f,1.068f,0x594137,M);
        panel(m,p.x,.535f,p.z+.012f,.593f,.785f,0xaf9677,M);
        quatrefoil(m,p+V{0,.537f,.026f},.259f,bronze);
    }
    m.box({0,1.153f,-13.815f},{2.719f,.11f,.272f},gilt,G);
 }
}

inline void bay(Mesh& m,int i){
 constexpr float z=-9.808f;
 // Lower ambulatory, alternate opalescent paired lights and carved doors.
 panel(m,0,5,-14.15,5.68,10,0x896949,M);
 m.box({0,8.9,-12},{5.71,.25,4.75},dark,.5);
 for(int s:{-1,1}){
    m.box({s*2.43f,4,-12.36f},{.545,8,3.59},0x977762,M);
    m.cyl({s*1.94f,0,-10.307f},.436,.43,5.33,10,stone,M);
 }
 for(int s:{-1,1}){
    for(int k=0;k<5;++k){
        V p{s*2.087f,5.07f-k*.935f,-12.285f};
        m.box(p,{.175,.054,3.19},bronze,G);
        m.box(p+Y*.849f,{.208,.029,3.19},gilt,G);
    }
    m.cyl({s*1.718f,0,-13.736f},.124,.116,5.31,8,red,M);
    m.cyl({s*1.718f,5.155f,-13.736f},.122,.218,.212,8,brass,G);
 }
 if(i%2){
    panel(m,0,3.35,-14.07,3.15,5.7,shadow);
    lancet(m,-13.96,1.21,4.1,1.23,i);
    arch(m,{0,5.33,-13.87},1.63,2.08,.211,.174,shadow,0,0);
 }else{
    panel(m,0,2.1,-14,2.85,4.2,dark,.5);
    arch(m,{0,4.16,-13.84},1.46,1.68,.194,.219,0x6d3325,0,0);
    for(int s:{-1,1}){
      m.box({s*1.459f,2.12,-13.884},{.22,4.24,.31},ivory,M);
      for(int k=0;k<3;++k){
        float y=.71f+k*1.357f;
        panel(m,s*.685f,y,-13.978,1.19,1.207,bronze,G);
        panel(m,s*.685f,y,-13.969,1.12,1.138,0x643922,.5);
        jewel(m,{s*.685f,y,-13.941},.209,brass);
      }
    }
 }
 m.box({0,7.721,z-.569f},{3.924,.818,1.12},0x867469,M);
 // Cut an actual pointed opening. Backing starts only above its apex.
 arch(m,{0,5.157,z},1.719,2.115,1.25,.228,0,0x897e70,8.123);
 for(int s:{-1,1})m.box({s*1.824f,4.107f,z-.46f},{.267,8.214,.912},red,M);
 for(float y:{7.964f,8.197f,11.707f,12.16f})
    m.box({0,y,z+.011f},{3.91,.102,.221},brass,G);
 // Triforium: three pointed trefoils and a pierced balustrade.
 // A shallow gallery over the ambulatory. Its roof below is the gallery floor.
 panel(m,0,10.12f,z-1.76f,4.63f,3.96f,0xa28b79);
 m.box({0,11.37f,z-.81f},{4.44f,.1f,1.94f},dark,.5f);
 for(int side:{-1,1}){
    m.box({side*1.83f,9.84f,z-.86f},{.31f,3.21f,1.78f},red);
    m.box({side*.56f,10.15f,z-1.06f},{.078f,2.25f,1.38f},0x967460);
 }
 for(float h:{9.34f,10.67f})panel(m,0,h,z-1.735f,3.57f,.069f,bronze,G);
 panel(m,0,11.431,z,3.922,.56,red,M);
 for(int k=-1;k<=1;++k){
    V o{k*1.121f,10.52f,z};
    panel(m,o.x,9.17f,z-1.71f,1.04f,.31f,dark,.5f);
    V lamp{o.x,10.04f,z-1.66f};
    jewel(m,lamp,.18f,bronze);
    panel(m,lamp.x,lamp.y,lamp.z+.018f,.095f,.211f,0xbfa378,1.75f);
    for(int s:{-1,1})strip(m,lamp+X*(s*.397f)-Y*.64f,lamp+X*(s*.397f)+Y*.59f,.036f,brass);
    arch(m,o,.516,.704,.241,.114,0,red,11.54f);
    for(int s:{-1,1}){
       V a=o+X*(s*.482f)+Z*.076f;
       for(int j=1;j<=6;++j){
         float t=j*PI/6;V b=o+V{s*(.37f+.112f*cosf(t)),.168f*sinf(t),.076};
         strip(m,a,b,.053,gilt);a=b;
       }
    }
    jewel(m,o+Y*.875f+Z*.033f,.118,brass);
    for(int j=0;j<5;++j){
       float x=o.x+j*.222f-.442f;
       for(int s:{-1,1}){
          strip(m,{x,8.298,z+.06f},{x+s*.226f,8.849,z+.06f},.029,gilt);
          strip(m,{x,8.875,z+.06f},{x+s*.109f,8.637,z+.06f},.023,brass);
       }
       jewel(m,{x,8.587,z+.071f},.047,brass);
    }
 }
 for(int k=-3;k<=3;k+=2){
    V p{k*.56f,8.22f,z};
    m.cyl(p,.094,.09,2.297,8,red,M);
    m.cyl(p+Y*2.19f,.098,.159,.126,8,gilt,G);
    m.cyl(p+Y*2.29f,.071,.006,.913,6,brass,G);
 }
 m.box({0,8.92,z+.045f},{3.832,.062,.094},gilt,G);
 panel(m,0,11.932,z,3.911,.42,green);
 for(int k=0;k<15;++k){
    V p{(k-7)*.257f,11.932,z+.014f};
    jewel(m,p,.166,brass);jewel(m,p+Z*.009f,.107,green);jewel(m,p+Z*.016f,.047,gilt);
 }
 panel(m,0,16.025,z-.29,4.107,8.12,0x784731,M);
 m.box({0,19.227,z-.12f},{4.1,.15,.65},bronze,G);
 panel(m,0,15.657,z-.193,2.657,6.42,0x382327);
 lancet(m,z-.134f,12.744,4.861,1.206,i);
 arch(m,{0,17.582,z},1.342,1.663,.217,.163,0,red,19.339);
 for(int s:{-1,1}){
    m.cyl({s*1.374f,12.327f,z},.064,.075,5.283,8,brass,G);
    m.cyl({s*1.587f,11.936f,z},.085,.078,7.24,8,brass,G);
 }
 Mesh pier;
 for(int j=-1;j<=1;++j){
    float r=j?.178f:.218f;
    V p{j*.267f,0,j?.048f:.168f};
    pier.cyl(p,r+.101f,r+.062f,.201,10,bronze,G);
    pier.cyl(p+Y*.201f,r+.074f,r,.257,10,gilt,G);
    pier.cyl(p+Y*.458f,r,r,4.271,12,j?0x835545:0x956755,M);
    pier.cyl(p+Y*4.725f,r,r+.082f,.254,10,brass,G);
    pier.cyl(p+Y*4.964f,r+.082f,r+.041f,.108,10,gilt,G);
    pier.cyl(p+Y*4.971f,r*.85f,r*.851f,7.224,10,red,M);
    pier.cyl(p+Y*12.164f,r+.036f,r*.84f,.209,10,gilt,G);
    pier.cyl(p+Y*12.371f,r*.84f,r*.67f,7.025,10,brass,G);
 }
 capitals(m,z,i%2);moulding(m,z);galleries(m,z);canopy(pier,i);
 Mesh king;monarch(king,i);
 pier.append(king,{0,0,.478});
 m.append(pier,{-1.951f,0,z},step/2);
 if(i%2){
    V p{0,3.24f,-12.321f};
    m.cyl(p,.033,.025,5.6,8,bronze,G);
    for(int k=0;k<6;++k){
        V q=p+vec(k*PI/3)*.394f;
        m.rod(p,q,.028,5,brass,G);
        m.sphere(q-Y*.079f,{.084,.122,.084},7,5,0xffe7b4,3);
    }
 }
}
inline void vault(Mesh& m){
 // Sixteen folded webs rise between the clerestory windows into the
 // blue-green inset star. The central bosses hang below the web junctions.
 for(int i=0;i<16;++i){
    float a=step*i;
    V apex=Y*26.972f;
    V inner=vec(a)*4.525f+Y*25.584f;
    V base=vec(a)*9.81f+Y*19.244f;
    for(int s:{-1,1}){
        V point=vec(a+s*step*.5f)*5.682f+Y*24.641f;
        V corner=vec(a+s*step*.5f)*10+Y*19.244f;
        m.tri(apex,inner,point,0x446157,-1);
        m.tri(inner,point,corner,0x374d43,-1);
        m.tri(base,inner,corner,0x99652c,G);
        for(int j=1;j<12;++j){
            float t=j/13.f;
            V l=lerp(base,inner,t)-Y*.035f,r=lerp(corner,inner,t)-Y*.035f;
            for(int k=0;k<4;++k){
               V o=lerp(l,r,(k+.5f)/4),d=(r-l)*.10f,e=(inner-base)*.033f;
               m.quad(o-d,o-e,o+d,o+e,green,-1);
            }
        }
        m.beam(inner,point,.124,gilt,G);
        m.beam(inner,corner,.127,brass,G);
        m.beam(point,corner,.198,gilt,G);
        for(int row=2;row<=17;++row){
            float t=row/18.f;
            V l=lerp(apex,inner,t),r=lerp(apex,point,t);
            V d=(r-l)*.083f,e=(inner-apex)*.024f;
            for(int k=0;k<5;++k){
                V p=lerp(l,r,(k+.5f)*.2f)-Y*.033f;
                m.quad(p-d,p-e,p+d,p+e,(k+row)%3?brass:ivory,G);
            }
        }
    }
    m.beam(apex,inner,.111,gilt,G);
    V q=vec(a+step*.5f)*5.682f+Y*24.641f;
    m.cyl(q-Y*.29f,.063,.182,.294,8,brass,G);
    m.sphere(inner-Y*.085f,{.143,.208,.143},8,5,gilt,G);
    m.beam(q,apex,.069,brass,G);
    V p=vec(a)*.899f+Y*26.04f;
    m.rod(Y*26.221f,p,.041,6,brass,G);
    m.sphere(p,{.115,.166,.115},8,6,0xffedd1,4);
 }
 m.cyl(Y*25.66,.083,.417,1.32,16,brass,G);
}
inline void paving(Mesh& m){
 auto tile=[&](V p,float r,C c){
    m.quad(p-X*r,p+Z*r,p+X*r,p-Z*r,c,M);
 };
 for(int i=-32;i<=32;++i)for(int j=-32;j<=32;++j){
    V p{i*.462f,0,j*.462f};
    m.quad(p-X*.231f-Z*.231f,p-X*.231f+Z*.231f,p+X*.231f+Z*.231f,p+X*.231f-Z*.231f,
        (i+j)%2?0xc19667:0xdfbc8b,M);
    tile(p+Y*.003f,.225f,(i+j)%2?0xe7c698:0x9b6843);
    tile(p+Y*.005f,.119f,(i+j)%2?0xbd8553:0xdeac79);
 }
 for(int k=0;k<2;++k){
    m.box({0,.007f+.001f*k,0},{2.531,.015,28},0x931932,1,k*PI/2);
    for(int s:{-1,1})m.box(yawed({s*1.215f,.017f,0},k*PI/2),{.047,.002,27.9},0xb14647,1,k*PI/2);
 }
 m.cyl({0,.015,0},4.007,4.007,.007,8,0xa51b34,1);
}
// A plaque has its own tangent frame, including on the curved straps.
// Keep the coloured enamel separate from the raised gilt wires.
inline void icon(Mesh& m,V o,V x,V y,float w,float h,int variant){
 V z=norm(cross(x,y));
 auto p=[&](float a,float b,float d){return o+x*(a*w)+y*(b*h)+z*d;};
 auto plate=[&](float a,float b,float u,float v,float d,C c){
    m.quad(p(a,b,d),p(u,b,d),p(u,v,d),p(a,v,d),c,1.25f);
 };
 auto disc=[&](float a,float b,float r,float t,float d,C c){
    for(int i=0;i<10;i++){
       float u=i*PI/5,v=u+PI/5;
       m.tri(p(a,b,d),p(a+r*cosf(u),b+t*sinf(u),d),p(a+r*cosf(v),b+t*sinf(v),d),c,1.25f);
    }
 };
 plate(-1,-1,1,1,0,bronze);
 plate(-.938f,-.946f,.938f,.946f,.0011f,gilt);
 plate(-.852f,-.864f,.852f,.864f,.0018f,variant%2?0x193f50:0x202a49);
 disc(0,.336f,.488f,.43f,.0024f,0xe6b454);
 disc(0,.338f,.385f,.351f,.0028f,0x833e2c);
 disc(0,.308f,.236f,.281f,.0031f,0xe8c393);
 plate(-.024f,.207f,.025f,.345f,.0039f,0xa16b47);
 plate(-.071f,.138f,.072f,.183f,.0041f,0x74322c);
 if(variant%3){
    m.tri(p(-.172f,.083f,.004f),p(.172f,.083f,.004f),p(0,-.117f,.004f),0x603828,1.25f);
 }
 for(int j=0;j<14;j++){
    float t=j*PI/7;
    disc(.431f*cosf(t),.336f+.396f*sinf(t),.026f,.028f,.0039f,0xffedbe);
 }
 for(int s:{-1,1}){
    plate(s*.061f,.319f,s*.181f,.384f,.0035f,0x3c2b28);
    m.tri(p(s*.038f,.396f,.004f),p(s*.211f,.411f,.004f),p(s*.142f,.461f,.004f),0x674539,1.25f);
    disc(.421f*s,-.442f,.091f,.094f,.0043f,0xe8b67c);
    plate(s*.378f,-.526f,s*.451f,-.238f,.0047f,gilt);
    plate(s*.306f,-.368f,s*.539f,-.311f,.0049f,gilt);
    m.quad(p(0,.047f,.003f),p(s*.543f,-.117f,.003f),p(s*.71f,-.784f,.003f),
           p(0,-.784f,.003f),s<0?0x406f64:variant%3?0x8d4840:0x556986,1.25f);
    m.tri(p(s*.485f,-.089f,.0037f),p(0,-.704f,.0037f),p(s*.332f,-.046f,.0037f),gilt,G);
    plate(s*.687f,.373f,s*.769f,.58f,.0036f,ivory);
    plate(s*.636f,.445f,s*.81f,.522f,.0039f,ivory);
 }
}
inline void holyCrown(Mesh& m,V o){
 constexpr C stones[]={0x3f4b5f,0x476358,0x81404a,0x405268};
 constexpr float radius=.14f;
 m.cyl(o,radius,radius,.068f,64,brass,G);
 m.sphere(o+Y*.066f,{.135f,.118f,.135f},36,14,0x907544,G);
 // Pearl wires border the upper and lower edges of the gold circlet.
 for(float y:{.004f,.064f}){
    m.cyl(o+Y*(y-.003f),.143f,.143f,.006f,64,gilt,G);
    for(int i=0;i<108;i++){
       V d=yawed(Z,i*PI/54);
       m.sphere(o+Y*y+d*.143f,{.0036f,.0035f,.0036f},6,4,i%9?0xf6e4c4:0xe8d3ab,1.25f);
    }
 }
 for(int i=0;i<16;i++){
    float a=i*PI/8;
    V d=yawed(Z,a),side=yawed(X,a),c=o+d*.142f+Y*.034f;
    if(i%2){
       m.box(c,{.047f,.051f,.008f},gilt,G,a);
       icon(m,c+d*.0042f,side,Y,.022f,.024f,i/2);
    }else{
       // Octagonal stepped collets with a curved, dark-polished stone.
       auto rim=[&](int k,float r,float depth){
          float b=k*PI/4+PI/8+(i%4?.163f:0.f);
          return c+side*(r*cosf(b)*(i%4?.847f:1.f))+Y*(r*(i%4?1.035f:.919f)*sinf(b))+d*depth;
       };
       for(int j=0;j<8;j++){
          m.quad(rim(j,.027f,0),rim(j+1,.027f,0),rim(j+1,.025f,.006f),rim(j,.025f,.006f),bronze,G);
          m.quad(rim(j,.025f,.006f),rim(j+1,.025f,.006f),rim(j+1,.021f,.006f),rim(j,.021f,.006f),gilt,G);
          m.quad(rim(j,.021f,.006f),rim(j+1,.021f,.006f),rim(j+1,.016f,.012f),rim(j,.016f,.012f),stones[(i/2)%4],1.25f);
          m.tri(c+d*.014f,rim(j,.016f,.012f),rim(j+1,.016f,.012f),stones[(i/2)%4],1.25f);
          if(j%2)m.sphere(rim(j,.021f,.007f),{.0024f,.0024f,.0024f},5,3,gilt,G);
       }
    }
    for(int k=-2;k<=2;k++){
       V q=o+yawed(Z,a+PI/16)*.142f+Y*(.034f+.0093f*k);
       m.sphere(q,{.0041f,.0041f,.0041f},5,3,k?gilt:ivory,G);
    }
 }
 // Two intersecting gold straps bearing paired enamel portraits and ruby studs.
 for(int i=0;i<4;++i){
    V d=yawed(Z,i*PI/2),side=yawed(X,i*PI/2);
    auto arc=[&](float u){return o+d*(.138f*cosf(u))+Y*(.064f+.121f*sinf(u));};
    for(int j=0;j<24;j++){
       float t=j*PI/48;
       V a=arc(t),b=arc(t+PI/48);
       m.quad(a-side*.029f,a+side*.029f,b+side*.029f,b-side*.029f,brass,G);
       for(int k:{-1,1}){
          V w=side*(k*.028f),out=(d*cosf(t)+Y*sinf(t))*.004f;
          m.quad(a+w,b+w,b+w-out,a+w-out,bronze,G);
          m.sphere(a+w+out*.48f,{.0038f,.0038f,.0038f},5,3,j%4?ivory:0x8c2331,1.25f);
       }
    }
    for(float t:{.422f,.962f}){
       V v=norm(arc(t+.019f)-arc(t-.019f));
       icon(m,arc(t)+cross(side,v)*.001f,side,v,.022f,.029f,i);
    }
 }
 // Eight alternating raised semicircles and pointed enamel leaves.
 for(int i=-4;i<=4;i++){
    float a=i*.356f;
    V d=yawed(Z,a),side=yawed(X,a),base=o+d*.146f+Y*.069f;
    if(!i)continue;
    auto edge=[&](int j,float r){
       float t=j/12.f;
       float h=i%2?1-fabsf(2*t-1):sinf(t*PI);
       return base+side*(r*(i%2?2*t-1:-cosf(PI*t)))+Y*(r*h*(i%2?1.6f:1.28f));
    };
    for(int j=0;j<12;j++){
       V p=edge(j,.023f),q=edge(j+1,.023f);
       m.tri(base,p,q,j%4<2?0x266451:0x283a59,1.25f);
       m.rod(p,q,.002f,5,gilt,G);
       if(j%3==0)m.rod(base+d*.001f,p+d*.001f,.0012f,4,gilt,G);
    }
    m.rod(edge(6,.023f),edge(6,.023f)+Y*.009f,.0018f,5,gilt,G);
    m.sphere(edge(6,.023f)+Y*.009f,{.004f,.006f,.004f},6,4,ivory,1.25f);
 }
 for(int k:{-1,1}){
    V d=Z*k,side=X*k,p=o+d*.149f+Y*.095f;
    m.box(p,{.055f,.057f,.007f},brass,G);
    for(int j=0;j<18;j++){
       auto pt=[&](int i){return p+Y*.025f+(side*cosf(i*PI/18)+Y*sinf(i*PI/18))*.027f;};
       m.tri(p,pt(j),pt(j+1),brass,G);
       m.rod(pt(j),pt(j+1),.0023f,5,gilt,G);
    }
    icon(m,p+d*.004f+Y*.007f,side,Y,.024f,.031f,k+1);
 }
 // Small suspended clusters trail onto the slope of the cushion.
 for(int j=0;j<9;j++){
    float t=j==8?PI:(j%2?1.f:-1.f)*(.863f+(j/2)*.43f);
    V d=yawed(Z,t),side=yawed(X,t),p=o+d*.144f;
    for(int k=1;k<=11;k++){
       float u=k/11.f;
       float run=.144f+(.108f+.015f*sinf(j*3.81f))*u;
       V q=d*run+side*(.01f*sinf(4*u+j));
       float x=q.x/.312f,z=q.z/.276f;
       q+=V{o.x,1.173f+.098f*sqrtf(std::max(0.f,(1-x*x*x*x)*(1-z*z*z*z))),o.z};
       m.rod(p,q,.00124f,5,brass,G);
       m.sphere(q,{.0025f,.0025f,.0025f},5,3,gilt,G);p=q;
    }
    for(int k=-1;k<=1;k++){
       V q=p+side*(k*.008f)+d*(k?.002f:.011f);
       m.sphere(q,{.0056f,.0052f,.006f},6,4,brass,G);
       m.sphere(q+Y*.003f,{.0046f,.0041f,.0053f},6,4,k?0x942b33:0x224963,1.25f);
    }
 }
 V top=o+Y*.189f,up=norm(V{-.49f,1,0}),right=cross(up,Z);
 m.cyl(top-Y*.007f,.018f,.015f,.012f,16,brass,G);
 V center=top+up*.051f;
 m.rod(top,top+up*.076f,.0049f,10,gilt,G);
 m.rod(center-right*.028f,center+right*.028f,.0047f,10,gilt,G);
 for(V q:{top+up*.076f,center-right*.028f,center+right*.028f,center})
    m.sphere(q,{.0071f,.0071f,.0071f},9,6,gilt,G);
}
inline void globus(Mesh& m,V o){
 m.sphere(o,{.086f,.086f,.086f},40,24,0xa78248,G);
 for(int i=0;i<48;i++){
    float t=i*PI/24;
    V d=yawed(Z,t),a=o+d*.086f,b=o+yawed(Z,t+PI/24)*.086f;
    m.quad(a-Y*.006f,b-Y*.006f,b+Y*.006f,a+Y*.006f,bronze,G);
    for(int j:{-1,1})m.rod(a+Y*(j*.005f),b+Y*(j*.005f),.0017f,5,gilt,G);
    if(i%2)m.sphere(o+d*.087f,{.0028f,.0028f,.0028f},5,3,ivory,G);
 }
 // Raised striped escutcheons and the distinctive double-barred cross.
 for(int k:{-1,1}){
    V c=o+Z*(k*.087f);
    for(int j=0;j<8;++j){
       float a=j*.004f;
       float w=.017f-.006f*powf(j/7.f,4.f);
       V p=c+Y*(.017f-a);
       m.quad(p-X*w,p,p-Y*.004f,p-X*w-Y*.004f,j%2?ivory:0x9c293a,1.25f);
       m.quad(p,p+X*w,p+X*w-Y*.004f,p-Y*.004f,0x283450,1.25f);
    }
    for(int i=0;i<3;++i)jewel(m,c+V{.007f,.011f-i*.009f,k*.0018f},.0037f,gilt);
 }
 m.cyl(o+Y*.082f,.019f,.011f,.012f,16,brass,G);
 V top=o+Y*.09f;
 m.beam(top,top+Y*.082f,.007f,gilt,G);
 for(int i=0;i<2;i++){
    V p=top+Y*(.034f+.029f*i);
    float w=.039f-i*.011f;
    m.beam(p-X*w,p+X*w,.006f,gilt,G);
    for(int j:{-1,1})m.sphere(p+X*(w*j),{.0049f,.0051f,.0047f},6,4,gilt,G);
 }
 m.cyl(o-Y*.092f,.05f,.044f,.016f,20,0x641e2a,1);
}
// A rolled velvet pad with eased corners, pinched seams and a woven edge.
// The large cushion is hollowed slightly under the weight of the crown.
inline void cushion(Mesh& m,V base,float w,float d,float rise,bool main){
 auto surface=[&](float u,float v){
    float a=u*u,b=v*v;
    float edge=sqrtf(std::max(0.f,(1-a*a)*(1-b*b)));
    float pinch=.003f*cosf(39*u+51*v)*powf(std::max(a,b),5);
    float dent=main?.009f*expf(-5*(a+b)):0;
    return base+V{w*u*(1-.079f*b*b),rise*edge-dent+pinch,d*v*(1-.079f*a*a)};
 };
 const int n=main?40:24;
 for(int i=0;i<n;i++)for(int j=0;j<n;j++){
    float u=2.f*i/n-1,v=2.f*j/n-1,h=2.f/n;
    m.quad(surface(u,v),surface(u,v+h),surface(u+h,v+h),surface(u+h,v),main?0x9b1c29:0x98202a,1);
 }
 for(int side=0;side<4;side++){
    int count=std::max(13,int((side%2?d:w)*158));
    auto hem=[&](float t,float height,float out){
       V a=yawed({2*t-1,0,1},side*PI/2);
       V p=surface(std::clamp(a.x,-1.f,1.f),std::clamp(a.z,-1.f,1.f));
       return p+Y*height+yawed(Z,side*PI/2)*out;
    };
    for(int j=0;j<count;j++){
       float t=float(j)/count,u=float(j+1)/count;
       V a=hem(t,0,0),b=hem(u,0,0);
       m.quad(a,b,b-Y*.039f,a-Y*.039f,0x83562a,G);
       // Each loop is a narrow curled ribbon that overlaps its neighbour.
       for(int k=0;k<5;k++){
          auto lace=[&](int i,float dy){
             float q=i/5.f;
             return hem(t+(u-t)*(.5f-.5f*cosf(q*PI)),dy-.018f*sinf(q*PI),.003f+.003f*sinf(q*PI));
          };
          m.quad(lace(k,-.004f),lace(k+1,-.004f),lace(k+1,-.01f),lace(k,-.01f),j%2?brass:0xc99b56,G);
          m.quad(lace(k,-.016f),lace(k+1,-.016f),lace(k+1,-.021f),lace(k,-.021f),k%3?0xd5a458:bronze,G);
       }
       for(float y:{-.003f,-.037f}){
          m.quad(hem(t,y,.003f),hem(u,y,.003f),hem(u,y+.004f,.003f),hem(t,y+.004f,.003f),brass,G);
       }
    }
 }
 m.box(base-Y*.038f,{1.85f*w,.012f,1.85f*d},0x51202a,1);
}
// A mottled stone base and thin green edging leave all four sightlines clear.
// The renderer is opaque, so only the edges of the viewing glass are modelled.
inline void display(Mesh& m){
 m.box({0,.492f,0},{1.293f,.94f,1.293f},0x534640,M);
 for(float y:{.057f,.941f,1.008f,2.052f})
    m.box({0,y,0},{1.334f,.056f,1.334f},y>2?0x354d49:0x252524,1.25f);
 for(float y:{.031f,.088f,.917f,.979f,1.031f,2.019f,2.077f}){
    float w=y<.14f?1.331f:1.351f;
    m.box({0,y,0},{w,.014f,w},y>1.99f?0x486560:y<.14f?0x262829:0x36302d,1.25f);
 }
 for(int j=0;j<4;j++){
    float a=j*PI/2;
    V d=yawed(Z,a),side=yawed(X,a);
    V p=d*.627f+side*.627f;
    m.box(p+Y*1.522f,{.014f,.977f,.014f},0x54766d,1.25f,a);
    m.box(p+d*.008f+Y*1.522f,{.003f,.966f,.003f},0x95aa9c,1.25f,a);
    for(float h:{1.052f,1.97f}){
        m.box(p+Y*h,{.03f,.055f,.03f},0x253835,1.25f,a);
        m.box(Y*h+d*.628f,{1.264f,.015f,.018f},0x475c57,1.25f,a);
        m.box(Y*h+d*.641f,{1.277f,.005f,.008f},0x889b8c,1.25f,a);
    }
    // The marble material supplies the natural veining. Only the cut arris
    // and dark joint at each corner need additional faces.
    m.box((d+side)*.644f+Y*.501f,{.011f,.829f,.011f},0x493e39,M,a);
 }
 m.box({0,1.994f,0},{1.271f,.037f,1.271f},0x203432,1.25f);
 for(int i=-1;i<=1;i++){
    V p{.229f*i,1.969f,.138f};
    m.cyl(p-Y*.009f,.064f,.071f,.026f,22,0x1b2423,1.25f);
    m.cyl(p-Y*.012f,.052f,.054f,.006f,22,0x91a89c,1.25f);
    m.cyl(p-Y*.014f,.041f,.043f,.008f,22,0xfff9e6,3);
 }
 for(int k:{-1,1})for(int i=-12;i<=12;i++)
    m.box({i*.038f,1.974f,k*.521f},{.021f,.004f,.054f},0x0d1713,1.25f);
 m.box({0,1.046f,0},{1.228f,.023f,1.228f},0x5d1021,1);
 // Broad fabric-covered plinth with a low braid around the exposed edge.
 m.box({0,1.071f,0},{1.178f,.033f,1.121f},0x861927,1);
 for(int i=0;i<4;i++){
    float a=i*PI/2;
    V d=yawed(Z,a),x=yawed(X,a);
    float w=i%2?.56f:.589f;
    V start=d*(i%2?.591f:.562f)+Y*1.068f;
    m.box(start,{2*w,.031f,.006f},0x966432,G,a);
    for(int j=0;j<84;j++){
       V p=start+d*.004f+x*(w*(j/42.f-1));
       m.quad(p-Y*.014f,p+x*.008f-Y*.014f,p+x*.019f+Y*.014f,p+x*.011f+Y*.014f,j%3?brass:bronze,G);
    }
 }
 m.box({0,1.108f,0},{.48f,.043f,.418f},0x341521,1);
 cushion(m,{0,1.169f,0},.312f,.276f,.098f,true);
 for(int k:{-1,1})cushion(m,{k*.431f,1.131f,.065f},.117f,.191f,.056f,false);
}
// The sword rests across the velvet in front of the cushions, hilt to the right.
inline void sword(Mesh& m){
 V guard{.247f,1.111f,.427f},axis=norm(V{1,0,.12f}),side=cross(axis,Y);
 V tip=guard-axis*.656f;
 for(int k:{-1,1}){
    V a=guard+side*(k*.031f),b=tip+axis*.073f+side*(k*.018f);
    V ridge=guard+Y*.008f,end=tip+axis*.073f+Y*.006f;
    m.quad(a,b,end,ridge,k>0?0xb0b5af:0x828e93,1.25f);
    m.tri(b,tip,end,0x9ca9aa,1.25f);
    m.quad(a,guard,tip,b,0x4c565e,1.25f);
    V arm=guard+side*(k*.089f)-axis*.021f;
    m.rod(guard,arm,.009f,8,bronze,G);
    m.sphere(arm,{.014f,.013f,.014f},8,4,brass,G);
 }
 m.rod(guard,guard+axis*.182f,.015f,10,0x422d22,.5f);
 for(int j=0;j<14;j++){
    V p=guard+axis*(.014f*j);
    m.rod(p-axis*.002f,p+axis*.002f,j%3?.016f:.018f,8,j%3?bronze:gilt,G);
 }
 m.sphere(guard+axis*.204f,{.031f,.024f,.029f},12,7,bronze,G);
 m.sphere(guard+axis*.204f+Y*.021f,{.013f,.006f,.012f},8,4,0x41574f,1.25f);
 for(float t:{.064f,.488f})m.box(guard-axis*t-Y*.015f,{.038f,.026f,.06f},0x5b1521,1);
}
inline void regalia(Mesh& m){
 display(m);
 sword(m);
 holyCrown(m,{0,1.261f,0});
 globus(m,{.431f,1.271f,.069f});
 // The sceptre slopes from its left-hand cushion to the near edge.
 V ca{-.431f,1.241f,.016f},cb{-.459f,1.106f,.508f};
 V axis=norm(cb-ca),lateral=norm(cross(Y,axis)),up=cross(axis,lateral);
 m.rod(ca,cb,.014f,10,brass,G);
 m.sphere(ca,{.057f,.057f,.064f},24,14,0xd9ccaa,1.25f);
 for(int i=0;i<6;i++){
    V radial=lateral*cosf(i*PI/3)+up*sinf(i*PI/3);
    V prev=ca-axis*.065f;
    for(int j=1;j<=12;j++){
       float t=j*PI/12;
       V q=ca-axis*(.065f*cosf(t))+radial*(.057f*sinf(t));
       m.rod(prev,q,.0027f,5,brass,G);
       if(j%4==2)m.sphere(q,{.0047f,.0047f,.0047f},5,3,gilt,G);
       prev=q;
    }
 }
 for(int i=0;i<31;i++){
    V p=lerp(ca,cb,.14f+.028f*i);
    m.rod(p-axis*.0017f,p+axis*.0017f,.0146f,8,i%3?bronze:gilt,G);
 }
 for(float t:{0.f,.118f,.352f,.72f,.956f,1.f}){
    V a=lerp(ca,cb,t);
    m.rod(a-axis*.008f,a+axis*.008f,t==0?.06f:.019f,10,gilt,G);
 }
 for(int j=0;j<8;++j){
    V p=vec((j+.5f)*PI/4)*2.272f,q=vec((j+1.5f)*PI/4)*2.272f;
    m.cyl(p+Y*.022f,.131,.104,.034,14,brass,G);
    m.cyl(p+Y*.056f,.092,.017,.104,12,gilt,G);
    m.cyl(p+Y*.16f,.018,.019,.832,10,brass,G);
    m.sphere(p+Y*.976f,{.049,.049,.049},10,6,gilt,G);
    V last=p+Y*.923f;
    for(int k=1;k<=15;++k){
       float t=k/15.f;
       V cur=lerp(p,q,t)+Y*(.923f-.887f*t*(1-t));
       m.rod(last,cur,.026,6,0x391920,1);
       last=cur;
    }
 }
}
inline void build(Mesh& m){
 paving(m);
 for(int j=0;j<16;++j){Mesh part;bay(part,j);m.append(part,{},j*step);}
 vault(m);
 regalia(m);
}
}
