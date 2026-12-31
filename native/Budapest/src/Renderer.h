#pragma once
#import <Metal/Metal.h>
#import <Foundation/Foundation.h>
#include <simd/simd.h>
#include <chrono>
#include <future>
#include <bit>
#include <cstring>
#include <stdexcept>
#include <cstdio>
#include "Scene.h"
#include "Lamps.h"
#include "Sun.h"
#include "CanopyAtlas.h"
#include "Materials.h"
#include "SkyData.h"

namespace scene {
using F4=simd_float4;
struct Frame {F4 eye,right,up,look,world,weather,light,shadowR,shadowU,shadowF,focus,wake[boatCount],lens,cars[8];};
inline F4 f4(V v,float w=0){return {v.x,v.y,v.z,w};}
inline Frame uniforms(const Flight& fl,int width,int height){
    Frame u{};
    Camera cam=fl.camera();
    float proj=1/tanf(cam.fov*PI/360),h=fl.hour;
    u.eye=f4(cam.eye,fl.matte?1.f:0.f);
    float roll=fl.bank*PI/180,co=cosf(roll),si=sinf(roll);
    u.right=f4(cam.right()*co+cam.up()*si,proj*height/width);
    u.up=f4(cam.up()*co-cam.right()*si,proj);
    u.lens={length(cam.aim-cam.eye),fl.iris,0,0};u.look=f4(cam.forward());
    auto beams=riverwalk::headlamps(); // liveCity has just filled it
    std::sort(beams.begin(),beams.end(),[&](auto& a,auto& b){return length(a.p-cam.eye)<length(b.p-cam.eye);});
    for(size_t i=0;i<8;i++)u.cars[i]=i<beams.size()?f4(beams[i].p,beams[i].yaw):F4{0,-9999,0,0};
    Daylight sky(h);
    u.world={fl.time,h,sky.day,sky.twilight};u.weather={fl.rain,float(width),float(height),sky.key};
    u.light=f4(sky.sun,sky.lights);
    V right=norm(cross({0,1,0},sky.shadow)),up=cross(sky.shadow,right);
    u.shadowR=f4(right/3870.f);u.shadowU=f4(up/2940.f);u.shadowF=f4(sky.shadow/16600.f);
    // Centre a higher resolution light frustum on the camera subject, then
    // snap it to texels to avoid a moving shadow grid as the camera glides.
    float range=length(cam.aim-cam.eye);
    V focus=cam.eye+cam.forward()*std::clamp(range,14.f,480.f);
    float extent=std::clamp(26.f+.63f*range,36.f,320.f);
    extent=extent<45?36:extent<74?58:extent<114?94:extent<179?148:extent<265?222:312;
    auto snapped=[&](V dir){return roundf(dot(focus,dir)*1024.f/extent)*extent/1024.f;};
    u.focus={snapped(right),snapped(up),extent,0};
    for(int i=0;i<boatCount;++i){
        Vessel b=vessel(i,fl.time);
        u.wake[i]={b.pos.x,b.pos.z,b.yaw,b.kind?13.f:38.f};
    }
    return u;
}
inline void require(bool ok,NSString* why) {
    if(!ok)throw std::runtime_error([why UTF8String]?:"Cannot initialize Metal");
}
struct Slice {NSUInteger start,count;V center;float radius;};
struct Cell : Slice {size_t firstPart, endPart;};
struct Renderer {
    id<MTLDevice> device;
    id<MTLCommandQueue> queue;
    id<MTLLibrary> library;
    id<MTLRenderPipelineState> mainPS,leafPS,shadowPS,leafShadowPS,riverPS,blurPS,finishPS;
    id<MTLDepthStencilState> depthState,shadowState,fillState;
    id<MTLTexture> roads,lampMap,leaves,materials,skies,mirrorMS,shadow,nearShadow,depth,mirrorDepth,radiance,mirror,glow,msaa;
    id<MTLBuffer> city,cityIndices;
    id<MTLBuffer> moving[3]={};
    dispatch_semaphore_t freeFrames=dispatch_semaphore_create(3);
    std::vector<Cell> slices[2];
    std::vector<Slice> parts;
    float cachedSun=-999;
    Mesh actors;
    unsigned frameID=0;
    int w=0,h=0;
    int samples=1;
    static constexpr auto hdr=MTLPixelFormatRGBA16Float;
    static constexpr auto depthPixel=MTLPixelFormatDepth32Float;
    static constexpr auto finalColor=MTLPixelFormatBGRA8Unorm;
    id<MTLRenderPipelineState> pipeline(NSString* vs,NSString* fs,MTLPixelFormat pixel,bool depthOn){
        MTLRenderPipelineDescriptor* desc=[MTLRenderPipelineDescriptor new];
        desc.vertexFunction=[library newFunctionWithName:vs];
        if(fs)desc.fragmentFunction=[library newFunctionWithName:fs];
        desc.colorAttachments[0].pixelFormat=pixel;
        if(depthOn)desc.depthAttachmentPixelFormat=depthPixel;
        if(depthOn&&pixel==hdr)desc.rasterSampleCount=samples;
        NSError* e=nil;
        auto result=[device newRenderPipelineStateWithDescriptor:desc error:&e];
        require(result!=nil,e.localizedDescription);
        return result;
    }
    id<MTLTexture> tex(int x,int y,MTLPixelFormat format,bool readback=false,int ms=1){
        auto d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:format width:x height:y mipmapped:NO];
        d.storageMode=readback?MTLStorageModeShared:MTLStorageModePrivate;
        d.usage=MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget;
        if(ms>1){d.textureType=MTLTextureType2DMultisample;d.sampleCount=ms;d.usage=MTLTextureUsageRenderTarget;
            d.storageMode=MTLStorageModeMemoryless;}
        auto t=[device newTextureWithDescriptor:d];require(t!=nil,@"Metal texture allocation failed");return t;
    }
    id<MTLDepthStencilState> zState(MTLCompareFunction cmp,bool write){
        auto z=[MTLDepthStencilDescriptor new];z.depthCompareFunction=cmp;z.depthWriteEnabled=write;
        return [device newDepthStencilStateWithDescriptor:z];
    }
    Renderer(id<MTLDevice> gpu,NSString* shader,int aa=4):device(gpu){
        require(device!=nil,@"Metal requires access to the Mac GPU");
        samples=[device supportsTextureSampleCount:aa]?aa:1;
        queue=[device newCommandQueue];
        // Texture decoding and city generation are independent. Join before
        // rendering, including on early exits via the future's destructor.
        auto textures=std::async(std::launch::async|std::launch::deferred,[this]{
            @autoreleasepool { prepareTextures(); }
        });
        NSError* error=nil;
        NSString* code=[NSString stringWithContentsOfFile:shader encoding:NSUTF8StringEncoding error:&error];
        require(code!=nil,error.localizedDescription);
        auto path=[[NSBundle mainBundle] pathForResource:@"Facades" ofType:@"metal"];
        auto facade=[NSString stringWithContentsOfFile:path encoding:NSUTF8StringEncoding error:&error];
        require(facade!=nil,@"Missing Facades.metal");
        code=[code stringByReplacingOccurrencesOfString:@"// MAP_FACADES" withString:facade];
        library=[device newLibraryWithSource:code options:nil error:&error];
        require(library!=nil,error.localizedDescription);
        mainPS=pipeline(@"worldVS",@"worldFS",hdr,true);
        shadowPS=pipeline(@"shadowVS",nil,MTLPixelFormatInvalid,true);
        leafPS=pipeline(@"leafVS",@"leafFS",hdr,true);
        leafShadowPS=pipeline(@"leafShadowVS",@"leafShadowFS",MTLPixelFormatInvalid,true);
        riverPS=pipeline(@"screenVS",@"riverFS",hdr,true);
        blurPS=pipeline(@"screenVS",@"blurFS",hdr,false);
        finishPS=pipeline(@"screenVS",@"finishFS",finalColor,false);
        depthState=zState(MTLCompareFunctionGreater,true);
        fillState=zState(MTLCompareFunctionGreaterEqual,false);
        shadowState=zState(MTLCompareFunctionLess,true);
        Mesh m;
        buildCity(m);
        auto rd=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatR8Uint width:8192 height:8192 mipmapped:NO];
        rd.usage=MTLTextureUsageShaderRead;rd.storageMode=MTLStorageModeShared;
        roads=[device newTextureWithDescriptor:rd];
        require(roads!=nil,@"Unable to allocate street plan");
        [roads replaceRegion:MTLRegionMake2D(0,0,8192,8192) mipmapLevel:0 withBytes:geo::data().streets.data() bytesPerRow:8192];
        rd=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRG8Unorm width:lampSide height:lampSide mipmapped:NO];
        rd.usage=MTLTextureUsageShaderRead;rd.storageMode=MTLStorageModeShared;
        lampMap=[device newTextureWithDescriptor:rd];
        require(lampMap!=nil,@"Unable to allocate lamp light map");
        const auto lamps=lampHeads(m);
        [lampMap replaceRegion:MTLRegionMake2D(0,0,lampSide,lampSide) mipmapLevel:0 withBytes:lampLight(lamps).data() bytesPerRow:lampSide*2];
        fprintf(stderr,"%zu lamp heads\n",lamps.size());
        // Keep foliage in its own pass. Binning short triangles by neighbourhood
        // avoids resubmitting the entire city for a narrow view of the river.
        constexpr unsigned side=80, cells=side*side;
        std::vector<NSUInteger> cursor(2*cells);
        auto bin=[](const Vertex& v){
            auto index=[](float a){return unsigned(std::clamp(int(a/128.f+40),0,79));};
            return index(v.p.x)+index(v.p.z)*side+(v.glow<-19.5f?cells:0);
        };
        for(size_t i=0;i<m.v.size();i+=3)cursor[bin(m.v[i])]+=3;
        NSUInteger total=0;
        for(auto& i:cursor){auto count=i;i=total;total+=count;}
        city=[device newBufferWithLength:total*sizeof(Vertex) options:MTLResourceStorageModeShared];
        require(city!=nil,@"City buffer creation failed");
        Vertex* sorted=(Vertex*)city.contents;
        for(size_t i=0;i<m.v.size();i+=3){
            auto& j=cursor[bin(m.v[i])];
            memcpy(sorted+j,&m.v[i],3*sizeof(Vertex));
            if(m.v[i].glow>=-19.5f){
                uint32_t code=surfaceClass(sorted+j)<<24;
                for(int k=0;k<3;k++)sorted[j+k].color=(sorted[j+k].color&0xffffff)|code;
            }
            j+=3;
        }
        std::vector<Vertex>().swap(m.v);
        require(total<=UINT32_MAX,@"City index overflow");
        cityIndices=[device newBufferWithLength:total*sizeof(uint32_t) options:MTLResourceStorageModeShared];
        require(cityIndices!=nil,@"Cannot allocate city indices");
        auto* index=static_cast<uint32_t*>(cityIndices.contents);
        // Reuse exact vertices as we compute bounds. Hashing only the position
        // finds candidates cheaply. Compare all 32 bytes to keep seams, colours
        // and normals intact. Collisions just cost an extra vertex.
        std::array<uint32_t,4096> recent{};
        uint32_t unique=0;
        auto intern=[&](const Vertex& v){
            auto bits=[](float x){return std::bit_cast<uint32_t>(x);};
            uint32_t hash=bits(v.p.x)*73856093u ^ bits(v.p.y)*19349663u ^ bits(v.p.z)*83492791u;
            auto& slot=recent[hash>>20];
            if(slot&&std::memcmp(&v,&sorted[slot-1],sizeof(v))==0)return slot-1;
            // The compacted range never overtakes the unread source.
            sorted[unique]=v;
            slot=unique+1;
            return unique++;
        };
        // Keep the original cells and triangle order. Test smaller contiguous
        // spans only in dense cells that intersect the current pass.
        constexpr NSUInteger span=3*384;
        NSUInteger first=0;
        for(unsigned k=0;k<2*cells;++k){
            const auto end=cursor[k];
            if(first==end)continue;
            const size_t firstPart=parts.size();
            V a=sorted[first].p,b=a;
            auto include=[](V& low,V& high,V p){
                low={std::min(p.x,low.x),std::min(p.y,low.y),std::min(p.z,low.z)};
                high={std::max(p.x,high.x),std::max(p.y,high.y),std::max(p.z,high.z)};
            };
            for(NSUInteger i=first;i<end;i+=span){
                const auto stop=std::min(i+span,end);
                V lo=sorted[i].p,hi=lo;
                float pad=.30f; // maximum wind displacement including rain
                for(NSUInteger j=i;j<stop;++j){
                    const auto& v=sorted[j];
                    if(!std::isfinite(dot(v.p,v.p)+dot(v.n,v.n)))throw std::runtime_error("Invalid geometry");
                    if(v.glow==26.5f||v.glow==27.f)pad=4.f; // rotating clock hands
                    include(lo,hi,v.p);
                    index[j]=intern(v);
                }
                include(a,b,lo);
                include(a,b,hi);
                if(end-first>span)parts.push_back({i,stop-i,(lo+hi)*.5f,length(hi-lo)*.5f+pad});
            }
            slices[k/cells].push_back({{first,end-first,(a+b)*.5f,length(b-a)*.5f+.30f},firstPart,parts.size()});
            first=end;
        }
        // Release the unused tail of the staging buffer before the first frame.
        // Leave the indexed data in place if a second allocation is unavailable.
        if(unique<total){
            auto compact=[device newBufferWithBytes:sorted length:unique*sizeof(Vertex) options:MTLResourceStorageModeShared];
            if(compact)city=compact;
        }
        fprintf(stderr,"%u vertices for %zu indexed corners\n",unique,total);
        fprintf(stderr,"%s, %zu static triangles, %zu solid and %zu foliage cells\n",device.name.UTF8String,total/3,slices[0].size(),slices[1].size());
        shadow=tex(4096,4096,depthPixel);
        nearShadow=tex(2048,2048,depthPixel);
        textures.get();
    }
    void prepareTextures(){
        auto ld=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm width:canopyTile height:canopyTile mipmapped:YES];
        ld.textureType=MTLTextureType2DArray;ld.arrayLength=8;ld.usage=MTLTextureUsageShaderRead;ld.storageMode=MTLStorageModeShared;
        leaves=[device newTextureWithDescriptor:ld];
        require(leaves!=nil,@"Unable to allocate leaf textures");
        materials=surfaceLibrary(device);
        // Two upper hemispheres. Keep scene-linear values above white up to
        // the final display transform. Direct solar radiance is analytic.
        auto sd=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:hdr width:4096 height:1024 mipmapped:YES];
        sd.textureType=MTLTextureType2DArray;sd.arrayLength=2;
        sd.storageMode=MTLStorageModeShared;sd.usage=MTLTextureUsageShaderRead;
        skies=[device newTextureWithDescriptor:sd];require(skies!=nil,@"Could not allocate sky texture array");
        for(int k=0;k<2;k++){
            NSString* name=k?@"industrial_sunset_puresky":@"cloud_layers";
            auto path=[[NSBundle mainBundle] pathForResource:name ofType:@"hdr"];
            require(path!=nil,@"Missing HDR sky");
            auto rgb=readSky(path.fileSystemRepresentation);
            std::vector<__fp16> level(rgb.size());
            for(size_t j=0;j<rgb.size();++j)level[j]=std::min(rgb[j],64000.f);
            [skies replaceRegion:MTLRegionMake2D(0,0,4096,1024) mipmapLevel:0 slice:k withBytes:level.data() bytesPerRow:4096*8 bytesPerImage:0];
        }
        auto pixels=canopyPixels();
        for(unsigned i=0;i<8;i++){
            auto start=pixels.data()+4*canopyTile*((i/4)*canopyTile*4+i%4);
            [leaves replaceRegion:MTLRegionMake2D(0,0,canopyTile,canopyTile) mipmapLevel:0 slice:i withBytes:start bytesPerRow:16*canopyTile bytesPerImage:0];
        }
        auto cmd=[queue commandBuffer];
        auto blit=[cmd blitCommandEncoder];[blit generateMipmapsForTexture:leaves];[blit generateMipmapsForTexture:materials];[blit generateMipmapsForTexture:skies];[blit endEncoding];
        [cmd commit];[cmd waitUntilCompleted];
        require(cmd.status==MTLCommandBufferStatusCompleted,cmd.error.localizedDescription);
    }
    void drawStatic(id<MTLRenderCommandEncoder> e,NSUInteger start,NSUInteger count){
        [e drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:count indexType:MTLIndexTypeUInt32
            indexBuffer:cityIndices indexBufferOffset:start*sizeof(uint32_t)];
    }
    template<class Predicate>void drawCells(id<MTLRenderCommandEncoder> e,int group,Predicate keep){
        NSUInteger start=0,n=0;
        auto flush=[&](){
            if(n)drawStatic(e,start,n);
            n=0;
        };
        auto append=[&](const Slice& s){
            if(n&&start+n!=s.start)flush();
            if(!n)start=s.start;
            n+=s.count;
        };
        for(const auto& cell:slices[group]){
            if(!keep(cell))continue;
            if(cell.firstPart==cell.endPart)append(cell);
            else for(size_t i=cell.firstPart;i<cell.endPart;++i)
                if(keep(parts[i]))append(parts[i]);
        }
        flush();
    }
    void drawAll(id<MTLRenderCommandEncoder> e,int group){
        if(slices[group].empty())return;
        const auto start=slices[group].front().start;
        const auto& last=slices[group].back();
        drawStatic(e,start,last.start+last.count-start);
    }
    void shadows(id<MTLCommandBuffer> cmd,Frame f,id<MTLBuffer> live,bool close){
        auto pass=[MTLRenderPassDescriptor renderPassDescriptor];
        pass.depthAttachment.texture=close?nearShadow:shadow;
        pass.depthAttachment.loadAction=MTLLoadActionClear;
        pass.depthAttachment.clearDepth=1;pass.depthAttachment.storeAction=MTLStoreActionStore;
        auto e=[cmd renderCommandEncoderWithDescriptor:pass];
        f.focus.w=close?1:0;
        [e setDepthStencilState:shadowState];
        [e setVertexBuffer:city offset:0 atIndex:0];[e setVertexBytes:&f length:sizeof(f) atIndex:1];
        auto inside=[&](const Slice& s){
            if(!close)return true;
            V p=s.center;
            auto proj=[&](F4 a){return dot(p,V{a.x,a.y,a.z});};
            return fabsf(proj(f.shadowR)*3870-f.focus.x)<f.focus.z+s.radius &&
                   fabsf(proj(f.shadowU)*2940-f.focus.y)<f.focus.z+s.radius;
        };
        [e setRenderPipelineState:shadowPS];
        if(close)drawCells(e,0,inside);
        else drawAll(e,0);
        if(close){
            [e setVertexBuffer:live offset:0 atIndex:0];
            [e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:actors.v.size()];
            [e setVertexBuffer:city offset:0 atIndex:0];
        }
        [e setRenderPipelineState:leafShadowPS];
        [e setFragmentTexture:leaves atIndex:3];
        if(close)drawCells(e,1,inside);
        else drawAll(e,1);
        [e endEncoding];
    }
    void resize(int width,int height){
        if(width==w&&height==h)return;
        w=width;h=height;
        depth=tex(w,h,depthPixel,false,samples);radiance=tex(w,h,hdr);
        if(samples>1){msaa=tex(w,h,hdr,false,samples);mirrorMS=tex(w/2,h/2,hdr,false,samples);}
        mirrorDepth=tex(w/2,h/2,depthPixel,false,samples);mirror=tex(w/2,h/2,hdr);
        glow=tex(w/4,h/4,hdr);
    }
    id<MTLRenderCommandEncoder> begin(id<MTLCommandBuffer> cmd,id<MTLTexture> out,id<MTLTexture> z=nil){
        auto pass=[MTLRenderPassDescriptor renderPassDescriptor];
        auto c=pass.colorAttachments[0];c.texture=out;c.loadAction=MTLLoadActionClear;
        c.clearColor=MTLClearColorMake(0,0,0,0);c.storeAction=MTLStoreActionStore;
        if(z){
            if(samples>1){
                c.texture=out==mirror?mirrorMS:msaa;
                c.resolveTexture=out;c.storeAction=MTLStoreActionMultisampleResolve;
            }
            pass.depthAttachment.texture=z;pass.depthAttachment.clearDepth=0;
            pass.depthAttachment.loadAction=MTLLoadActionClear;
            pass.depthAttachment.storeAction=MTLStoreActionDontCare;
        }
        return [cmd renderCommandEncoderWithDescriptor:pass];
    }
    void drawWorld(id<MTLCommandBuffer> cmd,Frame u,id<MTLBuffer> live,bool reflect){
        if(reflect){u.look.w=1;u.eye.y*=-1;u.up.y*=-1;u.right.y*=-1;u.look.y*=-1;}
        auto e=begin(cmd,reflect?mirror:radiance,reflect?mirrorDepth:depth);
        [e setRenderPipelineState:mainPS];[e setDepthStencilState:depthState];
        [e setVertexBytes:&u length:sizeof(u) atIndex:1];[e setFragmentBytes:&u length:sizeof(u) atIndex:1];
        [e setFragmentTexture:shadow atIndex:1];[e setFragmentTexture:roads atIndex:2];[e setVertexBuffer:city offset:0 atIndex:0];
        const V eye{u.eye.x,u.eye.y,u.eye.z};
        auto project=[](V p,F4 a){return p.x*a.x+p.y*a.y+p.z*a.z;};
        float rw=sqrtf(1+u.right.w*u.right.w),uw=sqrtf(1+u.up.w*u.up.w);
        [e setFragmentTexture:nearShadow atIndex:4];[e setFragmentTexture:materials atIndex:5];[e setFragmentTexture:skies atIndex:6];[e setFragmentTexture:lampMap atIndex:7];
        auto inside=[&](const Slice& s){
            V p=s.center-eye;float z=project(p,u.look);
            return z>=-s.radius && fabsf(project(p,u.right))*u.right.w<=z+s.radius*rw &&
                   fabsf(project(p,u.up))*u.up.w<=z+s.radius*uw;
        };
        uint32_t traffic=0;
        [e setFragmentBytes:&traffic length:sizeof(traffic) atIndex:2];
        drawCells(e,0,inside);
        traffic=1;
        [e setFragmentBytes:&traffic length:sizeof(traffic) atIndex:2];
        [e setVertexBuffer:live offset:0 atIndex:0];
        [e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:actors.v.size()];
        [e setVertexBuffer:city offset:0 atIndex:0];
        [e setRenderPipelineState:leafPS];[e setFragmentTexture:leaves atIndex:3];
        drawCells(e,1,inside);
        if(!reflect){
            [e setRenderPipelineState:riverPS];[e setDepthStencilState:fillState];
            [e setFragmentTexture:mirror atIndex:0];
            [e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        }
        [e endEncoding];
    }
    id<MTLCommandBuffer> render(Flight fl,id<MTLTexture> out,id<MTLDrawable> display=nil){
        dispatch_semaphore_wait(freeFrames,DISPATCH_TIME_FOREVER);
        int ring=frameID%3;
        fl.aspect=float(out.width)/float(out.height);
        const auto view=fl.camera();
        liveCity(actors,fl.time,&view,fl.aspect);
        if(!frameID)fprintf(stderr,"%zu visible dynamic triangles on initial frame\n",actors.v.size()/3);
        ++frameID;
        size_t bytes=actors.v.size()*sizeof(Vertex);
        if(!moving[ring]||moving[ring].length<bytes){
            moving[ring]=[device newBufferWithLength:bytes+65536 options:MTLResourceStorageModeShared|MTLResourceCPUCacheModeWriteCombined];
        }
        require(moving[ring]!=nil,@"Cannot allocate traffic buffer");
        memcpy(moving[ring].contents,actors.v.data(),bytes);
        resize((int)out.width,(int)out.height);

        Frame u=uniforms(fl,w,h);
        auto cmd=[queue commandBuffer];
        if(u.weather.w!=cachedSun){shadows(cmd,u,moving[ring],false);cachedSun=u.weather.w;}
        shadows(cmd,u,moving[ring],true);
        u.focus.w=float(samples);
        drawWorld(cmd,u,moving[ring],true);
        drawWorld(cmd,u,moving[ring],false);
        auto e=begin(cmd,glow);
        [e setRenderPipelineState:blurPS];[e setFragmentBytes:&u length:sizeof(u) atIndex:1];[e setFragmentTexture:radiance atIndex:0];
        [e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[e endEncoding];
        e=begin(cmd,out);
        [e setRenderPipelineState:finishPS];
        [e setFragmentBytes:&u length:sizeof(u) atIndex:1];
        [e setFragmentTexture:radiance atIndex:0];[e setFragmentTexture:glow atIndex:1];
        [e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[e endEncoding];
        if(display)[cmd presentDrawable:display];
        dispatch_semaphore_t sem=freeFrames;
        [cmd addCompletedHandler:^(id<MTLCommandBuffer> buffer){
            if(buffer.error)fprintf(stderr,"%s\n",buffer.error.localizedDescription.UTF8String);
            dispatch_semaphore_signal(sem);
        }];
        [cmd commit];return cmd;
    }
};
}
