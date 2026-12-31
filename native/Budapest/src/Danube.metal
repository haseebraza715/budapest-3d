#include <metal_stdlib>
using namespace metal;
struct Frame {
    float4 eye, right, up, look, world, weather, light, shadowR, shadowU, shadowF, focus;
    float4 wake[7],lens,cars[8];
};
struct Vertex {packed_float3 p;uint color;packed_float3 n;float glow;};
struct Surface {float4 pos [[position]];float3 p;half3 color;half3 normal;float glow;uint finish [[flat]];};
struct Pixel {float4 pos [[position]];float2 uv;};
constant float pi=3.14159265;
constant float3 gold=float3(1.0,.455,.125);
constexpr sampler linearSampler(coord::normalized, filter::linear, address::clamp_to_edge);
float hash2(float2 p){
    float3 q=fract(p.xyx*float3(.1031,.1030,.0973));
    q+=dot(q,q.yzx+33.33);
    return fract((q.x+q.y)*q.z);
}
float noise2(float2 p){
    float2 u=fract(p),i=floor(p);
    u=u*u*(3-2*u);
    return mix(mix(hash2(i),hash2(i+float2(1,0)),u.x),
               mix(hash2(i+float2(0,1)),hash2(i+1),u.x),u.y);
}
float clouds(float2 p){
    float val=0, amp=.54;
    for (int j=0;j<5;j++){
        val+=amp*noise2(p);
        p=float2(1.62*p.x+1.23*p.y,-1.23*p.x+1.62*p.y)+28.;
        amp*=.48;
    }
    return val;
}
float3 shadowProject(float3 p,constant Frame& f){
    return float3(dot(p,f.shadowR.xyz),dot(p,f.shadowU.xyz),.5-dot(p,f.shadowF.xyz));
}
float4 shadowPosition(float3 p,constant Frame& f){
    float3 q=shadowProject(p,f);
    if(f.focus.w>.5)q.xy=(q.xy*float2(3870,2940)-f.focus.xy)/f.focus.z;
    return float4(q,1);
}
// Market clock hands use the same city hour in the main, mirror and shadow passes.
float3 clockPosition(const device Vertex& v,float hour){
    float3 p=v.p;
    if(v.glow==26.5f||v.glow==27.f){
        float a=2*pi*hour/(v.glow==27.f?1.f:12.f);
        float2 q=(float2((v.color>>16)&255,(v.color>>8)&255)-128.f)*.01f;
        float2 dt=float2x2(cos(a),-sin(a),sin(a),cos(a))*q-q;
        p+=float3(v.n.z*dt.x,dt.y,-v.n.x*dt.x);
    }
    return p;
}
vertex float4 shadowVS(const device Vertex* v [[buffer(0)]],constant Frame& f [[buffer(1)]], uint i [[vertex_id]]){
    return shadowPosition(clockPosition(v[i],f.world.y),f);
}
vertex Surface worldVS(const device Vertex* v [[buffer(0)]],constant Frame& f [[buffer(1)]], uint i [[vertex_id]]){
    float3 p=clockPosition(v[i],f.world.y);
    float3 d=p-f.eye.xyz;
    float4 proj=float4(dot(d,f.right.xyz)*f.right.w,dot(d,f.up.xyz)*f.up.w,.25,dot(d,f.look.xyz));
    float g=v[i].glow;
    uint c=v[i].color;
    if(g==26.5f||g==27.f){c=0x29211f;g=0;}
    half3 color=half3((c>>16)&255,(c>>8)&255,c&255)/255.h;
    if(g==26.f){
        color=mix(color,half3(.96h,.80h,.58h),half(f.light.w));
        g=.5f*f.light.w;
    }
    return {proj,p,color*color,half3(v[i].n),g,(c>>24)|(c<<8)};
}
vertex Pixel screenVS(uint i [[vertex_id]]){
    float2 t=float2((i<<1)&2,i&2);
    return {float4(t*float2(2,-2)+float2(-1,1),0,1),t};
}
// Defined with the city light below.
float3 filmDisplay(float3 scene,constant Frame& f);
float3 filmInput(float3 display,constant Frame& f);
float cityDay(constant Frame& f);
// browser/duna.wgsl dusk().
float cityDusk(constant Frame& f){return smoothstep(-.23f,-.042f,f.light.y)*(1.f-smoothstep(.015f,.28f,f.light.y));}
// finishFS cools dim tones at dusk and night, and pushes warm midtones to orange.
// These shifts of a screen colour take both out first. By day dimShift is zero.
float3 dimShift(float3 c,constant Frame& f){
    float l=dot(c,float3(.21,.72,.07));
    return (1-f.world.z)*smoothstep(0.f,.12f,l)*(1-smoothstep(.3f,.8f,l))*float3(.02,-.01,-.02);
}
float3 skyShift(float3 c,constant Frame& f){
    float push=smoothstep(.30f,.72f,dot(c,float3(.21,.72,.07)))*saturate(1.75f*(c.r-c.b));
    return dimShift(c,f)+push*float3(-.09,.02,.10);
}
// Scene radiance for a browser sky colour. Bright skies clip to white as on the web.
float3 skyInput(float3 c,constant Frame& f){
    c=min(c,float3(1));
    return filmInput(c+skyShift(c,f),f);
}
// browser/duna.wgsl haze() in clear weather, as a screen colour.
float3 hazeScreen(float3 d,constant Frame& f){
    float day=cityDay(f),glow=pow(saturate(.5f+.5f*dot(d,f.light.xyz)),4.f);
    float3 c=mix(float3(.045,.080,.164),float3(.702,.836,.915),day);
    float3 gild=mix(float3(.803,.616,.616),float3(1.3,.788,.45),glow);
    c=mix(c,gild,cityDusk(f)*.84f*smoothstep(-.198f,-.028f,f.light.y));
    return c+float3(.25,.15,.06)*day*glow;
}
float3 stormAir(float3 d,constant Frame& f){
    float day=f.world.z,dusk=f.world.w;
    float nearSun=saturate(.5+.5*dot(d,f.light.xyz));
    float warm=pow(nearSun,4.2);
    float3 horizon=mix(float3(.016,.040,.118),float3(.45,.697,.94),day);
    horizon+=day*warm*float3(.48,.29,.12);
    float3 ember=mix(float3(.164,.299,.624),float3(1.65,.476,.116),warm);
    ember+=float3(.36,.195,.10)*day;
    horizon=mix(horizon,ember,dusk*.94);
    float value=dot(horizon,float3(.27,.61,.12));
    return mix(horizon,value*float3(.72,.84,.97),.87*f.weather.x);
}
float3 air(float3 d,constant Frame& f){
    float3 clear=skyInput(hazeScreen(d,f),f);
    return f.weather.x>.001f?mix(clear,stormAir(d,f),f.weather.x):clear;
}
// The view, glass and the Danube share a pair of linear HDR panoramas.
// browser/day.jpg and dusk.jpg are the same two on a 1/2.2 curve, exposed by
// .485 and 1/3, so the web sky can be rebuilt here without its pictures.
constexpr sampler domeSample(coord::normalized,filter::linear,mip_filter::linear,s_address::repeat,t_address::clamp_to_edge);
// browser/duna.wgsl sky() above the horizon haze, as a screen colour.
float3 domeScreen(float3 d,constant Frame& f,texture2d_array<half> env,float lod){
    float e=f.light.y,h=saturate(d.y);
    float angle=atan2(d.x*f.light.z-d.z*f.light.x,dot(d.xz,f.light.xz)+1e-6f)/(2*pi);
    float full=smoothstep(.055f,.345f,e),lit=smoothstep(-.192f,.123f,e);
    float3 blue=0,red=0;
    if(full>0){
        float pitch=atan2(h*min(2.6f,1.48f*sqrt(max(.001f,1-e*e))/max(e,.15f)),max(.0001f,length(d.xz)));
        float3 raw=float3(env.sample(domeSample,float2(.88135f+angle,.893f*(1-pitch*(2/pi))),0,level(lod)).rgb);
        blue=pow(saturate(raw*.485f),float3(1/2.2));
    }
    if(full<1){
        float y=asin(min(.9999f,h))+.47f*(.0706f-clamp(e,-.05f,.19f))*(1-h);
        float3 raw=float3(env.sample(domeSample,float2(.6012f+angle,1-y*(2/pi)),1,level(lod)).rgb);
        red=pow(saturate(raw*.3333f),float3(1/2.2));
    }
    float3 c=mix(float3(.027,.046,.103)+red*float3(.062,.09,.145),
                 mix(red*float3(1.24,.99,1.03),blue*float3(1.37,1.5,1.56),full),lit);
    c+=cityDusk(f)*float3(.265,.096,.044)*(pow(saturate(dot(d,f.light.xyz)),16.f)+.46f)*(1-h);
    // The upper sky stays blue while the last pink light retreats to the horizon.
    return c+float3(-.018,.048,.106)*smoothstep(-.235f,-.147f,e)*(1-smoothstep(-.11f,.01f,e));
}
float3 dome(float3 d,constant Frame& f,texture2d_array<half> env,float lod){
    return skyInput(domeScreen(d,f,env,lod),f);
}
float3 sky(float3 d,constant Frame& f,bool fine,texture2d_array<half> env){
    float day=f.world.z,dusk=f.world.w,rain=f.weather.x;
    float h=saturate(d.y),sun=saturate(dot(d,f.light.xyz));
    float active=smoothstep(-.042f,.017f,f.light.y)*(1.-rain*.98);
    float3 solar=mix(float3(1,.41,.106),float3(1,.916,.76),smoothstep(.02,.37,f.light.y));
    float3 screen=domeScreen(d,f,env,fine?.25f:3.2f),horizon=hazeScreen(d,f);
    screen=mix(mix(screen,horizon,.91f*exp(-h*10.5f)),horizon,.027f);
    float3 disk=mix(float3(1.,.59,.32),float3(1.,.96,.854),smoothstep(.015f,.27f,f.light.y));
    screen+=disk*active*(.16f*pow(sun,16.f)+.235f*pow(sun,220.f));
    float3 col=skyInput(screen,f);
    // A thin drifting veil also moves during a fixed-hour shot.
    float2 st=d.xz/(h+.08f);
    float cloud=noise2(st*1.49f+float2(.016*f.world.x,1));
    col*=.972+.062*cloud;
    if(rain>.001f){
        float cover=clouds(.53f*st+float2(.015*f.world.x,27.2));
        float3 nimbus=mix(float3(.009,.017,.036),float3(.34,.404,.475),day)*(.38+1.14*cover);
        col=mix(col,nimbus,rain*(.79+.2*cloud));
    }
    col+=solar*active*(2.26*pow(sun,3730.f)+32.*smoothstep(.999977,.999995,sun));
    if(day+dusk<.28f && fine){
        float2 grid=d.xz/(h+.21)*510;
        col+=float3(.62,.7,.84)*smoothstep(.9991,1.f,hash2(floor(grid)))*exp(-dot(fract(grid)-.5,fract(grid)-.5)*20)
            *(1-saturate((day+dusk)*3.6f+rain))*smoothstep(.04,.33,h);
    }
    return col;
}

