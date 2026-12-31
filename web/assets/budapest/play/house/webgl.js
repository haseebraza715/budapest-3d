// WebGL 2 fallback with inline GLSL shaders.
// WebGL 2 edition. Reflect the world about river level with the same lens,
// then refract the on-screen lookup by a moving slope field and boat wakes.
async function makeGL(canvas, assets) {
  const gl = canvas.getContext('webgl2', { alpha: false, antialias: true, preserveDrawingBuffer: false })
  if (!gl) throw Error('WebGL 2 unavailable')
  const head = `#version 300 es
precision highp float;
uniform vec3 eye,right,up,forward,sun;
uniform float time,rain,cloud,snow,fog,season,flash,gi,mirror,room;
uniform vec2 lens;
uniform vec4 actor;
uniform sampler2D dayMap,duskMap,leaves,roads,reflection;
uniform vec4 wakes[7];
uniform highp sampler2DArray artMap;
float sat(float x){return clamp(x,0.,1.);}
float day(){return smoothstep(-.13,.18,sun.y);}
float storm(){return sat(cloud*.61+rain*.58+snow*.32);}
float amber(){return 1.-smoothstep(.02,.34,abs(sun.y));}
vec3 haze(){
  vec3 clear=mix(vec3(.62,.79,.96),vec3(1.1,.53,.31),amber()*.73);
  return mix(vec3(.019,.035,.076),mix(clear,vec3(.49,.58,.66),storm()),day())+flash;
}
vec3 grade(vec3 c){
  c=max(vec3(0),c);
  c=c*(2.51*c+.03)/(c*(2.43*c+.59)+.14);
  return pow(clamp(c,0.,1.),vec3(.465));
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
    for (const [i, k] of ['dayMap', 'duskMap', 'leaves', 'roads', 'reflection', 'artMap'].entries())
      if (loc[k]) gl.uniform1i(loc[k], i)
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
      `
void main(){
 vec3 d=ray();d.y*=mirror;
 float a=atan(d.x*sun.z-d.z*sun.x,dot(d.xz,sun.xz)+1e-8)/6.2831853;
 float h=sat(d.y),pitch=asin(h);
 float y=atan(h*clamp(1.54*length(sun.xz)/max(.14,sun.y),.7,2.6),sqrt(max(0.,1.-h*h)));
 vec3 noon=2.*pow(textureLod(dayMap,vec2(.88135+a,.899*(1.-.63662*y)),0.).rgb,vec3(2.2));
 vec3 evening=3.*pow(textureLod(duskMap,vec2(.6012+a,1.-.63662*(pitch+.47*(.0706-clamp(sun.y,-.05,.19))*(1.-h))),0.).rgb,vec3(2.2));
 vec3 c=mix(evening*mix(vec3(.008,.018,.051),vec3(.76,.49,.38),day()),noon*vec3(.84,1.,1.15),smoothstep(.075,.36,sun.y));
 float drift=noise(d.xz/(h+.14)*2.+time*.006);
 c=mix(c,haze()*(.49+drift*.56),storm()*.84);
 c=mix(c,haze(),sat(.42+fog*.52+rain*.26)*exp(-h*7.));
 float r=length(sun-d);
 c+=mix(vec3(1.,.83,.64),vec3(1.,.43,.15),amber())*(.54*exp(-r*6.)+2.1*exp(-r*45.)+6.*(1.-smoothstep(.008,.012,r)))*smoothstep(-.065,.02,sun.y)*(1.-storm());
 c+=flash*.55;
 c+=vec3(.011,.019,.028)*smoothstep(-.24,-.14,sun.y)*(1.-smoothstep(-.11,.01,sun.y));
 pixel=vec4(grade(c),1.);
}`
  )
  const city = program(
    `
uniform highp uint tramCurve;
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
out vec3 world,n,color;out float accessLight;
out vec2 card;
flat out float g;
void main(){
 float a=actor.w;
 mat2 rot=mat2(cos(a),-sin(a),sin(a),cos(a));
 world=pos;n=normalGlow.xyz/127.;
 if(tramCurve!=0u){
   uint incline=tramCurve>>18u;
   if(incline>0u)world.y+=pos.x*(float(incline)-128.)*.001;
   vec4 bend=tramFrame(pos.xz,tramCurve&262143u);
   mat2 steer=mat2(bend.z,-bend.w,bend.w,bend.z);
   world.xz=steer*pos.xz+bend.xy;n.xz=steer*n.xz;
 }
 world.xz=rot*world.xz;world+=actor.xyz;
 n.xz=rot*n.xz;
 accessLight=room>0.?(rgba.w>0.?rgba.w*1.574:1.):1.-floor(rgba.w*255./16.)*.044;color=rgba.rgb*rgba.rgb;g=normalGlow.w*.25;
 float k=round(rgba.w*255.);
 vec2 corner=vec2(float(k==1.||k==2.),step(2.,k));
 float tile=-g-20.;
 card=(vec2(mod(tile,4.),floor(tile/4.))+corner*.996+.002)/vec2(4.,2.);
 if(g< -19.)world.xz+=vec2(.07,.033)*corner.y*sin(dot(world.xz,vec2(.18,.13))-time*1.6);
 vec3 q=world*vec3(1.,mirror,1.)-eye;
 float z=dot(q,forward);
 gl_Position=vec4(dot(q,right)/lens.x,dot(q,up)/lens.y,z-.246,z);
}`,
    `
in vec3 world,n,color;in float accessLight;
in vec2 card;
flat in float g;
out vec4 pixel;
vec3 artworkAt(int id,vec2 uv){
 vec3 color=texture(artMap,vec3(clamp(uv,vec2(.003),vec2(.997)),float(id))).rgb;
 return color*color;
}
float bay(float z,float width){return z-width*round(z/width);}
vec3 pigment(vec3 c){
 vec3 p=world;
 if(room==1.&&g== -1.){
    if(p.y>24.55){
        bool mid=abs(p.z)<2.75;
        float dz=mid?-p.z:sign(p.z)*7.79-p.z;
        return artworkAt(mid?1:(p.z<0.?0:9),vec2(p.x/5.38,dz/(mid?4.76:8.78))*(p.z<2.75?1.:-1.)+.5)*(p.z<2.75?1.54:2.36);
    }
    if(abs(p.z)>21.45&&p.y>14.)return artworkAt(0,vec2((abs(p.x)-5.6)/4.32,(16.95-p.y)/5.24)+.5)*.75;
 }
 if(room==3.&&g== -1.&&p.z< -13.34&&abs(p.x)>4.31&&abs(p.x)<11.70&&abs(p.y-4.825)<1.205){
    return artworkAt(p.x<0.?4:5,vec2((p.x-sign(p.x)*8.)/7.35,(4.825-p.y)/2.39)+.5)*1.77;
 }
 if(room==4.&&g==1.&&p.y<.055){
    float x=abs(p.x);
    vec2 mainUV=abs(fract(vec2(x/4.58,p.z/1.14))*2.-1.);
    if(x>=2.29&&x<3.2)return artworkAt(11,vec2(1.-(x-2.29)/.91,abs(fract(p.z/4.4)*2.-1.)))*1.31;
    return artworkAt(10,mainUV)*1.04;
 }
 if(room==4.&&g== -1.&&p.y>9.6&&abs(p.x)<2.32){
    vec2 uv=vec2(p.x/4.63,-bay(p.z,4.)/4.)+.5;
    return artworkAt(8,p.z<0.?1.-uv:uv)*3.56;
 }
 if(g==1.5){
    if(room==1.&&abs(p.x)>10.48){
       float dx=bay(p.z-3.75,7.5);
       if(p.y>18.12)return artworkAt(3,vec2(dx,19.13-p.y)/1.46+.5);
       return artworkAt(2,vec2(abs(dx)/1.92,(18.07-p.y)/6.5));
    }
    if(room==7.&&p.x< -2.66)return artworkAt(2,vec2((abs(bay(p.z-1.975,3.95))-.067)/1.304,(4.03-p.y)/2.89));
    if(room==4.)return mix(c,artworkAt(2,vec2((abs(bay(p.z,4.))-.095)/1.26,(6.15-p.y)/3.87)),.82);
    if(room==2.){
       float a=bay(atan(p.x,p.z),.39269908);
       float v=p.y>9.?(17.605-p.y)/4.861:(5.31-p.y)/4.10;
       return mix(c,artworkAt(2,vec2((abs(sin(a)*length(p.xz))-.069)/1.135,abs(v))),.75);
    }
 }
 return c;
}
void main(){
 if(mirror<0.&&world.y<0.)discard;
 vec3 d=world-eye*vec3(1.,mirror,1.);float dist=length(d);d/=max(.01,dist);
 vec3 base=color,N=normalize(n);if(dot(d,N)>0.)N=-N;
 if(room>0.){
   base=pigment(base);
   vec2 uv=abs(N.y)>.6?world.xz:vec2(abs(N.x)>.5?world.z:world.x,world.y);
   float tile=noise(uv*10.3)-.5, grain=noise(uv*vec2(37.,2.9))-.5;
   vec3 warm=vec3(1.,.703,.424),blue=vec3(.73,.85,1.);
   float daylight=day();
   vec3 R=reflect(d,N);
   vec3 shine=vec3(0.);
   vec3 light=vec3(.36,.27,.20)*(.89+.14*N.y+.23*gi);
   for(int i=0;i<2;i++){
     float side=i==0?-1.:1.;
     vec3 windowDir=normalize(vec3(side*8.,6.,world.z*.58)-world);
     float incidence=max(dot(N,windowDir),0.);
     light+=blue*(.06+.33*incidence)*daylight;
     shine+=blue*pow(max(0.,dot(R,windowDir)),20.)*.47;
     vec3 dir=normalize(vec3(side*4.,5.,0.)-world);
     light+=warm*max(dot(N,dir),0.)*.35;
     shine+=warm*pow(max(0.,dot(R,dir)),24.);
   }
   if(g==.5)base*=1.+.32*grain;
   if(g==.75)base*=1.+.21*tile;
   vec3 col=base*light*accessLight*accessLight;
   if(g==.25)col+=warm*(.19*abs(sin(12.*atan(R.x,R.z)))+.86*shine);
   else if(g==.75||g==.5||g==1.25)col+=.16*shine;
   if(g>=1.5)col=base*(g>1.9?vec3(2.3,1.85,1.17):vec3(.6+.9*daylight));
   pixel=vec4(pow(max(col,vec3(0.)),vec3(.47)),1.);return;
 }
 float diffuse=max(0.,dot(N,sun)),lights=1.-smoothstep(-.09,.065,sun.y);
 float variation=noise(world.xz*.08);
 vec3 emission=vec3(0.);
 float paneGlass=0.;
 if(g< -19.){
   vec4 leaf=texture(leaves,card,-.65);
   if(leaf.a+.12*leaf.b<.41)discard;
   vec3 detail=leaf.rgb/leaf.a;
   if(season>2.5&&detail.b<.5&&variation<.74)discard;
   if(season<.5)base*=vec3(1.27,1.24,.96);
   if(season>1.5)base=mix(base,vec3(.48,.06+.21*variation,.013),.47+.49*detail.g);
   base=mix(base*vec3(.78+.41*detail.g,.86,.7),vec3(.079,.054,.034),detail.b)
      *(.23+detail.r*detail.r*1.48)*(.64+.47*variation);
   diffuse=.28+.66*abs(dot(N,sun));
 }else if(g< -15.){
   ivec2 coord=ivec2(floor(world.xz+vec2(3072.,3584.)));
   int cat=0;
   if(all(greaterThanEqual(coord,ivec2(0)))&&all(lessThan(coord,ivec2(8192)))){
     ivec2 tile=ivec2(texelFetch(roads,coord/4,0).rg*255.+.5);
     ivec2 cell=ivec2(tile.x*8+(coord.y%4)*2+(coord.x%4)/2,2048+tile.y);
     cat=int(round(texelFetch(roads,cell,0)[coord.x%2]*255.));
   }
   base=mix(vec3(.026,.074,.025),vec3(.15,.23,.053),variation);
   if(cat==4||cat==5)base=vec3(.105,.111,.124);
   if(cat==1||cat==3||cat==6)base=vec3(.235,.207,.17);
   if(cat==7)base=vec3(.03,.14,.15);
   base*=.86+.25*noise(world.xz*1.8);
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
 }
 base=mix(base,vec3(.84,.91,.99),snow*smoothstep(.13,.86,N.y)*(.71+.29*variation));
 vec3 ambient=mix(vec3(.055,.091,.195),vec3(.39,.48,.61),day())*(.75+.25*N.y);
 ambient+=gi*day()*vec3(.082,.054,.033)*(1.-N.y);
 vec3 direct=mix(vec3(1.15,1.03,.86),vec3(1.27,.54,.23),amber());
 vec3 c=base*(ambient+direct*diffuse*smoothstep(-.04,.12,sun.y)*(1.-.85*storm())+flash);
 c*=accessLight;
 c+=rain*pow(sat(dot(reflect(d,N),sun)),18.)*.26*day();
 c+=emission+paneGlass*day()*vec3(.029,.049,.071)*smoothstep(-.3,.3,reflect(d,N).y);
 if(g>0.)c+=base*g*(.08+lights*1.63)*vec3(1.,.67,.29);
 if(lights>0.&&g>=0.&&world.y>8.){
   if(world.x< -471.&&world.y>29.&&g<.8){
     vec2 hb=world.xz-vec2(-697.,-337.79);
     vec2 wall=vec2(dot(hb,vec2(.904752,-.42594))-65.,dot(hb,vec2(.42594,.904752))+4.);
     if(abs(wall.y)<83.&&wall.x> -99.&&wall.x<51.){
       float reveal=.29+.71*pow(abs(cos(wall.y*.361+world.y*.013)),4.);
       float falloff=exp(-max(0.,world.y-67.)*.015)*smoothstep(29.,47.,world.y);
       c+=lights*base*vec3(1.29,.718,.268)*(.23+.79*reveal)*falloff*(1.-.78*abs(N.y));
     }
   }
   vec2 rail=world.xz-vec2(175.,-900.5),castle=world.xz-vec2(-308.9,330.1);
   float along=dot(rail,vec2(-.1112,.9938)),ridge=dot(castle,vec2(.659,.7525));
   bool parl=abs(along)<140.&&abs(dot(rail,vec2(.9938,.1112)))<78.;
   bool royal=abs(ridge)<172.&&abs(dot(castle,vec2(.7525,-.659)))<115.&&world.y>35.;
   bool bridge=abs(dot(world.xz-vec2(12.,1.),vec2(.278,.96)))<13.&&length(world.xz)<210.;
   float beam=.22+.78*pow(abs(cos((royal?ridge:along)*.294)),4.);
   float wash=exp(-max(0.,world.y-(parl?15.:63.))*.014);
   c+=base*lights*vec3(1.17,.465,.084)*(parl?1.:royal?.86:bridge?.55:0.)*beam*wash*(1.-.81*abs(N.y));
   if(parl&&abs(along)<18.&&world.y>58.&&base.r>2.1*base.g){
     float crown=smoothstep(58.,66.,world.y)*(1.-smoothstep(75.,89.,world.y));
     c+=lights*vec3(1.04,.369,.056)*sqrt(base.r)*crown;
   }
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
 float air=1.-exp(-dist*((.00019+.0027*fog)*mix(1.,.15,above)+.00056*rain+.00051*snow));
 pixel=vec4(mix(grade(c),grade(haze()),air),1.);
}`
  )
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
    if (unit === 3) gl.texImage2D(tex, 0, gl.RG8, w, h, 0, gl.RG, gl.UNSIGNED_BYTE, image)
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
  {
    const photos = assets.art
    const g = gl.TEXTURE_2D_ARRAY
    gl.activeTexture(gl.TEXTURE5)
    gl.bindTexture(g, gl.createTexture())
    gl.texStorage3D(g, 8, gl.RGBA8, 512, 512, plateCount)
    for (let j = 0; j < plateCount; j++) {
      const v = readPlate(photos, j)
      gl.texSubImage3D(g, 0, 0, 0, j, 512, 512, 1, gl.RGBA, gl.UNSIGNED_BYTE, new Uint8Array(v.buffer))
    }
    gl.texParameteri(g, gl.TEXTURE_MIN_FILTER, gl.LINEAR_MIPMAP_LINEAR)
    gl.generateMipmap(g)
  }
  const target = gl.FRAMEBUFFER,
    rb = gl.RENDERBUFFER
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
  const objects = assets.meta.objects
  const wakes = new Float32Array(28)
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
    function use({ id, loc }, sign) {
      gl.useProgram(id)
      gl.uniform2f(loc.lens, (Y * W) / H, Y)
      if (loc.mirror) gl.uniform1f(loc.mirror, sign)
      for (const k of ['eye', 'right', 'up', 'forward', 'sun']) if (loc[k]) gl.uniform3fv(loc[k], frame[k])
      for (const k of ['rain', 'snow', 'season', 'fog', 'cloud', 'flash', 'time', 'gi', 'room'])
        if (loc[k]) gl.uniform1f(loc[k], Number(frame[k]) || 0)
    }
    for (const sign of frame.room ? [1] : [-1, 1]) {
      const reflect = sign < 0
      gl.bindFramebuffer(target, reflect ? fb : null)
      gl.viewport(0, 0, reflect ? width : W, reflect ? height : H)
      gl.clear(gl.DEPTH_BUFFER_BIT)
      if (!frame.room) {
        use(sky, sign)
        gl.drawArrays(gl.TRIANGLES, 0, 3)
      } else {
        gl.clearColor(0.025, 0.016, 0.013, 1)
        gl.clear(gl.COLOR_BUFFER_BIT)
      }
      use(city, sign)
      gl.uniform4f(city.loc.actor, 0, 0, 0, 0)
      for (const [start, count] of reflect ? frame.mirrorTiles : frame.tiles)
        gl.drawElements(gl.TRIANGLES, count, gl.UNSIGNED_INT, 4 * start)
      wakes.fill(0)
      let index = 0
      let lastCurve = 0
      for (const { key, pos, yaw, visible, bend, longCar, slope } of frame.actors) {
        const [start, count] = objects[key]
        if (visible) {
          const curve = railFlags(bend, longCar, slope)
          if (curve !== lastCurve) {
            gl.uniform1ui(city.loc.tramCurve, curve)
            lastCurve = curve
          }
          gl.uniform4f(city.loc.actor, ...pos, yaw)
          gl.drawElements(gl.TRIANGLES, count, gl.UNSIGNED_INT, 4 * start)
        }
        if (key.endsWith('boat') && index < 28) {
          wakes.set([pos[0], pos[2], Math.sin(yaw), Math.cos(yaw)], index)
          index += 4
        }
      }
      if (lastCurve) gl.uniform1ui(city.loc.tramCurve, 0)
    }
    if (frame.room) return
    use(water, 1)
    gl.uniform4fv(water.loc.wakes, wakes)
    gl.drawArrays(gl.TRIANGLES, 0, 3)
  }
  return { draw, name: 'WebGL 2' }
}
