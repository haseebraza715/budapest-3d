// WGSL sources for this scene. Constants are shared with webgpu.js.
const wgsl = `// All matrices are orthonormal frames. Angles point east of north.
struct World {
 eye:vec4f, right:vec4f, up:vec4f, look:vec4f, sun:vec4f, air:vec4f,
 screen:vec4f, focus:vec4f, light:vec4f, i:vec4f, j:vec4f, counts:vec4f, actor:array<vec4f,64>
};
@group(0) @binding(0) var<uniform> f:World;
@group(0) @binding(1) var filt:sampler;
@group(0) @binding(2) var grove:texture_2d<f32>;
@group(0) @binding(3) var roads:texture_2d<f32>;
@group(0) @binding(4) var midday:texture_2d<f32>;
@group(0) @binding(5) var sunset:texture_2d<f32>;
@group(0) @binding(6) var materials:texture_2d_array<f32>;
@group(0) @binding(7) var stone:sampler;
@group(1) @binding(0) var depthMap:texture_depth_2d;
@group(1) @binding(1) var testDepth:sampler_comparison;
@group(2) @binding(0) var reflected:texture_2d<f32>;
const pi=3.141592654;
const amber=vec3f(1.,.685,.312);
fn rand(st:vec2f)->f32{
 var p=fract(vec3f(st.xyx)*vec3f(.1031,.1030,.0973));
 p+=dot(p,p.yzx+33.33);
 return fract((p.x+p.y)*p.z);
}
fn noise(t:vec2f)->f32{
 let x=floor(t);let p=fract(t);let a=p*p*(3.-2.*p);
 return mix(mix(rand(x),rand(x+vec2f(1,0)),a.x),mix(rand(x+vec2f(0,1)),rand(x+1.),a.x),a.y);
}
fn day()->f32{return smoothstep(-.127,.182,f.sun.y);}
fn dusk()->f32{return smoothstep(-.23,-.042,f.sun.y)*(1.-smoothstep(.015,.28,f.sun.y));}
fn lamps()->f32{return 1.-smoothstep(-.077,.046,f.sun.y);}
fn haze(d:vec3f)->vec3f{
 let glow=pow(saturate(.5+.5*dot(d,f.sun.xyz)),4.);
 var c=mix(vec3f(.045,.080,.164),vec3f(.702,.836,.915),day());
 let gild=mix(vec3f(.803,.616,.616),vec3f(1.3,.788,.45),glow);
 c=mix(c,gild,dusk()*.84*smoothstep(-.198,-.028,f.sun.y));
 c+=vec3f(.25,.15,.06)*day()*glow;
 return mix(c,mix(vec3f(.11,.14,.205),vec3f(.734,.763,.771),day()),f.air.z*.88)+f.sun.w*.31;
}
fn sky(d:vec3f)->vec3f{
 let s=f.sun.xyz;
 let cosine=saturate(dot(d,s));
 let e=s.y;
 let h=max(d.y,0.);
 let a=atan2(d.x*s.z-d.z*s.x,dot(d.xz,s.xz)+.000001)/(2.*pi);
 let p=atan2(h*min(2.6,1.48*sqrt(max(.001,1.-e*e))/max(e,.15)),max(.0001,length(d.xz)));
 let drift=f.eye.w*.00036;
 let uv=vec2f(.88135+a+drift,.893*(1.-p*.63662));
 let y=asin(min(.9999,h))+.47*(.0706-clamp(e,-.05,.19))*(1.-h);
 let uv2=vec2f(.6012+a+drift,1.-y*.63662);
 let blue=textureSampleLevel(midday,filt,uv,0.).rgb;
 let red=textureSampleLevel(sunset,filt,uv2,0.).rgb;
 let horizon=haze(d);
 let gold=pow(cosine,16.);
 let full=smoothstep(.055,.345,e);
 let raw=mix(red*vec3f(1.24,.99,1.03),blue*vec3f(1.37,1.5,1.56),full);
 var c=mix(vec3f(.027,.046,.103)+red*vec3f(.062,.09,.145),raw,smoothstep(-.192,.123,e));
 c+=dusk()*vec3f(.265,.096,.044)*(gold+.46)*(1.-h);
 // The upper sky stays blue while the last pink light retreats to the horizon.
 c+=vec3f(-.018,.048,.106)*smoothstep(-.235,-.147,e)*(1.-smoothstep(-.11,.01,e));
 c=mix(c,horizon,.91*exp(-h*10.5));
 let wisps=noise(d.xz/(h+.052)*1.35+vec2f(f.eye.w*.006,.1));
 let heavier=mix(vec3f(.05,.07,.115),vec3f(.46,.515,.55),day())*(.52+.86*wisps+.34*blue.r);
 c=mix(c,heavier,f.air.z*.81);
 c=mix(c,horizon,f.air.y*.61);
 let disk=mix(vec3f(1.,.59,.32),vec3f(1.,.96,.854),smoothstep(.015,.27,e));
 let beam=smoothstep(-.044,.009,e)*(1.-f.air.z*.97);
 c+=disk*beam*(.16*gold+.235*pow(cosine,220.)+.42*pow(cosine,2410.)+.71*smoothstep(.999946,.999975,cosine));
 let stars=d.xz*495./(h+.24);
 let star=smoothstep(.9974,1.,rand(floor(stars)))*exp(-19.*dot(fract(stars)-.5,fract(stars)-.5));
 let moon=dot(d,normalize(vec3f(-s.x,.32,-s.z)));
 let dark=(1.-smoothstep(-.23,-.07,e))*(1.-f.air.z);
 c+=vec3f(.77,.85,1.)*dark*(star*.89*smoothstep(.01,.24,h)+.59*smoothstep(.99991,.99995,moon)+.17*pow(max(0.,moon),1000.));
 return c+vec3f(.62,.73,1.)*f.sun.w*.68;
}
// The inherited material palette is display-referred. Preserve values above
// one for metering and the highlight shoulder in the floating point pass.
fn grade(c:vec3f,pos:vec2f)->vec3f{return pow(max(c,vec3f(0.)),vec3f(2.2));}
fn sunlight(p:vec3f)->vec3f{
 let v=p-f.focus.xyz;
 return vec3f(dot(v,f.i.xyz)/f.focus.w,dot(v,f.j.xyz)/f.focus.w,.5-dot(v,f.light.xyz)*.00049);
}
fn shade(p:vec3f,n:vec3f)->f32{
 let l=sunlight(p+n*(.018+f.focus.w*.00012));
 let uv=l.xy*vec2f(.5,-.5)+.5;
 var sum=0.;
 for(var j=0;j<4;j++){
  let off=vec2f(f32(j%2)-.5,f32(j/2)-.5);
  sum+=textureSampleCompareLevel(depthMap,testDepth,uv+off*.00047,l.z-.000012);
 }
 return mix(sum*.25,.86,smoothstep(.863,1.,max(abs(l.x),abs(l.y))));
}
fn korzoXZ(xz:vec2f)->vec2f{
 let delta=xz-vec2f(350.7,337.9);
 return vec2f(dot(delta,vec2f(.9286646,-.3709205)),dot(delta,vec2f(.3709205,.9286646)));
}
fn pigment(q:vec2f)->vec3f{
 if(f.counts.y==1.){return vec3f(.956,.075,.038);}
 if(f.counts.y==2.){return vec3f(.045,.114,.937);}
 let strip=floor(q.x*2.);
 return select(vec3f(.755,.708,.619),vec3f(.338,.348,.343),strip==1.||strip==17.||strip==19.||strip==28.||strip==30.);
}
// A low-cost diffuse transfer integral. Gather the light falling on six
// patches of the plaza in front of the surface, including off-screen patches.
// Prefiltered area samples scale with height above the ground.
fn plazaBounce(p:vec3f,n:vec3f)->vec3f{
 let h=p.y-9.32;
 let extent=max(.22,min(2.6,h));
 let outward=normalize(n.xz+vec2f(.000001));
 let side=vec2f(-outward.y,outward.x);
 var total=vec3f(0.);
 for(var k=0;k<6;k++){
    let s=f32(k%3)-1.;
    let offset=extent*(outward*select(.92,2.64,k>=3)+side*s*select(1.19,2.37,k>=3));
    let hit=p.xz+offset;
    let q=korzoXZ(hit);
    if(q.x<.245||q.x>20.9||abs(q.y)>81.){continue;}
    let sun=sunlight(vec3f(hit.x,9.344,hit.y));
    let lt=textureSampleCompareLevel(depthMap,testDepth,sun.xy*vec2f(.5,-.5)+.5,sun.z-.000009);
    let v=vec3f(offset.x,-h,offset.y);
    let d2=dot(v,v);
    let projected=max(0.,dot(n,v))*h*extent*extent/(d2*d2);
    total+=pigment(q)*(lt*projected*select(.86,3.59,k>=3));
 }
 return total*(1.-smoothstep(1.1,4.25,h))*.63;
}
struct Input {
 @location(0) p:vec3f,@location(1) normal:vec4i,@location(2) color:vec4f,@builtin(instance_index) id:u32
};
struct Out {
 @builtin(position) clip:vec4f,@location(0) p:vec3f,@location(1) color:vec3f,@location(2) n:vec3f,
 @location(3) @interpolate(flat) tag:f32,@location(4) uv:vec2f,@location(5) @interpolate(flat) mirror:f32,@location(6) @interpolate(flat) finish:f32,@location(7) @interpolate(flat) model:u32
};
fn yaw(p:vec3f,rot:vec2f)->vec3f{return vec3f(dot(p.xz,rot),p.y,p.z*rot.x-p.x*rot.y);}
// Return the local XZ translation and rotation for the nearest joint.
// The tangent changes only across the pleated gangway. The same frame
// rotates the normals, including in the reflected and shadow passes.
fn tramFrame(xz:vec2f,code:u32)->vec4f{
 let combino=code>=131072u;
 let bend=(f32(code&131071u)-65536.)*.000001;
 let along=select(xz.y,xz.x,combino);
 let side=select(-1.,1.,along>=0.);
 var h=4.21*side;
 var offset=vec2f(0.,0.);
 var turn=0.;
 if(combino){
   // Six rigid modules with hinges at 0, ±8.9225 and ±17.845 metres.
   // atan(t) via its small-angle series, |t| <= .224.
   let t=4.46125*bend;
   let halfTurn=t*(1.-t*t*(.33333333-.2*t*t));
   let index=clamp(round(along/8.9225),-2.,2.);
   h=index*8.9225;
   let w=select(.395,.8475,abs(index)==1.);
   turn=halfTurn*(2.*index+clamp((along-h)/w,-1.,1.));
   // Walk from the centre hinge to the selected hinge, matching the
   // ends of neighbouring bodies even at the maximum steering angle.
   let c=cos(halfTurn);
   let s=sin(halfTurn);
   offset=vec2f(-4.46125*s/(1.+c),0.);
   if(abs(index)>=1.){offset+=8.9225*vec2f(s,side*c);}
   if(abs(index)==2.){offset+=8.9225*vec2f(s*(3.-4.*s*s),side*c*(4.*c*c-3.));}
 }else{
   // The Ganz shares bogies under its joints. Fit the central chord
   // through both of those pivots and the outer chord through the axle.
   let t=4.21*bend;
   offset=vec2f(4.21*t/(1.+sqrt(1.-t*t)),h);
   turn=side*bend*(7.21+16.94*bend*bend)*clamp((abs(along)-4.01)/.42,0.,1.);
 }
 let cs=vec2f(cos(turn),sin(turn));
 let delta=offset-h*vec2f(cs.y,cs.x);
 return vec4f(select(delta,vec2f(delta.y,-delta.x),combino),cs);
}
fn world(v:Input,kind:u32)->Out{
 var p=v.p;var n=vec3f(v.normal.xyz)/127.;
 let g=f32(v.normal.w)*.25;
 if(v.id>0u){
   if(v.id>=64u){
     let incline=v.id>>24u;
     if(incline>0u){p.y+=p.x*(f32(incline)-128.)*.001;}
     let frame=tramFrame(p.xz,(v.id>>6u)&262143u);
     p=yaw(p,frame.zw)+vec3f(frame.x,0.,frame.y);
     n=yaw(n,frame.zw);
   }
   let anim=f.actor[v.id&63u];let cs=vec2f(cos(anim.w),sin(anim.w));
   p=yaw(p,cs)+anim.xyz;n=yaw(n,cs);
 }
 let k=round(v.color.w*255.);
 var uv=vec2f(select(0.,1.,k==1.||k==2.),select(0.,1.,k>=2.));
 if(g< -19.5){
    let gust=sin(.195*p.x+.166*p.z-1.54*f.eye.w)+.47*sin(.78*p.z-.42*p.x-1.78*f.eye.w);
    p+=vec3f(.055,.017,.03)*gust*(1.15-uv.y*.8)*(1.+f.air.x);
    let tile=i32(round(-g-20.));
    uv=(vec2f(f32(tile%4),f32(tile/4))+.016+.968*uv)*vec2f(.25,.5);
 }
 var q=p;
 if(kind==1u){q.y=-p.y;}
 let d=q-f.eye.xyz;
 var clip=vec4f(dot(d,f.right.xyz)*f.right.w,dot(d,f.up.xyz)*f.up.w,.119,dot(d,f.look.xyz));
 if(kind==2u){clip=vec4f(sunlight(p),1.);}
 return Out(clip,p,v.color.rgb,n,g,uv,f32(kind),select(k,0.,g< -19.5),v.id&63u);
}
@vertex fn sunVS(v:Input)->Out{return world(v,2u);}
@vertex fn worldVS(v:Input)->Out{return world(v,0u);}
@vertex fn reflectionVS(v:Input)->Out{return world(v,1u);}
@fragment fn shadowFS(in:Out){
 if(in.tag< -19.5 && textureSampleLevel(grove,filt,in.uv,1.65).a<.32){discard;}
}
@fragment fn surfaceFS(in:Out)->@location(0) vec4f{
 let p=in.p;let g=in.tag;
 let canopyU=dpdx(in.uv)*vec2f(2048.,1024.);
 let canopyV=dpdy(in.uv)*vec2f(2048.,1024.);
 let canopyAspect=2.*abs(canopyU.x*canopyV.y-canopyU.y*canopyV.x)/max(.000001,dot(canopyU,canopyU)+dot(canopyV,canopyV));


 let frag=length(fwidth(p));
 if(p.y<-.034){discard;}
 let eye=vec3f(f.eye.x,select(f.eye.y,-f.eye.y,in.mirror>.5),f.eye.z);
 let d=normalize(p-eye);
 let dist=length(p-eye);
 var n=normalize(in.n+vec3f(.000001));
 if(dot(d,n)>0.){n=-n;}
 let city=day();let lamp=lamps();let wet=f.air.x;
 let plane=vec2f(select(p.x,p.z,abs(n.x)>.58),p.y);
 let st=select(plane,p.xz,abs(n.y)>.54);
 var c=in.color;
 var extra=vec3f(0.);
 var leaf=0.;
 var glass=0.;
 let lum=dot(c,vec3f(.23,.65,.12));
 if(g< -19.5){
    let footprint=max(length(canopyU),length(canopyV));
    let m=textureSampleLevel(grove,filt,in.uv,clamp(log2(max(.1,footprint))-.80,0.,6.));
    let facing=smoothstep(.05,.47,canopyAspect);
    if((m.w+.13*m.b)*(.48+.52*facing)<.30){discard;}
    let tint=clamp(m.rgb/max(.10,m.w),vec3f(0.),vec3f(1.));
    let sunlit=tint.r;
    let warmth=tint.g-.5;
    let branch=vec3f(.36,.283,.193)*(.62+.70*sunlit);
    let blade=c*vec3f(.97+.49*warmth,.93,.88-.46*warmth)*(.39+.89*sunlit);
    c=mix(blade,branch,tint.b);
    leaf=1.-tint.b;
 }else if(g< -15.){
    let index=clamp(vec2i(p.xz+vec2f(3072.,3584.)),vec2i(0),vec2i(8191));
    let roadTile=vec2i(textureLoad(roads,index/4,0).rg*255.+.5);
    let cell=vec2i(roadTile.x*8+(index.y%4)*2+(index.x%4)/2,2048+roadTile.y);
    let land=i32(textureLoad(roads,cell,0)[index.x%2]*255.+.5);
    let moss=.62*noise(p.xz*.028)+.38*noise(p.xz*.23);
    c=mix(vec3f(.147,.228,.118),vec3f(.394,.526,.272),moss);
    leaf=.65;
    if(land!=0&&land!=2){
        leaf=0.;c=vec3f(.493,.465,.419);
        if(land==4||land==5){c=vec3f(.308,.32,.356);}
        if(land==7){c=vec3f(.14,.32,.361);}
        if(land==1){c*=.74+.46*moss;}
        if(land==5){extra=amber*lamp*.128*pow(saturate(1.-1.58*length(fract(p.xz*.045)-.5)),2.);}
    }
 }else if(((g<-.5&&g> -3.5)||(g< -7.5&&g> -10.5))&&abs(n.y)<.56){
    // A continuous street plinth with recessed glazed shops. Stone openings
    // share proportions within each block, but blinds vary per apartment.
    let style=fract(dot(round(c*255.),vec3f(.137,.293,.511)));
    let ornate=g> -1.5;
    let modern=g< -7.5&&abs(g+9.)>.4;
    let doubleBay=g< -2.5&&g> -3.5;
    let street=p.y<13.6;
    let span=vec2f(select(select(3.32,3.64,ornate),3.96,doubleBay),select(3.72,4.04,ornate));
    let tangent=normalize(vec2f(n.z,-n.x));
    let wall=vec2f(dot(p.xz,tangent)/span.x+.31,(p.y-13.6)/span.y);
    let cell=floor(wall);
    let ledger=rand(cell+style);
    let cloth=rand(cell.yx+vec2f(11.4,4.3)+style);
    let door=street&&fract((cell.x+.5)*.2)<.21;
    let principal=ornate&&cell.y==0.;
    let q=vec2f(fract(wall.x)-.5,select(fract(wall.y)-.5,(p.y-11.24)/4.6,street));
    let panel=abs(q);
    let crisp=clamp(frag*.11,.005,.29);
    let fine=1.-smoothstep(.034,.18,crisp);
    let width=select(select(.184+.042*style,.261,doubleBay||modern),select(.395,.284,door),street);
    let ht=select(select(.274,.319,principal),.409,street);
    let rise=select(0.,select(.104,.157,street),principal||door||(street&&ornate));
    let arch=rise*pow(min(1.,panel.x/width),2.);
    let edge=min(width-panel.x,min(ht-q.y-arch,ht+q.y));
    let aperture=smoothstep(-crisp,crisp,edge);
    let casing=smoothstep(-.06-crisp,-.045+crisp,edge)-aperture;
    let ledge=1.-smoothstep(.028,.043+crisp,abs(q.y+ht+.031));
    let lintel=1.-smoothstep(.021,.035+crisp,abs(q.y-ht-.048+arch));
    let shadow=1.-smoothstep(.023,.062+crisp,abs(q.y+ht+.096));
    let belt=1.-smoothstep(.016,.043+crisp,abs(panel.y-.473));
    let projected=1.-smoothstep(width+.056,width+.099+crisp,panel.x);
    let pier=1.-smoothstep(.023,.048+crisp,abs(panel.x-.45));
    let masonry=mix(vec3f(dot(c,vec3f(.24,.64,.12))),c,.86);
    c=masonry*(.72+.108*style)*select(1.,.79,street);
    c*=1.+fine*(.22*casing+.16*belt+.105*pier+projected*(.29*ledge+.23*lintel-.38*shadow));
    let slope=vec2f(dot(tangent,d.xz),d.y)/max(.15,-dot(d,n));
    let sash=q+select(.25,.105,modern)*slope/span;
    let rim=min(width-abs(sash.x),min(ht+sash.y,ht-sash.y-rise*pow(min(1.,abs(sash.x)/width),2.)));
    let visible=smoothstep(-crisp,crisp,rim);
    let backing=sash+.55*slope/span;
    let blind=smoothstep(.39-.59*cloth,.419-.59*cloth,backing.y);
    let curtain=smoothstep(.124,.165,abs(backing.x)+.09*(ledger-.55));
    let depth=(.39+.61*smoothstep(.0,.061,rim))*(.76+.24*smoothstep(0.,.16,ht-sash.y));
    let folds=.5+.5*cos(159.*backing.x+cloth*8.);
    let drape=select(max(blind,curtain*(.46+.35*folds*fine)),0.,street);
    let tinted=mix(vec3f(.043,.064,.079),vec3f(.15,.176,.193),ledger)+vec3f(.21,.19,.149)*drape;
    let glazed=mix(c*(.27+.21*smoothstep(.0,.12,q.y+ht)),tinted*depth,visible);
    let mullion=abs(abs(sash.x)-select(0.,width*.37,street||doubleBay));
    let seam=1.-smoothstep(.007,.016+crisp,min(abs(rim-.013),min(mullion,abs(sash.y-.137))));
    let frameTint=select(vec3f(.203,.163,.122),vec3f(.528,.469,.389),style>.43&&!street);
    c=mix(c,mix(glazed,frameTint,.79*fine*visible*seam),aperture);
    let lit=smoothstep(.65,.84,ledger);
    let source=backing-vec2f(.16*(cloth-.5),.077);
    let pool=.22+1.2/(1.+dot(source,source)*49.);
    extra+=pool*visible*depth*(1.-seam*fine*.84)*aperture*mix(vec3f(1.,.54,.249),vec3f(.98,.84,.56),cloth)*lamp*(.012+lit*.54);
    glass=visible*(1.-seam*fine)*aperture*(1.-lit*lamp*.8);
 }else{
    if(g>=0.&&c.g>c.r*1.22&&c.g>c.b*1.26&&g<.75){leaf=.93;}
    if(g>=0.&&g<=.5&&abs(n.y)<.52&&dist<610.){
       let rgb=vec3u(round(in.color*255.));
       let paint=rgb.x*65536u+rgb.y*256u+rgb.z;
       switch paint {
         case 0x1c2835u,0x293944u,0x354856u,0x485c6du,0x718699u,0x9dabb7u,0xb4c0c8u,0x2d3c49u,0x42505bu,0x243341u,0x2f3d47u,0x5e6872u,0x19222cu,0x26282fu,0x131a22u,0x2b282au: {if(p.y>9.){glass=.91;}}
         case 0x465153u,0x71838cu,0x61747du,0x39484eu,0x798b92u,0x414f50u,0x74817eu,0x65787du,0x798886u,0x475256u: {if(g>.1){glass=.81;}}
         case 0x284e55u: {if(p.y<6.){glass=.76;}}
         default: {}
       }
       if(p.y<5.&&g>0.&&c.b>c.r*1.11&&c.b>=c.g&&lum<.61){glass=.74;}
       c*=1.-.48*glass;
    }
    if(g>0.){
       let warm=mix(amber,c,.55);
       extra+=warm*min(1.4,g)*(.17+.85*lamp);
    }
 }
 let detail=1.-smoothstep(60.,780.,dist);
 let weather=noise(st*.32);
 c*=.961+.069*weather+detail*.061*(noise(st*2.5)-.43);
 if(g== -15.&&dist<92.){
    let k=korzoXZ(p.xz);
    let lod=clamp(log2(max(1.,frag*227.)),0.,7.);
    let uv=k/2.28;
    let sand=textureSampleLevel(materials,stone,uv,2,lod).rgb;
    let relief=textureSampleLevel(materials,stone,uv,3,lod).rg*2.-1.;
    let wear=noise(k*.92)*.16+noise(k*5.7)*.088;
    let speckle=(noise(k*133.)-.5)*(1.-smoothstep(.003,.021,frag));
    if(f.counts.y>0.){c=pigment(k);}
    c*=clamp(.89+wear+(sand-.5)*1.29+speckle*.27,vec3f(.48),vec3f(1.39));
    n=normalize(n+vec3f(relief.x,0.,relief.y)*.19);
    // Short-range occlusion at the stone cap, benches and feet.
    var contact=.39*exp(-abs(k.x-.22)*5.);
    let seat=vec2f(k.x-6.,abs((abs(k.y)-6.)-10.*round((abs(k.y)-6.)*.1)));
    if(abs(k.y)>4.5){contact+=.31*exp(-3.6*max(0.,abs(seat.y)-.8)-2.7*abs(seat.x));}
    if(dist<20.){
      for(var a=0u;a<u32(f.counts.w);a++){
        let foot=f.actor[u32(f.counts.z)+a].xyz;
        let q=p-foot;
        contact+=.54*exp(-dot(q,q)*13.);
      }
    }
    c*=1.-min(.62,contact);
 }else if(g== -14.75&&dist<72.){
    let stree=vec2f(dot(p.xz,vec2f(.864,.505)),p.y*.118);
    let plate=noise(stree*7.1+vec2f(noise(p.yz*2.),0.));
    let furrow=noise(stree*45.+plate*4.7);
    let bark=noise(stree*121.+plate*3.8);
    let mottling=noise(vec2f(stree.x,p.y*.74)*4.38);
    let lichen=smoothstep(.642,.71,mottling+.095*bark);
    c=mix(c*vec3f(1.15,1.14,1.06),vec3f(.549,.53,.398),lichen*.8);
    c*=.705+.38*plate+.263*furrow+.226*(bark-.55);
    n=normalize(n+vec3f(-n.z,.035,n.x)*(.34*(furrow-.5)+.119*(bark-.5)));
    c*=.69+.31*smoothstep(9.29,10.26,p.y);
 }
 // Tangent-space normal and base colour, matched to the survey material scale.
 if(g< -10.5&&g> -14.5&&dist<335.){
    let fade=1.-smoothstep(55.,335.,dist);
    let aggregate=noise(p.xz*9.8)-.5;
    let tar=noise(p.xz*vec2f(.73,.24))-.5;
    if(g> -11.5){
      let seam=smoothstep(.46,.496,abs(fract(p.x*.32+p.z*.042+tar*.038)-.5));
      c*=1.+fade*(.085*aggregate+.07*tar-.04*seam);
    }else if(g< -12.5&&g> -13.5){
      c*=1.-fade*(.25*smoothstep(.18,.43,aggregate+.34*tar)+.049*tar);
    }else if(g< -13.5){c*=1.+fade*.2*aggregate;}
 }
 let surface=i32(in.finish);
 if(surface>0 && surface<=12 && dist<1180.){
    let sizes=array<vec2f,12>(vec2f(6.38),vec2f(3.65),vec2f(3.24,2.64),vec2f(4.5),vec2f(3.7),vec2f(5.72),vec2f(3.),vec2f(5.22),vec2f(3.93),vec2f(4.84),vec2f(19.7),vec2f(4.4));
    let j=surface-1;
    let scale=sizes[j];
    let axis=normalize(select(vec3f(n.z,0.,-n.x),vec3f(1.,0.,0.),abs(n.y)>.989));
    let vertical=normalize(cross(n,axis));
    let coords=vec2f(dot(p,axis),-dot(p,vertical))/scale;
    var uv=select(coords,vec2f(coords.y,-coords.x),j==3);
    // Displace stains at a larger scale than the grain. Preserve laid courses.
    if(j==0||j==1||j==5||j==7||j==10){
       uv+=vec2f(weather-.5,noise(st*.17+11.)-.5)*.29;
    }
    let grazing=max(.2,abs(dot(n,d)));
    let footprint=2.*dist/(f.up.w*f.screen.y);
    let lod=max(0.,log2(max(1.,footprint*465./scale.x))-.55*log2(grazing));
    let albedo=textureSampleLevel(materials,stone,uv,j*2,lod).rgb*2.;
    let normal=textureSampleLevel(materials,stone,uv,j*2+1,lod).rg*2.-1.;
    let tilt=select(normal,vec2f(normal.y,-normal.x),j==3);
    var strength=(1.-smoothstep(440.,1180.,dist))*(1.-.96*glass);
    if(j==0){strength*=.22+.36*smoothstep(.37,.82,noise(uv*vec2f(.68,.85)));}
    if(j==1){strength*=1.24;}
    if(j==7){strength*=.73;}
    if(j==10){strength*=.42;}
    let grain=mix(vec3f(dot(albedo,vec3f(.3,.58,.12))),albedo,.66);
    c*=clamp(vec3f(1.)+(grain-1.)*strength*.84,vec3f(.47),vec3f(1.34));
    if(j<=2||j==9||j==11){
       let stain=noise(uv*vec2f(3.85,.65));
       c*=1.-strength*(.11*(1.-smoothstep(8.7,11.6+stain*.86,p.y))+.041*stain+.057*smoothstep(.66,.96,stain));
    }
    n=normalize(n+(axis*tilt.x+vertical*tilt.y)*strength*.56);
 }

 let spr=1.-smoothstep(.15,.97,abs(f.screen.z));
 let fall=1.-smoothstep(.20,1.,abs(f.screen.z-2.));
 let win=smoothstep(2.,3.,f.screen.z);
 let gold=noise(p.xz*.106);
 c=mix(c,c*vec3f(1.16,1.28,.93)+vec3f(.065,.051,.022),spr*leaf);
 c=mix(c,(.3+lum)*mix(vec3f(.89,.36,.089),vec3f(.97,.759,.229),gold),fall*leaf*.94);
 c=mix(c,vec3f(.364,.323,.272),win*leaf*.72);
 c=mix(c,vec3f(.85,.875,.9),win*smoothstep(.35,.92,n.y+leaf*.33)*.89);
 let light=mix(vec3f(1.,.484,.245),vec3f(1.,.963,.888),smoothstep(.02,.38,f.sun.y));
 let beam=smoothstep(-.036,.09,f.sun.y)*(1.-f.air.z*.84);
 let sunDot=dot(n,f.sun.xyz);
 let occ=shade(p,n);
 let direct=mix(max(sunDot,0.),.24+.59*abs(sunDot),leaf)*occ*beam;
 // Light passes through the outer leaves. Interiors receive less skylight.
 c*=mix(vec3f(1.),vec3f(.99,.94,.79)*(.78+.22*occ),leaf*city);
 let amb=mix(vec3f(.119,.143,.217),vec3f(.49,.553,.644),city)*(.83+.18*n.y+.12*leaf);
 var bounce=f.screen.w*(.084*city+.041*dusk())*vec3f(1.,.749,.48)*(1.-n.y);
 if(f.screen.w>0.&&p.y>9.34&&p.y<13.57&&dist<19.&&abs(n.y)<.86&&leaf<.1&&f.sun.y>.02){
    let q=korzoXZ(p.xz);
    if(abs(q.y)<74.&&q.x>-.6&&q.x<21.){
       bounce+=plazaBounce(p,n)*light*(beam*f.sun.y*(1.-smoothstep(12.,19.,dist)));
    }
 }
 let saturation=vec3f(dot(c,vec3f(.254,.672,.074)));
 c=mix(saturation,c,1.065);
 var color=c*(amb+bounce+light*(.827*direct)+.72*f.sun.w);
 let spec=pow(saturate(dot(reflect(d,n),f.sun.xyz)),45.);
 color+=light*beam*occ*spec*(.029+wet*.31+glass*.039)*(1.-.88*leaf);
 if(glass>.015&&dist<610.&&in.mirror<.5){
    let r=reflect(d,n);
    let run=select(29.,177.,p.y<6.||(-sign(p.x)*n.x>.71&&abs(p.x)<350.));
    let hit=p+r*run/max(.115,-dot(n,d));
    let variation=noise(hit.xz*.047);
    let open=smoothstep(-3.,3.,hit.y-21.-variation*run*.34);
    // Opposite buildings are seen at a distance behind the reflected street.
    let opposite=vec2f(dot(hit.xz,vec2f(n.z,-n.x)),hit.y)/vec2f(3.45,3.72);
    let bay=abs(fract(opposite)-.5);
    let opening=(1.-smoothstep(.16,.24,bay.x))*(1.-smoothstep(.21,.31,bay.y));
    let street=mix(vec3f(.31,.264,.208),vec3f(.095,.153,.146),variation)*(.17+city*.86)
             *(1.-.54*opening*(1.-smoothstep(34.,132.,dist)));
    let vault=mix(haze(r),vec3f(.29,.51,.76)*city,smoothstep(.0,.56,r.y));
    let reflected=mix(street,vault,open);
    color+=reflected*glass*(.18+.39*pow(1.-saturate(abs(dot(n,d))),3.))*(1.-smoothstep(390.,610.,dist));
 }
 if(lamp>.01){
    // Keep the deck lights attached to the moving boat and include them in its reflection.
    if(in.model!=0u&&in.model<=7u){
       let boat=f.actor[in.model];
       let aft=dot(p.xz-boat.xz,vec2f(sin(boat.w),cos(boat.w)));
       let band=.42+.58*pow(max(0.,cos(2.16*aft)),2.);
       let glazing=select(0.,1.,glass>.6&&p.y>1.65&&p.y<4.28);
       let cabin=smoothstep(1.25,2.4,p.y)*(1.-smoothstep(4.2,5.4,p.y));
       let deck=smoothstep(4.1,5.6,p.y)*(1.-smoothstep(6.3,7.3,p.y));
       extra+=lamp*(vec3f(.31,.375,.49)*c*.49+
           vec3f(1.,.602,.238)*(c*(.085+.38*band*cabin+.31*deck)+glazing*(.132+.38*band)));
    }
    // Two moving pools and a grazing fill on the dancers. The light coordinates
    // are the actual stage origins, oriented along each venue's long axis.
    if(p.x>1390.&&p.x<1540.&&p.y>6.&&p.y<30.){
       let ship=p.z>1000.;
       let origin=select(vec3f(1493.,9.18,228.),vec3f(1458.58,9.4,2483.385),ship);
       let delta=p-origin;
       if(dot(delta,delta)<945.){
          let v=yaw(delta,select(vec2f(.968912,.247404),vec2f(.90218,-.43136),ship));
          let beat=f.eye.w;
          let a=v-vec3f(3.7*sin(beat*1.2),2.85,5.9+2.7*sin(beat*1.43));
          let b=v-vec3f(-3.1*cos(beat*1.35),3.75,8.9-2.8*sin(beat*1.08));
          let wash=select(vec3f(.98,.318,.085),vec3f(.98,.097,.38),ship);
          let fill=select(vec3f(.122,.593,.68),vec3f(.192,.33,1.06),ship);
          let spill=wash*exp(-.023*dot(a,a))*(.76+.49*max(n.y,0.))
                   +fill*exp(-.026*dot(b,b))*(.77+.42*max(dot(n,normalize(-b+vec3f(.001))),0.));
          let gobo=pow(saturate(1.-abs(dot(n,d))),2.);
          let pool=exp(-.38*dot(a.xz,a.xz))*wash+exp(-.33*dot(b.xz,b.xz))*fill;
          let room=1.-smoothstep(11.8,25.8,length(v-vec3f(0.,1.,6.)));
          extra+=lamp*room*(c*(vec3f(.37,.202,.136)+1.26*spill)+
                   (.018+.128*gobo)*spill+.41*pool*max(0.,n.y));
       }
    }
    // Warm grazers on the Buda arcades. The stone captures light while
    // the dark openings, recessed surfaces and rampart gardens retain depth.
    if(in.model==0u&&p.y>29.&&g>=0.&&g<.8&&p.x< -471.){
       let hb=p.xz-vec2f(-697.,-337.79);
       let wall=vec2f(dot(hb,vec2f(.904752,-.42594))-65.,dot(hb,vec2f(.42594,.904752))+4.);
       if(abs(wall.y)<83.&&wall.x> -99.&&wall.x<51.){
          let reveal=.29+.71*pow(abs(cos(wall.y*.361+p.y*.013)),4.);
          let falloff=exp(-max(0.,p.y-67.)*.015)*smoothstep(29.,47.,p.y);
          let beam=(.23+.79*reveal)*falloff*(1.-.78*abs(n.y))*(1.-.74*glass);
          extra+=lamp*c*vec3f(1.29,.718,.268)*beam;
       }
    }
    let a=p.xz-vec2f(175,-900.5);
    let b=p.xz-vec2f(-308.9,330.1);
    let u=dot(a,vec2f(-.111,.994));
    let v=dot(b,vec2f(.659,.752));
    let par=(abs(u)<141.&&abs(dot(a,vec2f(.994,.111)))<78.);
    let palace=(abs(v)<176.&&abs(dot(b,vec2f(.752,-.659)))<113.&&p.y>45.);
    if((par||palace)&&p.y>7.&&g>-.5){
       let column=pow(abs(cos(select(v,u,par)*.294)),6.);
       let wash=(.39+.71*column)*exp(-max(0.,p.y-select(62.,17.,par))*.011);
       let warm=vec3f(1.29,.765,.273);
       let uplight=(1.-.78*abs(n.y))*(1.-glass*.82);
       extra*=mix(vec3f(1.),vec3f(1.,.83,.54),lamp);
       extra+=lamp*c*warm*wash*uplight;
       // Floodlit copper between the dark ribs of the Parliament cupola.
       if(par&&abs(u)<18.&&p.y>58.&&c.r>1.46*c.g){
          let crown=smoothstep(58.,66.,p.y)*(1.-smoothstep(75.,89.,p.y));
          extra+=lamp*warm*crown*c.r*1.51;
       }
    }
    let bridge=abs(dot(p.xz-vec2f(12.,1.),vec2f(.278,.96)));
    if(bridge<14.&&length(p.xz)<225.&&p.y>9.){
       extra+=lamp*vec3f(.93,.654,.304)*(.36*c+.096);
    }
    if(g< -4.5&&g> -5.5){extra+=lamp*amber*.17;}
 }
 // Contact under the trucks and the short beam ahead of each cab.
 if(in.model==0u&&dist<188.&&p.y>8.68&&p.y<9.38&&f.actor[0].w>0.){
    for(var ids=u32(f.actor[0].w);ids>0u;ids=ids>>8u){
       let car=f.actor[ids&63u];
       let dx=p-car.xyz;
       if(dot(dx,dx)>1950.||abs(dx.y)>.43){continue;}
       let q=yaw(dx,vec2f(cos(car.w),-sin(car.w)));
       let longBody=(ids&64u)>0u;
       let a=select(q.xz,vec2f(-q.z,q.x),longBody);
       let halfLength=select(13.3,26.9,longBody);
       let shade=(1.-smoothstep(.53,1.64,abs(a.x)))*(1.-smoothstep(halfLength-1.39,halfLength+.28,abs(a.y)));
       color*=1.-.68*shade;
       let s=a.y-halfLength;
       if(lamp>.01&&s>0.&&s<15.){
          let reach=1.-smoothstep(2.,15.,s);
          let spread=1.-smoothstep(.32,1.52+.19*s,abs(a.x));
          extra+=lamp*reach*spread*smoothstep(0.,2.,s)*(.042+.44*c)*vec3f(1.,.81,.52);
       }
    }
 }
 color+=extra;
 let valley=exp(-max(0.,p.y-10.)*.015);
 let mist=f.air.y*(.72+.65*valley)+f.air.x*.42;
 // High survey cameras look down through a short layer of valley haze.
 let above=smoothstep(360.,1100.,f.eye.y)*smoothstep(.52,.92,-f.look.y);
 let density=(.00019+.00012*dusk())*mix(1.,.13,above)+.00112*mist*mix(1.,.42,above);
 let fog=1.-exp(-density*dist);
 color=mix(color,haze(d),saturate(fog*(.83+.14*valley)));
 if(in.mirror>.5){return vec4f(color,1.);}
 return vec4f(grade(color,in.clip.xy),1.);
}
struct Full { @builtin(position) pos:vec4f,@location(0) coord:vec2f };
@vertex fn fullVS(@builtin(vertex_index) id:u32)->Full{
 let p=vec2f(f32((id<<1u)&2u),f32(id&2u));
 return Full(vec4f(p*vec2f(2.,-2.)+vec2f(-1.,1.),0.,1.),p);
}
fn reflectAt(p:vec2f,s:vec3f)->vec3f{
 let tap=textureSampleLevel(reflected,filt,clamp(p,vec2f(.001,.001),vec2f(.999,.999)),0.);
 return mix(s,tap.rgb,tap.a);
}
fn flow(st:vec2f,tm:f32)->f32{
 let p=st*.95;
 let a=noise(p*vec2f(.3,.8)+vec2f(tm*.39,-tm*.25));
 let q=p+vec2f(.71*a,.34*a);
 return a*.64+noise(q*vec2f(1.3,2.68)+vec2f(.23*tm,tm*.55))*.28+.08*sin(4.34*q.x+9.75*q.y+tm*2.07);
}
@fragment fn riverFS(frag:Full)->@location(0) vec4f{
 let uv=frag.coord;let xy=uv*vec2f(2.,-2.)+vec2f(-1.,1.);
 let d=normalize(f.look.xyz+xy.x*f.right.xyz/f.right.w+xy.y*f.up.xyz/f.up.w);
 let t=f.eye.w;
 let distance=f.eye.y/max(.00001,-d.y);
 if(d.y>=0.||distance>8000.){return vec4f(grade(sky(d),frag.pos.xy),1.);}
 let cover=distance*2./(f.screen.y*f.up.w);
 let pt=f.eye.xz+distance*d.xz;
 let loc=pt-vec2f(.085,.82)*t;
 let swell=noise(vec2f(loc.x*.14-loc.y*.03,loc.y*.24+loc.x*.06)+vec2f(0.,.22*t));
 let channel=noise(loc*.024+vec2f(.07*t,0.));
 let q=vec2f(dot(loc,vec2f(.773,.61)),dot(loc,vec2f(-.607,.765)))+swell*1.2;
 let h=flow(q,t);
 let h2=flow(q+vec2f(41.2,-50.),t);
 let fine=noise(q*vec2f(2.73,5.41)+vec2f(.63*t,.8*t));
 let micro=1.-smoothstep(.055,.401,cover);
 let amp=1.+f.air.x*.81;
 var slope=vec2f(h-.455,h2-.462)+vec2f(.32*swell-.16,.2*channel-.09)+micro*(fine-.5)*.24;
 slope*=amp*(1.-.54*smoothstep(.14,.99,cover));
 let refDir=normalize(vec3f(d.x,-d.y,d.z)+vec3f(slope.x,.1*slope.y,slope.y)*.13);
 let dome=sky(refDir);
 let delta=vec2f(dot(f.right.xz,slope),slope.x*.33+slope.y*.77);
 let spread=vec2f(.017,.093+.056*lamps())*mix(.4,1.,smoothstep(.02,.22,-d.y))*(1.-.82*smoothstep(.175,1.05,cover));
 let distorted=uv+spread*delta;
 let r1=reflectAt(distorted,dome);
 let bleed=vec2f(.0005,.0026+lamps()*.014);
 var reflection=.52*r1+.24*(reflectAt(distorted-bleed,dome)+reflectAt(distorted+bleed,dome));
 let fresnel=pow(1.-saturate(-d.y+.031*slope.y),3.);
 let bed=mix(vec3f(.028,.075,.109),mix(vec3f(.104,.222,.219),vec3f(.229,.345,.278),channel),day());
 let glint=dot(refDir,f.sun.xyz);
 let sheen=pow(saturate(glint),94.);
 let sunbeam=smoothstep(-.039,.05,f.sun.y)*(1.-.97*f.air.z);
 let gleam=pow(saturate(dot(normalize(refDir+vec3f(.164*slope.x,.174*slope.y,.114*slope.x)),f.sun.xyz)),1640.);
 let fizz=pow(saturate(1.54*h-.13),7.);
 let wet=f.air.x;
 let moor=smoothstep(.16,1.,fresnel);
 var water=mix(bed*(.91+.12*swell+.074*channel),reflection*(.78+.15*moor),.24+.69*fresnel);
 water+=sunbeam*vec3f(1.,.721,.343)*(.137*sheen+1.12*gleam*(.24+.94*swell));
 water+=fizz*.105*micro*day();
 // Thin broken streaks in the path of floodlights.
 water+=reflection*lamps()*smoothstep(.23,.68,reflection.r)*(.11+.41*fine);
 var wake=0.;
 for(var i=1;i<=7;i++){
    let craft=f.actor[i];
    let heading=vec2f(sin(craft.w),cos(craft.w));
    let diff=pt-craft.xz;
    let lengthHull=select(14.,4.7,i>4);
    let behind=-dot(diff,heading)-lengthHull*.33;
    let width=abs(dot(diff,vec2f(heading.y,-heading.x)));
    let ratio=select(1.,.64,i>4);
    let line=width-3.*ratio-.19*behind+slope.y*1.12;
    let ripple=.49+.42*sin(line*5.28-t*3.+h*1.87);
    let cone=smoothstep(-5.,3.,behind)*(1.-smoothstep(9.,72.*ratio,behind));
    let wings=(1.-smoothstep(.09,2.94,abs(line)))*ripple;
    let trail=.42*(1.-smoothstep(1.,6.*ratio+behind*.12,width))*fine;
    wake+=cone*(wings+trail);
 }
 water=mix(water,vec3f(.879,.958,.962)*(.26+.74*day()),saturate(wake)*.81);
 if(wet>.01){
   let kr=pt*.96;let cell=rand(floor(kr));
   let radius=fract(t*2.35+cell*12.);
   let ring=1.-smoothstep(.004,.042,abs(length(fract(kr)-.5)-radius*.44));
   water+=vec3f(.097,.114,.135)*ring*(1.-radius)*wet*micro;
 }
 let above=smoothstep(360.,1100.,f.eye.y)*smoothstep(.52,.92,-f.look.y);
 let floater=1.-exp(-distance*(.00017*mix(1.,.13,above)+.0010*f.air.y*mix(1.,.42,above)+.00031*wet));
 return vec4f(grade(mix(water,haze(d),floater),frag.pos.xy),1.);
}
`
