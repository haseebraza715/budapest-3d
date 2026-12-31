#pragma once
#include "Miniature.h"

namespace scene::ney {
constexpr V X{1,0,0},Y{0,1,0},Z{0,0,1};
constexpr C charcoal=0x302e2e,bronze=0xa58052,glass=0x3e5156,limestone=0xc6b59b;
inline void mini(Mesh& m,V p){
    // The exhibition model is 1:100. Suppress submillimetre filigree on the
    // courtyards but preserve the detailed silhouette and river elevation.
    Mesh palace;
    miniature::buildParliament(palace);
    for(size_t i=0;i<palace.v.size();i+=3){
        const auto* v=&palace.v[i];
        float area=length(cross(v[1].p-v[0].p,v[2].p-v[0].p))*.5f;
        if(area<(v->p.z>30||v->p.y>36?.006f:.034f))continue;
        for(int k=0;k<3;++k){
            auto t=v[k];
            t.p=t.p*.01f+p+Z*.087f;
            t.glow=0;
            if(t.color==miniature::orszaghaz::light||t.color==miniature::orszaghaz::iron){
                t.color=0x4d4439;t.glow=1.25;
            }
            if(t.color==miniature::orszaghaz::gold)t.glow=.25;
            m.v.push_back(t);
        }
    }
}
inline void plinth(Mesh& m){
    m.box({0,.067,0},{3.068,.134,1.538},charcoal,.5);
    m.box({0,.408,0},{3.201,.588,1.711},0x68503d,.5);
    for(int s:{-1,1})for(int i=-4;i<=4;++i)
        m.box({i*.353f,.415f,s*.856f},{.344,.557,.021},0x896746,.5);
    m.box({0,.717,0},{3.3,.072,1.82},0x413e39,.75);
    m.box({0,.753,0},{3.24,.022,1.757},0xb6b19b,.75);
    for(int s:{-1,1}){
        m.box({0,.693f,s*.902f},{3.244,.009,.009},0xffe5bf,2);
        m.box({0,.766f,s*.862f},{3.26,.023,.011},bronze,.25);
        m.box({s*1.621f,.766f,0},{.011,.023,1.72},bronze,.25);
    }
    mini(m,{0,.761,0});
}
inline void panel(Mesh& m,float x,float y,float z,float w,float h,C c,float g=-1){
    V p{x-w*.5f,y-h*.5f,z};
    m.quad(p,p+X*w,p+X*w+Y*h,p+Y*h,c,g);
}
// The original five-pointed exhibit is a deep, open-ribbed metal armature,
// with translucent red inserts, seams and a round riveted centre.
inline void star(Mesh& m){
    V o{0,1.969,.524};
    constexpr C metal=0x545653;
    m.cyl({0,.04,.351},.143,.139,1.785,16,0x7d452c,.5);
    m.box({0,.076,.439},{2.928,.151,.817},charcoal,.75);
    m.box({0,1.891,.067},{3.853,3.751,.084},0x444c50);
    for(int k=0;k<10;++k){
        auto ray=[](int j){return V{sinf(j*PI/5),cosf(j*PI/5),0};};
        auto edge=[&](int j){return o+ray(j)*(j%2?.754f:1.617f);};
        V a=edge(k),b=edge(k+1),p=o+Z*.384f;
        V mid=lerp(a,b,.5f);
        m.tri(a,p,b,k%2?0x9d2525:0xca302f,-1);
        m.quad(a,b,b-Z*.173f,a-Z*.173f,0x782221,-1);
        m.beam(a,b,.041,metal,.25);
        m.beam(a,p,.037,metal,.25);
        m.beam(mid,lerp(p,mid,.79f),.021,metal,.25);
        m.beam(lerp(p,a,.694f),lerp(p,b,.694f),.022,metal,.25);
        m.sphere(p+ray(k)*.176f+Z*.021f,{.013,.013,.013},6,4,0x323531,.25);
    }
    m.rod(o+Z*.348f,o+Z*.394f,.217,32,metal,.25);
    m.rod(o+Z*.393f,o+Z*.405f,.169,32,0xbd3232,-1);
}
inline void clock(Mesh& m){
    V o{0,2.174,.236};
    m.rod(o-Z*.146f,o,.955,52,charcoal,.5);
    m.rod(o,o+Z*.022f,.896,52,bronze,.25);
    m.rod(o+Z*.022f,o+Z*.049f,.846,52,0xf1e4c9);
    for(int j=0;j<60;++j){
        float a=j*PI/30;
        V d{sinf(a),cosf(a),0};
        m.beam(o+d*.795f+Z*.058f,o+d*(j%5?.755f:.658f)+Z*.058f,j%5?.011:.028,charcoal);
    }
    m.beam(o+Z*.091f,o+V{-.348,.296,.091},.042,charcoal);
    m.beam(o+Z*.113f,o+V{.577,.373,.113},.025,charcoal);
    m.sphere(o+Z*.127f,{.053,.053,.036},8,6,bronze,.25);
}
inline void copper(Mesh& m){
    constexpr C c=0x437565,light=0x648f78;
    V p{0,.471,.629};
    m.box({0,.231,.62},{1.25,.483,1.14},0x383639,.75);
    for(int s:{-1,1}){
        V foot=p+X*(s*.204f)+Y*.064f+Z*(s*.106f);
        V knee=foot+Y*.49f+Z*.068f;
        m.sphere(foot+Z*.063f,{.091,.081,.19},8,6,c);
        m.rod(foot,knee,.091,10,c);
        m.rod(knee,p+Y*1.01f+X*(s*.113f),.122,10,light);
        V arm=p+Y*1.58f+X*(s*.312f);
        V elbow=arm+V{.056f*s,-.366,.088};
        m.rod(arm,elbow,.103,10,light);
        m.rod(elbow,elbow+V{-.194f*s,.082,.271},.075,9,c);
        m.sphere(elbow+V{-.194f*s,.082,.271},{.072,.088,.082},8,6,light);
    }
    m.cyl(p+Y*.808f,.387,.232,.364,12,c);
    m.cyl(p+Y*1.16f,.236,.349,.445,12,light);
    m.cyl(p+Y*1.159f,.251,.268,.072,14,0x355948,.25);
    m.sphere(p+Y*1.577f,{.371,.173,.282},14,8,c);
    m.sphere(p+Y*1.877f,{.156,.208,.163},12,9,light);
    m.sphere(p+Y*1.86f+Z*.161f,{.025,.055,.026},7,6,c);
    m.cyl(p+Y*1.922f,.206,.168,.115,16,c);
    m.cyl(p+Y*2.031f,.169,.029,.213,16,light);
    for(int j=-4;j<=4;++j){
        V d=yawed(Z,j*.332f);
        m.beam(p+d*.379f+Y*.83f,p+d*.244f+Y*1.149f,.019,light);
    }
}
inline void display(Mesh& m,int j){
    m.box({0,1.353,.205},{1.836,2.702,.338},0x393835,.5);
    m.box({0,1.659,.412},{1.648,1.02,.089},0x171b1d,1.25);
    panel(m,0,1.659,.462,1.551,.906,j%2?0x40607a:0x353d4d);
    // Small cutaway diagrams behind the multimedia screens.
    C ink=j%2?0xe1c897:0xb5d1d5;
    for(int k=-7;k<=7;++k){
        float x=.091f*k,h=.203f+.046f*cosf(k*1.41f+j)+(k==0?.195f:0);
        panel(m,x,1.471f+h*.5f,.471,.072,h,ink);
        m.tri({x-.04f,1.47f+h,.471},{x+.04f,1.47f+h,.471},{x,1.59f+h,.471},ink,-1);
        for(int row=0;row<3;++row)panel(m,x,1.498f+row*.054f,.474,.031,.033,0x584b41);
    }
    panel(m,0,1.443,.478,1.389,.011,ink);
    panel(m,-.599,1.322,.478,.155,.016,ink);
    panel(m,.078,1.322,.478,1.124,.006,0x98a0a4);
    m.box({0,.855,.5},{1.72,.104,.379},charcoal,.5);
    m.box({0,.915,.55},{1.567,.016,.185},0xdcd7c9);
    m.box({0,2.524,.378},{1.542,.014,.014},0xffebcf,2);
}
inline void build(Mesh& m){
    m.box({0,-.076,0},{14.8,.13,13.2},0x777268);
    for(int i=-9;i<=9;++i)for(int j=-8;j<=8;++j){
        constexpr C tiles[]={0xc1b7a7,0xbbaf9d,0xc5baaa,0xbfb3a2};
        m.box({i*.773f,-.011f,j*.773f},{.769,.022,.769},tiles[(i*i+3*j*j+j+37)%4],.75);
    }
    for(int i=0;i<4;++i){
        Mesh w;
        float width=i%2?13.15f:14.75f;
        float depth=i%2?7.285f:6.486f;
        w.box({0,3.134,-.086},{width,6.268,.172},0xe7ddc9);
        for(float y:{.14f,3.95f,4.113f,5.963f})
            w.box({0,y,.048f},{width,.131,.123},limestone,.75);
        for(int k=-3;k<=3;++k){
            float x=width*k/7;
            panel(w,x,5.037,.029,1.465,1.526,0x9a8a72);
            panel(w,x,5.031,.036,1.327,1.397,0x90afbf,1.5);
            for(int s=-2;s<=2;++s)w.box({x+s*.329f,5.025f,.049f},{.035,1.393,.048},0x4c4842,.5);
            w.box({x,5.257,.054},{1.337,.037,.044},0x4c4842,.5);
            w.box({x,4.294,.067},{1.568,.105,.18},limestone,.75);
            if(abs(k)%2==1)w.box({x,2.069,.055},{.24,3.781,.198},limestone,.75);
        }
        if(i%2){
            for(int j=-2;j<=2;++j){
                Mesh d;display(d,j+i);
                w.append(d,{j*2.267f,0,0});
            }
        }else{
            if(!i){star(w);Mesh figure;copper(figure);w.append(figure,{4.342,0,0});}
            else clock(w);
            for(int s:{-1,1}){
                if(!i&&s==1)continue;
                float x=4.337f*s;
                w.box({x,1.612,.146},{2.498,3.224,.227},0x463625,.5);
                for(int side:{-1,1}){
                    float dx=x+side*.583f;
                    w.box({dx,1.499,.279},{1.128,2.996,.093},0x775238,.5);
                    for(int row=0;row<3;++row){
                        panel(w,dx,.546f+.951f*row,.33,.959,.817,0x503424);
                        panel(w,dx,.546f+.951f*row,.335,.853,.726,0x865c3d,.5);
                    }
                    w.box({x+side*.13f,1.122f,.388f},{.029,.443,.038},bronze,.25);
                }
            }
        }
        m.append(w,yawed(-Z*depth,i*PI/2),i*PI/2);
    }
    // The gallery is a glazed inner courtyard. Pitch the translucent panels
    // against a central ridge and keep the tie rods below the panes.
    for(int s:{-1,1})for(int i=0;i<6;++i){
        V p{0,7.684f-i*.246f,s*i*1.09f},q=p+V{0,-.246f,s*1.09f};
        m.quad(p-X*7.343f,p+X*7.343f,q+X*7.343f,q-X*7.343f,0xc0d6e1,1.5);
        m.beam(p-X*7.343f,p+X*7.343f,.076,charcoal);
        for(int k=-6;k<=6;++k)m.beam(p+X*(1.21f*k),q+X*(1.21f*k),.085,charcoal);
    }
    for(int s:{-1,1}){
        m.tri({s*7.287f,6.18,-6.54},{s*7.287f,7.68,0},{s*7.287f,6.18,6.54},limestone);
        m.box({0,4.407f,s*3.214f},{13.29,.057,.063},charcoal);
        for(int j=-3;j<=3;++j){
            V p{j*1.821f,4.407f,s*3.214f};
            m.rod(p,p+Y*2.652f,.011,5,charcoal);
            V dir=norm(V{-.114f*j,-1,-s*.471f});
            m.rod(p,p+dir*.214f,.091,10,charcoal);
            m.rod(p+dir*.214f,p+dir*.22f,.079,10,0xffecbd,2.5);
        }
    }
    plinth(m);
}
}
