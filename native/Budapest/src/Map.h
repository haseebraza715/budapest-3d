#pragma once
#import <AppKit/AppKit.h>
#include "Flight.h"
#include <cstring>
#include <stdexcept>

namespace scene::mapview {
inline NSColor* tint(unsigned rgb,CGFloat a=1){
    return [NSColor colorWithSRGBRed:(rgb>>16)/255. green:((rgb>>8)&255)/255. blue:(rgb&255)/255. alpha:a];
}
inline void caption(NSString* str, NSPoint p,CGFloat size,unsigned color,bool centered=false,CGFloat weight=NSFontWeightMedium){
    NSDictionary* attrs=@{NSFontAttributeName:[NSFont systemFontOfSize:size weight:weight],NSForegroundColorAttributeName:tint(color)};
    if(centered){
        NSSize dim=[str sizeWithAttributes:attrs];
        p.x-=dim.width*.5;p.y-=dim.height*.5;
    }
    [str drawAtPoint:p withAttributes:attrs];
}
inline void pill(NSRect b,CGFloat r,unsigned c,CGFloat alpha=1){
    [tint(c,alpha) setFill];
    [[NSBezierPath bezierPathWithRoundedRect:b xRadius:r yRadius:r] fill];
}
inline void segment(NSPoint p, NSPoint q, CGFloat w,unsigned c){
    auto line=[NSBezierPath bezierPath];
    [line moveToPoint:p];[line lineToPoint:q];line.lineWidth=w;[tint(c) setStroke];[line stroke];
}
struct Region {
    struct Point {int16_t x,z;};
    struct Path {uint32_t ref;std::vector<Point> pts;};
    std::array<std::vector<Path>,12> layers;
    Region(){
        NSString* file=[[NSBundle mainBundle] pathForResource:@"Region" ofType:@"bin"];
        NSData* bytes=file?[NSData dataWithContentsOfFile:file options:NSDataReadingMappedIfSafe error:nullptr]:nil;
        const auto* b=(const uint8_t*)bytes.bytes;
        size_t len=bytes.length,off=8;
        if(len<8||memcmp(b,"DUNAOSM3",8))throw std::runtime_error("Missing city map");
        auto take=[&](){
            if(len-off<4)throw std::runtime_error("Truncated map header");
            uint32_t v;memcpy(&v,b+off,4);off+=4;return v;
        };
        for(auto& layer:layers){
            uint32_t count=take();
            if(count>2000000)throw std::runtime_error("Invalid map layer");
            for(uint32_t i=0;i<count;i++){
                auto ref=take(),n=take();
                if(n<2||n>180000||len-off<n*sizeof(Point))throw std::runtime_error("Truncated map path");
                auto& path=layer.emplace_back();
                path.ref=ref;path.pts.resize(n);
                memcpy(path.pts.data(),b+off,n*sizeof(Point));off+=n*sizeof(Point);
            }
        }
        if(off!=len||layers[9].empty()||layers[8].empty())throw std::runtime_error("Incomplete Budapest map");
    }
};
inline NSBitmapImageRep* bitmap(int w,int h){
    return [[NSBitmapImageRep alloc] initWithBitmapDataPlanes:nil pixelsWide:w pixelsHigh:h
            bitsPerSample:8 samplesPerPixel:4 hasAlpha:YES isPlanar:NO colorSpaceName:NSCalibratedRGBColorSpace bytesPerRow:0 bitsPerPixel:0];
}
struct Layout {
    CGFloat w,h,panel,canvas,s,x0,z0,row;
    bool center;
    Layout(CGFloat width,CGFloat height,bool river):w(width),h(height),center(river){
        panel=std::clamp(w*.245,244.,330.);
        canvas=w-panel;row=(h-100.)/nViews;
        x0=center?420:6520;z0=center?490:1945;
        s=std::min((canvas-48)/(center?5150.:33200.),(h-102)/(center?5960.:31200.));
    }
    NSPoint project(CGFloat x,CGFloat z)const{return NSMakePoint(canvas*.5+(x-x0)*s,h*.5-5-(z-z0)*s);}
    NSRect box() const{
        auto p=project(-1090,3250);auto q=project(1890,-2350);
        return NSMakeRect(p.x,p.y,q.x-p.x,q.y-p.y);
    }
    NSRect tab(int i)const{return NSMakeRect(18+i*113,h-49,112,32);}
    NSPoint rowCenter(int i) const{return NSMakePoint(canvas+29,h-77-row*(i+.5));}
    NSPoint anchor(int i)const{
        using namespace geo;
        V p{};
        switch(i){
            case 0:p=mainRiver(683,0);break;
            case 1:case 7:p=parl.anchor;break;
            case 2:p=chain.anchor;break;
            case 3:p=royal.anchor;break;
            case 4:p=quayPath(-335,1);break;
            case 5:p=mainRiver(304,-51);break;
            case 6:p={-362,0,-142};break;
            case 8:p=gell({-390,0,1205});break;
            case 9:p=liberty.anchor;break;
            case 10:p=bme.anchor;break;
            case 11:p=elte.anchor;break;
            case 12:p=petofi.anchor;break;
            case 13:p={-163,0,-2190};break;
            case 14:p=market.anchor;break;
            case 15:p=cable.anchor;break;
            case 16:p=hotel.anchor;break;
            case 17:p=bastion.anchor;break;
            case 18:case 20:p=a38.anchor;break;
            case 19:p=ruin.anchor;break;
            case 21:p=mainRiver(1056,-35);break;
            case 22:p=gell.anchor;break;
            case 23:p=margit({0,0,-1650});break;
            case 24:p=bronzeSite({191,0,410});break;
            case 25:p=basil.anchor;break;
            case 26:p=corv.anchor;break;
        }
        return project(p.x,p.z);
    }
    // Keep adjoining subjects selectable, with leaders back to their mapped point.
    std::array<NSPoint,nViews> pins()const{
        std::array<NSPoint,nViews> pos;
        for(int i=0;i<nViews;i++){
            auto z=anchor(i);
            auto p=z;
            for(int k=0;k<150;k++){
                bool clear=p.y>28 && p.y<h-51;
                for(int j=0;j<i;j++)if(hypot(pos[j].x-p.x,pos[j].y-p.y)<25.)clear=false;
                if(clear)break;
                double a=k*2.39996,r=8*sqrt(k+1.);
                p=NSMakePoint(z.x+cos(a)*r,z.y+sin(a)*r);
            }
            pos[i]=p;
        }
        return pos;
    }
    // -1 is unoccupied, -2 and -3 switch scales, -4 closes the map.
    int hit(NSPoint p)const{
        if(NSPointInRect(p,tab(0)))return -2;
        if(NSPointInRect(p,tab(1)))return -3;
        if(p.x>w-52&&p.y>h-55)return -4;
        if(p.x>canvas){
            auto j=int(floor((h-77-p.y)/row));
            return j>=0&&j<nViews?j:-1;
        }
        if(!center)return NSPointInRect(p,NSInsetRect(box(),-4,-4))?-3:-1;
        auto pts=pins();
        for(int i=0;i<nViews;i++)if(hypot(pts[i].x-p.x,pts[i].y-p.y)<12.4)return i;
        return -1;
    }
};
inline void base(const Layout& l){
    static Region region;
    auto ctx=NSGraphicsContext.currentContext.CGContext;
    CGContextSaveGState(ctx);
    CGContextClipToRect(ctx,CGRectMake(0,0,l.canvas,l.h));
    [tint(0x142d32) setFill];NSRectFill(NSMakeRect(0,0,l.canvas,l.h));
    auto layer=[&](int ix,unsigned rgb,double stroke,double alpha){
        auto color=tint(rgb,alpha);
        CGContextSetStrokeColorWithColor(ctx,color.CGColor);
        CGContextSetFillColorWithColor(ctx,color.CGColor);
        CGContextSetLineWidth(ctx,stroke);
        CGContextSetLineJoin(ctx,kCGLineJoinRound);
        int count=0;
        auto flush=[&](){
            if(stroke>0)CGContextStrokePath(ctx);else CGContextFillPath(ctx);
            count=0;
        };
        double range=std::max(l.canvas,l.h)/l.s*.5;
        for(auto& a:region.layers[ix]){
            if(ix==7&&(fabs(a.pts[0].x-l.x0)>range+400||fabs(a.pts[0].z-l.z0)>range+400))continue;
            auto start=l.project(a.pts[0].x,a.pts[0].z);
            CGContextMoveToPoint(ctx,start.x,start.y);
            for(auto v:a.pts){
                auto q=l.project(v.x,v.z);CGContextAddLineToPoint(ctx,q.x,q.y);
            }
            if(!stroke)CGContextClosePath(ctx);
            if(++count==320)flush();
        }
        flush();
    };
    layer(9,0x233d42,0,1);
    if(!l.center){
        CGContextSetFillColorWithColor(ctx,tint(0x3e5558,.38).CGColor);
        for(auto& cloud:region.layers[11])for(auto v:cloud.pts){
            auto p=l.project(v.x,v.z);
            CGContextFillRect(ctx,CGRectMake(p.x,p.y,.77,.77));
        }
    }
    layer(0,0x355f4b,0,.94);
    layer(1,0x2483a1,0,1);
    layer(2,0x406c50,0,1);
    if(l.center)layer(7,0x59706e,0,.88);
    layer(4,0xa0aea5,l.center?.88:.37,l.center?.83:.39);
    layer(3,0x99b9bb,l.center?.53:.31,.66);
    layer(5,0xcaccb8,l.center?1.52:.69,.78);
    layer(6,0xe2be82,l.center?1.95:.98,.93);
    if(!l.center){
        layer(8,0xacc6c2,.80,.65);layer(9,0xf1e9cf,1.45,.98);
        const char* names[]={"","I","II","III","IV","V","VI","VII","VIII","IX","X","XI","XII","XIII","XIV","XV","XVI","XVII","XVIII","XIX","XX","XXI","XXII","XXIII"};
        constexpr int sites[][2]={{0,0},{-621,242},{-4633,-3568},{-1350,-7598},{4010,-8820},{549,-500},
          {2130,-1480},{2673,-608},{3055,1180},{3547,3140},{8334,2140},{-1384,4261},{-4744,-53},
          {2214,-4027},{5620,-2497},{7312,-7093},{12320,-2645},{16310,3161},{11585,8254},
          {6854,5558},{5631,7380},{1730,8518},{-3269,10262},{7862,12263}};
        for(int i=1;i<=23;i++){
            auto p=l.project(sites[i][0],sites[i][1]);
            CGFloat fs=std::clamp(l.s*726,8.5,14.5);
            if(i==1||i==5||i==6||i==7)fs*=.76;
            NSString* name=@(names[i]);
            pill(NSMakeRect(p.x-3.6-fs*name.length*.29,p.y-fs*.7,7.2+fs*name.length*.58,1.4*fs),4,0x0c242b,.75);
            caption(name,p,fs,0xe8f1e9,true,NSFontWeightSemibold);
        }
        [tint(0xffbf55) setStroke];auto r=[NSBezierPath bezierPathWithRect:l.box()];r.lineWidth=1.85;[r stroke];
    }
    CGContextRestoreGState(ctx);
}
inline void paint(const Layout& l,int chosen,NSImage* backing=nil){
    if(backing)[backing drawInRect:NSMakeRect(0,0,l.w,l.h)];
    else base(l);
    auto panel=l.canvas;
    pill(NSMakeRect(panel,0,l.panel,l.h),0,0x102126);
    pill(NSMakeRect(15,l.h-52,231,38),10,0x11262b,.95);
    for(int i=0;i<2;i++){
        auto r=l.tab(i);
        if(l.center==bool(i))pill(r,8,0xf4bf65);
        caption(i?@"Riverfront":@"23 districts",NSMakePoint(NSMidX(r),NSMidY(r)),13,l.center==bool(i)?0x122129:0xe2eae8,true,NSFontWeightSemibold);
    }
    if(l.center){
        auto pins=l.pins();
        for(int i=0;i<nViews;i++){
            auto p=pins[i];auto a=l.anchor(i);
            segment(p,a,1.25,0xffcc73);
            pill(NSMakeRect(a.x-2,a.y-2,4,4),2,0xffcc73);
        }
        for(int i=0;i<nViews;i++){
            auto p=pins[i];bool selected=i==chosen;
            pill(NSMakeRect(p.x-11.5,p.y-11.5,23,23),11.5,0x102126);
            pill(NSMakeRect(p.x-10,p.y-10,20,20),10,selected?0xf7bc50:0xf3e9ce);
            caption([NSString stringWithFormat:@"%d",i+1],p,10.5,0x102126,true,NSFontWeightBold);
        }
    }
    caption(@"Budapest",NSMakePoint(panel+19,l.h-43),25,0xfff5de,false,NSFontWeightSemibold);
    caption(@"×",NSMakePoint(l.w-28,l.h-28),24,0xf7c06a,true);
    caption(@"DANUBE   /   27 VIEWS",NSMakePoint(panel+21,l.h-63),10,0xe8ba74,false,NSFontWeightSemibold);
    for(int i=0;i<nViews;++i){
        NSPoint p=l.rowCenter(i);
        bool on=chosen==i;
        CGFloat font=std::min(14.,l.row*.748);
        if(on)pill(NSMakeRect(panel+10,p.y-l.row*.5,l.panel-20,l.row),5,0x364748);
        caption([NSString stringWithFormat:@"%02d",i+1],p,font*.83,on?0xffca71:0x92aaa8,true);
        caption([NSString stringWithUTF8String:views[i]],NSMakePoint(p.x+21,p.y-.60*font),font,on?0xffca71:0xf3efe5);
    }
    pill(NSMakeRect(15,13,237,25),6,0x0d232b,.95);
    caption(@"© OpenStreetMap contributors   ·   ODbL",NSMakePoint(25,19),10,0xc4dbd8);
    CGFloat km=l.center?500:5000,length=km*l.s;
    CGFloat x=l.canvas-26-length;
    pill(NSMakeRect(x-10,13,length+20,33),5,0x0d232b,.89);
    segment({x,21},{x+length,21},2,0xf7e5b7);
    caption(l.center?@"500 m":@"5 km",NSMakePoint(x+length*.5,33),10,0xf7e5b7,true);
    caption(@"N ↑",NSMakePoint(panel-38,l.h-32),13,0xfff2d2,true,NSFontWeightSemibold);
}
inline NSImage* mapImage(NSSize size,bool center,int selected,bool background){
    auto rep=bitmap(int(size.width*2),int(size.height*2));
    [NSGraphicsContext saveGraphicsState];
    NSGraphicsContext.currentContext=[NSGraphicsContext graphicsContextWithBitmapImageRep:rep];
    CGContextScaleCTM(NSGraphicsContext.currentContext.CGContext,2,2);
    Layout l(size.width,size.height,center);
    if(background)base(l);else paint(l,selected);
    [NSGraphicsContext restoreGraphicsState];
    auto image=[[NSImage alloc] initWithSize:size];rep.size=size;[image addRepresentation:rep];return image;
}
inline int exportMaps(NSString* dir){
    for(int i=0;i<=1;i++){
        auto map=mapImage({1472,968},bool(i),9,false);
        auto rep=(NSBitmapImageRep*)map.representations.firstObject;
        auto bytes=[rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}];
        auto file=[dir stringByAppendingPathComponent:i?@"Riverfront.png":@"Budapest.png"];
        if(![bytes writeToFile:file atomically:YES])throw std::runtime_error("Could not save map");
    }
    return 0;
}
}
