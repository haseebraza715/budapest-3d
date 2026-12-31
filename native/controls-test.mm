#define main dunaMain
#include "Budapest/src/Duna.mm"
#undef main
int main() {@autoreleasepool {
    [NSApplication sharedApplication];
    RiverView* v=[[RiverView alloc] initWithFrame:NSMakeRect(0,0,980,600) device:MTLCreateSystemDefaultDevice()];
    v.paused=YES;
    auto key=[&](NSString* text,bool back=false){
       [v keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown location:NSZeroPoint modifierFlags:back?NSEventModifierFlagShift:0 timestamp:0 windowNumber:0 context:nil characters:text charactersIgnoringModifiers:text isARepeat:NO keyCode:40]];
    };
    auto input=[&](bool back){key(@"k",back);};
    int checks=0;
    auto expect=[&](bool result,const char* label){
        if(!result){fprintf(stderr,"Check %d failed: %s\n",checks+1,label);exit(5);}
        ++checks;
    };
    expect(!v->soundOn&&!v->sound&&v->flight.current==1&&v->flight.hour==cues[0].h,"silent Parliament dusk");
    expect([scoreURL().lastPathComponent isEqualToString:@"Crossing.m4a"],"The Crossing in bundle");
    AVAudioPlayer* scoreCheck=score();
    expect(scoreCheck&&!scoreCheck.playing&&fabs(scoreCheck.duration-filmLength)<.05,"32-second silent preload");
    key(@"j");
    expect(v->movie&&!v->flight.tour&&!v->soundOn&&v->movieTime==0,"J");
    double start=v->lastUpdate;
    for(int k=0;k<clips;++k){
        double t=(boundary(k)+.5)/fps;
        [v step:start+t fast:NO];
        Flight wanted=filmFrame(boundary(k)+.5);
        expect(v->flight.current==cues[k].site&&fabs(v->movieTime-t)<.0001&&
               length(v->flight.camera().eye-wanted.camera().eye)<.01&&
               length(v->flight.camera().aim-wanted.camera().aim)<.01&&
               fabs(v->flight.hour-wanted.hour)<.001&&v->flight.lockLens,"shot timing and framing");
    }
    [v step:start+filmLength+.25 fast:NO];
    expect(v->flight.current==1&&fabs(v->movieTime-.25)<.0001,"loop");
    key(@" ");
    [v step:v->lastUpdate+4 fast:NO];
    expect(v->flight.paused&&fabs(v->movieTime-.25)<.0001,"pause");
    key(@" ");
    [v step:v->lastUpdate+1 fast:NO];
    expect(!v->flight.paused&&fabs(v->movieTime-1.25)<.0001,"resume");
    key(@"j",true);
    expect(v->movie&&v->movieTime==0,"replay");
    [v step:v->lastUpdate+2.32 fast:NO];
    Camera old=v->flight.camera();
    key(@"j");
    expect(!v->movie&&v->flight.custom&&length(v->flight.camera().eye-old.eye)<.0001&&
           v->flight.camera().fov==old.fov,"toggle holds pose");
    for(NSString* move in @[@"w",@"a",@"s",@"d",@"q",@"e"]){
        key(@"j");old=v->flight.camera();key(move);
        [v step:v->lastUpdate+.05 fast:NO];
        expect(!v->movie&&length(v->flight.camera().eye-old.eye)>1,"fly takeover");
    }
    key(@"j");v->mouseTurning=YES;old=v->flight.camera();
    NSEvent* drag=[NSEvent mouseEventWithType:NSEventTypeLeftMouseDragged location:NSMakePoint(120,130) modifierFlags:0 timestamp:0 windowNumber:0 context:nil eventNumber:1 clickCount:1 pressure:.5];
    [v mouseDragged:drag];
    expect(!v->movie&&v->flight.custom&&length(v->flight.camera().aim-old.aim)<.001,"orbit holds subject");
    key(@"j");[v rightMouseDragged:drag];
    expect(!v->movie&&v->flight.custom,"right drag");
    key(@"j");key(@"4");
    expect(!v->movie&&v->flight.current==3&&!v->flight.lockLens,"number");
    key(@"j");key(@"t");
    expect(!v->movie&&v->flight.tour&&!v->flight.lockLens,"tour");
    key(@"j");key(@"g");
    expect(v->mapOpen&&v->movie,"open map");
    key([NSString stringWithFormat:@"%C",(unichar)NSRightArrowFunctionKey]);
    expect(!v->movie&&v->flight.current==2,"map travel");
    key(@"g");
    key(@"j");key(@"\033");
    expect(!v->movie&&v->flight.custom,"escape");
    key(@"j");
    constexpr int order[]={34,33,27,40,25,26,28,36,35,38,20,21,22,24,23,12,13,17,14,10,19,4,5,8,3,1,2,0,9,7,15,6,16,18,11,29,30,31,32,41,42,37,39,43};
    int n=0;
    for(int i=0;i<=studyCount;i++){
       input(false);
       Flight p=study(order[i%studyCount]),f=v->flight;
       if(f.current!=p.current||!f.custom||f.tour||fabsf(f.hour-p.hour)>.001f||length(f.camera().eye-p.camera().eye)>.001f||length(f.camera().aim-p.camera().aim)>.001f)return 3;
       ++n;
    }
    for(int i=studyCount-1;i>=0;i--){
       input(true);
       if(v->closeIndex!=i||length(v->flight.camera().eye-study(order[i]).camera().eye)>.001f)return 4;
       ++n;
    }
    expect(!v->movie&&!v->soundOn&&!v->sound,"closeups cancel movie, audio still opt-in");
    std::printf("%d movie checks passed, including %d cuts.\n",checks,clips);
    std::printf("Matched %d/89 close-up key events including both wraps, %d presets.\n",n,studyCount);
    v.delegate=nil;
    return n==89?0:1;
}}