constexpr sampler shadowCmp(coord::normalized,filter::linear,compare_func::less_equal,address::clamp_to_edge);
float shadowFactor(float3 p,float3 n,float incidence,constant Frame& f,depth2d<float> depth,depth2d<float> closeDepth){
    float3 sh=shadowProject(p,f);
    float2 uv=sh.xy*float2(.5,-.5)+.5;
    float2 local=(sh.xy*float2(3870,2940)-f.focus.xy)/f.focus.z;
    float edge=max(abs(local.x),abs(local.y));
    float a=1,b=1;
    if(edge>.82 && all(uv>0)&&all(uv<1)){
        float3 q=shadowProject(p+n*(.70+1.12*(1-incidence)),f);
        a=depth.sample_compare(shadowCmp,q.xy*float2(.5,-.5)+.5,q.z-.000067);
    }
    if(edge<1){
        float px=f.focus.z/1024.f;
        float3 q=shadowProject(p+n*px*(.59+1.39*(1-incidence)),f);
        float2 u=(q.xy*float2(3870,2940)-f.focus.xy)*float2(.5,-.5)/f.focus.z+.5;
        float z=q.z-((.67+.41*(1-incidence))*px+.012)/16600.f;
        constexpr float2 da=float2(.41,.21)/2048.f,db=float2(-.21,.41)/2048.f;
        b=.25*(closeDepth.sample_compare(shadowCmp,u+da,z)+closeDepth.sample_compare(shadowCmp,u+db,z)
               +closeDepth.sample_compare(shadowCmp,u-da,z)+closeDepth.sample_compare(shadowCmp,u-db,z));
    }
    return mix(b,a,smoothstep(.82,1.,edge));
}
float3 stormAtmosphere(float3 col,float3 d,float dist,float altitude,constant Frame& f){
    float day=f.world.z,rain=f.weather.x;
    float visibility=(.000162-day*.000068+rain*.00046)*(1.13-.29*saturate(altitude*.008));
    float optical=max(0.f,dist-34.f)*visibility;
    float3 transmit=exp(-optical*float3(1.15,1.01,.93));
    float3 mist=stormAir(d,f)*(.365+.15*day+.29*smoothstep(2300.f,7600.f,dist));
    float3 c=mix(mist,col,transmit);
    float beyond=smoothstep(1930.f,5410.f,dist);
    float3 haze=mix(stormAir(d,f),float3(.62,.729,.85),day*.33);
    c=mix(c,haze*(.69+.13*day),beyond*.53);
    return mix(c,stormAir(d,f),smoothstep(4550.f,8650.f,dist));
}
// browser/duna.wgsl fog in clear weather (its clear air has a mist of .045).
float3 atmosphere(float3 col,float3 d,float dist,float altitude,constant Frame& f){
    float valley=exp(-max(0.f,altitude-10.f)*.015f);
    float above=smoothstep(360.f,1100.f,f.eye.y)*smoothstep(.52f,.92f,-f.look.y);
    float density=(.00019f+.00012f*cityDusk(f))*mix(1.f,.13f,above)
                 +.0000504f*(.72f+.65f*valley)*mix(1.f,.42f,above);
    float fog=(1.f-exp(-density*dist))*(.83f+.14f*valley);
    float3 far=skyInput(hazeScreen(d,f),f);
    // Mix on screen like the browser. Lamps brighter than the screen keep their radiance.
    float3 c=mix(filmDisplay(col,f),min(hazeScreen(d,f),float3(1)),fog);
    c=filmInput(c+fog*skyShift(c,f),f);
    c=mix(c,mix(col,far,fog),smoothstep(.65f,1.15f,dot(col,float3(.2126,.7152,.0722))));
    c=mix(c,far,smoothstep(4550.f,8650.f,dist));
    return f.weather.x>.001f?mix(c,stormAtmosphere(col,d,dist,altitude,f),f.weather.x):c;
}
float3 sunRadiance(constant Frame& f){
    float e=f.light.y;
    float3 beam=mix(float3(2.14,.956,.336),float3(1.62,1.432,1.216),smoothstep(.0,.40,e));
    return beam*smoothstep(-.047,.108,e)*(1-.91*f.weather.x);
}
float3 skyLight(constant Frame& f){
    float3 a=mix(float3(.053,.086,.182),float3(.237,.321,.458),f.world.z);
    a=mix(a,float3(.126,.186,.336)+float3(.212,.15,.092)*f.world.z,f.world.w);
    return mix(a,a*float3(1.15,1.02,.95),f.weather.x);
}
// The browser lights painted colours as they appear on screen. These two
// functions step between that space and the scene radiance before finishFS.
constant float3 filmWeights=float3(.2126,.7152,.0722);
float filmExposure(constant Frame& f){return mix(1.015f,.735f,f.world.z);}
float3 filmDisplay(float3 scene,constant Frame& f){
    float3 c=max(float3(0),scene*filmExposure(f));
    float l=dot(c,filmWeights);
    float curve=l*(2.24f*l+.096f)/(l*(2.20f*l+.69f)+.156f);
    return pow(c*(curve/max(l,.000012f)),float3(.465f));
}
float3 filmInput(float3 display,constant Frame& f){
    float3 c=pow(max(display,float3(0)),float3(1.f/.465f));
    float t=dot(c,filmWeights),k=min(t,.86f);
    float a=2.24f-2.20f*k,b=.69f*k-.096f;
    float l=(b+sqrt(b*b+.624f*a*k))/(2.f*a);
    return c*(l/(max(t,.000012f)*filmExposure(f)));
}
float cityDay(constant Frame& f){return smoothstep(-.127f,.182f,f.light.y);}
float cityLamps(constant Frame& f){return 1.f-smoothstep(-.077f,.046f,f.light.y);}
// Real-light daylight: undo screen gamma, add sun and sky, then a film curve.
float3 daylit(float3 c,float3 sky,float3 sun){
    float3 x=pow(max(c,float3(0)),float3(2.2))*(sky+sun);
    float3 y=x*(2.51f*x+.03f)/(x*(2.43f*x+.59f)+.14f);
    return pow(saturate(y),float3(1/2.2));
}
// Sun and sky as in browser/duna.wgsl: a soft base light at dusk and night, on
// which the lamps are balanced, and real daylight by day. c is a screen colour.
float3 cityLight(float3 c,float3 n,float leaf,float occ,constant Frame& f){
    float amount=cityDay(f)*(1.f-cityLamps(f));
    float3 light=mix(float3(1.,.484,.245),float3(1.,.963,.888),smoothstep(.02f,.38f,f.light.y));
    float beam=smoothstep(-.036f,.09f,f.light.y)*(1.f-.84f*f.weather.x);
    float sunDot=dot(n,f.light.xyz);
    float direct=mix(max(sunDot,0.f),.24f+.59f*abs(sunDot),leaf)*occ*beam;
    c*=mix(float3(1),float3(.99,.94,.79)*(.78f+.22f*occ),leaf*cityDay(f));
    c=mix(float3(dot(c,float3(.254,.672,.074))),c,1.065f);
    float dusk=smoothstep(-.23f,-.042f,f.light.y)*(1.f-smoothstep(.015f,.28f,f.light.y));
    float3 ambient=mix(float3(.119,.143,.217),float3(.58,.647,.747),cityDay(f))*(.83f+.18f*n.y+.12f*leaf);
    float3 bounce=(.103f*cityDay(f)+.041f*dusk)*float3(1.,.749,.48)*(1.f-n.y);
    float3 evening=c*(ambient+bounce+light*(.63f*direct));
    float3 skyDay=float3(.30,.37,.50)*(.72f+.28f*n.y+.25f*leaf)+float3(.16,.13,.10)*max(0.f,.35f-n.y);
    float green=smoothstep(.02f,.14f,c.g-max(c.r,c.b));
    float3 paint=c*mix(float3(.93),float3(.80,.70,.78),green);
    float3 lit=mix(evening,daylit(paint,skyDay,light*2.1f*direct),amount);
    return filmInput(lit+dimShift(lit,f),f);
}
// Add light measured on screen, the way the browser sums its night lamps.
float3 addScreen(float3 scene,float3 extra,constant Frame& f){
    if(max(max(extra.r,extra.g),extra.b)<.0004f)return scene;
    return filmInput(filmDisplay(scene,f)+extra,f);
}
// Soft floodlight box: centre xz, turn, half size, height range. Edges fade over 14 m.
float floodZone(float3 p,float2 centre,float turn,float2 halfSize,float low,float high){
    float2 r=p.xz-centre;float c=cos(turn),s=sin(turn);
    float2 q=abs(float2(r.x*c-r.y*s,r.x*s+r.y*c))-halfSize;
    return (1.f-smoothstep(0.f,14.f,max(q.x,q.y)))*smoothstep(low-3.f,low+2.f,p.y)*(1.f-.45f*smoothstep(low,high,p.y));
}
// The same boxes as browser/duna.wgsl. c is a screen colour.
// lit returns the share of pale-stone light, so wallLights does not add it twice.
float3 floodlights(float3 p,float3 n,float3 c,float glass,thread float& lit){
    float z=floodZone(p,float2(790.,-203.),.138,float2(52.,40.),11.,96.);          // Basilica
    z=max(z,.9f*floodZone(p,float2(341.,1360.),.55,float2(150.,70.),118.,185.));   // Citadella + Liberty Statue
    z=max(z,.75f*floodZone(p,float2(698.,1678.),.117,float2(60.,55.),9.,60.));     // Hotel Gellért
    z=max(z,.75f*floodZone(p,float2(944.,1918.),.659,float2(88.,22.),9.,50.));     // BME
    z=max(z,.75f*floodZone(p,float2(1092.,1443.),.685,float2(78.,40.),9.,42.));    // Corvinus
    z=max(z,.75f*floodZone(p,float2(1120.,1320.),.68,float2(42.,24.),9.,45.));     // Market Hall front
    z=max(z,.70f*floodZone(p,float2(634.,1540.),0.,float2(38.,46.),8.,48.));       // Cave church
    z=max(z,.60f*floodZone(p,float2(-212.2,261.4),.719,float2(22.,156.),20.,80.)); // Castle lower walls + round towers
    lit=z;
    float3 light=c*float3(.86,.60,.31)*z*(.45f+.35f*(1.f-abs(n.y)))*(1.f-.8f*glass);
    float b=floodZone(p,float2(859.4,1473.7),.6513,float2(172.,13.),3.,62.);       // Liberty Bridge
    b=max(b,.8f*floodZone(p,float2(1495.4,2244.),.6175,float2(192.,15.),2.,22.));  // Petőfi Bridge
    b=max(b,floodZone(p,float2(465.,876.),.472,float2(205.,16.),3.,75.));          // Elisabeth Bridge
    b=max(b,floodZone(p,float2(12.,1.),.282,float2(200.,14.),1.,14.)*(1.f-smoothstep(9.f,14.f,p.y))); // Chain Bridge feet
    // Margaret Bridge stone feet: one box for each arm of the elbow.
    float m=floodZone(p,float2(-87.,-1743.2),.029,float2(96.,18.),1.,9.);
    m=max(m,floodZone(p,float2(86.8,-1705.9),-.476,float2(88.,18.),1.,9.));
    b=max(b,m*(1.f-smoothstep(9.f,12.f,p.y)));
    return light+c*float3(.92,.80,.58)*b*.85f*(1.f-.82f*abs(n.y));
}
// Brick, plaster and rock (materials -4 to -6) at about half the brightness. Pale trim
// inside the same boxes is lifted to match. Flat ground stays dark. paint is the
// mesh colour before any texture, as a screen colour.
float3 wallLights(float3 p,float3 n,float3 c,float3 paint,float g,float glass,float lit){
    float w=floodZone(p,float2(892.6,1957.8),.659,float2(70.,100.),9.,45.);        // BME, all wings
    w=max(w,floodZone(p,float2(1112.,1426.5),.685,float2(34.,88.),9.,42.));        // Corvinus, side wings
    w=max(w,floodZone(p,float2(1164.5,1375.),.68,float2(38.,76.),9.,45.));         // Market Hall walls
    w=max(w,floodZone(p,float2(1381.,2708.),.194,float2(58.,80.),9.,45.));         // ELTE North
    w=max(w,floodZone(p,float2(1430.,2965.),.194,float2(55.,60.),9.,45.));         // ELTE South
    w=max(w,floodZone(p,float2(634.,1540.),0.,float2(45.,50.),8.,48.));            // Cave church rock
    if(g< -5.5f) // Gellért cliffs. The hill's grass has the same material, so keep only stone colours.
        w=max(w,floodZone(p,float2(439.,1344.),.55,float2(50.,285.),19.,130.))*smoothstep(-.01f,.025f,paint.r-paint.g);
    return c*float3(.86,.60,.31)*max(0.f,.5f*w-lit)*(.45f+.35f*(1.f-abs(n.y)))*(1.f-smoothstep(.8f,.95f,n.y))*(1.f-.8f*glass);
}
// Pools of light under every street lamp. c is a screen colour.
float3 lampPools(float3 p,float3 n,float3 c,float glass,texture2d<float> lampMap){
    float2 spot=lampMap.sample(linearSampler,(p.xz+float2(3072,3584))/8192.f,level(0)).rg;
    float drop=spot.g*255.f-p.y;
    float pool=spot.r*smoothstep(-.8f,.5f,drop)*exp(-.13f*max(0.f,drop-5.f));
    return pool*(c+.03f)*float3(.86,.60,.35)*(.30f+.70f*max(n.y,0.f))*(1.f-.7f*glass);
}
// The web shadow frame follows the view and fades to an even .86 outside it. Trees
// and grass use the same limit. Buildings keep the longer native shadows.
float canopyShade(float3 p,float sh,constant Frame& f){
    float3 eye=f.eye.xyz,look=f.look.xyz;
    if(f.look.w>.5f){eye.y=-eye.y;look.y=-look.y;}
    float range=f.lens.x,reach=clamp(range*.76f,68.f,2100.f);
    float3 v=p-eye-look*min(range,range>1500.f?1500.f:650.f);
    float2 l=abs(float2(dot(v,f.shadowR.xyz)*3870.f,dot(v,f.shadowU.xyz)*2940.f))/reach;
    return mix(sh,.86f,smoothstep(.863f,1.f,max(l.x,l.y)));
}
struct Leaf {
    float4 pos [[position]];
    float3 p; half3 tint; half3 n;
    float2 uv;
    uint tile [[flat]];
};
struct LeafDepth {
    float4 pos [[position]];
    float2 uv;
    uint tile [[flat]];
};
constexpr sampler leafSample(coord::normalized, filter::linear,mip_filter::linear,address::clamp_to_edge);
float2 twigUV(uint c){
    uint corner=c>>24;
    return float2(corner==1||corner==2?1.f:0.f,corner>=2?1.f:0.f);
}
float3 wind(float3 p,float2 uv,constant Frame& f){
    float t=f.world.x;
    float gust=sin(.185*p.x+.147*p.z-1.34*t)+.50*sin(.78*p.z-.42*p.x-1.78*t);
    float wave=sin(p.y*2.27+2.12*p.x-3.49*t);
    float bend=(.045*gust+.019*wave)*(.94-.59*uv.y)*(1+.92*f.weather.x);
    return p+float3(bend,.32*bend,.53*bend);
}
vertex Leaf leafVS(const device Vertex* v [[buffer(0)]],constant Frame& f [[buffer(1)]], uint i [[vertex_id]]){
    uint c=v[i].color;
    float2 uv=twigUV(c);
    float3 p=wind(v[i].p,uv,f);
    float3 d=p-f.eye.xyz;
    float4 proj=float4(dot(d,f.right.xyz)*f.right.w,dot(d,f.up.xyz)*f.up.w,.25,dot(d,f.look.xyz));
    half3 color=half3((c>>16)&255,(c>>8)&255,c&255)/255.h;
    return {proj,p,color*color,half3(v[i].n),uv,uint(-v[i].glow-20.f)};
}
vertex LeafDepth leafShadowVS(const device Vertex* v [[buffer(0)]],constant Frame& f [[buffer(1)]],uint i [[vertex_id]]){
    float2 uv=twigUV(v[i].color);
    float3 p=f.focus.w>.5?wind(v[i].p,uv,f):float3(v[i].p);
    return {shadowPosition(p,f),uv,uint(-v[i].glow-20.f)};
}
fragment void leafShadowFS(LeafDepth s [[stage_in]],texture2d_array<half> canopy [[texture(3)]]){
    if(canopy.sample(leafSample,s.uv,s.tile).a<.49h)discard_fragment();
}
struct LeafOut {float4 color [[color(0)]]; uint coverage [[sample_mask]];};
fragment LeafOut leafFS(Leaf s [[stage_in]],constant Frame& f [[buffer(1)]],depth2d<float> depth [[texture(1)]],
                        texture2d_array<half> canopy [[texture(3)]],depth2d<float> closeDepth [[texture(4)]],
                        texture2d<float> lampMap [[texture(7)]]){
    // Grazing sprays collapse into long opaque strokes as their mip levels
    // blend together. Let the better-facing shoots behind them show through.
    float2 dx=dfdx(s.uv),dy=dfdy(s.uv);
    float area=abs(dx.x*dy.y-dx.y*dy.x);
    float aspect=2.f*area/max(1.e-12f,dot(dx,dx)+dot(dy,dy));
    float facing=smoothstep(.08f,.55f,aspect);
    float4 tex=float4(canopy.sample(leafSample,s.uv,s.tile,bias(-1.03f+.40f*facing)));
    float coverage=(tex.a+.12f*tex.b)*(.22f+.78f*facing);
    uint mask=15u;
    if(f.focus.w==4.f){
        if(coverage<.23f)discard_fragment();
        mask=coverage<.41f?1u:(coverage<.56f?9u:(coverage<.75f?13u:15u));
    }else if(coverage<.49f)discard_fragment();

    float3 p=s.p,ray=p-f.eye.xyz;
    float dist=max(.02f,length(ray));
    float3 d=ray/dist,n=normalize(float3(s.n));
    float3 channel=saturate(tex.rgb/tex.a);
    float blade=1.f-channel.b;
    // Red holds baked light from the folded blades and overlapping shoots.
    // Preserve indirect skylight deep in the canopy, even below a dark fold.
    float relief=saturate((channel.r-.16f)*1.22f);
    float exposed=relief*(.48f+.52f*relief);
    float warmth=channel.g-.5f;
    float3 base=float3(s.tint)*float3(.306f+.214f*warmth,.325f,.337f-.158f*warmth);
    base=mix(float3(.135f,.093f,.058f),base,blade);
    float scatter=saturate(.73f*dot(n,f.light.xyz)+.27f);
    float sh=canopyShade(p,shadowFactor(p,n,scatter,f,depth,closeDepth),f);
    float cover=noise2(p.xz*.0021f+float2(f.world.x*.005f,3.16f));
    float3 sun=sunRadiance(f)*(1.f-.28f*smoothstep(.47f,.84f,cover)*f.world.z);
    float3 ambient=skyLight(f)*(.65f+.31f*n.y)+float3(.048f,.046f,.018f)*f.world.z;
    float3 lit=base*ambient*(.57f+.78f*relief);

    // Thin leaves transmit warm light toward the eye. A waxy sky reflection
    // is strongest on exposed upper folds. Neither term applies to twigs.
    float forward=saturate(dot(d,f.light.xyz));
    float through=forward*forward*forward*blade*(.78f-.44f*scatter);
    float3 direct=scatter*(.052f+.948f*sh)+float3(1.29f,1.04f,.40f)*through*(.14f+.86f*sh);
    lit+=base*sun*direct*(.23f+1.61f*exposed);
    lit+=float3(.019f,.024f,.028f)*blade*exposed*exposed*scatter*sh*sun;
    float3 leafPaint=mix(sqrt(float3(s.tint))*float3(.97f+.49f*warmth,.93f,.88f-.46f*warmth)*(.39f+.89f*channel.r),
                         float3(.36,.283,.193)*(.62f+.70f*channel.r),channel.b);
    lit=cityLight(leafPaint,n,blade,sh,f);
    float night=cityLamps(f);
    if(night>.01f)lit=addScreen(lit,night*lampPools(p,n,leafPaint,0.f,lampMap),f);
    lit=atmosphere(lit,d,dist,p.y,f);
    return {float4(lit,f.look.w>.5?1:log2(1+dist)),mask};
}

