// WebGL 2 fallback with inline GLSL shaders.
// WebGL 2 edition. Reflect the world about river level with the same lens,
// then refract the on-screen lookup by a moving slope field and boat wakes.
async function makeGL(canvas, assets) {
  const gl = canvas.getContext('webgl2', { alpha: false, antialias: true, preserveDrawingBuffer: false })
  if (!gl) throw Error('WebGL 2 unavailable')
  const head = `#version 300 es
precision highp float;
uniform vec3 eye,right,up,forward,sun;
uniform float time,hour,rain,cloud,snow,fog,season,flash,gi,mirror;
uniform vec2 lens,filmSize;
uniform vec4 sunFocus;
uniform vec3 sunAxis,sunRight,sunUp;
vec3 sunFrame(vec3 p){
  vec3 v=p-sunFocus.xyz;
  return vec3(dot(v,sunRight)/sunFocus.w,dot(v,sunUp)/sunFocus.w,.5-dot(v,sunAxis)*.00016);
}
uniform vec4 actor;
uniform sampler2D dayMap,duskMap,leaves,roads,reflection,signs;
uniform vec4 wakes[7];
uniform highp sampler2D lampMap;
float sat(float x){return clamp(x,0.,1.);}
float day(){return smoothstep(-.127,.182,sun.y);}
float storm(){return sat(cloud*.61+rain*.58+snow*.32);}
float amber(){return 1.-smoothstep(.02,.34,abs(sun.y));}
float quayNight(){
  float clearNight=(1.-smoothstep(-.16,-.06,sun.y))*(1.-smoothstep(.12,.53,storm()+fog));
  return clearNight*(1.-smoothstep(240.,455.,length(eye.xz-vec2(-69.,-927.))))*
    (1.-smoothstep(65.,150.,eye.y))*smoothstep(.27,.76,forward.x);
}
vec3 haze(){
  vec3 clear=mix(vec3(.62,.79,.96),vec3(1.1,.53,.31),amber()*.73);
  return mix(vec3(.019,.035,.076),mix(clear,vec3(.49,.58,.66),storm()),day())+flash;
}
vec3 grade(vec3 c){
  c=max(vec3(0),c);
  c=c*(2.51*c+.03)/(c*(2.43*c+.59)+.14);
  return pow(clamp(c,0.,1.),vec3(.465));
}
float dusk(){return smoothstep(-.23,-.042,sun.y)*(1.-smoothstep(.015,.28,sun.y));}
vec3 cityHaze(vec3 d){
  float glow=pow(sat(.5+.5*dot(d,sun)),4.);
  vec3 c=mix(vec3(.045,.080,.164),vec3(.702,.836,.915),day());
  c=mix(c,mix(vec3(.803,.616,.616),vec3(1.3,.788,.45),glow),dusk()*.84*smoothstep(-.198,-.028,sun.y));
  c+=vec3(.25,.15,.06)*day()*glow;
  c=mix(c,mix(vec3(.11,.14,.205),vec3(.734,.763,.771),day()),cloud*.88);
  return mix(c,vec3(.035,.038,.065),quayNight())+flash*.31;
}
float hash(vec2 p){
  vec3 q=fract(p.xyx*vec3(.1031,.103,.0973));
  q+=dot(q,q.yzx+33.33);
  return fract((q.x+q.y)*q.z);
}
float noise(vec2 p){
  vec2 i=floor(p),q=fract(p);q=q*q*(3.-2.*q);
  return mix(mix(hash(i),hash(i+vec2(1,0)),q.x),mix(hash(i+vec2(0,1)),hash(i+1.),q.x),q.y);
}
`
  const finish = `
vec3 cityGrade(vec3 col){
 if(mirror<0.)return col;
 vec2 q=gl_FragCoord.xy/filmSize-.5;
 col=max(col,vec3(0.));
 float value=dot(col,vec3(.21,.72,.07));
 col=mix(vec3(value),col,1.105);
 col=(col-.23)*1.097+.231;
 col+=vec3(-.016,.004,.011)*smoothstep(.1,.26,value)*(1.-smoothstep(.26,.55,value));
 col=col*(1.-.11*dot(q,q))+vec3(-.005,.002,.014);
 col=mix(col,vec3(.86)+.14*(1.-exp(-max(vec3(0.),col-.86)*7.)),smoothstep(vec3(.795),vec3(1.),col));
 return col+(hash(gl_FragCoord.xy)-.5)*.010;
}
`
  function program(v, f) {
    const id = gl.createProgram()
    for (const [type, src] of [
      [gl.VERTEX_SHADER, v],
      [gl.FRAGMENT_SHADER, f],
    ]) {
      const shader = gl.createShader(type)
      gl.shaderSource(shader, head + src)
      gl.compileShader(shader)
      if (!gl.getShaderParameter(shader, gl.COMPILE_STATUS)) throw Error(gl.getShaderInfoLog(shader))
      gl.attachShader(id, shader)
      gl.deleteShader(shader)
    }
    gl.linkProgram(id)
    if (!gl.getProgramParameter(id, gl.LINK_STATUS)) throw Error(gl.getProgramInfoLog(id))
    gl.useProgram(id)
    const loc = {}
    for (let i = 0; i < gl.getProgramParameter(id, gl.ACTIVE_UNIFORMS); i++) {
      const name = gl.getActiveUniform(id, i).name
      loc[name.split('[')[0]] = gl.getUniformLocation(id, name)
    }
    for (const [i, k] of ['dayMap', 'duskMap', 'leaves', 'roads', 'reflection', 'signs'].entries())
      if (loc[k]) gl.uniform1i(loc[k], i)
    if (loc.lampMap) gl.uniform1i(loc.lampMap, 6)
    if (loc.depthMap) gl.uniform1i(loc.depthMap, 7)
    return { id, loc }
  }
  const plane = `
out vec2 uv;
void main(){
 vec2 p=vec2(gl_VertexID==1?3.:-1.,gl_VertexID==2?3.:-1.);
 uv=p*.5+.5;gl_Position=vec4(p,1.,1.);
}`
  const screen = `
in vec2 uv;
out vec4 pixel;
vec3 ray(){vec2 p=(2.*uv-1.)*lens;return normalize(forward+p.x*right+p.y*up);}
`
  const sky = program(
    plane,
    screen +
      finish +
      `
void main(){
 vec3 d=ray();d.y*=mirror;
 float a=atan(d.x*sun.z-d.z*sun.x,dot(d.xz,sun.xz)+1e-8)/6.2831853;
 float h=sat(d.y),pitch=asin(min(.9999,h)),e=sun.y;
 float y=atan(h*min(2.6,1.48*sqrt(max(.001,1.-e*e))/max(e,.15)),max(.0001,length(d.xz)));
 vec3 blue=textureLod(dayMap,vec2(.88135+a+time*.00036,.893*(1.-.63662*y)),0.).rgb;
 vec3 red=textureLod(duskMap,vec2(.6012+a+time*.00036,1.-.63662*(pitch+.47*(.0706-clamp(e,-.05,.19))*(1.-h))),0.).rgb;
 float cosine=sat(dot(d,sun)),gold=pow(cosine,16.);
 vec3 raw=mix(red*vec3(1.24,.99,1.03),blue*vec3(1.37,1.5,1.56),smoothstep(.055,.345,e));
 vec3 c=mix(vec3(.027,.046,.103)+red*vec3(.062,.09,.145),raw,smoothstep(-.192,.123,e));
 c+=dusk()*vec3(.265,.096,.044)*(gold+.46)*(1.-h);
 c+=vec3(-.018,.048,.106)*smoothstep(-.235,-.147,e)*(1.-smoothstep(-.11,.01,e));
 c=mix(c,cityHaze(d),.91*exp(-h*10.5));
 float wisps=noise(d.xz/(h+.052)*1.35+vec2(time*.006,.1));
 vec3 heavier=mix(vec3(.05,.07,.115),vec3(.46,.515,.55),day())*(.52+.86*wisps+.34*blue.r);
 c=mix(mix(c,heavier,cloud*.81),cityHaze(d),fog*.61);
 vec3 disk=mix(vec3(1.,.59,.32),vec3(1.,.96,.854),smoothstep(.015,.27,e));
 c+=disk*smoothstep(-.044,.009,e)*(1.-cloud*.97)*(.16*gold+.235*pow(cosine,220.)+.42*pow(cosine,2410.)+.71*smoothstep(.999946,.999975,cosine));
 vec2 stars=d.xz*495./(h+.24),v=fract(stars)-.5;
 float star=smoothstep(.9974,1.,hash(floor(stars)))*exp(-19.*dot(v,v));
 float moon=dot(d,normalize(vec3(-sun.x,.32,-sun.z)));
 c+=vec3(.77,.85,1.)*(1.-smoothstep(-.23,-.07,e))*(1.-cloud)*(star*.89*smoothstep(.01,.24,h)+.59*smoothstep(.99991,.99995,moon)+.17*pow(max(0.,moon),1000.));
 c=mix(c,vec3(.014,.017,.027)+vec3(.06,.06,.08)*exp(-h*6.)+.025*star,quayNight());
 pixel=vec4(cityGrade(c+vec3(.62,.73,1.)*flash*.68),1.);
}`
  )
  const vertex = `
uniform highp uint tramCurve;
uniform highp uvec4 hide;
// Return the local XZ translation and rotation for the nearest joint.
// The tangent changes only across the pleated gangway. The same frame
// rotates the normals, including in the reflected and shadow passes.
vec4 tramFrame(vec2 xz,uint code){
 bool combino=code>=131072u;
 float bend=(float(code&131071u)-65536.)*.000001;
 float along=combino?xz.x:xz.y;
 float side=along>=0.?1.:-1.;
 float h=4.21*side;
 vec2 offset=vec2(0.,0.);
 float turn=0.;
 if(combino){
   // Six rigid modules with hinges at 0, ±8.9225 and ±17.845 metres.
   // atan(t) via its small-angle series, |t| <= .224.
   float t=4.46125*bend;
   float halfTurn=t*(1.-t*t*(.33333333-.2*t*t));
   float index=clamp(round(along/8.9225),-2.,2.);
   h=index*8.9225;
   float w=abs(index)==1.?.8475:.395;
   turn=halfTurn*(2.*index+clamp((along-h)/w,-1.,1.));
   // Walk from the centre hinge to the selected hinge, matching the
   // ends of neighbouring bodies even at the maximum steering angle.
   float c=cos(halfTurn);
   float s=sin(halfTurn);
   offset=vec2(-4.46125*s/(1.+c),0.);
   if(abs(index)>=1.){offset+=8.9225*vec2(s,side*c);}
   if(abs(index)==2.){offset+=8.9225*vec2(s*(3.-4.*s*s),side*c*(4.*c*c-3.));}
 }else{
   // The Ganz shares bogies under its joints. Fit the central chord
   // through both of those pivots and the outer chord through the axle.
   float t=4.21*bend;
   offset=vec2(4.21*t/(1.+sqrt(1.-t*t)),h);
   turn=side*bend*(7.21+16.94*bend*bend)*clamp((abs(along)-4.01)/.42,0.,1.);
 }
 vec2 cs=vec2(cos(turn),sin(turn));
 vec2 delta=offset-h*vec2(cs.y,cs.x);
 return vec4(combino?vec2(delta.y,-delta.x):delta,cs);
}
layout(location=0) in vec3 pos;
layout(location=1) in vec4 normalGlow;
layout(location=2) in vec4 rgba;
out vec3 world,n,color;
out vec2 card;
flat out float g,mark;
void main(){
 // Cars carry whole extra turns in their heading: how far the wheels have rolled.
 float turns=floor((actor.w+3.14159265)/6.2831853),a=actor.w-6.2831853*turns;
 mat2 rot=mat2(cos(a),-sin(a),sin(a),cos(a));
 world=pos;n=normalGlow.xyz/127.;
 // Cars.h marks: paint, cabin, three wheels, window pane.
 mark=normalGlow.w>=96.&&normalGlow.w<=101.?normalGlow.w*.25:0.;
 if(mark>=24.5&&mark<=25.){
   vec3 axle=vec3(0.,.33,sign(pos.z)*(mark<24.6?1.23:mark<24.9?1.37:1.52)),q=pos-axle;
   float roll=turns*.19634954,c=cos(roll),s=sin(roll);
   world=axle+vec3(q.x,q.y*c-q.z*s,q.z*c+q.y*s);n=vec3(n.x,n.y*c-n.z*s,n.z*c+n.y*s);
 }
 if(tramCurve!=0u){
   uint incline=tramCurve>>18u;
   if(incline>0u)world.y+=pos.x*(float(incline)-128.)*.001;
   vec4 bend=tramFrame(pos.xz,tramCurve&262143u);
   mat2 steer=mat2(bend.z,-bend.w,bend.w,bend.z);
   world.xz=steer*pos.xz+bend.xy;n.xz=steer*n.xz;
 }
 world.xz=rot*world.xz;world+=actor.xyz;
 n.xz=rot*n.xz;
 color=rgba.rgb*rgba.rgb;g=mark>0.?0.:normalGlow.w*.25;
 if(g==26.){
   float light=1.-smoothstep(-.077,.046,sun.y);
   color=mix(color,vec3(.92,.64,.34),light);g=.5*light;
 }
 if(g==26.5||g==27.){
   // Market clock, in the dial plane.
   float a=6.2831853*hour/(g==27.?1.:12.);
   vec2 q=(round(rgba.rg*255.)-128.)*.01;
   vec2 dt=mat2(cos(a),-sin(a),sin(a),cos(a))*q-q;
   world+=vec3(n.z*dt.x,dt.y,-n.x*dt.x);
   color=vec3(.16,.13,.12);color*=color;g=0.;
 }
 float k=round(rgba.w*255.);
 bool gone=false;
 if(actor==vec4(0.)&&g<27.5&&k>=128.&&k<224.){uint tag=uint(k)-128u;gone=(hide[tag>>5]&(1u<<(tag&31u)))!=0u&&distance(pos,eye)<28.;k=0.;}
 vec2 corner=vec2(float(k==1.||k==2.),step(2.,k));
 float tile=-g-20.;
 card=(vec2(mod(tile,4.),floor(tile/4.))+corner*.996+.002)/vec2(4.,2.);
 if(g>27.5){
   // Letters, signs and name plates: the byte is a picture cell and a corner.
   float cell=floor(k/4.),at=k-cell*4.;
   vec2 from=vec2(mod(cell,4.)*192.,704.+floor(cell/4.)*32.),size=vec2(192.,32.);
   if(g>29.5){from=vec2(mod(cell,16.)*48.,512.+floor(cell/16.)*64.);size=vec2(48.,64.);}
   else if(g<28.5){from=vec2(mod(cell,4.)*192.,floor(cell/4.)*32.);}
   card=(from+.5+vec2(float(at==1.||at==2.),step(at,1.))*(size-1.))/vec2(768.,960.);
 }
 if(g< -19.)world.xz+=vec2(.07,.033)*corner.y*sin(dot(world.xz,vec2(.18,.13))-time*1.6);
 vec3 q=world*vec3(1.,mirror,1.)-eye;
 float z=dot(q,forward);
 gl_Position=vec4(dot(q,right)/lens.x,dot(q,up)/lens.y,z-.5,z);
 if(mirror==0.){
   vec3 t=sunFrame(world);
   gl_Position=vec4(t.xy,t.z*2.-1.,1.);
 }
 if(gone)gl_Position=vec4(2.,2.,2.,1.);
}`
  const shadow = program(
    vertex,
    `
in vec2 card;
flat in float g;
void main(){if(g< -19.5&&textureLod(leaves,card,1.65).a<.32)discard;}
`
  )
  const cityShade =
    finish +
    `
uniform highp sampler2DShadow depthMap;
float shade(vec3 p,vec3 normal){
 if(sun.y<=-.02)return 1.;
 vec3 l=sunFrame(p+normal*(.125+sunFocus.w*.00044));
 vec2 uv=l.xy*.5+.5;
 float sum=0.;
 for(int j=0;j<4;j++){
    vec2 off=vec2(float(j%2)-.5,float(j/2)-.5);
    sum+=textureLod(depthMap,vec3(uv+off*.00059,l.z-.00005),0.);
 }
 return mix(sum*.25,.86,smoothstep(.863,1.,max(abs(l.x),abs(l.y))));
}
in vec3 world,n,color;
in vec2 card;
flat in float g,mark;
uniform vec4 cars[8];
vec3 daylit(vec3 c,vec3 sky,vec3 sun){
  vec3 x=pow(max(c,vec3(0.)),vec3(2.2))*(sky+sun);
  vec3 y=x*(2.51*x+.03)/(x*(2.43*x+.59)+.14);
  return pow(clamp(y,0.,1.),vec3(1./2.2));
}
float floodZone(vec3 p,vec2 centre,float turn,vec2 halfSize,float low,float high){
  vec2 r=p.xz-centre;float c=cos(turn),s=sin(turn);
  vec2 q=abs(vec2(r.x*c-r.y*s,r.x*s+r.y*c))-halfSize;
  return (1.-smoothstep(0.,14.,max(q.x,q.y)))*smoothstep(low-3.,low+2.,p.y)*(1.-.45*smoothstep(low,high,p.y));
}
out vec4 pixel;
void main(){
 if(mirror<0.&&world.y<0.)discard;
 vec3 d=world-eye*vec3(1.,mirror,1.);float dist=length(d);d/=max(.01,dist);
 vec3 base=color,N=normalize(n);if(dot(d,N)>0.)N=-N;
 float diffuse=max(0.,dot(N,sun)),lights=1.-smoothstep(-.077,.046,sun.y);
 float variation=noise(world.xz*.08);
 vec3 emission=vec3(0.);
 float paneGlass=0.,foliage=0.;
 if(g< -19.){
   vec4 leaf=texture(leaves,card,-.65);
   if(leaf.a+.12*leaf.b<.41)discard;
   vec3 detail=leaf.rgb/leaf.a;
   if(season>2.5&&detail.b<.5&&variation<.74)discard;
   if(season>1.5)base=mix(base,vec3(.48,.06+.21*variation,.013),.47+.49*detail.g);
   base=mix(base*vec3(.78+.41*detail.g,.86,.7),vec3(.079,.054,.034),detail.b)
      *(.23+detail.r*detail.r*1.48)*(.64+.47*variation);
   foliage=1.-detail.b;
   vec3 blade=sqrt(color)*vec3(.97+.49*(detail.g-.5),.93,.88-.46*(detail.g-.5))*(.39+.89*detail.r);
   if(season<1.5){
     vec3 tint=mix(blade,vec3(.36,.283,.193)*(.62+.70*detail.r),detail.b);
     if(season<.5)tint=tint*vec3(1.16,1.28,.93)+vec3(.065,.051,.022);
     base=tint*tint;
   }
 }else if(g< -15.){
   // Blend the four one-metre map cells at each terrain sample.
   vec2 spot=world.xz+vec2(3071.5,3583.5),t=fract(spot);
   ivec2 corner=ivec2(floor(spot));
   float moss=.62*noise(world.xz*.028)+.38*noise(world.xz*.23);
   vec3 grass=mix(vec3(.147,.228,.118),vec3(.394,.526,.272),moss);
   vec3 ground=vec3(0.);
   for(int k=0;k<4;k++){
     ivec2 o=ivec2(k%2,k/2),coord=clamp(corner+o,ivec2(0),ivec2(8191));
     ivec2 tile=ivec2(texelFetch(roads,coord/4,0).rg*255.+.5);
     ivec2 cell=ivec2(tile.x*8+(coord.y%4)*2+(coord.x%4)/2,2048+tile.y);
     int land=int(round(texelFetch(roads,cell,0)[coord.x%2]*255.));
     float w=(o.x==1?t.x:1.-t.x)*(o.y==1?t.y:1.-t.y);
     vec3 surface=grass;
     float soft=.65;
     if(land!=0&&land!=2){
       soft=0.;surface=vec3(.493,.465,.419);
       if(land==4||land==5)surface=vec3(.308,.32,.356);
       if(land==7)surface=vec3(.14,.32,.361);
       if(land==1){
         float hill=.8*smoothstep(28.,60.,world.y)*(1.-smoothstep(-900.,-500.,world.x));
         surface=mix(surface*(.74+.46*moss),grass,hill);
         soft=.65*hill;
       }
     }
     ground+=w*surface;foliage+=w*soft;
   }
   base=ground*ground;
 }else{
   vec2 face=vec2(abs(N.x)>.55?world.z:world.x,world.y);
   base*=.91+.16*noise(face*2.7);
   if(((g<-.5&&g> -3.5)||(g< -7.5&&g> -10.5))&&abs(N.y)<.4){
     vec2 tangent=normalize(vec2(N.z,-N.x));
     vec2 wall=vec2(dot(world.xz,tangent)/3.5+.31,(world.y-13.6)/3.85);
     vec2 cell=floor(wall),q=fract(wall)-.5;
     float seed=hash(cell+base.xy),width=g< -2.5?.255:.19;
     if(world.y<13.6){width=.39;q.y=(world.y-11.24)/5.8;}
     float aa=clamp(dist*.00023,.006,.23);
     float edge=min(width-abs(q.x),.29-abs(q.y));
     vec2 sash=q+.057*vec2(dot(d.xz,tangent),d.y)/max(.14,-dot(d,N));
     float rim=min(width-abs(sash.x),.29-abs(sash.y));
     float aperture=smoothstep(-aa,aa,edge),visible=smoothstep(-aa,aa,rim);
     float frame=1.-smoothstep(.006,.017+aa,min(abs(sash.x),abs(sash.y-.13)));
     float blind=smoothstep(.28-.43*seed,.3-.43*seed,sash.y);
     paneGlass=visible*(1.-frame*.82)*aperture;
     vec3 interior=vec3(.008,.013,.022)+vec3(.056,.047,.034)*blind;
     base*=.71+.22*(smoothstep(-.067-aa,-.039+aa,edge)-aperture);
     base=mix(base,base*(1.-aperture*.73),aperture);
     base=mix(base,interior,paneGlass);
     emission=paneGlass*lights*vec3(1.,.49,.175)*smoothstep(.69,.86,seed)/(1.+29.*dot(sash,sash));
   }
   // Quay walls: cut stones 1.2 m long and a dark wet foot up to 60 cm, as in the
   // WebGPU shader. Colour is in linear light here, so its factors are squared.
   if(g< -5.1&&g> -5.4){
     float width=max(.02,.8*fwidth(world.y));
     // The half-size mirror pass cannot hold thin joints, so it leaves them out.
     if(abs(N.y)<.5&&mirror>0.){
       vec2 cell=vec2(world.z/1.2+.5*floor(world.y/.6),world.y/.6);
       vec2 gap=(.5-abs(fract(cell)-.5))*vec2(1.2,.6);
       float seam=1.-smoothstep(.4*width,1.4*width,min(gap.x,gap.y));
       float close=1.-smoothstep(70.,260.,dist);
       float shade=(1.-.42*seam*close)*(1.+.11*(hash(floor(cell))-.5)*close);
       base*=shade*shade;
     }
     float tide=1.-smoothstep(.56,.64,world.y+.05*(noise(vec2(world.z*.9,.5))-.5));
     base*=mix(vec3(1.),vec3(.09,.13,.116),tide);
   }
 }
 base=mix(base,vec3(.84,.91,.99),snow*smoothstep(.13,.86,N.y)*(.71+.29*variation));
 // Vertex colours and facade paints were squared for the original linear renderer.
 vec3 paint=sqrt(max(vec3(0.),base));
 float occ=shade(world,N);
 vec3 direct=mix(vec3(1.,.484,.245),vec3(1.,.963,.888),smoothstep(.02,.38,sun.y));
 float light=mix(diffuse,.24+.59*abs(dot(N,sun)),foliage)*occ*smoothstep(-.036,.09,sun.y)*(1.-cloud*.84);
 paint*=mix(vec3(1.),vec3(.99,.94,.79)*(.78+.22*occ),foliage*day());
 paint=mix(vec3(dot(paint,vec3(.254,.672,.074))),paint,1.065);
 vec3 ambient=mix(vec3(.119,.143,.217),vec3(.58,.647,.747),day())*(.83+.18*N.y+.12*foliage);
 ambient+=gi*(.103*day()+.041*dusk())*vec3(1.,.749,.48)*(1.-N.y);
 vec3 c=paint*(ambient+direct*(.63*light)+.72*flash);
 vec3 skyDay=vec3(.30,.37,.50)*(.72+.28*N.y+.25*foliage)+vec3(.16,.13,.10)*max(0.,.35-N.y);
 float green=smoothstep(.02,.14,paint.g-max(paint.r,paint.b));
 vec3 pigment=paint*mix(vec3(.93),vec3(.80,.70,.78),green);
 c=mix(c,daylit(pigment,skyDay,direct*2.1*light),day()*(1.-lights));
 c+=rain*pow(sat(dot(reflect(d,N),sun)),18.)*.26*day();
 c+=emission+paneGlass*day()*vec3(.029,.049,.071)*smoothstep(-.3,.3,reflect(d,N).y);
 if(mark>0.&&mark<24.4||mark>25.2){
   // Sky in the paint and in the car windows.
   vec3 pane=mark==24.?N:normalize(vec3(-d.x,.4,-d.z)),r=reflect(d,pane);
   float coat=.08+.68*pow(1.-sat(-dot(d,pane)),4.);
   vec3 above=mix(haze(),mix(vec3(.004,.008,.022),vec3(.17,.34,.64),day()),smoothstep(.05,.7,r.y));
   vec3 street=vec3(.11,.10,.09)*(.08+day());
   c=mix(mark==24.?c:c*.5,mix(street,above,smoothstep(.03,.24,r.y)),coat);
 }
 if(lights>.01)for(int i=0;i<8;i++){
   vec3 v=world-cars[i].xyz;
   if(dot(v.xz,v.xz)>900.||abs(v.y)>2.5)continue;
   vec2 way=vec2(sin(cars[i].w),cos(cars[i].w));
   float ahead=dot(v.xz,way)-1.95;
   if(ahead<0.)continue;
   float side=(abs(dot(v.xz,vec2(way.y,-way.x))+.03*ahead)-.52)/(.5+.135*ahead);
   float reach=1.55*smoothstep(-.3,1.9,ahead)*exp(-.095*ahead)*(1.-smoothstep(15.,26.,ahead));
   float low=1.-smoothstep(.3,.75+.02*ahead,v.y);
   c+=lights*reach*low*exp(-side*side)*max(0.,max(.8*N.y,-dot(N.xz,way)))*(.004+.9*base)*vec3(1.,.95,.82);
 }
 if(g>0.&&g<27.5)c+=mix(vec3(1.,.685,.312),paint,.55)*min(1.4,g)*(.17+.85*lights);
 if(g>27.5){
   float cover=texture(signs,card,-.5).r;
   if(g>29.5){if(cover<.4)discard;if(g<30.5)c=paint*(.3+1.1*lights);}
   else if(g>28.5)c=mix(vec3(.001,.008,.075),vec3(.8,.83,.87),smoothstep(.25,.7,cover))*(ambient+direct*.6*day());
   else{
     vec3 ink=color.g>.2?vec3(.025,.008,.003):vec3(.9,.73,.35);
     c=mix(paint,ink,smoothstep(.25,.65,cover))*(ambient+direct*.6*day()+.5*lights);
   }
 }
 if(lights>.01){
    if(world.x< -471.&&world.y>29.&&g>=0.&&g<.8){
      vec2 hb=world.xz-vec2(-697.,-337.79);
      vec2 wall=vec2(dot(hb,vec2(.904752,-.42594))-65.,dot(hb,vec2(.42594,.904752))+4.);
      if(abs(wall.y)<83.&&wall.x> -99.&&wall.x<51.){
        float reveal=.29+.71*pow(abs(cos(wall.y*.361+world.y*.013)),4.);
        float falloff=exp(-max(0.,world.y-67.)*.015)*smoothstep(29.,47.,world.y);
        c+=lights*paint*vec3(1.29,.718,.268)*(.23+.79*reveal)*falloff*(1.-.78*abs(N.y))*(1.-.74*paneGlass);
      }
    }
    vec2 rail=world.xz-vec2(175.,-900.5),castle=world.xz-vec2(-308.9,330.1);
    float along=dot(rail,vec2(-.111,.994)),ridge=dot(castle,vec2(.659,.752));
    bool parl=abs(along)<141.&&abs(dot(rail,vec2(.994,.111)))<78.&&world.y>7.;
    float palace=floodZone(world,vec2(-308.9,330.1),.719,vec2(106.,169.),47.,1000.);
    if(g>-.5&&(parl||palace>0.)){
       float column=pow(abs(cos((parl?along:ridge)*.294)),6.);
       float wash=(.39+.71*column)*exp(-max(0.,world.y-(parl?17.:62.))*.011);
       vec3 warm=vec3(1.29,.765,.273);
       float uplight=(1.-.78*abs(N.y))*(1.-.82*paneGlass);
       if(parl){
          float pillars=pow(abs(cos(along*.586)),6.);
          float level=smoothstep(8.,13.,world.y)*exp(-.012*max(0.,world.y-29.));
          wash=mix(wash,(.46+.59*pillars+.25*column)*level,quayNight());
          warm=mix(warm,vec3(1.33,.96,.47),quayNight());
       }
       c+=lights*paint*warm*wash*uplight*(parl?1.:palace);
       if(parl&&abs(along)<18.&&world.y>58.&&paint.r>1.46*paint.g){
          float crown=smoothstep(58.,66.,world.y)*(1.-smoothstep(75.,89.,world.y));
          c+=lights*warm*crown*paint.r*1.51;
       }
    }
    float lit=0.; // pale-stone floodlight already given, so the wall boxes below do not add it twice
    if(all(equal(actor,vec4(0.)))&&g>-.5&&g<.8){
       float z=floodZone(world,vec2(790.,-203.),.138,vec2(52.,40.),11.,96.);          // Basilica
       z=max(z,.9*floodZone(world,vec2(341.,1360.),.55,vec2(150.,70.),118.,185.));  // Citadella + Liberty Statue
       z=max(z,.75*floodZone(world,vec2(698.,1678.),.117,vec2(60.,55.),9.,60.));   // Hotel Gellért
       z=max(z,.75*floodZone(world,vec2(944.,1918.),.659,vec2(88.,22.),9.,50.));   // BME
       z=max(z,.75*floodZone(world,vec2(1092.,1443.),.685,vec2(78.,40.),9.,42.));  // Corvinus
       z=max(z,.75*floodZone(world,vec2(1120.,1320.),.68,vec2(42.,24.),9.,45.));   // Market Hall front
       z=max(z,.70*floodZone(world,vec2(634.,1540.),0.,vec2(38.,46.),8.,48.));     // Cave church
       z=max(z,.60*floodZone(world,vec2(-212.2,261.4),.719,vec2(22.,156.),20.,80.)); // Castle lower walls + round towers
       c+=lights*paint*vec3(.86,.60,.31)*z*(.45+.35*(1.-abs(N.y)))*(1.-.8*paneGlass);
       float b=floodZone(world,vec2(859.4,1473.7),.6513,vec2(172.,13.),3.,62.);
       b=max(b,.8*floodZone(world,vec2(1495.4,2244.),.6175,vec2(192.,15.),2.,22.));
       b=max(b,floodZone(world,vec2(465.,876.),.472,vec2(205.,16.),3.,75.));
       b=max(b,floodZone(world,vec2(12.,1.),.282,vec2(200.,14.),1.,14.)*(1.-smoothstep(9.,14.,world.y)));
       // Margaret Bridge stone feet: one box for each arm of the elbow.
       float m=floodZone(world,vec2(-87.,-1743.2),.029,vec2(96.,18.),1.,9.);
       m=max(m,floodZone(world,vec2(86.8,-1705.9),-.476,vec2(88.,18.),1.,9.));
       b=max(b,m*(1.-smoothstep(9.,12.,world.y)));
       c+=lights*paint*vec3(.92,.80,.58)*b*.85*(1.-.82*abs(N.y));
       lit=z;
    }
    // Brick, plaster and rock (materials -4 to -6) at about half the brightness. Pale trim
    // inside the same boxes is lifted to match. Flat ground stays dark.
    if(all(equal(actor,vec4(0.)))&&g> -6.5&&g<.8&&(g< -3.5||g>-.5)){
       float w=floodZone(world,vec2(892.6,1957.8),.659,vec2(70.,100.),9.,45.);        // BME, all wings
       w=max(w,floodZone(world,vec2(1112.,1426.5),.685,vec2(34.,88.),9.,42.));      // Corvinus, side wings
       w=max(w,floodZone(world,vec2(1164.5,1375.),.68,vec2(38.,76.),9.,45.));       // Market Hall walls
       w=max(w,floodZone(world,vec2(1381.,2708.),.194,vec2(58.,80.),9.,45.));       // ELTE North
       w=max(w,floodZone(world,vec2(1430.,2965.),.194,vec2(55.,60.),9.,45.));       // ELTE South
       w=max(w,floodZone(world,vec2(634.,1540.),0.,vec2(45.,50.),8.,48.));          // Cave church rock
       if(g< -5.5){ // Gellért cliffs. The hill's grass has the same material, so keep only stone colours.
          w=max(w,floodZone(world,vec2(439.,1344.),.55,vec2(50.,285.),19.,130.))*smoothstep(-.01,.025,sqrt(color).r-sqrt(color).g);
       }
       c+=lights*paint*vec3(.86,.60,.31)*max(0.,.5*w-lit)*(.45+.35*(1.-abs(N.y)))*(1.-smoothstep(.8,.95,N.y))*(1.-.8*paneGlass);
    }
    // The Chain Bridge's original tower lights sit above its low foot lights.
    float bridge=abs(dot(world.xz-vec2(12.,1.),vec2(.278,.96)));
    if(bridge<14.&&length(world.xz)<225.&&world.y>9.)
       c+=lights*vec3(.93,.654,.304)*(.36*paint+.096);
    if(g< -4.5&&g> -5.5)c+=lights*vec3(1.,.685,.312)*.035;
    vec2 spot=textureLod(lampMap,(world.xz+vec2(3072.,3584.))/8192.,0.).rg;
    float drop=spot.g*255.-world.y;
    float pool=spot.r*smoothstep(-.8,.5,drop)*exp(-.13*max(0.,drop-5.));
    c+=lights*(1.-quayNight())*pool*(paint+.03)*vec3(.86,.60,.35)*(.30+.70*max(N.y,0.))*(1.-.7*paneGlass);
 }
 if(lights>.01&&world.x>1390.&&world.x<1540.&&world.y>6.){
   bool ship=world.z>1000.;
   vec3 local=world-(ship?vec3(1461.6,10.,2489.7):vec3(1493.,10.,228.));
   if(dot(local,local)<700.){
     vec3 l=local-vec3(3.4*sin(time*1.2),2.,ship?0.:6.);
     vec3 r=local-vec3(-3.6,2.,ship?2.:9.);
     vec3 wash=vec3(1.21,.184,.23)*exp(-.024*dot(l,l))+vec3(.18,.42,1.16)*exp(-.019*dot(r,r));
     c+=lights*(base*(vec3(.28,.12,.094)+wash)+.019*wash+.038*wash*pow(1.-sat(abs(dot(N,d))),2.));
   }
 }
 if(lights>.01&&world.y<7.&&abs(actor.y)<.2&&length(actor.xz)>.1){
    c+=lights*(base*vec3(.26,.207,.17)+vec3(.22,.113,.039)*float(base.b>base.r*1.81&&world.y>1.61&&world.y<4.21));
 }
 float above=smoothstep(360.,1100.,eye.y)*smoothstep(.52,.92,-forward.y);
 float valley=exp(-max(0.,world.y-10.)*.015);
 float mist=fog*(.72+.65*valley)+rain*.42;
 float density=(.00019+.00012*dusk())*mix(1.,.13,above)+.00112*mist*mix(1.,.42,above);
 float air=(1.-exp(-density*dist))*(.83+.14*valley);
 pixel=vec4(cityGrade(mix(c,cityHaze(d),sat(air))),1.);
}`
  const city = program(vertex, cityShade)
  const water = program(
    plane,
    screen +
      `
void main(){
 vec3 d=ray();if(d.y>=0.)discard;
 float t=-eye.y/d.y;
 gl_FragDepth=1.-.25/(t*dot(d,forward));
 vec2 p=eye.xz+d.xz*t;
 vec2 flow=p*vec2(.55,1.27)+vec2(time*.31,-time*.73);
 float a=noise(flow*.39+time*.23),b=noise(flow+a),fine=noise(flow*3.7-time*.43);
 vec2 slope=vec2(a+b-1.,b+fine-1.);
 slope+=rain*(vec2(noise(p*7.+time*2.),fine)-.5);
 float foam=0.;
 for(int i=0;i<7;i++){
   vec4 w=wakes[i];vec2 q=w.xy-p;
   float aft=dot(q,w.zw);
   if(aft<0.||aft>127.)continue;
   float side=abs(dot(q,vec2(-w.w,w.z)));
   float trail=side-.28*aft;
   float force=smoothstep(0.,12.,aft)*(1.-smoothstep(23.,127.,aft));
   slope.y+=sin(trail*3.4)*exp(-abs(trail)*.22)*force;
   foam+=force*(exp(-abs(trail)*.49)+.74*exp(-side*.23));
 }
 vec2 offset=slope*vec2(.012,.046)*(.55+.61*rain)*(.43+90./(100.+t));
 vec3 reflected=texture(reflection,uv+offset).rgb;
 vec3 river=mix(vec3(.043,.092,.137),vec3(.157,.297,.258),day())*(.87+.17*a);
 float fresnel=pow(1.-abs(d.y),3.);
 vec3 c=mix(river,reflected*(.88+.21*fine),.35+.51*fresnel);
 float night=quayNight()*(1.-smoothstep(320.,490.,length(p-vec2(-45.,-925.))));
 if(night>.001){
   vec2 drift=p-vec2(.085,.82)*time;
   float chop=noise(vec2(drift.x*2.7+drift.y*.38-time*1.28,drift.y*.99)+b*.55)-.5;
   float farMix=smoothstep(45.,240.,t);
   float ripple=.12*(b-.5)+.18*chop+.066*(fine-.5);
   vec2 taps=uv+vec2(.009*slope.x,ripple+.024*slope.y)*(.5/lens);
   vec2 fan=vec2(.001,.012+.035*farMix)*(.5/lens);
   vec3 core=textureLod(reflection,taps,0.).rgb;
   vec3 blur=.5*(textureLod(reflection,taps+fan,0.).rgb+textureLod(reflection,taps-fan,0.).rgb);
   vec3 glimmer=sqrt(mix(core*core,blur*blur,.23+.5*farMix));
   c=mix(c,vec3(.009,.012,.019)+glimmer*(.23+.66*fresnel)*(.83+.35*fine),night);
 }
 float spark=sat(dot(reflect(d,normalize(vec3(slope.x*.075,1.,slope.y*.088))),sun));
 c+=vec3(1.,.76,.42)*(pow(spark,470.)*.45+pow(spark,5500.)*1.8)*(1.-storm())*day();
 c=mix(c,vec3(.18+.7*day()),sat(foam*(.16+.83*fine)));
 pixel=vec4(mix(c,grade(haze()),1.-exp(-t*(.00005+.0016*fog)*mix(1.,.35,smoothstep(360.,1100.,eye.y)*smoothstep(.52,.92,-forward.y)))),1.);
}`
  )
  const tex = gl.TEXTURE_2D
  function upload(unit, image, w, h) {
    const id = gl.createTexture()
    gl.activeTexture(gl.TEXTURE0 + unit)
    gl.bindTexture(tex, id)
    if (unit === 3 || unit === 6) gl.texImage2D(tex, 0, gl.RG8, w, h, 0, gl.RG, gl.UNSIGNED_BYTE, image)
    else if (w) gl.texImage2D(tex, 0, gl.RGBA, w, h, 0, gl.RGBA, gl.UNSIGNED_BYTE, image)
    else gl.texImage2D(tex, 0, gl.RGBA, gl.RGBA, gl.UNSIGNED_BYTE, image)
    gl.texParameteri(tex, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE)
    gl.texParameteri(tex, gl.TEXTURE_WRAP_S, unit < 2 ? gl.REPEAT : gl.CLAMP_TO_EDGE)
    gl.texParameteri(tex, gl.TEXTURE_MIN_FILTER, unit < 3 ? gl.LINEAR_MIPMAP_LINEAR : gl.LINEAR)
    if (unit < 3) gl.generateMipmap(tex)
    return id
  }
  upload(0, assets.day)
  upload(1, assets.dusk)
  upload(2, assets.leaves, 2048, 1024)
  upload(3, assets.roads, 2048, 2304)
  gl.activeTexture(gl.TEXTURE5)
  gl.bindTexture(tex, gl.createTexture())
  gl.texImage2D(tex, 0, gl.R8, 768, 960, 0, gl.RED, gl.UNSIGNED_BYTE, assets.signs)
  gl.texParameteri(tex, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE)
  gl.texParameteri(tex, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE)
  gl.generateMipmap(tex)
  const target = gl.FRAMEBUFFER,
    rb = gl.RENDERBUFFER
  // A GPU setup failure may leave a map with WebGPU-only shop lighting.
  const { lampN, lampBytes } = await (assets.device ? prepareLighting(assets.meta, false) : assets.lighting)
  upload(6, lampBytes, lampN, lampN)
  const depthSize = handset ? 1536 : 4096,
    sunBuffer = gl.createFramebuffer()
  gl.activeTexture(gl.TEXTURE7)
  gl.bindTexture(tex, gl.createTexture())
  gl.texStorage2D(tex, 1, gl.DEPTH_COMPONENT24, depthSize, depthSize)
  gl.texParameteri(tex, gl.TEXTURE_COMPARE_MODE, gl.COMPARE_REF_TO_TEXTURE)
  gl.texParameteri(tex, gl.TEXTURE_COMPARE_FUNC, gl.LEQUAL)
  gl.texParameteri(tex, gl.TEXTURE_MIN_FILTER, gl.LINEAR)
  gl.texParameteri(tex, gl.TEXTURE_MAG_FILTER, gl.LINEAR)
  gl.texParameteri(tex, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE)
  gl.texParameteri(tex, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE)
  gl.bindFramebuffer(target, sunBuffer)
  gl.framebufferTexture2D(target, gl.DEPTH_ATTACHMENT, tex, gl.getParameter(gl.TEXTURE_BINDING_2D), 0)
  gl.drawBuffers([gl.NONE])
  gl.readBuffer(gl.NONE)
  let prevSun = -1,
    origin = [0, 0, 0],
    axis = [0, 1, 0],
    across = [1, 0, 0],
    vertical = [0, 0, 1],
    radius = 68
  const fb = gl.createFramebuffer(),
    depth = gl.createRenderbuffer(),
    image = upload(4, null, 1, 1)
  gl.bindFramebuffer(target, fb)
  gl.framebufferTexture2D(target, gl.COLOR_ATTACHMENT0, tex, image, 0)
  gl.bindRenderbuffer(rb, depth)
  gl.framebufferRenderbuffer(target, gl.DEPTH_ATTACHMENT, rb, depth)
  let width = 0,
    height = 0
  gl.bindBuffer(gl.ARRAY_BUFFER, gl.createBuffer())
  gl.bufferData(gl.ARRAY_BUFFER, assets.city, gl.STATIC_DRAW)
  gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, gl.createBuffer())
  // WebGL 2 lacks baseVertex. Expand one block at a time at upload.
  const { block, bases } = assets.geometry
  gl.bufferData(gl.ELEMENT_ARRAY_BUFFER, assets.indices.length * 4, gl.STATIC_DRAW)
  const scratch = new Uint32Array(block)
  for (let k = 0; k < bases.length; k++) {
    const first = k * block,
      n = Math.min(block, assets.indices.length - first)
    for (let i = 0; i < n; i++) scratch[i] = bases[k] + assets.indices[first + i]
    gl.bufferSubData(gl.ELEMENT_ARRAY_BUFFER, first * 4, scratch, 0, n)
  }
  for (const [i, size, type, normalized, offset] of [
    [0, 3, gl.FLOAT, false, 0],
    [1, 4, gl.BYTE, false, 12],
    [2, 4, gl.UNSIGNED_BYTE, true, 16],
  ]) {
    gl.enableVertexAttribArray(i)
    gl.vertexAttribPointer(i, size, type, normalized, 20, offset)
  }
  gl.enable(gl.DEPTH_TEST)
  gl.depthFunc(gl.LEQUAL)
  const folks = folkGL(gl, assets, program, cityShade)
  const objects = assets.meta.objects
  const wakes = new Float32Array(28),
    beams = new Float32Array(32)
  function draw(frame) {
    const W = canvas.width,
      H = canvas.height,
      Y = Math.tan((frame.fov * Math.PI) / 360)
    if (width !== Math.ceil(W / 2) || height !== Math.ceil(H / 2)) {
      width = Math.ceil(W / 2)
      height = Math.ceil(H / 2)
      gl.texImage2D(tex, 0, gl.RGBA, width, height, 0, gl.RGBA, gl.UNSIGNED_BYTE, null)
      gl.renderbufferStorage(rb, gl.DEPTH_COMPONENT24, width, height)
    }
    const focus = frame.eye.map(
      (v, i) => v + frame.forward[i] * Math.min(frame.range, frame.range > 1500 ? 1500 : 650)
    )
    const update =
      frame.sun[1] > -0.02 &&
      (prevSun < 0 ||
        frame.time < prevSun ||
        frame.time - prevSun > 0.12 ||
        Math.hypot(...origin.map((x, i) => x - focus[i])) > 4 ||
        Math.abs(axis[1] - Math.max(0.1, frame.sun[1])) > 0.008)
    if (update) {
      origin = focus
      radius = clamp(frame.range * 0.76, 68, 2100)
      prevSun = frame.time
      axis = unit([frame.sun[0], Math.max(0.1, frame.sun[1]), frame.sun[2]])
      across = unit([-axis[2], 0, axis[0]])
      vertical = cross(across, axis)
    }
    function use({ id, loc }, sign) {
      gl.useProgram(id)
      if (loc.lens) gl.uniform2f(loc.lens, (Y * W) / H, Y)
      if (loc.filmSize) gl.uniform2f(loc.filmSize, W, H)
      if (loc.sunFocus) {
        gl.uniform4f(loc.sunFocus, ...origin, radius)
        gl.uniform3fv(loc.sunAxis, axis)
        gl.uniform3fv(loc.sunRight, across)
        gl.uniform3fv(loc.sunUp, vertical)
      }
      if (loc.mirror) gl.uniform1f(loc.mirror, sign)
      for (const k of ['eye', 'right', 'up', 'forward', 'sun']) if (loc[k]) gl.uniform3fv(loc[k], frame[k])
      for (const k of ['rain', 'snow', 'season', 'fog', 'cloud', 'flash', 'time', 'hour', 'gi'])
        if (loc[k]) gl.uniform1f(loc[k], Number(frame[k]) || 0)
    }
    for (const sign of update ? [0, -1, 1] : [-1, 1]) {
      const cast = sign === 0,
        reflect = sign < 0,
        pass = cast ? shadow : city
      gl.bindFramebuffer(target, cast ? sunBuffer : reflect ? fb : null)
      gl.viewport(0, 0, cast ? depthSize : reflect ? width : W, cast ? depthSize : reflect ? height : H)
      gl.clear(gl.DEPTH_BUFFER_BIT)
      if (!cast) {
        use(sky, sign)
        gl.drawArrays(gl.TRIANGLES, 0, 3)
      }
      use(pass, sign)
      gl.uniform4f(pass.loc.actor, 0, 0, 0, 0)
      gl.uniform4uiv(pass.loc.hide, frame.folk?.hide ?? [0, 0, 0, 0])
      beams.fill(-9999)
      frame.actors
        .filter(isCar)
        .sort((a, b) => a.near - b.near)
        .slice(0, 8)
        .forEach((a, i) => beams.set([...a.pos, a.yaw], 4 * i))
      if (!cast) gl.uniform4fv(pass.loc.cars, beams)
      for (const [start, count] of cast ? frame.shadowTiles : reflect ? frame.mirrorTiles : frame.tiles)
        gl.drawElements(gl.TRIANGLES, count, gl.UNSIGNED_INT, 4 * start)
      wakes.fill(0)
      let index = 0
      let lastCurve = 0
      for (const actor of frame.actors) {
        const { key, pos, yaw, visible, bend, longCar, slope } = actor
        const [start, count] = objects[key]
        if (visible) {
          const curve = railFlags(bend, longCar, slope)
          if (curve !== lastCurve) {
            gl.uniform1ui(pass.loc.tramCurve, curve)
            lastCurve = curve
          }
          gl.uniform4f(pass.loc.actor, ...pos, actorYaw(actor, frame.time))
          gl.drawElements(gl.TRIANGLES, count, gl.UNSIGNED_INT, 4 * start)
        }
        if (key.endsWith('boat') && index < 28) {
          wakes.set([pos[0], pos[2], Math.sin(yaw), Math.cos(yaw)], index)
          index += 4
        }
      }
      if (lastCurve) gl.uniform1ui(pass.loc.tramCurve, 0)
      if (!cast && frame.folk?.count) {
        use(folks, sign)
        gl.uniform4fv(folks.loc.cars, beams)
        folks.draw(frame)
      }
    }
    use(water, 1)
    gl.uniform4fv(water.loc.wakes, wakes)
    gl.drawArrays(gl.TRIANGLES, 0, 3)
  }
  return { draw, name: 'WebGL 2' }
}
