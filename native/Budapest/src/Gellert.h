#pragma once
#include "Foliage.h"
#include "CaveChurch.h"

namespace scene {
// Local to the Gellért Hill mesh, independent of the axis through the statue.
constexpr V fortSite{-487.85f,0,1234.78f},saintSite{-392.1f,0,953.14f};
inline void buildGellert(Mesh& m) {
    constexpr C sand=0xd7c4a7, stone=0xbdaa90, cream=0xffe2b4, iron=0x34423d,
        bronze=0x495e4b, gold=0xffce7c;
    constexpr V up{0,1,0};
    unsigned seed=14937;
    auto rnd=[&](){seed=seed*1664525u+1013904223u;return (seed>>8)*(1.f/16777216);};
    auto sat=[](float x){return std::clamp(x,0.f,1.f);};
    auto block=[&](float x,float z,float y,float w,float d,float h,C c,float g=0.f){
        m.box({x,y+.5f*h,z},{w,h,d},c,g);
    };
    // The summit ridge flattens beneath the fortress. The much steeper east
    // slope is interrupted by seams of exposed dolomite above the riverside.
    constexpr float fortAngle=-.754f;
    auto fortLocal=[](float x,float z){return yawed(V{x,0,z}-fortSite,-fortAngle);};
    auto elevation=[&](float x,float z){
        float east=std::max(0.f,(x+401)/169),west=std::max(0.f,(-x-643)/437);
        float north=std::max(0.f,(1252-z)/411),south=std::max(0.f,(z-1392)/477);
        float r2=east*east+west*west+north*north+south*south;
        float noise=8*sinf(x*.073f+z*.05f)+7*cosf(x*.087f-z*.043f)+3*sinf(z*.215f+x*.078f);
        float carve=sat((1690-z)/117.f+sat((-x-475)/145.f));
        float road=sat((-x-263)/57+sat((fabsf(z-1040)-35)/98));
        float edge=sat((-232-x)/35)*sat((x+1080)/53)*sat((1880-z)/87)*sat((z-840)/48);
        float h=powf(sat(1-r2),1.47f)*(131+noise*sat(r2*4));
        V u=fortLocal(x,z);
        float fringe=std::max(fabsf(u.x)-149.f,fabsf(u.z)-55.f);
        float t=sat(fringe/77.f);
        return std::lerp(139.45f,9+std::min(131.f,h)*carve*road*edge,t*t*(3-2*t));
    };
    // The river face has pale ribs of rock with wooded gullies between them.
    // Warp the bands as they descend, so the gullies reach into the crags.
    auto outcrop=[&](float x,float z){
        float u=z+.24f*(x+285)+9*sinf(.057f*x+.034f*z);
        float line=.39f+.28f*sinf(.049f*u)+.24f*cosf(.094f*u+.8f)+.14f*sinf(.19f*u+.08f*x)
                       +.22f*cosf(.086f*x-.032f*z)+.16f*sinf(.029f*x+.015f*z);
        float east=sat((x+359)/31)*sat((-x-250)/27);
        return east*sat((z-1074)/37)*sat((1665-z)/65)*sat(line+.12f);
    };
    auto clearing=[&](float x,float z){
        return sat(.31f+.34f*sinf(x*.029f+z*.043f)+.25f*cosf(z*.059f-x*.017f)
                      +.18f*sinf(x*.094f+.087f*z)+.09f*cosf(.14f*x-.12f*z));
    };
    // Keep the western slope coarse. In the east use a denser mesh to carry
    // both the fractured rock and gradients between scree, turf and woodland.
    constexpr int west=42,nx=west+54,nz=208;
    constexpr float dx=16.f,cliffDx=176.f/(nx-west),ds=1040.f/nz;
    struct Sample {V p; C color; V normal;};
    std::vector<Sample> grid((nx+1)*(nz+1));
    auto node=[&](int i,int j)->Sample&{return grid[i*(nz+1)+j];};
    auto mix=[](C a,C b,float f){
        C c=0;
        for(int shift:{0,8,16})c|=C(std::lerp(float((a>>shift)&255),float((b>>shift)&255),f))<<shift;
        return c;
    };
    for(int i=0;i<=nx;i++)for(int j=0;j<=nz;j++){
        float x=i<=west?-1080+i*dx:-408+(i-west)*cliffDx,z=840+j*ds;
        float y=elevation(x,z),r=0; // bare rock has its own finer grid below
        float ridge=sinf(.57f*z+.22f*x)+.48f*cosf(.77f*x-.33f*z)+.24f*sinf(2*x+.74f*z);
        float gap=clearing(x,z),sun=sat(gap*.78f+.11f*ridge+.17f);
        C turf=mix(0x263f24,0x77883e,sun);
        turf=mix(turf,0xb9a060,sat(3*gap-2.06f)*.74f);
        C rock=mix(0x756e5c,0xc0b6a4,sat(.55f+.33f*ridge));
        node(i,j)={{x,y+r*(ridge*2.46f+1.5f),z},mix(turf,rock,sat((r-.26f)*1.7f)),{}};
    }
    // Smooth the open meadows across the grid. Broken ledges below retain
    // their face normals so that the stone catches the light along each seam.
    for(int i=0;i<=nx;i++)for(int j=0;j<=nz;j++){
        V south=node(i,std::min(nz,j+1)).p-node(i,std::max(0,j-1)).p;
        V east=node(std::min(nx,i+1),j).p-node(std::max(0,i-1),j).p;
        node(i,j).normal=norm(cross(south,east));
    }
    auto facet=[&](Sample a,Sample b,Sample c){
        for(Sample t:{a,b,c})m.v.push_back({t.p,t.color,t.normal,-6.f});
    };
    // The river cliff has its own finer grid. It takes over whole cells here.
    constexpr int faceI=west+19,faceJ=49,faceW=44,faceH=122,fine=4;
    std::vector<char> rocky(faceW*faceH);
    auto taken=[&](int i,int j){
        i-=faceI;j-=faceJ;
        return i>=0&&j>=0&&i<faceW&&j<faceH&&rocky[i*faceH+j];
    };
    auto cityAt=[](float x,float z){return geo::gell(V{x,0,z});};
    auto cragWeight=[&](float x,float z){
        float y=elevation(x,z);
        float fray=.17f*cliff::rough(V{x*.055f,0,z*.055f})+.10f*cliff::rough(V{x*.19f,3,z*.19f});
        return cliff::soft((outcrop(x,z)*sat((y-12)/12)*sat((131-y)/12)-.20f+fray)/.34f);
    };
    for(int i=0;i<faceW;i++)for(int j=0;j<faceH;j++){
        bool rock=false;
        for(int a=0;a<=2;a++)for(int b=0;b<=2;b++){
            float x=-408+(19+i+a*.5f)*cliffDx,z=840+(faceJ+j+b*.5f)*ds;
            rock|=cragWeight(x,z)>0||cliff::shoulder(cityAt(x,z))<20;
        }
        rocky[i*faceH+j]=rock;
    }
    for(int i=0;i<nx;i++)for(int j=0;j<nz;j++){
        if(taken(i,j))continue;
        auto a=node(i,j),b=node(i,j+1),c=node(i+1,j+1),d=node(i+1,j);
        if(std::max({a.p.y,b.p.y,c.p.y,d.p.y})>9.05f){facet(a,b,c);facet(a,c,d);}
    }
    auto ground=[&](float x,float z){
        float i=x<=-408?(x+1080)/dx:west+(x+408)/cliffDx,j=(z-840)/ds;
        int a=std::clamp(int(i),0,nx-1),b=std::clamp(int(j),0,nz-1);
        float u=i-a,v=j-b;
        return node(a,b).p.y*(1-std::max(u,v))+node(a+1,b+1).p.y*std::min(u,v)
            +(u>v?node(a+1,b):node(a,b+1)).p.y*fabsf(u-v);
    };

    // One continuous rock face. Outside the rock every point lies exactly on
    // the hill grid, so there is no seam where the stone begins.
    auto turfAt=[&](float x,float z){
        float i=(x+408)/cliffDx,j=(z-840)/ds;
        float a=floorf(i),b=floorf(j),u=i-a,v=j-b;
        auto tone=[&](float p,float q){
            float px=-408+p*cliffDx,pz=840+q*ds,gap=clearing(px,pz);
            float ridge=sinf(.57f*pz+.22f*px)+.48f*cosf(.77f*px-.33f*pz)+.24f*sinf(2*px+.74f*pz);
            C turf=mix(0x263f24,0x77883e,sat(gap*.78f+.11f*ridge+.17f));
            return mix(turf,0xb9a060,sat(3*gap-2.06f)*.74f);
        };
        return mix(mix(tone(a,b),tone(a+1,b),u),mix(tone(a,b+1),tone(a+1,b+1),u),v);
    };
    auto hillAt=[&](float x,float z){return x>=-232.01f||z>=1879?9.f:ground(x,z);};
    // Height of the shoulder top where it stands above the hill.
    auto topAt=[&](V city,float hill){
        float t=cliff::crest(city),k=cliff::soft(.5f+(t-hill)/12);
        return std::lerp(hill,t,k)+6*k*(1-k);
    };
    constexpr int fw=faceW*fine,fh=faceH*fine;
    std::vector<Sample> crag((fw+1)*(fh+1));
    std::vector<float> bare(crag.size());
    std::vector<char> open(crag.size()); // flat ground beyond the foot of the rock
    auto cell=[&](int i,int j){return i*(fh+1)+j;};
    for(int i=0;i<=fw;i++)for(int j=0;j<=fh;j++){
        bool used=false;
        for(int a:{-1,0})for(int b:{-1,0})
            used|=taken(faceI+(i+a+fine)/fine-1,faceJ+(j+b+fine)/fine-1);
        if(!used)continue;
        float x=-408+(19+float(i)/fine)*cliffDx,z=840+(faceJ+float(j)/fine)*ds;
        V city=cityAt(x,z);
        float d=cliff::shoulder(city),w=0;
        V p{x,hillAt(x,z),z};
        // Upright walls get their points from the flat ground beside them.
        if(d<20){
            constexpr float e=1.8f;
            V lean{cliff::shoulder(city+V{e,0,0})-cliff::shoulder(city-V{e,0,0}),0,
                   cliff::shoulder(city+V{0,0,e})-cliff::shoulder(city-V{0,0,e})};
            lean=norm(lean);
            float top=topAt(city,p.y),drop=sat((top-p.y-2)/14);
            float s=fabsf(d),flat=d<0?5.f:3.6f;
            flat=std::lerp(3.f,flat,cliff::wild(city+V{0,20,0}));
            float g=s<12?s*flat/12:s<19?std::lerp(flat,19.f,(s-12)/7):s;
            float move=(d<0?-1.f:1.f)*(g-s)*drop;
            V moved=city+lean*move;
            V local=geo::gell.origin+yawed(moved-geo::gell.anchor,-geo::gell.angle);
            float hill=hillAt(local.x,local.z);
            float t=sat((d+12)/22);
            t=std::lerp(t,t*t*(1.6f-.6f*t),cliff::wild(city+V{0,20,0}));
            local.y=std::lerp(topAt(moved,hill),hill-1.6f*cliff::soft((d-5)/4)*cliff::soft((20-d)/3)*cliff::soft((11-hill)/1.5f)*drop,t);
            p=local;
            w=drop*cliff::soft((11-d)/3)*cliff::soft((d+17)/6);
        }
        // Keep the carriageway clear.
        if(d<20&&cliff::across(cityAt(p.x,p.z)-V{646,0,1500},V{.8534f,0,-.5213f})>-.8f)p.y=std::min(p.y,7.f);
        float o=cragWeight(p.x,p.z)*(d<20?cliff::soft((d-4)/12):1);
        V city0=cityAt(p.x,p.z);
        if(o>0&&d>4)p.y=std::lerp(p.y,elevation(p.x,p.z)+1,o);
        w=std::max(w,o);
        if(w>0){
            // Push the rock out along the slope, then cut the four metre beds.
            constexpr float e=2.5f;
            auto rise=[&](float a,float b){
                float h=hillAt(a,b),s=cliff::shoulder(cityAt(a,b));
                return s<0?std::max(h,cliff::crest(cityAt(a,b))):h;
            };
            V n{rise(p.x-e,p.z)-rise(p.x+e,p.z),2*e,rise(p.x,p.z-e)-rise(p.x,p.z+e)};
            n=norm(n);
            V at=city0;at.y=p.y;
            float loose=w*cliff::wild(at);
            if(p.y>8)p+=n*(cliff::relief(at)*loose*(d<20&&d>-14?.8f:1.f));
            at=cityAt(p.x,p.z);at.y=p.y;
            p.y=std::lerp(p.y,cliff::ledge(at),.85f*loose);
            // The church stands in a real recess, five metres deep.
            float u=cliff::across(at-cliff::door,cliff::span),h=(at.y-18)/1.6f;
            if(d<14&&d>-14&&h>-.4f&&u*u+h*h<5.75f*5.75f){
                V back=yawed(cliff::out,-geo::gell.angle);
                p-=back*4.6f;
            }
        }
        bare[cell(i,j)]=w;
        open[cell(i,j)]=d>10.5f&&hillAt(p.x,p.z)<10&&o<=0;
        C turf=turfAt(x,z);
        crag[cell(i,j)]={p,mix(turf,0xb8ab92,w),{}};
    }
    auto face=[&](int i,int j){
        return cross(crag[cell(i,std::min(fh,j+1))].p-crag[cell(i,std::max(0,j-1))].p,
                     crag[cell(std::min(fw,i+1),j)].p-crag[cell(std::max(0,i-1),j)].p);
    };
    // Neighbours share one light direction. At the rim of the rock it turns
    // into the light direction of the grass around it.
    for(int i=0;i<=fw;i++)for(int j=0;j<=fh;j++){
        auto& s=crag[cell(i,j)];
        float hx=faceI+float(i)/fine,hz=faceJ+float(j)/fine,w=bare[cell(i,j)];
        V n=norm(face(i,j)),g=n;
        if(hx<nx&&hz<nz){
            int a=int(hx),b=int(hz);float u=hx-a,v=hz-b;
            g=norm(lerp(lerp(node(a,b).normal,node(a+1,b).normal,u),lerp(node(a,b+1).normal,node(a+1,b+1).normal,u),v));
        }
        float d=cliff::shoulder(cityAt(-408+(19+float(i)/fine)*cliffDx,840+(faceJ+float(j)/fine)*ds));
        s.normal=norm(lerp(g,n,std::max(sat(6*w),cliff::soft((19-d)/6))));
        if(w<=0&&d>0)continue;
        V at=cityAt(s.p.x,s.p.z);at.y=s.p.y;
        // Warm grey beige, darker in clefts and hollows, green on the ledges.
        V mean{};int count=0;
        for(auto [a,b]:{std::pair{-2,0},{2,0},{0,-2},{0,2}})
            if(i+a>=0&&i+a<=fw&&j+b>=0&&j+b<=fh){mean+=crag[cell(i+a,j+b)].p;count++;}
        float hollow=sat(.85f*dot(mean/float(count)-s.p,n));
        float cleft=sat((.62f-cliff::rib(at))*2.2f)*cliff::wild(at);
        float patch=.5f+.5f*cliff::rough(at*.09f),fleck=cliff::rough(at*.9f);
        C rock=mix(0x8c7e65,0xbaab8d,sat(patch+.3f*fleck));
        rock=mix(rock,0xbfb298,sat(.6f*cliff::rough(at*.045f+V{3,1,6})));
        rock=mix(rock,0x574d3d,sat(.95f*hollow+.6f*cleft));
        float shelf=cliff::soft((n.y-.66f)/.2f)*sat(.75f+.6f*cliff::rough(at*.13f+V{9,2,4}));
        C grass=mix(0x35491f,0x66763a,sat(.5f+.5f*cliff::rough(at*.17f)));
        rock=mix(rock,grass,shelf*cliff::wild(at));
        C turf=d<0?mix(0x3b5224,0x6d8038,sat(.5f+.5f*cliff::rough(at*.06f))):turfAt(-408+(19+float(i)/fine)*cliffDx,840+(faceJ+float(j)/fine)*ds);
        s.color=mix(turf,rock,sat(1.5f*w));
    }
    for(int i=0;i<fw;i++)for(int j=0;j<fh;j++){
        if(!taken(faceI+i/fine,faceJ+j/fine))continue;
        if(open[cell(i,j)]&&open[cell(i,j+1)]&&open[cell(i+1,j+1)]&&open[cell(i+1,j)])continue;
        Sample a=crag[cell(i,j)],b=crag[cell(i,j+1)],c=crag[cell(i+1,j+1)],d=crag[cell(i+1,j)];
        if(std::max({a.p.y,b.p.y,c.p.y,d.p.y})<9.06f)continue;
        // Bare rock takes the plain mineral finish, not the mossy meadow picture.
        float share=bare[cell(i,j)]+bare[cell(i,j+1)]+bare[cell(i+1,j+1)]+bare[cell(i+1,j)];
        size_t first=m.v.size();
        facet(a,b,c);facet(a,c,d);
        if(share>1.6f)for(size_t k=first;k<m.v.size();k++)m.v[k].glow=-14.f;
    }
    // The loose spurs below are replaced by the rock face above.
    // A broken face is a fan of narrow, leaning spurs. Sink all four edges
    // into the sampled ground. Each vertical joint has a different depth and
    // stain, but ledges continue laterally across neighbouring spurs.
    for(int k=0;k<0;k++){
        float x=-346+85*rnd(),z=1086+548*rnd(),y=ground(x,z);
        float rock=outcrop(x,z);
        if(y<19||y>118||rock<.46f||ground(x-5,z)-ground(x+5,z)<6)continue;
        float w=6+13*rnd(),run=5+9*rnd(),lean=(rnd()-.5f)*4,skew=(rnd()-.5f)*4;
        float height=rock*(2.4f+1.8f*rnd());
        constexpr int cols=10,rows=7;
        V prev[rows+1];
        C tint=mix(0xb3a994,0xcdc3ad,rnd());
        for(int col=0;col<=cols;col++){
            float u=(col==0||col==cols?float(col):col+.59f*(rnd()-.5f))/cols;
            float strength=sat(4*u)*sat(4-4*u),joint=.48f+.55f*rnd();
            float split=run*(rnd()-.5f)*.12f;
            V face[rows+1];
            for(int j=0;j<=rows;j++){
                float t=float(j)/rows;
                float px=x+(t*2-1)*run+u*skew+split;
                float pz=z+(u*2-1)*w+t*lean+.64f*(rnd()-.5f);
                float ledge=j%3==1?1.18f:.85f;
                float relief=strength*sat(t*6)*sat((1-t)*2)*height*(joint*ledge+.10f*rnd());
                face[j]={px,ground(px,pz)+relief-1.9f,pz};
            }
            if(col){
                for(int j=0;j<rows;j++){
                    float weather=sat(.45f*joint+.12f*rnd()+.38f-.16f*(j%3==0));
                    C shade=mix(0x857a68,tint,weather);
                    m.tri(prev[j],face[j],face[j+1],shade,-6);
                    m.tri(prev[j],face[j+1],prev[j+1],mix(shade,tint,.23f*rnd()),-6);
                }
            }
            std::copy_n(face,rows+1,prev);
        }
    }
    // Fractured limestone shelves along the eastern escarpment.
    unsigned rockSeed=38125;
    auto fault=[&](){rockSeed=1664525u*rockSeed+1013904223u;return (rockSeed>>8)/16777216.f;};
    for(int j=0;j<0;j++){ // the sharp loose shards are switched off
        float x=-337+71*fault(),z=1102+491*fault();
        if(outcrop(x,z)<.55f||ground(x-4,z)-ground(x+4,z)<6)continue;
        float w=2+6*fault(),height=2+7*fault();
        V a{x,ground(x,z)+height,z};
        V b=a+V{.41f,1.8f*fault()-1,w};
        V c{x+6,ground(x+6,z)-2,z-2},d{x+7,ground(x+7,z+w)-2,z+w};
        V toe=a+V{2.1f,-height*.42f,.51f*w};
        C chalk=mix(0x89887c,0xe2dbc9,fault());
        m.tri(a,b,toe,chalk,-6);
        m.tri(a,c,toe,mix(chalk,0x5b5147,.62f),-6);
        m.tri(toe,c,d,mix(chalk,0x9a8978,.45f),-6);
        m.tri(toe,d,b,chalk,-6);
        V back{x-5,ground(x-5,z)-1,z+1};
        m.tri(a,b,back,chalk,-6);
        m.tri(a,back,c,0x877c68,-6);
        m.tri(b,d,back,0x958b7b,-6);
    }
    // Switchbacks follow the same piecewise planar surface as the trees.
    std::vector<V> trail;
    auto walk=[&](std::initializer_list<V> route){
        V a=*route.begin();
        for(V b:route){
            int n=int(length(b-a)/1.6f)+1;
            V across=norm(cross(b-a,up))*1.62f;
            auto edge=[&](V v){v.y=ground(v.x,v.z)+.29f;return v;};
            V l=edge(a-across),r=edge(a+across);
            for(int j=1;j<=n;j++){
                V p=lerp(a,b,float(j)/n),q=edge(p-across),t=edge(p+across);
                m.quad(l,r,t,q,0xbca889);
                if(j%3==0)trail.push_back(p);
                l=q;r=t;
            }
            a=b;
        }
    };
    walk({{-462,0,1380},{-429,0,1436},{-501,0,1490},{-397,0,1525},{-382,0,1546},
          {-475,0,1583},{-456,0,1604},{-381,0,1624},{-420,0,1660},{-399,0,1691}});
    walk({{-576,0,1279},{-642,0,1218},{-534,0,1162},{-624,0,1103},{-570,0,1055},
          {-468,0,1114},{-394,0,1076},{-424,0,1005},saintSite});
    walk({{-705,0,1489},{-689,0,1399},{-692,0,1302},{-642,0,1218}});
    // Low limestone ramparts, two round bastions and the courtyard gardens.
    constexpr float cz=1322.f;
    auto fortStart=m.v.size();
    block(-532,cz,126,287,98,14.21f,0xa5977e);
    block(-532,cz,140.2f,252,82,.18f,0x64793e);
    auto lamp=[&](V p){
        m.cyl(p,.17f,.092f,3.75f,6,iron);
        m.cyl(p+up*3.75f,.24f,.39f,.68f,6,cream,2.15f);
        m.cyl(p+up*4.43f,.48f,.043f,.38f,6,iron);
    };
    auto fortressWall=[&](V a,V b){
        V along=norm(b-a),outside=cross(along,up);
        float w=length(b-a),yaw=atan2f(-along.z,along.x);
        auto slice=[&](float h,float width,float height,C c,float g){
            m.box((a+b)*.5f+up*h,{w+.63f,height,width},c,g,yaw);
        };
        constexpr C rough=0x9d9880;
        slice(4.95f,5.7f,10.28f,rough,.03f);
        slice(.55f,6.3f,1.5f,0x857964,.01f);
        slice(9.79f,6.4f,.44f,0x91866f,.02f);
        slice(10.46f,6,.81f,0x8a7e68,.01f);
        slice(10.89f,6.33f,.22f,0x91866f,.02f);
        // Weathered facing blocks, no two alike.
        unsigned chip=unsigned(int(a.x*7)*73856093)^unsigned(int(a.z*7)*19349663);
        auto dice=[&](){chip=chip*1664525u+1013904223u;return (chip>>8)/16777216.f;};
        int across=std::max(1,int(w/1.75f));
        for(int j=0;j<9;j++)for(int i=0;i<across;i++){
            if(dice()>.8f)continue;
            float u0=(i+.5f*(j%2))/across,u1=std::min(1.f,u0+(.72f+.26f*dice())/across),h=1.36f+j*.92f;
            if(u1<=u0)continue;
            V p=lerp(a,b,u0)+outside*(2.875f+.05f*dice()),q=lerp(a,b,u1)+outside*(2.875f+.05f*dice());
            C tone=mix(0x6e6351,0x918570,dice());
            m.quad(p+up*h,q+up*h,q+up*(h+.86f),p+up*(h+.86f),tone,.01f);
        }
        // Ashlar beds, deep reveals and capstones on the round bastions.
        for(int j=0;j<11;j++){
            V h=up*(.65f+j*.86f)+outside*2.864f;
            m.box((a+b)*.5f+h,{w+.12f,.03f,.036f},0x6e624f,.02f,yaw);
        }
        for(int i=0;i<int(w/5);i++){
            V p=lerp(a,b,(i+.5f)/int(w/5))+outside*2.88f;
            // Two rows of gun windows, the lower ones set between the upper.
            for(int row=0;row<2;row++){
                V q=p+up*(row?7.15f:3.55f)+along*(row?.7f:-.9f);
                m.box(q,{1.75f,1.7f,.24f},0xa99b82,.03f,yaw);
                m.box(q+outside*.05f,{1.02f,1.02f,.24f},0x2a2622,0,yaw);
                m.quad(q-along*.51f-up*.51f+outside*.18f,q+along*.51f-up*.51f+outside*.18f,
                       q+along*.72f-up*.72f+outside*.14f,q-along*.72f-up*.72f+outside*.14f,0x7b6e5a,.02f);
            }
        }
    };
    for(float s:{-1.f,1.f}){
        V a{-635,140.21f,cz+s*34},b{-554,140.21f,cz+s*30},
          c{-503,140.21f,cz+s*39},d{-447,140.21f,cz+s*32};
        fortressWall(s>0?a:b,s>0?b:a);
        V l=lerp(b,c,.36f),rightGate=lerp(b,c,.63f);
        fortressWall(s>0?b:l,s>0?l:b);
        fortressWall(s>0?rightGate:c,s>0?c:rightGate);
        block(-529,cz+s*28,140.38f,13,40,.085f,0xcfbd9e);
        {   // The gatehouse fills the gap in the wall.
            V e=norm(c-b),n{-e.z*s,0,e.x*s},g=lerp(b,c,.495f);
            float yaw=atan2f(-e.z,e.x);
            constexpr C ashlar=0xa2997f,trim=0xb3a58b;
            auto at=[&](float u,float h,float f){return g+e*u+up*h+n*f;};
            auto part=[&](float u,float h,float f,V size,C col,float glow=.04f){m.box(at(u,h+size.y*.5f,f),size,col,glow,yaw);};
            constexpr float half=2.9f,spring=4.3f,head=10.6f,deep=3.7f;
            for(float t:{-1.f,1.f}){
                part(t*5.15f,-.3f,0,{4.5f,10.9f,2*deep},ashlar);
                part(t*5.15f,-.3f,0,{4.9f,1.6f,2*deep+.4f},0x857964);
                for(int k=0;k<5;k++)part(t*5.15f,2.f+k*1.7f,0,{4.66f,1.1f,2*deep+.18f},k%2?0x8a7e68:0x918570);
                part(t*5.15f,5.4f,deep+.1f,{.55f,2.2f,.16f},0x2a2622,0);
                // Oak doors stand open inside the passage.
                part(t*2.72f,.2f,.9f,{.16f,5.2f,2.6f},0x96714e,.03f);
                for(float h:{1.1f,4.2f})part(t*2.62f,h,.9f,{.12f,.2f,2.5f},iron,0);
            }
            for(int k=0;k<12;k++){
                auto arch=[&](int q,float r,float f){float v=q*PI/12;return at(-r*cosf(v),spring+r*sinf(v),f);};
                for(float f:{-deep,deep}){
                    V p=arch(k,half,f),q=arch(k+1,half,f),p1=p,q1=q;
                    p1.y=q1.y=g.y+head;
                    m.quad(p,q,q1,p1,ashlar,.04f);
                    float f1=f+(f>0?.1f:-.1f);
                    m.quad(arch(k,half,f1),arch(k+1,half,f1),arch(k+1,half+.95f,f1),arch(k,half+.95f,f1),k%2?trim:0x857964,.04f);
                }
                m.quad(arch(k,half,-deep),arch(k+1,half,-deep),arch(k+1,half,deep),arch(k,half,deep),0x8a7d68,.02f);
            }
            part(0,head,0,{15.2f,.55f,2*deep+1.f},trim,.06f);
            part(0,head+.55f,0,{14.6f,1.25f,2*deep},ashlar);
            part(0,head+1.8f,0,{15.f,.3f,2*deep+.5f},trim,.06f);
            part(0,head+2.1f,0,{7.4f,1.1f,2*deep-1},ashlar);
            part(0,head+3.2f,0,{7.8f,.28f,2*deep-.6f},trim,.06f);
            // Stone shield over the keystone.
            part(0,head-1.55f,deep+.12f,{2.1f,2.3f,.3f},trim,.07f);
            part(0,head-1.3f,deep+.3f,{1.3f,1.6f,.2f},0x857964,.02f);
            part(0,head+.5f,deep+.2f,{1.1f,.7f,.4f},0x918570,.03f);
        }
        fortressWall(s>0?c:d,s>0?d:c);
        for(int i=0;i<8;i++)lamp({-624.f+i*24,140.29f,cz+s*43});
        float x=s<0?-635:-447,r=s<0?34.f:32.f;
        for(int i=0;i<18;i++){
            auto arc=[&](int k){float a=k*PI/18;return V{x+s*r*sinf(a),140.21f,cz+r*cosf(a)};};
            // Open the river-facing bastion onto the renewed east terrace.
            if(s>0&&i>=8&&i<10)continue;
            fortressWall(s>0?arc(i):arc(i+1),s>0?arc(i+1):arc(i));
        }
        block(x,cz,140.37f,13,50,.18f,stone);
        block(-547,cz+s*16,140.36f,134,7,.18f,stone);
    }
    for(int i=0;i<2;i++)m.cyl({-639,140.34f+i*.66f,cz},24.f-3*i,23.8f-3*i,.68f,32,stone);
    m.cyl({-639,141.68f,cz},18,18,.12f,32,0x6b7752);
    m.cyl({-538,140.4f,cz},.49f,.22f,31.1f,10,iron);
    for(int j=0;j<3;j++)for(int i=0;i<7;i++){
        auto flag=[&](int u,int v){return V{-538.f-2.34f*u,170.96f-2.71f*v-.64f*sinf(u*.5f),cz+1.58f*sinf(u*1.39f)};};
        m.quad(flag(i,j),flag(i+1,j),flag(i+1,j+1),flag(i,j+1),j==0?0xc5373e:j==1?0xf7efdf:0x3d7344,.087f);
    }

    // Park, low hedges and a path around the flagpole.
    for(float side:{-1.f,1.f}){
        for(int i=0;i<10;i++){
            V p{-610.f+i*12,140.4f,cz+side*23};
            if(fabsf(p.x+529)<10)continue;
            float h=7.6f+.84f*rnd();
            avenueTree(m,p,h,seed,true);
            block(p.x,p.z,140.4f,10.8f,2,.87f,0x425830);
        }
    }
    for(int i=0;i<32;i++){
        auto garden=[&](int k,float r){float t=PI*k/16;return V{-538+r*cosf(t),140.49f,cz+r*sinf(t)};};
        m.quad(garden(i,8),garden(i+1,8),garden(i+1,12),garden(i,12),0xe3cba8);
    }
    // East bastion promenade, bronze survey inlay and paired raised beds.
    block(-451,cz,140.6f,78,10,.18f,0xc2b7a5);
    m.cyl({-447,140.78f,cz},5,5,.05f,48,0xe3dbcc);
    for(int i=0;i<48;i++){
        auto rim=[&](int j){return V{-447+4.57f*cosf(j*PI/24),140.85f,cz+4.57f*sinf(j*PI/24)};};
        m.beam(rim(i),rim(i+1),.105f,bronze);
    }
    block(-447,cz,140.83f,.17f,9,.05f,bronze);
    for(float side:{-1.f,1.f}){
        block(-466,cz+14*side,140.56f,35,12,.31f,stone);
        block(-466,cz+14*side,140.87f,34,11,.12f,0x64743d);
        for(int j=0;j<6;j++){
            V center{-481+6.f*j,141.28f,cz+side*(10.8f+2.5f*(j%3))};
            m.sphere(center,{2.41f,.84f,1.6f},7,4,j%2?0x4b622e:0x7b8647);
        }
    }
    for(size_t i=fortStart;i<m.v.size();i++){
        auto& v=m.v[i];
        v.p=fortSite+yawed(v.p-V{-532,0,cz},fortAngle);
        v.n=yawed(v.n,fortAngle);
    }
    // North panorama terrace. A low parapet keeps the skyline visible from
    // eye (-391,152,1242), looking upriver toward the Chain Bridge.
    block(-439,1264,118,137,43,22.31f,stone,-4);
    block(-439,1264,140.31f,137.4f,43.5f,.13f,0xceb38a);
    block(-439,1242.63f,140.44f,137.2f,.62f,.31f,stone,.09f);
    block(-439,1242.63f,141.39f,137.2f,.53f,.14f,iron);
    for(int i=0;i<=136;i++){
        block(-507.f+i,1242.63f,140.71f,.092f,.11f,.76f,iron);
        if(i%12==0&&i<92)lamp({-507.f+i,140.44f,1244});
    }
    for(float x:{-482.f,-460.f,-438.f,-416.f,-394.f}){
        block(x,1262,140.89f,3.49f,.77f,.19f,0x71422c);
        block(x,1262.3f,141.12f,3.49f,.19f,.52f,0x81573d);
        for(float s:{-1.f,1.f})block(x+s*1.28f,1262,140.44f,.15f,.69f,.51f,iron);
    }
    // The Liberty Statue faces the Danube, holding the palm leaf above her head.
    V monument{-395,140.31f,cz};
    block(-391,cz,101,66,72,39.31f,0xae9f88,-4);
    // Projecting courses, piers and ironwork across both overlooks.
    auto terrace=[&](float x,float z,float width,int spans){
        block(x,z,139.53f,1.09f,width+.57f,.77f,0x937f67);
        block(x,z,140.30f,1.38f,width+.93f,.21f,sand,.05f);
        block(x,z,141.36f,.12f,width,.10f,iron);
        for(int i=0;i<=spans;i++){
            float p=z+width*(float(i)/spans-.5f);
            block(x,p,140.5f,1.14f,1.13f,1.04f,stone);
            block(x,p,141.54f,1.29f,1.31f,.19f,sand);
            block(x,p,131.31f,1.11f,1.8f,8.22f,0xb5a48b,-4);
            block(x,p,138.89f,1.42f,2.2f,.61f,sand);
            if(i==spans)continue;
            for(int k=1;k<7;k++)
                block(x,p+k*width/(7*spans),140.51f,.083f,.083f,.86f,iron);
        }
    };
    terrace(-358,cz,72,10);
    terrace(-370.5f,1264,43,6);
    for(int i=0;i<7;i++)m.box(monument+up*(.158f+i*.31f),{36.f-3*i,.31f,44.f-3*i},sand,.16f);
    m.box(monument+up*7.68f,{10.51f,11.07f,15.88f},stone,.17f);
    auto square=[&](float h,float width){return std::array<V,4>{{
        monument+V{width,h,width},monument+V{width,h,-width},monument+V{-width,h,-width},monument+V{-width,h,width}}};};
    auto low=square(2,4.42f),top=square(25.94f,2.72f);
    for(int i=0;i<4;i++)m.quad(low[i],low[(i+1)%4],top[(i+1)%4],top[i],sand,.24f);
    m.box(monument+up*26,{5.68f,.35f,5.68f},cream,.2f);
    // Stagger-jointed facing stones taper with the shaft.
    for(int j=0;j<28;j++){
        float y=13.22f+j*.45f;
        auto point=[&](float h,float u,int face){
            float radius=4.42f-(h-2)*1.7f/23.94f;
            return monument+yawed({radius+.014f,h,(u-.5f)*radius*2},face*PI*.5f);
        };
        for(int face=0;face<4;face++)for(int k=0;k<7;k++){
            float u=std::max(0.f,(k-.5f*(j%2))/6.f),v=std::min(1.f,(k+1-.5f*(j%2))/6.f);
            if(v<=u)continue;
            C c=mix(0xb5aa9a,0xe5d9c6,.33f+.65f*fault());
            m.quad(point(y,u,face),point(y,v-.003f,face),point(y+.435f,v-.003f,face),point(y+.435f,u,face),c,.17f);
        }
    }
    // The newer stone cross is in low relief on the river-facing plinth.
    m.box(monument+V{5.31f,7.8f,0},{.25f,8.46f,1.14f},0xf3f0df,.17f);
    m.box(monument+V{5.31f,9.44f,0},{.26f,1.14f,5.52f},0xf3f0df,.17f);
    V feet=monument+up*26.2f;
    auto bronzeCast=[&](V p,V scale){m.sphere(feet+p,scale,12,7,bronze,.16f);};
    auto elbow=[&](V a,V b,float w){m.rod(feet+a,feet+b,w,9,bronze,.15f);};

    // Wind lifts the hem toward the back. Rotate each pleat gradually
    // through the hips, then gather the folds at the waist.
    struct Fold {float y,x,z,depth,width,amplitude;};
    constexpr Fold folds[]={
        {.04f,-.54f,.21f,1.61f,1.48f,.19f},{.69f,-.98f,.55f,2.17f,1.86f,.28f},
        {2.38f,-.77f,.46f,2.03f,1.72f,.23f},{4.43f,-.28f,.21f,1.39f,1.44f,.15f},
        {5.91f,0,0,1.17f,1.44f,.09f},{7.11f,.02f,0,.87f,1.02f,.08f},
        {8.63f,.12f,0,1.09f,1.45f,.08f},{9.32f,.04f,0,.79f,1.66f,.064f},
        {9.79f,.03f,0,.56f,.57f,.023f}};
    auto drape=[&](Fold f,int j){
        float t=j*PI/36,angle=t+.105f*f.y;
        float r=1+f.amplitude*(.67f*cosf(13*t)+.33f*sinf(7*t));
        return feet+V{f.x+f.depth*r*cosf(angle),f.y,-f.z-f.width*r*sinf(angle)};
    };
    scene::bronze::liberty(m,feet); // the older faceted figure below is switched off
    for(int i=0;i<0;i++)for(int j=0;j<72;j++)
        m.quad(drape(folds[i],j),drape(folds[i],j+1),drape(folds[i+1],j+1),drape(folds[i+1],j),
               j%6==3?0x3c5043:bronze,.14f);
    constexpr bool oldFigure=false;
    if(oldFigure){
    bronzeCast({.16f,10.45f,0},{.75f,1.07f,.73f});
    bronzeCast({-.51f,10.76f,0},{.74f,.71f,.8f});
    bronzeCast({-.98f,10.39f,0},{.51f,.52f,.57f});
    bronzeCast({.86f,10.57f,0},{.21f,.22f,.16f});
    for(float s:{-1.f,1.f}){
        V lower{.04f,9.43f,s*1.12f},joint{.48f,11.55f,s*2.55f},hand{.4f,14.f,s*2.98f};
        elbow(lower,joint,.46f);
        elbow(joint,hand,.34f);
        bronzeCast(hand,{.41f,.51f,.35f});
    }

    for(float s:{-1.f,1.f}){
        bronzeCast({.819f,10.75f,s*.291f},{.09f,.077f,.21f});
        bronzeCast({.29f,10.52f,s*.68f},{.16f,.24f,.113f});
        bronzeCast({.48f,11.55f,s*2.55f},{.4f,.44f,.4f});
        elbow({-.24f,9.29f,s*1.31f},{.72f,8.51f,s*.67f},.14f);
    }
    bronzeCast({.812f,10.22f,0},{.14f,.071f,.232f});
    }
    auto leaf=[](float u){return V{.4f,13.32f+1.16f*sinf(u*PI),u*12.36f-6.18f};};
    for(int i=0;i<40;i++){
        float u=i/40.f;
        V p=leaf(u);
        m.rod(feet+p,feet+leaf(u+.025f),.126f,7,0x6d9680,.06f);
        if(i<4)continue;
        float w=powf(sinf((u-.08f)*PI/.92f),.74f);
        for(float q:{-1.f,1.f}){
            V t=p+V{w*q*(.85f+.45f*fault()),q*w*(.83f+.39f*fault())-.18f,1.53f*w};
            V mid=lerp(p,t,.58f)+V{0,.18f*w,0};
            V d{.11f,.125f,.224f};
            m.quad(feet+p,feet+mid-d,feet+t,feet+mid+d,i%2?0x7fa891:0x6d9680,.06f);
        }
    }
    for(float s:{-1.f,1.f}){
        V base=monument+V{11,0,21.57f*s};
        m.box(base+up*2.13f,{4.22f,4.38f,4.16f},sand,.18f);
        // Cast figures: a torch bearer on one side, a dragon fighter on the other.
        m.box(base+up*4.46f,{3.9f,.2f,3.7f},0x565f58,.01f);
        if(s>0)scene::bronze::torchBearer(m,base+up*4.52f);
        else scene::bronze::dragonSlayer(m,base+up*4.52f);
        m.box(base+up*4.26f,{4.49f,.24f,4.56f},cream,.15f);
    }

    // The colonnade of Saint Gellért and the falling water above Elisabeth Bridge.
    V saint=saintSite+up*(ground(saintSite.x,saintSite.z)+4);
    m.cyl({saint.x,8.8f,saint.z},24,21.8f,saint.y-8.8f,26,stone,.07f);
    for(int i=0;i<11;i++){
        auto plinth=[&](int k){
            float a=(k-5)*.271f;
            return saint+V{-17*cosf(a),0,17*sinf(a)};
        };
        V p=plinth(i);
        m.cyl(p,1.22f,.96f,12.16f,8,cream,.19f);
        m.cyl(p+up*11.55f,1.13f,1.73f,1.15f,8,sand,.17f);
        m.cyl(p,.15f+1.32f,1.3f,.57f,12,stone,.16f);
        m.cyl(p+up*11.12f,1.32f,1.22f,.38f,12,stone,.16f);
        if(i)m.beam(p+up*14.12f,plinth(i-1)+up*14.12f,2.49f,cream,.19f);
        if(i)m.beam(p+up*13,plinth(i-1)+up*13,2.04f,sand,.16f);
    }
    m.cyl(saint,4.66f,2.36f,5.16f,12,sand,.21f);
    m.cyl(saint+up*5.1f,1.65f,1.13f,6.81f,10,bronze,.17f);
    m.sphere(saint+up*12.64f,{.918f,1.075f,.92f},8,5,bronze,.21f);
    m.rod(saint+up*10.71f,saint+V{1.1f,14,-2.91f},.391f,8,bronze,.21f);
    m.beam(saint+V{1.1f,13.81f,-2.91f},saint+V{1.1f,17.9f,-2.91f},.281f,gold,.24f);
    m.beam(saint+V{1.1f,16.5f,-4.09f},saint+V{1.1f,16.5f,-1.71f},.25f,gold,.24f);
    m.rod(saint+V{0,10.6f,1.07f},saint+V{.92f,9.48f,1.82f},.36f,8,bronze);
    m.rod(saint+V{.92f,9.48f,1.82f},saint+V{1.45f,10.35f,.15f},.31f,8,bronze);
    // Arched lookout, balustrade and the stepped cascade. Keep each
    // apron above the natural rock instead of drawing straight blue rods.
    V bridge=saint+V{22.8f,-9.11f,0};
    for(int j=0;j<24;j++){
        auto arch=[&](int i,float r){
            float a=i*PI/24;
            return bridge+V{0,r*sinf(a),r*cosf(a)};
        };
        V a=arch(j,6.7f),b=arch(j+1,6.7f),c=arch(j,7.68f),d=arch(j+1,7.68f);
        m.quad(a,b,d,c,j%2?cream:sand,.14f);
        m.quad(c,d,{d.x,saint.y,d.z},{c.x,saint.y,c.z},stone,.11f);
        m.tri(bridge-V{.22f,0,0},a,b,0x443e32,.03f);
    }
    for(float side:{-1.f,1.f})m.box(bridge+V{-1.5f,2,side*12.1f},{3,14.21f,9},stone,.1f);
    m.box(bridge+up*9.16f,{4,.79f,34},sand,.14f);
    m.box(bridge+up*10.9f,{.74f,.28f,34},cream,.19f);
    for(int j=-20;j<=20;j++)m.cyl(bridge+V{0,9.41f,j*.81f},.21f,.14f,1.41f,6,sand,.13f);
    auto cascade=[&](int i,float side){
        float t=i/25.f,x=bridge.x+1.1f+78*t,z=bridge.z+side*(3.41f+1.28f*t+.61f*sinf(17*t))+1.13f*sinf(8*t);
        float y=std::max(ground(x,z)+1.05f,std::lerp(bridge.y,11.f,t));
        return V{x+.65f*sinf(side*7.1f+i),y+.16f*cosf(17*side+i),z};
    };
    for(int i=0;i<25;i++){
        for(int j=0;j<18;j++){
            float l=j/9.f-1,r=l+1/9.f;
            V a=cascade(i,l),b=cascade(i,r),c=cascade(i+1,l),d=cascade(i+1,r);
            V e=lerp(a,c,.61f),h=lerp(b,d,.61f);
            e.y=a.y-.14f;h.y=b.y-.14f;
            m.quad(a,b,h,e,mix(0x697570,0x81908b,fault()),.06f);
            m.quad(e,h,d,c,mix(0x8b9e98,0xbacac5,fault()),.13f);
        }
        for(int j=0;j<21;j++){
            float band=fault()*1.89f-.945f;
            V a=cascade(i,band),c=cascade(i+1,band),e=lerp(a,c,.61f);
            e.y=a.y-.14f;
            V peak=lerp(e,c,fault()*.62f)+V{.11f,.19f,0};
            V end=c+V{.14f,.25f,.08f*sinf(i+band)};
            m.tri(peak,end,lerp(peak,end,.47f)+V{.08f,.11f,.036f+.19f*fault()},0xdbe4dc,.19f);
        }
        for(float side:{-1.f,1.f}){
            V p=cascade(i,side);
            m.sphere(p-up*1.24f,{2.88f,2.28f,1.82f},7,4,mix(0x665c50,0xa69b87,fault()),-6);
        }
    }

    // Stand density follows the same damp hollows and dry spurs as the turf.
    // Jitter every candidate, reserving most of the trees for the river side.
    auto plant=[&](float x,float z,bool understory){
        V q=fortLocal(x,z);
        if((fabsf(q.x)<156&&fabsf(q.z)<62)||(x>-522&&x<-352&&z>1232&&z<1372)||
           (fabsf(x-saint.x)<37&&fabsf(z-saint.z)<31)||(x>-475&&z>1689))return;
        float y=ground(x,z);
        V site=cityAt(x,z);
        float crag=cliff::shoulder(site);
        if(crag>-5&&crag<6)return;
        if(crag<=-5)y=topAt(site,y);
        if(y<10.7f)return;
        float gap=clearing(x,z),rock=outcrop(x,z);
        if(rock>.66f||rnd()<.84f*gap*gap+.27f*rock)return;
        if(std::any_of(trail.begin(),trail.end(),[&](V t){
            return (x-t.x)*(x-t.x)+(z-t.z)*(z-t.z)<22;
        }))return;
        bool scrub=understory||rock>.43f;
        float h=scrub?4.5f+7.8f*rnd():(15+11*rnd())*(1-.24f*gap-.31f*rock);
        // Protect the panorama glide over the north terrace, and keep the
        // Liberty Statue's plinth visible from below across the river.
        if(x>-500&&z>1090&&z<1245)h=std::min(h,143.f-y-.15f*(1245-z));
        if(x>-377&&fabsf(z-1322)<58)h=std::min(h,138.f-y);
        // The open southern slope descends between the Liberty Statue and the baths.
        if(z>1355 && x>-674)h=std::min(h,146.f-.133f*(z-1355)-y);
        if(x>-321 && z>1580 && z<1705)h=std::min(h,crag<0?5.5f:32.f-y);
        if(x>saint.x&&fabsf(z-saint.z)<16)h=std::min(h,.19f*fabsf(z-saint.z));
        if(h<2.5f)return;
        bool detail=x>-415&&x<-280&&fabsf(z-1310)<112&&rnd()<.10f;
        V foot{x,y-.053f*h,z};
        if(x<-532)distantTree(m,foot,h,seed);
        else avenueTree(m,foot,h,seed,detail);
    };
    auto grove=[&](float start,float end,float spacing){
        for(float i=start;i+spacing<=end;i+=spacing)
            for(float j=860;j+spacing<=1850;j+=spacing){
                float x=i+spacing*rnd(),z=j+spacing*rnd();
                plant(x,z,false);
            }
    };
    grove(-1054,-553,26);
    grove(-553,-376,14);
    grove(-376,-246,8);
    // Layer the lower crowns at the foot of the cliffs. These grow in
    // small stands below the walking trails, leaving the light rock exposed.
    for(int k=0;k<135;k++){
        float sx=-394+129*rnd(),sz=1085+592*rnd();
        if(outcrop(sx,sz)>.54f || clearing(sx,sz)>.63f || (sx<-342&&sz<1245))continue;
        for(int j=0;j<6;j++){
            float a=2*PI*rnd(),r=13*rnd();
            plant(sx+r*cosf(a),sz+r*sinf(a),true);
        }
    }
    // Patches of scrub cling to shelves between the main rock faces.
    for(int i=0;i<86;i++){
        float x=-367+111*rnd(),z=1090+540*rnd();
        if(outcrop(x,z)<.22f)continue;
        for(int j=0;j<5;j++){
            float px=x+14*rnd()-7,pz=z+18*rnd()-9;
            plant(px,pz,true);
        }
    }
}

inline void buildHotel(Mesh& m) {
    constexpr C sand=0xe1caa7,stone=0xc9b798,cream=0xffe6bc,iron=0x34423d,copper=0x649784;
    constexpr V up{0,1,0};
    unsigned seed=752;
    auto rnd=[&](){seed=seed*1664525u+1013904223u;return (seed>>8)*(1.f/16777216);};
    auto block=[&](float x,float z,float y,float w,float d,float h,C c,float g=0.f){
        m.box({x,y+.5f*h,z},{w,h,d},c,g);
    };
    auto lamp=[&](V p){
        m.cyl(p,.17f,.092f,3.75f,6,iron);
        m.cyl(p+up*3.75f,.24f,.39f,.68f,6,cream,2.15f);
        m.cyl(p+up*4.43f,.48f,.043f,.38f,6,iron);
    };
    // Gellért Hotel and thermal baths, just south of the bridge approach.
    auto hotelWing=[&](float x,float z,float w,float d,float h){
        float y=9+h;
        block(x,z,8.55f,w,d,h+.45f,sand,-1);
        block(x,z,9,w+.6f,d+.6f,1.21f,stone,.09f);
        for(float b:{7.42f,h-1.91f,h-.14f})block(x,z,9+b,w+1.21f,d+1.21f,.53f,cream,.14f);
        float a=.5f*w,b=.5f*d,cut=std::min(a,b)*.7f;
        for(float s:{-1.f,1.f}){
            m.quad({x-a,y,z+s*b},{x+a,y,z+s*b},{x+a-cut,y+6,z+s*(b-cut)},{x-a+cut,y+6,z+s*(b-cut)},0x693f32);
            m.quad({x+s*a,y,z-b},{x+s*a,y,z+b},{x+s*(a-cut),y+6,z+b-cut},{x+s*(a-cut),y+6,z-b+cut},0x643c2f);
        }
        block(x,z,y+5.89f,w-cut*2,d-cut*2,.28f,0x654339);
        block(x,z,y+.36f,w+.5f,d+.5f,.42f,0xa9532f);
    };

    // OSM 46769968 in the hotel frame. The bath rotunda anchors the
    // north return, with two steps down to the western garden elevation.
    hotelWing(-280,1833,38,94,26);
    hotelWing(-306,1794,21,26,24);
    hotelWing(-329,1797.5f,39,20,20);
    hotelWing(-325,1856.5f,50,21,20);
    hotelWing(-344,1827,14,39,16);
    m.cyl({-280,8.6f,1780},10,10,23,32,sand);
    for(float h:{9.1f,16.f,29.9f})m.cyl({-280,h,1780},10.35f,10.35f,.5f,32,cream);
    // Slanted southern lot boundary.
    m.box({-282,20,1877},{36,22,10},sand,-1,-.24f);
    m.box({-282,31,1877},{37,.7f,11},cream,.12f,-.24f);
    for(int i=-3;i<=3;i++)for(int j=0;j<4;j++)
        m.box(V{-282,14.f+4*j,1877}+yawed({i*4.6f,0,5},-.24f),{2.5f,2.6f,.42f},iron,.11f,-.24f);
    // Continuous pale stucco behind the riverfront, so the generic mapped
    // window grid does not show through the modelled arched bays.
    block(-260.93f,1836,9.3f,.22f,90,25.62f,0xecd7a9,.09f);
    auto bayArch=[&](float x,float y,float z,float radius,float rise,C fill){
        auto edge=[&](int i,float dr){
            float a=i*PI/12;
            return V{x,(rise+dr)*sinf(a)+y,z+(radius+dr)*cosf(a)};
        };
        for(int j=0;j<12;j++){
            m.tri({x,y,z},edge(j,0),edge(j+1,0),fill);
            m.quad(edge(j,0),edge(j+1,0),edge(j+1,.24f),edge(j,.24f),j%3?cream:stone,.12f);
        }
        block(x+.08f,z,y+rise-.22f,.31f,.37f,.64f,cream,.15f);
    };
    // A flat ribbon from a to b, w wide along n. Enough for thin iron and trim.
    auto strip=[&](V a,V b,V n,C c,float g=0.f){m.quad(a-n,b-n,b+n,a+n,c,g);};
    // Rounded slab with a railing of thin iron bars.
    auto balcony=[&](float z,float y,float half,float deep){
        auto rim=[&](int k,float r){float a=k*PI/8;return V{-260.1f+deep*r*sinf(a),y,z-half*r*cosf(a)};};
        for(int k=0;k<8;k++){
            m.quad(rim(k,1.04f)-up*.05f,rim(k+1,1.04f)-up*.05f,rim(k+1,.45f)-up*.72f,rim(k,.45f)-up*.72f,stone,.08f);
            m.tri(V{-260.1f,y,z},rim(k,1.04f),rim(k+1,1.04f),cream,.08f);
            for(float h:{.14f,1.02f})strip(rim(k,1)+up*h,rim(k+1,1)+up*h,up*.045f,0x4f5a55);
        }
        for(int k=1;k<16;k++){
            V p=lerp(rim(k/2,1),rim((k+1)/2,1),.5f);
            m.quad(p+V{0,.1f,-.03f},p+V{0,.1f,.03f},p+V{0,1.f,.03f},p+V{0,1.f,-.03f},0x4f5a55);
        }
    };
    // Three tall arches stand in front of the middle windows of each wing.
    auto loggia=[&](float zc){
        constexpr float face=-258.86f,pitch=5.34f,half=1.78f,spring=26.05f,top=29.3f;
        for(int i=-1;i<=2;i++){
            float w=pitch-2*half,z=zc+(i-.5f)*pitch;
            block(-259.6f,z,16.6f,1.5f,w,spring-16.6f,0xeedaaf,.1f);
            block(-259.5f,z,16.7f,1.75f,w+.24f,1.1f,cream,.12f);
            block(-259.5f,z,top-.25f,1.95f,w*.75f,1.2f,stone,.12f);
            m.sphere({-258.75f,top+1.05f,z},{.42f,.4f,.42f},6,3,cream,.12f);
        }
        for(int i=-1;i<=1;i++){
            float z=zc+i*pitch;
            for(int k=0;k<10;k++){
                auto arch=[&](int q){float a=PI*q/10;return V{face,spring+1.75f*powf(std::max(0.f,sinf(a)),.72f),z+half*cosf(a)};};
                V a=arch(k),b=arch(k+1),back{-1.5f,0,0};
                m.quad(a,b,{face,top,b.z},{face,top,a.z},0xeedaaf,.1f);
                m.quad(a+back,b+back,b,a,0xcdbb98,.05f);
                V c0{face+.05f,spring,z};strip(a+V{.05f,0,0},b+V{.05f,0,0},norm((a+b)*.5f-c0)*.13f,cream,.16f);
            }
            // Stone balustrade on the upper floor.
            block(-259.3f,z,20.1f,1.3f,2*half,.3f,cream,.12f);
            block(-258.95f,z,21.3f,.36f,2*half,.22f,cream,.14f);
            for(int k=-3;k<=3;k++)block(-258.95f,z+k*.5f,20.4f,.2f,.22f,.9f,cream,.1f);
        }
        block(-259.6f,zc,top,1.62f,pitch*3+.4f,.3f,cream,.14f);
    };
    // A cornice that swings up over every bay.
    auto wave=[&](float x,float y,float z,float half,float rise,float thick){
        auto at=[&](int k){
            float u=k/8.f*2-1,s=1-fabsf(u);
            return V{x,y+rise*(s<.35f?.22f*sinf(s*PI/.35f)*.4f:powf((s-.35f)/.65f,.55f)),z+u*half};
        };
        for(int k=0;k<8;k++){
            V a=at(k),b=at(k+1),t{thick*.5f,0,0};
            strip(a+t,b+t,up*(thick*.5f),cream,.16f);
            strip(a+up*(thick*.5f),b+up*(thick*.5f),t,cream,.16f);
            m.quad({x,y-.5f,a.z},{x,y-.5f,b.z},b,a,0xe2d0ac,.1f);
        }
    };
    for(float side:{-1.f,1.f}){
        loggia(1836+side*(13.65f+2*5.34f));
        for(int i=0;i<6;i++){
            float z=1836+side*(13.65f+i*5.34f);
            wave(-259.32f,33.95f,z,2.67f,.95f,.34f);
            // Terrace rail over the ground floor, with clipped cones in pots.
            wave(-258.95f,16.95f,z,2.67f,.5f,.22f);
            V pot{-259.05f,16.7f,z+2.67f};
            m.cyl(pot,.34f,.42f,.7f,5,stone,.08f);
            m.cyl(pot+up*.7f,.36f,.0f,1.5f,5,0x33512b);
            block(-260.74f,z,16.86f,.23f,3.96f,11.09f,0xe8d3a6,.06f);
            bayArch(-260.48f,27.95f,z,1.98f,1.44f,0xdcc9a4);
            for(float k:{-1.f,1.f}){
                float axis=z+k*2.26f;
                block(-260.5f,axis,10.1f,.87f,.49f,20.32f,0xeedaaf,.14f);
                block(-260.44f,axis,27.37f,1.2f,.63f,.56f,cream,.18f);
                block(-260.46f,axis,16.28f,1.24f,.82f,.38f,cream,.13f);
            }
            for(int j=0;j<4;j++){
                float y=16.78f+4.17f*j;
                bool occupied=rnd()<.19f;
                C pane=occupied?0xe0b883:(i+j)%2?0x2f3d47:0x42505b;
                block(-260.36f,z,y,.29f,2.49f,2.82f,0xa8906c);
                block(-260.18f,z,y+.15f,.12f,2.21f,2.51f,pane,occupied?.29f:0.f);
                block(-260.08f,z,y+.15f,.14f,.14f,2.5f,0xefe7d8,.08f);
                block(-260.09f,z,y+1.97f,.15f,2.33f,.14f,0xefe7d8,.08f);
                block(-260.12f,z,y-.15f,1.26f,3.11f,.31f,cream,.18f);
                if(j==3)bayArch(-260.08f,y+2.71f,z,1.14f,.58f,0x34434c);
                // White casements, and iron balconies on the plain bays.
                for(float k:{-1.f,1.f})strip({-260.05f,y+.15f,z+k*1.05f},{-260.05f,y+2.65f,z+k*1.05f},{0,0,.09f},0xefe7d8,.08f);
                if(j>0&&(i==0||i>3))balcony(z,y-.02f,1.62f,1.15f);
            }
            block(-260.44f,z,10.16f,.51f,3.48f,4.05f,0x293944);
            bayArch(-260.14f,14.21f,z,1.74f,1.37f,0x293944);
            for(float k:{-1.f,0.f,1.f})block(-260.02f,z+k*.83f,10.12f,.17f,.12f,4.31f,stone);
            block(-260.12f,z,34.77f,2.31f,2.62f,1.42f,0xecd7a9,.08f);
            block(-258.87f,z,34.85f,.23f,1.63f,1.22f,0x243341);
            bayArch(-258.73f,36.06f,z,.87f,.48f,0x243341);
            m.beam({-259.8f,36.81f,z},{-263.5f,37.21f,z},.42f,0x7a4a3a);
        }
    }
    for(float y:{16.38f,29.85f,33.67f,34.84f})
        block(-260.31f,1836,y,1.79f,90,.31f,cream,.18f);
    for(float z:{1791.f,1881.f}){
        m.cyl({-267,9,z},6.62f,6.55f,26.92f,24,0xe8d3a6,.07f);
        m.cyl({-267,35.72f,z},7.19f,6.92f,.82f,24,cream,.17f);
        m.cyl({-267,36.54f,z},6.98f,5.5f,2.1f,24,copper,.1f);
        m.cyl({-267,38.64f,z},5.5f,4.35f,2.4f,24,copper,.1f);
        m.cyl({-267,41.04f,z},4.35f,3.75f,1.8f,24,copper,.1f);
        for(float h:{10.f,16.3f,33.6f})m.cyl({-267,h,z},6.95f,6.9f,.42f,24,cream,.14f);
        m.cyl({-267,42.7f,z},4.12f,4.12f,.42f,24,0x4f7a68,.08f);
        for(int k=0;k<24;k++)for(int j=0;j<5;j++){ // the melon shaped cap
            auto melon=[&](int q,int s){
                float t=s*PI/10,a=q*PI/12,r=(3.72f-.42f*(q%3==0))*cosf(t);
                return V{-267+r*cosf(a),43.05f+2.75f*sinf(t),z-r*sinf(a)};
            };
            m.quad(melon(k,j),melon(k,j+1),melon(k+1,j+1),melon(k+1,j),k%3?copper:0x5a8c79,.1f);
        }
        m.cyl({-267,45.6f,z},.5f,.06f,1.1f,8,copper,.1f);
    }
    hotelWing(-270,1836,24,22,30);
    block(-257.91f,1836,16.9f,.32f,21.94f,17.21f,0xdfcda6,.1f);
    for(int i=-2;i<=1;i++){
        float z=1836+4.44f*(i+.5f);
        for(int j=0;j<4;j++){
            float y=17.42f+j*4.08f;
            block(-257.67f,z,y,.21f,2.62f,2.94f,0x2d3c49);
            block(-257.51f,z,y,.19f,.18f,2.98f,0xefe7d8,.08f);
            for(float k:{-1.f,1.f})block(-257.53f,z+k*1.28f,y,.24f,.22f,3.05f,0xefe7d8,.08f);
            block(-257.54f,z,y+2.13f,.19f,2.68f,.18f,0xefe7d8,.08f);
            block(-257.48f,z,y-.18f,1.12f,3.39f,.21f,stone,.12f);
        }
    }
    for(int j=-2;j<=2;j++){
        V p{-255.54f,16.84f,1836.f+4.44f*j};
        m.cyl(p,1.06f,.81f,16.81f,9,cream,.2f);
        for(float y:{.05f,.38f,15.77f,16.14f})
            m.cyl(p+up*y,1.21f,1.16f,.24f,12,stone,.14f);
        m.cyl(p+up*16.18f,.92f,1.38f,.89f,9,stone,.18f);
    }
    block(-257,1836,16.63f,6.83f,22.11f,.97f,stone,.2f);
    block(-257,1836,33.77f,6.83f,22.11f,1.13f,cream,.21f);
    for(int i=-2;i<=2;i++){
        float z=1836.f+i*4.27f;
        block(-257.63f,z,34.87f,.9f,2.81f,1.79f,0x35434c);
        bayArch(-257.11f,36.66f,z,1.41f,1.38f,0x35434c);
        for(float k:{-1.f,0.f,1.f})block(-257.04f,z+k*.71f,34.87f,.23f,.11f,2.82f,cream);
        if(abs(i)==2){
            V pedestal{-256,38,z};
            m.cyl(pedestal,1.45f,1.11f,1.87f,8,stone);
            pedestal.x=-257.3f;pedestal.z=1836+(i<0?-9.75f:9.75f);
            block(pedestal.x,pedestal.z,38,2.3f,2.3f,2.6f,0xdfcda6,.08f);
            block(pedestal.x,pedestal.z,40.5f,2.6f,2.6f,.32f,cream,.14f);
            for(int k=0;k<4;k++)for(float s:{-.75f,.75f})
                m.cyl(pedestal+up*2.8f+yawed({1.0f,0,s},k*PI*.5f),.2f,.17f,1.5f,5,cream,.12f);
            m.cyl(pedestal+up*2.8f,.85f,.85f,1.5f,10,0x8f8064);
            m.cyl(pedestal+up*4.3f,1.32f,1.32f,.26f,14,cream,.14f);
            m.sphere(pedestal+up*4.45f,{1.18f,1.35f,1.18f},14,8,0xb9a986,.08f);
            m.sphere(pedestal+up*5.85f,{.24f,.3f,.24f},6,4,cream);
        }
    }
    // Steep terracotta shoulders and an open copper lantern.
    for(float s:{-1.f,1.f}){
        m.quad({-282,39,1836+s*11},{-258,39,1836+s*11},{-265,47,1836+s*4},{-275,47,1836+s*4},s>0?0x74463a:0xa65a3d);
        m.quad({-270+s*12,39,1825},{-270+s*12,39,1847},{-270+s*5,47,1840},{-270+s*5,47,1832},s>0?0xa65a3d:0x74463a);
        for(int i=-2;i<=2;i++)
            m.beam({-270+s*12,39,1836.f+5.5f*i},{-270+s*5,47,1836.f+2*i},.16f,0x8a4a33);
    }
    block(-270,1836,46.7f,10.3f,8.5f,.5f,0x4f7a68,.05f);
    block(-270,1836,47.0f,9.9f,8.1f,1.5f,copper,.08f);
    block(-270,1836,48.5f,7.2f,6.f,3.9f,0x2c3b39);
    for(int j=-3;j<=3;j++)for(float s:{-1.f,1.f})block(-270+s*4.35f,1836.f+1.2f*j,48.5f,.5f,.46f,3.9f,copper,.08f);
    for(float side:{-1.f,1.f})for(int i=-2;i<=2;i++)
        block(-270+i*1.9f,1836+side*3.6f,48.5f,.46f,.5f,3.9f,copper,.08f);
    block(-270,1836,52.3f,9.7f,8.2f,.5f,0x4f7a68,.05f);
    // The bell dome: a rounded box, coved in at the top.
    for(int k=0;k<9;k++){
        auto ring=[&](int q,int i){
            float t=q*PI/18,r=powf(std::max(0.f,cosf(t)),.75f),a=i*PI/14,c=cosf(a),s=sinf(a);
            auto box=[](float v){return copysignf(powf(fabsf(v),.55f),v);};
            float flute=1+.02f*(i%2);
            return V{-270+4.75f*r*box(c)*flute,52.8f+4.3f*sinf(t),1836-4.f*r*box(s)*flute};
        };
        for(int i=0;i<28;i++)m.quad(ring(k,i),ring(k,i+1),ring(k+1,i+1),ring(k+1,i),i%2?copper:0x5a8c79,.09f);
    }
    m.cyl({-280,31,1780},10,10,9,20,sand,.09f);
    for(float y:{31.f,34.43f,39.55f})m.cyl({-280,y,1780},10.41f,10.31f,.43f,32,cream,.11f);
    for(int i=0;i<16;i++){
        float a=i*PI/8;
        V center={-280+10.07f*cosf(a),36.86f,1780-10.07f*sinf(a)};
        for(int j=0;j<14;j++){
            auto port=[&](int k,float r){return center+yawed({.09f,r*cosf(k*PI/7),r*sinf(k*PI/7)},a);};
            m.tri(center,port(j,.86f),port(j+1,.86f),0x243341);
            m.quad(port(j,.86f),port(j+1,.86f),port(j+1,1.19f),port(j,1.19f),cream,.13f);
        }
    }
    m.sphere({-280,40,1780},{10.12f,9.77f,10.12f},32,10,0xb09c74,.08f);
    for(int j=0;j<6;j++)lamp({-248,9,1787.f+j*16.2f});
    for(int j=-4;j<=4;j++)if(abs(j)>=2)
        avenueTree(m,{-246.f+(j%2)*1.5f,8.77f,1836.f+j*10.6f},6.1f+rnd()*2,seed,true);


    // Curved copper ribs over the projecting riverfront bays.
    for(float z:{1791.f,1881.f}){
        for(int i=-4;i<=4;i++){
            float a=i*PI/8;
            V radial{cosf(a),0,-sinf(a)},base{-267,9,z};
            for(int j=0;j<4;j++){
                V p=base+up*(9.08f+j*4.12f)+radial*6.62f;
                if(radial.z*(z-1836)<-20)continue; // hidden inside the wing
                m.box(p+radial*.02f,{.24f,3.f,1.95f},0xefe7d8,.09f,a);
                m.box(p+radial*.06f,{.24f,2.6f,1.5f},0x2f3d47,.05f,a);
                V side{radial.z,0,-radial.x},rail=p-up*.35f+radial*.95f,sash=p+radial*.2f;
                strip(sash-up*1.3f,sash+up*1.3f,side*.07f,0xefe7d8,.08f);
                strip(sash+up*.6f-side*.75f,sash+up*.6f+side*.75f,up*.06f,0xefe7d8,.08f);
                for(float h:{-.8f,.1f}){
                    strip(rail+up*h-side*1.02f,rail+up*h+side*1.02f,up*.045f,0x4f5a55);
                    for(float s:{-1.f,1.f})strip(rail+up*h+side*(s*1.02f),rail+up*h+side*(s*1.02f)-radial*.9f,up*.045f,0x4f5a55);
                }
                for(int q=-4;q<=4;q++)strip(rail-up*.8f+side*(q*.25f),rail+up*.1f+side*(q*.25f),side*.028f,0x4f5a55);
                m.box(p-up*1.4f+radial*.3f,{1.5f,.26f,2.2f},cream,.11f,a);
            }
            for(int half=0;half<2;half++){
                float t=(i+.5f*half)*PI/8;V out{cosf(t),0,-sinf(t)};
                V rib[]={base+up*27.6f+out*7.f,base+up*29.7f+out*5.52f,base+up*32.1f+out*4.37f,base+up*33.8f+out*3.8f};
                V wide{out.z*.13f,0,-out.x*.13f};
                for(int q=0;q<3;q++)for(float s:{-1.f,1.f})
                    m.quad(rib[q]+wide*s,rib[q+1]+wide*s,rib[q+1]+out*.14f,rib[q]+out*.14f,0x8fb7a2);
            }
        }
    }
    // Tall glazed arches behind the colonnade and a metal entrance canopy.
    for(int i=-2;i<=2;i++){
        float z=1836+4.33f*i;
        block(-257.91f,z,10, .32f,3.75f,5.1f,iron);
        block(-257.72f,z,10,.15f,.16f,5.1f,stone);
        for(int j=0;j<9;j++){
            auto arch=[&](int k){float a=k*PI/9;return V{-257.71f,15.1f+1.84f*sinf(a),z+1.84f*cosf(a)};};
            m.tri({-257.71f,15.1f,z},arch(j+1),arch(j),iron);
            m.beam(arch(j),arch(j+1),.23f,cream);
        }
    }
    block(-254,1836,14,8.34f,13.1f,.39f,copper);
    for(float z:{1830.f,1842.f})m.cyl({-250.43f,9,z},.18f,.14f,5,7,iron);
    // Enamel rooftop lettering facing the Danube.
    for(float y:{39.15f,40.7f,42.3f})block(-257.1f,1836,y,.12f,15.4f,.12f,0x5a4a40);
    for(int i=-4;i<=4;i++){
        block(-257.1f,1836+i*1.9f,38.3f,.1f,.1f,4.1f,0x5a4a40);
        m.beam({-257.1f,42.2f,1836+i*1.9f},{-259.3f,38.6f,1836+i*1.9f},.09f,0x5a4a40);
    }
    for(int i=0;i<7;i++){
        float z=1843.17f-i*2.13f;
        auto stroke=[&](float a,float b,float c,float d){
            m.beam({-256.78f,39.63f+b,z-a},{-256.78f,39.63f+d,z-c},.42f,0xfff9ec,.68f);
        };
        if(i!=6)stroke(0,0,0,2.49f);
        if(i!=2&&i!=3)stroke(0,2.49f,1.42f,2.49f);
        if(i<5)stroke(0,0,1.42f,0);
        if(i==1||i==4||i==5)stroke(0,1.29f,1.23f,1.29f);
        if(i==4)stroke(.51f,2.92f,.94f,3.43f);
        if(i==0){stroke(.74f,1.09f,1.39f,1.09f);stroke(1.39f,1.09f,1.39f,0);}
        if(i==5){stroke(1.32f,2.49f,1.32f,1.29f);stroke(.58f,1.29f,1.49f,0);}
        if(i==6)stroke(.71f,0,.71f,2.49f);
    }
    for(int k=-1;k<=1;k++){
        V pole{-253.36f,17.29f,1836+5.18f*k};
        V tip=pole+V{4.72f,5.57f,float(k)};
        m.rod(pole,tip,.079f,6,iron);
        for(int j=0;j<3;j++){
            auto fabric=[&](int i){
                V point=lerp(tip,pole,.12f*i);
                return point+V{0,0,.34f*sinf(i*1.78f)};
            };
            V drop{-.21f,-3.45f,.22f};
            m.quad(fabric(j),fabric(j+1),fabric(j+1)+drop,fabric(j)+drop,
                k==0?(j==0?0xb62d39:j==1?0xe6e4d6:0x306a4a):0x324f81,.11f);
        }
    }
    // Bath hall dome and segmented glazed barrel vault.
    for(int i=0;i<16;i++){
        float a=i*PI/8;
        V dir{cosf(a),0,sinf(a)};
        for(int j=0;j<7;j++){
            auto rib=[&](int k){float t=k*PI/14;return V{-280,40,1780}+dir*(10.22f*cosf(t))+up*(9.84f*sinf(t));};
            m.beam(rib(j),rib(j+1),.3f,0x9c885f,.05f);
        }
    }
    m.cyl({-280,49.3f,1780},2.6f,2.1f,.8f,20,0xb09c74,.08f);
    m.cyl({-280,50.1f,1780},1.9f,.12f,1.3f,20,0xb09c74,.08f);
    {   // The small domed turret on the river side of the baths.
        V t{-271.6f,8.7f,1772.4f};
        auto part=[&](float y,float w,float h,C c,float g){m.box(t+up*(y+h*.5f),{w,h,w},c,g,.6f);};
        part(0,6.4f,26.5f,0xe8d3a6,.07f);
        for(float y:{7.4f,22.6f,26.3f})part(y,6.9f,.45f,cream,.14f);
        for(int k=0;k<4;k++){
            float a=.6f+k*PI*.5f;
            for(float u:{-1.15f,0.f,1.15f}){
                m.box(t+up*24.6f+yawed({u,0,3.24f},a),{.62f,1.9f,.12f},0x243341,.1f,a);
                m.box(t+up*13.2f+yawed({u*1.2f,0,3.24f},a),{.8f,2.4f,.12f},0x243341,.1f,a);
            }
        }
        m.cyl(t+up*26.7f,2.95f,2.95f,1.2f,24,cream,.12f);
        m.sphere(t+up*27.7f,{2.9f,3.1f,2.9f},16,8,0xb09c74,.08f);
        for(int k=0;k<12;k++)for(int j=0;j<4;j++){
            auto rib=[&](int q){float v=q*PI/8.4f;return t+up*(27.7f+3.14f*sinf(v))+yawed({2.94f*cosf(v),0,0},k*PI/6);};
            strip(rib(j),rib(j+1),yawed({0,0,.13f},k*PI/6),0x87744f,.05f);
        }
        m.sphere(t+up*30.95f,{.34f,.5f,.34f},6,4,cream);
    }
    // Join the stepped street wall to the round hall.
    block(-292,1784,8.84f,8,12,22,stone);
    block(-292,1784,30.84f,8.5f,12.5f,.55f,cream);
    // North-facing arcades and the west return.
    auto arcade=[&](V p,float yaw,int floors){
        auto point=[&](float u,float y,float d){return p+yawed({u,y,d},yaw);};
        auto trim=[&](float u,float y,float d,V size,C c){m.box(point(u,y,d),size,c,.1f,yaw);};
        trim(0,13,-.08f,{2.84f,5.6f,.26f},iron);
        trim(0,12.8f,-.28f,{.14f,5.7f,.13f},stone);
        for(float x:{-2.f,2.f})trim(x,19,-.16f,{.36f,18,.55f},cream);
        for(int j=0;j<floors;j++){
            float y=18.7f+3.83f*j;
            trim(0,y,-.11f,{2.39f,2.73f,.32f},j%3?0x47535b:0x374042);
            trim(0,y,-.32f,{.13f,2.74f,.14f},stone);
            trim(0,y+.5f,-.32f,{2.48f,.11f,.13f},stone);
            trim(0,y-1.39f,-.26f,{2.94f,.31f,.74f},cream);
        }
        auto rim=[&](int j,float r){float t=j*PI/10;return point(r*cosf(t),17+3.83f*(floors-1)+r*sinf(t),-.46f);};
        for(int j=0;j<10;j++)m.quad(rim(j,1.78f),rim(j,2.11f),rim(j+1,2.11f),rim(j+1,1.78f),cream);
    };
    for(int i=-3;i<=3;i++){
        float a=i*.47f;
        V p=V{-280,0,1780}+yawed({0,0,-10},a);
        for(float h:{26.8f,30.7f}){
            m.box(p+up*h,{4.8f,.49f,1.42f},cream,.09f,a);
            for(float k:{-1.f,1.f})m.box(p+up*(h-1)+yawed({k*2,0,0},a),{.48f,1.65f,1},stone,.09f,a);
        }
        for(int k=-1;k<=1;k++)m.box(p+up*28.93f+yawed({k*.83f,0,0},a),{.48f,1.9f,.38f},iron,.1f,a);
        for(float k:{-1.f,1.f})m.beam(p+up*33.94f,p+up*30.91f+yawed({k*2.45f,0,0},a),.52f,cream);
    }
    for(int i=0;i<7;i++)arcade({-346.f+4.5f*i,0,1787.5f},0,3);
    for(int i=0;i<5;i++)arcade({-314.f+4.5f*i,0,1781},0,4);
    for(int i=-3;i<=3;i++){
        float a=i*.47f;
        arcade(V{-280,0,1780}+yawed({0,0,-10},a),a,3);
    }
    for(int i=0;i<8;i++)arcade({-351,0,1810.f+4.75f*i},PI*.5f,2);
    // Enclosed bath hall and glazed barrel roof.
    block(-318,1826.5f,8.7f,38,40,12,stone);
    block(-318,1826.5f,20.7f,38.6f,40.6f,.45f,0x807364);
    for(int i=0;i<10;i++){
        auto glass=[&](int k,float x){float t=k*PI/10;return V{x,21.1f+7*sinf(t),1829+12*cosf(t)};};
        m.quad(glass(i,-334),glass(i,-302),glass(i+1,-302),glass(i+1,-334),0x62959b,.18f);
        for(float x:{-334.f,-302.f})m.tri({x,21.1f,1829},glass(i,x),glass(i+1,x),0x527680);
        for(int j=0;j<=10;j++)m.beam(glass(i,-334+j*3.2f),glass(i+1,-334+j*3.2f),.21f,cream);
    }
    // Outdoor wave pool (105945543), thermal pool (105945545), crescent lawn (902865186).
    block(-389,1826,8.75f,76,59,.68f,0xd1c2aa);
    for(float z:{1797.f,1855.f}){
        block(-389,z,9.41f,76,.5f,1.57f,stone);
        block(-389,z,10.98f,76,.73f,.27f,cream);
        for(int j=0;j<8;j++)avenueTree(m,{-423.f+j*9.25f,9.41f,z+(z<1800?2.f:-2.f)},6+rnd()*4,seed,false);
    }
    for(float x:{-425.f,-380.f})for(int i=0;i<5;i++)
        avenueTree(m,{x,9.42f,1803.f+i*10.4f},6+rnd()*4,seed,false);
    block(-402,1817,9.4f,35,5,.13f,0x68884e);
    for(int i=0;i<7;i++)avenueTree(m,{-416.f+i*5,9.43f,1817},5.5f+rnd()*3,seed,false);
    auto pool=[&](V center,std::initializer_list<V> rim){
        V a=*rim.begin();
        for(V b:rim){
            if(dot(a-b,a-b)>.001f){
                m.tri(center,a,b,0x43989c,.16f);
                m.beam(a,b,.42f,cream);
            }
            a=b;
        }
    };
    pool({-402,9.48f,1835},{{-421.7f,9.48f,1834.3f},{-420.9f,9.48f,1837.8f},
        {-418.2f,9.48f,1839.3f},{-417.8f,9.48f,1841.7f},{-385.9f,9.48f,1843.5f},
        {-385,9.48f,1829.7f},{-416.8f,9.48f,1827.4f},{-417.3f,9.48f,1829.4f},
        {-420.4f,9.48f,1830.4f},{-421.7f,9.48f,1834.3f}});
    pool({-396,9.48f,1804},{{-402.8f,9.48f,1801.2f},{-402.7f,9.48f,1807.9f},
        {-389,9.48f,1807.6f},{-389.1f,9.48f,1800.9f},{-402.8f,9.48f,1801.2f}});
    for(int i=0;i<16;i++){
        auto bed=[&](int k,float r){float t=k*PI/16;return V{-356-r*sinf(t),9.56f,1837+r*cosf(t)};};
        m.quad(bed(i,8),bed(i,16),bed(i+1,16),bed(i+1,8),0x668045);
        m.beam(bed(i,16),bed(i+1,16),.29f,cream);
        if(i%4==2)lamp(bed(i,13));
    }
    for(int i=0;i<6;i++)for(float side:{-1.f,1.f}){
        V p{-415.f+i*5.3f,9.43f,1834.5f+.32f*i+side*11};
        m.cyl(p,.06f,.05f,2.4f,5,iron);
        m.cyl(p+up*2.4f,1.57f,.12f,.52f,8,i%3?cream:0x487e79);
        for(float x:{-1.f,1.f})m.box(p+V{x,.23f,0},{.77f,.25f,2.05f},0xf5e4cc);
    }
}
} // namespace scene
