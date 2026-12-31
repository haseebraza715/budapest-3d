#import <MetalKit/MetalKit.h>
#import <AVFoundation/AVFoundation.h>
#import <QuartzCore/QuartzCore.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#import "Export.h"
#include <memory>
#include "DisplayTest.h"
static bool benchmarkDisplay=false;
using namespace scene;

static void message(NSString* description) {
    NSAlert* alert=[NSAlert new];
    alert.messageText=@"Duna";
    alert.informativeText=description;
    [alert runModal];
}
static NSString* place(int i){return [NSString stringWithUTF8String:views[i]];}
static AVAudioPlayer* score(){
    NSURL* url=scoreURL();
    if(!url){message(@"Crossing.m4a is missing from the app bundle.");return nil;}
    NSError* error=nil;
    AVAudioPlayer* music=[[AVAudioPlayer alloc] initWithContentsOfURL:url error:&error];
    if(!music){message(error.localizedDescription);return nil;}
    music.volume=.38f;music.numberOfLoops=-1;[music prepareToPlay];
    return music;
}
@class RiverView;
@interface Caption : NSView
@property(nonatomic,weak) RiverView* host;
@end
@interface RiverView : MTKView<MTKViewDelegate,NSMenuDelegate> {
@public
    Flight flight;
    std::shared_ptr<DisplayTest> displayCheck;
    Frame displayed;
    bool hasFrame;
    std::unique_ptr<Renderer> engine;
    double lastUpdate,shownAt,lastHUD,movieTime;
    BOOL movie;
    BOOL help,clean,soundOn,retina,mouseTurning;
    NSInteger hover,closeIndex;
    BOOL mapOpen,riverMap,cacheScale;
    NSImage* mapCache;
    AVAudioPlayer* sound;
    Caption* hud;
}
-(void)action:(int)action;
-(void)reveal;
-(void)pick:(id)sender;
-(NSMenu*)places;
-(void)adjust;
-(void)syncMusic;
-(void)takeControl;
-(void)step:(double)now fast:(BOOL)fast;
@end