// MAP_FACADES
// Paired colour and relief maps in real units. Coarse levels of the
// mip chain converge on the facade colour and the geometric normal.
constexpr sampler surfaceSample(coord::normalized,filter::linear,mip_filter::linear,address::repeat);
constant float2 repeatSize[12]={
    {6.38,6.38},{3.65,3.65},{3.24,2.64},{4.5,4.5},{3.7,3.7},{5.72,5.72},
    {3.0,3.0},{5.22,5.22},{3.93,3.93},{4.84,4.84},{19.7,19.7},{4.4,4.4}
};
inline void finishSurface(float3 p,float3 view,float dist,uint surface,
                          texture2d_array<half> mats,thread float3& base,thread float3& n,thread float &gloss){
    if(surface==0||surface>12||dist>1180)return;
    uint j=surface-1;
    float3 axis=abs(n.y)>.989f?float3(1,0,0):normalize(float3(n.z,0,-n.x));
    float3 vertical=normalize(cross(n,axis));
    float2 size=repeatSize[j];
    float2 uv=float2(dot(p,axis),-dot(p,vertical))/size;
    if(j==3)uv=float2(uv.y,-uv.x);
    // Use an explicit footprint for discontinuous neighbouring pitches and oblique surfaces.
    float incidence=max(.20f,abs(dot(n,view)));
    float lod=max(0.f,log2(max(1.f,dist*.82f/size.x))-log2(incidence)*.55f);
    float3 grain=float3(mats.sample(surfaceSample,uv,j*2,level(lod)).rgb)*2.f;
    float3 tilt=float3(mats.sample(surfaceSample,uv,j*2+1,level(lod)).rgb)*2.f-1.f;

    float strength=1-smoothstep(440.f,1180.f,dist);
    if(j==0){
        float crust=smoothstep(.37f,.82f,noise2(float2(uv.x*.68,uv.y*.85)));
        strength*=.22+.33*crust;
    }
    // Avoid applying the stone roughness to the glass behind the openings.
    if(j==0||j==1||j==2||j==11)strength*=1.f-.92f*smoothstep(.052f,.14f,gloss);
    if(j==1)strength*=1.35;
    if(j==7)strength*=.73;
    if(j==10)strength*=.42;
    float lightness=dot(grain,float3(.3,.58,.12));
    grain=mix(float3(lightness),grain,.66);
    base*=clamp(1+(grain-1)*strength*1.54,.38,1.58);
    if(j==1||j==2||j==9||j==11||j==0){
        float stains=noise2(uv*float2(3.85,.65));
        float baseFade=1-smoothstep(8.7f,11.6f+.86f*stains,p.y);
        base*=1-strength*(.15*baseFade+.068*stains+.078*smoothstep(.66f,.96f,stains));
    }
    if(j==3)tilt.xy=float2(tilt.y,-tilt.x);
    n=normalize(n+(axis*tilt.x+vertical*tilt.y)*(strength*.62));
    gloss=mix(gloss,.018f,saturate(strength*.54));
}

