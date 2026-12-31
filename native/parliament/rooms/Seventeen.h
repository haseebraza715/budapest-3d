#pragma once
#include "Stairs.h"

// Visitor route, City Side Staircase XVII. Reconstruction of the public
// stair and adjoining light well. Use the same material tags as Stairs.h.
namespace scene::seventeen {
using namespace scene::stairs;
constexpr C basalt=0x48443c,bronze=0x4c3925,wall=0xe6d3a0,stone=0xe6d9be;
struct Gallery : Hall {
    // Layered pigment silhouettes for distant frescoes. Each stroke lies on
    // a plane just above its predecessor to retain the order of the paint.
    void painting(V p,V x,V y,float scale,int seed){
        V n=cross(x,y);
        float layer=0;
        auto stroke=[&](float a,float b,float w,float h,float t,C c){
            layer+=.0018f;
            V center=p+(x*a+y*b)*scale+n*layer;
            V u=(x*cosf(t)+y*sinf(t))*w*scale,v=(y*cosf(t)-x*sinf(t))*h*scale;
            auto rim=[&](int j){return center+u*cosf(j*PI/5)+v*sinf(j*PI/5);};
            for(int i=0;i<10;i++)m.tri(center,rim(i),rim(i+1),c,-1);
        };
        for(int j=0;j<9;j++)
            stroke(sinf(j*4+seed)*.66f,-.94f+.266f*j,.56f,.183f,.21f,j%2?0x9e7b58:0x836b53);
        for(int j=-1;j<=1;j++){
            float a=j*.62f,b=j?-.52f:.36f,t=.35f*sinf(j*4+seed);
            C robe=!j?0x9d452b:j<0?0x3c5164:0x955e28;
            stroke(a,b,.235f,.425f,t,robe);
            stroke(a+.14f,b-.35f,.21f,.47f,t+.47f,robe);
            stroke(a-.16f,b-.29f,.117f,.432f,t-.48f,0xd4af79);
            stroke(a-.27f,b+.16f,.30f,.066f,-.48f+t,0xe2ae78);
            stroke(a+.23f,b+.33f,.33f,.066f,.77f+t,0xd69962);
            stroke(a,b+.446f,.147f,.181f,t,0x57352b);
            stroke(a-.038f,b+.446f,.106f,.144f,t,0xe1a771);
            stroke(a-.076f,b+.469f,.027f,.016f,t,0x512f23);
            stroke(a-.082f,b+.401f,.026f,.013f,t,0x9c4935);
        }
    }
    void mosaic(V p,float w,float h){
        panel(p,X*w,-Z*h,0xdad2bf,.75f);
        for(int i=0;i<6;i++){
            constexpr float d[]={.061f,.115f,.174f,.238f,.459f,.528f};
            border(p+Y*.005f,X*(w-d[i]),Z*(h-d[i]),i==2?.074f:.036f,i<3?0x82452c:ink);
        }
        for(int s:{-1,1}){
            int nx=int((2*w-.66f)/.228f),nz=int((2*h-.66f)/.228f);
            for(int t:{-1,1}){
                V corner=p+X*((w-.703f)*s)+Z*((h-.703f)*t)+Y*.008f;
                for(int k=0;k<8;k++){
                    V a=yawed(X,k*PI/4),b=yawed(Z,k*PI/4);
                    panel(corner+a*.112f,(a+b)*.024f,(b-a)*.024f,k%2?0x5d3526:ink,.75f);
                }
                panel(corner,(X+Z)*.038f,(X-Z)*.038f,0x6d4033,.75f);
            }
            for(int i=0;i<nx;i++){
                V q=p+X*((w-.34f)*(2*i/float(nx)-1))+Z*((h-.34f)*s)+Y*.01f;
                panel(q,(X+Z)*.056f,(X-Z)*.056f,i%3?ochre:ink,.75f);
            }
            for(int i=1;i<nz;i++){
                V q=p+Z*((h-.34f)*(2*i/float(nz)-1))+X*((w-.34f)*s)+Y*.01f;
                panel(q,(X+Z)*.056f,(X-Z)*.056f,i%3?ochre:ink,.75f);
            }
        }
    }
    void post(V p,float h,bool ornate=true){
        m.box(p+Y*.146f,{.593f,.29f,.593f},slate,.75f);
        turn(p,.283f,.164f,.334f,.231f,basalt,.75f,8);
        turn(p,.425f,h-.913f,.219f,.219f,basalt,.75f,16);
        for(float y:{.47f,.521f,h-.569f,h-.509f})turn(p,y,.034f,.232f,.238f,gold,.25f,16);
        float low=ornate?.63f:1.37f;
        turn(p,low-.079f,.074f,.236f,.236f,old,.25f,16);
        turn(p,low-.132f,.058f,.228f,.243f,basalt,.75f,16);
        int count=std::max(1,int((h-low-.54f)/.371f));
        for(int i=0;i<count;i++){
            for(int j=0;j<8;j++){
                float a=j*PI/4,t=low+i*(h-low-.54f)/count;
                auto corner=[&](float u,float v){
                    return p+yawed(X*.223f,a+u*PI/4)+Y*(t+v*(h-low-.54f)/count);
                };
                V k=corner(.5f,.5f);
                for(int u:{0,1})for(int v:{0,1}){
                    V j=corner(u,v),d=k-j;
                    V normal=norm(yawed(X,a+PI*.125f));
                    V out=normal*.005f,w=norm(cross(d,normal))*.014f;
                    m.quad(j-w,j+w,k+w,k-w,0xc2a267,.25f);
                    m.quad(j-w*.32f+out,j+w*.32f+out,k+w*.32f+out,k-w*.32f+out,0xf4d898,.25f);
                }
                V c=corner(0,.52f);
                V side=yawed(Z,a)*.021f;
                panel(c,side+Y*.024f,side-Y*.024f,0x88734b,.25f);
            }
        }
        turn(p,h-.48f,.286f,.223f,.34f,amber);
        for(int j=0;j<10;j++){
            V d=yawed(X,j*PI*.2f),a=p+d*.219f+Y*(h-.49f);
            V b=p+d*.374f+Y*(h-.209f),t=cross(d,Y)*.092f;
            V q=lerp(a,b,.55f)+d*.063f;
            m.quad(a,q-t,b,q,gold,.25f);m.quad(a,q,b,q+t,gleam,.25f);
            leaf(a,b-a,t,d*.071f);
            m.sphere(b,{.041f,.044f,.041f},6,4,amber,.25f);
        }
        m.box(p+Y*(h-.143f),{.76f,.135f,.76f},basalt,.75f);
        for(int j=0;j<4;j++){
            V dir=yawed(X,j*PI/2),side=cross(dir,Y);
            for(int k=-4;k<=4;k++)
                rosette(p+Y*(h-.147f)+dir*.387f+side*(k*.081f),side,Y,.033f,5);
        }
        m.box(p+Y*(h-.047f),{.81f,.062f,.81f},gold,.25f);
    }
    void ironwork(V a,V b,int count){
        rule(a+Y*.142f,b+Y*.142f,.026f,0x29231e,0);
        rule(a+Y*.852f,b+Y*.852f,.031f,0x29231e,0);
        rule(a+Y*.923f,b+Y*.923f,.033f,0x302219,.25f);
        rule(a+Y*.958f,b+Y*.958f,.057f,0x6d3220,.5f);
        rule(a+Y*.989f,b+Y*.989f,.036f,0x804124,.5f);
        V step=(b-a)/float(count);
        for(int i=0;i<=count;i++){
            V p=a+step*i;
            rule(p,p+Y*.96f,.019f,0x201f1a,0);
            turn(p,0,.064f,.041f,.029f,bronze);
            if(i==count)break;
            V center=p+step*.5f;
            rule(center+Y*.135f,center+Y*.843f,.013f,ink,0);
            // Forged C-scrolls with short folded leaves. The pitch of the
            // balustrade follows the rake of each individual flight.
            for(float y:{.19f,.494f})for(int s:{-1,1}){
                V root=center+Y*y;
                auto curl=[&](float u){
                    float t=u*PI*1.55f,r=1-.643f*u;
                    return root+step*(s*(.211f-.211f*r*cosf(t)))+
                        Y*(.271f*u+.081f*r*sinf(t));
                };
                for(int k=0;k<8;k++){
                    V l=curl(k/8.f),q=curl((k+1)/8.f);
                    V w=norm(cross(q-l,X))*.007f;
                    V z=X*.006f;
                    m.quad(l+w+z,l-w+z,q-w+z,q+w+z,0x261f18);
                    m.quad(l+w-z,l-w-z,q-w-z,q+w-z,0x261f18);
                    m.quad(l+w+z,l+w-z,q+w-z,q+w+z,bronze);
                }
                V bud=curl(1);
                leaf(bud,Y*.043f-step*(s*.096f),step*.052f,X*.021f,old,bronze);
                leaf(curl(.45f),step*(s*.131f)+Y*.033f,Y*.018f,X*.017f,basalt,bronze);
            }
            turn(center,.442f,.058f,.024f,.019f,old,.25f,6);
        }
    }
    void run(float z,float y,float x,int dir){
        for(int i=0;i<18;i++){
            V p{x,y+.16f*(i+1),z+dir*(.32f*i+.16f)};
            m.box(p-Y*.171f,{4.28f,.338f,.326f},0xcbb895,.75f);
            m.box(p-Y*.025f-Z*(dir*.016f),{4.32f,.05f,.358f},i%4?stone:ivory,.75f);
            rule(p-Y*.061f-Z*(dir*.173f)-X*2.14f,p-Y*.061f-Z*(dir*.173f)+X*2.14f,.014f,0xad9470,.75f);
        }
        V a{x-dir*2.09f,y,z},b=a+V{0,2.88f,5.76f*dir};
        // Solid soffit beneath each flight, with a bronze cornice along the open edge.
        V center=lerp(a,b,.5f)+X*(2.09f*dir)-Y*.266f;
        V longAxis=(b-a)*.5f;
        V shortAxis=norm(cross(longAxis,X))*(dir*.132f);
        m.prism(center,X*2.134f,shortAxis,longAxis,stone,.75f);
        for(int k:{-1,1}){
            V p=center+X*(k*1.961f)-Y*.16f;
            rule(p-longAxis,p+longAxis,.058f,amber);
        }
        ironwork(a,b,18);
        if(dir>0){
            V origin=lerp(a,b,.5f)-Y*3.228f;
            tracery(origin,Z,2.799f,2.794f,.5f);
            for(int k:{-1,1}){
                V start=origin+(Z+Y*.5f)*(k*2.799f);
                V socket=start-X*.317f+Z*(.082f*k);
                rule(start,socket,.116f,basalt,.75f);
                rule(start,socket-Y*.453f,.083f,basalt,.75f);
                turn(socket,-.123f,.216f,.251f,.249f,basalt,.75f,12);
                turn(socket,-.136f,.039f,.257f,.257f,0xcaaf6b,.25f,12);
            }
        }
        rule(a-Y*.16f,b-Y*.16f,.358f,basalt,.75f);
        for(int t:{-1,1})for(int j:{-1,1}){
            V offset=X*(t*.181f)+Y*(.128f*j-.15f);
            rule(a+offset,b+offset,.022f,0xd9b978);
        }
        V q=a+X*(4.16f*dir);
        rule(q+Y*.86f,q+(b-a)+Y*.86f,.056f,oak,.5f);
        for(int i=0;i<=4;i++){
            V p=q+Y*.86f+(b-a)*(i/4.f);
            rule(p,p+X*(dir*.211f)-Y*.124f,.034f,amber);
        }
    }
    // Folded iron frame. The face, inner lip and rear rebate all follow
    // the same path, so the ribs retain their depth from either flight.
    void moulding(V a,V b,V axis,V normal,float width,float depth){
        V x=axis*width,z=normal*depth;
        auto band=[&](V u,V v,C c,float tag=.75f){
            m.quad(a+u,b+u,b+v,a+v,c,tag);
        };
        for(int s:{-1,1}){
            V n=z*s;
            band(n-x*.62f,n+x*.62f,0x352f28);
            for(int t:{-1,1}){
                V d=x*t;
                band(n+d*.62f,n*1.07f+d*.79f,0xd1b573,.25f);
                band(n*1.07f+d*.79f,n*.77f+d,0x796242,.25f);
                band(n*.77f+d,d,0x443d37);
            }
        }
    }
    void tracery(V p,V axis,float r,float h,float slope=0){
        V n=cross(axis,Y);
        auto at=[&](float u,float v){return p+axis*u+Y*(v+u*slope);};
        auto line=[&](V a,V b,float w,float d){
            V side=norm(cross(b-a,n));
            V pad=norm(b-a)*.012f;
            moulding(a-pad,b+pad,side,n,w,d);
        };
        for(int s:{-1,1}){
            auto point=[&](float t){
                return at(s*r*span(t),h*rise(t));
            };
            for(int j=0;j<20;j++)line(point(j/20.f),point((j+1)/20.f),.101f,.104f);
            V edge=at(s*r,0);
            line(edge,at(s*r,h+.1f),.079f,.094f);
            // Open spandrels with one pierced roundel in each corner.
            float radius=std::min(r*.185f,h*.145f);
            auto ring=[&](int i){
                float a=i*PI/14;
                return at(s*(r-radius-.11f)+cosf(a)*radius,
                          h-radius-.03f+sinf(a)*radius);
            };
            for(int j=0;j<28;j++)line(ring(j),ring(j+1),.052f,.082f);
        }
        line(at(-r-.084f,h+.109f),at(r+.084f,h+.109f),.149f,.138f);
    }
    void corbel(V p,V axis){
        V n=cross(axis,Y);
        m.prism(p-Y*.059f,axis*.229f,Y*.061f,n*.208f,basalt,.75f);
        m.prism(p-Y*.118f,axis*.241f,Y*.021f,n*.223f,0xceae69,.25f);
        turn(p,-.37f,.243f,.057f,.204f,basalt,.75f,8);
        for(int k=-2;k<=2;k++){
            V d=n*cosf(k*.55f)+axis*sinf(k*.55f);
            leaf(p-Y*.344f+d*.073f,Y*.18f+d*.094f,cross(d,Y)*.048f,d*.041f,amber,bronze);
        }
    }
    void window(V p,V axis){
        V n=cross(axis,Y);
        auto pos=[&](float x,float y,float d){return p+axis*x+Y*y+n*d;};
        auto lead=[&](V a,V b,float w,C c){
            V edge=norm(cross(n,b-a))*(w*.5f);
            m.quad(a+edge,b+edge,b-edge,a-edge,c);
        };
        // A narrow wooden sash separates the cool, veiled lower lights
        // from the brighter pointed head. Lead strips end at the rebate.
        constexpr C pane[]={0x798398,0x9eafbf,0x9099b1,0x7687a7,0xc0bca9,0x9494ac};
        constexpr C jamb=0x42241d;
        panel(p+Y*1.66f,axis*1.04f,Y*1.66f,0x748798,1.5f);
        for(int i=-4;i<=4;i++)for(int j=1;j<=14;j++){
            V q=pos(i*.222f,j*.221f,.016f);
            if(i!=-4&&i!=4&&j!=1&&j!=14){
                panel(q,(axis+Y)*.107f,(Y-axis)*.107f,pane[(i+6+j*5)%6],1.5f);
            }
            if((i+5)%3==1&&j%3==1){
                V center=q+n*.018f;
                panel(center,(axis+Y)*.039f,(Y-axis)*.039f,0x4e4c5e);
                rosette(center+n*.006f,axis,Y,.036f,4);
            }
        }
        for(int s:{-1,1}){
            for(int j=-5;j<21;j++){
                float y=.221f*j;
                float a=std::max(-1.032f,-y),b=std::min(1.032f,3.32f-y);
                if(a<b)lead(pos(a*s,y+a,.029f),pos(b*s,y+b,.029f),.013f,0x292535);
            }
            V a=pos(s*1.05f,0,.068f);
            rule(a,a+Y*3.36f,.129f,jamb,.5f);
            rule(a+axis*(s*.148f),a+axis*(s*.148f)+Y*3.36f,.096f,0x91744d,.75f);
            rule(a+axis*(s*.214f),a+axis*(s*.214f)+Y*3.36f,.043f,0xe1bc78);
            for(int j=0;j<16;j++){
                auto arc=[&](int k,float r,float d){
                    float t=k/16.f;
                    return pos(s*(1.05f+r)*span(t),3.32f+(1.43f+r)*rise(t),d);
                };
                V u=arc(j,0,.056f),v=arc(j+1,0,.056f);
                m.tri(pos(0,3.32f,.031f),u,v,j%3?0xc4ecfc:0xc3e6f0,1.5f);
                rule(u,v,.131f,jamb,.5f);
                V l=arc(j,.168f,.061f),k=arc(j+1,.168f,.061f);
                m.quad(u,v,k,l,0x8d704d,.75f);
                rule(l,k,.071f,0xd9b974);
                if(j%3==1)
                    lead(pos(0,3.324f,.076f),arc(j,0,.076f),.011f,0x615140);
            }
        }
        for(int i=0;i<=4;i++){
            float y=.83f*i;
            rule(pos(-1.05f,y,.066f),pos(1.05f,y,.066f),i==4?.146f:i==0?.115f:.043f,jamb,.5f);
            if(i==4)rule(pos(-1.05f,y-.076f,.093f),pos(1.05f,y-.076f,.093f),.025f,amber);
        }
        m.prism(p-Y*.07f+n*.088f,axis*1.26f,Y*.068f,n*.123f,0xb19777,.75f);
        rule(pos(-1.26f,-.015f,.184f),pos(1.26f,-.015f,.184f),.056f,stone,.75f);
    }
    void entry(V p,V x){
        V n=cross(x,Y);
        auto at=[&](float a,float b,float d){return p+x*a+Y*b+n*d;};
        // Deep walnut case, separate jamb rebates, raised oak kick panels.
        m.prism(at(0,1.614f,.041f),x*1.123f,Y*1.614f,n*.079f,0x3d261d,.5f);
        for(int s:{-1,1}){
            float u=s*.505f;
            V leafCenter=at(u,1.53f,.131f);
            m.prism(leafCenter,x*.486f,Y*1.522f,n*.046f,0x805032,.5f);
            V kick=at(u,.539f,.183f);
            panel(kick,x*.376f,Y*.401f,0x583223,.5f);
            border(kick+n*.018f,x*.375f,Y*.401f,.044f,0xb7824d);
            m.prism(kick+n*.023f,x*.301f,Y*.334f,n*.018f,0x8a5330,.5f);
            V lite=at(u,2.038f,.189f);
            panel(lite,x*.371f,Y*.897f,0xb8c5c9,1.5f);
            border(lite+n*.031f,x*.379f,Y*.911f,.084f,0x502f1b);
            for(int k=0;k<6;k++)for(int j=-1;j<=1;j++){
                V center=lite+x*(j*.224f)+Y*((k-2.5f)*.285f)+n*.031f;
                border(center,x*.107f+Y*.137f,x*.107f-Y*.137f,.012f,bronze);
                rosette(center+n*.013f,x,Y,.043f,6);
            }
            V hand=at(.111f*s,1.119f,.291f);
            for(float y:{-.115f,.115f})rule(hand+Y*y-n*.112f,hand+Y*y,.026f,gold);
            rule(hand-Y*.129f,hand+Y*.129f,.027f,amber);
            V base=at(s*1.151f,0,.154f);
            m.prism(base+Y*1.573f,x*.131f,Y*1.573f,n*.105f,oak,.5f);
            for(float u:{-.092f,.027f,.111f}){
                V a=base+x*u+n*.108f;
                rule(a,a+Y*3.18f,.043f,u>0?0xa96d3b:0x532e19,.5f);
            }
            corbel(base+Y*3.128f,x);
            for(int j=0;j<20;j++){
                auto pt=[&](int k){
                    float t=k/20.f;
                    return at(s*1.116f*span(t),3.174f+1.221f*rise(t),.159f);
                };
                V a=pt(j),b=pt(j+1);
                m.tri(at(0,3.174f,.145f),a,b,0x9aabbc,1.5f);
                rule(a,b,.162f,oak,.5f);
                if(j%3==0)rule(at(0,3.174f,.24f),a+n*.076f,.019f,bronze);
                V out=norm(cross(b-a,n))*s;
                auto outer=[&](int k){
                    float t=k/20.f;
                    return at(s*1.322f*span(t),3.174f+1.427f*rise(t),.17f);
                };
                moulding(outer(j),outer(j+1),out,n,.087f,.086f);
            }
        }
        rule(at(-1.267f,3.141f,.231f),at(1.267f,3.141f,.231f),.144f,oak,.5f);
        rosette(at(0,4.602f,.271f),x,Y,.092f,8);
    }
    void joints(V p,V x,V n,float width,float height){
        // Thin paired strokes in the limewash following the ashlar courses.
        // Flat pigment keeps the joints from casting heavy raised shadows.
        constexpr float length=1.146f,rise=.524f;
        for(int j=0;j*rise<height;j++){
            V row=p+Y*(j*rise)+n*.003f;
            V mid=row+x*(width*.5f);
            panel(mid,x*(width*.5f),Y*.012f,0xd6c395);
            panel(mid+n*.001f,x*(width*.5f),Y*.004f,0xbfaa7a);
            panel(mid+n*.001f+Y*.013f,x*(width*.5f),Y*.003f,0xf2deaa);
            for(float a=j%2?.5f*length:length;a<width;a+=length){
                V c=row+x*a+Y*(.5f*rise);
                panel(c,x*.011f,Y*(.5f*rise-.013f),0xd6c395);
                panel(c+n*.001f,x*.004f,Y*(.5f*rise-.013f),0xbfaa7a);
                panel(c+n*.001f+x*.013f,x*.003f,Y*(.5f*rise-.013f),0xf2deaa);
            }
        }
    }
    void effigy(V p,V axis,int id){
        V n=cross(axis,Y);
        auto pt=[&](float a,float y,float b){return p+axis*a+Y*y+n*b;};
        m.prism(p-Y*.104f-n*.137f,axis*.239f,Y*.114f,n*.225f,basalt,.75f);
        turn(p,-.21f,.20f,.19f,.402f,old);
        turn(p,-.02f,.127f,.415f,.397f,gold);
        C tunic=id%2?0x7b3d31:0x36546a;
        turn(p,.103f,.85f,.273f,.142f,tunic,.5f);
        turn(p,.94f,.43f,.146f,.239f,tunic,.5f);
        turn(p,.982f,.064f,.176f,.17f,gold);
        turn(p,1.37f,.132f,.225f,.091f,amber);
        m.sphere(pt(.015f,1.61f,0),{.132f,.193f,.14f},9,6,0xc08b5e,.5f);
        turn(p,1.74f,.105f,.16f,.136f,gold);
        for(int j=0;j<7;j++){
            V d=yawed(n,(j-3)*PI/11);
            V c=p+d*.168f+Y*.991f;
            leaf(c,Y*.347f+d*.052f,cross(d,Y)*.046f,d*.037f,amber,old);
            V b=p+d*.284f+Y*.137f;
            m.tri(b-cross(d,Y)*.037f,b+cross(d,Y)*.037f,c,0x3e2d23,.5f);
        }
        for(int t:{-1,1}){
            m.sphere(pt(t*.049f,1.64f,.134f),{.018f,.007f,.016f},5,3,0x4a2f22,.5f);
            m.sphere(pt(t*.112f,1.605f,-.031f),{.053f,.115f,.077f},6,4,0x603b27,.5f);
        }
        m.sphere(pt(.001f,1.596f,.144f),{.021f,.041f,.021f},6,4,0xbf8b5f,.5f);
        m.sphere(pt(.004f,1.547f,.127f),{.032f,.008f,.014f},5,3,0x915642,.5f);
        for(int j=-3;j<=3;j++){
            m.tri(pt(j*.058f,.134f,.218f),pt(j*.058f+.033f,.139f,.227f),pt(.025f*j,.943f,.12f),old,.25f);
        }
        for(int s:{-1,1}){
            V a=pt(s*.168f,1.35f,0),b=pt(s*.265f,1.084f,.044f),c=pt(s*(s>0?.221f:.031f),s>0?1.29f:1.07f,.271f);
            m.rod(a,b,.073f,7,tunic,.5f);m.rod(b,c,.057f,7,amber,.25f);
            m.sphere(c,{.058f,.072f,.06f},6,4,0xbb8253,.5f);
        }
        rule(pt(.229f,.134f,.276f),pt(.229f,1.84f,.276f),.024f);
        rosette(pt(.229f,1.875f,.276f),axis,Y,.127f);
    }
    void walls(){
        for(int s:{-1,1}){
            float x=s<0?-2.381f:7.176f;
            V axis=Z*float(s),n=-X*float(s);
            m.box({x+.215f*s,7.74f,0},{.43f,17.72f,24.16f},0xe7dcb4);
            joints({x,.0f,-12.f},Z,n,24,16.17f);
            rule({x,.16f,-12.f},{x,.16f,12.f},.233f,0xb9a175,.75f);
            for(int j=0;j<4;j++){
                float z=-9+6*j;
                window({x-.042f*s,s<0?7.22f-j*1.56f:7.75f,z},axis);
                if(s==1)window({x-.042f*s,1.11f,z},axis);
                V p{x-.177f*s,11.71f,z};
                tracery(p,axis,2.82f,3.96f);
                corbel(p+axis*2.82f,axis);
                corbel(p-axis*2.82f,axis);
                if(j<3){
                    V a{x-.22f*s,11.61f,z+3};
                    turn(a,-.38f,.33f,.078f,.341f,amber);
                    turn(a,-.057f,.16f,.357f,.357f,basalt);
                    effigy(a+n*.067f-Y*2.33f,axis,j+s);
                }
            }
            V dir=s>0?-X:X;
            float z=12.03f*s;
            m.box({2.39f,7.93f,z+s*.211f},{9.61f,17.62f,.43f},wall);
            V p{0,s>0?0.f:5.76f,z-.078f*s};
            joints({-2.381f,0,z-.004f*s},X,-Z*s,9.55f,16.17f);
            entry(p,dir);
            for(int j=0;j<2;j++){
                V a{j*4.8f,11.71f,z-.11f*s};
                tracery(a,dir,2.21f,3.91f);
                for(int h:{-1,1})corbel(a+dir*(h*2.21f),dir);
                V t=a+Y*1.118f-Z*(s*.089f);
                m.prism(t+Z*(s*.054f),dir*1.394f,Y*1.164f,Z*.052f,0x42301f,.5f);
                panel(t,dir*1.29f,Y*1.06f,0x60492f,-1);
                border(t,dir*1.29f,Y*1.06f,.119f);
                border(t-Z*(s*.027f),dir*1.18f,Y*.94f,.039f,amber);
                painting(t-Z*(s*.022f),dir,Y,.673f,s*12+j);
            }
            window({4.76f,6.27f,z-.053f*s},dir);
            if(s>0)window({0,6.71f,z-.057f*s},dir);
        }
    }
    void vaults(){
        m.box({2.4f,16.18f,0},{9.71f,.81f,24.3f},wall);
        for(int j=0;j<5;j++){
            float z=-12+6*j;
            for(int k=0;k<2;k++){
                V p{4.8f*k,11.71f,z};
                if(j>0&&j<4)tracery(p,X,2.205f,3.92f);
                if(j==4)continue;
                V top=p+Y*3.973f+Z*3;
                if(k==0&&j!=0){
                    float h=5.15f+.51f*j;
                    pendant(top,h*.73f);
                }
            }
        }
    }
    void buildRoom(){
        run(7,0,0,-1);run(-1.24f,2.88f,0,-1);
        run(-7,5.76f,4.8f,1);run(1.24f,8.64f,4.8f,1);
        m.box({2.4f,-.175f,0},{9.59f,.342f,24.21f},stone,.75f);
        mosaic({0,.001f,9.5f},2.34f,2.48f);
        mosaic({4.8f,.001f,0},2.21f,11.81f);
        m.box({0,2.765f,0},{4.54f,.224f,2.48f},stone,.75f);
        mosaic({0,2.88f,0},2.23f,1.215f);
        m.box({2.4f,5.615f,-9.5f},{9.56f,.284f,5},stone,.75f);
        mosaic({2.4f,5.76f,-9.5f},4.72f,2.44f);
        m.box({4.8f,8.516f,0},{4.58f,.243f,2.48f},stone,.75f);
        mosaic({4.8f,8.64f,0},2.23f,1.2f);
        m.box({4.8f,11.38f,9.5f},{4.71f,.277f,5},stone,.75f);
        mosaic({4.8f,11.52f,9.5f},2.23f,2.39f);
        ironwork({2.09f,2.88f,1.24f},{2.09f,2.88f,-1.24f},7);
        ironwork({2.71f,8.64f,-1.24f},{2.71f,8.64f,1.24f},7);
        for(float z:{-7.f,-1.24f,1.24f,7.f}){
            float y=z>5?0.f:z< -5?5.76f:2.88f;
            post({2.395f,y,z},11.71f-y,false);
            if(y>0)turn({2.395f,0,z},0,y,.19f,.19f,basalt,.75f,10);
        }
        // The lower arch spans the landing. Its spring and the tie above
        // meet the iron shaft, and the other end bears on a wall corbel.
        V landing{.086f,9.282f,-7.f};
        tracery(landing,X,2.291f,2.247f);
        corbel(landing-X*2.291f,-Z);
        V joint{2.395f,9.282f,-7.f};
        for(float h:{-.227f,-.084f,.041f})
            turn(joint,h,.048f,.263f,.272f,h<-.09f?old:gold,.25f,12);
        m.box(joint-Y*.025f,{.571f,.121f,.571f},basalt,.75f);
        m.box(joint-Y*.09f,{.59f,.037f,.59f},0xe6d799,.25f);
        for(int k=0;k<12;k++){
            V d=yawed(X,k*PI/6);
            leaf(joint+d*.221f-Y*.253f,Y*.144f+d*.042f,cross(d,Y)*.049f,d*.043f);
        }
        // Landing trimmer and paired arches under the intermediate platform.
        tracery({2.697f,6.774f,0},Z,1.187f,1.509f);
        rule({2.697f,8.477f,-1.24f},{2.697f,8.477f,1.24f},.297f,basalt,.75f);
        for(float y:{8.376f,8.574f})
            rule({2.543f,y,-1.24f},{2.543f,y,1.24f},.024f,0xe5ce97);
        for(int side:{-1,1}){
            V c{2.697f,6.774f,1.187f*side};
            rule(c,c-X*.323f,.153f,basalt,.75f);
        }
        // Longitudinal tracery follows the actual bay spacing of the posts.
        constexpr float edges[]={-11.97f,-7.f,-1.24f,1.24f,7.f,11.97f};
        for(int j=0;j<5;j++){
            float span=(edges[j+1]-edges[j])*.5f;
            tracery({2.394f,11.71f,edges[j]+span},Z,span-.09f,3.93f);
        }
        for(float z:{-9.f,-3.f,3.f,9.f}){
            for(int j=0;j<2;j++)groin({j*4.8f,11.71f,z-3},X,Z*6,-2.39f,2.39f,-2.39f,2.39f,3.85f,.102f);
        }
        walls();vaults();
    }
};
inline void build(Mesh& m){Gallery g{{m}};g.buildRoom();}
}
