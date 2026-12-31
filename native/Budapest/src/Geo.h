#pragma once
#include "Geometry.h"
#include <cstring>
#include <string>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
namespace scene::geo {
namespace fs=std::filesystem;
// Local tangent grid in metres. Origin is at 47.49898 N, 19.04350 E.
struct Placement {
    V origin,anchor;
    float angle;
    V operator()(V local) const {return anchor+yawed(local-origin,angle);}
    void add(Mesh& m,const Mesh& obj)const{m.append(obj,anchor-yawed(origin,angle),angle);}
};
constexpr Placement parl{{273,0,-840},{175,0,-900.5f},-.1114f},
    royal{{-385,0,285},{-308.9f,0,330.1f},.719f},chain{{},{12,0,1},.282f},
    gell{{-395,0,1322},{341,0,1360},.55f},hotel{{-260,0,1828},{698,0,1678},.117f},
    bme{{-271,0,2150},{944,0,1918},.659f},elte{{-351,0,3116},{1409,0,2845},.194f},
    corv{{256,0,1930},{1092,0,1443},.685f},market{{392,0,1850},{1120,0,1320},.68f},
    basil{{720,0,-266},{790,0,-203},.138f},bastion{{-410,0,-410},{-697,0,-337.79f},.44f},
    bazaarPlot{{-238,0,285},{-69.59f,0,452.94f},.356f},
    cable{{-260,0,51},{-323,0,134},.288f},a38{{-168,0,2850},{1461.6f,0,2489.7f},.446f},
    ruin{{1104,0,400},{1493,0,228},-.25f},elisabeth{{0,0,1040},{465,0,876},.472f},
    liberty{{0,0,1760},{859.445f,0,1473.68f},.6513f},petofi{{0,0,2770},{1495.375f,0,2243.99f},.6175f};
constexpr V northBlock={-351.5639f,9,2996.1429f}, southBlock={-352.6694f,9,3237.1610f};
struct Reader {
    std::vector<char> bytes;
    size_t off=0;
    Reader(const char* fileName="Budapest.bin",const char* signature="DUNAOSM2"){
        fs::path path=fs::path(__FILE__).parent_path().parent_path()/fileName;
#ifdef __APPLE__
        char buf[4096];uint32_t len=sizeof(buf);
        if(_NSGetExecutablePath(buf,&len)==0){
            fs::path file=fs::path(buf).parent_path().parent_path()/"Resources"/fileName;
            if(fs::exists(file))path=file;
        }
#endif
        if(!fs::exists(path))path=fileName;
        std::ifstream file(path,std::ios::binary|std::ios::ate);
        auto n=file.tellg();
        if(!file||n<8||n>128*1024*1024)throw std::runtime_error(std::string("Missing or invalid ")+fileName);
        bytes.resize(size_t(n));file.seekg(0);file.read(bytes.data(),n);
        if(!file||memcmp(bytes.data(),signature,8)!=0)throw std::runtime_error("Invalid Budapest map header");
        off=8;
    }
    template<typename T>T get(){
        T a;
        if(off+sizeof(T)>bytes.size())throw std::runtime_error("Truncated Budapest data");
        memcpy(&a,bytes.data()+off,sizeof(T));off+=sizeof(T);return a;
    }
};
struct Bank {float l,r,il,ir;};
struct Atlas{
    Reader blob;
    std::vector<int16_t> elevation;
    std::vector<uint8_t> streets;
    std::array<Bank,1001> bank;
    Atlas(){
        elevation.resize(833*833);
        for(auto& h:elevation)h=blob.get<int16_t>();
        for(auto& b:bank)b=blob.get<Bank>();
        streets.reserve(8192*8192);
        auto n=blob.get<uint32_t>();
        for(unsigned i=0;i<n;i++){
            uint16_t count=blob.get<uint16_t>();uint8_t v=blob.get<uint8_t>();
            if(streets.size()+count>8192*8192)throw std::runtime_error("Invalid map tile");
            streets.insert(streets.end(),count,v);
        }
        if(streets.size()!=8192*8192)throw std::runtime_error("Incomplete street map");
    }
};
inline const Atlas& data(){static Atlas db;return db;}
inline float shore(int side,float z){
    float j=std::clamp(z*.1f+500.f,0.f,999.999f);
    auto& b=data().bank;
    int k=int(j);
    return std::lerp(side>0?b[k].r:b[k].l,side>0?b[k+1].r:b[k+1].l,j-k);
}
inline float slope(int s,float z){return (shore(s,z+18)-shore(s,z-18))/36.f;}
inline float grade(int s,float z){float a=slope(s,z);return sqrtf(1+a*a);}
inline float edge(int s,float z,float off=0){return shore(s,z)+s*off*grade(s,z);}
inline float blend(float v){v=std::clamp(v,0.f,1.f);return v*v*(3-2*v);}
inline float ridge(float x,float z){
    const auto& grid=data().elevation;
    float a=std::clamp(x/25+416.f,0.f,831.999f),b=std::clamp(z/25+416.f,0.f,831.999f);
    int i=int(a),j=int(b);
    auto v=[&](int q){return std::lerp(float(grid[q*833+i]),float(grid[q*833+i+1]),a-i);};
    return std::lerp(v(j),v(j+1),b-j)*.125f;
}
inline float height(float x,float z){
    float dem=ridge(x,z),bank=shore(-1,z);
    // Filter building returns on the river plain. Keep the surveyed relief in Buda.
    float v=9+std::max(0.f,dem-116)*blend((dem-116)/19);
    float west=blend((bank-x-30)/78);
    if(x>bank)v=9+std::max(0.f,dem-124)*blend((x-2700)/1000);
    else v=std::lerp(9.f,v,west);
    // The modelled hill provides the exposed cliffs and Citadella plateau.
    V q=yawed(V{x,0,z}-gell.anchor,-gell.angle)+gell.origin;
    float inner=std::min({-235-q.x,1050+q.x,q.z-840,1860-q.z});
    v=std::lerp(v,9.f,blend((inner+18)/61));
    if(z>1550 && x>530)v=std::lerp(v,9.f,blend((z-1550)/82)*blend((x-530)/68));
    V p=yawed(V{x,0,z}-royal.anchor,-royal.angle);
    auto level=[&](float dx,float dz,float w,float h,float y,float fall){
        v=std::lerp(v,y,1.f-blend(std::max(fabsf(dx)-w,fabsf(dz)-h)/fall));
    };
    level(p.x,p.z,101,178,59,70);
    {   // River terraces and stairs: keep the ground under them.
        float cap=57.5f-.555f*(p.x-84);
        float w=(1-blend((fabsf(p.z)-172)/30))*blend((p.x-70)/14)*(1-blend((p.x-152)/40));
        v=std::lerp(v,std::min(v,cap),w);
    }
    V u=yawed(V{x,0,z}-bastion.anchor,-bastion.angle);
    level(u.x,u.z,73,94,59,51);
    if(u.x>65 && u.x<181 && fabsf(u.z)<122){
        float v1=std::max(19.f,59.f-.73f*(u.x-69));
        v=std::lerp(v,std::min(v,v1),1-blend(std::max((u.x-142)/38,(fabsf(u.z)-86)/36)));
    }
    V arcade=yawed(V{x,0,z}-bazaarPlot.anchor,-bazaarPlot.angle);
    level(arcade.x,arcade.z,14,128,12.8f,30);
    V r=yawed(V{x,0,z}-cable.anchor,-cable.angle);
    level(r.x,r.z,48,40,std::clamp(34.5f-.58f*r.x,9.f,59.f),46);
    if(fabsf(z)<4850)v=std::lerp(9.f,v,blend((bank-x-16)/31));
    return v;
}
// The foot of Margaret Bridge is where its two navigable spans change bearing.
inline V margit(V p){
    float x=p.x*(p.x<0?1.51f:1.39f);
    float a=std::lerp(.029f,-.476f,blend((x+31)/62));
    auto xyz=V{9,0,-1746}+yawed({x,p.y,p.z+1650},a);
    return xyz;
}
inline V crossing(int i,V p){return i==0?margit(p):i==1?petofi(p):liberty(p);}
inline V walk(V p){
    int s=p.x>0?1:-1;
    float z=p.z*.862f;
    return {edge(s,z,fabsf(p.x)-190.f),p.y,z};
}
// The bronze sits on the upper promenade on the city side of the tracks.
constexpr V bronzeOffset{27.36f,4.23f,-18.55f};
inline V bronzeSite(V p){return walk(p+bronzeOffset);}
inline V mainRiver(float z,float bias){
    float left=shore(-1,z),right=shore(1,z);
    return {(left+right)*.5f+bias*(right-left)/414,0,z};
}
inline V quayPath(float q,int side){
    // Selected waypoints on the two tram 2 tracks, including the Parliament detour.
    static const V rail[]={{318,9,-1518},{249,9,-1220},{237,9,-1104},{246,9,-1068},{310,9,-1051},
        {323,9,-1030},{325,9,-780},{310,9,-757},{205,9,-738},{181,9,-666},{128,9,-651},
        {115,9,-629},{130,9,-512},{190,9,-210},{219,9,-129},{251,9,-88},{261,9,-70},{254,9,-24},
        {255,9,9},{273,9,67},{281,9,158},{353,9,350},{378,9,410},{456,9,585},{521,9,704},
        {552,9,789},{607,9,899},{642,9,957},{677,9,1002},{957,9,1314},{1086,9,1476},
        {1150,9,1550},{1196,9,1589},{1284,9,1620},{1450,9,1795},{1560,9,1906},
        {1610,9,1980},{1763,9,2199},{1841.9f,9,2241.5f},
        {1858.6f,9,2263.4f},{1865.7f,9,2278.9f},{1872.1f,9,2300.2f},
        {1881.9f,9,2338.2f},{1916.5f,9,2477.7f},{1930.6f,9,2532.8f},
        {1939.74f,9,2570.6f},{1942.05f,9,2579.2f},{1946.42f,9,2592.7f},
        {1951.23f,9,2604.8f},{1962.41f,9,2627.75f},{1978.99f,9,2654.77f},
        {2019.16f,9,2721.63f},{2052.f,9,2780}};
    static const auto arclen=[](){
        std::array<float,std::size(rail)> a{};
        for(size_t j=1;j<a.size();j++)a[j]=a[j-1]+length(rail[j]-rail[j-1]);
        return a;
    }();
    float s=std::clamp(q+arclen[18],.01f,arclen.back()-.01f);
    int j=int(std::upper_bound(arclen.begin(),arclen.end(),s)-arclen.begin())-1;
    float k=(s-arclen[j])/(arclen[j+1]-arclen[j]);
    V d=rail[j+1]-rail[j];
    V b=norm(rail[std::min<int>(j+2,int(arclen.size())-1)]-rail[j]),c=norm(rail[j+1]-rail[std::max(0,j-1)]);
    V p=rail[j]+d*(k*k*(3-2*k))+length(d)*(c*(k*(1-k)*(1-k))-b*(k*k*(1-k)));
    V tangent=norm(c*(1-k)+b*k);
    // Keep both tracks riverward of the Little Princess rail on the upper walk.
    p.x-=3.65f*blend((94.f-fabsf(p.z-337.43f))/61.f);
    p+=V{tangent.z,0,-tangent.x}*(side*1.67f);
    p.y+=.24f;
    return p;
}
}