fragment float4 worldFS(Surface s [[stage_in]],constant Frame& f [[buffer(1)]],constant uint& moving [[buffer(2)]],depth2d<float> depth [[texture(1)]],texture2d<uint> streets [[texture(2)]],depth2d<float> closeDepth [[texture(4)]],texture2d_array<half> mats [[texture(5)]],texture2d_array<half> env [[texture(6)]],texture2d<float> lampMap [[texture(7)]]){
    float3 p=s.p;
    if(p.y<-.03)discard_fragment();
    float3 ray=p-f.eye.xyz;
    float dist=length(ray);
    float3 d=ray/max(.01,dist), n=float3(s.normal);
    if(dot(n,d)>0)n=-n;
    float3 base=float3(s.color);
    // Cars.h marks: paint 24, cabin 24.25, wheels, window pane 25.25.
    float mark=s.glow>=24.f&&s.glow<=25.25f?s.glow:0.f;
    float g=mark>0.f?0.f:s.glow,day=f.world.z, lamps=f.light.w;
    float wet=f.weather.x;
    float3 illumination=float3(0);
    float2 plane=float2(abs(n.x)>.55?p.z:p.x,p.y);
    float2 tile=abs(n.y)>.65?p.xz:plane;
    float gloss=.032, glazing=0;
    uint surface=s.finish&255u;
    float windowKind=0.f;
    // Grass, planting and green paint share the browser's softer sun response.
    float leaf=0;
    float3 screen=sqrt(base);
    if(g>=0.f && g<.75f && screen.g>screen.r*1.22f && screen.g>screen.b*1.26f)leaf=.93f;
    if(mark==0.f && g>=0.f && abs(n.y)<.52f && dist<610.f){
        windowKind=windowMaterial(s.finish>>8,p.y,g);
        if(windowKind>0.f){
            if(windowKind==2.f)illumination+=lamps*float3(.073,.058,.038)*(.48f+base.y*3.f);
            if(windowKind==3.f)illumination+=lamps*float3(.073,.044,.022)*(.21f+base.y*3.f);
            float weight=1.f-smoothstep(400.f,610.f,dist);
            // Retain the cabin gradient and the painted variety of curtain glass.
            float3 transmittance=mix(float3(.008,.014,.019),base,windowKind==1.f?.245f:.41f);
            base=mix(base,transmittance,weight);
            glazing=weight;
            gloss=.009f;
        }
    }
    // The map is stored as 1 metre land-use classes, projected on the actual relief.
    // Blend the four nearest cells, so edges are smooth lines and not stairs.
    float3 ground=0; // share of asphalt, paving and grass, each with its own texture
    if(g < -15.f){
        float2 spot=p.xz+float2(3071.5,3583.5),t=fract(spot);
        int2 corner=int2(floor(spot));
        float pebble=noise2(p.xz*1.94);
        float organic=.46*noise2(p.xz*.019)+.30*noise2(p.xz*.11)+.24*noise2(p.xz*.42);
        float3 lawn=mix(float3(.017,.051,.023),float3(.161,.267,.064),organic);
        lawn*=.85+.27*pebble;
        // Ground high up on the Buda side becomes grass.
        float hill=.8f*smoothstep(28.f,60.f,p.y)*(1.f-smoothstep(-900.f,-500.f,p.x));
        base=0;gloss=0;surface=0;
        for(int k=0;k<4;k++){
            int2 o=int2(k&1,k>>1);
            uint cat=streets.read(uint2(clamp(corner+o,int2(0),int2(8191)))).r;
            float w=(o.x?t.x:1.f-t.x)*(o.y?t.y:1.f-t.y);
            float3 paint=lawn;
            float grass=cat==0||cat==2?1.f:0.f;
            bool road=cat==4||cat==5;
            if(cat==1){paint=mix(mix(float3(.166,.155,.126),float3(.35,.293,.234),organic),lawn,hill);grass=hill;}
            if(cat==3)paint=float3(.29,.258,.216)*(.79+.26*pebble);
            if(road)paint=float3(.115,.12,.135)*(.82+.21*pebble);
            if(cat==6)paint=float3(.21,.188,.148);
            if(cat==7)paint=float3(.028,.137,.146);
            // The fine vector ribbons handle kerbs and lane paint at street level.
            if(cat>0 && cat!=7 && cat!=2 && p.y<9.4f)paint=mix(float3(.222,.208,.185)*(.81+.28*pebble),paint,smoothstep(110.f,460.f,dist));
            base+=w*paint;leaf+=w*.65f*grass;gloss+=w*(road?.12f:.032f);
            ground+=w*(road?float3(1,0,0):cat==7?float3(0):float3(0,1.f-grass,grass));
        }
        if(distance(p.xz,float2(-602,-385))<114.f)base=lawn;
        if(distance(p.xz,float2(-142,298))<141.f)base=lawn;
    } else if(((g<-.5 && g>-3.5)||(g< -7.5 && g> -10.5)) && abs(n.y)<.45)
        facade(p,n,g,lamps,d,dist,base,illumination,gloss,glazing);
    if(g< -10.5f && g> -14.5f && dist<335.f){
        float fade=1.f-smoothstep(55.f,335.f,dist);
        float aggregate=noise2(p.xz*9.8)-.5f;
        float tar=noise2(p.xz*float2(.73,.24))-.5f;
        if(g> -11.5f){
            float seam=smoothstep(.46f,.496f,abs(fract(p.x*.32f+p.z*.042f+tar*.038f)-.5f));
            base*=1.f+fade*(.12f*aggregate+.11f*tar-.067f*seam);
            gloss=.052f+.17f*wet;
        }else if(g< -12.5f && g> -13.5f){
            float wear=smoothstep(.18f,.43f,aggregate+.34f*tar);
            base*=1.f-fade*(.41f*wear+.085f*tar);
            gloss=.029f;
        }else if(g< -13.5f){base*=1.f+fade*.27f*aggregate;gloss=.11f;}
    }
    if(g< -5.5 && g> -7.5)base*=.68+.47*noise2(tile*.14);
    if(g>=0 && dist<740){
        float fine=noise2(tile*4.12), vein=noise2(tile*.66);
        base*=.885+.122*fine+.101*vein;
    }
    float3 shapeNormal=n;
    if(g< -15.f && f.look.w<.5f){
        constexpr uint texture[3]={6,7,8};
        float3 mixed=base*(1.f-ground.x-ground.y-ground.z),relief=n*(1.f-ground.x-ground.y-ground.z);
        float polish=gloss;
        for(int k=0;k<3;k++)if(ground[k]>.004f){
            float3 b=base,m=n;float shine=gloss;
            finishSurface(p,d,dist,texture[k],mats,b,m,shine);
            mixed+=ground[k]*b;relief+=ground[k]*m;polish=min(polish,mix(gloss,shine,ground[k]));
        }
        base=mixed;n=normalize(relief);gloss=polish;
    }
    // Share of the surface that shows dirt and damp, one or none away from the ground.
    float paved=g< -15.f?ground.x+ground.y:(surface==6||surface==7?1.f:0.f);
    if(surface>0 && f.look.w<.5){
        float protect=max(gloss,glazing*.165f);
        if(g<-.5 && g>-3.5 && max(max(base.x,base.y),base.z)<.14)protect=.165;
        finishSurface(p,d,dist,surface,mats,base,n,protect);
        gloss=min(gloss,protect);
    }
    float direct=saturate(dot(n,f.light.xyz));
    float sh=shadowFactor(p,shapeNormal,direct,f,depth,closeDepth);
    if(ground.z>0.f)sh=mix(sh,canopyShade(p,sh,f),ground.z);
    float skyView=.74+.26*n.y;
    float3 ambient=skyLight(f)*skyView;
    // Less sky reaches a sheltered wall near the pavement than an exposed roof.
    float shelter=(1-smoothstep(9.f,26.f,p.y))*(1-saturate(shapeNormal.y));
    ambient*=1-.21*day*shelter*(1-.41*sh);
    float3 bounce=day*float3(.064,.043,.022)*saturate(1.f-n.y);
    float3 sunLight=sunRadiance(f);
    // Slow bands of cloud shadow break up districts on the distant hills.
    float cover=noise2(p.xz*.0021+float2(f.world.x*.005,3.16));
    float gap=1-.28*smoothstep(.47,.84,cover)*day;
    if((g== -5.f||g== -5.25f) && p.y<9.02f && abs(shapeNormal.y)<.5f){
        // Irregular limestone courses, run-off under the coping and the
        // dark zone where the stone stays damp between changes of river level.
        float q=p.z+.17f*p.x;
        float row=floor(p.y*2.3f);
        float2 grid=float2(.92f*q+.5f*row,2.3f*p.y);
        float2 joint=abs(fract(grid)-.5f);
        float seam=smoothstep(.44f,.497f,max(joint.x,joint.y));
        float cap=1-smoothstep(4.08f,4.68f,p.y);
        float run=noise2(float2(.93f*q,p.y*.11f));
        float wetline=smoothstep(.21f,.70f,p.y-.18f*run);
        float patches=noise2(float2(q*.089f,.39f*p.y));
        float detail=1-smoothstep(55.f,343.f,dist);
        base*=.79f+.27f*patches+.09f*run+(.23f*(hash2(floor(grid))-.5f)-.39f*seam)*detail;
        if(p.y<4.7f){
            base*=mix(float3(.40,.50,.48),float3(1),wetline);
            base*=1-.27f*(1-cap)*run;
            base*=1-.18f*exp(-abs(p.y-1.41f)*7.f);
        }
    }
    float3 col=base*(ambient+bounce+sunLight*direct*(.014+.986*sh)*gap);
    col=cityLight(sqrt(base),n,leaf,sh,f);
    if(n.y>.92f && p.y<13.f && paved>0.f){
        float patches=noise2(p.xz*.26f);
        float dirt=noise2(p.xz*.055f+.53f*patches);
        col*=mix(1.f,.74f+.24f*patches+.26f*dirt,paved);
        float grazing=1-saturate(-dot(d,n));
        float film=.021f+.14f*pow(grazing,5.f);
        col+=paved*skyLight(f)*film*(.31f+.60f*sh)*(.68+wet)*(.66f+.63f*dirt);
    }
    if(g==0 && p.y<9.3 && p.y>4.4 && n.y>.94 && base.b>=.56*base.r)col*=.85;
    if(g>=0 && p.y>8 && g<.55 && base.g>base.r*1.49 && base.g>base.b*1.56)
        col=mix(col,float3(dot(col,float3(.24,.63,.13))),.17);
    float3 halfv=normalize(f.light.xyz-d);
    float spec=pow(saturate(dot(n,halfv)),37.f);
    col+=spec*gloss*sh*(.61+wet*2)*sunLight;
    // Window reflection belongs to the environment and persists even when
    // the wall faces away from the sun. Muntins and stone reveals exclude it.
    if(glazing>.02f && dist<520.f && f.look.w<.5f){
        float3 reflection=windowView(p,shapeNormal,d,windowKind,dist,f,env);
        float3 glass=col*(1.f-.74f*day*direct*sh)+reflection*(1.f-.42f*wet);
        col=mix(col,glass,glazing*(1.f-smoothstep(350.f,520.f,dist)));
    }
    if(g>0){
        float damp=(g<.81 && p.y>12.5)?.57:1.;
        illumination+=mix(base,sqrt(base),.24)*g*lamps*1.02*damp;
    }
    // Night-time architectural wash. Narrow upward beams between the main buttresses.
    if(g>=0 && p.y>8){
        float2 rail=p.xz-float2(175,-900.5);
        float2 castle=p.xz-float2(-308.9,330.1);
        float2 link=p.xz-float2(12,1);
        float parliament=(abs(dot(rail,float2(-.1112,.9938)))<140 && abs(dot(rail,float2(.9938,.1112)))<78)?1:0;
        float palace=floodZone(p,float2(-308.9,330.1),.719,float2(106.,169.),47.,1000.); // soft edges, no dimming with height
        float bridge=(abs(dot(link,float2(.278,.96)))<13 && length(link)<205)?1:0;
        if(lamps>.01f && p.x< -471.f && p.y>29.f && g<.8f){
            float2 hb=p.xz-float2(-697.f,-337.79f);
            float2 wall=float2(dot(hb,float2(.904752f,-.42594f))-65.f,dot(hb,float2(.42594f,.904752f))+4.f);
            if(abs(wall.y)<83.f && wall.x> -99.f && wall.x<51.f){
                float reveal=.29f+.71f*pow(abs(cos(wall.y*.361f+p.y*.013f)),4.f);
                float fade=exp(-max(0.f,p.y-67.f)*.015f)*smoothstep(29.f,47.f,p.y);
                col+=lamps*base*float3(1.29f,.718f,.268f)*(.23f+.79f*reveal)*fade*(1.f-.78f*abs(n.y));
            }
        }
        float uplight=parliament+palace*.86+bridge*.48;
        float beam=.47+.53*pow(abs(cos((palace>0?dot(castle,float2(.659,.7525)):dot(rail,float2(-.1112,.9938)))*.294)),4.f);
        float wash=exp(-max(0.f,p.y-(parliament>0?15.f:63.f))*.014f);
        col+=lamps*base*gold*uplight*(.12+beam*.74)*wash*(1-.81*abs(n.y));
    }
    if(length(p.xz-float2(1493,228))<23 || length(p.xz-float2(1461.6,2489.7))<20){
        float3 local=p-(p.z<1000?float3(1493,10,228):float3(1461.6,10,2489.7));
        // Low amber fill from the bar and cool backlight on shoulders and hair.
        float rim=pow(saturate(1-abs(dot(shapeNormal,d))),2.f);
        float3 wash=float3(.23,.085,.042)+float3(.16,.12,.24)*rim;
        col+=lamps*base*wash*saturate(1.f-abs(local.y)*.135f);
        float3 a=local-float3(4*sin(f.world.x*.7),3,6), b=local-float3(-4,2,9);
        col+=lamps*base*(float3(1.82,.04,.22)*exp(-.024*dot(a,a))+float3(.22,.31,1.62)*exp(-.018*dot(b,b)));
    }
    if((mark==24.f||mark==24.25f||mark==25.25f)&&f.look.w<.5f){
        // Sky and a dark row of houses in the paint and in the car windows.
        float3 pane=mark==24.f?n:normalize(float3(-d.x,.4f,-d.z)),r=reflect(d,pane);
        float coat=.08f+.68f*pow(1.f-saturate(-dot(d,pane)),4.f);
        float roofs=.09f+.15f*noise2(r.xz*3.1f+p.xz*.021f);
        float3 above=min(sky(normalize(float3(r.x,max(r.y,.03f),r.z)),f,false,env),float3(1.6f));
        float3 street=float3(.12f,.11f,.095f)*(.06f+day);
        col=mix(mark==24.f?col:col*.5f,mix(street,above,smoothstep(roofs-.06f,roofs+.07f,r.y)),coat);
    }
    if(lamps>.01f)for(int i=0;i<8;i++){
        float3 v=p-f.cars[i].xyz;
        if(dot(v.xz,v.xz)>900.f||abs(v.y)>2.5f)continue;
        float2 way=float2(sin(f.cars[i].w),cos(f.cars[i].w));
        float ahead=dot(v.xz,way)-1.95f;
        if(ahead<0.f)continue;
        float side=(abs(dot(v.xz,float2(way.y,-way.x))+.03f*ahead)-.52f)/(.5f+.135f*ahead);
        float reach=1.55f*smoothstep(-.3f,1.9f,ahead)*exp(-.095f*ahead)*(1.f-smoothstep(15.f,26.f,ahead));
        float low=1.f-smoothstep(.3f,.75f+.02f*ahead,v.y);
        col+=lamps*reach*low*exp(-side*side)*max(0.f,max(.8f*n.y,-dot(n.xz,way)))*(.004f+.9f*base)*float3(1.f,.95f,.82f);
    }
    col+=illumination;
    float night=cityLamps(f);
    if(night>.01f){
        float3 extra=0;
        float lit=0;
        // Trams, buses and boats carry their own lights through the boxes.
        if(!moving && g>-.5f && g<.8f)extra+=night*floodlights(p,n,sqrt(base),glazing,lit);
        if(!moving && g> -6.5f && g<.8f && (g< -3.5f||g>-.5f))extra+=night*wallLights(p,n,sqrt(base),screen,g,glazing,lit);
        extra+=night*lampPools(p,n,sqrt(base),glazing,lampMap);
        if(g< -4.5f && g> -5.5f)extra+=night*float3(1.,.685,.312)*.035f; // quay walls
        col=addScreen(col,extra,f);
    }
    if(wet>.01&&n.y>.9&&p.y<12&&abs(p.x)>188){
        float puddle=smoothstep(.4,.68,noise2(p.xz*.35));
        col=mix(col,col*.53+air(d,f)*.38,wet*puddle);
    }
    col=atmosphere(col,d,dist,p.y,f);
    return float4(col,f.look.w>.5?1:log2(1+dist));
}
fragment float4 riverFS(Pixel in [[stage_in]],constant Frame& f [[buffer(1)]],texture2d<float> mirror [[texture(0)]],
                        depth2d<float> depth [[texture(1)]],depth2d<float> closeDepth [[texture(4)]],texture2d_array<half> env [[texture(6)]]) {
    float2 st=in.uv;
    float2 screen=st*float2(2,-2)+float2(-1,1);
    float3 d=normalize(f.look.xyz+screen.x*f.right.xyz/f.right.w+screen.y*f.up.xyz/f.up.w);
    if(d.y>=-.0001)return float4(sky(d,f,true,env),1);
    float mu=-d.y,dist=f.eye.y/mu;
    if(dist>7000)return float4(sky(d,f,false,env),1);
    float2 xz=f.eye.xz+dist*d.xz;
    float t=f.world.x, rain=f.weather.x, day=f.world.z;
    // Integrate short waves out as a pixel covers more of the surface.
    // Keep broad patches of current visible from the bridges and hills.
    float span=2.f*dist/(f.up.w*f.weather.z);
    float footprint=span/max(mu,.012f);
    float fine=1-smoothstep(.052f,.29f,footprint);
    float chop=1-smoothstep(.23f,1.23f,footprint);
    float swell=1-smoothstep(1.16f,5.2f,footprint);
    float roll=1-smoothstep(4.f,19.f,footprint);
    float2 p=xz-float2(.18,1.06)*t;
    float drift=(noise2(float2(.042*p.x-.009*p.y,.015*p.y+.005*p.x))-.5)
                 *(1-smoothstep(12.f,42.f,footprint));
    float run=(noise2(float2(.078*p.x+.034*p.y,.125*p.y-.069*p.x-.19*t)+drift)-.5)*roll;
    float a=(noise2(float2(.184*p.x+.092*p.y,.34*p.y-.216*p.x)+drift*1.8+run*.71)-.5)*swell;
    float b=(noise2(float2(.47*p.x-.27*p.y,.61*p.x+1.12*p.y+.49*t)+a*1.03)-.5)*chop;
    float c=(noise2(float2(1.72*p.x+.56*p.y,3.67*p.y-1.31*p.x-.74*t)+b*.61)-.5)*fine;
    // Short wind crests cross the current. Modulate the phase with the
    // slower eddies to break the long ridges into moving patches.
    float wind=(noise2(float2(1.27*p.x-.78*p.y-.66*t,.22*p.x+.38*p.y)+a*.83)-.5)*chop;
    float ridge=sin(4.61*p.x-3.38*p.y-3.01*t+6.2*wind+2.3*a)
                *(1-smoothstep(.12f,.57f,footprint));

    // Divergent waves originate at the bow. The churned trail starts at
    // the transom, independent of the crests so crossing wakes can add.
    float2 wave=0;
    float foam=0;
    for(int i=0;i<7;i++){
        float4 q=f.wake[i];
        float2 v=xz-q.xy;
        if(dot(v,v)>42025.f)continue;
        float2 heading=float2(sin(q.z),cos(q.z));
        float2 side=float2(heading.y,-heading.x);
        float back=.46*q.w-dot(v,heading), across=dot(v,side);
        if(back>0 && back<192 && abs(across)<72){
            float decay=exp(-back*.015)*smoothstep(0.f,3.f,back)*(1-smoothstep(138.f,192.f,back));
            float edge=abs(across)-.302*back-.029*q.w+.62*a+.24*b;
            float arm=decay*exp(-abs(edge+1.3)*.36);
            float crest=sin(2.53*edge+.064*back+.71*t)*chop;
            wave+=arm*(.61*crest+.28)*(side*sign(across)+.302*heading);
            float aft=back-.94*q.w;
            float width=.082*q.w+.086*max(0.f,aft);
            float wash=exp(-max(0.f,aft)*.028)*smoothstep(-1.5f,1.f,aft)
                       *(1-smoothstep(.14f,1.19f,abs(across+.61*a)/width));
            foam+=arm*(.34+.31*crest)+wash*(.64+.45*b);
        }
    }
    float2 slope=float2(.72*run+.75*a-.54*b+.65*c+.81*wind,
                         .33*run+.58*a+.98*b+.87*c-.59*wind);
    slope+=float2(.159,-.116)*ridge;
    slope*=1+.53*drift+.36*rain;
    slope+=wave+foam*float2(c,b);
    float3 n=normalize(float3(.158*slope.x,1,.158*slope.y));
    float3 r=reflect(d,n);
    float facing=saturate(-dot(d,n));
    float sh=1;
    if(day>.07 && dist<2700)
        sh=shadowFactor(float3(xz.x,.08,xz.y),float3(0,1,0),max(.01f,f.light.y),f,depth,closeDepth);

    // Reproject the tilted reflection into the mirrored camera. At grazing
    // angles this turns even cross-channel chop into mostly vertical shifts.
    float3 delta=float3(r.x,-r.y,r.z)-d;
    float2 shift=float2(dot(delta,f.right.xyz)*f.right.w,dot(delta,f.up.xyz)*f.up.w)
                 -screen*dot(delta,f.look.xyz);
    float2 bend=shift*float2(.060,-.104)*(1+.34*f.light.w);
    bend*=rsqrt(1+dot(bend,bend)*360.f);
    // Unresolved slopes spread the far bank and stretch lamps at night.
    float2 blur=float2(.00064,.0018+.0043*(1-chop)+.002*rain+.0028*f.light.w);
    float2 uv=st+bend;
    float4 ref=.48*mirror.sample(linearSampler,uv)
              +.26*(mirror.sample(linearSampler,uv-blur)+mirror.sample(linearSampler,uv+blur));
    if(f.light.w>.05){
        float4 streak=.5*(mirror.sample(linearSampler,uv-2.7*blur)+mirror.sample(linearSampler,uv+2.7*blur));
        ref=mix(ref,streak,.24*f.light.w);
    }
    float openSky=saturate(1-ref.a);

    // Exclude the solar disc here. Its energy is spread over the residual
    // slope distribution below, so a distant glint cannot snap on and off.
    float3 haze=air(r,f);
    float3 high=mix(float3(.002,.005,.019),float3(.034,.197,.461),day);
    high=mix(high,float3(.019,.051,.139)+day*float3(.08,.125,.177),f.world.w);
    high=mix(high,skyLight(f)*.43,.91*rain);
    float3 skyColor=mix(high,haze,exp(-4.85*max(.0f,r.y)));
    if(openSky>.01f && day+f.world.w>.08f){
        float3 patch=dome(r,f,env,4.2f+1.5f*(1.f-fine));
        skyColor=mix(skyColor,patch,(.51f+.23f*smoothstep(0.f,.45f,r.y))*(1-rain));
    }
    float3 reflected=ref.rgb+skyColor*openSky;
    reflected*=mix(float3(1),float3(.75,.88,.96),day*(1-.83*f.world.w));
    // Silt moves with the slower current. In shade, cooler skylight still
    // reaches the water under a bridge but the direct green scatter falls.
    float3 body=mix(float3(.002,.006,.012),float3(.028,.085,.075),day);
    body+=float3(.031,.027,-.009)*day*drift;
    body*=1+.23*run+.22*a+.14*b+.10*c-.22*rain;
    body*=1-day*(1-sh)*float3(.64,.55,.43);
    float grazing=1-facing;
    float reflection=.046+.545*grazing*grazing*grazing*grazing+.085*f.light.w;
    reflection*=1+.14*run+.11*wind;
    float3 col=mix(body,reflected,reflection);
    float align=saturate(dot(r,f.light.xyz));
    float3 sunColor=mix(float3(1,.397,.108),float3(1,.889,.68),smoothstep(.0,.35,f.light.y));
    float sharpness=155+315*swell+540*chop+610*fine;
    float glint=.28*pow(align,67.f)+(.0038*sharpness)*pow(align,sharpness);
    col+=sunColor*glint*openSky*sh*smoothstep(-.045,.044,f.light.y)*(1-.985*rain);
    float3 froth=skyLight(f)*.69+sunRadiance(f)*(.65*sh*saturate(f.light.y));
    col=mix(col,froth,saturate(foam*(.78+.64*a+.91*b+1.16*c+.26*ridge)));
    col=atmosphere(col,d,dist,0,f);
    if(dist>3650)col=mix(col,sky(d,f,false,env),smoothstep(3650.f,7000.f,dist));
    return float4(col,1);
}

