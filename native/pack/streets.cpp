// Store the 8192 x 8192 categorical street layer as a grid of 4 x 4 patches.
// A 2048 x 2304 RG8 texture holds 16-bit patch IDs above the patch table.
// Integer texel loads reconstruct the full-resolution map without filtering.
#include <cstdio>
#include <array>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <stdexcept>
#include <unordered_map>
#include <zlib.h>
using Patch=std::array<unsigned char,16>;
struct Hash {
    size_t operator()(const Patch& a)const{
        uint64_t lo,hi;
        memcpy(&lo,a.data(),8);memcpy(&hi,a.data()+8,8);
        return lo*0x9e3779b97f4a7c15ull+(hi^(hi>>27))*0xbf58476d1ce4e5b9ull;
    }
};
int main(int argc,char** argv){
    if(argc!=2)return 2;
    const std::string dir=std::string(argv[1])+"/";
    constexpr int width=8192,grid=2048,base=grid*grid*2;
    std::vector<unsigned char> road(width*width), atlas(base+65536*16);
    auto original=gzopen((dir+"roads.gz").c_str(),"rb");
    if(!original||gzread(original,road.data(),road.size())!=int(road.size())||gzclose(original)!=Z_OK)
        throw std::runtime_error("Road data incomplete");
    std::unordered_map<Patch,unsigned,Hash> table;
    for(int j=0;j<grid;j++)for(int i=0;i<grid;i++){
        Patch patch;
        for(int row=0;row<4;row++)
            memcpy(patch.data()+row*4,road.data()+(j*4+row)*width+4*i,4);
        auto [pos,added]=table.emplace(patch,table.size());
        const auto id=pos->second;
        if(id>=65536)throw std::runtime_error("Street tile table overflow");
        if(added)memcpy(atlas.data()+base+id*16,patch.data(),16);
        int k=(j*grid+i)*2;
        atlas[k]=id&255;atlas[k+1]=id>>8;
    }
    for(int y=0;y<width;y++)for(int x=0;x<width;x++){
        int k=((y/4)*grid+x/4)*2;
        int id=atlas[k]+256*atlas[k+1];
        int col=(id&255)*8+(y&3)*2+(x&3)/2,row=grid+(id>>8);
        if(atlas[(row*grid+col)*2+x%2]!=road[y*width+x])
            throw std::runtime_error("Street map mismatch");
    }
    auto f=gzopen((dir+"streets.gz").c_str(),"wb6");
    if(!f || gzwrite(f,atlas.data(),atlas.size())!=int(atlas.size()) || gzclose(f)!=Z_OK)
        throw std::runtime_error("Road data write failed");
    printf("%zu exact road cells in %zu distinct patches, %zu bytes\n",road.size(),table.size(),atlas.size());
}