static NSRect buttonRect(NSRect b,int i){
    return NSMakeRect(b.size.width-379+38*i,23,34,34);
}
static void textAt(NSString* s,CGFloat x,CGFloat y,NSFont* font,CGFloat alpha=1,CGFloat space=0){
    [s drawAtPoint:NSMakePoint(x,y) withAttributes:@{NSFontAttributeName:font,
        NSForegroundColorAttributeName:[NSColor colorWithWhite:1 alpha:alpha],
        NSKernAttributeName:@(space)}];
}
static void roundRect(NSRect r,CGFloat radius,NSColor* color){
    [color setFill];[[NSBezierPath bezierPathWithRoundedRect:r xRadius:radius yRadius:radius] fill];
}
static void symbol(NSString* name,NSRect box,bool on){
    NSImage* icon=[[NSImage imageWithSystemSymbolName:name accessibilityDescription:name]
        imageWithSymbolConfiguration:[NSImageSymbolConfiguration configurationWithPointSize:15 weight:NSFontWeightMedium]];
    if(!icon)return;
    NSRect dest=NSMakeRect(round(NSMidX(box)-icon.size.width/2),round(NSMidY(box)-icon.size.height/2),icon.size.width,icon.size.height);
    NSImage* tint=[NSImage imageWithSize:icon.size flipped:NO drawingHandler:^BOOL(NSRect r){
        [icon drawInRect:r];
        [(on?[NSColor colorWithRed:1 green:.79 blue:.46 alpha:1]:NSColor.whiteColor) setFill];
        NSRectFillUsingOperation(r,NSCompositingOperationSourceIn);return YES;
    }];
    [tint drawInRect:dest];
}
@implementation Caption
-(NSView*)hitTest:(NSPoint)p{return nil;}
-(void)drawRect:(NSRect)dirty{
    RiverView* v=_host;if(!v)return;
    NSRect b=self.bounds;CGFloat w=NSWidth(b),h=NSHeight(b);
    Flight& s=v->flight;
    if(v->mapOpen){
        try {
            if(!v->mapCache || v->riverMap!=v->cacheScale || !NSEqualSizes(v->mapCache.size,b.size)){
                v->mapCache=mapview::mapImage(b.size,v->riverMap,s.current,true);
                v->cacheScale=v->riverMap;
            }
            mapview::paint({w,h,bool(v->riverMap)},s.current,v->mapCache);
            return;
        }catch(const std::exception& e){
            v->mapOpen=NO;
            message(@(e.what()));
        }
    }
    NSGradient* grad=[[NSGradient alloc] initWithStartingColor:[NSColor colorWithWhite:.015 alpha:.84] endingColor:NSColor.clearColor];
    [grad drawInRect:NSMakeRect(0,0,w,140) angle:90];
    NSString* state=s.paused?@"PAUSED":v->movie?@"BLUE HOUR":s.tour?@"TOUR":s.custom?@"FREE FLIGHT":@"LOOKOUT";
    int minutes=int(s.hour*60);
    NSString* meta=[NSString stringWithFormat:@"BUDAPEST    /    %@    /    %02d:%02d",state,minutes/60,minutes%60];
    textAt(meta,28,59,[NSFont systemFontOfSize:10 weight:NSFontWeightSemibold],.88,1.55);
    textAt(v->movie?@(cues[cut(v->movieTime*fps)].label):place(s.current),26,16,[NSFont fontWithName:@"Baskerville" size:32]?:[NSFont systemFontOfSize:29]);
    textAt(@"© OpenStreetMap contributors   ·   Terrain by Mapzen",28,5,[NSFont systemFontOfSize:9],.72,.1);
    NSString* names[]={@"map", @"chevron.left",s.paused?@"play.fill":@"pause.fill",@"chevron.right",
        @"film", @"sun.max", s.storm?@"cloud.rain.fill":@"cloud.rain",v->soundOn?@"speaker.wave.2.fill":@"speaker.slash",@"questionmark.circle"};
    bool active[]={false,false,s.paused,false,s.tour,s.cycle,s.storm!=0,v->soundOn!=0,false};
    roundRect(NSMakeRect(w-386,17,356,46),23,[NSColor colorWithWhite:.06 alpha:.56]);
    for(int i=0;i<9;i++){
        NSRect box=buttonRect(b,i);
        if(v->hover==i)roundRect(box,17,[NSColor colorWithWhite:1 alpha:.17]);
        symbol(names[i],box,active[i]);
    }
    if(v->hover>=0 && v->hover<9){
        NSArray* notes=@[@"Places  ·  M",@"Previous  ·  ←",@"Play or pause  ·  Space",@"Next  ·  →",@"Tour  ·  T",@"Time of day  ·  L",@"Rain  ·  R",@"Music  ·  B",@"Controls  ·  H"];
        NSString* note=notes[v->hover];
        NSFont* small=[NSFont systemFontOfSize:12 weight:NSFontWeightMedium];
        CGFloat width=[note sizeWithAttributes:@{NSFontAttributeName:small}].width+28;
        CGFloat x=std::min(w-width-15,NSMidX(buttonRect(b,int(v->hover)))-width*.5);
        roundRect(NSMakeRect(x,74,width,27),11,[NSColor colorWithWhite:.045 alpha:.89]);
        textAt(note,x+14,80,small);
    }
    if(v->help){
        CGFloat x=(w-544)*.5,y=(h-384)*.5+8;
        roundRect(NSMakeRect(x,y,544,384),18,[NSColor colorWithRed:.032 green:.063 blue:.096 alpha:.94]);
        textAt(@"Duna",x+29,y+314,[NSFont fontWithName:@"Baskerville" size:36]);
        textAt(@"H    CLOSE",x+425,y+329,[NSFont systemFontOfSize:10 weight:NSFontWeightBold],.72,1.5);
        NSArray* rows=@[
            @[@"J  /  Shift J",@"Blue Hour  ·  Play or leave  /  Replay"],
            @[@"Space  /  Esc",@"Pause or resume  /  Leave film"],
            @[@"G  /  M  /  ←  →",@"City map, places and viewpoints"],@[@"T  /  V",@"City tour and higher resolution"],@[@"Drag  /  Right-drag",@"Orbit and look around"],@[@"Scroll  /  W A S D",@"Zoom and fly"],@[@"Q  E  /  Shift",@"Altitude and fast flight"],@[@"L  /  [  ]  /  Y  /  O",@"Preset, clock, cycle, restore view lighting"],@[@"R  /  B",@"Rain and optional score"],@[@"F  /  C  /  P",@"Full screen, hide controls, save 4K still"],@[@"K  /  Shift K",@"Next or previous close-up"]];
        for(int i=0;i<int(rows.count);i++){
            textAt(rows[i][0],x+30,y+285-i*26,[NSFont systemFontOfSize:14 weight:NSFontWeightSemibold]);
            textAt(rows[i][1],x+236,y+285-i*26,[NSFont systemFontOfSize:14],.83);
        }
    }
}
@end

