#pragma once
#include "Foliage.h"

namespace scene {
inline void buildCastle(Mesh& m) {
    constexpr C stone=0xd9c4a7, cream=0xf5e6ce, stucco=0xbf9f80, ashlar=0x988579,
        reveal=0x534743, slate=0x554f52, bronze=0x233e3c, verdigris=0x77ada1,
        copper=0x97c4b6, gold=0xffcb78, iron=0x343538, rampart=0x938370;
    constexpr V up{0,1,0};
    unsigned seed=12505;
    auto rnd=[&](){seed=1664525u*seed+1013904223u;return float(seed>>8)/16777216.f;};
    auto block=[&](float x,float z,float y,float w,float d,float h,C c,float g=0.f){
        m.box({x,y+h*.5f,z},{w,h,d},c,g);
    };
    auto column=[&](V p,float h,float r){
        m.box(p+up*(r*.41f),{r*2.7f,r*.82f,r*2.7f},stone,.16f);
        m.cyl(p+up*(.8f*r),r*1.23f,r,.6f*r,10,cream,.22f);
        m.cyl(p+up*(1.39f*r),r,r*.83f,h-2.8f*r,10,cream,.21f);
        m.cyl(p+up*(h-1.45f*r),.85f*r,r*1.34f,r,10,stone,.15f);
        m.box(p+up*(h-.24f*r),{2.8f*r,.5f*r,2.8f*r},cream,.21f);
    };
    // A local facade coordinate frame keeps jambs and fanlights aligned on every wall.
    auto facade=[&](V origin,float yaw,float len,int count,int order,bool arcade){
        V u=yawed({1,0,0},yaw),n=yawed({0,0,1},yaw);
        auto at=[&](float x,float y,float z){return origin+u*x+up*y+n*z;};
        auto panel=[&](float x,float y,float z,float w,float h,C c,float g=0.f){
            V a=at(x-w*.5f,y,z);
            m.quad(a,a+u*w,a+u*w+up*h,a+up*h,c,g);
        };
        auto plank=[&](float x,float y,float z,float w,float h,float d,C c,float g=.1f){
            m.box(at(x,y,z),{w,h,d},c,g,yaw);
        };
        float pitch=len/count;
        // Rusticated lower storey. Recessed courses continue behind the openings.
        for(int i=1;i<=9;i++){
            panel(0,.61f*i,.029f,len,.092f,0x61564d);
            panel(0,.61f*i+.092f,.031f,len,.062f,stone,.04f);
        }
        panel(0,17.81f,.045f,len,.67f,0x846a54);
        panel(0,6.75f,.042f,len,.39f,0x91775c);
        for(int i=0;i<count;i++){
            float x=(i+.5f)*pitch-len*.5f;
            auto window=[&](float y,float w,float h,bool arched,bool noble){
                float r=w*.5f, high=y+h-(arched?r:0.f);
                float f=rnd();
                C glass=f<.71f?(f<.43f?0x263039:0x46505a):(f<.94f?0xc49465:0xffcf8c);
                float light=f<.4f?0.f:.26f+.39f*rnd();
                if(f<.71f)light=.01f;
                panel(x,y-.14f,.065f,w+.48f,high-y+(arched?.14f:.44f),reveal);
                panel(x,y,.105f,w,high-y,glass,light);
                if(arcade || n.z>.85f){
                    // The lower jambs turn back into the reveal. Keep the
                    // sash ahead of the glass but behind the stone surround.
                    for(float sign:{-1.f,1.f}){
                        V a=at(x+sign*r,y,.107f),b=a+n*.148f,t=up*(high-y);
                        m.quad(a,b,b+t,a+t,sign>0?0xab9277:0x776251,.065f);
                    }
                    V a=at(x-r,high,.11f),b=a+u*w;
                    if(!arched)m.quad(a,b,b+n*.138f,a+n*.138f,0x685548,.03f);
                    else for(int j=1;j<6;j++){
                        float a=j*PI/6;
                        V v=at(x,high,.146f);
                        V d=u*cosf(a)+up*sinf(a),t=(up*cosf(a)-u*sinf(a))*.023f;
                        m.quad(v-t,v+t,v+d*r+t,v+d*r-t,0xb8b0a0,.08f);
                    }
                    panel(x,y+.21f*(high-y),.149f,w,.049f,0xc6c2ac,.08f);
                }
                if(arched){
                    V center=at(x,high,.105f);
                    V prev=u*r;
                    for(int k=1;k<=6;k++){
                        float a=PI*k/6;
                        V pt=(u*cosf(a)+up*sinf(a))*r;
                        m.tri(center,center+prev,center+pt,glass,light);
                        m.quad(center+prev,center+prev*1.23f,center+pt*1.23f,center+pt,
                               noble?cream:reveal,noble?.14f:0.f);
                        prev=pt;
                    }
                    panel(x,high-.09f,.14f,w,.16f,iron);
                }
                // Pale sash against a deep reveal, with shadow under each projecting sill.
                C sash=f<.71f?0xd5cfc2:iron;
                panel(x,y,.16f,.092f,h,sash);
                for(float sign:{-1.f,1.f})
                    panel(x+sign*(r+.045f),y,.14f,.12f,high-y,cream,.07f);
                if(!arched) panel(x,high,.14f,w+.24f,.15f,cream,.07f);
                if(!noble) panel(x,y+.56f*(high-y),.158f,w,.09f,sash);
                panel(x,y-.41f,.081f,w+.51f,.22f,reveal);
                if(noble){
                    // Broken segmental hood with returned ends and carved key.
                    for(float sign:{-1.f,1.f}){
                        V a=at(x+sign*(r+.58f),y+h+.12f,.32f);
                        V b=at(x+sign*.83f,y+h+.52f,.41f);
                        V c=at(x+sign*.19f,y+h+.6f,.47f);
                        for(int k=0;k<2;k++){
                            V p=k?b:a,q=k?c:b;
                            m.quad(p-up*.31f,q-up*.31f,q,p,0x725e50);
                            m.quad(p,q,q+up*.21f,p+up*.21f,cream,.16f);
                        }
                        panel(x+sign*(r+.29f),y+h-.26f,.28f,.47f,.47f,stone,.11f);
                    }
                    panel(x,y+h+.26f,.55f,.46f,.67f,cream,.18f);
                }
                if(noble){
                    panel(x,y+h*.32f,.18f,w,.118f,sash);
                    plank(x,y-.18f,.23f,w+.82f,.29f,.58f,cream);
                    for(float s:{-1.f,1.f}) panel(x+s*(r+.22f),y,.19f,.23f,high-y,stone,.15f);
                    plank(x,y+h+.15f,.22f,.51f,.57f,.52f,stone);
                } else panel(x,y-.23f,.17f,w+.68f,.17f,cream,.11f);
            };
            window(1.13f,2.04f,4.08f,arcade,false);
            window(7.89f,2.1f,4.77f,true,arcade);
            window(14.5f,1.81f,2.53f,false,false);
            if(order>0)window(20.12f,1.83f,2.42f,false,false);
            if(i){
                float j=x-.5f*pitch;
                panel(j,6.77f,.047f,1.17f,11.34f,0x907763,.035f);
                plank(j,12.66f,.17f,.78f,11.85f,.47f,stone,.18f);
                plank(j,18.07f,.26f,1.21f,.56f,.73f,cream,.15f);
                if(arcade){
                    for(float sign:{-1.f,1.f})
                        panel(j+sign*.3f,7.42f,.42f,.105f,9.95f,cream,.14f);
                    panel(j,17.26f,.46f,.96f,.49f,ashlar,.085f);
                    panel(j,17.52f,.48f,1.2f,.17f,cream,.135f);
                    plank(j,7.14f,.27f,1.09f,.81f,.68f,cream);
                }
            }
        }

    };
    auto roof=[&](float x,float z,float w,float d,float y,float h,bool steep){
        // Broken-pitch mansards with concave copper hips and leaded seams.
        float W=w*.5f+.22f,D=d*.5f+.22f;
        auto ring=[&](float dy,float b){
            return std::array<V,4>{{{x-W+b,y+dy,z+D-b},{x+W-b,y+dy,z+D-b},
                                     {x+W-b,y+dy,z-D+b},{x-W+b,y+dy,z-D+b}}};
        };
        float shoulder=steep?h*.61f:.32f;
        auto low=ring(0,0),mid=ring(shoulder,steep?2.27f:.38f);
        float inset=std::min(W,D)*.89f;
        auto ridge=ring(h,inset);
        for(int j=0;j<4;j++){
            int k=(j+1)%4;
            // Vertical seams lap the lower pitch up to the copper hip.
            m.quad(low[j],low[k],mid[k],mid[j],steep?0x585254:slate);
            if(steep){
                V side=norm(low[k]-low[j]),out=cross(side,up);
                int strips=int(length(low[k]-low[j])/1.34f);
                for(int h=1;h<strips;h++){
                    float t=float(h)/strips;
                    V a=lerp(low[j],low[k],t)+out*.049f;
                    V b=lerp(mid[j],mid[k],t)+out*.049f;
                    m.quad(a,a+side*.057f,b+side*.057f,b,0x38383a,.035f);
                }
            }
            m.quad(mid[j],mid[k],ridge[k],ridge[j],verdigris,.046f);
            m.beam(mid[j],mid[k],.31f,copper,.06f);
            m.beam(mid[j],ridge[j],.22f,copper,.057f);
            if(steep){
                V across=norm(low[k]-low[j]);
                V normal=cross(across,up);
                V a=low[j]+normal*.072f,b=mid[j]+normal*.072f;
                m.quad(a,a+across*1.65f,b+across*.92f,b,copper,.064f);
                V c=low[k]+normal*.072f,d=mid[k]+normal*.072f;
                m.quad(c-across*1.65f,c,d,d-across*.92f,copper,.064f);
                int bays=int(length(low[j]-low[k])/6.9f);
                for(int i=1;i<bays;i++){
                    V p=lerp(low[j],low[k],float(i)/bays)-normal*.54f;
                    auto face=[&](float offset,float y0,float ww,float hh,C c){
                        V l=p+normal*offset-across*(ww*.5f)+up*y0;
                        m.quad(l,l+across*ww,l+across*ww+up*hh,l+up*hh,c,.07f);
                    };
                    m.box(p-normal*.65f+up*1.48f,{j%2?1.84f:2.14f,2.93f,j%2?2.14f:1.84f},slate);
                    face(.31f,.66f,1.51f,1.98f,stone);
                    face(.355f,.78f,1.25f,1.71f,iron);
                    face(.38f,.78f,.083f,1.71f,stone);
                    face(.39f,1.91f,1.25f,.086f,stone);
                    face(.45f,2.53f,2.34f,.27f,bronze);
                    V tip=p+normal*.51f+up*2.85f;
                    m.beam(tip-across*1.23f,tip+across*1.23f,.26f,copper);
                    m.quad(tip-across*1.23f,tip+across*1.23f,tip+across*1.23f-normal*2.4f,tip-across*1.23f-normal*2.4f,copper);
                }
            }
            int lines=int(length(mid[k]-mid[j])/1.71f);
            for(int i=1;i<lines;i++){
                float alpha=float(i)/lines;
                V a=lerp(mid[j],mid[k],alpha),b=lerp(ridge[j],ridge[k],alpha),t=norm(mid[k]-mid[j])*.076f;
                m.quad(a,a+t+up*.042f,b+t+up*.042f,b,bronze);
            }
        }
        // Raised metal ridge and lightning rods on the projecting pavilions.
        if(steep && (w<16 || d>40)){
            for(float sign:{-1.f,1.f}){
                V p{x+sign*(W-inset)*.89f,y+h,z};
                m.cyl(p,.34f,.19f,.49f,6,bronze);
                m.cyl(p+up*.48f,.12f,.028f,1.48f,6,bronze);
            }
        }
        block(x,z,y+h-.18f,2*(W-inset),2*(D-inset),.27f,copper,.03f);
    };
    // Wings meet at their party walls. The final two masks select visible and ornate elevations.
    auto wing=[&](float x,float z,float w,float d,int order,int sides,int ornate){
        float cornice=order?24.f:19.f;
        auto belt=[&](float y,float h,float ext,C c,float g){block(x,z,y,w+ext,d+ext,h,c,g);};
        belt(-.24f,6.74f,0,ashlar,.13f);
        belt(6.5f,cornice-6.5f,0,stucco,.17f);
        belt(.1f,.65f,.51f,stone,.1f);
        belt(5.97f,.31f,.57f,reveal,.028f);
        belt(6.27f,.49f,1.03f,cream,.16f);
        belt(18.54f,.48f,1.08f,cream,.17f);
        belt(cornice-.93f,.28f,.84f,ashlar,.06f);
        belt(cornice-.57f,.62f,1.71f,cream,.18f);
        belt(cornice+.05f,.84f,.22f,ashlar,.04f);
        belt(cornice-1.35f,.43f,.74f,reveal,.033f);
        belt(cornice-1.48f,.15f,.95f,stone,.13f);
        belt(cornice+.87f,.22f,.73f,cream,.16f);
        for(int i=0;i<4;i++) if(sides&(1<<i)){
            float angle=i*PI*.5f, span=i%2?d:w;
            V o=V{x,0,z}+yawed({0,0,.5f*(i%2?w:d)},angle);
            if(ornate&(1<<i)){
                V u=yawed({1,0,0},angle), n=yawed({0,0,1},angle);
                int posts=int(span/.72f);
                for(int k=0;k<posts;k++){
                    V a=o+u*(span*((k+.5f)/posts-.5f)) + n*.43f + up*(cornice+.04f);
                    float r=k%6?.119f:.31f;
                    m.quad(a-u*r,a+u*r,a+u*r+up*.84f,a-u*r+up*.84f,cream,.13f);
                    a-=up*1.41f;
                    m.quad(a-u*.13f,a+u*.13f,a+u*.19f+up*.45f,a-u*.19f+up*.45f,stone,.07f);
                }
            }
            facade(o,angle,span,std::max(2,int(roundf(span/4.58f))),order,ornate&(1<<i));
        }
        roof(x,z,w,d,cornice+1.1f,order==2?4.1f:order?8.65f:6.5f,order!=2);
    };
    auto portico=[&](float x,float z,float w,int bays,bool gable){
        float y=18.98f, pitch=(w-2.2f)/bays;
        block(x,z+1.47f,0,w,3,6.64f,ashlar,.1f);
        block(x,z+1.59f,6.29f,w+.88f,3.37f,.67f,cream,.16f);
        for(int k=1;k<=10;k++){
            V a{x-w*.5f,.56f*k,z+2.994f};
            m.quad(a,a+V{w,0,0},a+V{w,.082f,0},a+up*.082f,0x62534d);
        }
        for(int i=0;i<=bays;i++){
            float xx=x+(i-.5f*bays)*pitch;
            column({xx,6.94f,z+2.15f},11.43f,.67f);
            if(i){
                float mid=xx-pitch*.5f;
                block(mid,z+3.02f,.25f,2.9f,.13f,3.64f,iron);
                V o{mid,3.89f,z+3.09f};
                for(int j=0;j<10;j++){
                    auto arc=[&](int t){return V{cosf(t*PI/10),sinf(t*PI/10),0};};
                    V a=arc(j),b=arc(j+1);
                    m.tri(o,o+a*1.45f,o+b*1.45f,iron);
                    m.quad(o+a*1.45f,o+a*1.78f,o+b*1.78f,o+b*1.45f,stone,.15f);
                }
                block(mid,z+3.102f,.29f,.099f,.13f,4.98f,0xba9059,.25f);
                block(mid,z+3.11f,3.76f,2.91f,.14f,.16f,stone,.12f);
                block(mid,z+3.17f,5.29f,.56f,.53f,.69f,cream,.13f);
                for(float sign:{-1.f,1.f}){
                    block(mid+sign*1.57f,z+3.04f,.27f,.27f,.24f,3.57f,stone,.09f);
                    block(mid+sign*1.61f,z+3.13f,3.67f,.7f,.42f,.31f,cream,.12f);
                    m.beam(o+V{0,0,.084f},o+V{sign,.99f,.084f},.09f,ashlar);
                }
                for(int j=0;j<7;j++)block(xx-pitch*(j+.5f)/7,z+3.09f,6.94f,.23f,.23f,.83f,cream,.13f);
            }
        }
        block(x,z+3.08f,7.74f,w,.38f,.26f,cream,.18f);
        block(x,z+1.64f,y-.78f,w+.69f,3.78f,1.21f,stone,.18f);
        block(x,z+1.72f,y+.29f,w+1.11f,3.9f,.49f,cream,.19f);
        if(gable){
            V a{x-w*.5f,y+.77f,z+3.52f},b{x+w*.5f,y+.77f,z+3.52f},c{x,y+5.82f,z+3.52f};
            m.tri(a,b,c,stone,.21f);
            V back{0,0,-3.65f};
            for(V e:{a,b}){
                m.quad(e,c,c+back,e+back,slate);
                m.beam(e,c,.69f,cream,.26f);
                m.beam(e-up*.46f,c-up*.46f,.23f,reveal,.06f);
            }
            m.sphere({x,y+2.88f,z+3.54f},{1.4f,1.55f,.46f},9,5,cream,.24f);
        }
    };

    // OpenStreetMap relation 6486918, local metres. The north court is open
    // to the west. The library runs across the back of the enclosed court.
    wing(5,31,40,22,2,15,5);
    wing(7,3.5f,36,31,0,14,0);
    portico(5,42,29.7f,6,true);
    for(float s:{-1.f,1.f}){
        float x=s>0?65.5f:-65.5f;
        float near=s>0?30.5f:-25;
        wing(near,30.5f,s>0?11:20,21,0,5,1);
        wing(x,37.5f,60,37,1,15,5);
        portico(x,56,39.8f,8,false);
    }
    wing(127,28.5f,63,18,0,5,1);
    wing(146.5f,3,23,33,0,10,0);
    wing(120.5f,3,29,33,0,13,0);
    wing(-125,26.5f,59,15,0,5,1);
    wing(-137,-.5f,34,29,0,12,0);
    wing(-167.5f,17.5f,27,19,0,15,9);
    wing(-112.5f,-12,15,62,0,10,0);
    wing(-17,-12,12,62,0,10,0);
    wing(-65.5f,-66.5f,109,47,0,15,4);
    wing(-63,-65.5f,39,55,1,5,4);
    for(float x:{-110.f,-21.f})wing(x,-66.75f,19.8f,50,1,5,4);
    // Királyi Lovarda, way 753428261, rotated away from the palace grid.
    size_t first=m.v.size();
    wing(0,0,59,18,0,15,0);
    for(size_t j=first;j<m.v.size();++j){
        auto& v=m.v[j];
        v.p=yawed(v.p,.146f)+V{69.4f,0,-83.2f};
        v.n=yawed(v.n,.146f);
    }

    // Paired engaged columns on the circular drum. Each roof rib follows a meridian.
    constexpr float dz=22.f;
    auto round=[&](float y,float a,float b,float h,C c,float glow=.12f){
        m.cyl({0,y,dz},a,b,h,48,c,glow);
    };
    round(26,14.1f,14.1f,5.41f,stone,.18f);
    round(29.28f,14.19f,14.46f,.38f,cream,.13f);
    round(29.62f,14.15f,14.15f,1.08f,ashlar,.07f);
    round(30.68f,14.14f,14.59f,.77f,cream,.22f);
    round(31.41f,12.47f,12.47f,13.49f,stone,.23f);
    round(39.6f,12.62f,12.62f,.29f,cream);
    round(44.3f,13.87f,14.72f,1.26f,cream,.25f);
    round(45.57f,13.65f,13.65f,2.09f,stone,.2f);
    round(47.64f,14.f,14.f,.41f,cream,.23f);
    auto radial=[](float a){return V{sinf(a),0,cosf(a)};};
    for(int i=0;i<104;i++){
        float angle=i*PI/52;
        V p=radial(angle)*14.19f+V{0,30.14f,dz};
        m.box(p,{i%13==0?1.06f:.35f,1.09f,.44f},cream,.12f,angle);
    }
    for(int i=0;i<8;i++){
        float angle=i*PI*.25f;
        for(float side:{-1.f,1.f}){
            V n=radial(angle+side*.299f);
            column(n*13.02f+V{0,31.44f,dz},13.17f,.79f);
        }
        V n=radial(angle),u=cross(up,n);
        for(float y:{32.82f,40.57f}){
            float h=y<40?4.65f:2.39f;
            V p=n*12.57f+V{0,y,dz};
            m.box(p+up*(h*.5f),{2.75f,h,.28f},reveal,.03f,angle);
            m.box(p+up*(h*.5f)+n*.12f,{2.41f,h-.28f,.18f},0xa87d53,.48f,angle);
            for(float sign:{-1.f,1.f})
                m.box(p+up*(h*.5f)+u*(sign*1.44f)+n*.19f,{.35f,h,.43f},cream,.14f,angle);
            if(y>40)
                m.box(p+up*h+n*.19f,{3.66f,.35f,.71f},cream,.15f,angle);
            else
                m.box(p+up*2.f+n*.28f,{2.44f,.13f,.12f},bronze,.04f,angle);
            m.beam(p+n*.24f,p+n*.24f+up*h,.15f,bronze);
            m.box(p-up*.18f,{3.66f,.32f,1.13f},cream,.17f,angle);
            if(y<40){
                V o=p+up*h+n*.18f;
                for(int j=0;j<12;j++){
                    auto pt=[&](int k){ return u*cosf(k*PI/12)+up*sinf(k*PI/12); };
                    V a=pt(j),b=pt(j+1);
                    m.tri(o,o+a*1.21f,o+b*1.21f,0xa87d53,.48f);
                    m.quad(o+a*1.21f,o+a*1.56f,o+b*1.56f,o+b*1.21f,cream,.19f);
                }
            }
        }
    }
    round(43.87f,12.74f,13.96f,.47f,reveal,.06f);
    round(45.46f,14.8f,14.81f,.26f,stone);
    round(47.99f,14.02f,13.61f,.25f,bronze);
    for(int i=0;i<16;i++){
        float angle=i*PI/8;
        V n=radial(angle),u=cross(up,n);
        V p=n*13.71f+V{0,46.69f,dz};
        if(i%2){
            m.box(p,{1.37f,2.05f,.74f},cream,.15f,angle);
            continue;
        }
        for(int k=0;k<16;k++){
            auto edge=[&](int t){return u*cosf(t*PI/8)+up*sinf(t*PI/8);};
            V a=edge(k),b=edge(k+1);
            m.tri(p,p+a*.61f,p+b*.61f,iron);
            m.quad(p+a*.61f,p+a*.89f+n*.2f,p+b*.89f+n*.2f,p+b*.61f,cream,.15f);
        }
    }
    // Radial copper sheets darken around the skirt and along standing seams.
    auto dome=[](float a,float t){return V{13.59f*sinf(a)*cosf(t),48.f+15.f*sinf(t),dz+13.59f*cosf(a)*cosf(t)};};
    for(int i=0;i<96;i++){
        float a=PI*i/48,b=PI*(i+1)/48;
        unsigned grain=(i+27u)*2654435761u;
        grain=(grain^(grain>>15))*2246822519u;
        float stain=.035f+.19f*float((grain>>12)&255)/255.f;
        for(int j=0;j<27;j++){
            auto latitude=[](int row){return row<15?row*.027f:.405f+(row-15)*.0843f;};
            float t=latitude(j),q=latitude(j+1);
            V p=dome(a,t),r=dome(a,q);
            float patina=t-stain+.127f*float((grain>>(j%19))&15)/15.f;
            C color=patina<.06f?0x254741:patina<.14f?0x416a64:patina<.19f?0x60938a:(grain%3==1?0x81b5a7:0x88bfb2);
            m.quad(p,dome(b,t),dome(b,q),r,color,.115f);
            if(i%6==0)m.beam(p,r,.26f,bronze,.064f);
            if(j%3==1){
                V n=V{sinf(a)*cosf(t),sinf(t),cosf(a)*cosf(t)}*.024f;
                m.quad(p+n,dome(b,t)+n,dome(b,t+.004f)+n,dome(a,t+.004f)+n,0x416e66,.053f);
            }
        }
    }
    round(62.72f,2.62f,2.59f,.39f,bronze);
    round(63.09f,2.13f,2.13f,1.45f,verdigris);
    round(64.46f,2.51f,.46f,.83f,copper);
    round(65.17f,.43f,.07f,3.99f,bronze);
    m.sphere({0,67.45f,dz},{.38f,.41f,.38f},8,5,gold,.46f);

    // The Savoy terrace and the two smaller walks step into the hillside.
    constexpr C gravel=0xb59e81, foliage=0x435932;
    auto paving=[&](float x,float z,float w,float d,float y,C c){
        block(x,z,y-.46f,w,d,.46f,c,.025f);
    };
    auto lamp=[&](float x,float z,float y){
        V p{x,y,z};
        m.cyl(p,.41f,.19f,1,6,bronze);
        m.cyl(p+up,.145f,.08f,3.76f,6,iron);
        m.cyl(p+up*4.52f,.15f,.44f,.32f,6,bronze);
        m.cyl(p+up*4.84f,.28f,.435f,.77f,6,0xffd78d,2.7f);
        m.cyl(p+up*5.61f,.51f,.07f,.35f,6,bronze);
    };
    auto tree=[&](float x,float z,float y,float h){
        rnd();
        avenueTree(m,{x,y,z},h,seed,z>=110 && fabsf(x)<85);
    };
    uint32_t bedSeed=12041;
    auto parterre=[&](float x,float z,float y,float w,float d){
        block(x,z,y,w,d,.31f,stone);
        block(x,z,y+.32f,w-.55f,d-.55f,.13f,foliage,.04f);
        for(float s:{-1.f,1.f}){
            block(x+s*(w*.5f-.89f),z,y+.36f,1.13f,d-1,.71f,0x314729);
            block(x,z+s*(d*.5f-.89f),y+.36f,w-1,1.13f,.71f,0x314729);
            for(float t:{-1.f,1.f})
                shrub(m,{x+s*(w*.5f-1),y+.46f,z+t*(d*.5f-1)},1.32f,1.94f,++bedSeed);
            // Mirrored rose drifts inside the two long boxwood borders.
            for(int i=-7;i<=7;i++){
                float u=i/7.f;
                if(d<8 && abs(i)<2)continue;
                V p{x+u*(w*.5f-3),y+.44f,z+s*(d*.5f-2.35f-.54f*(1-u*u))};
                shrub(m,p,.96f,1.08f+.16f*cosf(i*2.3f),++bedSeed,abs(i)<4?0xdc6176:0xffc8a1);
            }
            m.beam({x-w*.42f,y+.57f,z-d*.39f*s},{x+w*.42f,y+.57f,z+d*.39f*s},.7f,0x273e25);
        }
        m.cyl({x,y+.46f,z},2.27f,2.27f,.48f,14,0xa15839,.06f);
        m.cyl({x,y+.88f,z},1.67f,1.41f,.34f,14,0xc18449,.11f);
        for(int j=0;j<7;j++)shrub(m,V{x,y+1.19f,z}+radial(2*PI*j/7)*.87f,
                                   .68f,.86f,++bedSeed,0xc5344d);
        shrub(m,{x,y+1.19f,z},.82f,1.23f,++bedSeed,0xffe3b0);
    };
    // The north garden ends before the funicular, which cuts across the hillside.
    paving(-2,-23,333,166,.125f,0xaa987f);
    paving(-174,8,19,59,.125f,gravel);
    // Clothe the library terrace where the hill falls away to the south.
    auto wallRun=[&](V a,V b,float drop){
        float d=length(b-a);V dir=(b-a)/d,n={dir.z,0,-dir.x};
        V mid=(a+b)*.5f;
        float yaw=atan2f(-dir.z,dir.x);
        m.box(mid-up*(drop*.5f),{d+.9f,drop,2.4f},0x9b8c74,0,yaw);
        m.box(mid+up*.46f,{d+1.55f,1.35f,2.51f},ashlar,.05f,yaw);
        m.box(mid+up*1.2f,{d+1.76f,.23f,2.78f},stone,.04f,yaw);
        for(float k=1.4f;k<d;k+=5.61f){
            V q=a+dir*k;
            m.box(q-up*(.48f*drop),{1.27f,drop,3.25f},0x99846c,.03f,yaw);
            for(float j:{-1.f,1.f}){
                m.box(q+dir*2.4f+n*(1.21f*j)-up*3.05f,{.65f,1.63f,.075f},0x3c332a,0,yaw);
            }
        }
    };
    wallRun({-183,.12f,36},{-183,.12f,-21},47);
    wallRun({-183,.12f,-21},{-168,.12f,-21},41);
    wallRun({-168,.12f,-21},{-168,.12f,-106},47);
    wallRun({-168,.12f,-105},{166,.12f,-105},38);
    wallRun({-183,.12f,36},{-170,.12f,36},47);
    wallRun({-170,.12f,36},{-170,.12f,100},44);
    // Újvilág-kert backs onto the southern wall.
    parterre(-144.5f,-45,.14f,35,25);
    parterre(-144.5f,-81,.14f,34,26);
    for(int j=0;j<6;j++)tree(-160.5f+rnd()*4,-32-12*j,.17f,7+rnd()*4);
    for(int j=0;j<3;j++)parterre(122.f,-34.f-23*j,.14f,33,13);
    for(int j=0;j<2;j++)parterre(22.f,-29.f-37*j,.14f,37,22);
    paving(-19,79,315,38,.125f,gravel);
    paving(-64,-12.5f,81,61,.149f,0xbfae95);
    paving(0,69,104,46,.18f,0xcbb49a);
    for(float s:{-1.f,1.f}){
        for(int row=0;row<2;row++){
            parterre(s*31,58+21.f*row,.18f,29,14);
            parterre(s*(s>0?124:131),59+19.f*row,.125f,37,13);
        }
        for(int i=0;i<9;i++)tree(s*((s>0 && i<2?141:163)+rnd()*2),79-20.f*i,.12f,7+rnd()*7);
        for(int i=0;i<4;i++)tree(s*(59+13.f*i),81,.125f,6+rnd()*4);
        for(int i=0;i<3;i++)lamp(s*11,52+16.f*i,.18f);
        for(float x:{48.f,72.f,94.f,117.f,148.f}) lamp(s*x,69,.15f);
    }
    for(int i=0;i<2;i++)parterre(53.f+31*i,-21.f,.14f,24,17);
    for(float x:{-124.f,-81.f,54.f,88.f})for(int i=0;i<4;i++) lamp(x,-6-17.f*i,.15f);
    // Raised basin in the enclosed lion courtyard.
    m.cyl({-64,.14f,-12},9.8f,9.8f,.72f,28,stone);
    m.cyl({-64,.86f,-12},9.17f,9.17f,.11f,28,0x578080,.12f);
    m.cyl({-64,.97f,-12},3.68f,1.42f,4.04f,14,bronze);
    m.cyl({-64,4.71f,-12},1.75f,4.59f,1.15f,16,stone,.11f);
    m.cyl({-64,5.86f,-12},1.27f,.38f,3.25f,14,bronze);
    // Mounted bronze of Prince Eugene. The horse faces across the terrace.
    V base{0,.17f,68};
    for(int i=0;i<4;i++)block(0,68,.17f+.36f*i,11.f-i,7.6f-i*.76f,.36f,stone,.12f);
    block(0,68,1.61f,6.85f,4.13f,4.12f,ashlar,.14f);
    block(0,70.09f,2.37f,5.37f,.21f,2.4f,bronze);
    block(0,68,5.72f,8.64f,5.33f,.61f,cream,.14f);
    V horse=base+up*6.16f;
    auto cast=[&](V p,V radii){m.sphere(horse+p,radii,10,6,bronze,.06f);};
    auto limb=[&](V p,V q,float r){m.rod(horse+p,horse+q,r,8,bronze,.06f);};
    cast({0,2.68f,0},{2.31f,1.08f,.83f});
    limb({1.32f,2.79f,0},{2.11f,4.38f,0},.59f);
    cast({2.37f,4.42f,0},{.73f,.54f,.43f});
    limb({2.56f,4.45f,0},{3.12f,3.87f,0},.32f);
    limb({-1.73f,3.11f,0},{-3.12f,1.05f,0},.28f);
    for(float s:{-1.f,1.f}){
        V hock{-1.52f+s*.49f,1.17f,s*.51f};
        limb({-1.31f,2.4f,.42f*s},hock,.28f);
        limb(hock,hock+V{.31f,-1.15f,0},.18f);
        V knee{1.87f,.98f+s*.77f,s*.51f};
        limb({1.44f,2.41f,.42f*s},knee,.24f);
        limb(knee,knee+V{-.47f,-.86f,0},.16f);
        limb({-.42f,3.97f,0},{.16f,2.2f,s*.96f},.24f);
        limb({-.28f,4.99f,s*.33f},{1.13f,4.04f,s*.5f},.15f);
    }
    cast({-.38f,4.23f,0},{.49f,1.07f,.59f});
    cast({-.28f,5.61f,0},{.41f,.5f,.4f});
    cast({-.41f,5.96f,0},{.68f,.16f,.67f});

    auto terrace=[&](float w,float z,float y,float depth){
        float cut=z<110?32:z<130?29:20;
        block(-cut*.5f,z-depth*.5f,y-16,w-cut,depth,16,rampart,.067f);
        block(-cut*.5f,z-depth*.5f,y-.56f,w-cut+.81f,depth+.59f,.56f,gravel,.06f);
        block(-cut*.5f,z,y-1.52f,w-cut+.67f,1.1f,.46f,ashlar,.06f);
        for(float s:{-1.f,1.f}){
            float len=w*.5f-11.5f-(s>0?cut:0);
            block(s*(len*.5f+11.5f),z,y,len,1.07f,1.04f,rampart,.07f);
            block(s*(len*.5f+11.5f),z,y+1.04f,len,1.42f,.3f,stone,.15f);
            for(int i=0;i<int(len/8);i++){
                float x=s*(13+8.f*i);
                block(x,z+.23f,y-13.12f,1.92f,1.73f,12.77f,0xa48c74,.081f);
                block(x,z,y,1.77f,1.65f,1.51f,ashlar,.08f);
                block(x,z,y+1.51f,1.97f,1.96f,.4f,stone,.12f);
                if(i%3==0)lamp(x,z-1.41f,y);
                block(x+s*4,z+.05f,y-5.4f,.58f,.13f,2.02f,0x453b33);
            }
        }
    };
    terrace(341,102,.105f,18);
    terrace(312,121,-9.77f,19.14f);
    terrace(264,138,-19.92f,17.15f);
    auto flight=[&](float z,float y,float run,float drop){
        for(int k=0;k<41;k++){
            float d=k*run/41;
            block(0,z+d+run/82,y-drop-.48f,20.1f,run/41+.018f,drop*(41-k)/41+.48f,stone,.09f);
        }
        for(float s:{-1.f,1.f}){
            V a{10.27f*s,y+.8f,z},b=a+V{0,-drop,run};
            m.beam(a,b,1.12f,cream,.13f);
            for(int i=0;i<=10;i++){
                V p=lerp(a,b,i*.1f);
                block(p.x,p.z,y-drop-.46f,1.58f,run*.1f+.01f,p.y-(y-drop)+.52f,rampart,.07f);
            }
            lamp(a.x,a.z,y+.75f);
        }
    };
    flight(102,.11f,16.32f,9.88f);
    flight(121,-9.77f,15.58f,10.15f);
    // A projecting belvedere closes the last flight above the wooded slope.
    block(0,139.7f,-34.1f,23.1f,4.4f,14.18f,rampart,.065f);
    block(0,139.7f,-20.6f,23.72f,4.62f,.71f,stone,.09f);
    block(0,141.74f,-18.92f,23.76f,.8f,.32f,cream,.14f);
    for(int i=-14;i<=14;i++)block(.79f*i,141.74f,-19.89f,.32f,.43f,1.04f,stone,.1f);
    for(float s:{-1.f,1.f}){
        block(s*11.46f,139.8f,-19.94f,.91f,4.33f,1.32f,ashlar,.1f);
        lamp(s*11.46f,141.72f,-18.62f);
    }
    for(float s:{-1.f,1.f}){
        for(int i=0;i<11;i++){
            tree(s*(24+(s>0?9.4f:12.f)*i),111+rnd()*3,-9.77f,6+rnd()*7);
            if(i<9)tree(s*(25+(s>0?10.f:11.f)*i),128+rnd()*5,-19.92f,8+rnd()*8);
        }
        for(int i=0;i<3;i++) parterre(s*(43+i*33),94,.125f,26,6.99f);
    }
    // Stone corner beside the upper funicular station, carried down to the slope.
    block(144.5f,94,-24,12,16,24,rampart,.067f);
    block(144.5f,94,-.56f,12.6f,16.4f,.66f,gravel,.06f);
    for(float y:{-9.6f,-1.5f}) block(144.5f,94,y,12.5f,16.5f,.46f,ashlar,.06f);
    for(float z:{87.f,91.6f,96.4f,101.f}) block(150.6f,z,-24,.7f,1.5f,22.5f,0xa48c74,.081f);
    for(float z:{89.3f,94.f,98.7f}) for(float y:{-6.4f,-15.f}) block(150.55f,z,y,.14f,.58f,2.02f,0x453b33);
    // The Turul on its post, head towards the river.
    {
        V p{146.8f,.1f,96.5f};
        block(p.x,p.z,.1f,5.2f,5.2f,.7f,stone,.12f);
        block(p.x,p.z,.8f,3.8f,3.8f,2.4f,ashlar,.1f);
        block(p.x,p.z,3.2f,4.3f,4.3f,.36f,cream,.16f);
        m.cyl({p.x,3.56f,p.z},1.35f,1.05f,5.4f,12,stone,.2f);
        m.cyl({p.x,8.96f,p.z},1.1f,1.75f,.6f,12,cream,.22f);
        Mesh bird;
        crossings::turul(bird,{});
        m.append(bird,{p.x,10.76f,p.z},-PI*.5f,3);
    }
    // Habsburg gate beside the Turul, then the steps down to the middle terrace.
    for(float x:{139.2f,144.f}){
        block(x,101.4f,.1f,1.15f,1.15f,4.7f,stone,.14f);
        block(x,101.4f,4.8f,1.55f,1.55f,.36f,cream,.18f);
        m.sphere({x,5.66f,101.4f},{.45f,.6f,.45f},8,5,stone,.2f);
    }
    for(float x=139.95f;x<143.4f;x+=.3f){
        block(x,101.4f,.1f,.09f,.09f,3.5f,iron);
        block(x,101.4f,3.6f,.17f,.13f,.26f,gold,.3f);
    }
    for(float y:{.5f,2.9f})block(141.6f,101.4f,y,3.7f,.14f,.15f,iron);
    for(int i=0;i<8;i++){
        auto arc=[&](int k){return V{141.6f-1.85f*cosf(k*PI/8),3.6f+1.2f*sinf(k*PI/8),101.4f};};
        m.beam(arc(i),arc(i+1),.15f,iron);
    }
    m.sphere({141.6f,5.05f,101.4f},{.34f,.44f,.2f},8,4,gold,.4f);
    for(float x=144.9f;x<150.6f;x+=.42f)block(x,101.6f,.1f,.08f,.08f,1.5f,iron);
    block(147.7f,101.6f,1.5f,5.9f,.13f,.13f,iron);
    // A short landing inside the gate, then one flight along the upper wall
    // down to the end of the middle terrace.
    block(141.6f,103.9f,-26,5,3.9f,26.1f,rampart,.067f);
    for(int i=0;i<30;i++){
        float y=.1f-9.87f*(i+1)/30;
        block(139.1f-.4f*(i+.5f),103.9f,-26,.42f,3.9f,y+26,stone,.09f);
    }
    for(float z:{102.15f,105.65f}){
        V a{139.1f,1.1f,z},b{127.1f,-8.77f,z};
        m.beam(a,b,.42f,cream,.14f);
        for(int i=0;i<=8;i++){
            V p=lerp(a,b,i/8.f);
            block(p.x,z,p.y-1.1f,.36f,.36f,1.1f,cream,.14f);
        }
    }
    block(141.6f,105.65f,.1f,5,.45f,1.1f,ashlar,.08f);
    block(143.9f,103.9f,.1f,.45f,3.9f,1.1f,ashlar,.08f);
    for(float x:{130.f,135.f,141.6f}) block(x,105.95f,-25,1.3f,.5f,x>139?24.6f:13.f+(x-130)*.8f,0xa48c74,.081f);
    lamp(126.6f,105.6f,-9.72f);
    // Matthias fountain on the court face of the north river wing.
    {
        constexpr float x=65.5f;
        constexpr C rock=0x9a9184,shade=0x837b70,water=0x578080;
        auto ball=[&](V p,V r,C c){m.sphere(p,r,7,4,c,.06f);};
        auto rod=[&](V a,V b,float r){m.rod(a,b,r,6,bronze,.07f);};
        // Stone frame: end piers, paired columns and a broken pediment.
        block(x,18.55f,0,13.4f,.7f,8.2f,ashlar,.09f);
        for(float s:{-1.f,1.f}){
            block(x+s*6.2f,17.9f,0,1.3f,1.5f,1.6f,stone,.12f);
            for(float d:{4.9f,6.35f})column({x+s*d,1.6f,17.8f},6.2f,.34f);
            m.beam({x+s*6.9f,8.9f,18},{x+s*.9f,10.7f,18},.55f,cream,.2f);
        }
        block(x,18.1f,7.8f,14.2f,1.5f,.8f,stone,.16f);
        block(x,18.1f,8.6f,14.8f,1.8f,.26f,cream,.2f);
        ball({x,10.55f,18},{.8f,.95f,.4f},stone);
        // Basin with water.
        block(x,15.4f,0,12.4f,5.2f,.35f,stone,.1f);
        block(x,15.4f,.35f,11.4f,4.2f,.3f,water,.12f);
        block(x,13.05f,.35f,12,.45f,.7f,cream,.16f);
        for(float s:{-1.f,1.f})block(x+s*5.9f,15.4f,.35f,.45f,5.2f,.7f,cream,.16f);
        // Piled rocks.
        const std::pair<V,V> rocks[]={
            {{-3.6f,1.1f,17},{1.5f,1.1f,1.1f}},{{-1.6f,1.4f,16.4f},{1.7f,1.5f,1.3f}},
            {{.6f,1.6f,16.7f},{2.1f,1.9f,1.4f}},{{2.9f,1.2f,16.5f},{1.8f,1.2f,1.2f}},
            {{4.1f,.9f,17.2f},{1.1f,1,.9f}},{{-.8f,3.2f,17.3f},{1.6f,1.4f,1.1f}},
            {{1.4f,3,17.4f},{1.5f,1.2f,1}},{{.2f,4.5f,17.5f},{1.2f,1,.9f}}};
        int i=0;
        for(auto& r:rocks)ball(r.first+V{x,0,0},r.second,i++%2?rock:shade);
        // The hunter, standing on the top rock with a crossbow.
        V h{x+.2f,5.4f,17.3f};
        for(float s:{-1.f,1.f}){
            rod(h+V{s*.34f,0,0},h+V{s*.17f,1.2f,0},.15f);
            rod(h+V{s*.36f,2.25f,0},h+V{s*.55f,1.5f,-.35f},.11f);
        }
        ball(h+V{0,1.85f,0},{.43f,.75f,.33f},bronze);
        ball(h+V{0,2.82f,0},{.26f,.3f,.26f},bronze);
        block(h.x,h.z,h.y+3.02f,.72f,.52f,.14f,bronze);
        rod(h+V{-.7f,1.45f,-.45f},h+V{.75f,1.55f,-.45f},.07f);
        rod(h+V{.45f,1.1f,-.5f},h+V{.45f,1.98f,-.5f},.05f);
        // The fallen stag lies across the rocks below.
        V d{x-.3f,3.55f,15.75f};
        ball(d,{1.25f,.48f,.45f},bronze);
        rod(d+V{.95f,.1f,0},d+V{1.75f,-.25f,-.15f},.22f);
        ball(d+V{1.95f,-.35f,-.18f},{.38f,.22f,.22f},bronze);
        for(float s:{-1.f,1.f}){
            V a=d+V{1.85f,-.18f,-.18f+.12f*s},b=a+V{.25f,.55f,.45f*s};
            rod(a,b,.055f);
            rod(b,b+V{.45f,.25f,.1f*s},.045f);
            rod(b,b+V{-.15f,.5f,.1f*s},.045f);
            rod(d+V{-.75f,0,.2f*s},d+V{-1.35f,-.85f,.3f*s-.3f},.09f);
            rod(d+V{.6f,0,.2f*s},d+V{.3f,-.9f,.25f*s-.35f},.09f);
        }
        // Three hounds on the ledges, each looking up at the stag.
        for(V p:{V{x-3.5f,2.35f,16.2f},V{x+2.9f,2.6f,15.9f},V{x-1.9f,1.95f,14.9f}}){
            float s=p.x<x?1.f:-1.f;
            ball(p+V{0,.3f,0},{.62f,.3f,.27f},bronze);
            rod(p+V{s*.42f,.4f,0},p+V{s*.72f,.86f,0},.13f);
            ball(p+V{s*.85f,.94f,0},{.27f,.18f,.17f},bronze);
            for(float q:{-1.f,1.f}){
                rod(p+V{s*.35f,.25f,.13f*q},p+V{s*.5f,-.4f,.13f*q},.07f);
                rod(p+V{-s*.35f,.25f,.13f*q},p+V{-s*.52f,-.35f,.13f*q},.08f);
            }
            rod(p+V{-s*.55f,.4f,0},p+V{-s*.98f,.65f,0},.05f);
        }
        for(float q:{-2.3f,.9f,3.3f})
            m.beam({x+q,2.1f,15.35f},{x+q*1.12f,.7f,14.3f},.13f,0xbfd8d6,.35f);
    }
    // Lion Court gate: two stone lions outside and two inside. The casting
    // follows the seated Parliament lion with far fewer facets.
    {
        Mesh lion;
        constexpr C coat=0xcdbb9f,mane=0xb8a68c,dark=0x6f6355;
        auto lump=[&](float x,float y,float z,float w,float h,float d,C c){
            bool big=w>.2f;
            lion.sphere({x,y,z},{w,h,d},big?8:6,big?5:3,c,.05f);
        };
        auto lock=[&](V a,V b,V c,float width,C color){
            V direction=norm(c-a),side=norm(cross(direction,{0,0,1})),front=cross(side,direction);
            auto vertex=[&](int j,int k){
                float t=j/3.f;
                float r=j==3?.005f:width*(.5f+.62f*sinf(t*PI));
                V pt=a*((1-t)*(1-t))+b*(2*t*(1-t))+c*(t*t);
                float phi=k*PI*.5f+t*.72f;
                return pt+(side*cosf(phi)+front*(.73f*sinf(phi)))*r;
            };
            for(int j=0;j<3;j++)for(int k=0;k<4;k++)
                lion.quad(vertex(j,k),vertex(j,k+1),vertex(j+1,k+1),vertex(j+1,k),color,.05f);
        };
        lump(0,.543f,.271f,.459f,.506f,.701f,coat);
        lump(0,.967f,-.103f,.436f,.675f,.481f,coat);
        lump(0,1.329f,-.184f,.511f,.523f,.519f,mane);
        lump(0,1.672f,-.316f,.491f,.504f,.445f,coat);
        lump(0,1.724f,-.568f,.301f,.326f,.294f,coat);
        lump(0,1.689f,-.768f,.117f,.175f,.133f,coat);
        lump(0,1.491f,-.804f,.172f,.101f,.157f,dark);
        lump(0,1.438f,-.786f,.158f,.081f,.149f,coat);
        lump(0,1.656f,-.917f,.118f,.062f,.074f,dark);
        for(int i=-2;i<=2;i++){
            float a=i*.206f;
            lock({a*.61f,1.241f,-.597f},{a,1.162f,-.699f},{a*.79f,.73f+.106f*abs(i),-.477f},.14f,i%2?coat:mane);
        }
        for(float d:{-1.f,1.f}){
            lump(d*.357f,.471f,.438f,.234f,.44f,.432f,coat);
            lump(d*.422f,.105f,.176f,.159f,.092f,.306f,coat);
            lump(d*.246f,.858f,-.286f,.162f,.443f,.217f,coat);
            lion.rod({d*.256f,.712f,-.333f},{d*.298f,.192f,-.536f},.128f,7,coat,.05f);
            lump(d*.298f,.141f,-.551f,.162f,.131f,.207f,coat);
            lump(d*.332f,1.967f,-.452f,.113f,.156f,.097f,mane);
            lump(d*.129f,1.755f,-.812f,.074f,.061f,.049f,dark);
            lump(d*.154f,1.817f,-.792f,.132f,.046f,.065f,coat);
            lump(d*.084f,1.568f,-.848f,.109f,.093f,.119f,coat);
            lump(d*.136f,1.48f,-.747f,.13f,.143f,.134f,coat);
            for(int i=0;i<3;i++){
                float f=i*.112f;
                lock({d*(.164f+f),1.82f,-.635f},{d*(.485f+f*.27f),1.461f,-.774f+f*.39f},
                     {d*(.255f+f*.89f),1.132f+.26f*f,-.621f+f*.31f},.14f,i%2?mane:coat);
                lock({d*(.024f+f),1.945f,-.649f},{d*(.134f+f),2.244f,-.48f},
                     {d*(.206f+f),1.867f,-.127f},.13f,i%2?coat:mane);
            }
            for(int i=0;i<4;i++){
                float t=.5f+i*.75f;
                V p{d*.5f*sinf(t),1.7f,-.231f-.5f*cosf(t)};
                lock(p,p+V{d*.14f,-.3f,.05f},p+V{-d*.04f,-.62f,.14f},.16f,i%2?mane:coat);
            }
        }
        V tail{0,.48f,.821f};
        for(int i=1;i<=7;i++){
            float t=i*PI/7;
            V q{.641f*sinf(t*.73f),.101f+.379f*expf(-t*3),.095f+.787f*cosf(t)};
            lion.rod(tail,q,.05f,5,coat,.05f);tail=q;
        }
        for(float face:{-1.f,1.f}){
            float wall=face>0?-11.f:-23.f, z=-28;
            // Arched doorway over the facade.
            V o{wall+face*.55f,0,z},across{0,0,1},out{face,0,0};
            m.box(o+up*2.6f,{.2f,5.2f,4.6f},0x6d4a36,.05f);
            m.box(o+up*2.6f+out*.13f,{.08f,5.2f,.12f},iron);
            for(float s:{-1.f,1.f})m.box(o+across*(s*2.75f)+up*2.6f,{.8f,5.2f,.9f},stone,.14f);
            auto arc=[&](int k,float r){return o+up*(5.2f+r*sinf(k*PI/10))+across*(r*cosf(k*PI/10));};
            for(int k=0;k<10;k++){
                V t=o+up*5.2f+out*.02f;
                m.tri(t,arc(k,2.35f)+out*.02f,arc(k+1,2.35f)+out*.02f,0x4a3a30,.05f);
                m.beam(arc(k,2.7f)+out*.1f,arc(k+1,2.7f)+out*.1f,.72f,cream,.18f);
            }
            m.box(o+up*8.45f,{.95f,.5f,7.f},cream,.18f);
            for(float s:{-1.f,1.f}){
                V p{wall+face*2.3f,0,z+s*4.5f};
                m.box(p+up*.2f,{3.3f,.4f,2.1f},stone,.1f);
                m.box(p+up*.95f,{3.f,1.1f,1.75f},ashlar,.1f);
                m.box(p+up*1.65f,{3.3f,.3f,2.05f},cream,.18f);
                m.append(lion,p+up*1.8f,-face*PI*.5f,1.45f);
            }
        }
    }
    // South works below the palace. Footings run down into the hillside.
    {
        constexpr float base=-50;
        constexpr C wall=0xa89a85,roofRed=0xb4563f;
        auto curtain=[&](V a,V b,float top){
            float d=length(b-a),yaw=atan2f(-(b.z-a.z),b.x-a.x);
            V mid=(a+b)*.5f;
            m.box({mid.x,(base+top)*.5f,mid.z},{d+1.2f,top-base,2.4f},wall,.07f,yaw);
            m.box({mid.x,top+.2f,mid.z},{d+1.5f,.4f,2.8f},cream,.14f,yaw);
            for(float k=1.5f;k<d-1;k+=3.4f){
                V p=lerp(a,b,k/d);
                m.box({p.x,top+1,p.z},{1.7f,1.2f,2.5f},wall,.09f,yaw);
            }
        };
        curtain({-214,0,-34},{-214,0,80},-6);
        curtain({-214,0,-34},{-182,0,-21},-4);
        curtain({-214,0,74},{-181,0,36},-4);
        curtain({-214,0,48},{-229,0,50},-13);
        // Gate through the curtain, beside the tower.
        V gate{-215.3f,-16,12};
        m.box(gate+up*2.4f,{.3f,4.8f,3.8f},0x3c332d,0);
        for(float s:{-1.f,1.f})m.box(gate+V{-.2f,2.4f,s*2.35f},{.7f,4.8f,.9f},stone,.14f);
        auto arc=[&](int k,float r){return gate+V{-.2f,4.8f+r*sinf(k*PI/8),r*cosf(k*PI/8)};};
        for(int k=0;k<8;k++){
            m.tri(gate+V{-.15f,4.8f,0},arc(k,1.9f),arc(k+1,1.9f),0x3c332d,0);
            m.beam(arc(k,2.3f),arc(k+1,2.3f),.75f,stone,.14f);
        }
        // Mace Tower: slim shaft, corbelled head and a pointed cap.
        V t{-217,0,-2};
        m.cyl({t.x,base,t.z},5.6f,5,2-base,20,wall,.08f);
        m.cyl(t+up*2,5,6.3f,1.3f,20,ashlar,.1f);
        m.cyl(t+up*3.3f,6.1f,6.1f,3.4f,20,stone,.1f);
        m.cyl(t+up*6.7f,6.8f,6.8f,.35f,20,cream,.16f);
        m.cyl(t+up*7.05f,6.6f,.1f,10.5f,20,slate,.05f);
        m.cyl(t+up*17.4f,.16f,.04f,2.2f,6,gold,.4f);
        for(int i=0;i<10;i++){
            float a=i*PI/5;
            m.box(t+radial(a)*6.08f+up*5.1f,{.8f,1.6f,.2f},0x3a3333,0,a);
            m.box(t+radial(a)*5.1f+up*(i%2?-3.f:-8.f),{.45f,1.5f,.25f},0x3a3333,0,a);
        }
        // Gate house with a steep tiled roof, gable to the south.
        V h{-222,0,62};
        m.box({h.x,(base-2)*.5f,h.z},{11,-2-base,9},0xb3a590,.1f);
        m.box({h.x,-1.8f,h.z},{11.6f,.4f,9.6f},cream,.14f);
        V a=h+V{-5.9f,-1.6f,-5},b=h+V{-5.9f,-1.6f,5},c=h+V{-5.9f,7.4f,0};
        V run{11.8f,0,0};
        m.tri(a,b,c,0xb3a590,.1f);
        m.tri(b+run,a+run,c+run,0xb3a590,.1f);
        m.quad(a,c,c+run,a+run,roofRed,.05f);
        m.quad(c,b,b+run,c+run,roofRed,.05f);
        for(float s:{-1.f,1.f})for(float y:{-12.f,-6.f})
            m.box(h+V{-5.55f,y,s*2.1f},{.16f,2,1.2f},0x3a3333,0);
        // The great round bastion with its tiled wall walk roof.
        V r{-247,0,50};
        m.cyl({r.x,base,r.z},19.6f,18.4f,-34-base,32,wall,.07f);
        auto ring=[&](int i,float radius,float y){
            float q=i*PI/16;
            return r+V{radius*cosf(q),y,radius*sinf(q)};
        };
        for(int i=0;i<32;i++){
            // Outer and inner faces of the parapet around the open floor.
            m.quad(ring(i,18.4f,-34),ring(i,18.4f,-29),ring(i+1,18.4f,-29),ring(i+1,18.4f,-34),wall,.09f);
            m.quad(ring(i+1,15.8f,-34),ring(i+1,15.8f,-29),ring(i,15.8f,-29),ring(i,15.8f,-34),wall,.09f);
            m.quad(ring(i,19.4f,-29),ring(i,17.1f,-26.8f),ring(i+1,17.1f,-26.8f),ring(i+1,19.4f,-29),roofRed,.05f);
            m.quad(ring(i,17.1f,-26.8f),ring(i,15,-29),ring(i+1,15,-29),ring(i+1,17.1f,-26.8f),roofRed,.05f);
            if(i%2==0){
                float q=(i+.5f)*PI/16;
                m.box(r+V{18.4f*cosf(q),-31.6f,18.4f*sinf(q)},{.2f,1.2f,1},0x3a3333,0,-q);
            }
        }
    }
}
} // namespace scene
