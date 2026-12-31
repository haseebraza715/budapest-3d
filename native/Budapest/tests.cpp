// Run with zsh native.zsh from the native directory.
#include "src/Geo.h"
#include "src/Scene.h"
#include "src/CanopyAtlas.h"
#include "src/Foliage.h"
#include "src/Sun.h"
#include <cstdio>
#include <cstdlib>
#include <iterator>
#include <limits>

namespace {
using namespace scene;

void require(bool ok, const char* label) {
    if (!ok) {
        std::fprintf(stderr, "FAIL  %s\n", label);
        std::exit(EXIT_FAILURE);
    }
}

bool unit(V v) {
    return std::abs(dot(v,v)-1.f) < .0005f;
}

bool inWorld(V p) {
    // Include the distant mountain ranges, not just the flyable area.
    return std::abs(p.x) < 12000 && std::abs(p.z) < 12000 && p.y > -1000 && p.y < 2500;
}

size_t inspect(const Mesh& mesh, const char* kind, float seconds) {
    require(!mesh.v.empty() && mesh.v.size()%3 == 0, "empty or incomplete triangle mesh");
    for (size_t i=0; i<mesh.v.size(); ++i) {
        const auto& v=mesh.v[i];
        if (!inWorld(v.p) || !unit(v.n) || !std::isfinite(v.glow)) {
            std::fprintf(stderr, "FAIL  %s at %.3fs, vertex %zu, p=(%g,%g,%g) n=(%g,%g,%g) glow=%g\n",
                kind,seconds,i,v.p.x,v.p.y,v.p.z,v.n.x,v.n.y,v.n.z,v.glow);
            std::exit(EXIT_FAILURE);
        }
    }
    return mesh.v.size()/3;
}

void atlas() {
    const auto& map=geo::data();
    require(map.streets.size()==8192*8192 && map.elevation.size()==833*833,"map dimensions");
    std::array<size_t,8> classes{};
    std::array<size_t,64> roadTiles{};
    for(size_t i=0;i<map.streets.size();++i){
        unsigned c=map.streets[i];
        require(c<classes.size(),"invalid land-use class");
        ++classes[c];
        if(c==4||c==5)++roadTiles[(i/8192/1024)*8+(i%8192)/1024];
    }
    for(size_t n:roadTiles)require(n>5000 && n<400000,"road coverage per square kilometre");
    require(classes[4]>3000000 && classes[5]>2000000 && classes[6]>400000,"street and rail coverage");
    // Use the shader's metre-grid origin. These points distinguish a flipped or shifted map.
    auto category=[&](int x,int z){return map.streets[(z+3584)*8192+x+3072];};
    require(category(255,9)==6 && category(943,1918)==4,"Pest tram and BME street alignment");
    for(int i=0;i<=1000;i++){
        auto b=map.bank[i];
        require(std::isfinite(b.l+b.r+b.il+b.ir)&&b.l<b.r,"finite ordered river banks");
        if(i<1000)for(int side:{-1,1}){
            float z=i*10.f-5000;
            require(std::abs(geo::shore(side,z+5)-.5f*(geo::shore(side,z)+geo::shore(side,z+10)))<.1f,
                    "bank interpolation");
        }
    }
    // East-west sections in metres, not the length of each skewed bridge.
    struct Section {float z,west,east;};
    constexpr Section sections[]={{-900,-283,97},{0,-174,203},{880,238,577},{1470,667,1044},
                                  {1920,1017,1474},{2250,1272,1718},{2730,1526,1903},{2960,1579,1955}};
    for(auto [z,w,e]:sections){
        float l=geo::shore(-1,z),r=geo::shore(1,z);
        require(std::abs(l-w)<10 && std::abs(r-e)<10 && std::abs(r-l-(e-w))<10,"Danube cross-section");
    }
    const auto& island=map.bank[300];
    require(island.l<island.il && island.ir-island.il>150 && island.ir<island.r,"Margaret Island channels");
    require(geo::height(-281,333)>50 && geo::height(790,-203)<12,"Buda and Pest relief");
    std::printf("Map       %zu road cells in %zu tiles, %zu banks, %zu reference sections\n",
                classes[4]+classes[5],roadTiles.size(),map.bank.size(),std::size(sections));
}

void landmarks() {
    struct Site {geo::Placement frame; V local,expected; int view;};
    const Site sites[]={
        {geo::bme,{-271,9,2150},{944,9,1918},10},
        {geo::elte,geo::northBlock,{1385.34f,9,2727.50f},11},
        {geo::elte,geo::southBlock,{1430.72f,9,2964.21f},11}
    };
    int probes=0;
    for(auto [frame,local,expected,view]:sites){
        V center=frame(local),normal=yawed({1,0,0},frame.angle);
        require(length(center-expected)<3 && center.x<geo::shore(-1,center.z),"campus georeferencing");
        require(dot(normal,norm(geo::mainRiver(center.z,0)-center))>.7f,"campus facade facing away from water");
        for(int x=-60;x<=40;x+=10)for(int z=-70;z<=70;z+=10){
            V p=frame(local+V{float(x),0,float(z)});
            require(std::abs(geo::height(p.x,p.z)-9)<1,"campus buried by terrain or floating");
            ++probes;
        }
        for(float u:{0.f,.5f,1.f}){
            Camera c=shot(view,u,0);
            V target=expected+V{0,17,0}-c.eye;
            float extent=dot(target,c.forward())*tanf(c.fov*PI/360);
            require(dot(c.eye-center,normal)>0 && std::abs(dot(target,c.right()))<extent*16/9 &&
                    std::abs(dot(target,c.up()))<extent,"campus outside landscape camera");
        }
    }
    for(auto [view,point]:{std::pair{1,V{175,36,-900.5f}}, {3,{-308.9f,65,330.1f}}, {14,{1120,24,1320}},
                           {25,{790,51,-203}}, {26,{1092,24,1443}}}){
        Camera c=shot(view,.5f,0);
        require(dot(c.forward(),norm(point-c.eye))>.96f,"landmark camera orientation");
    }
    std::printf("Sites     %d campus terrain probes, 14 landmark sightlines\n",probes);
}

void navigation() {
    int samples=0;
    for(int i=0;i<boatCount;i++)for(int t=0;t<=1200;t+=2){
        auto b=vessel(i,t);
        require(std::abs(b.pos.y)<.1f,"vessel waterline");
        for(float x:{-4.2f,4.2f})for(float z:{-20.f,0.f,20.f}){
            V p=b.pos+yawed({x,0,z},b.yaw);
            require(p.x>geo::shore(-1,p.z)+2 && p.x<geo::shore(1,p.z)-2,"hull outside river");
        }
        V velocity=vessel(i,t+2).pos-vessel(i,t-2).pos;
        if(std::abs(velocity.z)<5000){ // Exclude route wrap at the ends of the map.
            require(length(velocity)>15 && dot(norm(velocity),yawed({0,0,1},b.yaw))>.9f,
                    "vessel stalled or bow misaligned");
        }
        ++samples;
    }
    for(int q=-1200;q<=3000;q+=10){
        V a=geo::quayPath(q,-1),b=geo::quayPath(q,1);
        require(std::abs(length(a-b)-3.34f)<.01f && a.x>geo::shore(1,a.z),"Pest tram track position");
    }
    std::printf("Routes    %d vessel poses, 421 tram track pairs\n",samples);
}

void transformedNormals() {
    Mesh block,world;
    block.box({-351,21,3002},{151,24,81},0xa25434);
    geo::elte.add(world,block);
    size_t offset=world.v.size();
    world.box({195,6,410},{5,2,18},0xab9d8b);
    remap(world,offset,geo::walk);
    for(size_t j=0;j<world.v.size();j+=3){
        const auto& a=world.v[j];
        V expected=norm(cross(world.v[j+1].p-a.p,world.v[j+2].p-a.p));
        for(size_t k=j;k<j+3;k++)
            require(unit(world.v[k].n)&&dot(expected,world.v[k].n)>.9999f,"stale or inverted transformed normal");
    }
    std::printf("Normals   %zu transformed faces\n",world.v.size()/3);
}

void canopy() {
    constexpr int n=canopyTile,area=n*n;
    const auto pixels=canopyPixels();
    require(pixels.size()==8*area*4 && pixels==canopyPixels(),"repeatable RGBA canopy atlas");
    std::array<uint32_t,8> masks{};
    for(int tile=0;tile<8;++tile){
        int coverage=0,edges=0,wood=0,dark=0,bright=0;
        for(int y=0;y<n;++y)for(int x=0;x<n;++x){
            auto p=pixels.data()+4*((tile/4*n+y)*4*n+tile%4*n+x);
            int alpha=p[3];
            require(p[0]<=alpha && p[1]<=alpha && p[2]<=alpha,"canopy channels must be premultiplied");
            if(!x||!y||x==n-1||y==n-1)require(!alpha,"clipped canopy edge");
            coverage+=alpha>=125; // 0.49 cutout in the shadow pass
            edges+=alpha>0 && alpha<255;
            wood+=p[2]>127;
            dark+=alpha==255 && p[0]<90;
            bright+=alpha==255 && p[0]>190;
            masks[tile]=masks[tile]*16777619u+alpha;
        }
        require(coverage>area/4 && coverage<area*3/4 && edges>area/100,"canopy cutout and soft edges");
        require(wood>area/500 && wood<coverage/4 && dark>area/30 && bright>area/30,"twigs and dappled leaves");
        for(int j=0;j<tile;++j)require(masks[tile]!=masks[j],"duplicate canopy silhouette");
    }
    std::printf("Canopy    %zu distinct tiles, %zu premultiplied pixels\n",masks.size(),pixels.size()/4);
}

void trees() {
    using foliage::Detail;
    constexpr V base{10,7,-24};
    constexpr int seeds=16;
    auto same=[](const Vertex& a,const Vertex& b){
        return a.color==b.color && a.glow==b.glow && length(a.p-b.p)==0 && length(a.n-b.n)==0;
    };
    size_t total=0;
    unsigned tiles=0;
    for(int seed=0;seed<seeds;++seed){
        size_t prevCards=0,prevWood=0;
        for(auto level:{Detail::distant,Detail::street,Detail::close}){
            Mesh tree,repeat,other;
            foliage::grow(tree,base,10,seed,level);
            if(level==Detail::distant)distantTree(repeat,base,10,seed);
            else avenueTree(repeat,base,10,seed,level==Detail::close);
            foliage::grow(other,base,10,seed+1,level);
            size_t triangles=inspect(tree,"tree",0);
            auto matches=[&](const Mesh& m){
                return std::equal(tree.v.begin(),tree.v.end(),m.v.begin(),m.v.end(),same);
            };
            require(matches(repeat),"tree detail selection and repeatability");
            require(!matches(other),"tree seed ignored");
            size_t cards=0;
            float top=base.y,bottom=base.y+10;
            for(size_t i=0;i<tree.v.size();){
                const auto* v=&tree.v[i];
                bottom=std::min(bottom,v->p.y);
                if(v->glow==0){i+=3; continue;}
                require(i+6<=tree.v.size() && v->glow>=-27 && v->glow<=-20 &&
                        v->glow==floorf(v->glow),"invalid canopy tile");
                tiles|=1u<<unsigned(-v->glow-20);
                // The shader reads the corner from the high byte and one tile per quad.
                constexpr unsigned uv[]={0,1,2,0,2,3};
                for(int j=0;j<6;++j){
                    require(v[j].color>>24==uv[j] && v[j].glow==v->glow,"leaf UV or tile mismatch");
                    top=std::max(top,v[j].p.y);
                }
                require(same(v[0],v[3]) && same(v[2],v[4]) &&
                        length(cross(v[1].p-v[0].p,v[5].p-v[0].p))>.001f,"split or collapsed leaf card");
                ++cards;
                i+=6;
            }
            require(bottom<=base.y && bottom>base.y-1 && top>base.y+8 && top<base.y+13,"tree height and root");
            require(cards>prevCards && triangles-2*cards>prevWood,"tree detail must increase for leaves and wood");
            prevCards=cards;
            prevWood=triangles-2*cards;
            total+=cards;
            // Remapping must rotate curved leaf normals without flattening the crown.
            remap(tree,0,geo::elte);
            for(size_t i=0;i<tree.v.size();++i)if(repeat.v[i].glow<0)
                require(length(tree.v[i].n-yawed(repeat.v[i].n,geo::elte.angle))<.001f,"remapped leaf normal");
        }
    }
    require(tiles==0xff,"unused canopy tile");
    std::printf("Trees     %d seeds at 3 detail levels, %zu leaf cards\n",seeds,total);
}

void sunlight() {
    Daylight dawn(7),noon(13),dusk(19),night(0);
    require(dawn.sun.x>.95f && dusk.sun.x<-.95f && dawn.twilight>.9f && dusk.twilight>.9f,"east dawn, west dusk");
    require(noon.sun.z>.65f && noon.sun.y>.65f && noon.day==1 && noon.lights==0 && noon.twilight==0,
            "southern midday sun");
    require(night.sun.y<-.5f && night.day==0 && night.lights==1 && night.twilight==0,"midnight lighting");
    Daylight prev=night;
    for(int minute=1;minute<=1440;++minute){
        Daylight d(minute/60.f);
        require(unit(d.sun) && unit(d.shadow) && d.shadow.y>0,"sun and shadow directions");
        if(d.sun.y>.15f)require(dot(d.sun,d.shadow)>.999f,"daytime shadow alignment");
        auto bounded=[](float v){return v>=0 && v<=1;};
        require(bounded(d.day) && bounded(d.twilight) && bounded(d.lights),"lighting energy outside [0,1]");
        require(length(d.sun-prev.sun)<.005f && std::abs(d.day-prev.day)<.02f &&
                std::abs(d.twilight-prev.twilight)<.03f && std::abs(d.lights-prev.lights)<.04f,
                "abrupt sun, sky or lamp change");
        prev=d;
    }
    require(length(prev.sun-night.sun)<.0001f && prev.day==night.day &&
            prev.twilight==night.twilight && prev.lights==night.lights,"midnight discontinuity");
    std::puts("Lighting  1440 one-minute steps, dawn, noon, dusk and midnight");
}

void geometry() {
    Mesh m;
    buildCity(m);
    const size_t fixed=inspect(m,"static",0);
    // Include fractional frames, both ends of the funicular ride and long runs.
    constexpr float times[]={0,1.f/60,.5f,3,9,21.25f,42.5f,63.75f,85,120,240,600,3600};
    size_t low=std::numeric_limits<size_t>::max(), high=0;
    std::vector<V> start;
    bool moved=false;
    for (float t : times) {
        liveCity(m,t);
        const size_t count=inspect(m,"live",t);
        low=std::min(low,count);
        high=std::max(high,count);
        if (t==0) {
            for (const auto& v : m.v) start.push_back(v.p);
        } else if (!moved && start.size()==m.v.size()) {
            for (size_t i=0; i<start.size() && !moved; ++i)
                moved=length(start[i]-m.v[i].p)>.01f;
        } else if (start.size()!=m.v.size()) {
            moved=true;
        }
    }
    require(moved,"live geometry did not advance");
    std::printf("Geometry  %zu static triangles, %zu live samples with %zu–%zu triangles each\n",
                fixed,std::size(times),low,high);
}

void cameras() {
    static_assert(nViews>0);
    constexpr float aspects[]={16.f/9,9.f/16};
    constexpr float phases[]={0,.25f,.5f,.75f,1};
    Flight f;
    for (int i=0; i<nViews; ++i) {
        f.select(i);
        require(f.current==i && !f.tour && !f.custom && f.phase==0,"view selection");
        for (float aspect : aspects) for (float u : phases) {
            f.aspect=aspect;
            f.phase=u*Flight::duration;
            f.time=(i+u)*Flight::duration;
            Camera c=f.camera();
            V x=c.right(),y=c.up(),z=c.forward();
            if (!inWorld(c.eye) || !inWorld(c.aim) || !(c.fov>0 && c.fov<180) ||
                !(length(c.aim-c.eye)>.001f) || !unit(x) || !unit(y) || !unit(z) ||
                std::abs(dot(x,y))+std::abs(dot(x,z))+std::abs(dot(y,z))>.001f) {
                std::fprintf(stderr,"FAIL  camera %d (%s), phase %g, aspect %g\n",i,views[i],u,aspect);
                std::exit(EXIT_FAILURE);
            }
        }
    }
    std::printf("Cameras   %d views, %zu poses\n",nViews,nViews*std::size(aspects)*std::size(phases));
}

void controls() {
    Flight f;
    f.current=nViews-1;
    f.cycle=true;
    f.paused=true;
    const float hour=f.hour;
    f.advance(Flight::duration+1);
    require(f.time==0 && f.phase==0 && f.current==nViews-1 && f.hour==hour,"paused tour drift");
    f.paused=false;
    f.advance(Flight::duration+1);
    require(f.time>0 && f.current==0 && std::abs(f.phase-1)<.001f && f.hour!=hour,"tour wrap and resume");
    f.select(-1);
    require(f.current==nViews-1,"previous view wrap");
    f.select(nViews);
    require(f.current==0,"next view wrap");

    const Camera before=f.camera();
    f.keys['w']=true;
    f.advance(.1f);
    f.keys['w']=false;
    Camera after=f.camera();
    V delta=after.eye-before.eye;
    require(f.custom && !f.tour && dot(delta,before.forward())>.01f &&
            length(after.aim-before.aim-delta)<.001f,"manual forward motion");
    f.rotate(.23f,.07f,false);
    Camera turned=f.camera();
    require(length(turned.eye-after.eye)<.001f && dot(turned.forward(),after.forward())<.9999f,
            "turn in place");
    f.rotate(-.12f,-.08f,true);
    Camera orbit=f.camera();
    require(length(orbit.aim-turned.aim)<.001f && length(orbit.eye-turned.eye)>.01f,"orbit around target");
    for(float sign:{-1.f,1.f}){
        f.move(V{50000,50000,50000}*sign);
        Camera c=f.camera();
        V bound=sign>0?V{3520,1090,3970}:V{-2790,.8f,-3450};
        require(length(c.eye-bound)<.01f && dot(c.forward(),orbit.forward())>.999f,"flight boundary and heading");
    }
    Flight light;
    for(int i=0;i<nViews;++i){
        light.select(i);
        require(light.hour==viewHour[i]&&light.hour>=0&&light.hour<24,"preset for selected view");
        light.setHour(11.25f);
        light.select(i+1);
        require(light.hour==11.25f,"manual time survives viewpoint change");
        light.useViewLight();
        require(!light.cycle&&light.localLight&&light.hour==viewHour[light.current],"restore location lighting");
    }
    light.tour=true;
    light.advance(Flight::duration+.01f);
    require(light.hour==viewHour[light.current],"time follows tour cut");
    std::printf("Controls  9 navigation checks, %d lighting checks\n",nViews*3+1);
}

}

int main() {
    atlas();
    landmarks();
    navigation();
    transformedNormals();
    canopy();
    trees();
    sunlight();
    geometry();
    cameras();
    controls();
    std::puts("All CPU checks passed.");
}
