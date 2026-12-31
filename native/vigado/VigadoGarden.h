#pragma once
#include "Alignment.h"
#include "Foliage.h"

// Vigadó tér. Tangent coordinates of OSM ways 24051160, 191393750,
// 191393925 and 525369045/6, relative to the Korzó railing.
namespace scene::vigadogarden {
constexpr V center{35.2f,0,41};
constexpr V up{0,1,0};
inline V radial(float a){return {cosf(a),0,-sinf(a)};}
struct Park {
    Mesh m;
    unsigned seed=482904;
    float rnd(){seed=1664525u*seed+1013904223u;return (seed>>8)*(1.f/16777216);}
    void annulus(V o,float r,float R,float a,float b,C c,int n){
        for(int i=0;i<n;++i){
            V u=radial(a+(b-a)*i/n),v=radial(a+(b-a)*(i+1)/n);
            m.quad(o+u*r,o+u*R,o+v*R,o+v*r,c);
        }
    }
    void fence(V a,V b){
        C steel=0x556061;
        int count=int(ceilf(length(b-a)/2.35f));
        for(int j=0;j<count;++j){
            V p=lerp(a,b,float(j)/count),q=lerp(a,b,float(j+1)/count);
            m.box(p+up*.50f,{.084,1,.084},steel);
            m.box(p+up*.986f,{.126,.052,.126},0x778281);
            m.cyl(p+up*1.01f,.07,.015,.072,6,steel);
            for(float h:{.14f,.736f})m.beam(p+up*h,q+up*h,.033,steel);
            int bars=int(ceilf(length(q-p)/.183f));
            for(int k=0;k<bars;++k){
                V base=lerp(p,q,(k+.5f)/bars),t=base+up*.768f;
                V branch=(q-p)*(.5f/bars);
                m.beam(base+up*.14f,t,.019,steel);
                for(int s:{-1,1}){
                    V joint=t+up*.126f+branch*s;
                    m.beam(t,joint,.016,steel);
                    m.beam(joint,t+up*.233f+branch*(s*.32f),.016,steel);
                }
            }
        }
    }
    void layout(){
        constexpr V edge[]={{14.9,0,40},{14.9,0,28},{16.5,0,22.1},{19.2,0,17.5},
            {23,0,13.9},{29,0,10.8},{36.1,0,10},{42.1,0,11.3},{46.9,0,14},
            {51.5,0,18.9},{54.1,0,24.4},{55.47,0,37},{55.86,0,41.2},
            {57,0,56.7},{56,0,63.3},{53.5,0,68.3},{49.7,0,72.6},{45.6,0,75.4},
            {39.1,0,77.4},{32.9,0,77.4},{27.1,0,75.6},{21.5,0,71.7},
            {18.1,0,67.5},{15.4,0,59.8},{14.9,0,44.2},{14.9,0,40}};
        for(unsigned i=1;i<sizeof(edge)/sizeof(V);++i){
            V p=edge[i-1],q=edge[i];
            m.tri(center+up*.022f,q+up*.022f,p+up*.022f,0x648040);
            if(i==12||i==25){
                m.box(p+up*.54f,{.15,1.08,.15},0x596266);
                m.cyl(p+up*1.08f,.11,.014,.09,8,0x757e7e);
                V a=(p+q)*.5f;
                V along=norm(center-a),side=cross(up,along)*2.1f;
                for(int j=0;j<12;++j){
                    V l=a+along*(j*.785f)+up*.046f,r=l+along*.783f;
                    m.quad(l-side,r-side,r+side,l+side,j%4?0xcebfab:0x9e786a);
                    for(int s:{-1,1})if(length(l-center)>12.f)m.beam(l+side*s,r+side*s,.093,0xbfae94);
                }
            }else fence(p,q);
        }
        V o=center+.06f*up;
        annulus(o,0,11.73,0,2*PI,0xd9cbb9,108);
        for(int i=0;i<18;++i){
            float a=i*2*PI/18;
            V c=o+radial(a)*7.56f;
            annulus(c+up*.007f,3.95f,4.11f,0,2*PI,0xa5766a,48);
        }
        for(float r:{5.3f,8.8f,11.3f})annulus(o+up*.012f,r,r+.19f,0,2*PI,0xa47366,108);
        for(int i=0;i<108;++i){
            float a=(i+.5f)*PI/54;
            V d=radial(a);
            if(fabsf(d.z+(d.x>0?.087f:.055f)*d.x)<.205f)continue;
            m.box(center+d*11.77f+up*.144f,{.31,.25,.681},i%3?0xc3b39d:0xccbea8,0,a);
            m.box(center+d*11.75f+up*.281f,{.37,.06,.685},0xe1d4bd,0,a);
        }
    }
    // Branch sprays use the same UV corner bits and atlas as the river trees.
    void spray(V root,V tip,V width,C low,C high,V n){
        float tile=-20-int(8*rnd());
        Vertex a{tip-width,high,n,tile},b{tip+width,high|0x01000000u,n,tile},
            c{root+width,low|0x02000000u,n,tile},d{root-width,low|0x03000000u,n,tile};
        m.v.insert(m.v.end(),{a,b,c,a,c,d});
    }
    void fir(V p,float h){
        m.cyl(p,.29,.025,h,9,0x50443a);
        for(int i=0;i<31;++i){
            float t=float(i)/31;
            int count=13-int(7*t);
            float phase=rnd()*PI*2;
            for(int k=0;k<count;++k){
                float angle=phase+2*PI*(k+.27f*rnd())/count;
                V out=radial(angle),side=radial(angle+PI*.5f);
                float len=(.89f+.24f*rnd())*h*(.22f-.202f*t);
                V start=p+up*(h*(.08f+.89f*t)+rnd()*.19f);
                V end=start+out*len-up*((.21f-.29f*t)*len);
                m.beam(start,lerp(start,end,.76),.054f*(1.18f-t),0x51483f);
                C tip=rnd()>.5f?0x638578:0x507566;
                spray(start,end+up*.14f,side*(.41f*len),0x162e2a,tip,norm(out+up));
                spray(start,end+up*.08f,up*(.21f*len),0x132822,0x395e51,out);
                for(int s:{-1,1}){
                    V base=lerp(start,end,.40f+.21f*rnd());
                    spray(base,base+(side*(s*.34f)+out*.25f-up*.21f)*len,
                        (out*.17f+up*.094f)*len,0x1e372f,tip,norm(out+side*s));
                }
            }
        }
    }
    void plants(){
        // Exclude the two felled yews in the OSM inventory.
        constexpr V yews[]={{48.2,0,36.1},{46.2,0,32.9},{37.7,0,27.1},{30.8,0,28.1},
            {27.6,0,29.6},{23.5,0,33.9},{21.9,0,38},{24.7,0,49.8},{29.1,0,53},
            {32.6,0,54},{39.5,0,53.5},{42.9,0,51.9},{47.1,0,47},{48.6,0,43.4}};
        for(V p:yews){
            float h=1.99f+.28f*rnd();
            m.cyl(p,.994,.596,h,16,0x344625);
            for(int i=0;i<8;++i)for(int k=0;k<23;++k){
                V d=radial((k+rnd())*2*PI/23);
                float t=(i+.33f*rnd())/8;
                V a=p+up*(t*h)+d*(1-.396f*t);
                spray(a,a+up*.318f-d*.025f,cross(up,d)*.24f,0x253922,
                    rnd()<.5f?0x556930:0x4a612e,norm(d+up*.3f));
            }
        }
        fir({49,0,28},14.7);fir({51,0,51.5},13.8);fir({33,0,65},10.8);
        for(V p: {V{27,0,18},V{21,0,26},V{20,0,53},V{25,0,67},V{46,0,65},V{39,0,17}})
            avenueTree(m,p,8.2f+4*rnd(),unsigned(390*p.x+17*p.z),true);
        constexpr C flowers[]={0xcb3846,0xe78c4a,0xd65d80,0xffe5bc,0xa44668};
        for(int i=0;i<8;++i){
            float a=PI*(i/4)+.352f+(i%4)*.62f;
            annulus(center+up*.043f,12.01,12.46,a-.243f,a+.243f,0x624a34,20);
            for(int j=0;j<33;++j){
                V p=center+radial(a-.24f+j*.015f)*(12.16f+rnd()*.21f);
                shrub(m,p,.235,.193f+rnd()*.17f,6151*i+j,flowers[(i+j/11)%5]);
            }
        }
    }
    void sculpture(){
        // Local +X is towards the Marriott and +Z faces the river.
        Mesh s;
        constexpr C patina=0x317063,light=0x488475,deep=0x26554e;
        auto limb=[&](V a,V b,float r,float t,C c){
            V y=norm(b-a),x=norm(cross(y,V{0,0,1}));
            s.tube(a,b,r,t,8,c,0,x,cross(x,y));
            s.sphere(b,{t,t,t},8,5,c);
        };
        auto head=[&](V p){
            s.sphere(p,{.146,.183,.16},12,8,patina);
            s.sphere(p+V{0,.084,-.028},{.161,.138,.158},12,7,deep);
            for(int i=0;i<14;++i)s.sphere(p+radial(PI*i/7)*.136f+up*(.082f+.052f*rnd()),
                {.044,.057,.048},6,4,i%2?patina:deep);
            s.sphere(p+V{-.034,-.056,.151},{.027,.039,.03},6,4,light);
            for(int i:{-1,1}){
                s.sphere(p+V{i*.138f,-.023,0},{.025,.049,.028},6,4,patina);
                s.sphere(p+V{i*.055f-.023f,-.021,.146},{.031,.009,.011},6,4,deep);
            }
        };
        // Standing and kneeling figures of the Ürgeöntő gyermekek.
        for(int k:{-1,1}){
            V hip{-.166f+k*.096f,.92f,.015f};
            V knee{-.207f+k*.136f,.547f,.086f-k*.134f};
            V foot{-.245f+k*.145f,.095f,.054f-k*.123f};
            limb(hip,knee,.117,.078,patina);limb(knee,foot,.082,.05,light);
            s.sphere(foot+V{0,-.033,.06},{.075,.056,.145},8,5,patina);
        }
        s.cyl({-.17,.755,0},.251,.177,.31,12,deep);
        limb({-.162,1,0},{-.142,1.359,.02},.163,.209,patina);
        limb({-.142,1.359,.02},{-.049,1.56,.082},.104,.087,patina);
        head({-.042,1.663,.102});
        limb({-.30,1.405,.021},{-.53,1.32,.168},.085,.059,light);
        limb({-.53,1.32,.168},{-.509,1.151,.257},.062,.042,patina);
        s.sphere({-.51,1.128,.265},{.059,.066,.057},7,5,deep);
        limb({.015,1.396,.026},{.194,1.186,.086},.082,.059,patina);
        limb({.194,1.186,.086},{.106,1.01,.251},.065,.049,light);
        s.sphere({.29,.25,.068},{.218,.17,.189},10,6,deep);
        limb({.27,.248,.086},{.059,.14,.248},.126,.088,patina);
        limb({.059,.14,.248},{.403,.084,.285},.092,.063,patina);
        limb({.30,.25,-.02},{.47,.127,-.138},.115,.087,patina);
        limb({.33,.287,.062},{.185,.674,.143},.157,.143,patina);
        head({.108,.82,.207});
        limb({.264,.633,.228},{.279,.413,.343},.068,.048,light);
        limb({.279,.413,.343},{-.01,.21,.398},.053,.046,patina);
        limb({.071,.56,.086},{-.073,.264,.156},.065,.052,deep);
        m.append(s,center+up*1.45f,-1.667f);
    }
    void fountain(){
        constexpr C stone=0xc6b8a5,edge=0xe2d6c4,shade=0x958373;
        auto disk=[&](float y,float a,float b,float h,C c,int sides=72){
            m.cyl(center+up*y,a,b,h,sides,c);
        };
        disk(.076,4.41,4.38,.062,0x845f54,8);
        disk(.138,4.35,4.25,.057,0xb68b78,8);
        disk(.195,3.79,3.79,.32,stone);
        disk(.516,3.56,3.56,.01,0x65958f);
        struct Band{float h,r;C c;};
        constexpr Band profile[]={{.19,3.91,shade},{.23,3.91,stone},{.27,3.84,shade},
            {.43,3.78,stone},{.541,3.86,stone},{.566,3.854,shade},{.592,3.903,stone},
            {.636,3.91,edge},{.701,3.86,edge},{.701,3.597,edge},{.656,3.56,stone},{.49,3.56,stone}};
        for(int i=0;i<96;++i){
            V a=radial(i*PI/48),b=radial((i+1)*PI/48);
            for(unsigned k=1;k<sizeof(profile)/sizeof(Band);++k){
                auto p=profile[k-1],q=profile[k];
                V l=center+up*p.h,r=center+up*q.h;
                m.quad(l+a*p.r,l+b*p.r,r+b*q.r,r+a*q.r,q.c);
            }
            if(i%12==0){
                V p=center+a*3.77f;
                m.cyl(p+up*.19f,.281,.247,.433,16,stone);
                m.sphere(p+up*.628f,{.277,.103,.277},16,7,edge);
                m.sphere(p+up*.717f,{.181,.097,.181},16,7,stone);
            }
        }
        disk(.531,1.7,1.25,.277,stone);disk(.808,1.25,1.52,.12,shade);
        disk(.928,1.52,1.56,.08,stone);disk(1.008,1.56,1.49,.066,edge);
        for(int i=0;i<19;++i){
            V p=center+up*(1.138f+.25f*rnd())+radial(i*2.4f)*(.44f*rnd());
            m.sphere(p,{.34,.165,.245},9,5,i%2?shade:stone);
        }
        for(int i=0;i<12;++i){
            V d=radial(i*PI/6);
            V last=center+d*1.49f+up*1.035f;
            for(int j=1;j<=9;++j){
                float t=j/9.f;
                V p=center+d*(1.49f+.96f*t)+up*(1.035f+.68f*t-1.19f*t*t);
                m.rod(last,p,.011f,4,0xb3d3d2);last=p;
            }
            annulus(last+up*.01f,.091,.12,0,2*PI,0xbdd6cb,13);
        }
        m.sphere(center+V{-.16,1.334f,-.30},{.30,.145,.36},10,6,stone);
        m.sphere(center+V{-.12,1.312f,.24},{.40,.174,.31},11,6,shade);
        sculpture();
    }
};
inline void build(Mesh& world){
    Park park;
    park.layout();
    park.plants();
    park.fountain();
    world.append(park.m,korzo::zero,korzo::angle);
}
}
