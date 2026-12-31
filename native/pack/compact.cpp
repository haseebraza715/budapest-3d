// Losslessly index the export in independent blocks. Tile and actor offsets
// remain offsets into the original triangle stream, now stored as indices.
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <vector>
#include <zlib.h>

using Vertex = std::array<uint32_t,5>;
static_assert(sizeof(Vertex)==20);
constexpr unsigned block = 32766; // end every block on a triangle boundary

int main(int argc,char** argv){
    if(argc!=2)return 1;
    std::string dir=std::string(argv[1])+"/";
    auto in=gzopen((dir+"city.gz").c_str(),"rb");
    auto out=gzopen((dir+"compact.gz").c_str(),"wb6");
    if(!in||!out)throw std::runtime_error("Cannot open geometry");
    gzbuffer(in,1<<18);
    gzbuffer(out,1<<18);
    std::vector<Vertex> raw(block), verts(block);
    std::vector<int> slots(1u<<16);
    std::vector<uint8_t> bytes(2+22*block);
    unsigned total=0, unique=0;
    for(;;){
        int size=gzread(in,raw.data(),block*20);
        if(size<0 || size%20)throw std::runtime_error("Invalid city geometry");
        if(!size)break;
        unsigned n=size/20,used=0,prev=0;
        std::fill(slots.begin(),slots.end(),-1);
        for(unsigned i=0;i<n;++i){
            uint32_t h=2166136261u;
            for(auto word:raw[i])h=(h^word)*16777619u;
            h=(h^(h>>16)) & (slots.size()-1);
            while(slots[h]>=0 && verts[slots[h]]!=raw[i])
                h=(h+1)&(slots.size()-1);
            if(slots[h]<0){
                slots[h]=used;
                verts[used++]=raw[i];
            }
            // Modulo 65536, with separate low and high byte planes.
            unsigned index=slots[h],delta=index-prev;
            bytes[2+i]=uint8_t(delta);
            bytes[2+n+i]=uint8_t(delta>>8);
            prev=index;
        }
        bytes[0]=uint8_t(used);
        bytes[1]=uint8_t(used>>8);
        // Adjacent positions often share exponent and mantissa bits.
        for(unsigned i=used-1;i>0;--i)
            for(int k=0;k<3;++k)verts[i][k]^=verts[i-1][k];
        auto* src=reinterpret_cast<const uint8_t*>(verts.data());
        for(unsigned b=0;b<20;++b)
            for(unsigned i=0;i<used;++i)
                bytes[2+2*n+b*used+i]=src[20*i+b];
        unsigned len=2+2*n+20*used;
        if(gzwrite(out,bytes.data(),len)!=int(len))throw std::runtime_error("Geometry write failed");
        // Each WebGPU buffer must fit the default 256 MiB limit.
        constexpr unsigned limit=256u*1024*1024;
        if(unique+used>limit/20 || total+n>=limit/4)
            throw std::runtime_error("Indexed city exceeds WebGPU buffer limit");
        total+=n;
        unique+=used;
    }
    if(gzclose(in)!=Z_OK || gzclose(out)!=Z_OK)throw std::runtime_error("Geometry stream error");
    printf("%u indices, %u unique vertices, %u GPU bytes\n",total,unique,total*4+unique*20);
}