@implementation RiverView
-(instancetype)initWithFrame:(NSRect)b device:(id<MTLDevice>)gpu {
    if((self=[super initWithFrame:b device:gpu])){
        engine=std::make_unique<Renderer>(gpu,shaderPath());
        self.colorPixelFormat=Renderer::finalColor;
        self.autoResizeDrawable=NO;self.preferredFramesPerSecond=60;
        self.autoresizingMask=NSViewWidthSizable|NSViewHeightSizable;
        hud=[[Caption alloc] initWithFrame:self.bounds];hud.host=self;
        hud.autoresizingMask=NSViewWidthSizable|NSViewHeightSizable;
        hud.wantsLayer=YES;[self addSubview:hud];self.delegate=self;
        lastUpdate=CACurrentMediaTime();shownAt=lastUpdate;hover=-1;
        if(benchmarkDisplay)displayCheck=std::make_shared<DisplayTest>();
        flight.current=1;flight.hour=cues[0].h;flight.time=cues[0].t;closeIndex=-1;
        [self adjust];
    }
    return self;
}
-(BOOL)acceptsFirstResponder{return YES;}
-(BOOL)acceptsFirstMouse:(NSEvent*)e{return YES;}
-(void)adjust{
    CGFloat w=NSWidth(self.bounds),h=NSHeight(self.bounds);
    if(w<32||h<32)return;
    CGFloat scale=std::min<CGFloat>((retina?3400:1920)/w,self.window?self.window.backingScaleFactor:2.);
    hasFrame=false;
    self.drawableSize=CGSizeMake(round(w*scale),round(h*scale));
}
-(void)setFrameSize:(NSSize)b{[super setFrameSize:b];if(hud)[self adjust];}
-(void)viewDidChangeBackingProperties{[super viewDidChangeBackingProperties];[self adjust];}
-(void)mtkView:(MTKView*)v drawableSizeWillChange:(CGSize)size{}
-(void)syncMusic{
    lastUpdate=CACurrentMediaTime();
    if(!soundOn||flight.paused||mapOpen||self.window.miniaturized){[sound pause];return;}
    if(!sound.playing){
        if(movie)sound.currentTime=movieTime;
        [sound play];
    }
}
-(void)takeControl{
    if(!movie)return;
    movie=NO;
    // Keep the exact frame, including the focal length in narrower windows.
    flight.takeOver();
}
-(void)selectView:(int)index{
    [self takeControl];
    flight.bank=flight.iris=0;flight.lockLens=false;
    flight.select(index);
}
-(void)step:(double)now fast:(BOOL)fast{
    double delta=std::max(0.,now-lastUpdate);
    lastUpdate=now;
    if(movie){
        if(flight.paused)return;
        // The sound device owns the clock when enabled. Silent playback also
        // uses elapsed time so dropped frames never change the cut timing.
        movieTime=fmod(soundOn&&sound.playing?sound.currentTime:movieTime+delta,filmLength);
        flight=filmFrame(movieTime*fps);
        flight.tour=false;
    }else{
        float dt=std::min(float(delta),.08f);
        flight.advance(dt,fast);
        if(!flight.paused){
            float decay=expf(-dt*6.f);
            flight.bank*=decay;flight.iris*=decay;
        }
    }
}
-(void)drawInMTKView:(MTKView*)v{
    @autoreleasepool {
        if(!engine || (displayCheck&&displayCheck->closing))return;
        const double now=CACurrentMediaTime();
        if(mapOpen){
            if(lastHUD!=0){
                lastHUD=0;hud.alphaValue=1;[hud setNeedsDisplay:YES];
            }
            return;
        }
        int prev=flight.current;
        [self step:now fast:bool(NSEvent.modifierFlags&NSEventModifierFlagShift)];
        if(displayCheck)displayCheck->prepare(flight);
        if(!movie&&prev!=flight.current)shownAt=now-1;
        if(now-lastHUD>.08||prev!=flight.current){
            lastHUD=now;
            double alpha=clean?0:help||hover>=0?1:std::clamp((shownAt+5-now)*2.,0.,1.);
            hud.alphaValue=alpha;
            if(alpha>0)[hud setNeedsDisplay:YES];
        }
        // A paused flight still accepts weather, time, resize and camera changes.
        // Let the layer retain the last image while the scene is stationary.
        CGSize size=self.drawableSize;
        if(size.width<4||size.height<4)return;
        flight.aspect=float(size.width/size.height);
        Frame next=uniforms(flight,int(size.width),int(size.height));
        if(flight.paused && hasFrame && std::memcmp(&displayed,&next,sizeof(Frame))==0)return;
        auto drawable=v.currentDrawable;
        if(!drawable)return;
        if(displayCheck){
            auto measurement=displayCheck;
            int index=flight.current;
            if(measurement->submitted>=0){
                [drawable addPresentedHandler:^(id<MTLDrawable> frame){
                    measurement->record(frame.presentedTime,index);
                }];
            }
            if(++measurement->submitted==DisplayTest::total){
                measurement->closing=true;
                dispatch_after(dispatch_time(DISPATCH_TIME_NOW,750*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
                    measurement->report(int(size.width),int(size.height));
                    [NSApp terminate:nil];
                });
            }
        }
        try{
            engine->render(flight,drawable.texture,drawable);
            if(displayCheck && displayCheck->submitted>0)
                displayCheck->sent(CACurrentMediaTime(),flight.current);
            displayed=next;hasFrame=true;
        }
        catch(const std::exception& e){self.paused=YES;message(@(e.what()));return;}
    }
}
-(void)reveal{shownAt=CACurrentMediaTime();if(!clean)hud.alphaValue=1;[hud setNeedsDisplay:YES];}
-(void)pick:(id)sender{[self selectView:int([sender tag])];help=NO;if(mapOpen)[self action:15];[self reveal];}
-(NSMenu*)places{
    NSMenu* list=[[NSMenu alloc]initWithTitle:@"Places"];
    list.delegate=self;
    for(int k=0;k<nViews;k++){
        NSString* title=[NSString stringWithFormat:@"%02d    %@",k+1,place(k)];
        NSMenuItem* item=[list addItemWithTitle:title action:@selector(pick:) keyEquivalent:@""];
        item.tag=k;item.target=self;
        if(k==flight.current&&!flight.custom)item.state=NSControlStateValueOn;
    }
    return list;
}
-(void)menuNeedsUpdate:(NSMenu*)menu{
    for(NSMenuItem* item in menu.itemArray)
        item.state=(!flight.custom && flight.current==item.tag)?NSControlStateValueOn:NSControlStateValueOff;
}
-(void)save{
    NSSavePanel* panel=[NSSavePanel savePanel];
    panel.allowedContentTypes=@[UTTypePNG];
    panel.nameFieldStringValue=[NSString stringWithFormat:@"Duna — %@.png",place(flight.current)];
    Flight snapshot=flight;
    [panel beginSheetModalForWindow:self.window completionHandler:^(NSModalResponse result){
        if(result==NSModalResponseOK){
            try{
                auto target=self->engine->tex(3840,2160,Renderer::finalColor,true);
                picture(readFrame(*self->engine,snapshot,target),panel.URL,3840,2160);
            }catch(const std::exception& e){message(@(e.what()));}
        }
    }];
}
-(void)action:(int)i{
    if(mapOpen&&i!=15)[self action:15];
    if(i==4||i==5||i==6||i==9||i==14)[self takeControl];
    switch(i){
    case 16:case 17:
        if(movie&&i==16){[self takeControl];break;}
        movie=YES;movieTime=0;help=NO;hover=-1;mouseTurning=NO;
        flight=filmFrame(0);flight.tour=false;
        [sound pause];
        break;
    case 15:{
        mapOpen=!mapOpen;help=NO;clean=NO;hover=-1;mouseTurning=NO;
        std::fill_n(flight.keys,128,false);
        if(mapOpen){riverMap=NO;hud.alphaValue=1;}
        [hud setNeedsDisplay:YES];break;
    }
    case 0:[[self places] popUpMenuPositioningItem:nil atLocation:NSMakePoint(NSWidth(self.bounds)-363,69) inView:self];hover=-1;break;
    case 1:[self selectView:flight.current-1];break;
    case 2:flight.paused=!flight.paused;break;
    case 3:[self selectView:flight.current+1];break;
    case 4:flight.tour=!flight.tour;if(flight.tour){flight.paused=false;flight.custom=false;flight.bank=flight.iris=0;flight.lockLens=false;}break;
    case 5:{
        const float h=flight.hour;
        flight.setHour(h<5?7.45f:h<8.5?10.f:h<11?13.3f:h<16?16.8f:h<18?18.6f:h<19?19.55f:h<20?22.5f:7.45f);break;
    }
    case 6:flight.storm=!flight.storm;break;
    case 7:if(!sound)sound=score();soundOn=!soundOn&&sound;break;
    case 8:clean=NO;help=!help;break;
    case 9:flight.localLight=false;flight.cycle=!flight.cycle;break;
    case 14:flight.useViewLight();break;
    case 10:[self.window toggleFullScreen:nil];break;
    case 11:clean=!clean;help=NO;break;
    case 12:[self save];break;
    case 13:retina=!retina;[self adjust];break;
    default:break;
    }
    [self syncMusic];
    [self reveal];
    if(movie&&!flight.paused&&(i==16||i==17||i==2))shownAt-=4;
}
-(void)menuAction:(NSMenuItem*)item{[self action:(int)item.tag];}
-(void)mouseMoved:(NSEvent*)e{
    if(mapOpen)return;
    NSPoint p=[self convertPoint:e.locationInWindow fromView:nil];hover=-1;
    for(int i=0;i<9;i++)if(!clean&&NSPointInRect(p,buttonRect(self.bounds,i)))hover=i;
    [self reveal];
}
-(void)mouseDown:(NSEvent*)e{
    if(mapOpen){
        NSPoint p=[self convertPoint:e.locationInWindow fromView:nil];
        mapview::Layout map(NSWidth(self.bounds),NSHeight(self.bounds),riverMap);
        int result=map.hit(p);
        if(result>=0){[self selectView:result];[self action:15];}
        else if(result==-4)[self action:15];
        else if(result==-2||result==-3){riverMap=result==-3;[hud setNeedsDisplay:YES];}
        return;
    }
    [self mouseMoved:e];mouseTurning=hover<0;
    if(hover>=0)[self action:(int)hover];else if(help){help=NO;mouseTurning=NO;}
}
-(void)mouseDragged:(NSEvent*)e{
    if(mouseTurning){[self takeControl];flight.rotate(-e.deltaX*.0045f,e.deltaY*.0045f,true);[self reveal];}
}
-(void)rightMouseDragged:(NSEvent*)e{if(mapOpen)return;[self takeControl];flight.rotate(e.deltaX*.0036f,-e.deltaY*.0036f,false);[self reveal];}
-(void)scrollWheel:(NSEvent*)e{
    if(mapOpen)return;
    [self takeControl];flight.takeOver();
    Camera c=flight.manual;
    float range=length(c.aim-c.eye);
    float dy=std::clamp(float(e.scrollingDeltaY*(e.hasPreciseScrollingDeltas?.009:.084)),-.32f,.32f);
    V newEye=c.aim-c.forward()*std::clamp(range*expf(-dy),1.f,1900.f);
    if(newEye.y>=.8&&newEye.y<=1090)flight.manual.eye=newEye;
    [self reveal];
}
-(void)keyDown:(NSEvent*)e{
    NSString* chars=e.charactersIgnoringModifiers.lowercaseString;if(!chars.length)return;
    auto c=[chars characterAtIndex:0];
    if(c=='g'){if(!e.isARepeat)[self action:15];return;}
    if(mapOpen){
        if(c==27||c==13)[self action:15];
        else if(c==9){riverMap=!riverMap;[hud setNeedsDisplay:YES];}
        else if(c==NSLeftArrowFunctionKey||c==NSRightArrowFunctionKey){
            [self selectView:flight.current+(c==NSLeftArrowFunctionKey?-1:1)];riverMap=YES;[hud setNeedsDisplay:YES];
        }
        return;
    }
    if(c<128&&strchr("wasdqe",c)){[self takeControl];flight.keys[c]=true;[self reveal];return;}
    if(e.isARepeat&&c!='['&&c!=']')return;
    if(c>='0'&&c<='9'){[self selectView:c=='0'?9:c-'1'];[self reveal];return;}
    switch(c){
    case NSLeftArrowFunctionKey:[self action:1];break;
    case NSRightArrowFunctionKey:[self action:3];break;
    case 'm':[self action:0];break;case ' ':[self action:2];break;
    case 't':[self action:4];break;case 'l':[self action:5];break;
    case 'r':[self action:6];break;case 'b':[self action:7];break;
    case 'h':case '?':[self action:8];break;case 'y':[self action:9];break;
    case 'f':[self action:10];break;case 'c':[self action:11];break;
    case 'p':[self action:12];break;case 'v':[self action:13];break;
    case 'j':[self action:(e.modifierFlags&NSEventModifierFlagShift)?17:16];break;
    case 'k':{
        [self takeControl];
        constexpr int closeViews[]={34,33,27,40,25,26,28,36,35,38,20,21,22,24,23,12,13,17,14,10,19,4,5,8,3,1,2,0,9,7,15,6,16,18,11,29,30,31,32,41,42,37,39,43};
        static_assert(std::size(closeViews)==studyCount);
        bool back=(e.modifierFlags & NSEventModifierFlagShift)!=0;
        closeIndex=((closeIndex<0&&back?0:closeIndex)+(back?-1:1)+studyCount)%studyCount;
        flight=study(closeViews[closeIndex]);help=NO;[self syncMusic];
        [self reveal];break;
    }
    case 'o':[self action:14];break;
    case '[':case ']':[self takeControl];flight.setHour(flight.hour+(c=='['?-.12f:.12f));[self reveal];break;
    case 27:if(movie&&!help){[self takeControl];[self reveal];}else if(help||clean){clean=NO;help=NO;[self reveal];}else if(self.window.styleMask&NSWindowStyleMaskFullScreen)[self.window toggleFullScreen:nil];else {[self selectView:flight.current];[self reveal];}break;
    default:[super keyDown:e];break;
    }
}
-(void)keyUp:(NSEvent*)e{
    NSString* string=e.charactersIgnoringModifiers.lowercaseString;
    if(string.length&&[string characterAtIndex:0]<128)flight.keys[[string characterAtIndex:0]]=false;
}
@end

