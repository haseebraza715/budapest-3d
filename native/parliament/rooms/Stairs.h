#pragma once
#include "Geometry.h"

// Grand Stairway. +z looks down to the entry, -z towards the dome hall.
// Photo study: Zairon, Budapest Parlament Innen Große Stiege 1–7.
namespace scene::stairs {
constexpr C pale=0xe3c99c,ivory=0xf0dfc4,ochre=0xaa7140,gold=0xe1aa40,
    gleam=0xffda72,old=0x94612f,plum=0x4e3038,ink=0x343332,red=0x840e29,
    oak=0x582d21,amber=0xbc8140,rose=0xcc997d,slate=0x454039;
constexpr V Y{0,1,0},X{1,0,0},Z{0,0,1};
struct Hall {
    Mesh& m;
    void rule(V a,V b,float w,C c=gold,float tag=.25f){m.beam(a,b,w,c,tag);}
    void panel(V p,V u,V v,C c,float tag=0){
        m.quad(p-u-v,p+u-v,p+u+v,p-u+v,c,tag);
    }
    void border(V p,V u,V v,float w,C c=gold){
        for(int s:{-1,1}){
            rule(p+u*s-v,p+u*s+v,w,c);
            rule(p+v*s-u,p+v*s+u,w,c);
        }
    }
    void rosette(V p,V x,V y,float r,int n=8){
        V normal=norm(cross(x,y));
        auto at=[&](float t){return x*cosf(t)+y*sinf(t);};
        for(int i=0;i<n;i++){
            float a=2*PI*i/n;
            V d=at(a),l=at(a-PI/n),q=at(a+PI/n),b=p+d*r;
            V mid=p+d*(.55f*r)+normal*(r*.17f);
            m.quad(p,p+l*(r*.43f),b,mid,i%2?gold:gleam,.25f);
            m.quad(p,mid,b,p+q*(r*.43f),i%2?old:amber,.25f);
        }
    }
    void turn(V p,float y,float h,float r,float R,C c=gold,float tag=.25f,int n=10){
        m.cyl(p+Y*y,r,R,h,n,c,tag);
    }
    void lamp(V p,float scale){
        auto shaft=[&](float a,float b,float r,float R,C c){
            turn(p,a*scale,(b-a)*scale,r*scale,R*scale,c);
        };
        shaft(0,.16f,.32f,.28f,old);shaft(.16f,.33f,.26f,.15f,gold);
        shaft(.33f,.62f,.13f,.075f,amber);shaft(.62f,2.01f,.069f,.055f,gold);
        shaft(1.97f,2.16f,.078f,.182f,old);shaft(2.16f,2.25f,.19f,.115f,gleam);
        shaft(2.25f,2.94f,.099f,.04f,amber);
        for(float h:{.48f,.68f,1.91f,2.37f})
            m.sphere(p+Y*(h*scale),V{.098f,.091f,.098f}*scale,8,4,gleam,.25f);
        for(int j=0;j<7;j++){
            V d=yawed(X,j*PI/3);
            float r=j==6?0:j%2?.43f:.62f,h=j==6?3.08f:j%2?2.79f:2.55f;
            V q=p+(Y*h+d*r)*scale;
            if(j<6){
                V k=p+(Y*2.13f+d*r*.61f)*scale;
                rule(p+Y*(2.24f*scale),k,.047f*scale,old);
                rule(k,q-Y*(.17f*scale),.041f*scale,gleam);
                rule(k,p+(d*r*.24f+Y*2.44f)*scale,.026f*scale);
            }
            turn(q,-.228f*scale,.125f*scale,.036f*scale,.103f*scale,amber);
            m.sphere(q,V{.124f,.162f,.124f}*scale,8,5,0xffedcd,3.5f);
        }
    }
    // Candelabra and suspended brass lanterns have different silhouettes.
    // Open hoops and curved branches carry individual porcelain diffusers.
    void hoop(V p,float r,float thickness,int count,C c){
        for(int j=0;j<count;j++){
            V a=yawed(X,2*PI*j/count),b=yawed(X,2*PI*(j+1)/count);
            V y=Y*(thickness*.5f);
            m.quad(p+a*r-y,p+b*r-y,p+b*r+y,p+a*r+y,c,.25f);
            m.quad(p+a*r-y,p+b*r-y,p+b*(r-thickness)-y,p+a*(r-thickness)-y,old,.25f);
            m.quad(p+a*r+y,p+b*r+y,p+b*(r-thickness)+y,p+a*(r-thickness)+y,gleam,.25f);
        }
    }
    void globe(V q,float r,bool hangs,float power){
        float sign=hangs?-1.f:1.f;
        V neck=q+Y*(sign*.48f*r),tip=q+Y*(sign*1.23f*r);
        turn(q,hangs?-.41f*r:0,.41f*r,(hangs?.73f:.34f)*r,(hangs?.34f:.73f)*r,old,.25f,7);
        m.sphere(tip,{r,1.21f*r,r},8,5,0xfff6ed,power);
        for(int j=0;j<8;j++){
            V d=yawed(X,j*PI/4),u=yawed(X,(j+1)*PI/4);
            m.tri(neck+d*(r*.74f),neck+u*(r*.74f),q+Y*(sign*.14f*r)+(d+u)*(.22f*r),gold,.25f);
        }
    }
    void standard(V p){
        turn(p,0,.104f,.288f,.34f,old);
        turn(p,.104f,.069f,.324f,.318f,gleam);
        turn(p,.173f,.209f,.305f,.154f,old);
        turn(p,.38f,.22f,.143f,.088f,amber);
        turn(p,.59f,1.824f,.073f,.049f,old,.25f,12);
        for(float t:{.21f,.56f,.71f,1.97f,2.22f}){
            float r=t<.3f?.276f:.117f;
            turn(p,t,.057f,r,r*.84f,gleam);
            turn(p,t-.072f,.072f,r*.52f,r,amber);
        }
        for(int j=0;j<10;j++){
            V d=yawed(X,j*PI/5),x=cross(Y,d);
            leaf(p+d*.308f+Y*.147f,Y*.344f-d*.158f,x*.09f,d*.081f);
            if(j%2)rule(p+d*.071f+Y*.61f,p+d*.047f+Y*2.176f,.023f,gleam);
        }
        turn(p,2.2f,.227f,.123f,.184f,gold);
        turn(p,2.425f,.426f,.141f,.032f,amber);
        hoop(p+Y*2.393f,.418f,.087f,16,gold);
        hoop(p+Y*2.271f,.303f,.035f,12,old);
        for(int j=0;j<10;j++){
            V d=yawed(X,j*PI/5),x=cross(Y,d);
            bool low=(j%2)!=0;
            V q=p+Y*(low?2.397f:2.628f)+d*(low?.593f:.408f);
            auto branch=[&](float t){
                return lerp(p+Y*2.262f,q,t)-Y*(.169f*sinf(PI*t))+d*(.087f*sinf(PI*t));
            };
            for(int k=0;k<5;k++)rule(branch(k/5.f),branch((k+1)/5.f),.036f,k%2?gold:old);
            leaf(branch(.56f),Y*.21f+d*.107f,x*.047f,d*.06f);
            leaf(p+d*.407f+Y*2.327f,Y*.124f,x*.101f,d*.036f);
            if(!low){
                for(int k=0;k<4;k++){
                    auto arc=[&](float t){return p+Y*(2.426f+.283f*sinf(t*PI/2))+d*(.398f*cosf(t*PI/2));};
                    rule(arc(k*.25f),arc((k+1)*.25f),.017f,old);
                }
            }
            globe(q,low?.085f:.106f,false,low?1.75f:2.5f);
        }
        globe(p+Y*2.822f,.141f,false,3.25f);
    }
    void pendant(V center,float length){
        V p=center-Y*length;
        rule(center,p+Y*.914f,.029f,0x35251a);
        turn(p,0,1.08f,.062f,.027f,old);
        turn(p,.179f,.257f,.219f,.112f,amber);
        turn(p,.739f,.221f,.112f,.047f,gold);
        for(float y:{.062f,.23f,.604f}){
            float r=y>.5f?.269f:.394f;
            hoop(p+Y*y,r,.064f,16,amber);
        }
        for(int j=0;j<8;j++){
            V d=yawed(X,j*PI/4);
            auto arm=[&](float t){return p+Y*(t*.912f+.052f)+d*(.369f*(1-t*t));};
            for(int k=0;k<6;k++)rule(arm(k/6.f),arm((k+1)/6.f),.032f,old);
            leaf(arm(.16f),Y*.327f-d*.144f,cross(d,Y)*.095f,d*.083f);
            rule(arm(0),p,.041f,gold);
            if(j%2==0)globe(arm(0),.094f,true,1.75f);
        }
        turn(p,-.121f,.122f,.073f,.133f,amber);
        globe(p-Y*.121f,.133f,true,3.5f);
    }
    void column(V p,float h,bool granite){
        m.box(p+Y*.375f,{1.18f,.75f,1.18f},pale,.75f);
        turn(p,.74f,.16f,.742f,.727f,old,.25f,8);
        turn(p,.9f,.16f,.718f,.49f,gleam,.25f,8);
        turn(p,1.055f,.13f,.535f,.531f,gold);
        turn(p,1.18f,h-2.08f,.49f,.46f,granite?0x503439:ivory,.75f,granite?24:8);
        if(!granite)for(float j=1.86f;j<h-.94f;j+=.62f){
            float r=.493f-.03f*(j-1.18f)/(h-2.08f);
            turn(p,j,.014f,r,r,0xb49a74,.75f,8);
        }
        turn(p,h-.92f,.095f,.485f,.54f,amber);
        turn(p,h-.824f,.5f,.486f,.671f,old);
        for(int j=0;j<16;j++){
            V d=yawed(X,j*PI/8),side=cross(d,Y);
            V a=p+d*.469f+Y*(h-.841f);
            leaf(a,Y*.422f+d*.198f,side*.109f,d*.168f);
            V b=a+Y*.113f+d*.098f;
            for(int t:{-1,1})
                leaf(b,Y*.253f+side*(t*.154f)+d*.131f,side*.063f,d*.084f);
            if(j%2==0){
                V c=p+d*.737f+Y*(h-.418f);
                rosette(c,side,Y,.126f,7);
                m.sphere(c+d*.023f,{.057f,.067f,.057f},6,3,gleam,.25f);
            }
        }
        turn(p,h-.347f,.106f,.73f,.811f,gold,.25f,8);
        m.box(p+Y*(h-.196f),{1.399f,.107f,1.399f},old,.25f);
        for(int j=0;j<4;j++){
            V d=yawed(X,j*PI/2);
            for(int k=-5;k<=5;k++)
                m.box(p+Y*(h-.184f)+d*.723f+cross(d,Y)*(k*.124f),{.072f,.105f,.072f},gold,.25f);
        }
        m.box(p+Y*(h-.061f),{1.546f,.134f,1.546f},gold,.25f);
    }
    // Double archivolt with a recessed enamel band. Local x runs across
    // the portal, n towards the room, t from the spring to the pointed apex.
    void arch(V p,V x,float r,float h,bool web=false){
        V n=cross(x,Y);
        float w=std::min(.62f,r*.227f);
        for(int s:{-1,1}){
            auto pt=[&](float t,float e,float d){
                return p+x*(s*(r+e*w)*(1-t*t))+Y*((h+e*w)*t)+n*d;
            };
            for(int i=0;i<14;i++){
                float a=i/14.f,b=(i+1)/14.f;
                auto strip=[&](float u,float v,float d,C c,float g){
                    V l=pt(a,u,d),k=pt(a,v,d),q=pt(b,v,d),j=pt(b,u,d);
                    if(s>0)m.quad(l,k,q,j,c,g);else m.quad(j,q,k,l,c,g);
                };
                strip(0,1,.011f,old,.25f);strip(.17f,.82f,.035f,slate,0);
                m.quad(pt(a,0,0),pt(a,0,-.66f),pt(b,0,-.66f),pt(b,0,0),ochre,.25f);
                for(float v:{.035f,.15f,.86f,1.f})
                    rule(pt(a,v,.065f),pt(b,v,.065f),v==.15f?.035f:.072f,v>.8f?gold:gleam);
                V u=pt(a,.5f,.082f),v=pt(b,.5f,.082f);
                V l=pt((a+b)/2,.23f,.082f),k=pt((a+b)/2,.78f,.082f);
                m.tri(u,l,k,gold,.25f);m.tri(v,l,k,amber,.25f);
                if(web){
                    V f=pt(a,1,0),g=pt(b,1,0);
                    m.quad(f,g,g+Y*(h+.77f-g.y+p.y),f+Y*(h+.77f-f.y+p.y),ochre);
                }
            }
        }
        rosette(p+Y*(h+.38f*w)+n*.128f,x,Y,w*.33f);
    }
    void glass(V p,V x,float r,float h){
        V n=cross(x,Y);
        panel(p,x*r,Y*h,0xe3e2ce,1.5f);
        for(int j=-2;j<=2;j++)
            rule(p+x*(j*r*.43f)+n*.06f-Y*h,p+x*(j*r*.43f)+n*.06f+Y*h,.055f,ink,0);
        for(int k=-4;k<=4;k++){
            V q=p+Y*(k*h*.23f)+n*.064f;
            rule(q-x*r,q+x*r,.041f,old);
            for(int t:{-1,1}){
                V b=q+x*(r*.79f*t)+Y*.19f;
                panel(b,(x+Y)*.124f,(Y-x)*.124f,k%3?0x976344:0x336575,1.5f);
            }
        }
        border(p+n*.104f,x*r,Y*h,.165f,old);
        for(int s:{-1,1}){
            V b=p+x*(r+.063f)*s+n*.104f;
            turn(b,-h,h*2,.11f,.11f,plum,.75f);
        }
    }
    void rail(V a,V b,int count){
        rule(a+Y*.125f,b+Y*.125f,.243f,pale,.75f);
        rule(a+Y*.238f,b+Y*.238f,.071f,gold);
        rule(a+Y*.956f,b+Y*.956f,.153f,ivory,.75f);
        rule(a+Y*1.04f,b+Y*1.04f,.095f,amber);
        for(int j=0;j<count;j++){
            V p=lerp(a,b,(j+.5f)/count);
            turn(p,.214f,.084f,.09f,.065f,gold,.25f,6);
            turn(p,.298f,.486f,.062f,.056f,0x6a4241,.75f,8);
            turn(p,.782f,.11f,.061f,.085f,gleam,.25f,6);
        }
    }
    void pedestal(V p,bool lit){
        m.box(p+Y*.526f,{.71f,1.06f,.71f},pale,.75f);
        for(float y:{.08f,.21f,.878f,1.066f})
            m.box(p+Y*y,{.797f,.09f,.797f},y>.9f?gold:amber,.25f);
        if(lit)standard(p+Y*1.116f);
    }
    // A folded leaf with a raised midrib and a turned-back point.
    void leaf(V base,V stem,V side,V out,C light=gold,C dark=old){
        V a=base+stem*.38f,b=base+stem*.73f+out*.51f;
        V u=a+out*.58f,v=b+out*.73f,tip=base+stem+out*.27f;
        for(int i:{-1,1}){
            V l=a+side*i,r=b+side*(.81f*i);
            m.tri(base,l,u,i>0?light:dark,.25f);
            m.quad(l,r,v,u,i>0?gleam:amber,.25f);
            m.tri(r,tip,v,i>0?dark:light,.25f);
        }
    }
    // A two-centred pointed arch. Each course is swept continuously
    // around the intrados, including the underside and return mouldings.
    static float span(float t){return (cosf(1.21f*t)-cosf(1.21f))/(1-cosf(1.21f));}
    static float rise(float t){return sinf(1.21f*t)/sinf(1.21f);}
    void arcade(V p,V x,float r,float h,float w,float depth,bool web=false){
        V n=cross(x,Y);
        struct Course{float u,d; C c;};
        const Course courses[]={
            {1,-depth,0x654730},{.08f,-depth,old},{0,-depth+.041f,amber},
            {0,-depth*.81f,0x574533},{0,-depth*.24f,amber},{0,-.034f,gold},
            {.077f,.032f,gleam},{.125f,.034f,old},{.215f,-.043f,0x452c23},
            {.304f,-.039f,amber},{.36f,.019f,gold},{.398f,.019f,0x5d432a},
            {.452f,0,0x514936},{.799f,0,old},{.844f,.034f,gold},{.917f,.034f,amber},
            {1,0,0x63442e},{1,-depth,old}};
        for(int s:{-1,1}){
            auto pt=[&](float t,float u,float d){
                return p+x*(s*(r+u*w)*span(t))+Y*((h+u*w)*rise(t))+n*d;
            };
            for(int i=0;i<14;i++){
                float a=i/14.f,b=(i+1)/14.f,t=(a+b)*.5f;
                for(size_t k=0;k+1<std::size(courses);k++){
                    auto l=courses[k],j=courses[k+1];
                    m.quad(pt(a,l.u,l.d),pt(b,l.u,l.d),pt(b,j.u,j.d),pt(a,j.u,j.d),
                           l.c,k==0||k==3||k==12||k==16?0:.25f);
                }
                // Paired gilt leaves in the dark reveal and the front frieze.
                V d=norm(pt(b,.62f,0)-pt(a,.62f,0));
                V q=norm(cross(d,n));
                V mid=pt(t,.625f,.008f);
                for(int j:{-1,1}){
                    V edge=mid+d*(j*.126f);
                    m.tri(mid,edge+q*(w*.109f),edge-q*(w*.109f),amber,.25f);
                    V start=pt(t,0,-depth*.515f)-q*(.015f*s);
                    V end=start+d*(j*.112f);
                    m.tri(start,end+n*(depth*.162f),end-n*(depth*.162f),gold,.25f);
                }
                if(web){
                    V f=pt(a,1,0),g=pt(b,1,0);
                    m.quad(f,g,g+Y*(h+w+.36f-g.y+p.y),f+Y*(h+w+.36f-f.y+p.y),0x554530,.75f);
                }
            }
        }
    }
    // Four curved webs meet on each raised diagonal. At the back wall
    // the bays widen to take in the full widths of the arched paintings.
    void groin(V front,V across,V back,float left,float right,float farLeft,float farRight,
               float crown,float apex){
        auto along=[](float t){return t<=1?(1-span(t))*.5f:(1+span(2-t))*.5f;};
        auto surface=[&](float u,float v){
            float a=along(u),b=along(v);
            float y=rise(std::max(std::min(u,2-u),std::min(v,2-v)));
            float x=left+(right-left)*a;
            float z=farLeft+(farRight-farLeft)*a;
            return front+across*(x+(z-x)*b)+back*b+Y*(crown*y+apex*sinf(a*PI)*sinf(b*PI));
        };
        // Each eighth is triangular. Its curved edge follows the pointed
        // arch and there is no flat ceiling between the intersecting ribs.
        for(int i:{-1,1})for(int j:{-1,1}){
            auto pt=[&](float u,float v){return surface(1+i*(1-u),1+j*(1-v));};
            for(int k=0;k<12;k++){
                float a=k/12.f,b=(k+1)/12.f;
                for(int l=k;l<12;l++){
                    float c=l/12.f,d=(l+1)/12.f;
                    for(int t:{0,1}){
                        auto q=[&](float u,float v){return t?pt(u,v):pt(v,u);};
                        C render=k<2?0x97744e:k<5?0xc29b6b:0xd7b883;
                        m.tri(q(a,c),q(a,d),q(b,d),render);
                        if(l>k)m.tri(q(a,c),q(b,d),q(b,c),render);
                    }
                }
                V u=pt(a,a),v=pt(b,b);
                rule(u,v,.146f,0x704230,0);
                rule(u-Y*.077f,v-Y*.077f,.071f,gold);
                if(k%3==2){
                    V mid=pt(a,(a+1)*.5f)-Y*.035f;
                    V along=norm(pt(a+.01f,(a+1)*.5f)-pt(a-.01f,(a+1)*.5f));
                    V tangent=norm(pt(a,(a+1)*.5f+.01f)-pt(a,(a+1)*.5f-.01f));
                    rosette(mid,along,tangent,.118f,6);
                }
            }
        }
        V center=surface(1,1);
        rosette(center-Y*.116f,X,Z,.325f,12);
        turn(center,-.198f,.143f,.087f,.189f,amber);
    }
    void flight(){
        for(int k=-1;k<3;k++){
            float a=k<0?29.92f:14-10*k,y=3.6f*k;
            for(int i=0;i<24;i++){
                float z=a-.33f*i,t=y+.15f*(i+1);
                m.box({0,t-.141f,z-.165f},{9.42f,.28f,.332f},i%4?pale:ivory,.75f);
                m.box({0,t-.075f,z-.163f},{9.39f,.14f,.358f},ivory,.75f);
                // Pair of velvet runners over white stone, separated by a
                // broad pale centre lane as in the view up to the Dome Hall.
                for(int s:{-1,1}){
                    float x=2.38f*s;
                    m.box({x,t-.071f,z-.147f},{2.82f,.168f,.368f},red,1);
                    rule({x-1.41f,t+.03f,z-.286f},{x+1.41f,t+.03f,z-.286f},.023f,amber);
                    for(int j:{-1,1}){
                        float u=x+j*1.342f;
                        panel({u,t+.014f,z-.145f},X*.012f,-Z*.18f,0xc44937,1);
                        panel({u,t-.067f,z+.038f},X*.012f,Y*.077f,0xab3522,1);
                    }
                    rule({x-1.4f,t+.003f,z+.032f},{x+1.4f,t+.003f,z+.032f},.018f,0xb02638,1);
                }
            }
            for(int s:{-1,1}){
                V b{4.66f*s,y,a},t=b+V{0,3.6f,-7.92f};
                rail(b,t,24);
                pedestal(b,true);pedestal(t,k==2);
                if(k>=0&&k<2)rail(t,t-Z*2.08f,6);
                // Solid marble stringer under the guardrail.
                V u=b+Y*.19f,v=t+Y*.19f;
                m.quad(u,v,V{v.x,-.5f,v.z},V{u.x,-.5f,u.z},rose,.75f);
                rule(b-Y*.12f,t-Y*.12f,.42f,pale,.75f);
            }
        }
        for(int k=0;k<4;k++){
            float y=k*3.6f,a=k==0?22:16.08f-10*k,b=k==3?-22:14-10*k;
            V p{0,y,(a+b)/2};
            float d=(a-b)/2,w=k==0||k==3?11.f:4.73f;
            m.box(p-Y*.235f,{w*2,.468f,d*2},ivory,.75f);
            for(int s:{-1,1}){
                m.box(p+X*(2.38f*s)+Y*.005f,{2.82f,.014f,d*2},red,1);
                for(int j:{-1,1})panel(p+X*(2.38f*s+j*1.342f)+Y*.014f,X*.012f,-Z*d,0xc44937,1);
            }
            if(k==1||k==2)for(int s:{-1,1})panel(p+X*(4.70f*s)-Y*(y/2),Z*d,Y*(y/2),rose,.75f);
        }
    }
    void galleries(){
        for(int s:{-1,1}){
            V across=Z*s,inward=-X*s;
            m.box({11.27f*s,10,0},{.54f,29,44.1f},rose,.75f);
            m.box({8.44f*s,5.1f,-4.52f},{5.13f,11.36f,21.12f},0xbca27b,.75f);
            m.box({8.44f*s,2.34f,10.54f},{5.13f,5.38f,9.04f},0xaa8769,.75f);
            m.box({5.29f*s,-.39f,0},{1.29f,.71f,30.2f},rose,.75f);
            if(s==1)m.box({0,5.25f,-15.13f},{22.1f,11.09f,.18f},rose,.75f);
            for(float y:{.42f,9.83f,10.32f,10.71f}){
                V p{5.86f*s,y,0};
                rule(p-Z*15,p+Z*15,.17f,y<10?old:gold);
            }
            for(int j=2;j<8;j++){
                V p{5.853f*s,5.62f,13.125f-j*3.75f};
                panel(p,across*1.75f,Y*3.91f,0x987956,.75f);
                border(p,across*1.71f,Y*3.89f,.068f,amber);
                border(p+inward*.035f,across*1.53f,Y*3.71f,.036f,old);
                rosette(p+inward*.074f,across,Y,.38f);
            }
            rail({6.06f*s,10.8f,-14.95f},{6.06f*s,10.8f,6.03f},58);
            for(int j=0;j<4;j++){
                float z=-11.25f+7.5f*j;
                if(j==3)m.box({6.71f*s,9.48f,z},{1.25f,2.635f,1.25f},pale,.75f);
                column({6.71f*s,10.8f,z},7.84f,true);
                // Attach a bracket and two shallow gilded shafts to the dark
                // stone, carrying the side lamps on the main colonnade.
                V foot{6.71f*s,10.8f,z};
                for(int a:{-1,1}){
                    V at=foot+Z*(a*.536f)-X*(s*.102f);
                    turn(at,1.12f,5.71f,.051f,.042f,old);
                    turn(at,6.79f,.25f,.037f,.123f,amber);
                }
                // Cast bracket against the granite shaft, with a stepped
                // brass wall plate beneath three swept branches.
                V bracket=foot+inward*.474f+Y*3.86f;
                m.sphere(bracket,{.092f,.277f,.167f},8,6,old,.25f);
                for(int a:{-1,0,1}){
                    V c=bracket+inward*(a?.361f:.527f)+Y*(a?.193f:.378f)+across*(.314f*a);
                    auto bend=[&](float t){return lerp(bracket,c,t)-Y*(.154f*sinf(t*PI));};
                    for(int k=0;k<6;k++)rule(bend(k/6.f),bend((k+1)/6.f),.041f,k<3?old:gold);
                    leaf(bend(.52f),Y*.204f+inward*.084f,across*.068f,inward*.057f);
                    globe(c,.085f,false,2.5f);
                }
                if(j!=1&&j!=3){
                    V lampBase{6.03f*s,10.8f,z+1.23f};
                    pedestal(lampBase,true);
                }
                V p{10.77f*s,14.82f,z};
                glass(p,across,1.92f,3.25f);
                arcade(p+Y*3.26f+inward*.031f,across,1.94f,2.67f,.391f,.211f);
                V eye=p+Y*4.31f+inward*.075f;
                for(int k=0;k<18;k++){
                    auto ray=[&](int i){return (across*cosf(i*PI/9)+Y*sinf(i*PI/9))*.728f;};
                    m.tri(eye,eye+ray(k),eye+ray(k+1),k%3?0xd5cba0:0x708999,1.5f);
                    rule(eye+ray(k),eye+ray(k+1),.074f);
                }
                rosette(eye+inward*.091f,across,Y,.52f,9);
                for(int t:{-1,1}){
                    V u{10.53f*s,10.81f,z+t*2.62f};
                    turn(u,0,7.86f,.22f,.211f,plum,.75f);
                    turn(u,7.78f,.42f,.222f,.48f,gleam);
                }
                if(j<3)arcade({6.24f*s,18.64f,z+3.75f},across,3.21f,3.57f,.54f,.976f,true);
                if(j==0||j==3)
                    arcade({6.24f*s,18.64f,z+(j==0?-1.875f:1.875f)},across,1.437f,2.79f,.439f,.976f,true);
                // The transverse arches mark the transition between the
                // short corner bays and the taller window bays.
                arcade({8.855f*s,18.63f,z+.241f},X,1.762f,j==0||j==3?2.821f:3.56f,.383f,.482f,true);
                float start=j==0?-15.f:z-7.5f;
                groin({6.71f*s,18.63f,start},Z,X*(s*4.29f),0,z-start,0,z-start,j==0?3.16f:3.98f,.241f);
                if(j==3)groin({6.71f*s,18.63f,z},Z,X*(s*4.29f),0,3.75f,0,3.75f,3.16f,.241f);
            }
            for(int j=0;j<5;j++){
                float z=-15+7.5f*j;
                column({10.12f*s,10.8f,z},7.84f,false);
            }
            m.box({8.95f*s,23.47f,0},{4.5f,1.03f,44},ochre);
            for(float z:{-15.f,15.f}){
                for(int j=0;j<2;j++){
                    V b{(j?6.75f:z>0?2.709f:2.25f)*s,10.80f,z};
                    column(b,7.83f,false);
                }
                arcade({8.85f*s,18.63f,z+(z<0?.51f:-.51f)},z<0?X:-X,1.653f,3.03f,.46f,.94f,true);
            }
        }
    }
    void doorway(V p,V x,float w,float h){
        V n=cross(x,Y);
        panel(p+Y*(h/2),x*w,Y*(h/2),oak,.5f);
        for(int s:{-1,1}){
            V c=p+x*(s*w*.5f)+n*.058f;
            panel(c+Y*(h/2),x*(w*.463f),Y*(h*.48f),0x653728,.5f);
            for(int j=0;j<3;j++){
                V a=c+n*.05f+Y*(h*(j+.5f)/3);
                border(a,x*(w*.361f),Y*(h*.123f),.072f,0x482417);
                border(a+n*.026f,x*(w*.294f),Y*(h*.107f),.024f,amber);
                rosette(a+n*.042f,x,Y,.22f);
            }
            rule(p+x*(s*.14f)+n*.17f+Y*(h*.30f),p+x*(s*.14f)+n*.17f+Y*(h*.46f),.057f);
            for(int j=0;j<3;j++){
                V a=p+x*s*(w+.094f+j*.152f)+n*.144f;
                turn(a,0,h,.081f,.081f,j%2?amber:gold,.25f,8);
            }
        }
        V spring=p+Y*h+n*.154f;
        rule(spring-x*(w+.43f),spring+x*(w+.43f),.195f);
        arch(spring,x,w,.98f*w);
        for(int s:{-1,1}){
            V a=spring+x*(w+.389f)*s;
            rule(a,spring+Y*(w*1.62f),.137f);
            for(int j=0;j<9;j++)
                rosette(lerp(a,spring+Y*(w*1.62f),j/9.f)+n*.083f,x,Y,.125f,6);
        }
        rosette(spring+Y*(w*.43f)+n*.093f,x,Y,w*.329f,12);
    }
    void gable(V p,V x){
        V n=cross(x,Y);
        // Green-black diaper ground, with the mural and leaves set into
        // the recess between a pair of stone piers.
        V wall=p+n*.052f;
        panel(wall+Y*8.05f,x*3.24f,Y*3.86f,0x393729);
        for(int j=0;j<15;j++)for(int k=-6;k<=6;k++){
            V c=wall+x*(.456f*k+(j%2)*.228f)+Y*(4.64f+.46f*j)+n*.012f;
            for(int l=0;l<6;l++){
                auto at=[&](float t){return x*cosf(t*PI/3)+Y*sinf(t*PI/3);};
                V a=at(l),b=at(l+1);
                m.quad(c+a*.208f,c+b*.208f,c+b*.191f,c+a*.191f,0x78633c);
                m.tri(c+a*.143f,c+b*.133f,c+a*.026f,0x564b32);
            }
        }
        V door=p+n*.145f;
        panel(door+Y*1.98f,x*2.23f,Y*1.98f,0x34201b,.5f);
        for(int s:{-1,1}){
            V c=door+x*(s*.725f)+n*.04f;
            m.prism(c+Y*1.78f,x*.711f,Y*1.77f,n*.04f,0x593126,.5f);
            for(int j=0;j<3;j++){
                float h=j==1?.889f:.319f;
                V a=c+n*.055f+Y*(1.78f+(j-1)*1.265f);
                border(a,x*.56f,Y*h,.081f,0x3b211b);
                border(a+n*.025f,x*.47f,Y*(h-.101f),.042f,0x784732);
                if(j==1){
                    V base=a+n*.068f+Y*.263f;
                    for(int i:{-1,1}){
                        rule(base+x*(i*.373f),base+Y*.427f,.053f,0x3c241a,.5f);
                        rule(base+x*(i*.373f),base+x*(i*.373f)-Y*.912f,.055f,0x3c241a,.5f);
                    }
                    rosette(a+n*.072f,x,Y,.198f,10);
                }
            }
            rule(c-x*(.54f*s)+n*.162f+Y*1.31f,c-x*(.54f*s)+n*.162f+Y*1.86f,.043f,gold);
            V shaft=door+x*(s*1.884f)+n*.163f;
            turn(shaft,0,3.71f,.146f,.128f,plum,.75f,14);
            turn(shaft,3.51f,.22f,.136f,.217f,gold);
            V pier=door+x*(s*2.29f)+n*.199f;
            m.prism(pier+Y*2.129f,x*.245f,Y*2.129f,n*.196f,0x685136,.75f);
            for(int k=-2;k<=2;k++){
                V a=pier+x*(k*.078f)+n*.198f;
                turn(a,2.12f,1.91f,.036f,.036f,gleam,.25f,7);
            }
            for(float y:{2.04f,2.14f,4.1f,4.23f})
                m.prism(pier+Y*y,x*.289f,Y*.047f,n*.254f,gold,.25f);
            for(int j=0;j<22;j++){
                V a=door+x*(1.562f*s)+n*.099f+Y*(j*.163f);
                leaf(a,Y*.194f,x*.078f,n*.06f);
            }
        }
        V foot=p+Y*4.29f+n*.48f,tip=foot+Y*3.99f;
        m.prism(foot-Y*.297f,x*2.104f,Y*.337f,n*.202f,0x734526,.25f);
        for(float y:{-.659f,-.582f,-.142f,.047f})
            rule(foot-x*2.244f+n*.22f+Y*y,foot+x*2.244f+n*.22f+Y*y,.087f,gold);
        for(int j=-10;j<=10;j++)
            rosette(foot+n*.214f+x*(j*.187f)-Y*.351f,x,Y,.096f,7);
        m.tri(foot-x*2.193f,foot+x*2.193f,tip,0x4c3021);
        // Carved trefoil tympanum. The lobes enclose a branching gilded tree.
        arcade(foot+n*.12f,x,1.61f,1.98f,.237f,.17f);
        for(int s:{-1,1}){
            V corner=foot+x*(s*2.16f);
            V edge=norm(tip-corner),out=norm(x*s+Y*.54f);
            rule(corner,tip,.231f,old);
            rule(corner+n*.117f,tip+n*.117f,.083f,gleam);
            rule(corner+n*.131f-out*.137f,tip+n*.131f-out*.137f,.051f,gold);
            for(int j=0;j<13;j++){
                V a=lerp(corner,tip,(j+.16f)/13.f)+n*.061f;
                leaf(a,edge*.267f+out*.216f,out*.103f,n*.203f);
                leaf(a+edge*.083f,edge*.064f+out*.268f,edge*.108f,n*.09f);
                leaf(a+edge*.125f-out*.06f,edge*.111f,out*.051f,n*.135f);
            }
            V spire=corner+x*(s*.139f)+n*.089f;
            turn(spire,0,.992f,.192f,.164f,amber);
            turn(spire,.929f,.112f,.226f,.226f,gleam);
            turn(spire,1.04f,1.36f,.183f,.026f,gold);
            for(int j=0;j<6;j++){
                V q=spire+Y*(1.08f+.187f*j);
                turn(q,0,.046f,.222f-j*.025f,.166f-j*.021f,old);
            }
            auto lobe=[&](int i){
                float angle=i*.5f*PI/10;
                float u=i<=10?.77f+.785f*cosf(angle):.77f*sinf(angle);
                float v=i<=10?.175f+.76f*sinf(angle):.935f-.935f*cosf(angle);
                return foot+n*.158f+x*(s*u)+Y*v;
            };
            for(int i=0;i<20;i++)rule(lobe(i),lobe(i+1),.043f,gleam);
            rule(lobe(0),lobe(0)-Y*.171f,.042f,gold);
            for(int i=0;i<5;i++){
                V root=foot+n*.13f+Y*(.213f*i+.088f);
                float w=1.33f-.226f*i;
                auto twig=[&](float t){return root+x*(s*t*w)+Y*(.437f*t*t+.06f*sinf(2*PI*t));};
                for(int j=0;j<6;j++){
                    V a=twig(j/6.f),b=twig((j+1)/6.f);
                    rule(a,b,.041f,gold);
                    for(int k:{-1,1})
                        leaf(a,Y*(.156f*k)+x*(s*.127f),x*.082f,n*.098f);
                }
            }
            for(int j=0;j<6;j++)
                leaf(foot+n*.141f+Y*(2.187f+j*.11f),x*(s*(.93f-.124f*j))+Y*(.2f-.048f*j),Y*.092f,n*.113f);
        }
        rule(foot+n*.133f,foot+n*.133f+Y*1.632f,.058f,gold);
        rosette(foot+n*.249f+Y*2.64f,x,Y,.282f,12);
        turn(tip,-.161f,.33f,.081f,.199f,gold);
        turn(tip,.16f,.431f,.174f,.016f,gleam);
    }
    void porch(int s){
        V x=X*float(s),n=Z*float(s),p{0,10.8f,-21.9f*s};
        if(s<0)gable(p,x);
        else{
            // The door to the Dome is seen in depth from the last flight.
            // This continuation is beyond the limit of the walk.
            m.box({0,10.637f,-28.f},{6.84f,.32f,12.f},ivory,.75f);
            m.box({0,10.802f,-28.f},{2.72f,.008f,12.f},red,1);
            m.box({0,16.39f,-34.1f},{7.6f,12.7f,.2f},0x453325);
            m.box({0,22.68f,-28.f},{6.84f,.64f,12.f},0x765439);
            for(int j:{-1,1}){
                m.box({j*6.997f,12.06f,-22.3f},{8.01f,25.11f,.6f},0xb68a63,.75f);
                m.box({j*3.267f,16.47f,-28.f},{.499f,11.53f,12.f},0x886344,.75f);
            }
            doorway({0,10.799f,-33.94f},X,1.35f,4.03f);
            // Narrow lancets close the distant gallery above the doorway.
            for(int j=-1;j<=1;j++){
                V b{j*1.405f,17.18f,-33.87f};
                panel(b+Y*.967f,X*.605f,Y*.974f,0x171b1d);
                for(int t:{-1,1}){
                    V c=b+X*(t*.607f);
                    turn(c,0,1.947f,.079f,.077f,gold,.25f,8);
                    turn(c,1.88f,.113f,.092f,.143f,gleam,.25f,8);
                }
                arcade(b+Y*1.975f,X,.551f,.896f,.149f,.088f);
                rosette(b+Y*2.254f+Z*.013f,X,Y,.223f);
                for(float h:{-.094f,-.228f})
                    rule(b-X*.702f+Y*h,b+X*.702f+Y*h,.089f,gold);
            }
            arcade({0,18.39f,-33.684f},X,2.29f,2.94f,.452f,.271f,true);
            for(int j=0;j<3;j++){
                V at{0,10.8f,-22.f-4.f*j};
                for(int t:{-1,1}){
                    V b=at+X*(2.77f*t);
                    m.box(b+Y*3.694f,{.913f,7.391f,.94f},0xc49a62,.75f);
                    turn(b-X*(t*.46f),0,7.19f,.137f,.127f,plum,.75f);
                    turn(b-X*(t*.46f),7.03f,.29f,.128f,.28f,gold);
                    m.box(b+Y*7.472f,{1.401f,.294f,1.273f},amber,.25f);
                    for(int k=-1;k<=1;k++){
                        V q=b-X*(t*.479f)+Z*(k*.188f);
                        turn(q,0,7.33f,.078f,.072f,k?old:gold,.25f,6);
                    }
                }
                for(int t:{-1,1}){
                    V b=at+X*(t*2.778f)+Z*.472f;
                    for(int k=-4;k<=4;k++){
                        leaf(b+Y*7.098f+X*(k*.113f),Y*.289f,X*.071f,Z*.13f);
                        rule(b+X*(k*.113f)+Y*7.431f,b+X*(k*.113f)+Y*7.542f,.062f,gleam);
                    }
                }
                arcade(at+Y*7.6f+Z*.409f,X,2.131f,2.67f,.641f,.84f,true);
                groin(at+Y*7.6f,X,-Z*4,-2.73f,2.73f,-2.73f,2.73f,3.103f,.36f);
                pendant(at+Y*11.07f-Z*2,4.36f+j*.97f);
            }
        }
        for(int t:{-1,1}){
            V b=p+x*t*5.6f+n*.11f;
            V plaque=b+Y*2.12f+n*.115f;
            panel(plaque,x*1.878f,Y*.944f,0x392e23,.75f);
            border(plaque+n*.053f,x*1.88f,Y*.93f,.069f,old);
            for(int j=-4;j<=4;j++){
                V g=plaque+Y*(j*.131f)+n*.021f;
                rule(g-x*1.51f,g+x*1.51f,.012f,0xb39668);
            }
            panel(b+Y*8.02f-n*.047f,x*2.411f,Y*4.71f,0x47402e);
            panel(b+Y*6.15f,x*2.16f,Y*2.62f,slate,-1);
            // Recess the square shoulders of the mural within the pointed frame.
            for(int j:{-1,1})for(int k=0;k<14;k++){
                auto edge=[&](float t){return b+n*.043f+x*(j*2.126f*span(t))+Y*(7.52f+3.1f*rise(t));};
                V l=edge(k/14.f),r=edge((k+1)/14.f);
                auto top=[&](V a){return a+Y*(b.y+10.72f-a.y);};
                m.quad(l,r,top(r),top(l),0x4c392c);
            }
            for(int i:{-1,1}){
                V corner=b+x*(i*2.156f)+Y*3.522f;
                rule(corner,corner+Y*4.026f,.12f,gold);
                rule(corner+n*.064f,corner+n*.064f+Y*4.026f,.036f,gleam);
            }
            rule(b-x*2.16f+Y*3.522f,b+x*2.16f+Y*3.522f,.128f,gold);
            arcade(b+Y*7.52f+n*.127f,x,2.126f,3.1f,.353f,.21f);
            pedestal(b+n*1.11f,true);
            for(float u:{3.127f,8.046f}){
                V c=p+x*(t*u)+n*.198f;
                m.prism(c+Y*3.54f,x*.349f,Y*3.54f,n*.309f,0xe3c494,.75f);
                turn(c,7.07f,.322f,.393f,.544f,gold,.25f,8);
                m.prism(c+Y*7.45f,x*.591f,Y*.128f,n*.487f,gleam,.25f);
            }
            V end=p+x*(t*6.979f)+n*.182f+Y*3.368f;
            rule(end-x*3.81f,end+x*3.81f,.185f,old);
            for(int j=-13;j<=13;j++)
                rosette(end+n*.096f+x*(j*.271f),x,Y,.099f,6);
        }
        if(s<0)arcade(p+Y*7.56f+n*.371f,x,2.85f,3.16f,.423f,.422f);
        V front=n*(-15)+Y*18.63f;
        for(int a=-1;a<=1;a++){
            float inner=s<0?2.709f:2.25f;
            float lf=a<0?-6.75f:a?inner:-inner;
            float rt=a>0?6.75f:a?-inner:inner;
            float fl=a<0?-8.04f:a?3.135f:-3.135f;
            float fr=a>0?8.04f:a?-3.135f:3.135f;
            groin(front,x,-n*7,lf,rt,fl,fr,3.38f,.568f);
            V spring=front+x*((lf+rt)*.5f)+n*.51f;
            arcade(spring,x,(rt-lf)*.5f-.458f,3.031f,.457f,.94f);
            if(a||s>0)pendant(front+x*(a*5.047f)-n*3.5f+Y*3.942f,a?4.4f:3.52f);
            // Fan the ribbed end bays into the long painted ceiling.
            // Here v runs forward, up the haunch to the fresco frame.
            auto fan=[&](float u,float v){
                float arch=rise(std::min(u,2-u));
                float dx=u<=1?-span(u):span(2-u);
                float h=3.38f*arch;
                float mid=(lf+(rt-lf)*(.5f+.5f*dx))*(1+.123f*v);
                float limit=6.129f-.129f*std::max(0.f,fabsf(mid)-3.24f)*std::max(0.f,fabsf(mid)-3.24f);
                return front+x*mid+n*(.4f+2.018f*v)+Y*(h+(limit-h)*sinf(v*PI/2));
            };
            for(int j=0;j<24;j++)for(int k=0;k<10;k++){
                float u=j/12.f,w=(j+1)/12.f,v=k/10.f,q=(k+1)/10.f;
                m.quad(fan(u,v),fan(w,v),fan(w,q),fan(u,q),k<2?0xab8256:0xd7b681);
            }
            for(int t:{-1,1})for(int k=0;k<18;k++){
                auto at=[&](float v){return fan(1+t*(1-2*v),v)-Y*.063f;};
                V l=at(k/18.f),r=at((k+1)/18.f);
                rule(l,r,.131f,0x734331,0);
                rule(l-Y*.062f,r-Y*.062f,.042f,gleam);
            }
            rosette(fan(1,.5f)-Y*.156f,X,Z,.314f,11);
            for(float v:{.233f,.688f}){
                for(float u:{.69f,1.31f}){
                    V b=fan(u,v);
                    V d=norm(fan(u+.02f,v)-fan(u-.02f,v));
                    V t=norm(fan(u,v+.02f)-fan(u,v-.02f));
                    V out=norm(cross(d,t));
                    if(dot(out,Y)>0)out=-out;
                    V at=b+out*.056f;
                    panel(at,(d+t)*.174f,(t-d)*.174f,0x875231);
                    panel(at+out*.009f,(d+t)*.152f,(t-d)*.152f,0xba8a43,.25f);
                    rosette(at+out*.018f,d,t,.157f,9);
                }
            }
            if(a!=1)for(int k=0;k<12;k++){
                V b=fan(2,k/12.f),e=fan(2,(k+1)/12.f);
                rule(b,e,.347f,0x745537);
                rule(b-Y*.094f,e-Y*.094f,.187f,gold);
                V outward=norm(cross(x,e-b));
                V c=lerp(b,e,.5f)+outward*.206f;
                for(int t:{-1,1}){
                    V d=x*(t*.078f);
                    rosette(c+d,x,norm(e-b),.079f,7);
                }
            }
        }
    }
    void ends(){
        // Entrance gallery spanning the approach tunnel and flanking return flights.
        m.box({0,10.46f,18.54f},{22,.66f,7.08f},pale,.75f);
        m.box({0,17.13f,22.3f},{22,14.06f,.6f},rose,.75f);
        for(float z:{-15.f,15.f})m.box({0,23.817f,z},{22.1f,2.893f,.33f},ochre);
        m.box({0,23.6f,18.55f},{22,1.12f,7.11f},ochre);
        m.box({0,23.6f,-18.55f},{22,1.12f,7.11f},ochre);
        rail({-6.8f,10.8f,15.14f},{6.8f,10.8f,15.14f},36);
        for(int s:{-1,1}){
            // These two flights return upwards to the front ceremonial balcony.
            for(int k=0;k<32;k++){
                float depth=.279f,y=5.4f+(k+1)*.16875f,z=6.072f+depth*(k+.5f);
                m.box({s*8.17f,(y+4.90f)/2,z},{5.58f,y-4.90f,depth+.01f},0xd7bda0,.75f);
                m.box({s*7.27f,y-.13f,z},{2.7f,.29f,depth+.018f},red,1);
            }
            m.box({s*7.94f,4.71f,18.5f},{6.12f,11.14f,7},pale,.75f);
            m.box({5.472f*s,2.49f,10.53f},{.27f,5.73f,9.05f},0x9e7958,.75f);
            V p{5.05f*s,5.37f,14.92f};
            turn(p,-5.41f,10.51f,.39f,.39f,pale,.75f,8);
            V q{5.05f*s,6.07f,14.62f};
            turn(q,-6.09f,6.13f,.25f,.25f,plum,.75f);
            rail({s*5.29f,5.39f,6.07f},{s*5.29f,10.8f,15.f},25);
            m.box({s*5.08f,3.63f,28.85f},{.59f,15.62f,14},pale,.75f);
            for(float z:{23.1f,28.6f,34.4f})column({s*4.91f,-3.61f,z},10.6f,true);
        }
        arcade({0,5.9f,14.58f},-X,4.61f,3.79f,.483f,.757f,true);
        for(int s:{-1,1}){
            pedestal({s*5.30f,5.39f,6.05f},true);
            pedestal({s*5.27f,10.8f,14.88f},true);
            pedestal({s*2.709f,10.8f,14.09f},true);
        }
        for(float z:{23.1f,28.6f,34.4f})arcade({0,6.99f,z},X,4.57f,2.64f,.492f,.647f,true);
        m.box({0,-3.79f,32.885f},{10.28f,.379f,5.93f},ivory,.75f);
        m.box({0,-3.59f,32.885f},{3.38f,.027f,5.93f},red,1);
        m.box({0,10.54f,28.75f},{10.35f,.96f,13.62f},ochre);
        m.box({0,3.1f,35.78f},{10.29f,14.34f,.56f},pale);
        glass({0,5.39f,35.33f},-X,3.54f,3.25f);
        doorway({0,-3.6f,35.413f},-X,1.92f,4.03f);
        for(int s:{-1,1})porch(s);
        pendant({0,10.1f,26.f},5.85f);
    }
    void vault(){
        m.box({0,25.32f,0},{22,.6f,30},0xe8d4a4);
        for(int k=0;k<4;k++){
            float z=-11.25f+7.5f*k;
            // Two great allegories and the shorter armorial panel.
            if(k<3){
                float d=k==1?2.38f:4.39f, mid=(k-1)*7.79f;
                V image{0,24.926f,mid};
                panel(image,X*2.69f,Z*d,0xe4c891,-1);
                for(int j=0;j<4;j++){
                   border(image-Y*(.037f*j),X*(2.73f+.146f*j),Z*(d+.03f+.137f*j),.156f,j%2?gold:old);
                }
                for(int side:{-1,1})for(int j=-6;j<=6;j++){
                   V a=image+V{j*.414f,-.137f,side*(d+.22f)};
                   rosette(a,X,Z,.132f,8);
                }
                if(k==0)for(int side:{-1,1}){
                   V a{0,24.847f,side*13.86f};
                   rule(a-X*3.12f-Z*.867f,a+X*3.12f+Z*.867f,.094f,amber);
                   rule(a-X*3.12f+Z*.867f,a+X*3.12f-Z*.867f,.094f,amber);
                   rosette(a-Y*.031f,X,Z,.315f,8);
                }
            }
            for(int s:{-1,1}){
                V a{3.26f*s,24.74f,z};
                for(int j=-8;j<=8;j++)rosette(a+Z*(j*.427f),X,Z,.156f,6);
                auto at=[&](float u,float v){
                    return a+V{3.81f*s*sinf(u*1.47f),.218f-4.58f*u*u,v*3.75f};
                };
                for(int j=0;j<12;j++){
                    float t=j/12.f,u=(j+1)/12.f;
                    m.quad(at(t,-1),at(t,1),at(u,1),at(u,-1),j%3?0xf2e1bd:0xecd5a5);
                    for(int d:{-1,1}){
                        rule(at(t,d)-Y*.088f,at(u,d)-Y*.088f,.252f,amber);
                        rule(at(t,d)-Y*.184f,at(u,d)-Y*.184f,.109f,gleam);
                        rule(at(t,d*(1-2*t))-Y*.084f,at(u,d*(1-2*u))-Y*.084f,.132f,ochre);
                        rule(at(t,d*(1-2*t))-Y*.151f,at(u,d*(1-2*u))-Y*.151f,.065f,gold);
                    }
                }
                for(float t:{.19f,.45f,.73f}){
                    V axis=norm(at(t+.05f,0)-at(t-.05f,0))*float(s);
                    for(int j=-2;j<=2;j++){
                        V mid=at(t,j*.37f)-Y*.134f-X*(s*.1f);
                        rosette(mid,axis,Z,.254f);
                        border(mid,(axis+Z)*.215f,(axis-Z)*.215f,.027f,old);
                    }
                }
                m.sphere(at(.5f,0)-Y*.139f,{.23f,.235f,.23f},10,6,gold,.25f);
            }
        }
        for(float z:{-14.93f,-12.84f,-2.89f,2.89f,12.84f,14.93f}){
            V c{0,24.71f,z};
            rule(c-X*3.41f,c+X*3.41f,.27f,amber);
            for(int j=-7;j<=7;j++)rosette(c+X*(j*.457f)-Y*.144f,X,Z,.186f);
        }
    }
};
inline void build(Mesh& m){
    Hall h{m};h.flight();h.galleries();h.ends();h.vault();
}
}
