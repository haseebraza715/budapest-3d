#pragma once
#include "Geometry.h"
#include "Geo.h"

namespace scene {
namespace foliage {
enum class Detail { distant, street, close };

// Damp ground: the rim of Margaret Island, and lawns beside the river.
inline bool riverside(V p){
    if(p.y<6.f){
        if(p.z<-4490||p.z>-1812)return false;
        auto& b=geo::data().bank[int(p.z*.1f+500)];
        return p.x>b.il && p.x<b.ir && std::min(p.x-b.il,b.ir-p.x)<30;
    }
    int i=int(p.x+3072),j=int(p.z+3584);
    if(p.y>10 || i<0 || j<0 || i>=8192 || j>=8192 || geo::data().streets[size_t(j)*8192+i]!=2)return false;
    return std::min(fabsf(p.x-geo::shore(-1,p.z)),fabsf(p.x-geo::shore(1,p.z)))<75;
}

inline void grow(Mesh& m,V base,float h,uint32_t seed,Detail detail) {
    const bool farTree=detail==Detail::distant; // keeps its first shape and light
    if(!(h>0))return;
    // Preserve the mapped poplar seeds. Give each stand its own silhouette
    // even when two trees share a seed on opposite sides of the river.
    float local=sinf(base.x*.251f+base.z*.149f);
    float patch=sinf(base.x*.057f-base.z*.091f)*cosf(base.x*.026f+base.z*.053f);
    seed^=seed>>16; seed*=0x7feb352du; seed^=seed>>15;
    auto rnd=[&](){seed=1664525u*seed+1013904223u;return float(seed>>8)/16777216.f;};
    auto range=[&](float a,float b){return a+(b-a)*rnd();};
    constexpr V up{0,1,0};
    auto radial=[](float a){return V{cosf(a),0,-sinf(a)};};
    auto world=[&](V p){return base+p*h;};
    auto tint=[](C a,C b,float t){
        auto channel=[&](int i){
            float x=(a>>i)&255,y=(b>>i)&255;
            return C(x+(y-x)*t+.5f)<<i;
        };
        return channel(16)|channel(8)|channel(0);
    };

    // All dimensions below are fractions of tree height. Broad planes have
    // high forks, lindens a deeper skirt, poplars short ascending laterals.
    struct Form {float radius,skirt,girth; C bark,inner,tip;};
    constexpr Form forms[]={
        {.49f,.445f,.027f,0xa69680,0x2f4436,0xb4be72},
        {.45f,.406f,.025f,0x9d907b,0x304735,0x9da95d},
        {.388f,.294f,.020f,0x685d52,0x243e32,0x71995a},
        {.355f,.343f,.019f,0x746b5b,0x374831,0xa4b04f},
        {.18f,.24f,.015f,0x777264,0x2e4b42,0x99b482},
        {.105f,.09f,.017f,0x7b735f,0x2b4a31,0x8aa650}, // tall poplar
        {.41f,.23f,.028f,0x67584a,0x2d4c30,0x6d9341},  // chestnut
        {.44f,.13f,.030f,0x74684f,0x3a5233,0x9fb061}   // weeping willow
    };
    bool near=detail==Detail::close;
    int kind=int(rnd()*5);
    // Some trees of the first five forms become one of three clearer shapes.
    // Trees up to 10 m stay as they were, they grow beside the tram wires.
    constexpr int poplar=5,chestnut=6,willow=7;
    float pick=sinf(base.x*12.9898f+base.z*78.233f)*437.585f;pick-=floorf(pick);
    if(h>10.05f){
        if(pick<.30f && riverside(base))kind=willow;
        else if(kind==4 && pick<.65f){kind=poplar;h*=1.2f;}
        else if((kind==2||kind==3) && pick>.5f)kind=chestnut;
    }
    Form f=forms[kind];
    bool upright=kind==4||kind==poplar;
    bool plane=kind<2;
    // The river walk has pale, high-branching planes. Lime and poplar
    // shoots range from cool silver to warmer, yellow-green outer leaves.
    f.tip=tint(f.tip,patch>0?0xb9bb63:0x75988a,.34f*fabsf(patch));
    f.inner=tint(f.inner,local>0?0x485539:0x1a302d,.37f*fabsf(local));
    float radius=f.radius*range(.84f,1.12f),skirt=f.skirt+range(-.052f,.044f);
    float phase=rnd()*2*PI+local*1.61f,girth=f.girth*range(.86f,1.10f);
    float warmth=range(-.085f,.085f);
    V lean=radial(phase)*range(.05f,.25f)*radius;
    V fork=lean*.44f+up*(skirt-.105f);
    V crown=lean+up*((1+skirt)*.5f);
    V leader=lean*1.21f+up*(.865f+.038f*local);
    if(!upright)leader+=radial(phase+1.64f)*(radius*.23f*patch);
    // Unequal access to light opens one side of the crown. Keep the narrow
    // poplars inside their existing envelope beside the tram wires.
    V opening=radial(phase+range(-1.4f,1.4f));
    float bias=upright?0.f:range(.065f,.305f);
    float drape=upright?0.f:range(.025f,kind<2?.082f:.143f);
    float density=range(.86f,1.12f);

    // Overlap the open ends inside each crotch. Trunks get a flared foot
    // and rounded normals, with narrow darker seams along the grain.
    auto limb=[&](V a,V b,float r,float tip,int n,float shade){
        V axis=norm(b-a);
        V x=norm(cross(axis,fabsf(axis.y)>.92f?V{1,0,0}:up)),z=cross(axis,x);
        V slope=axis*((r-tip)/length(b-a));
        Vertex first{},last{};
        for(int i=0;i<=n;++i){
            float t=i==n?0:i*2*PI/n;
            V dir=x*cosf(t)+z*sinf(t);
            C c=tint(f.bark,0x352e26,shade+((i%n)&1)*.12f);
            V normal=norm(dir+slope);
            Vertex root{world(a+dir*r),c,normal,0},end{world(b+dir*tip),c,normal,0};
            if(plane && r>girth*.35f){
                float grain=sinf(phase+t*3.f+a.y*14.f);
                root.color=tint(c,0x493f36,std::clamp(.42f-2*a.y+.13f*grain,0.f,.65f));
                end.color=tint(c,grain>0?0xdbceb0:0x7a725e,.22f+.35f*fabsf(grain));
            }
            if(i)m.v.insert(m.v.end(),{first,root,end,first,end,last});
            first=root;
            last=end;
        }
    };

    // A spray is a small fan of two-sided leaf clusters. Stagger depth,
    // inclination and roll, including upward-facing layers for aerial views.
    // Light follows the whole crown with local curvature over each spray.
    auto spray=[&](V p,float width,float height,int layers,float light){
        V offset=p-crown;
        V outward{offset.x/radius,offset.y*2/(1-skirt),offset.z/radius};
        float exposure=std::clamp(light+warmth+.35f*outward.y+.21f*length(outward)-.07f,.045f,.99f);
        V normal=norm(outward+up*.42f);
        float spread=density*range(.87f,1.11f);
        width*=spread;
        height*=range(.84f,1.08f);
        float start=rnd()*2*PI;
        for(int i=0;i<layers;++i){
            float a=start+PI*i/layers+range(-.18f,.18f);
            float tilt=i==layers-1?range(.80f,1.20f):range(-.58f,.58f);
            if(!near)tilt*=.82f;
            V right=radial(a),front=cross(right,up);
            V stem=up*cosf(tilt)+front*sinf(tilt);
            float roll=range(-.59f,.59f);
            V dx=(right*cosf(roll)-stem*sinf(roll))*range(.42f,.59f);
            V dy=(stem*cosf(roll)+right*sinf(roll))*range(.43f,.58f);
            V shift=front*range(-.27f,.27f)+up*range(-.14f,.14f)+right*range(-.13f,.13f);
            if(!near)shift=shift*.46f;
            float value=exposure+range(-.12f,.11f);
            // Keep leaf morphology consistent within each crown.
            int tileFamily=plane||kind==chestnut?0:upright||kind==willow?6:kind==2?2:4;
            float tile=-20.f-float(tileFamily+int(2*rnd()));
            auto corner=[&](V v,C uv){
                V q=p+V{v.x*width,v.y*height,v.z*width};
                C color=tint(f.inner,f.tip,std::clamp(value+.19f*v.y,0.f,1.f));
                // Light each corner by its direction from the middle of the
                // crown, so all cards together shade like one round tree.
                V away=q-crown;
                away=norm(V{away.x/radius,away.y*2/(1-skirt),away.z/radius}+up*.22f);
                return Vertex{world(q),color|(uv<<24),farTree?norm(normal+v*.72f):away,tile};
            };
            Vertex tl=corner(shift-dx+dy,0),tr=corner(shift+dx+dy,1);
            Vertex br=corner(shift+dx-dy,2),bl=corner(shift-dx-dy,3);
            m.v.insert(m.v.end(),{tl,tr,br,tl,br,bl});
        }
    };

    if(kind>=poplar){
        int lod=near?2:detail==Detail::street?1:0;
        limb(-up*.017f,fork+up*.02f,girth*1.32f,girth*.95f,near?8:4,.14f);
        limb(fork,leader,girth*.96f,girth*.2f,near?8:4,.14f);
        if(kind==poplar){
            // A narrow flame of short, steep shoots, widest below the middle.
            int n=lod?3+2*lod:4;
            for(int j=0;j<n;++j){
                float t=(j+.5f)/n;
                float wide=radius*(.72f+1.5f*sqrtf(t)*(1-t));
                V p=lean*t+up*(skirt+(1.01f-skirt)*t)+radial(phase+2.39996f*j)*(radius*.10f);
                spray(p,2.7f*wide,2.f/n,2,.30f+.25f*t);
            }
        }else if(kind==chestnut){
            // A broad even dome that starts low, in three overlapping tiers.
            constexpr int ring[3][3]={{3,2,1},{5,3,1},{8,6,3}};
            constexpr float out[]={.44f,.24f,.04f},level[]={.29f,.54f,.77f},size[]={1.62f,1.50f,1.22f};
            for(int k=0;k<3;++k)for(int j=0;j<ring[lod][k];++j){
                V dir=radial(phase+k*.9f+2*PI*j/ring[lod][k]);
                V p=lean+dir*(radius*out[k])+up*(skirt+(1-skirt)*level[k]);
                if(lod && k<2)limb(fork,p,girth*.45f,girth*.1f,3,.3f);
                spray(p,size[k]*radius*(lod==2?.74f:lod?.90f:1.f),(k<2?.62f:.50f)*(1-skirt),2,.36f+.09f*k);
            }
        }else{
            // Boughs arch out from a high fork and long shoots hang from them.
            auto hang=[&](V top,V foot,float width,float light){
                V across=norm(cross(foot-top,V{top.x-lean.x,.02f,top.z-lean.z}))*(width*.5f);
                float tile=-26.f-int(2*rnd());
                auto corner=[&](V q,C uv,float value){
                    V away=q-crown;
                    away=norm(V{away.x/radius,away.y*1.3f,away.z/radius}+up*.22f);
                    return Vertex{world(q),tint(f.inner,f.tip,std::clamp(value,0.f,1.f))|(uv<<24),away,tile};
                };
                // The stem of the leaf picture is at the top, its tips below.
                Vertex a=corner(foot-across,0,light+.16f),b=corner(foot+across,1,light+.16f);
                Vertex c=corner(top+across,2,light),d=corner(top-across,3,light);
                m.v.insert(m.v.end(),{a,b,c,a,c,d});
            };
            int n=6+4*lod;
            for(int j=0;j<n;++j){
                float a=phase+2*PI*j/n+range(-.16f,.16f);
                bool outer=j%2==0;
                V dir=radial(a);
                V top=lean+dir*(radius*(outer?.62f:.30f))+up*(outer?range(.74f,.84f):range(.84f,.94f));
                V foot=lean+dir*(radius*(outer?range(.90f,1.06f):range(.55f,.74f)))+up*range(.10f,.27f);
                hang(top,foot,radius*(lod==2?.62f:lod?.80f:1.1f),range(.38f,.66f));
                if(lod && outer)limb(fork,top,girth*.5f,girth*.12f,3,.3f);
            }
            for(int j=0;j<3+lod;++j)
                spray(lean+radial(phase+2.0944f*j)*(radius*.36f)+up*.80f,.98f*radius,.26f,2,.55f);
        }
        return;
    }

    if(detail==Detail::distant){
        limb(-up*.015f,crown,1.2f*girth,.4f*girth,3,.22f);
        for(int j=0;j<3;++j){
            V out=radial(phase+j*2.0944f);
            V p=crown+out*((.44f+bias*dot(out,opening))*radius);
            spray(p-up*range(.015f,.125f),1.69f*radius,.82f*(1-skirt),3,.40f);
        }
        spray(leader-up*.084f,1.62f*radius,.75f*(1-skirt),3,.52f);
        return;
    }

    if(near){
        V foot=up*.056f,bend=lerp(foot,fork,.58f)+radial(phase+1.34f)*.012f;
        limb(-up*.021f,foot+up*.005f,girth*1.79f,girth*1.15f,8,.26f);
        limb(foot,bend+up*.005f,girth*1.17f,girth,8,.12f);
        limb(bend,fork+up*.014f,girth*1.03f,girth*.93f,7,.04f);
        limb(fork,crown+up*.01f,girth*.96f,girth*.47f,6,.13f);
        limb(crown,leader,girth*.50f,girth*.11f,4,.31f);
    }else{
        limb(-up*.017f,fork+up*.017f,girth*1.32f,girth,4,.12f);
        limb(fork,leader,girth,.2f*girth,3,.27f);
    }

    // Spiral the scaffold limbs up the leader. Older, lower branches arch
    // out; new growth converges on the high point of the crown.
    // A competing leader rises beside the trunk. The free space below
    // its fork lets low sun reach the pavement through the crown.
    if(plane && detail!=Detail::distant){
        V root=lerp(fork,crown,.14f);
        V elbow=lerp(fork,leader,.51f)-opening*(radius*.34f);
        V tip=leader-opening*(radius*(.47f+.15f*patch))-up*(.04f+.037f*local);
        limb(root,elbow,girth*.76f,girth*.43f,4,.12f);
        limb(elbow,tip,girth*.45f,girth*.12f,3,.21f);
        spray(tip,.93f*radius,.47f*(1-skirt),3,.48f);
    }
    int count=near?8+int(rnd()*3):5;
    for(int j=0;j<count;++j){
        float t=float(j)/(count-1);
        float a=phase+j*2.39996f+range(-.28f,.28f);
        V out=radial(a),side=cross(out,up);
        V start=lerp(fork,crown,t*(upright?.98f:.69f));
        float access=1+bias*dot(out,opening);
        float reach=radius*range(.47f,.76f)*access*(1-(plane?.09f:.52f)*t*t);
        if(plane)reach*=1.f+.16f*sinf(2*a+phase);
        float level=range(.108f,.28f)+t*.49f+.053f*cosf(a*2+local);
        V end=lerp(fork,leader,level)+out*reach;
        end.y=skirt+(1-skirt)*level;
        float r=girth*(.59f-.27f*t)*range(.84f,1.12f);
        if(!near){
            spray(end,1.22f*radius,.73f*(1-skirt),3,.44f);
            if(j<3){
                V bend=lerp(start,end,.51f)+side*range(-.045f,.045f)+up*range(-.02f,.034f);
                limb(start,bend,r,r*.62f,3,.17f);
                limb(bend,end,r*.67f,r*.17f,3,.30f);
                V tip=lerp(bend,end,.73f)+side*((j%2?.35f:-.35f)*radius)-up*drape;
                limb(bend,tip,r*.35f,r*.07f,3,.4f);
                spray(tip,.69f*radius,.38f*(1-skirt),2,.34f);
            }else limb(start,end,r,r*.17f,3,.25f);
            continue;
        }
        V knee=lerp(start,end,.51f)+side*(range(-.12f,.12f)*radius);
        knee.y+=range(-.025f,.047f);
        V elbow=knee+norm(knee-start)*r*.45f;
        if(j<6){
            V bend=lerp(start,knee,.43f)+side*(.07f*radius)+up*(plane?.045f:(j%2?.014f:-.016f));
            limb(start,bend+norm(bend-start)*r*.33f,r,r*.81f,4,.15f);
            limb(bend,elbow,r*.85f,r*.67f,3,.20f);
        }else limb(start,elbow,r,r*.67f,4,.17f);
        limb(knee,end,r*.72f,r*.23f,3,.29f);
        spray(end,.69f*radius,.37f*(1-skirt),4,.32f);
        for(int k=-1;k<=1;++k){
            V dir=radial(a+k*range(1.02f,1.51f));
            V joint=lerp(knee,end,k==0?.75f:range(.18f,.61f));
            V tip=lerp(knee,end,k==0?1.f:.78f)+dir*(radius*range(.23f,.37f));
            tip.y+=range(-.044f,.104f)+(upright?.045f:0.f);
            limb(joint,tip,r*.37f,r*.092f,3,.40f);
            spray(tip,.52f*radius,.29f*(1-skirt),3,.48f);
            // A secondary fork below the outer foliage carries its own
            // fan. The lower branches sag most under the weight of leaves.
            if(k && (j<3 || rnd()<.32f)){
                V root=lerp(joint,tip,range(.23f,.58f));
                V crotch=root+(dir*.16f-out*.09f)*radius;
                crotch.y+=upright?.04f:range(-.04f,.018f);
                V drop=crotch+dir*(radius*range(.06f,.19f))-up*(drape*(1-t)*range(.57f,1.07f));
                drop.y+=upright?.064f:range(-.012f,.03f);
                limb(root,crotch,r*.27f,r*.163f,3,.35f);
                limb(crotch,drop,r*.17f,r*.06f,3,.46f);
                spray(lerp(crotch,drop,.67f),.38f*radius,.246f*(1-skirt),2,.31f);
            }
            if(k==0){
                V twig=tip+side*(radius*range(-.20f,.20f))+out*(radius*.13f);
                twig.y+=range(-.072f,.052f)+t*.033f;
                limb(tip,twig,r*.135f,r*.048f,3,.49f);
                spray(twig,.30f*radius,.181f*(1-skirt),2,.57f);
            }
        }
    }
    if(near){
        spray(crown,.88f*radius,.51f*(1-skirt),5,.24f);
        spray(leader,.74f*radius,.41f*(1-skirt),5,.51f);
        for(int j=0;j<3;++j){
            V tip=leader+radial(phase+j*2.0944f)*(range(.19f,.39f)*radius);
            tip.y+=range(.005f,.067f);
            limb(lerp(crown,leader,.7f),tip,girth*.17f,girth*.039f,3,.35f);
            spray(tip,.43f*radius,.26f*(1-skirt),3,.55f);
        }
    }else{
        spray(leader-up*.05f,1.25f*radius,.65f*(1-skirt),5,.52f);
    }
}
} // namespace foliage

inline void avenueTree(Mesh& m,V base,float h,uint32_t seed,bool near) {
    foliage::grow(m,base,h,seed,near?foliage::Detail::close:foliage::Detail::street);
}
inline void distantTree(Mesh& m,V base,float h,uint32_t seed) {
    foliage::grow(m,base,h,seed,foliage::Detail::distant);
}

// Compact border plants. Fan sprigs out from one root, with the upper
// layer tilted towards the sky so each bed also reads from above.
inline void shrub(Mesh& m,V p,float radius,float height,uint32_t seed,C bloom=0) {
    auto rnd=[&](){seed=1664525u*seed+1013904223u;return float(seed>>8)/16777216.f;};
    float phase=2*PI*rnd();
    constexpr C leafTips[]={0x818e45,0x709253,0x8caa5d,0x638057,0x97a94f};
    C top=leafTips[int(rnd()*5)];
    for(int i=0;i<6;++i){
        float a=phase+2.39996f*i;
        V out{cosf(a),0,-sinf(a)},side{-out.z,0,out.x};
        float reach=(i<4?.88f:.43f)*(.8f+.36f*rnd());
        V low=p+out*(radius*.07f),high=p+out*(radius*reach)+V{0,height*(i<4?.58f+.24f*rnd():1.1f),0};
        V span=side*(radius*.78f),n=norm(out+V{0,i<4?.56f:1.42f,0});
        float tile=-20.f-int(8*rnd());
        Vertex tl{high-span,top,n,tile},tr{high+span,top|0x01000000u,n,tile};
        Vertex br{low+span,0x022d5234u,n,tile},bl{low-span,0x032d5234u,n,tile};
        m.v.insert(m.v.end(),{tl,tr,br,tl,br,bl});
        if(bloom && i%2==0){
            V head=lerp(low,high,.82f)+V{0,.07f*height,0};
            float r=radius*(.14f+.115f*rnd());
            V a=head+side*r,b=head+out*r,c=head-side*r,d=head-out*r;
            V peak=head+V{0,r*.86f,0};
            m.tri(a,b,peak,bloom); m.tri(b,c,peak,bloom);
            m.tri(c,d,peak,bloom); m.tri(d,a,peak,bloom);
        }
    }
}
} // namespace scene