@interface DunaApp : NSObject<NSApplicationDelegate,NSWindowDelegate>
@property(strong)NSWindow* window;
@property(strong)RiverView* view;
@end

@implementation DunaApp
-(BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication*)app{return YES;}
-(void)windowDidResignKey:(NSNotification*)n{
    if(_view)std::fill_n(_view->flight.keys,128,false);
}
-(void)windowDidMiniaturize:(NSNotification*)n{_view.paused=YES;[_view->sound pause];}
-(void)windowDidDeminiaturize:(NSNotification*)n{_view.paused=NO;[_view syncMusic];}
-(void)applicationDidFinishLaunching:(NSNotification*)n {
    try{
        NSRect area=NSScreen.mainScreen.visibleFrame;
        CGFloat width=std::min<CGFloat>({1450.,area.size.width*.92,(area.size.height-58)*1.77});
        NSRect box=NSMakeRect(0,0,width,width*9/16);
        _view=[[RiverView alloc] initWithFrame:box device:MTLCreateSystemDefaultDevice()];
        NSUInteger mask=NSWindowStyleMaskTitled|NSWindowStyleMaskResizable|NSWindowStyleMaskClosable|NSWindowStyleMaskMiniaturizable;
        _window=[[NSWindow alloc] initWithContentRect:box styleMask:mask backing:NSBackingStoreBuffered defer:NO];
        _window.title=@"Duna 3.1   ·   Budapest";
        _window.appearance=[NSAppearance appearanceNamed:NSAppearanceNameDarkAqua];
        _window.minSize=NSMakeSize(808,465);_window.releasedWhenClosed=NO;
        _window.backgroundColor=NSColor.blackColor;_window.acceptsMouseMovedEvents=YES;_window.delegate=self;
        _window.contentView=_view;[_window center];[_window makeFirstResponder:_view];
        auto bar=[NSMenu new];
        auto menu=[&](NSString* title){
            NSMenuItem* item=[bar addItemWithTitle:title action:nil keyEquivalent:@""];
            item.submenu=[[NSMenu alloc]initWithTitle:title];return item.submenu;
        };
        NSMenu* main=menu(@"Duna");
        [main addItemWithTitle:@"About Duna" action:@selector(orderFrontStandardAboutPanel:) keyEquivalent:@""];
        [main addItem:[NSMenuItem separatorItem]];
        [main addItemWithTitle:@"Hide Duna" action:@selector(hide:) keyEquivalent:@"h"];
        [main addItemWithTitle:@"Quit Duna" action:@selector(terminate:) keyEquivalent:@"q"];
        NSMenuItem* placesItem=[bar addItemWithTitle:@"Places" action:nil keyEquivalent:@""];
        placesItem.submenu=[_view places];
        NSMenu* controls=menu(@"Playback");
        auto command=[&](NSString* label,int tag){
            NSMenuItem* item=[controls addItemWithTitle:label action:@selector(menuAction:) keyEquivalent:@""];
            item.target=_view;item.tag=tag;
        };
        command(@"Blue Hour  ·  Play or Leave     J",16);
        command(@"Replay Blue Hour     ⇧J",17);
        command(@"The Crossing  ·  Music     B",7);
        [controls addItem:[NSMenuItem separatorItem]];
        command(@"Budapest map     G",15);command(@"Tour     T",4);command(@"Play or pause     Space",2);
        command(@"Light for this view     O",14);command(@"Time of day     L",5);command(@"Day and night cycle     Y",9);
        command(@"Rain     R",6);
        [controls addItem:[NSMenuItem separatorItem]];
        command(@"Save 4K still…     P",12);command(@"Higher resolution     V",13);
        command(@"Full screen     F",10);command(@"Hide controls     C",11);command(@"Keyboard guide     H",8);
        NSApp.mainMenu=bar;
        if(benchmarkDisplay){
            // An inactive display can stop MTKView entirely. Only the automated
            // benchmark uses a deadline. Interactive sessions remain open.
            dispatch_after(dispatch_time(DISPATCH_TIME_NOW,35*NSEC_PER_SEC),dispatch_get_main_queue(),^{
                std::fprintf(stderr,"No complete live sample within 35 seconds. Check display state.\n");
                [NSApp terminate:nil];
            });
        }
        [_window makeKeyAndOrderFront:nil];[_view adjust];[NSApp activateIgnoringOtherApps:YES];
    }catch(const std::exception& err){message(@(err.what()));[NSApp terminate:nil];}
}
@end
int main(int argc,const char* argv[]) {
    @autoreleasepool{
        benchmarkDisplay=argc>1&&std::string(argv[1])=="--live-bench";
        if(!benchmarkDisplay&&argc>1&&std::string(argv[1]).rfind("--",0)==0){
            try{return batch(argc,argv);}
            catch(const std::exception& e){fprintf(stderr,"Duna: %s\n",e.what());return 1;}
        }
        NSApplication* app=NSApplication.sharedApplication;
        [app setActivationPolicy:NSApplicationActivationPolicyRegular];
        DunaApp* __attribute__((objc_precise_lifetime)) host=[DunaApp new];
        app.delegate=host;[app run];return 0;
    }
}