fragment float4 blurFS(Pixel in [[stage_in]],texture2d<float> img [[texture(0)]]){
    float2 px=1./float2(img.get_width(),img.get_height());
    float3 b=0;
    for(int j=-1;j<=1;j++)for(int k=-1;k<=1;k++){
        float3 c=img.sample(linearSampler,in.uv+float2(j,k)*px*1.51).rgb;
        b+=max(float3(0),c-.63);
    }
    return float4(b/9.,1);
}
fragment float4 finishFS(Pixel in [[stage_in]],constant Frame& f [[buffer(1)]],
    texture2d<float> img [[texture(0)]],texture2d<float> blur [[texture(1)]]){
    float2 uv=in.uv;
    float2 dp=1./float2(blur.get_width(),blur.get_height());
    float4 sample0=img.sample(linearSampler,uv);
    float3 col=sample0.rgb;
    // Signed slope pairs reject a smooth plane, including a slanted roof.
    // A closer sample blocks light only across a limited depth interval.
    if(sample0.a>1.06f && sample0.a<10.9f){
        float z=sample0.a;
        float distance=exp2(z)-1;
        float occ=0;
        constexpr float2 axes[4]={{1,0},{.7071,.7071},{0,1},{-.7071,.7071}};
        float pixels=clamp(110.f/(distance+9.f),.93f,5.7f)*f.weather.z/1080.f;
        float2 frame=1.f/f.weather.yz;
        for(int k=0;k<2;++k){
            float radius=(k==0?1.21f:4.08f)*pixels;
            float slope=1.4427f*2.f*radius/(f.weather.z*f.up.w);
            float falloff=1.f/(slope*7.6f+.001f);
            for(int j=0;j<4;++j){
                float2 dir=axes[j];
                if(k)dir=float2(.924*dir.x-.383*dir.y,.383*dir.x+.924*dir.y);
                float2 delta=frame*radius*dir;
                float2 q=z-float2(img.sample(linearSampler,uv+delta).a,img.sample(linearSampler,uv-delta).a);
                float2 c=q*rsqrt(q*q+slope*slope);
                float2 rangeWeight=saturate(1.f-abs(q)*falloff);
                float block=max(0.f,dot(c,rangeWeight)-.073f);
                occ+=block*(k==0?.076f:.072f);
            }
        }
        col*=1.f-min(.61f,occ)*(1.f-smoothstep(8.6f,10.9f,z));
    }

    // Lens blur uses optical distance. Depth-gated taps preserve fine silhouettes.
    if(f.lens.y>.01f){
        float depth=sample0.a<1.045 ? 18000.f : exp2(sample0.a)-1;
        float radius=min(1.85f,abs(1-f.lens.x/max(depth,.1f)))*f.lens.y;
        if(radius>.38f){
            float2 scale=radius*float2(1.f/f.weather.y,1.f/f.weather.z)*f.weather.z/1080.f;
            float3 acc=col*2.f;
            float count=2.f;
            for(int j=0;j<20;j++){
                float ang=2.39996323f*j;
                float2 d=float2(cos(ang),sin(ang))*sqrt((j+.5f)/20.f);
                float4 tap=img.sample(linearSampler,uv+scale*d);
                float dep=tap.a<1.045f?18000.f:exp2(tap.a)-1;
                float w=smoothstep(.70f,.94f,dep/max(depth,.01f));
                acc+=tap.rgb*w;
                count+=w;
            }
            col=mix(col,acc/count,smoothstep(.38f,1.f,radius));
        }
    }
    float3 bloom=0;
    for(int k=-2;k<=2;k++)for(int j=-2;j<=2;j++){
        float2 v=float2(j,k);
        bloom+=blur.sample(linearSampler,uv+dp*v*1.32).rgb*(.036*exp(-dot(v,v)*.34));
    }
    col+=bloom*mix(.52,.19,f.world.z);
    // Subtle warm halation around streetlights, plus a longer horizontal falloff.
    if(f.light.w>.06f){
        float3 haze=0;
        for(int j=0;j<8;j++){
            float2 offset=float2(1.65f,.19f)*dp*(j+1)*f.weather.z/1380.f;
            haze+=(blur.sample(linearSampler,uv+offset).rgb+blur.sample(linearSampler,uv-offset).rgb)*(.028f*exp(-.2f*j));
        }
        col+=haze*float3(.94,.59,.35)*f.light.w;
    }
    // Veiling light falls away when buildings or the tree canopy obscure
    // the sun. The alpha channel distinguishes sky from projected geometry.
    float sunZ=dot(f.look.xyz,f.light.xyz);
    if(sunZ>.49f && f.light.y>-.04f && f.weather.x<.99f){
        float2 center=.5f+float2(.5f,-.5f)*float2(f.right.w*dot(f.light.xyz,f.right.xyz),f.up.w*dot(f.light.xyz,f.up.xyz))/sunZ;
        if(all(center>0.f)&&all(center<1.f)){
            float2 offset=(uv-center)*float2(f.weather.y/f.weather.z,1);
            float radius=length(offset);
            float2 around=float2(.003f,.005f);
            float vis=0.f;
            for(int j=0;j<4;++j){
                float4 p=img.sample(linearSampler,center+around*float2((j&1)?1.f:-1.f,j>1?1.f:-1.f));
                vis+=.25f*saturate(1.2f-p.a*.2f)*smoothstep(1.12f,2.1f,p.x);
            }
            float streak=abs(cos(4*atan2(offset.y,offset.x)));
            float halo=.126f*exp(-5.f*radius)+.23f*exp(-23.f*radius);
            float rays=pow(streak,64.f)*.25f*exp(-18.f*radius);
            col+=float3(1,.72,.42)*(halo+rays)*vis*(1-f.weather.x);
        }
    }

    if(f.weather.x>.001){
        float2 u=float2(uv.x*1.78+uv.y*.068,uv.y);
        float streaks=0;
        for(int j=0;j<3;j++){
            float2 p=u*float2(184,8)*(1.+.52*j);
            p.y-=f.world.x*(8.3+1.1*j);
            p.y+=hash2(float2(floor(p.x),j))*11;
            float h=hash2(floor(p));
            streaks+=(1.-smoothstep(.005,.094,abs(fract(p.x)-.5)))*(1.-smoothstep(.03,.26,abs(fract(p.y)-.5)))*smoothstep(.68,.88,h);
        }
        col+=float3(.62,.74,.81)*streaks*f.weather.x*.21;
    }
    float2 edge=uv-.5;
    col*=1.-.515*dot(edge,edge);
    // A soft shoulder based on luminance keeps oxide red, green copper and
    // yellow enamel distinct even in sun. Ease bright highlights towards white.
    col=max(float3(0),col*mix(1.015,.735,f.world.z));
    float luma=dot(col,float3(.2126,.7152,.0722));
    float curve=luma*(2.24*luma+.096)/(luma*(2.20*luma+.69)+.156);
    float3 graded=mix(float3(luma),col,1.005-.081*smoothstep(.36,1.4,luma));
    col=max(float3(0),graded*(curve/max(luma,.000012)));
    float peak=max(max(col.r,col.g),col.b);
    // Compress peaks with one gain for the three channels to retain the hue
    // of the yellow trams and red roofs. Only true glare drifts to white.
    if(peak>.80){
        float high=.80+.20*(1-exp((.80-peak)*5.));
        col*=high/peak;
        col=mix(col,float3(high),.67*smoothstep(1.17,4.20,luma));
    }
    col=pow(saturate(col),float3(.465));
    // A warm shoulder, a cooler toe and fine moving grain before downsampling.
    float signal=dot(col,float3(.2126,.7152,.0722));
    float3 tint=mix(float3(-.014,.005,.016),float3(.027,.009,-.011),smoothstep(.18,.77,signal));
    col=col*(1.f+.071*(1.f-signal))-.022+tint*.9f;
    col=col*.972f+.018f;
    col+=.017*(hash2(floor(in.pos.xy)+floor(f.world.x*24)*.73)-.5);
    // Colour negative inspired print curve. Let shadows keep their blues.
    float v=dot(col,float3(.22,.69,.09));
    float shade=smoothstep(.0,.33,v)*(1.-smoothstep(.3,.6,v));
    col=mix(float3(v),col,1.13f);
    col=(col-.41)*1.053+.419+shade*float3(-.014f,.011f,.018f);
    col+=smoothstep(.61,.89,v)*float3(.016,.005,-.007);
    float l=dot(col,float3(.21,.72,.07));
    float blue=(1.f-f.world.z)*smoothstep(.015f,.23f,l)*(1.f-smoothstep(.3f,.8f,l));
    float amber=smoothstep(.35f,.77f,l)*saturate(1.75f*(col.r-col.b));
    col+=blue*float3(-.022,.008,.035)+amber*float3(.028,.009,-.033);
    col=mix(float3(l),col,1.065f);
    col=(col-.32f)*1.043f+.319f;
    float matte=f.eye.w>.5f ? 1.-smoothstep(1.01f,7.f,sample0.a) : 1.f;
    return float4(saturate(col),matte);
}
