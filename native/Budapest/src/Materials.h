#pragma once
#import <ImageIO/ImageIO.h>
#import <Metal/Metal.h>
#include <stdexcept>
#include <vector>
#include "Geometry.h"

namespace scene {
// Array layers carry paired albedo and tangent-space normals. Centre the
// albedo around the measured mean to retain the local paint and stone colours.
inline id<MTLTexture> surfaceLibrary(id<MTLDevice> device){
    constexpr int size=1024,count=12;
    auto layout=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm width:size height:size mipmapped:YES];
    layout.textureType=MTLTextureType2DArray;layout.arrayLength=count*2;
    layout.usage=MTLTextureUsageShaderRead;layout.storageMode=MTLStorageModeShared;
    id<MTLTexture> tex=[device newTextureWithDescriptor:layout];
    if(!tex)throw std::runtime_error("Material library allocation failed");
    std::vector<unsigned char> tile(size*size*4);
    for(int i=0;i<count*2;i++){@autoreleasepool{
        auto url=[[NSBundle mainBundle] URLForResource:[NSString stringWithFormat:@"%02d%c",i/2,i%2?'n':'a']
                                       withExtension:@"jpg" subdirectory:@"Materials"];
        CGImageSourceRef source=url?CGImageSourceCreateWithURL((__bridge CFURLRef)url,nullptr):nullptr;
        if(!source)throw std::runtime_error("Missing material layer");
        auto img=CGImageSourceCreateImageAtIndex(source,0,nullptr);CFRelease(source);
        if(!img)throw std::runtime_error("Invalid material layer");
        auto space=CGColorSpaceCreateDeviceRGB();
        auto ctx=CGBitmapContextCreate(tile.data(),size,size,8,size*4,space,kCGImageAlphaNoneSkipLast);
        CGColorSpaceRelease(space);
        if(!ctx){CGImageRelease(img);throw std::runtime_error("Material decoding failed");}
        CGContextDrawImage(ctx,CGRectMake(0,0,size,size),img);
        CGContextRelease(ctx);CGImageRelease(img);
        if(i%2==0){
            float gain[3]={};
            for(int c=0;c<3;c++){
                uint32_t total=0;
                for(size_t j=c;j<tile.size();j+=4)total+=tile[j];
                gain[c]=127.5f*size*size/std::max(1u,total);
            }
            for(size_t j=0;j<tile.size();j+=4)for(int c=0;c<3;c++)
                tile[j+c]=uint8_t(std::min(255.f,.5f+tile[j+c]*gain[c]));
        }
        [tex replaceRegion:MTLRegionMake2D(0,0,size,size) mipmapLevel:0 slice:i withBytes:tile.data() bytesPerRow:size*4 bytesPerImage:0];
    }}
    return tex;
}

// Use the free high byte in the static opaque pass. Live actors, signage,
// glass and narrow ornament pieces keep their individual paint colours.
inline unsigned surfaceClass(const Vertex* v){
    float g=v->glow;
    if(g< -15.f || (v->color>>24)==32)return 0;
    unsigned rgb=v->color;
    int r=(rgb>>16)&255,b=rgb&255,y=(rgb>>8)&255;
    float vertical=fabsf(v->n.y);
    if(g<-.5f && g>-3.5f)return r>y+48?3:1;
    if(g< -7.5f && g> -10.5f)return g< -9.5f?0:g< -8.5f?12:2;
    if(g< -3.5f&&g> -5.5f){
        if(vertical>.32f && v->p.y>14.f && g>-4.5f)return r>y+24?4:5;
        return g< -4.5f?10:2;
    }
    if(g< -10.5f)return g> -11.5f?6:g> -12.5f?7:0;
    if(g< -5.5f)return 11;
    // Doors are wood. Lit panes and blinds stay plain, whatever their colour.
    if(rgb==0x96714e||rgb==0x9f6946)return 9;
    if(rgb==0xf9dfa3||rgb==0xd9c5a2||rgb==0xf4cc93||rgb==0xa89679||rgb==0xffcf85||rgb==0xf3ba83)return 0;
    if(g>.51f || r<54 || y<44)return 0;
    V a=v[1].p-v->p,b1=v[2].p-v->p,c=cross(a,b1);
    if(dot(c,c)<.095f)return 0;
    if(vertical>.974f && v->p.y>4.45f && v->p.y<9.27f){
        if(y>r+9)return 8;
        return r<122&&abs(r-b)<25?6:(r>130?7:0);
    }
    if(vertical>.2f && vertical<.971f && v->p.y>17 && r>y+38 && r>b+40)return 4;
    if(y>b+10 && r>y+36 && r<193 && v->p.y>9 && vertical<.24f)return 3;
    if((rgb==0x533635||rgb==0x594742||rgb==0x895333||rgb==0x755344||rgb==0x975934))return 9;
    if(r>=146 && r>=y && r<b+105 && y>=b && g<.34f && vertical<.91f)
        return y<152?12:2;
    return 0;
}
}
