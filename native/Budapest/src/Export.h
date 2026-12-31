#pragma once
#import "Renderer.h"
#import <AppKit/AppKit.h>
#import <ImageIO/ImageIO.h>
#import <CoreText/CoreText.h>
#include <string>
#include <sstream>
#import <AVFoundation/AVFoundation.h>
#include "Map.h"
#include "Moreviews.h"
namespace scene {
inline NSURL* scoreURL(){return [NSBundle.mainBundle URLForResource:@"Crossing" withExtension:@"m4a"];}
inline NSString* shaderPath(){return [[NSBundle mainBundle] pathForResource:@"Danube" ofType:@"metal"];}
inline std::vector<uint32_t> readFrame(Renderer& r,Flight s,id<MTLTexture> target){
    const int width=int(target.width),height=int(target.height);
    s.matte=true;auto cmd=r.render(s,target);
    [cmd waitUntilCompleted];
    require(cmd.status==MTLCommandBufferStatusCompleted,cmd.error.localizedDescription);
    std::vector<uint32_t> image(size_t(width)*height);
    [target getBytes:image.data() bytesPerRow:width*4 fromRegion:MTLRegionMake2D(0,0,width,height) mipmapLevel:0];
    return image;
}
inline void picture(const std::vector<uint32_t>& image,NSURL* url,int width,int height){
    auto data=CGDataProviderCreateWithData(nullptr,image.data(),image.size()*4,nullptr);
    auto colors=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    auto img=CGImageCreate(width,height,8,32,width*4,colors,
        CGBitmapInfo(kCGBitmapByteOrder32Little)|CGBitmapInfo(kCGImageAlphaNoneSkipFirst),data,nullptr,false,kCGRenderingIntentDefault);
    auto dst=CGImageDestinationCreateWithURL((__bridge CFURLRef)url,CFSTR("public.png"),1,nullptr);
    NSDictionary* meta=@{(__bridge NSString*)kCGImagePropertyPNGDictionary:@{
        (__bridge NSString*)kCGImagePropertyPNGDescription:@"Budapest • Map © OpenStreetMap contributors, ODbL • openstreetmap.org/copyright • Terrain by Mapzen, EU-DEM"}};
    if(dst)CGImageDestinationAddImage(dst,img,(__bridge CFDictionaryRef)meta);
    bool ok=dst&&CGImageDestinationFinalize(dst);
    if(dst)CFRelease(dst);
    CGImageRelease(img);CGColorSpaceRelease(colors);CGDataProviderRelease(data);
    require(ok,@"Could not write PNG image");
}
#include "../../Pulse.h"
#include "../../Opening.h"
inline void endCredit(std::vector<uint32_t>& pixels,int w,int h,float fade){
    auto color=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    auto ctx=CGBitmapContextCreate(pixels.data(),w,h,8,w*4,color,CGBitmapInfo(kCGBitmapByteOrder32Little)|CGBitmapInfo(kCGImageAlphaNoneSkipFirst));
    CGColorSpaceRelease(color);
    if(!ctx)return;
    const double k=w/1920.;
    CTFontRef font=CTFontCreateWithName(CFSTR("Helvetica Neue"),20*k,nullptr);
    NSDictionary* attr=@{(__bridge NSString*)kCTFontAttributeName:(__bridge id)font,
                          (__bridge NSString*)kCTForegroundColorFromContextAttributeName:@YES};
    NSAttributedString* line=[[NSAttributedString alloc] initWithString:@"Map © OpenStreetMap contributors    ·    openstreetmap.org/copyright    ·    Terrain by Mapzen, EU-DEM" attributes:attr];
    auto text=CTLineCreateWithAttributedString((__bridge CFAttributedStringRef)line);
    CGContextSetRGBFillColor(ctx,1,1,1,.87*fade);
    CGContextSetShadow(ctx,CGSizeMake(0,-k),2.7*k);
    CGContextSetTextPosition(ctx,53*k,39*k);
    CTLineDraw(text,ctx);
    CFRelease(text);CFRelease(font);CGContextRelease(ctx);
}
#include "Survey.h"
inline int batch(int argc,const char* argv[]) {
    std::string arg=argv[1];
    if(arg=="--survey"){
        if(argc!=4)return 2;
        Renderer r(MTLCreateSystemDefaultDevice(),shaderPath());
        return survey(r,argv[2],argv[3]);
    }
    if(arg=="--maps")return argc>=3?mapview::exportMaps(@(argv[2])):2;
    if(arg=="--sound"){
        NSError* error=nil;
        NSURL* url=scoreURL();
        require(url!=nil,@"Crossing.m4a is missing");
        AVAudioFile* file=[[AVAudioFile alloc] initForReading:url commonFormat:AVAudioPCMFormatInt16 interleaved:YES error:&error];
        require(file!=nil,error.localizedDescription);
        AVAudioFormat* format=file.processingFormat;
        require(format.sampleRate==48000 && format.channelCount==2,@"Expected 48 kHz stereo");
        AVAudioPCMBuffer* pcm=[[AVAudioPCMBuffer alloc] initWithPCMFormat:format frameCapacity:filmLength*48000];
        BOOL ok=[file readIntoBuffer:pcm error:&error];
        require(ok,error.localizedDescription);
        return fwrite(pcm.int16ChannelData[0],4,pcm.frameLength,stdout)==pcm.frameLength?0:1;
    }
    if(arg!="--still"&&arg!="--tour"&&arg!="--bench"&&arg!="--film"&&arg!="--frames"&&arg!="--details"){
        fprintf(stderr,"Options: --survey CAMERAS DIRECTORY | --still FILE.png VIEW HOUR SECONDS [RAIN] | --tour DIRECTORY [HOUR] | --frames DIRECTORY | --details DIRECTORY | --maps DIRECTORY | --bench | --film [3840] | --sound\n");
        return 2;
    }
    if(((arg=="--tour"||arg=="--frames"||arg=="--details")&&argc<3)||(arg=="--still"&&argc<6))return 2;
    Renderer r(MTLCreateSystemDefaultDevice(),shaderPath());
    int width=(arg=="--still"||(arg=="--film"&&argc>2&&atoi(argv[2])==3840))?3840:1920;
    if(arg=="--tour"||arg=="--frames")width=1280;
    if(arg=="--film")width=argc>2?atoi(argv[2]):3840; if(arg=="--frames")width=960; if(arg=="--details")width=2560;
    int height=width*9/16;
    auto tex=r.tex(width,height,Renderer::finalColor,true);
    if(arg=="--still"){
        Flight s;s.select(atoi(argv[3])-1);s.hour=wrap(atof(argv[4]),24);s.time=atof(argv[5]);
        s.rain=argc>6?sat(atof(argv[6])):0;s.phase=3;
        picture(readFrame(r,s,tex),[NSURL fileURLWithPath:@(argv[2])],width,height);
        return 0;
    }
    if(arg=="--bench"){
        using clock=std::chrono::steady_clock;
        constexpr int count=360;
        Flight s;s.setHour(16.8f);
        readFrame(r,s,tex);
        auto t=clock::now();
        int valid=0;
        std::vector<double> elapsed;
        for(int i=0;i<count;i++){@autoreleasepool{
            s.current=i%nViews;s.phase=3;s.time=i/60.f;
            auto cmd=r.render(s,tex);[cmd waitUntilCompleted];
            if(cmd.status==MTLCommandBufferStatusCompleted)++valid;
            elapsed.push_back((cmd.GPUEndTime-cmd.GPUStartTime)*1000);
        }}
        double wall=std::chrono::duration<double>(clock::now()-t).count();
        std::sort(elapsed.begin(),elapsed.end());
        fprintf(stderr,"%d/%d 1920x1080 4x MSAA frames, %d views in %.2fs, %.1f fps offscreen (serial CPU + GPU); median GPU %.2fms, p95 %.2fms\n",
           valid,count,nViews,wall,count/wall,elapsed[count/2],elapsed[count*95/100]);
        return valid==count?0:1;
    }
    int total=arg=="--details"?studyCount:arg=="--film"?totalFrames:(arg=="--frames"?clips*5:nViews);
    for(int k=0;k<total;k++){@autoreleasepool {
        Flight s;
        if(arg=="--details")s=study(k);
        else if(arg=="--film")s=filmFrame(k+.35f);
        else if(arg=="--frames")s=filmFrame(example(k)+.5f);
        else {s.select(k);s.phase=3;s.time=2;if(argc>3)s.setHour(atof(argv[3]));}
        std::vector<uint32_t> data;
        if(arg=="--film"){
            const int beat=cues[cut(k)].beat;
            int N=(beat==16||beat==60)?8:(beat==24||beat==6||beat==8||beat==44)?6:4;
            if(width<1600)N=1;
            // Stratified shutter, always inside this shot.
            float angle=(beat==16||beat==60)?.40f:.46f;
            for(int j=0;j<N;j++){
                auto s=filmFrame(k+.5f+angle*((j+.5f)/N-.5f));
                auto temp=readFrame(r,s,tex);
                if(!j){data=std::move(temp);continue;}
                unsigned int w1=unsigned(.5f+256.f/(j+1)),w0=256-w1;
                auto v=(uint8_t*)data.data(),z=(uint8_t*)temp.data();
                for(size_t i=0;i<data.size()*4;i++)v[i]=(w0*v[i]+w1*z[i]+128)>>8;
            }
        }else data=readFrame(r,s,tex);
        if(arg=="--film"||arg=="--frames"){
            int n=arg=="--film"?k:example(k);

            heading(data,width,height,n+.5f);
            if(n>=boundary(21)&&n<totalFrames-18)endCredit(data,width,height,geo::blend((n-boundary(21))/8.f)*geo::blend((totalFrames-18-n)/9.f));
        }
        if(arg=="--film"){
            if(fwrite(data.data(),4,data.size(),stdout)!=data.size())return 1;
            if(!(k%48))fprintf(stderr,"Frame %d of %d\n",k,total);
        }else{
            NSString* path=[@(argv[2]) stringByAppendingPathComponent:[NSString stringWithFormat:@"%02d.png",k+1]];
            picture(data,[NSURL fileURLWithPath:path],width,height);
        }
    }}
    fprintf(stderr,"%d/%d frames rendered.\n",total,total);return 0;
}
}
