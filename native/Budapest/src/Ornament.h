#pragma once
#include "Geometry.h"

namespace scene {
// Local coordinates run along the frontage, up from street grade and out to the quay.
inline void ornament(Mesh& m,V p,V q,V outward,float ground,uint32_t seed,unsigned kind=2){
    float w=length(q-p),h=p.y-ground;
    if(w<13 || h<10)return;
    V up{0,1,0},right=norm(cross(up,outward)),origin=(p+q)*.5f-up*h;
    auto at=[&](float x,float y,float z){return origin+right*x+up*y+outward*z;};
    auto block=[&](float x,float y,float z,float width,float height,float depth,C col){
        m.prism(at(x,y,z),right*(width*.5f),up*(height*.5f),outward*(depth*.5f),col);
    };
    auto face=[&](float x,float y,float z,float width,float height,C col){
        V a=at(x-width*.5f,y,z),b=a+right*width;
        m.quad(a,b,b+up*height,a+up*height,col);
    };
    seed=(seed^(seed>>16))*0x7feb352du;
    seed=(seed^(seed>>15))*0x846ca68bu;
    seed^=seed>>16;
    constexpr C iron=0x373633,wood=0x49372c,shade=0x313739;
    constexpr C facing[]={0xc7b397,0xcfc3b0,0xc8b5a3,0xbfab98,0xbca287,0xd0b992};
    constexpr C highlight[]={0xe2d1b6,0xe4dac8,0xe6d3bf,0xdccfbe,0xecd5b2,0xe5ceb1};
    unsigned finish=(seed>>17)%6;
    C stone=facing[finish],trim=highlight[finish];
    C roof=(seed&2)?0x506e68:0x504e52;
    unsigned style=(seed>>2)%5;
    float side=(seed&32)?1.f:-1.f;
    float door=style==3?-side*w*.19f:0;
    // Match the shop grid in Facades.metal. Leave the carriageway, projecting
    // oriels and stone balcony brackets clear of the folded canvas.
    float pitch=kind==1?3.64f:(kind==3?3.96f:3.32f);
    float sign=(outward.x<0 || (outward.x==0 && outward.z<0))?1.f:-1.f;
    float u=sign*dot(right,origin);
    bool street=fabsf(ground-9)<.15f;
    auto clearBay=[&](float x,float half){
        if(style==3 && fabsf(x-side*w*.26f)<half+2.4f)return false;
        return style!=4 || fabsf(fabsf(x)-w*.29f)>half+2.4f;
    };
    // Fold the drip edge back to the wall. City.h supplies the main cornice.
    auto course=[&](float x,float y,float half,float depth,float rise,C color){
        V a=at(x-half,y,depth),b=at(x+half,y,depth),t=up*rise;
        m.quad(a,b,b+t,a+t,color);
        m.quad(a+t,b+t,b+t-outward*depth,a+t-outward*depth,stone);
        m.quad(a-outward*depth,b-outward*depth,b,a,stone);
    };
    course(0,h-.12f,w*.5f,.55f,.14f,trim);
    course(0,4.43f,w*.5f,.32f,.12f,stone);
    if(street){
        // Window hoods above the first full upper storey, alternating
        // triangular and level heads across the axis of longer frontages.
        float y=4.6f+(kind==1?3*4.04f:3*3.72f)*.5f+(kind==1?1.32f:1.21f);
        float half=kind==3?1.41f:1.18f;
        int first=int(ceilf((u-w*.5f+half+.24f)/pitch-.19f));
        for(int j=first;;j++){
            float dx=(j+.19f)*pitch-u;
            if(dx+half+.24f>w*.5f)break;
            float x=sign*dx;
            if(!clearBay(x,half))continue;
            if(j%5!=0 && fabsf(x-door)>half+2.f){
                // Brass shop fascia bead and deep painted timber kickboard.
                face(x,4.17f,.052f,.81f*pitch,.045f,0xc3a46b);
                face(x,.11f,.049f,.81f*pitch,.47f,(seed&512)?0x453b33:0x284339);
            }
            if(y+.96f>h || (w<22 && kind!=1))continue;
            course(x,y,half,.305f,.13f,trim);
            if(style==1||style==2){
                face(x,y-.14f,.079f,half*1.92f,.125f,0x867161);
                for(float sign:{-1.f,1.f}){
                    float axis=x+sign*half*.79f;
                    V a=at(axis-.117f,y-.32f,.036f),b=a+right*.234f;
                    m.quad(a,b,b+up*.33f+outward*.21f,a+up*.33f+outward*.21f,stone);
                }
            }
            if((j+int(seed&1))%2==0){
                V a=at(x-half,y+.13f,.29f),b=a+right*(half*2);
                V apex=at(x,y+.63f,.29f),back=outward*.29f;
                m.tri(a,b,apex,stone);
                m.quad(a,apex,apex-back,a-back,trim);
                m.quad(apex,b,b-back,apex-back,trim);
            }
        }
    }
    if(street && ((seed>>9)%5)<3){
        constexpr C canvas[]={0x1b614e,0x913832,0x365265,0xb75836,0x793345,0x337469};
        C cloth=canvas[(seed>>14)%6];
        float halfWidth=.446f*pitch;
        float reach=(seed&256)?1.49f:1.16f;
        int count=0;
        int first=int(ceilf((u-w*.5f+halfWidth+.24f)/pitch-.19f));
        for(int j=first;count<4;++j){
            float dx=(j+.19f)*pitch-u;
            if(dx+halfWidth+.24f>w*.5f)break;
            float x=sign*dx;
            if(j%5==0 || fabsf(x-door)<halfWidth+1.93f)continue;
            if(!clearBay(x,halfWidth))continue;
            float y=3.97f,lip=y-reach*.49f;
            int stripes=(seed&4096)?9:1;
            for(int i=0;i<stripes;++i){
                float a=x+halfWidth*(2.f*i/stripes-1.f),b=a+2.f*halfWidth/stripes;
                C fabric=i%2?0xecd8b2:cloth;
                V l=at(a,lip,reach),r=at(b,lip,reach);
                m.quad(l,r,at(b,y,.036f),at(a,y,.036f),fabric);
                m.quad(l-up*.205f,r-up*.205f,r,l,fabric);
            }
            for(int s:{-1,1}){
                float a=x+s*halfWidth;
                m.tri(at(a,y,.036f),at(a,lip,reach),at(a,lip,.036f),cloth);
            }
            face(x,lip-.205f,reach+.011f,2*halfWidth,.035f,0xd9be91);
            ++count;
        }
    }
    // A fanlight with voussoirs, deep soffit and a projecting central keystone.
    face(door,-.6f,.13f,2.7f,3.1f,wood);
    face(door,0,.16f,.095f,2.5f,iron);
    for(int s:{-1,1}){
        block(door+s*1.53f,1,.21f,.42f,3,.52f,stone);
        block(door+s*1.53f,2.45f,.28f,.63f,.21f,.64f,trim);
        face(door+s*.67f,.43f,.17f,.97f,1.81f,0x362c27);
    }
    auto arc=[&](int i,float radius,float depth){
        float a=i*PI/9;
        return at(door+radius*cosf(a),2.5f+radius*sinf(a),depth);
    };
    for(int i=0;i<9;i++){
        float r=i==4?1.93f:1.74f;
        V a=arc(i,1.32f,.47f),b=arc(i+1,1.32f,.47f);
        V c=arc(i,1.32f,.13f),d=arc(i+1,1.32f,.13f);
        m.tri(at(door,2.5f,.13f),c,d,shade);
        m.quad(c,a,b,d,wood);
        m.quad(a,arc(i,r,.47f),arc(i+1,r,.47f),b,i%2?stone:trim);
        m.quad(arc(i,r,.47f),arc(i,r,0),arc(i+1,r,0),arc(i+1,r,.47f),stone);
    }
    for(int i=1;i<9;i+=2){
        V hub=at(door,2.5f,.176f),a=arc(i,1.32f,.176f);
        V edge=norm(cross(outward,a-hub))*.026f;
        m.quad(hub-edge,a-edge,a+edge,hub+edge,wood);
    }
    auto balcony=[&](float x,float y,float span,bool plants){
        block(x,y-.12f,.75f,span+.34f,.24f,1.56f,trim);
        for(int s:{-1,1}){
            float end=x+s*span*.5f;
            block(end,y+.99f,.74f,.095f,.1f,1.39f,iron);
            for(float t:{.38f,.71f,1.05f})
                m.quad(at(end,y,t),at(end,y,t+.063f),at(end,y+1,t+.063f),at(end,y+1,t),iron);
            float k=end-s*.54f;
            for(float dx:{-.16f,.16f})
                m.tri(at(k+dx,y-.23f,.02f),at(k+dx,y-1,.02f),at(k+dx,y-.23f,1.31f),stone);
            m.quad(at(k-.16f,y-1,.02f),at(k+.16f,y-1,.02f),at(k+.16f,y-.23f,1.31f),at(k-.16f,y-.23f,1.31f),stone);
        }
        block(x,y+.99f,1.42f,span+.12f,.1f,.12f,iron);
        face(x,y+.17f,1.42f,span,.063f,iron);
        int count=int(span/.29f);
        for(int j=0;j<=count;j++)
            face(x+span*(float(j)/count-.5f),y,1.44f,j%4?.052f:.102f,1,iron);
        if((seed&8192) && span>6){
            course(x,y-.055f,span*.5f+.17f,1.59f,.093f,stone);
            face(x,y+.86f,1.51f,span+.16f,.19f,trim);
            for(int j=-1;j<=1;++j)
                face(x+span*.49f*j,y+.035f,1.52f,j?.29f:1.05f,.99f,stone);
        }
        if(plants){
            float k=x+side*span*.28f;
            block(k,y+.87f,1.58f,1.65f,.3f,.34f,0x955037);
            face(k,y+.95f,1.765f,1.7f,.081f,0xbf7149);
            for(int i=-1;i<=1;i++){
                float a=k+.51f*i;
                m.sphere(at(a,y+1.08f,1.6f),{.46f,i?.28f:.38f,.32f},5,2,i?0x405f32:0x62813c);
                // Geranium clusters and trailing leaves over the terracotta rim.
                V stem=at(a,y+1.11f,1.87f);
                for(int s:{-1,1}){
                    V t=stem+right*(s*.15f);
                    m.tri(t-right*.115f,t+right*.114f,t+right*(s*.09f)+outward*.08f-up*(s==i?.41f:.23f),
                          s<0?0x477133:0x77963f);
                    V bud=t+up*((s==i?.23f:.12f)+(i?0.f:.09f));
                    C petal=(seed&16384)?(s<0?0xc22335:0xf65540):(s<0?0xd94167:0xff8c83);
                    m.quad(bud-up*.115f,bud+right*.14f,bud+up*.112f-outward*.07f,bud-right*.14f,petal);
                }
            }
        }
    };
    // Three-sided oriel, with a corbelled foot and folded metal cap.
    auto oriel=[&](float x,bool tower){
        auto corner=[&](int i,float y,float scale){
            return at(x+scale*(i<2?-1:1)*((i==0||i==3)?2.18f:1.21f),y,
                      scale*((i==0||i==3)?-.08f:1.57f));
        };
        int floors=std::clamp(int((h-4.5f)/3.6f+.5f),1,9);
        float pitch=(h-4.5f)/floors;
        for(int i=0;i<3;i++){
            auto band=[&](float y,float top,float a,float b,C col){
                m.quad(corner(i,y,a),corner(i+1,y,a),corner(i+1,top,b),corner(i,top,b),col);
            };
            band(3.36f,4.5f,.06f,1,stone);
            band(4.5f,h,1,1,stone);
            for(int j=0;j<floors;j++){
                float y=4.5f+j*pitch;
                band(y,y+.28f,1.09f,1.05f,trim);
                V a=corner(i,y+.86f,1),b=corner(i+1,y+.86f,1);
                V t=b-a,n=norm(cross(t,up)),k=up*(pitch-.55f-.86f);
                auto pane=[&](float l,float r,float depth,C col){
                    V u=a+t*l+n*depth,v=a+t*r+n*depth;
                    m.quad(u,v,v+k,u+k,col);
                };
                pane(.12f,.88f,.043f,wood);
                pane(.16f,.48f,.065f,shade);
                pane(.52f,.84f,.065f,shade);
            }
            band(h-.33f,h,1.02f,1.15f,trim);
            band(h,h+.39f,1.15f,.94f,roof);
            band(h+.39f,h+(tower?4.8f:1.88f),.94f,.05f,roof);
        }
        const float peak=h+(tower?4.8f:1.88f);
        m.quad(corner(3,h,1.15f),corner(0,h,1.15f),corner(0,h+.39f,.94f),corner(3,h+.39f,.94f),roof);
        m.quad(corner(3,h+.39f,.94f),corner(0,h+.39f,.94f),corner(0,peak,.05f),corner(3,peak,.05f),roof);
        m.quad(corner(0,peak,.05f),corner(1,peak,.05f),corner(2,peak,.05f),corner(3,peak,.05f),roof);
        if(tower)m.cyl(at(x,h+4.51f,0),.16f,0,2.17f,6,iron);
    };
    if(style<=2){
        float span=std::min(w*.69f,style==0?13.f:7.7f);
        balcony(0,4.82f,span,seed&64);
        if(style==1 && h>13)balcony(0,8.74f,span,false);
    }else if(style==3){
        oriel(side*w*.26f,true);
        if(w>18)balcony(door,4.82f,6.1f,false);
    }else{
        oriel(-w*.29f,false);
        oriel(w*.29f,false);
    }
    if(style==4 && w>23 && h>15){
        // Central attic flanked by the two projecting oriels.
        float span=std::min(4.45f,.15f*w);
        block(0,h+.79f,-.66f,span*2,1.66f,1.82f,stone);
        course(0,h+1.55f,span+.16f,.49f,.18f,trim);
        for(int j=-1;j<=1;j++){
            float x=span*.57f*j;
            face(x,h+.31f,.27f,1.24f,1.05f,shade);
            face(x,h+.31f,.29f,.084f,1.05f,trim);
        }
        V a=at(-span,h+1.73f,.29f),b=a+right*(2*span);
        V c=at(0,h+3.26f,.29f),back=outward*2.1f;
        m.tri(a,b,c,trim);
        m.quad(a,c,c-back,a-back,roof);
        m.quad(c,b,b-back,c-back,roof);
        m.tri(b-back,a-back,c-back,stone);
    }
    if(style<=2 && (seed&128)){
        int count=std::clamp(int(w/5),2,6);
        for(int j=0;j<count;j++){
            float x=w*((j+.5f)/count-.5f);
            block(x,h+.92f,-1.03f,1.78f,1.84f,2.24f,stone);
            face(x,h+.28f,.13f,1.14f,1.31f,shade);
            face(x,h+.28f,.15f,.09f,1.31f,trim);
            V a=at(x-1.12f,h+1.84f,.26f),b=at(x+1.12f,h+1.84f,.26f);
            V c=at(x,h+2.71f,.26f),d=outward*2.61f;
            m.tri(a,b,c,trim);
            m.quad(a,c,c-d,a-d,roof);
            m.quad(c,b,b-d,c-d,roof);
            m.tri(b-d,a-d,c-d,stone);
        }
    }
}
}
