#pragma once
#include "Geo.h"
#include "RoadApproaches.h"
#include <map>
#include <cstdio>

namespace scene {
// Moored cruise ships: bank, position along the river and length over both ends.
struct Berth{int side;float z,length;};
constexpr Berth berths[]={
    {1,-2290,110},{1,-2140,117},{1,-1980,123},{1,-1450,130},{1,-1290,110},{1,195,117},
    {1,500,123},{1,645,130},{1,1060,110},{-1,-1140,117},{-1,-610,123},{-1,-415,130},
    {-1,728,110},{-1,1150,117}};
// Where a ship's bridge meets the quay, measured along the bank. The quay
// rail and rope posts make way for it.
inline float landingZ(const Berth& b){
    float a=atanf(geo::slope(b.side,b.z));
    return b.z+yawed({b.side*18.f,0,3},a).z;
}
}

// Source geometry and colours are separate. The same surveyed alignments drive
// traffic, painted lines, retaining walls and pavements on both sides of the river.
namespace scene::streets {
struct Section {float width,phase,startGap,endGap,startSlope,endSlope;uint32_t flags;};
struct Segment {float x,z,X,Z,legacy;};
struct Zebra {float x,z,dx,dz,width,signal,oneway,reverse;};
struct Rail {float x,z,X,Z;};
struct Layout {
    uint32_t original;
    float bank[2][1001];
    std::vector<Section> lines;
    std::vector<Segment> extra;
    std::vector<Zebra> walks;
    std::vector<Rail> rails;
    Layout(){
        geo::Reader input("StreetPlan.bin","DUNAROA1");
        original=input.get<uint32_t>();
        auto more=input.get<uint32_t>(),cross=input.get<uint32_t>(),tram=input.get<uint32_t>();
        if(original>400000 || more>400000 || cross>100000 || tram>200000)
            throw std::runtime_error("Street plan exceeds capacity");
        for(auto& side:bank)for(auto& v:side){
            v=input.get<float>();
            if(!(v>=11.f && v<=17.5f))throw std::runtime_error("Invalid embankment");
        }
        auto read=[&]<typename T>(std::vector<T>& store,size_t n){
            store.reserve(n);for(size_t j=0;j<n;++j)store.push_back(input.get<T>());
        };
        read(lines,original+more);read(extra,more);read(walks,cross);read(rails,tram);
        if(input.off!=input.bytes.size())throw std::runtime_error("Street length mismatch");
    }
};
inline const Layout& plan(){static const Layout layout;return layout;}
inline float offset(int side,float z){
    float j=std::clamp(z*.1f+500.f,0.f,999.999f);
    auto& b=plan().bank[side>0];
    return std::lerp(b[int(j)],b[int(j)+1],j-int(j));
}
inline float wall(int side,float z){return std::max(16.f,offset(side,z)+3.61f);}
inline float axis(int side,float z,float lane=0){return geo::edge(side,z,offset(side,z)+lane);}
constexpr C paint=0xd4cfc0;
constexpr V up{0,1,0};
// Quay walls carry their own stone tag, so only they get joints and a wet line.
constexpr float quayStone=-5.25f;
constexpr C capstone=0xdacdb3;
// Close detail from Margaret Bridge to beyond Petőfi Bridge.
constexpr float dressFrom=-1830.f, dressTo=2400.f;
inline bool dressed(float z){return z>=dressFrom&&z<dressTo;}
inline void quay(Mesh& m,int side,int j){
    float z=j*10,za=z+10;
    auto at=[&](float a,float r,float y){return V{geo::edge(side,a,r),y,a};};
    float l=offset(side,z),r=offset(side,za),u=wall(side,z),v=wall(side,za);
    // Fan the joints at the bends, including abutments under the bridge spans.
    auto strip=[&](float a,float b,float h,float c,float d,float H,C tint,float g=0.f){
        m.quad(at(z,a,h),at(za,b,h),at(za,d,H),at(z,c,H),tint,g);
    };
    strip(.78f,.78f,4.77f,l-3.44f,r-3.44f,4.77f,0xb6aa96,-12);
    strip(l-3.44f,r-3.44f,4.79f,u,v,4.79f,0x55565a,-11);
    if(dressed(z)){
        // Top stone, 15 cm proud of the wall face.
        strip(u,v,4.73f,u,v,8.80f,0x978974,quayStone);
        strip(u,v,8.80f,u-.15f,v-.15f,8.80f,capstone);
        strip(u-.15f,v-.15f,8.80f,u-.15f,v-.15f,9.02f,capstone);
        strip(u-.15f,v-.15f,9.02f,u+.86f,v+.86f,9.02f,capstone);
    }else{
        strip(u,v,4.73f,u,v,8.94f,0x978974,quayStone);
        strip(u,v,8.94f,u+.86f,v+.86f,9.02f,0xc5b69e);
    }
    strip(u+.86f,v+.86f,9.02f,u+2.45f,v+2.45f,9.003f,0xb8ac99,-12);
    auto pt=[&](float t,float dx,float y){
        return lerp(at(z,l+dx,y),at(za,r+dx,y),t);
    };
    auto band=[&](float dx,float w,float y,float a,float b,C col,float g){
        m.quad(pt(a,dx-w,y),pt(b,dx-w,y),pt(b,dx+w,y),pt(a,dx+w,y),col,g);
    };
    strip(l-3.58f,r-3.58f,4.87f,l-3.425f,r-3.425f,4.87f,0xc6b9a4,-12);
    for(float x:{-3.425f,-3.58f})strip(l+x,r+x,4.76f,l+x,r+x,4.87f,0x998d7d);
    for(float sign:{-1.f,1.f}){
        band(3.24f*sign,.14f,4.799f,0,1,0x44454a,-11);
        band(3.05f*sign,.069f,4.808f,0,1,0xc8c2b4,-13);
        if(abs(j)<260)for(float x:{.91f,2.29f})band(x*sign,.115f,4.795f,0,1,0x515156,-11);
    }
    float under=std::min({fabsf(z+1746),fabsf(z-(side<0?48.f:-50.f)),fabsf(z-(side<0?951.f:768.f)),fabsf(z-(side<0?1566.f:1362.f)),fabsf(z-(side<0?2325.f:2160.f))});
    band(0,.066f,4.809f,0,under<52.f?1.f:.38f,paint,-13);
    if(j%3==0&&abs(j)<310){
        band(-3.261f,.132f,4.82f,.42f,.50f,0x272a2b,-14);
        for(int k=0;k<7;++k)band(-3.26f,.123f,4.824f,.424f+.011f*k,.427f+.011f*k,0x787469,-14);
    }
    if(j%11==0&&abs(j)<280){
        V t=pt(.31f,1.74f,4.795f);
        m.cyl(t,.296f,.296f,.014f,12,0x3a3936,-14);
        m.cyl(t+up*.014f,.247f,.247f,.006f,12,0x615c54,-14);
    }
}
// A point beside the quay. It follows the straight ten-metre wall sections.
inline V quayPoint(int side,float z,float off,float y){
    float j=floorf(z*.1f),a=j*10,t=(z-a)*.1f;
    return {std::lerp(geo::edge(side,a,off),geo::edge(side,a+10,off),t),y,z};
}
inline float quayWall(int side,float z){
    float j=floorf(z*.1f),a=j*10,t=(z-a)*.1f;
    return std::lerp(wall(side,a),wall(side,a+10),t);
}
// True within reach of a bridge abutment on this bank.
inline bool underBridge(int side,float z,float reach){
    for(float b:{-1746.f,side<0?48.f:-50.f,side<0?951.f:768.f,side<0?1566.f:1362.f,side<0?2325.f:2160.f})
        if(fabsf(z-b)<reach)return true;
    return false;
}
// Keep the flights clear of the landing stages, their gangways and the A38.
inline bool berth(int side,float z){
    if(fabsf(z-2490)<50)return true;
    if(side>0){
        for(float b:{-2290.f,-2140.f,-1980.f,-1450.f,-1290.f,195.f,500.f,645.f,1060.f})if(fabsf(z-b)<20)return true;
    }else for(float b:{-1140.f,-610.f,-415.f,728.f,1150.f})if(fabsf(z-b)<20)return true;
    return false;
}
// Iron mooring rings on the high wall and rope posts along the water's edge.
inline void quayFittings(Mesh& m,int side){
    constexpr C iron=0x2b2a29;
    for(float z=dressFrom+6;z<dressTo;z+=12){
        if(underBridge(side,z,27))continue;
        float u=quayWall(side,z);
        V along=norm(quayPoint(side,z+1,quayWall(side,z+1),0)-quayPoint(side,z-1,quayWall(side,z-1),0));
        V centre=quayPoint(side,z,u-.07f,5.95f);
        auto rim=[&](int k,float r){
            float a=k*PI/3;
            return centre+along*(side*r*cosf(a))+up*(r*sinf(a));
        };
        for(int k=0;k<6;k++)m.quad(rim(k,.29f),rim(k+1,.29f),rim(k+1,.19f),rim(k,.19f),iron);
    }
    for(float z=dressFrom+19;z<dressTo;z+=25){
        if(underBridge(side,z,27))continue;
        // Step aside where a ship's bridge lands. Its mouth is 3.1 m along the post line.
        float spot=z;
        for(auto& b:berths)if(b.side==side){
            float mid=landingZ(b)+.11f;
            if(fabsf(z-mid)<1.75f)spot=mid+(z<mid?-1.9f:1.9f);
        }
        V foot=quayPoint(side,spot,.24f,4.70f),head=foot+up*.52f;
        // A stout shaft under an overhanging pointed cap. The buried base is left open.
        auto ring=[](V p,int k,float r){float a=(k+.5f)*PI*.5f;return p+V{r*cosf(a),0,r*sinf(a)};};
        V neck=foot+up*.40f;
        for(int k=0;k<4;k++){
            m.quad(ring(foot,k,.17f),ring(foot,k+1,.17f),ring(neck,k+1,.14f),ring(neck,k,.14f),iron);
            m.tri(head,ring(neck,k,.28f),ring(neck,k+1,.28f),iron);
        }
    }
    // A flight down to the water every eighty metres, built along the wall face.
    constexpr C tread=0xd3c5aa,riser=0x9a8b74;
    constexpr int count=9;constexpr float rise=.47f,going=.62f,out=-1.75f;
    for(float z=-1800;z<dressTo-count*going;z+=80){
        if(underBridge(side,z+3,36)||berth(side,z+3))continue;
        auto at=[&](float run,float off,float y){return quayPoint(side,z+run,off,y);};
        constexpr float top=-1.1f;
        m.quad(at(top,out,-.3f),at(top,0,-.3f),at(top,0,4.7f),at(top,out,4.7f),0xb3a48b,quayStone);
        m.quad(at(top,out,-.3f),at(0,out,-.3f),at(0,out,4.7f),at(top,out,4.7f),0xb3a48b,quayStone);
        m.quad(at(top,out,4.7f),at(0,out,4.7f),at(0,0,4.7f),at(top,0,4.7f),tread);
        for(int i=0;i<count;i++){
            float a=i*going,b=a+going,y=4.7f-(i+1)*rise;
            m.quad(at(a,out,y),at(b,out,y),at(b,0,y),at(a,0,y),tread);
            m.quad(at(a,out,y),at(a,0,y),at(a,0,y+rise),at(a,out,y+rise),riser);
            m.quad(at(a,out,-.3f),at(b,out,-.3f),at(b,out,y),at(a,out,y),0xb3a48b,quayStone);
        }
        float end=count*going;
        m.quad(at(end,out,-.3f),at(end,0,-.3f),at(end,0,4.7f-count*rise),at(end,out,4.7f-count*rise),riser,quayStone);
    }
}
inline bool flat(float x,float z){return geo::height(x,z)<9.065f;}
inline void network(Mesh& m,geo::Reader& src,unsigned count){
    auto& db=plan();
    if(db.original!=count)throw std::runtime_error("Incompatible street plan");
    unsigned drawn=0,zebra=0,rails=0,lanes=0,cycle=0,signals=0;
    approaches(m);
    const size_t mapped=m.v.size();
    // Each pair of adjoining OSM ways shares one edge at the node. Blend
    // widths over the last section, including turn lanes and traffic islands.
    struct Join {float sum=0,wide=0;int degree=0;};
    std::map<std::pair<float,float>,Join> junction;
    std::vector<Segment> segments;
    segments.reserve(db.lines.size());
    auto add=[&](float x,float z,float w){
        auto& j=junction[{x,z}];j.sum+=w;j.wide=std::max(j.wide,w);++j.degree;
    };
    for(unsigned k=0;k<db.lines.size();k++){
        auto a=k<count?src.get<Segment>():db.extra[k-count];
        if(!flat(a.x,a.z)||!flat(a.X,a.Z))a={};
        else {add(a.x,a.z,db.lines[k].width);add(a.X,a.Z,db.lines[k].width);}
        segments.push_back(a);
    }
    for(unsigned k=0;k<segments.size();k++){
        auto a=segments[k];
        if(a.x==a.X&&a.z==a.Z)continue;
        auto& b=db.lines[k];
        V p{a.x,9.026f,a.z},q{a.X,9.026f,a.Z};
        float len=length(q-p),w=b.width;
        if(len<.135f||!(w>1 && w<24))continue;
        ++drawn;
        V d=(q-p)/len,n{-d.z,0,d.x};
        // Bisect the joint and extend through the corner except on the kerb.
        auto joint=[&](V p,float slope){
            auto& j=junction.at({p.x,p.z});
            float width=j.degree==2?j.sum*.5f:w;
            // Prevent inverted inside edges on tightly sampled bends.
            float limit=.94f*len/(width+3.28f);
            return (n+d*std::clamp(slope,-limit,limit))*(width/w);
        };
        V j0=joint(p,b.startSlope),j1=joint(q,b.endSlope);
        auto strip=[&](float x,float y,float rad,float pad,float A,float B,C c,float g){
            V a=p+j0*x+up*y+d*(A-pad),b=q+j1*x+up*y-d*(B-pad);
            if(dot(b-a,d)>.025f)m.quad(a-j0*rad,b-j1*rad,b+j1*rad,a+j0*rad,c,g);
        };
        bool sett=b.flags&64;
        strip(0,-.013f,w*.5f+1.64f,.49f,0,0,0xb1a699,-12);
        strip(0,0,w*.5f,.22f,0,0,sett?0x887f73:0x55565b,sett?-12:-11);
        for(float s:{-1.f,1.f})strip((w*.5f+.09f)*s,.008f,.088f,0,b.startGap,b.endGap,0xcbbda8,-12);
        float left=b.flags&16?1.32f:0,right=b.flags&32?1.32f:0;
        for(float s:{-1.f,1.f})if(s<0?left:right){
            strip((w*.5f-1.32f)*s,.011f,.066f,0,b.startGap,b.endGap,paint,-13);
            ++cycle;
        }
        int ways=int(b.flags&7u);
        float lane=(w-left-right)/std::max(1,ways);
        for(int i=1;i<ways;i++){
            float x=-w*.5f+left+i*lane;
            if(!(b.flags&8)&&ways>=4&&i*2==ways){
                strip(x,.012f,.083f,0,b.startGap,b.endGap,paint,-13);continue;
            }
            for(float t=-b.phase;t<len;t+=7.5f){
                float lo=std::max(t,b.startGap),hi=std::min(t+2.95f,len-b.endGap);
                if(hi-lo<.1f)continue;
                V l=p+d*lo+up*.012f+lerp(j0,j1,lo/len)*x,r=p+d*hi+up*.012f+lerp(j0,j1,hi/len)*x;
                m.quad(l-n*.063f,r-n*.063f,r+n*.063f,l+n*.063f,paint,-13);
                ++lanes;
            }
        }
    }
    // A rounded asphalt apron closes the triangular corner cut-outs
    // where three or more centreline ribbons meet.
    unsigned mouths=0;
    for(auto& [pos,j]:junction){
        if(j.degree<3)continue;
        V centre{pos.first,9.024f,pos.second};
        float radius=j.wide*.5f;
        V a=centre+V{radius,0,0};
        for(int i=1;i<=10;i++){
            V b=centre+yawed({radius,0,0},2*PI*i/10);
            m.tri(centre,a,b,0x55565b,-11);a=b;
        }
        ++mouths;
    }
    std::fprintf(stderr,"%u street junction aprons\n",mouths);
    for(auto c:db.walks){
        if(!flat(c.x,c.z))continue;
        V p{c.x,9.053f,c.z},d{c.dx,0,c.dz},n{-d.z,0,d.x};
        auto bar=[&](V t,float w,float r,C color){
            m.quad(t-d*w-n*r,t+d*w-n*r,t+d*w+n*r,t-d*w+n*r,color,-13);
        };
        int stripes=std::clamp(int(c.width+.28f),3,20);
        float pitch=(c.width-.38f)/stripes;
        for(int i=0;i<stripes;i++)bar(p+n*((i+.5f-stripes*.5f)*pitch),1.49f,pitch*.245f,0xdedacb);
        ++zebra;
        if(c.signal<.5f)continue;
        for(float sign:{-1.f,1.f}){
            if(c.oneway>.5f&&((sign<0)!=(c.reverse>.5f)))continue;
            bar(p-d*(sign*2.32f)+n*(c.oneway?0.f:c.width*.24f*sign),.181f,c.width*(c.oneway?.456f:.223f),paint);
            V base=p+(n*(.56f+.5f*c.width)-d*2.53f)*sign;
            if(std::min(fabsf(base.x-geo::shore(-1,base.z)),fabsf(base.x-geo::shore(1,base.z)))>430)continue;
            float a=atan2f(d.x,d.z);
            m.box(base+up*1.61f,{.091f,3.22f,.091f},0x545854,0,a);
            m.box(base+up*2.76f-d*(.13f*sign),{.32f,.85f,.22f},0x242a2b,0,a);
            for(int k=-1;k<=1;k++){
                bool active=k==((int(c.z*.015f)&1)?-1:1);
                m.box(base+up*(2.76f+.255f*k)-d*(.249f*sign),{.145f,.166f,.026f},active?(k>0?0xd84528:0x43ad78):0x383d36,active?.5f:0,a);
            }
            ++signals;
        }
    }
    auto track=[&](V p,V q,bool market){
        V d=norm(q-p),n{-d.z,0,d.x};
        auto strip=[&](float x,float w,float y,C color,float g){
            V s=p+n*x+up*y-d*.075f,t=q+n*x+up*y+d*.075f;
            m.quad(s-n*w,t-n*w,t+n*w,s+n*w,color,g);
        };
        strip(0,1.42f,0,0x847e73,-12);
        for(float sign:{-1.f,1.f}){
            strip(sign*.718f,.084f,.008f,0x474846,-14);
            strip(sign*(market?.718f:.743f),market?.043f:.033f,.013f,0xc1b8a6,-14);
        }
    };
    // The Fővám tér plaza covers both mapped tracks on Vámház körút.
    // Carry the bridge grooves across the 9.07 m paving to the road tracks.
    constexpr float bed=9.082f;
    auto bridgeTrack=[](float x,float side){
        return geo::liberty({x,bed,1760+copysignf(1.65f,side)});
    };
    for(float side:{-1.f,1.f})track(bridgeTrack(180,side),bridgeTrack(231,side),true);
    auto approach=[&](V& v){
        V local=yawed(v-geo::liberty.anchor,-geo::liberty.angle);
        if(local.x<215 || local.x>415 || fabsf(local.z)>5)return false;
        if(local.x<231)v=bridgeTrack(231,local.z);
        v.y=bed;
        return true;
    };
    for(auto a:db.rails){
        if(!flat(a.x,a.z)||!flat(a.X,a.Z))continue;
        V p{a.x,9.036f,a.z},q{a.X,9.036f,a.Z};
        bool first=approach(p),last=approach(q);
        if(first!=last){
            // The Corvinus slab ends at local x=353+232/2. Return to street grade beyond it.
            auto east=[](V v){return yawed(v-geo::corv.anchor,-geo::corv.angle).x+geo::corv.origin.x;};
            V edge=lerp(p,q,(469-east(p))/(east(q)-east(p)));
            edge.y=bed;
            track(p,edge,first);
            track(edge,q,last);
        }else track(p,q,first);
        ++rails;
    }
    // The lawn of Margaret Island is 4 m lower than the quays. Set the mapped
    // roads there on the lawn, up to the foot of the bridge ramp.
    for(size_t i=mapped;i<m.v.size();i++){
        V& p=m.v[i].p;
        if(p.z> -1812||p.z< -4990)continue;
        auto& b=geo::data().bank[int(p.z*.1f+500)];
        if(p.x>b.il&&p.x<b.ir)p.y-=4;
    }
    std::fprintf(stderr,"Flat streets %u/%zu, %u painted dashes, %u cycle separators, %u zebras, %u signal posts, %u tram track segments\n",drawn,db.lines.size(),lanes,cycle,zebra,signals,rails);
}
}
