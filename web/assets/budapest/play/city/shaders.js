// WGSL sources for this scene. Constants are shared with webgpu.js.
const nightLens = `// A small scattering halo from the brightest stone and practical lamps.
// Read linear radiance before compression. The main and mirror cameras
// share lighting, but only the viewer's lens scatters and tone maps.
@group(0) @binding(0) var film:texture_2d<f32>;
@group(0) @binding(1) var lens:sampler;
@group(0) @binding(2) var spread:texture_2d<f32>;
@group(0) @binding(3) var<uniform> settings:array<vec4f,76>;
@vertex fn plane(@builtin(vertex_index) id:u32)->@builtin(position) vec4f{
 let uv=vec2f(f32((id<<1u)&2u),f32(id&2u));
 return vec4f(uv*2.-1.,0.,1.);
}
fn paper(t:vec2f)->vec3f{return textureSampleLevel(film,lens,t,0.).rgb;}
@fragment fn lamps(@builtin(position) p:vec4f)->@location(0) vec4f{
 let size=vec2f(textureDimensions(film));
 let centre=p.xy/ceil(size*.25);
 if(settings[12].z>.5){
    var sum=vec4f(0.);
    for(var i=0;i<4;i++){
       for(var j=0;j<4;j++){
          let xy=min(vec2i(p.xy)*4+vec2i(i,j),vec2i(size)-1);
          let c=textureLoad(film,xy,0);
          if(c.a> -5.){sum+=vec4f(c.rgb,1.);}
       }
    }
    return sum*.0625;
 }
 var bright=vec3f(0.);
 for(var j=0;j<4;j++){
    for(var k=0;k<4;k++){
      let q=(vec2f(f32(j),f32(k))-1.5)*1.27;
      let l=paper(centre+q/size);
      bright+=max(vec3f(0.),l-.37)*.0625;
    }
 }
 return vec4f(bright,1.);
}
// Obscurance is sampled from the resolved half-float film. Compare
// opposite slopes so a tilted but flat surface does not shade itself.
// The second term casts short shadows upwards behind projecting details.
fn contact(p:vec2f,sz:vec2f,z:f32,jitter:f32)->f32{
  if(settings[11].w<.02 || z==1. || abs(z)>196.){return 1.;}
  let world=max(1.,settings[11].y+z);
  let pixel=2.*world/(sz.y*settings[2].w);
  let extent=clamp(.94/pixel,5.,42.);
  let baseAngle=.59+jitter*.79;
  var dir=vec2f(cos(baseAngle),sin(baseAngle));
  var occ=0.;
  for(var i=0;i<9;i++){
    let k=(f32(i)+.61)/9.;
    let d=round(dir*(1.25+k*k*extent));
    let a=z-textureLoad(film,vec2i(clamp(p+d,vec2f(0.),sz-1.)),0).a;
    let b=z-textureLoad(film,vec2i(clamp(p-d,vec2f(0.),sz-1.)),0).a;
    let reach=.021+length(d)*pixel;
    // Half-float rounding steps must never read as a crevice on a flat wall.
    let raw=vec2f(a,b);
    let block=sign(raw)*max(vec2f(0.),abs(raw)-(.003+.001*abs(z)));
    let slope=block*inverseSqrt(block*block+reach*reach);
    let accept=1.-smoothstep(vec2f(1.15),vec2f(3.35),abs(block));
    let curve=max(0.,dot(slope,accept)-.105);
    let fromBelow=max(0.,select(slope.y*accept.y,slope.x*accept.x,d.y>0.)-.58)*abs(dir.y);
    occ+=curve*.093+fromBelow*.127;
    dir=vec2f(.362375*dir.x-.932033*dir.y,.932033*dir.x+.362375*dir.y);
  }
  return mix(1.,exp(-2.52*occ),settings[11].w);
}

// Focus the long lens on the passengers. A separate coverage channel keeps
// people and railings out of the background gather, even at the silhouette.
fn closeFilm(uv:vec2f,p:vec2f,px:vec4f,size:vec2f,rnd:f32)->vec4f {
 let nearHull=px.a< -102.;
 var col=px.rgb;
 let inv=1./size;
 let aperture=clamp(settings[2].w*.573,4.1,18.2)*size.y/1100.;
 if(!nearHull){
    var blurred=vec4f(0.);
    var spin=vec2f(.83,.558);
    for(var k=0;k<21;k++){
      let i=f32(k);
      let r=aperture*sqrt((i+.37)/21.);
      let c=textureSampleLevel(spread,lens,uv+spin*r*inv,0.);
      blurred+=c*(.86+.19*i/20.);
      spin=vec2f(-.73737*spin.x-.67549*spin.y,.67549*spin.x-.73737*spin.y);
    }
    let backdrop=select(col,blurred.rgb/max(.001,blurred.a),blurred.a>.04);
    col=backdrop*.89;
 }else if(px.a< -160. && px.a> -373.){
    // Hems, sleeves, rail joints and chairs occlude one another on the boat.
    // A depth difference of eight units represents one metre on the hull.
    let pixel=2.*settings[11].y/(size.y*settings[2].w);
    let radius=clamp(.09/pixel,3.,30.);
    var dir=vec2f(cos(3.2*rnd),sin(3.2*rnd));
    var occ=0.;
    for(var i=0;i<10;i++){
       let r=(f32(i)+.67)*.10;
       let delta=round(dir*(1.+radius*r*r));
       let j=vec2i(clamp(p+delta,vec2f(0.),size-1.));
       let k=vec2i(clamp(p-delta,vec2f(0.),size-1.));
       let zz=vec2f(textureLoad(film,j,0).a,textureLoad(film,k,0).a);
       let dz=(vec2f(px.a)-zz)*.125;
       let depth=sign(dz)*max(vec2f(0.),abs(dz)-.029);
       let extent=length(delta)*pixel+.007;
       let cosine=depth*inverseSqrt(depth*depth+extent*extent);
       let quiet=1.-smoothstep(vec2f(.12),vec2f(.55),abs(dz));
       occ+=max(0.,dot(quiet,cosine)-.124);
       dir=vec2f(.362375*dir.x-.932033*dir.y,.932033*dir.x+.362375*dir.y);
    }
    let feather=(paper(uv+inv*.67)+paper(uv-inv*.67))*.5;
    col=mix(col,min(feather,col+.19),.23)*exp(-.142*occ);
 }
 let soft=textureSampleLevel(spread,lens,uv,0.);
 let edge=dot(uv-.5,uv-.5);
 let haze=vec3f(.011,.007,.0044)*min(1.,soft.r);
 let value=pow(max(vec3f(0.),1.094*col+haze),vec3f(.45454545));
 let hi=max(vec3f(0.),value-.746);
 let c=min(value,vec3f(.746))+.254*(1.-exp(-hi/.254));
 let temp=mix(vec3f(.968,1.006,1.093),vec3f(1.022,1.001,.982),smoothstep(.23,.65,c.r));
 return vec4f(c*(1.-.253*edge)*temp+rnd*.019,1.);
}

@fragment fn expose(@builtin(position) p:vec4f)->@location(0) vec4f{
 let size=vec2f(textureDimensions(film));
 let uv=p.xy/size;
 let strength=settings[11].z;
 if(settings[12].z>.5){
   let jitter=fract(52.982*fract(dot(p.xy,vec2f(.06711056,.00583715))))-.5;
   return closeFilm(uv,p.xy,textureLoad(film,vec2i(p.xy),0),size,jitter);
 }
 let scale=clamp(size.y/930.,.66,2.);
 var bloom=textureSampleLevel(spread,lens,uv,0.).rgb*.214;
 for(var k=0;k<12;k++){
    let a=f32(k)*2.399963;
    let radius=(f32(k)+.5)/12.;
    let delta=vec2f(cos(a),sin(a))*(1.7+radius*radius*16.)*scale/size;
    bloom+=textureSampleLevel(spread,lens,uv+delta,0.).rgb*(.09-.049*radius);
 }
 let scratch=fract(52.982*fract(dot(p.xy,vec2f(.06711056,.00583715))))-.5;
 let texel=textureLoad(film,vec2i(p.xy),0);
 let shade=contact(p.xy,size,texel.a,scratch);
 // A small, spatially limited sensor footprint softens subpixel spires
 // while leaving resolved edges and the waterline intact.
 let fsize=vec2f(.7,.7)/size;
 let near=.25*(paper(uv+fsize)+paper(uv-fsize)+paper(uv+fsize*vec2f(1.,-1.))+paper(uv+fsize*vec2f(-1.,1.)));
 let radiance=mix(texel.rgb,near,.277*strength)*shade;
 let veil=smoothstep(.28,1.1,bloom.r);
 let scattered=min(vec3f(2.84),bloom)*vec3f(.068,.054,.039)*(1.+settings[11].w*(.30+1.54*veil));
 let spill=(textureSampleLevel(spread,lens,uv+vec2f(.0,.023),0.).rgb+textureSampleLevel(spread,lens,uv-vec2f(.0,.023),0.).rgb)*.5;
 let glare=.006*min(vec3f(.46),spill);
 let light=1.101*radiance+(scattered+glare)*strength;
 let value=pow(max(mix(radiance,light,strength),vec3f(0.)),vec3f(.45454545));
 let hi=max(vec3f(0.),value-.767);
 let shoulder=min(value,vec3f(.767))+.233*(1.-exp(-hi/.233));
 let c=mix(value,shoulder,strength);
 let edge=dot(uv-.5,uv-.5);
 let warmth=smoothstep(.096,.68,c.r);
 let emulsion=c*(1.-.209*edge)*mix(vec3f(.989,1.01,1.079),vec3f(1.022,1.012,.997),warmth);
 let signal=mix(c,emulsion,strength);
 return vec4f(signal+scratch*.011*strength,1.);
}
`

const wgsl = `// All matrices are orthonormal frames. Angles point east of north.
struct World {
 eye:vec4f, right:vec4f, up:vec4f, look:vec4f, sun:vec4f, air:vec4f,
 screen:vec4f, focus:vec4f, light:vec4f, i:vec4f, j:vec4f, counts:vec4f, actor:array<vec4f,128>, hide:vec4u
};
@group(0) @binding(0) var<uniform> f:World;
@group(0) @binding(1) var filt:sampler;
@group(0) @binding(2) var grove:texture_2d<f32>;
@group(0) @binding(3) var roads:texture_2d<f32>;
@group(0) @binding(4) var midday:texture_2d<f32>;
@group(0) @binding(5) var sunset:texture_2d<f32>;
@group(0) @binding(6) var materials:texture_2d_array<f32>;
@group(0) @binding(7) var stone:sampler;
@group(0) @binding(8) var lampMap:texture_2d<f32>;
@group(0) @binding(9) var signs:texture_2d<f32>;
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
 let background=mix(c,mix(vec3f(.11,.14,.205),vec3f(.734,.763,.771),day()),f.air.z*.88);
 return mix(background,vec3f(.035,.038,.065),f.counts.z)+f.sun.w*.31;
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
 // Light reflected off the low haze above Pest. Projecting onto the
 // direction of the ray keeps the cloud bank still as the camera tilts.
 let vapour=d.xz/max(.039,h+.038);
 let cloudRay=vapour*vec2f(.255,.483)+vec2f(0.,.0031*f.eye.w);
 let broad=noise(cloudRay+27.4);
 let detail=noise(2.34*cloudRay+.72*broad);
 let cloud=.6*broad+.31*detail+.09*noise(7.05*cloudRay+detail);
 let deck=.65*smoothstep(.33,.85,cloud)+.35*wisps;
 let atHorizon=exp(-7.6*h);
 let eastern=smoothstep(.0,.88,d.x);
 let shore=vec3f(.039,.047,.087)*atHorizon;
 let street=vec3f(.058,.034,.016)*deck*exp(-4.2*h)*(.56+.44*eastern);
 let darkBase=vec3f(.014,.017,.027)+.76*shore+street;
 let cloudGlow=(.14+.86*wisps)*red*vec3f(.018,.022,.04)*exp(-h*4.);

 return mix(c,darkBase+cloudGlow+.025*star,f.counts.z)+vec3f(.62,.73,1.)*f.sun.w*.68;
}
fn grade(c:vec3f,pos:vec2f)->vec3f{
 let q=pos/f.screen.xy-.5;
 let v=dot(q,q);
 var col=max(vec3f(0.),c);
 let value=dot(col,vec3f(.21,.72,.07));
 col=mix(vec3f(value),col,1.105);
 col=(col-.23)*1.097+.231;
 col+=vec3f(-.016,.004,.011)*smoothstep(.1,.26,value)*(1.-smoothstep(.26,.55,value));
 col=col*(1.-.11*v)+vec3f(-.005,.002,.014);
 col=mix(col,vec3f(.86)+.14*(vec3f(1.)-exp(-max(vec3f(0.),col-.86)*7.)),smoothstep(vec3f(.795),vec3f(1.),col));
 let display=col+(rand(pos)-.5)*.010;
 if(f.counts.z>.0){
    // Decode the scene signal for linear MSAA, optical spread and roll-off.
    return pow(max(vec3f(0.),mix(display,c,f.counts.z)),vec3f(2.2));
 }
 return display;
}
// Real-light daylight: undo screen gamma, add sun and sky, then a film curve.
fn daylit(c:vec3f,sky:vec3f,sun:vec3f)->vec3f{
  let x=pow(max(c,vec3f(0.)),vec3f(2.2))*(sky+sun);
  let y=x*(2.51*x+.03)/(x*(2.43*x+.59)+.14);
  return pow(clamp(y,vec3f(0.),vec3f(1.)),vec3f(1./2.2));
}
fn sunlight(p:vec3f)->vec3f{
 let v=p-f.focus.xyz;
 return vec3f(dot(v,f.i.xyz)/f.focus.w,dot(v,f.j.xyz)/f.focus.w,.5-dot(v,f.light.xyz)*.00016);
}
fn shade(p:vec3f,n:vec3f)->f32{
 let l=sunlight(p+n*(.125+f.focus.w*.00044));
 let uv=l.xy*vec2f(.5,-.5)+.5;
 var sum=0.;
 for(var j=0;j<4;j++){
  let off=vec2f(f32(j%2)-.5,f32(j/2)-.5);
  sum+=textureSampleCompareLevel(depthMap,testDepth,uv+off*.00059,l.z-.00005);
 }
 return mix(sum*.25,.86,smoothstep(.863,1.,max(abs(l.x),abs(l.y))));
}
struct Input {
 @location(0) p:vec3f,@location(1) normal:vec4i,@location(2) color:vec4f,@builtin(instance_index) id:u32
};
struct Out {
 @builtin(position) clip:vec4f,@location(0) p:vec3f,@location(1) color:vec3f,@location(2) n:vec3f,
 @location(3) @interpolate(flat) tag:f32,@location(4) uv:vec2f,@location(5) @interpolate(flat) mirror:f32,@location(6) @interpolate(flat) finish:f32,@location(7) @interpolate(flat) model:u32,@location(8) ramp:f32
};
fn yaw(p:vec3f,rot:vec2f)->vec3f{return vec3f(dot(p.xz,rot),p.y,p.z*rot.x-p.x*rot.y);}
// Cosine and sine of a heading. Cars carry whole extra turns, see actorYaw.
fn heading(w:f32)->vec2f{let a=w-2.*pi*floor((w+pi)/(2.*pi));return vec2f(cos(a),sin(a));}
// Dipped headlamps of the nearest cars, two cones that melt into one patch.
fn headlamps(p:vec3f,n:vec3f)->f32{
 let code=u32(f.j.w);var sum=0.;
 for(var i=0u;i<code%16u;i++){
    let car=f.actor[code/16u+i];let v=p-car.xyz;
    if(dot(v.xz,v.xz)>900.||abs(v.y)>2.5){continue;}
    let cs=heading(car.w);let q=yaw(v,vec2f(cs.x,-cs.y));let ahead=q.z-1.95;
    if(ahead<0.){continue;}
    let side=(abs(q.x+.03*ahead)-.52)/(.50+.135*ahead);
    let reach=1.55*smoothstep(-.3,1.9,ahead)*exp(-.095*ahead)*(1.-smoothstep(15.,26.,ahead));
    let low=1.-smoothstep(.30,.75+.02*ahead,q.y);
    let facing=max(.80*n.y,-dot(n,vec3f(cs.y,0.,cs.x)));
    sum+=reach*low*exp(-side*side)*max(0.,facing);
 }
 return min(sum,1.6);
}
// What a shiny car sees: road, a soft row of houses, then the sky.
fn carSky(p:vec3f,r:vec3f)->vec3f{
 let roofs=.09+.17*noise(r.xz*3.1+p.xz*.021);
 let house=mix(vec3f(.33,.31,.29),vec3f(.50,.45,.38),noise(r.xz*7.3+p.xz*.05))*(.07+.80*day());
 let road=vec3f(.17,.175,.19)*(.10+.95*day());
 let above=min(sky(normalize(vec3f(r.x,max(r.y,.03),r.z))),vec3f(1.5));
 return mix(mix(road,house,smoothstep(-.10,.03,r.y)),above,smoothstep(roofs-.05,roofs+.06,r.y));
}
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
fn deckPivot(id:u32)->vec2f{
 let anchor=array<vec2f,29>(vec2f(-3.0729,-15.0451), vec2f(-3.2376,-14.2770), vec2f(-1.0160,-13.1905), vec2f(2.9163,-13.5020), vec2f(3.3569,-15.7911), vec2f(-2.8569,-11.3111), vec2f(-2.0404,-11.2503), vec2f(1.6572,-9.6192), vec2f(-2.5886,-7.8884), vec2f(-1.8335,-7.9046), vec2f(-1.1845,-7.8542), vec2f(2.3907,-6.1752), vec2f(-2.8077,-6.0897), vec2f(-2.4488,-4.4258), vec2f(1.4788,-4.3937), vec2f(2.1756,-2.6861), vec2f(1.4338,-2.7172), vec2f(-2.5822,-1.0213), vec2f(-1.9069,-0.9468), vec2f(-2.2628,0.7211), vec2f(2.5337,2.4173), vec2f(-2.7248,2.4875), vec2f(-3.3880,4.2642), vec2f(-3.2131,4.9517), vec2f(3.0466,7.8972), vec2f(-2.9354,10.5732), vec2f(-3.0644,11.3425), vec2f(2.6745,12.1547), vec2f(-0.3987,13.8726));
 return anchor[id];
}
fn world(v:Input,kind:u32)->Out{
 var p=v.p;var n=vec3f(v.normal.xyz)/127.;
 // Cars.h: wheel marks 24.5, 24.75 and 25 stand for three wheelbases.
 if(v.id>0u&&v.normal.w>=98&&v.normal.w<=100){
   let axle=vec3f(0.,.33,sign(p.z)*array<f32,3>(1.23,1.37,1.52)[v.normal.w-98]);
   let roll=floor((f.actor[v.id].w+pi)/(2.*pi))*pi/16.;let c=cos(roll);let s=sin(roll);
   let q=p-axle;p=axle+vec3f(q.x,q.y*c-q.z*s,q.z*c+q.y*s);
   n=vec3f(n.x,n.y*c-n.z*s,n.z*c+n.y*s);
 }
 var g=f32(v.normal.w)*.25;
 var paint=v.color.rgb;
 if(g==26.){
    paint=mix(paint,vec3f(.96,.80,.58),lamps());
    g=.5*lamps();
 }
 if(g==26.5||g==27.){
    // Market clock. Rotate the encoded hand offsets clockwise from noon.
    let a=2.*pi*f.look.w/select(12.,1.,g==27.);
    let q=(round(paint.rg*255.)-128.)*.01;
    let dt=mat2x2f(cos(a),-sin(a),sin(a),cos(a))*q-q;
    p+=vec3f(n.z*dt.x,dt.y,-n.x*dt.x);
    paint=vec3f(.16,.13,.12);g=0.;
 }
 if(v.id>0u){
   if(v.id>=128u){
     let incline=v.id>>25u;
     if(incline>0u){p.y+=p.x*(f32(incline)-64.)*.002;}
     let frame=tramFrame(p.xz,(v.id>>7u)&262143u);
     p=yaw(p,frame.zw)+vec3f(frame.x,0.,frame.y);
     n=yaw(n,frame.zw);
   }
    if(v.id==1u && f.actor[0].x>.5){
       // Movement is applied in hull space in both the forward pass and
       // its mirror. Keep the deck, railing and the water contact together.
       let clock=f.actor[0].y;
       if(p.z< -16.414 && p.y>5.43 && abs(p.x)<.29){
          let trail=saturate((-p.z-16.42)/1.04);
          p.y+=trail*.115*sin(clock*5.72-6.6*trail);
          p.x+=trail*.137*sin(clock*6.21-5.1*trail);
       }

       if(v.normal.w>=80 && v.normal.w<=88){
          let person=u32(round(v.color.w*255.));
          let id=person&31u;
          let phase=f32(id)*4.37;
          let seated=(person&32u)!=0u;
          let time=clock*(.83+.17*sin(phase));
          let upper=smoothstep(select(5.24,5.02,seated),select(5.93,5.58,seated),p.y);
          if(v.normal.w==82 || v.normal.w==83 || v.normal.w==87){
             let pivot=vec3f(deckPivot(id).x,p.y,deckPivot(id).y);
             let turn=(.128*sin(.94*time+phase)+.054*sin(2.15*time+phase*.74))*select(1.,.22,(person&64u)!=0u);
             let cs=vec2f(cos(turn),sin(turn));
             p=pivot+yaw(p-pivot,cs);
             n=yaw(n,cs);
             p.y+=.0035*sin(2.49*time+phase);
          }
          if(v.normal.w>=84 && v.normal.w<=86){
             let gesture=select(.014,.004,(person&64u)!=0u);
             p+=gesture*vec3f(.52*sin(time+phase),sin(2.4*time+phase),.56*cos(1.89*time+phase));
          }
          p+=upper*vec3f(.013*sin(time+phase),.004*cos(2.01*time+phase),.019*sin(time*1.36+phase));
       }else if(p.y>4.387 && p.y<6.24 && abs(p.x)<3.45 && p.z> -14.6 && p.z<11.1 && v.color.w==0.){
          let rgb=vec3u(round(v.color.rgb*255.));
          let color=rgb.x*65536u+rgb.y*256u+rgb.z;
          switch color {
            case 0x984438u,0x496273u,0xd9cabau,0x305958u,0x374050u,0xbc8c52u,0x763948u,0xb0bdcau,0x493d47u,
                 0xe3b08cu,0xbd825fu,0xf2c19bu,0x955738u,0xd0966fu,
                 0x382725u,0x74422au,0xb19367u,0x251e1cu,0x8c8074u,0x542c21u,
                 0x314357u,0x393535u,0x48576au,0x796653u,0x342d2au,0xd7cebeu,0x3d302bu,0x945547u: {
                 p=vec3f(0.,4.45,0.);
            }
            default: {}
          }
       }
       let roll=.0041*sin(1.86*clock)+.0016*sin(3.01*clock+.61);
       let pitch=.00174*sin(1.47*clock+.94);
       p+=vec3f(-p.y*roll,p.x*roll+p.z*pitch,-p.y*pitch);
    }
   let anim=f.actor[v.id&127u];let cs=vec2f(cos(anim.w),sin(anim.w));
   p=yaw(p,cs)+anim.xyz;n=yaw(n,cs);
 }
 var k=round(v.color.w*255.);
 // 128..223 marks a baked figure; 239 and below 128 keep their old meanings.
 var gone=false;
 if(v.id==0u && g<27.5 && k>=128. && k<224.){
    let tag=u32(k)-128u;
    // Tags repeat far apart, so only the copy near the camera may vanish.
    gone=(f.hide[tag/32u]&(1u<<(tag%32u)))!=0u && distance(v.p,f.eye.xyz)<28.;
    k=0.;
 }
 var uv=vec2f(select(0.,1.,k==1.||k==2.),select(0.,1.,k>=2.));
 if(g< -19.5){
    let gust=sin(.195*p.x+.166*p.z-1.54*f.eye.w)+.47*sin(.78*p.z-.42*p.x-1.78*f.eye.w);
    p+=vec3f(.055,.017,.03)*gust*(1.15-uv.y*.8)*(1.+f.air.x);
    let tile=i32(round(-g-20.));
    uv=(vec2f(f32(tile%4),f32(tile/4))+.016+.968*uv)*vec2f(.25,.5);
 }
 if(g>27.5){
    // Letters (tags 30 and 31), street names (29) and shop signs (28): the byte is a picture cell and a corner.
    let cell=u32(k)/4u;let corner=u32(k)%4u;
    var from_=vec2f(f32(cell%4u)*192.,704.+f32(cell/4u)*32.);var size=vec2f(192.,32.);
    if(g>29.5){from_=vec2f(f32(cell%16u)*48.,512.+f32(cell/16u)*64.);size=vec2f(48.,64.);}
    else if(g<28.5){from_=vec2f(f32(cell%4u)*192.,f32(cell/4u)*32.);}
    let unit=vec2f(select(0.,1.,corner==1u||corner==2u),select(0.,1.,corner<2u));
    uv=(from_+.5+unit*(size-1.))/vec2f(768.,960.);
    k=0.;
 }
 var q=p;
 if(kind==1u){q.y=-p.y;}
 let d=q-f.eye.xyz;
 var clip=vec4f(dot(d,f.right.xyz)*f.right.w,dot(d,f.up.xyz)*f.up.w,.28,dot(d,f.look.xyz));
 if(kind==2u){clip=vec4f(sunlight(p),1.);}
 if(gone){clip=vec4f(2.,2.,2.,1.);}
 return Out(clip,p,paint,n,g,uv,f32(kind),select(k,0.,g< -19.5),v.id&127u,g);
}
// One leaf card per instance, corners in the order tl, tr, br, bl.
struct Card {
 @location(0) p0:vec3f,@location(1) n0:vec4i,@location(2) c0:vec4f,
 @location(3) p1:vec3f,@location(4) n1:vec4i,@location(5) c1:vec4f,
 @location(6) p2:vec3f,@location(7) n2:vec4i,@location(8) c2:vec4f,
 @location(9) p3:vec3f,@location(10) n3:vec4i,@location(11) c3:vec4f
};
// Centre and half axes of a card, and its place on the card it came from.
struct Spray { c:vec3f, x:vec3f, y:vec3f, at:vec2f, size:f32 };
// Turn one card into \`count\` cards of about half the size. At t=0 piece 0 is
// the whole card and the others have no area, so nothing pops with distance.
fn splinter(q:Spray,k:u32,count:u32,t:f32)->Spray{
 let id=vec2f(f32(k)*3.71,q.size*9.+f32(count));
 let a=rand(q.c.xz+id);let b=rand(q.c.zy+id+5.3);let e=rand(q.c.yx+id+9.1);
 let angle=2.*pi*(f32(k)+.35*a)/f32(count)+6.*q.c.y;
 let spot=.52*vec2f(cos(angle),sin(angle));
 let wide=length(q.x);
 let face=normalize(cross(q.x,q.y));
 // Tall narrow cards are hanging shoots, so they keep upright.
 let turn=(a-.5)*2.7*t;let lean=(b-.5)*2.*t*min(1.,wide/length(q.y));
 let front=face*cos(turn)-q.x/wide*sin(turn);
 let s=select(.57*t,mix(1.,.57,t),k==0u);
 return Spray(q.c+t*(q.x*spot.x+q.y*spot.y+face*min(1.15*wide,2.4)*(e-.5)),
    s*(q.x*cos(turn)+face*wide*sin(turn)),s*(q.y*cos(lean)+front*length(q.y)*sin(lean)),
    q.at+q.size*t*spot,q.size*s);
}
fn frond(v:Card,i:u32)->Input{
 let order=array<u32,6>(0u,1u,2u,0u,2u,3u);
 let corner=order[i%6u];let piece=i/6u;
 var q=Spray((v.p0+v.p2)*.5,(v.p1-v.p0)*.5,(v.p0-v.p3)*.5,vec2f(0.),1.);
 let away=distance(q.c,f.eye.xyz)*3./f.up.w;
 let big=max(length(q.x),length(q.y));
 q=splinter(q,piece%4u,4u,smoothstep(.45,1.,big)*(1.-smoothstep(220.,320.,away)));
 q=splinter(q,(piece/4u)%3u,3u,smoothstep(1.1,2.2,big)*(1.-smoothstep(70.,115.,away)));
 q=splinter(q,piece/12u,3u,smoothstep(1.5,3.,big)*(1.-smoothstep(45.,75.,away)));
 let side=vec2f(select(-1.,1.,corner==1u||corner==2u),select(-1.,1.,corner<2u));
 let uv=clamp(.5+.5*(q.at+q.size*side),vec2f(0.),vec2f(1.));
 let n=mix(mix(vec3f(v.n3.xyz),vec3f(v.n2.xyz),uv.x),mix(vec3f(v.n0.xyz),vec3f(v.n1.xyz),uv.x),uv.y);
 let c=mix(mix(v.c3.rgb,v.c2.rgb,uv.x),mix(v.c0.rgb,v.c1.rgb,uv.x),uv.y);
 // Every other piece takes the sister tile of the same leaf family.
 let tile=(-v.n0.w/4-20)^i32(piece&1u);
 return Input(q.c+q.x*side.x+q.y*side.y,vec4i(vec3i(round(n)),-4*(tile+20)),vec4f(c,f32(corner)/255.),0u);
}
@vertex fn groveVS(v:Card,@builtin(vertex_index) i:u32)->Out{return world(frond(v,i),0u);}
@vertex fn groveSunVS(v:Card,@builtin(vertex_index) i:u32)->Out{return world(frond(v,i),2u);}
@vertex fn sunVS(v:Input)->Out{return world(v,2u);}
@vertex fn worldVS(v:Input)->Out{return world(v,0u);}
@vertex fn reflectionVS(v:Input)->Out{return world(v,1u);}
@fragment fn shadowFS(in:Out){
 if(in.tag< -19.5 && textureSampleLevel(grove,filt,in.uv,1.65).a<.32){discard;}
 if(in.tag>29.5 && textureSampleLevel(signs,filt,in.uv,1.).r<.35){discard;}
}
// Close-range floodlight model, in the local coordinates of Parliament.h.
// Both meshes share one field of light, so bands and statues cast into the
// same pools as the carved bays behind them. No screen-space randomness.
fn pestLocal(p:vec3f)->vec3f {
  let q=p.xz-vec2f(175.,-900.5);
  return vec3f(dot(q,vec2f(-.1111697,.9938014)),p.y-10.15,-dot(q,vec2f(.9938014,.1111697)));
}
fn localNormal(n:vec3f)->vec3f {
  return vec3f(dot(n.xz,vec2f(-.1111697,.9938014)),n.y,-dot(n.xz,vec2f(.9938014,.1111697)));
}
// At the film plane a signed distance from the palace keeps relief at
// centimetre precision even when the camera is on the opposite bank.
fn reliefDepth(p:vec3f)->f32{
  return dot(p-f.eye.xyz,f.look.xyz)-f.counts.y;
}
fn pool(q:vec2f)->f32{return exp(-dot(q,q));}
// Glazing is behind the masonry. Iron sash, reflections and a room at a
// greater depth each use their own coordinates, so a raking view has parallax.
fn riverPane(q:vec3f,d:vec3f,foot:f32)->vec3f{
 let x=abs(q.x);
 let outer=x>102.5;
 let tower=x<25.85;
 let offset=select(select(x-64.45,x-115.,outer),x-22.55,tower);
 let pitch=select(5.14,4.8,outer);
 let i=round(offset/pitch);
 let door=tower||(!outer&&abs(i)==2.);
 let local=select(offset-i*pitch,offset,tower)*sign(q.x);
 let field=q.x-local;
 let radial=outer&&q.y>21.46;
 let shift=select(select(1.28*round(local/1.28),.68*sign(local),outer),0.,door||radial);
 let width=select(select(.43,.56,outer),1.117,door);
 let pos=vec2f(local-shift,q.y-select(15.38,15.06,door));
 let id=vec2f(round(field*10.),12.);
 let lamp=rand(id);
 let cloth=rand(id+.817);
 let tint=rand(id+3.42+shift*.382);
 let norm=localNormal(d);
 let view=norm.xy/max(.07,-norm.z);
 let glazing=pos+.18*view;
 let cols=select(select(2.,3.,outer),4.,door);
 let dim=vec2f(2.*width/cols,select(1.19,1.37,door));
 let cell=glazing/dim+vec2f(.5*cols,.22);
 let glassID=floor(cell)+vec2f(field*10.,shift*7.2);
 let lozenge=rand(glassID);
 let strip=abs(fract(cell+.5)-.5)*dim;
 let fine=1.-smoothstep(.032,.28,foot);
 let b=.003+max(.001,foot*.36);
 let line=1.-smoothstep(.013-b,.013+b,min(strip.x,strip.y));
 let rib=1.-smoothstep(.017-b,.017+b,abs(glazing.y-3.31));
 let frame=max(line,rib);
 let far=glazing+view*(.82+cloth*1.35);
 let shine=exp(-3.5*abs(q.y-16.04))*(.6+.4*lozenge);
 let backing=vec2f(far.x+(lamp-.5)*2.48,far.y-2.26-.47*cloth);
 let room=(.04+.82*smoothstep(.692,.922,lamp))*exp(-.38*dot(backing,backing));
 let curtain=smoothstep(.42+.44*cloth,.6+.44*cloth,abs(far.x)/width+.16*(lamp-.5));
 let folds=1.+.124*fine*cos(far.x*42.+cloth);
 let light=(.024+.114*tint)*mix(.67,1.,curtain*folds);
 let indoors=lamps()*vec3f(.924,.59,.301)*(light+room*(.97-.61*curtain)+.075*shine);
 let ripple=.28*lozenge+.083*noise(.85*q.xy+.59*pos);
 let shore=(view+vec2f(.31+ripple,.085-.035*lozenge))*vec2f(18.,31.)+vec2f(field*.33+pos.x*.39,pos.y*.08);
 let skyline=noise(shore*vec2f(.67,.21));
 let point=exp(-11.*abs(shore.y-.92*skyline-2.2));
 let reflections=vec3f(.053,.066,.079)*(.56+.53*skyline+.33*lozenge)
     +lamps()*vec3f(.64,.48,.23)*point*smoothstep(.51,.71,skyline);
 let soot=1.-.56*exp(-2.82*max(0.,width-abs(pos.x)))-.18*exp(-3.*pos.y);
 let gap=vec3f(.138,.098,.061)*(.71+.19*lozenge+.38*shine);
 var result=mix((indoors+reflections)*soot,gap,frame*fine);
 if(radial){
    let w=vec2f(local,q.y-22.29);
    let r=length(w);let a=atan2(w.y,w.x);
    let petal=length(vec2f((r-.435)*.72,r*sin(a*4.)*.47))-.129;
    let opening=1.-smoothstep(-b,b,min(petal,r-.17));
    let stone=mix(vec3f(.64,.62,.56),vec3f(.498,.377,.176),lamps());
    result=mix(stone,vec3f(.026,.044,.087),opening);
 }
 return result;
}

// Recesses hold soot. Calcium collects in broken patches below exposed joints.
// Noise is fixed in metres in the building frame and filtered by pixel size.
fn riverStone(q:vec3f,n:vec3f,foot:f32)->vec3f{
 let x=q.x;let y=q.y;
 let uv=vec2f(select(x,q.z,abs(n.x)>.735),y);
 let broad=noise(uv*vec2f(.41,.13)+q.z*.41);
 let plume=noise(uv*vec2f(2.91,.35)+broad*.64);
 let line=noise(uv*vec2f(11.64,.682)+plume*.36);
 let breaks=smoothstep(.36,.79,.42*line+.58*plume);
 let below=select(select(3.74,13.96,y>4.5),select(15.19,24.86,y>15.2),y>14.);
 let reach=below-y;
 let under=exp(-.89*abs(reach))*smoothstep(-.04,.036,reach);
 let wind=1.-smoothstep(.048,.43,foot);
 let bleed=(.078+.219*breaks+.081*plume)*under;
 let lime=smoothstep(.57,.78,plume+.17*broad)*(.17+.18*wind)*line;
 let dark=wind*(.109*breaks+.134*(line-.5)*plume);
 let grit=textureSampleLevel(materials,stone,uv*.281+broad*.036,0,clamp(log2(max(1.,156.*foot)),0.,6.)).rgb;
 let fleck=dot(grit,vec3f(.51,1.29,.20))-1.;
 let shade=.989+.089*(broad-.49)-.69*dark-bleed+wind*.221*fleck;
 let oxide=(.51-broad)*.126+lime*.26;
 return clamp(vec3f(shade+.41*lime)+vec3f(.57,.037,-.97)*oxide,vec3f(.48),vec3f(1.105));
}
// Each actual fitting is kept over its own arch. The drape of the light
// changes with the angle of incidence and the age of the lamps in that bank.
// Roof-edge lights and the four corner pinnacles on each chamber and pavilion.
fn roofLights(q:vec3f)->f32{
 let x=abs(q.x);
 if(x<26. || x>129. || q.y<25. || q.y>61.){return 0.;}
 let chamber=abs(x-62.)<17. && abs(q.z-14.)<17.;
 let pavilion=x>102.;
 let base=select(26.5,40.,chamber);
 let rise=max(0.,q.y-base);
 let course=smoothstep(base-1.,base+.6,q.y)*exp(-.166*rise);
 let root=select(5.14,4.8,pavilion);
 let offset=x-select(64.45,115.,pavilion);
 let along=offset-root*round(offset/root);
 let spill=course*(.126+.29*exp(-along*along/(.85+.25*rise)));
 if(!chamber && !pavilion){return spill;}
 let end=vec2f(abs(x-115.)-10.42,abs(abs(q.z-14.5)-21.)-10.3);
 let corner=select(end,abs(vec2f(x-62.,q.z-14.))-vec2f(12.98),chamber);
 let tower=1.-smoothstep(1.85,3.45,length(corner));
 let tip=select(43.1,60.,chamber);
 return spill+tower*smoothstep(base-1.,base+2.,q.y)*(.24+.21*smoothstep(base,tip,q.y));
}
fn riverLamp(q:vec3f)->vec3f{
 let x=abs(q.x);
 let centre=x<25.85;
 let wing=x>=25.85&&x<102.9;
 let period=select(select(4.8,5.14,wing),5.5,centre);
 let axis=select(select(x-115.,x-64.45,wing),x,centre);
 let phase=axis/period;
 let location=round(phase);
 let small=rand(vec2f((x-axis+location*period)*sign(q.x),20.17));
 let temperature=noise(vec2f(.095*q.x,.773*q.z+.323));
 let group=noise(vec2f(.066*q.x,.101*q.y+.21*q.z));
 let fade=smoothstep(.69,2.1,q.y)*(1.-smoothstep(24.7,35.,q.y));
 let warm=vec3f(1.03,.927,.779);
 let ivory=vec3f(.968,.994,1.054);
 let bias=mix(warm,ivory,temperature);
 let shade=.895+.196*group+.088*(small-.5)*exp(-.49*abs(phase-location));
 return mix(vec3f(1.),shade*bias,fade);
}

// Soft floodlight box: centre xz, turn, half size, height range. Edges fade over 14 m.
fn floodZone(p:vec3f,centre:vec2f,turn:f32,halfSize:vec2f,low:f32,high:f32)->f32{
  let r=p.xz-centre;let c=cos(turn);let s=sin(turn);
  let q=abs(vec2f(r.x*c-r.y*s,r.x*s+r.y*c))-halfSize;
  return (1.-smoothstep(0.,14.,max(q.x,q.y)))*smoothstep(low-3.,low+2.,p.y)*(1.-.45*smoothstep(low,high,p.y));
}
// Ground type of one square metre of the city map.
fn landAt(at:vec2i)->i32{
  let index=clamp(at,vec2i(0),vec2i(8191));
  let roadTile=vec2i(textureLoad(roads,index/4,0).rg*255.+.5);
  let cell=vec2i(roadTile.x*8+(index.y%4)*2+(index.x%4)/2,2048+roadTile.y);
  return i32(textureLoad(roads,cell,0)[index.x%2]*255.+.5);
}
fn pestFlood(p:vec3f,n:vec3f)->vec3f{
  let x=p.x;let y=p.y;let z=p.z;let span=abs(x);
  let centre=span<25.85;
  let wing=span>=25.85 && span<103.;
  let rhythm=select(select(4.8,5.14,wing),select(6.6,5.5,span<19.25),centre);
  let offset=select(select(span-115.,span-64.45,wing),select(span-22.55,span,span<19.25),centre)*sign(x);
  let ax=offset-rhythm*round(offset/rhythm);
  let foot=select(select(47.,37.,wing),52.,centre);
  let r=noise(vec2f(x*.135+z*.16,y*.109));
  let facing=max(0.,dot(n,vec3f(-.23,-.38,.896)));
  let amberLight=vec3f(1.,.803,.49);
  let ivoryLight=vec3f(1.,.955,.734);
  var hue=mix(amberLight,ivoryLight,.45);
  var amount=.32+.39*facing+.13*r;
  var spill=vec3f(0.);
  if(y<33.9 && z>foot-.3){
    // A broad wash crosses several piers. The parapet and the balcony
    // have independent lamp groups and different angles of incidence.
    let upper=y>13.8;
    let h=select(2.73,14.42,upper);
    let rise=max(y-h,0.);
    let dx=offset-rhythm*(floor(offset/rhythm)+.5);
    let fixture=round((x-dx)*10.);
    let aim=rand(vec2f(fixture,h));
    let outputPower=rand(vec2f(h+73.7,fixture));
    let group=noise(vec2f(.046*x+.77,h+.06*foot));
    let sector=noise(vec2f(.024*x-.31,.086*y+.21*foot));
    let fill=(.82+.32*group+.23*sector+.14*r)*select(select(1.17,1.035,wing),1.13,centre);
    let broadDir=normalize(vec3f(1.15*sector-.57,-.39-.043*rise,.92));
    let base=fill*(.265+.665*max(0.,dot(n,broadDir)));
    let depth=z-foot;
    let reveal=smoothstep(.09,.83,depth);
    // Soft field stop at one half-bay. Aim drift is projected along the
    // wall, so the foot of each beam stays on its physical fixture.
    let angle=dx+(aim-.5)*(.31+.116*rise);
    let radius=.74+.206*rise;
    let stop=1.-smoothstep(.31*rhythm,.5*rhythm,abs(dx));
    let beam=exp(-angle*angle/(radius*radius))*stop*smoothstep(-.46,.3,y-h);
    let lightDir=normalize(vec3f(-angle,-rise-.24,2.5-depth));
    let projection=.14+max(0.,dot(lightDir,n));
    let intensity=(.13+.6*outputPower)*(.54+.66*group)/(1.+rise*(.07+.012*rise));
    let ledge=min(abs(y-13.51),min(abs(y-24.05),abs(y-25.53)));
    let shelf=1.-.55*exp(-4.5*ledge);
    amount=(base+intensity*projection*beam)*shelf*(.95+.07*reveal);
    amount*=.57+.43*smoothstep(.44,3.15,y);
    hue=mix(amberLight,ivoryLight,.13+.46*sector+.13*r+.24*beam*aim);
    if(y>25.1){
       let roof=pool(vec2f((ax+.36*(r-.5))*.48,(y-28.35)*.39));
       let top=.257+.326*facing+roof*(.172+.296*sector);
       amount=mix(amount,top*fill,smoothstep(25.1,26.7,y));
    }
    if(span<19.25 && y>14.12 && y<24.25){
       let dist=vec3f(ax,y-17.95,z-52.96);
       let d2=dot(dist,dist);
       let lightN=max(0.,dot(n,-dist*inverseSqrt(.00001+d2)));
       let arch=exp(-2.42*abs(24.12-y-.51*ax*ax));
       amount*=mix(.68,1.08,reveal)*(1.-.41*arch);
       spill=vec3f(1.,.774,.463)*(.43+.78*lightN)*(.89+.22*sector)/(.84+.35*d2);
    }
    if(wing && y>3.43 && y<13.34){
       let bulb=vec3f(ax,y-8.62,z-38.13);
       let lightN=max(0.,dot(n,normalize(-bulb+vec3f(.0001))));
       let lantern=(.72+.43*sector)/(1.+.42*dot(bulb,bulb));
       amount*=.56+.46*reveal;
       spill=vec3f(1.,.786,.486)*(.16+lantern*(.29+.78*lightN));
    }
  }
  // The faces of the two towers catch light from below each projecting
  // gallery. Keep a shadow band directly beneath the corbelled rings.
  if(span<28. && span>17. && z>42. && y>26.){
    let twist=atan2(z-49.,span-22.55);
    let skirt=abs(cos(twist*4.));
    let level=select(select(29.,38.78,y>38.69),select(45.38,51.49,y>51.4),y>45.29);
    let rise=max(0.,y-level);
    let light=exp(-.33*rise);
    let shadow=min(abs(y-38.43),min(abs(y-45.09),abs(y-51.2)));
    let vertical=max(0.,dot(n,vec3f(.34,-.72,.604)));
    amount=(.31+.36*skirt+.50*light+.51*vertical)*(.81+.36*r);
    amount*=(1.-.5*exp(-4.1*shadow))*(1.-.40*smoothstep(56.,71.,y));
    hue=mix(amberLight,ivoryLight,.29+.31*r);
  }
  if(span<21.5 && abs(z-14.)<21.2 && y>28.) {
    let theta=atan2(x,z-14.);
    let fleck=.5+.5*cos(theta*16.);
    let belt=min(abs(y-44.87),min(abs(y-50.1),abs(y-54.13)));
    let right=smoothstep(-5.,13.8,x);
    let arc=normalize(vec3f(-.47,-.74,.71));
    let facet=max(0.,dot(n,arc));
    let cove=smoothstep(40.,53.,y);
    let radial=length(vec2f(x,z-14.));
    // Side illumination on the drum. The lower buttresses project by
    // three metres and partly screen the lancets between their feet.
    let reveal=.88+.19*smoothstep(15.72,17.08,radial);
    amount=.46+.47*facet+.19*fleck+.17*exp(-2.4*belt)+.22*r;
    amount*=mix(reveal,1.04,cove)*(1.16-.19*right+.035*cove);
    amount*=1.-.69*smoothstep(72.,91.,y);
    hue=mix(amberLight,ivoryLight,.56+.22*cove);
  }
  if(span>27. && y>32.){
    let base=select(28.,39.7,abs(span-62.)<16.);
    let rise=max(0.,y-base);
    amount*=(.84+exp(-.185*rise)*.62)*(1.-.65*smoothstep(4.,17.,rise));
  }
  return (hue*amount+spill)*(.73+.27*abs(n.z)+.12*max(0.,-n.y));
}

// The domed roof is a curved copper surface rather than ashlar. Light
// grazes each course differently. Standing seams catch a thin reflection.
fn litShell(p:vec3f,n:vec3f,frag:f32,iron:bool)->vec3f{
  let a=atan2(p.x,p.z-14.);
  let t=asin(clamp((p.y-54.15)/18.45,0.,.976))/1.21;
  let u=a*8./pi;
  let uv=vec2f(u,t);
  let falloff=(.568+.615*exp(-12.*(t-.423)*(t-.423)))*(.92+.11*cos(a*2.6+1.2));
  let broad=exp(-4.6*(a+.32)*(a+.32)-24.*(t-.54)*(t-.54));
  let coarse=noise(uv*vec2f(2.7,5.1));
  let hammered=noise(uv*vec2f(82.,225.))-.5;
  let patina=noise(uv*vec2f(21.4,6.3)+coarse);
  let pitch=fract(vec2f(4.*u,14.*t));
  let seam=1.-smoothstep(.005,.028+.67*frag,min(min(pitch.x,1.-pitch.x),min(pitch.y,1.-pitch.y)));
  let edge=smoothstep(.70,.99,cos(2.*pi*u));
  let tooth=1.-smoothstep(.11,.38,frag);
  let texture=.882+.122*coarse+.092*patina+tooth*(.15*hammered-.103*seam);
  let warmth=mix(vec3f(.884,.584,.249),vec3f(1.,.84,.475),saturate(.026+.52*t+.28*broad));
  let sheet=warmth*texture*(falloff*(1.-.15*edge)+.26*broad);
  let worn=.056*tooth*noise(uv*vec2f(12.82,13.7)+patina);
  let rib=vec3f(.64,.436,.225)*texture*(.46+.85*abs(n.z))*(.75+.22*coarse);
  return select(sheet*(1.021-worn),rib,iron);
}

// Parliament limestone. Dimensions and caller-supplied pixel footprint in metres.
fn limestonePatina(pos:vec3f,n:vec3f,axis:f32,riverZ:f32,height:f32,
                   opening:f32,pier:f32,frag:f32,lum:f32)->vec3f {
    let stoneMask=smoothstep(.45,.72,lum);
    if(stoneMask<=0.) {return vec3f(1.);}
    let wall=1.-smoothstep(.52,.94,abs(n.y));
    let front=abs(dot(n.xz,vec2f(-.9938,-.11117)));
    let u=select(riverZ,axis,front>.707);
    let uv=vec2f(u,height);
    let cloud=noise(pos.xz*.29+height*vec2f(.14,-.22));
    let field=wall*smoothstep(.48,.93,front)*(1.-smoothstep(25.,28.,height));
    let reveal=1.-smoothstep(.08,.49,abs(opening-1.24));
    let trim=field*max(reveal,1.-smoothstep(.17,.55,pier));

    // Signed distances below cornices and sills. The crust hugs the
    // underside, leaving intermittent trails from the ends of the sills.
    let stepDown=select(24.13,13.6,height<13.85)-height;
    let sill=select(14.25,3.45,height<3.65)-height;
    let underside=smoothstep(-.06,.04,stepDown)*exp(-4.9*abs(stepDown));
    let trail=smoothstep(-.04,.09,sill)*exp(-.86*abs(sill));
    let rain=noise(uv*vec2f(5.1,.48)+cloud*.27);
    let streak=mix(.29,smoothstep(.39,.82,rain),1.-smoothstep(.08,.36,frag));
    let runoff=field*streak*(.22*reveal*trail+
        .193*smoothstep(0.,.13,stepDown)*exp(-.78*abs(stepDown)));
    let crust=(.10+.09*cloud)*(field*underside+smoothstep(.22,.91,-n.y));
    // Porous courses collect runoff below joints and lichen by the quay.
    let wet=field*exp(-.53*max(0.,height-.94))*(.15+.25*cloud);
    let film=field*streak*(.041+.082*exp(-abs(height-12.71)*.72));
    var gain=.999+.107*(cloud-.5)+.036*trim-crust-runoff-film-wet;
    var ochre=.049*(cloud-.5)+.15*film-.14*wet;
    if(frag<.52 && wall>0.){
        // 415 mm courses. Each course has its own cutting length and
        // offset. Shared boundaries keep the head joints watertight.
        let course=height/.415;
        let row=floor(course);
        let cut=rand(vec2f(row,17.));
        let width=.74+.39*cut;
        let along=u/width+.5*row+.26*cut;
        let cell=floor(along);
        let id=vec2f(cell,row);
        let left=rand(id)-.5;
        let right=rand(id+vec2f(1.,0.))-.5;
        let x=fract(along);
        let shift=select(left,right,x>.5)*.24;
        let block=id+vec2f(floor(x-shift),0.);
        let tone=rand(block+vec2f(23.7,51.4))-.5;
        let visible=wall*(1.-smoothstep(.15,.52,frag))*(1.-.62*trim);
        gain+=visible*.192*tone;
        ochre+=visible*.083*tone;
        if(frag<.17){
            let bed=fract(course);
            let gap=min(abs(x-round(x)-shift)*width,min(bed,1.-bed)*.415);
            let pore=noise(uv*39.+vec2f(0.,u*8.));
            let near=1.-smoothstep(.009,.052,frag);
            let chip=near*smoothstep(.65,.91,pore);
            let radius=.007+.012*chip;
            let blur=.003+.46*frag;
            let line=1.-smoothstep(radius-blur,radius+blur,gap);
            let shadow=line*min(1.,radius/blur);
            let lip=1.-smoothstep(.002,.012+blur,abs(gap-.018));
            gain+=visible*(1.-smoothstep(.055,.17,frag))*
                (.158*near*(pore-.5)-.348*shadow+.097*near*lip*(1.-chip));
        }
    }
    let rgb=vec3f(gain)+ochre*vec3f(.61,.07,-1.);
    return mix(vec3f(1.),clamp(rgb,vec3f(.51),vec3f(1.15)),stoneMask);
}


// Glass on the cruiser is opaque in the mesh. Trace two rows of seats and
// the far wall/ceiling behind the raked saloon panes, in hull coordinates.

fn dinnerMask(d:f32,aa:f32)->f32 {
 return 1.-smoothstep(-aa,aa,d);
}
fn dinnerStroke(p:vec2f,a:vec2f,b:vec2f,r:f32,s:f32)->f32 {
 let v=b-a;
 let h=saturate(dot(p-a,v)/max(.000001,dot(v,v)));
 return length(p-a-h*v)-mix(r,s,h);
}

// A tulip bowl, its rim, wine, reflected highlight and stem.
fn dinnerGlass(bg:vec3f,p:vec2f,aa:f32,light:f32)->vec3f {
 let d=length(p*vec2f(1.,.72))-.039;
 let bowl=max(d,p.y-.035);
 let edge=min(abs(bowl)-.0025,max(abs(p.x)-.002,abs(p.y+.086)-.042));
 let wine=dinnerMask(max(bowl,p.y+.009),aa);
 let shine=dinnerMask(max(abs(p.x-.023)-.004,abs(p.y)-.019),aa);
 return bg*(1.-.62*wine)+vec3f(.175,.042,.024)*wine
       +vec3f(1.,.873,.64)*light*(.58*dinnerMask(edge,aa)+.69*shine)*min(1.,.012/aa);
}

// The local +x axis points towards the table. Poses share shoulder and
// wrist landmarks, so the glass travels with the hand during a sip.
fn dinnerGuest(bg:vec3f,p:vec2f,id:vec2f,aa:f32,light:f32)->vec3f {
 let pose=rand(id+8.47);
 let cut=rand(id+4.83);
 let size=rand(id+6.71);
 let hair=fract(rand(id+1.33)+.143*id.x);
 let fashion=rand(id+12.61);
 let time=f.eye.w;
 let phase=6.28*rand(id+2.28);
 let beat=time*(.74+.63*cut)+phase;
 let nod=sin(beat*1.78)*sin(beat*.67);
 let drink=pose>.746;
 let sip=select(0.,smoothstep(.07,.89,sin(.58*beat)),drink);
 let chatting=pose<.33;
 let lean=.144*rand(id+16.3)-.034+.018*sin(beat)+.021*sip;
 let shoulder=vec2f(lean,2.55+.147*size+.007*nod);

 let swivel=rand(id+16.);
 let turn=clamp(.839+.24*sin(phase+1.2)-1.83*smoothstep(.59,.935,swivel)+.135*sin(beat*.74)+.64*sip,-.65,1.);
 let faceSide=select(-1.,1.,turn>=0.);
 let profile=abs(turn);
 let head=shoulder+vec2f(.034*turn+.19*lean+.009*nod,.139-.008*sip-.008*nod);
 let width=.123+.028*cut+.051*(1.-profile);
 let skin=mix(vec3f(.387,.202,.132),vec3f(.877,.592,.41),sqrt(rand(id+18.)));
 let locks=mix(vec3f(.054,.035,.031),vec3f(.68,.49,.313),pow(rand(id+13.4),2.8));
 let warm=vec3f(1.,.739,.488);
 let key=.38+.66*light;
 let edge=warm*(.115+.24*light);
 var cloth=select(vec3f(.121,.16,.214),vec3f(.109,.272,.254),fashion>.29);
 if(fashion>.43){cloth=vec3f(.404,.128,.096);}
 if(fashion>.58){cloth=vec3f(.733,.615,.441);}
 if(fashion>.71){cloth=vec3f(.102,.078,.097);}
 if(fashion>.87){cloth=vec3f(.537,.616,.651);}
 let skinKey=skin*key*.836;
 var c=bg;
 // Neck and far sleeve; shoulders slope into a tapered, leaning jacket.
 let neck=dinnerStroke(p,shoulder+vec2f(.0,.018),head-vec2f(.025*turn,.033),.056,.045);
 c=mix(c,skinKey*.46,dinnerMask(neck,aa));
 let armFar=dinnerStroke(p,shoulder+vec2f(.065,-.07),vec2f(.132,2.399),.07,.05);
 c=mix(c,cloth*.33*key,dinnerMask(armFar,aa));
 let rel=p-shoulder;
 let u=rel.x-lean*min(0.,rel.y)*1.77;
 let h=saturate(-rel.y*1.96);
 let drape=width*(1.-.22*h+.034*sin(29.*rel.y+phase));
 let cap=rel.y+.276*abs(u)+.023*smoothstep(.096,.151,abs(u))-.017;
 let body=max(abs(u)-drape,max(cap,.62*cap+.57*(abs(u)-drape)+.026));
 let clothGrain=noise(vec2f(26.*u+2.3*sin(rel.y*19.+phase),69.*rel.y));
 let trim=abs(u-.066-.034*turn)+.26*rel.y;
 let shirt=dinnerMask(trim+.004,aa);
 let fold=.796+.102*sin(33.*u+sin(19.*rel.y+phase))+.181*clothGrain;
 let jacket=mix(cloth,vec3f(.747,.674,.556),shirt*select(.0,.87,cut>.51));
 let shade=.3+.26*saturate(.5+u*3.)+.3*exp(-9.*abs(cap));
 let lapel=dinnerMask(abs(trim-.015)-.006,aa);
 c=mix(c,jacket*(key*fold*shade)+edge*(.44*exp(-62.*abs(cap))+.115*lapel),dinnerMask(body,aa));

 let collar=dinnerStroke(p,shoulder+vec2f(-.053,.027),shoulder+vec2f(.039,.002),.024,.019);
 c=mix(c,cloth*key*(.68+.21*clothGrain)+edge*.12,dinnerMask(collar,aa));
 // Tilt around the base of the skull. The temple, cheek and chin change
 // position as the head turns away from profile. Keep features low contrast.
 if(abs(p.x-head.x)<.198+aa && abs(p.y-head.y)<.34+aa){
   let pitch=.096+.117*nod-.25*sip+.182*(size-.5);
   let v=p-head;
   let a=vec2f((v.x-pitch*v.y)*faceSide*(1.12-.153*cut), (v.y+pitch*v.x)*(1.07-.108*hair));
   let x=a.x;
   let y=a.y;
   let skull=length((a-vec2f(-.013*profile,.029))*vec2f(.98,1.035))-.098;
   let jaw=dinnerStroke(a,vec2f(.009*profile,.007),vec2f(.055*profile,-.084),.085,.026+.013*size);
   let chin=dinnerStroke(a,vec2f(.058*profile,-.039),vec2f(.071*profile,-.089),.033,.019);
   let noseX=.102*profile;
   let nose=dinnerStroke(a,vec2f(noseX*.759,.008),vec2f(noseX,-.033),.015,.008);
   let face=min(min(jaw,chin),min(skull,nose));
   let eye=vec2f(.067*profile,-.002);
   let eyePos=vec2f(abs(x-eye.x)-.032*sqrt(1.-profile*profile),y-eye.y);
   let socket=length(eyePos*vec2f(.66,1.));
   let lashes=length(eyePos*vec2f(.29,1.));
   let browLine=length((eyePos-vec2f(.002,.012-.23*abs(eyePos.x)))*vec2f(.231,1.));
   let lips=length((a-vec2f(.082*profile,-.065+.085*abs(x-.081*profile)))*vec2f(.29,1.));
   let cheek=exp(-37.*length(a-vec2f(.054,-.031)));
   let brow=exp(-49.*length(a-vec2f(.056,.036)));
   let sunward=saturate(.49+3.8*v.x+1.62*v.y);
   let detail=1.-smoothstep(.003,.027,aa);
   let nostril=length((a-vec2f(.092*profile,-.039))*vec2f(.56,1.));
   let shadow=1.-detail*(.19*dinnerMask(socket-.013,.009+aa)+.56*dinnerMask(lashes-.003,.002+aa)
                       +.45*dinnerMask(browLine-.003,.003+aa)+.48*dinnerMask(lips-.003,.003+aa)
                       +.46*dinnerMask(nostril-.003,aa+.002));
   let bounce=.179+.52*sunward+.35*cheek+.29*brow+.119*exp(-107.*abs(x-.091*profile));
   let beard=select(.0,.81,cut>.59 && hair<.46)*smoothstep(.041,.074,-y+.54*max(0.,.063-x));
   let spark=exp(-422.*length(eyePos-vec2f(.001,.001)));
   let visage=mix(skinKey,locks,beard)*bounce*shadow+edge*(.53*sunward*exp(-72.*abs(face))+.83*detail*spark);
   c=mix(c,visage,dinnerMask(face,aa));
   let longHair=hair>.616;
   let grain=noise(vec2f(x*93.+3.8*sin(17.*y+phase),y*42.+phase));
   let bulk=.001+.017*hair+.008*(grain-.5);
   let hairline=.074-.029*hair-.78*max(0.,.049-x)*profile+.016*sin(x*38.+phase)+.007*grain;
   let temple=-.044*profile-.04*(1.-profile)+.021*smoothstep(-.007,.051,y);
   let crop=max(skull-bulk,min(hairline-y,x-temple));
   let lengthBack=select(.059,.071+.248*size,longHair);
   let wave=.011*sin(29.*y+phase)+.012*(grain-.5);
   let mane=dinnerStroke(a+vec2f(wave,0.),vec2f(-.055,.053),vec2f(-.114+.013*nod,-lengthBack),.059,.021+.034*hair);
   var crown=crop;
   if(longHair){crown=min(crown,mane);}
   if(hair>.448 && hair<.56){crown=min(crown,length(a-vec2f(-.103,.059))-.05-bulk);}
   let sheen=.32*exp(-66.*abs(y-.071-.29*x-.017*grain))+.34*saturate(5.*v.x+.42);
   let comb=.85+.35*detail*grain;
   let strand=locks*key*(.34+sheen)*comb+edge*exp(-87.*abs(crown))*saturate(.23+6.*v.y+3.*v.x)*comb;
   c=mix(c,strand,dinnerMask(crown,aa));
   let ear=length((a-vec2f(-.029*profile,-.019))*vec2f(1.,.71))-.014;
   if(!longHair){c=mix(c,skinKey*.52,dinnerMask(ear,aa)*profile);}
 }
 // The upper sleeve darkens towards the elbow. One wrist can rest on the
 // table edge, raise a wine glass or turn up to emphasise a remark.
 let elbow=vec2f(.027+.095*pose,2.362+.038*size);
 let pivot=shoulder+vec2f(-.052,-.097);
 let upper=dinnerStroke(p,pivot,elbow,.077,.049);
 let lift=select(.0,.082+.063*sin(beat*1.35),chatting);
 var wrist=vec2f(.317-.064*pose,2.394+lift);
 if(drink){wrist=mix(vec2f(.301,2.427),head+vec2f(.18,-.156),sip);}
 let hand=wrist+vec2f(.066-.037*sip,.015+.009*nod+.036*sip+.15*lift);
 let lower=dinnerStroke(p,elbow,wrist,.054,.032);
 let arm=min(upper,lower)+.006*(clothGrain-.5);
 let cuff=length(p-wrist);
 let sleeve=mix(cloth,skin,select(.0,1.,cut<.31 && lower<upper));
 let seam=exp(-51.*abs(upper))*(1.-smoothstep(-.02,.02,lower-upper));
 let crease=exp(-26.*length(p-elbow));
 let shoulderPool=exp(-20.*length(p-pivot-vec2f(.033,.067)));
 let tailoring=(.31+.26*saturate(.52+rel.x*4.)+.17*exp(-49.*abs(arm))-.18*crease+.34*shoulderPool)*(.903+.192*clothGrain);
 c=mix(c,sleeve*key*tailoring+edge*(.24*seam+.43*dinnerMask(abs(cuff-.041)-.005,aa)),dinnerMask(arm,aa));
 let palm=dinnerStroke(p,wrist,hand,.03,.023);
 let thumb=dinnerStroke(p,wrist+vec2f(.01,.013),hand+vec2f(-.009,.024),.017,.012);
 if(drink){
   let r=p-hand;
   let glass=vec2f(r.x+.48*sip*r.y-.011,r.y-.054);
   c=dinnerGlass(c,glass,aa,key);
 }
 let finger=min(palm,thumb);
 return mix(c,skinKey*(.45+.35*smoothstep(-.014,.027,p.y-hand.y)),dinnerMask(finger,aa));
}

fn dunaSaloon(q:vec3f,ray:vec3f,n:vec3f,foot:f32)->vec3f {
 let tungsten=vec3f(1.,.706,.433);
 let aa=clamp(.435*foot,.002,.115);
 let dir=select(vec3f(-1.),vec3f(1.),ray>=vec3f(0.));
 let inv=dir/max(abs(ray),vec3f(.0001));
 let extent=vec3f(3.55,1.175,14.99);
 let hit=(dir*extent-(q-vec3f(0.,2.766,-.63)))*inv;
 let t=max(.0,min(hit.x,min(hit.y,hit.z)));
 let back=q+ray*t;
 let pane=select(back.z+13.79,back.x+3.51,hit.z<hit.x);
 let column=abs(fract(pane/1.88+.5)-.5)*1.88;
 let lamp=rand(vec2f(floor(pane/1.88),12.2));
 let post=smoothstep(.032-aa,.059+aa,column);
 let wall=smoothstep(2.03,2.36,back.y)*(1.-smoothstep(3.32,3.62,back.y));
 let gold=vec3f(1.,.621,.287);
 // Some of the far panes are curtained. Others see daylight-balanced
 // quay lamps between adjacent warmer, timber-lined seating areas.
 let silk=noise(vec2f(pane*4.25,.14*back.y));
 let blinds=smoothstep(.46,.68,lamp+.16*silk);
 let linen=mix(vec3f(.36,.146,.061),vec3f(.88,.683,.417),silk);
 let skyTint=mix(vec3f(.023,.044,.056),vec3f(.222,.337,.394),noise(back.zy*vec2f(.4,.8)));
 let wallColor=mix(skyTint,linen,blinds);
 var cabin=mix(tungsten*(.29+.41*lamp),wallColor,wall*post);
 let cornice=exp(-11.*abs(back.y-3.43));
 cabin+=gold*(.13+.73*lamp)*cornice*post;
 if(hit.y<=min(hit.x,hit.z)){
   let row=vec2f(abs(back.x)-2.19,fract((back.z+13.79)/1.88)*1.88-.94);
   let radial=dot(row,row);
   let rib=1.-.42*smoothstep(.87,.94,abs(row.y));
   cabin=tungsten*(.40+.065*noise(back.xz*1.92)+.52*exp(-1.84*radial))*rib;
   cabin+=vec3f(1.,.889,.661)*1.84*exp(-radial/(.016+aa*aa));
   cabin+=gold*.47*exp(-6.*abs(abs(back.x)-3.09));
   if(ray.y<0.){cabin*=.22;}
 }

 // Rows are independently projected behind the same glazing for the
 // direct and reflected cameras. Work only on the current half-table.
 for(var i=0;i<2;i++){
   let seat=select(sign(ray.x),-sign(ray.x),i==1)*2.48;
   let at=(seat-q.x)*inv.x;
   if(at<=.0 || at>=t || abs(ray.x)<.001){continue;}
   let pos=q.yz+ray.yz*at;
   let aisle=(pos.y+13.79)/1.88;
   let bay=vec2f(floor(aisle),seat);
   let table=rand(bay+31.);
   let id=vec2f(floor(aisle*2.),seat);
   let seed=rand(id);
   let center=(fract(aisle)-.5)*1.88;
   let dist=abs(center);
   let fixture=vec2f(center+.21*(table-.5),pos.x-3.713);
   let light=.19+.76*smoothstep(.12,.95,table);
   let roundel=dot(fixture,fixture*vec2f(.43,2.6));
   cabin+=light*(gold*.46*exp(-6.*dot(fixture,fixture))+
             vec3f(1.48,1.26,.84)*exp(-roundel/(.008+aa*aa)));
   if(pos.x>3.16+aa || aisle<0. || aisle>=14.){continue;}
   let vacant=bay.x==10. || (seat>0. && bay.x==7.);
   let occupied=(table>.245 || (bay.x>=6. && bay.x<=8.)) && !vacant;
   let present=occupied && (seed>.088 || bay.x==7.);
   let chairX=.557+.178*(rand(id+2.)-.5);
   let p=vec2f(chairX-dist,pos.x);
   let pen=aa*select(1.41,1.,i==1);
   let height=2.49+.038*rand(id+14.);
   let chair=dinnerStroke(p,vec2f(-.117,2.086),vec2f(-.191,height),.073,.044);
   let wood=vec3f(.122,.064,.041)+gold*.17*exp(-84.*abs(chair))*light;
   cabin=mix(cabin,wood,dinnerMask(chair,pen));
   let tableLight=select(.15,.65+.45*light,occupied);
   let candle=vec2f(center-.061*(table-.5),pos.x-2.51);
   let pool=exp(-dot(candle,candle)*11.);
   cabin+=gold*.14*tableLight*pool;
   if(present){cabin=dinnerGuest(cabin,p,id,pen,light*select(.65,1.,i==1));}
   if(pos.x<2.72+pen){
      let cloth=max(dist-.341,pos.x-2.357);
      let pleat=.68+.38*noise(vec2f(center*27.+table,pos.x*1.3));
      let top=exp(-65.*abs(pos.x-2.347));
      let satin=tungsten*tableLight*(.39*pleat+.39*top+.18*pool);
      cabin=mix(cabin,satin,dinnerMask(cloth,pen));
      if(occupied){
        let stem=vec2f(dist-.165-.034*(seed-.5),pos.x-2.49);
        if(present && rand(id+8.47)<=.746 && (seed>.32 || i==1)){cabin=dinnerGlass(cabin,stem,pen,tableLight);}
        let wick=max(abs(candle.x)-.022,abs(candle.y+.088)-.063);
        cabin=mix(cabin,tungsten*.76,dinnerMask(wick,pen));
        let flame=dot(candle,candle*vec2f(1.7,.64));
        cabin+=tableLight*gold*(.251*exp(-119.*flame)+1.67*exp(-flame/(.00038+pen*pen))*.021/(.021+pen));
      }
   }
 }
 // Facing the Buda bank, the dark glass catches a few low riverside lamps.
 let reflectedRay=reflect(ray,n);
 let lateral=q.z+reflectedRay.z*38.;
 let glass=rand(vec2f(floor((q.z+13.79)/1.88),8.3));
 let coast=exp(-12.*abs(reflectedRay.y-.16));
 let streak=pow(noise(vec2f(lateral*.55,1.5)),5.);
 let stripe=noise(vec2f(lateral*1.64+.13*q.y,.34*q.y+glass*.34));
 let lightBar=exp(-4.3*abs(q.y-3.23-.16*glass));
 let quay=vec3f(.55,.867,.982)*(.078*glass+.43*pow(stripe,4.)+
             (.026+.36*streak)*lightBar);
 let fresnel=pow(1.-saturate(-dot(ray,n)),3.);
 let glint=vec3f(.013,.032,.045)+coast*(quay+gold*streak*.46);
 let paneLight=.58+.30*noise(vec2f(q.z*.32,q.x));
 let sill=smoothstep(2.12,2.33,q.y)*(1.-smoothstep(3.79,3.94,q.y));
 return glint+(.64+.36*sill)*paneLight*(1.-.77*fresnel)*cabin;
}

fn dunaCruise(s:Out,d:vec3f,normal:vec3f,foot:f32)->vec3f {
 let boat=f.actor[1];
 let inv=vec2f(cos(boat.w),-sin(boat.w));
 let rolled=yaw(s.p-boat.xyz,inv);
 let t=f.actor[0].y;
 let tilt=.0041*sin(1.86*t)+.0016*sin(3.01*t+.61);
 let pitch=.00174*sin(1.47*t+.94);
 let q=rolled+vec3f(rolled.y*tilt,-rolled.x*tilt-rolled.z*pitch,rolled.y*pitch);
 let ray=yaw(d,inv);
 let n=yaw(normal,inv);
 let x=abs(q.x);
 let y=q.y;
 let z=q.z;
 let c=s.color;
 let white=c.r>.94 && c.g>.94 && c.b>.94;
 let amberLamp=c.r>.99 && c.g>.84 && c.g<.89 && c.b<.61;
 let warm=vec3f(1.,.695,.387);
 let cool=vec3f(.081,.101,.135);
 let edge=pow(1.-saturate(-dot(ray,n)),3.);
 let flash=abs(fract((z+16.44)/4.59+.5)-.5)*4.59;
 let tread=exp(-2.41*flash*flash);
 let row=abs(fract((z+12.63)/3.55+.5)-.5)*3.55;
 let covered=smoothstep(-14.24,-11.39,z)*(1.-smoothstep(1.35,3.67,z));
 let reading=covered*(.24+.76*exp(-1.21*row*row));
 let hood=.5+.5*n.y;
 let reflectedLight=vec3f(1.,.799,.562)*(.057+.11*edge);
 // The strip on each original pane is a brass valance. Resolve the
 // separate bulbs along it, keeping the rest of the trim in shadow.

 if(s.tag>=20. && s.tag<=22.){
    let mat=i32(round(s.tag*4.));
    if(mat==86){return vec3f(.78,.925,1.08);}
    let skin=mat==81 || mat==82 || mat==85;
    let hair=mat==83;
    let up=clamp(.56+.44*n.y,.17,1.);
    let localLamp=normalize(vec3f(sign(q.x)*3.21,6.61,z+.38)-q);
    let shadeKey=saturate(.32+.68*dot(n,localLamp));
    let facing=saturate(.35+.65*dot(n,vec3f(-.61,.53,-.59)));
    let key=(.104+.28*facing+.06*tread)+covered*(.105+.48*shadeKey)*(.59+.41*reading);
    let screen=select(0.,1.,mat==82 && (u32(s.finish)&31u)==25u)*saturate(dot(n,vec3f(-.88,-.31,.35)));
    let phoneLight=vec3f(.053,.102,.162)*screen;
    let weave=select(.93+.11*noise(q.zy*vec2f(36.,77.)+q.x*28.),1.,skin || hair);
    let falloff=.8+.2*up;
    let rim=saturate(dot(n,vec3f(.76,.56,.33))+.21);
    let skyLight=vec3f(.139,.193,.291)*(.52+.71*up);
    let clothLight=vec3f(1.,.765,.531)*key+skyLight;
    let scatter=select(.0,.078,skin)*vec3f(1.,.55,.32)*(.75+.25*n.y);
    let contour=(.07+.29*rim+select(.0,.11,hair))*(.53+.65*up);
    let spec=vec3f(1.,.79,.5)*contour*(edge+.20*rim*rim);
    let ground=.53+.47*smoothstep(4.4,5.40,y);
    let grazing=pow(1.-saturate(-dot(ray,n)),2.8);
    let brass=vec3f(1.,.71,.395)*(.16+.27*rim)*grazing;
    if(hair){
       let fibers=noise(vec2f((q.z+q.x*.47-q.y*.21)*263.,q.y*29.));
       let gloss=.72+.43*fibers;
       return ground*(c*clothLight*falloff+(.42*spec+brass)*gloss);
    }
    if(skin){
       let marks=noise(q.zy*194.+q.x*63.);
       let bounce=(.54+.46*up)*scatter;
       let keyAngle=saturate(dot(n,vec3f(-.31,.52,-.79)));
       let cheek=pow(keyAngle,8.)*.063*vec3f(1.,.77,.55);
       let fill=.85+.22*up;
       return ground*(fill*(c*clothLight*(.96+.073*marks)+bounce)+cheek+.56*spec+.68*brass+phoneLight);
    }
    if(mat==87){return c*clothLight*(.96+.04*up);}
    return ground*(falloff*weave*c*clothLight+.68*spec+.37*brass);
 }
 // Brass clips, worn enamel and the rounded mahogany handrail.
 let fine=1.-smoothstep(.009,.079,foot);
 let railLine=abs(y-5.372);
 let handrail=(x>3.57||abs(z+1.14)>15.2)&&railLine<.068&&c.r>1.46*c.g;
 let stanchion=white && ((x>3.61&&y<5.36));
 let steelBar=white&&x>3.27&&x<3.39&&y>4.4&&y<6.69;
 if(handrail||stanchion||steelBar){
    let pos=select(z,q.x,abs(n.z)>.62);
    let lit=exp(-21.*abs(fract((pos+16.44)/1.53+.5)-.5));
    let axis=select(y,pos,handrail||abs(n.y)>.18);
    let rough=noise(vec2f(2.81*axis,9.2*n.y+3.31*n.z));
    let threads=noise(vec2f(z*13.17+8.*q.x,178.*y+rough));
    let hairline=pow(saturate((.91*n.y+.34*n.x)*.63+.59),10.);
    let age=.78+.26*rough+.17*fine*(threads-.5);
    let top=vec3f(.975,.727,.411)*(.04+.31*hairline)*(1.+.73*(rough-.5));
    if(handrail){
       let gleam=exp(-252.*abs(y-5.407));
       let join=exp(-90.*abs(fract(pos/2.79)-.497));
       return (c*vec3f(.67,.588,.478)*(.224+.52*hood)*age+top+.34*gleam*warm)*(.76+.24*reading)*(1.-.41*join);
    }
    let seams=min(abs(y-4.515),abs(y-5.318));
    let leg=exp(-70.*min(abs(y-4.824),abs(y-5.35)));
    let joint=.61*exp(-31.*seams)+.32*leg;
    let reflections=warm*(tread*.12+.041+.125*lit+.251*reading);
    let rim=pow(max(.0,1.-abs(n.x)),5.);
    let surface=mix(vec3f(.068,.092,.141),vec3f(.205,.157,.111),hood)+reflections;
    let glints=.091*warm*rim+top*.66+vec3f(.057,.136,.149)*leg;
    return (surface+glints)*age*(1.-joint)*select(.662,1.13,steelBar);
 }
 // Joinery and deck boards use the boat's own timber directions.
 let timber=abs(c.r-.7294)<.004&&abs(c.g-.4667)<.004;
 let deckBoard=y>4.397&&y<4.425&&abs(n.y)>.781;
 let bank=abs(z+5.2)<7.23&&x<3.23&&y>4.415&&y<5.355;
 if(fine>.003 && (timber||deckBoard||bank)){
    let k=round((z+11.4)/1.72);
    let dz=z+11.4-1.72*k;
    let rowTone=rand(vec2f(k,sign(q.x)));
    let sideFace=abs(n.x)>.6;
    let uv=select(vec2f(q.x,y),vec2f(z,y),sideFace);
    let tex=select(uv,vec2f(z,q.x),deckBoard);
    let raw=textureSampleLevel(materials,stone,tex*vec2f(.617,1.26)+rowTone,16,clamp(log2(foot*428.+.61),0.,6.)).rgb;
    let picked=dot(raw,vec3f(.277,.633,.09))*2.;
    let fiber=noise(tex*vec2f(24.,113.)+2.21*raw.r);
    let patina=.773+.193*picked+.169*(fiber-.43);
    let tip=exp(-121.*abs(x-3.18));
    let wood=vec3f(.475,.31,.226)*patina;
    let support=bank && y<4.791 && !timber;
    let coat=select(wood,vec3f(.074,.104,.138)*patina,support);
    let groove=1.-.46*exp(-71.*abs(fract((y-4.92)/.137+.5)-.5));
    let screw=length(vec2f(fract(dz*3.1+.13)-.5,fract((y-4.92)/.137)-.5));
    let nut=select(0.,1.-smoothstep(.023,.063,screw),sideFace);
    let edge=exp(-114.*min(abs(5.33-y),abs(4.89-y)));
    let dither=1.-.16*exp(-87.*abs(y-4.91));
    let underside=1.-.68*exp(-7.2*max(.0,4.83-y))*select(0.,1.,support);
    let occlusion=1.-.46*exp(-6.*abs(dz+.16))*select(0.,1.,deckBoard&&x<3.24);
    let ambient=vec3f(.167,.213,.26)*(.69+.26*hood);
    let sheen=warm*(.254*edge+.246*nut+.058*tip+.156*reading*exp(-52.*abs(dz)));
    let lit=ambient+warm*(.111+.365*hood+.397*reading)*(.76+.35*rowTone);
    let material=coat*(lit+sheen)*underside*occlusion*dither*select(1.,groove,timber);
    return material;
 }
 if(amberLamp){
   if(y<4.){
     let u=select(z+.89,x+.13,abs(n.z)>.62 && abs(z+.63)>13.);
     let trim=noise(vec2f(u*.71,6.));
     return vec3f(1.,.824,.548)*(.181+.87*trim*trim);
   }
   if(y<4.71){return vec3f(2.11,1.59,.89);}
   if(y<6.45){return vec3f(.32,.235,.151);}
   if(x>3.){return vec3f(1.,.788,.505)*(.49+.87*exp(-19.*row*row));}
   return vec3f(1.,.836,.649)*select(1.94,2.68,y>7.);
 }
 if(s.tag>1.){
    let side=select(vec3f(1.,.073,.038),vec3f(.032,.957,.61),q.x<0.);
    let farSide=ray.x*q.x>0.;
    return side*select(2.58,.108,farSide)+vec3f(.078);
 }
 let beam=abs(fract((z+13.79)/1.88)-.5)*1.88;
 let spill=.105+(.08+.39*noise(vec2f(z*.56,7.1)))*exp(-2.9*beam*beam);
 if(y>2.14 && y<3.945 && c.r<.61 && c.b>.21 && c.g<.606){
   return dunaSaloon(q,ray,n,foot);
 }
 if(y<1.68){
   // Reflected light is brightest on wet paint above the waterline.
   let wave=noise(vec2f(.74*z+f.eye.w*.21,2.5*y+f.eye.w*.23));
   let ripple=noise(vec2f(1.13*z+wave,12.*y-f.eye.w*.43));
   let water=exp(-2.07*y)*(.024+.14*wave+.17*ripple*ripple);
   let gloss=exp(-16.*abs(y-1.57));
   let tint=select(c,vec3f(.56,.682,.674),white);
   let scuff=noise(vec2f(z*4.1,y*19.6));
   let streak=noise(vec2f(z*8.3,.77*y));
   let grime=.77+.15*scuff+.175*streak;
   let tide=smoothstep(.068,.31,y+.12*ripple);
   let lees=abs(fract((z+13.67-.12*(1.2-y))/5.64+.5)-.5)*5.64;
   let fender=exp(-6.4*lees)*smoothstep(-14.5,-13.9,z)*(1.-smoothstep(9.2,9.75,z));
   let shadow=(1.-.73*fender)*(1.-.49*exp(-13.*abs(y-1.32)));
   let outer=tint*(cool*(.83+hood)+warm*(.065+.217*spill+gloss*.18));
   let wash=vec3f(.85,.608,.344)*water+vec3f(.095,.043,.019)*(1.-tide)*streak;
   return shadow*grime*(outer*(.47+.53*tide)+reflectedLight*(.11+gloss)+wash);
 }
 if(y<4.4){
   // Recessed framing, outboard rail and gunwale. Keep a dark
   // silhouette against the glazing with a warm edge on the top rail.
   let rake=3.51-.127*(y-2.15);
   let rail=white && (x>rake+.12 || abs(z+.63)>15.31) && y<2.87;
   if(rail){return cool*.36+warm*(.025+.101*hood*hood+.043*edge);}
   let side=1.-smoothstep(13.56,17.5,abs(z+.63));
   let light=side*(.078+.18*spill+.15*exp(-4.1*abs(y-3.86)));
   let band=exp(-16.*abs(y-4.29));
   let wash=exp(-3.42*abs(y-2.15));
   let grain=noise(vec2f(3.7*z,63.*y)+3.7*noise(q.yz*4.5));
   let anodized=(.74+.126*grain+.171*noise(q.yz*vec2f(.41,1.25)));
   let reflected=reflectedLight*(.14+.73*edge+.21*exp(-46.*abs(y-2.11)));
   return anodized*(c*(cool*(.82+hood)+warm*(light+band*.073+.094*wash))+reflected);
 }
 // Upper-deck panorama glass and cool, lightly instrument-lit bridge.
 if(y>6.46 && z<1.7 && !white && c.b>c.r && c.b>.31){
   let rib=abs(fract((z+12.63)/1.775+.5)-.5)*1.775;
   let glint=exp(-14.*abs(x-2.48));
   let shine=noise(vec2f(z*.65,x*.26));
   return vec3f(.077,.141,.19)*(.31+1.37*edge+.56*shine)+
             warm*(.036+.125*reading+.25*glint+.18*exp(-9.*rib));
 }
 let bridge=x<2.32 && abs(z-7.44)<2.02;
 if(bridge && y>5.3 && y<6.49 && c.b>c.r+.082 && c.g>.23){
   let upper=smoothstep(5.71,6.54,y);
   let console=exp(-7.37*abs(y-5.68))*(.25+.73*noise(q.xz*3.1));
   let screen=vec2f(select(z,q.x,abs(n.z)>.55),y);
   let pane=round(screen.x/1.024);
   let angle=screen.x+.093*rand(vec2f(pane,55.63));
   let streak=pow(noise(vec2f(angle*3.73+ray.z*22.,y*.31)),4.);
   let smudge=noise(screen*vec2f(14.8,6.9)+noise(screen*5.31));
   let sea=vec3f(.831,.497,.23)*pow(noise(vec2f(angle*5.62+ray.z*24.,y*1.6+.38)),4.)*exp(-4.1*abs(y-5.968));
   let seal=1.-.8*exp(-33.*min(abs(y-6.454),abs(y-5.36)));
   let glow=exp(-6.4*abs(y-6.14))*(.32+.38*streak);
   return mix(vec3f(.023,.041,.057),vec3f(.113,.168,.202),upper)+
          vec3f(.113,.292,.263)*console+reflectedLight*edge+
          vec3f(.421,.799,.875)*(.34*streak+glow)*seal*(.58+.22*smudge)+sea;
 }
 let deckLamp=tread*exp(-2.25*abs(y-4.55)-1.31*abs(x-3.67));
 if((x>3.58 || abs(z+.95)>15.) && y<5.42 && (white || c.r<.5)){
    return cool*(.31+.44*hood)+warm*(.028+.32*deckLamp+.111*hood*hood+.075*reading+.057*edge);
 }
 let fill=vec3f(.131,.154,.193)*(.62+.54*hood);
 let bulbDir=normalize(vec3f(sign(q.x)*2.42,6.80,z)-q+vec3f(.001));
 let overhead=reading*(.28+.58*saturate(dot(bulbDir,n)));
 let outline=warm*edge*(.05+.195*reading);
 let cabin=select(.062,.12+.13*hood,bridge);
 let polish=select(.024,.108,white);
 let upper=c*(fill+warm*(cabin+overhead+.41*deckLamp))+outline+polish*hood*warm;
 return upper;
}

fn riverGap(p:vec3f)->f32{
 var banks=array<vec2f,25>(vec2f(-349.,609.),vec2f(-329.,489.),vec2f(-279.,360.),vec2f(-251.,255.),vec2f(-273.,185.),
    vec2f(-287.,150.),vec2f(-284.,110.),vec2f(-279.,85.),vec2f(-261.,99.),vec2f(-226.,148.),vec2f(-174.,203.),vec2f(-87.,289.),
    vec2f(19.,388.),vec2f(158.,513.),vec2f(323.,644.),vec2f(508.,855.),vec2f(690.,1068.),vec2f(885.,1304.),vec2f(1079.,1548.),
    vec2f(1272.,1718.),vec2f(1434.,1830.),vec2f(1532.,1909.),vec2f(1586.,1962.),vec2f(1616.,1987.),vec2f(1601.,1975.));
 let t=clamp((p.z+2500.)/250.,0.,23.999);let i=i32(t);
 let b=mix(banks[i],banks[i+1],fract(t));
 return min(abs(p.x-b.x),abs(p.x-b.y));
}
fn bespoke(at:vec2f)->bool{
 var plots=array<vec4f,13>(vec4f(175.,-900.5,145.,302.),vec4f(-308.9,330.1,213.,333.),vec4f(-653.,-373.,157.,200.),
    vec4f(790.,-203.,120.,93.),vec4f(1493.,228.,75.,83.),vec4f(918.,1937.,114.,218.),vec4f(1385.,2728.,142.,180.),
    vec4f(1431.,2964.,142.,180.),vec4f(1113.,1427.,105.,173.),vec4f(1160.,1377.,113.,155.),vec4f(643.,1685.,132.,155.),
    vec4f(-323.,134.,131.,68.),vec4f(-69.59,452.94,59.,263.));
 var turns=array<f32,13>(-.1114,.719,.44,0.,0.,.66,.19,.19,.69,.69,.117,.288,.356);
 for(var i=0;i<13;i++){
    let d=at-plots[i].xy;let u=cos(turns[i]);let v=sin(turns[i]);
    if(abs(d.x*u-d.y*v)<plots[i].z*.5&&abs(d.x*v+d.y*u)<plots[i].w*.5){return true;}
 }
 return false;
}
@fragment fn surfaceFS(in:Out)->@location(0) vec4f{
 // Cars.h marks 24 to 25.25: paint, cabin, three wheels, window pane.
 let p=in.p;let mark=select(0.,in.tag,in.tag>=24.&&in.tag<=25.25);let g=select(in.tag,0.,mark>0.);
 let canopyU=dpdx(in.uv)*vec2f(2048.,1024.);
 let canopyV=dpdy(in.uv)*vec2f(2048.,1024.);
 let canopyAspect=2.*abs(canopyU.x*canopyV.y-canopyU.y*canopyV.x)/max(.000001,dot(canopyU,canopyU)+dot(canopyV,canopyV));


 let frag=length(fwidth(p));
 let facet=cross(dpdx(p),dpdy(p));
 // Change of the wall tag across the screen. Only front walls of mapped houses carry a ramp.
 let tagRun=vec2f(dpdx(in.ramp),dpdy(in.ramp));
 let eastRun=dpdx(in.p.xz);let southRun=dpdy(in.p.xz);
 if(p.y<-.034){discard;}
 // Clip the moving contact on the hull itself. At this viewing angle
 // 15 cm vertically covers as many pixels as 1.5 m of flat water.
 if(p.y<.42 && f.actor[0].x>.5 && in.model==1u && in.mirror<.5){
    let ship=f.actor[1];
    let axis=vec2f(sin(ship.w),cos(ship.w));
    let s=dot(p.xz-ship.xz,axis);
    let u=dot(p.xz,axis)-f.eye.w*.805;
    let cone=smoothstep(8.,15.2,s);
    let stern=smoothstep(13.5,19.,-s);
    let boil=noise(vec2f(u*.72,.61*f.eye.w));
    let froth=noise(vec2f(u*3.14+boil*1.6,f.eye.w*1.42));
    let speck=noise(vec2f(u*12.4+froth*1.16,f.eye.w*2.64+p.y*6.3));
    let runup=cone+.62*stern;
    let lip=clamp(-.038+.106*boil+.057*(froth-.5)+runup*(.079+.12*boil),-.034,.205);
    if(p.y<lip){discard;}
    let fleck=smoothstep(.41,.77,froth*.55+speck*.45);
    let reach=(.018+.152*runup)*fleck;
    if(p.y<lip+reach){
        let air=vec3f(.68,.65,.593)*(.41+.77*speck+.23*cone);
        return vec4f(grade(air,in.clip.xy),1.);
    }
 }

 let eye=vec3f(f.eye.x,select(f.eye.y,-f.eye.y,in.mirror>.5),f.eye.z);
 let d=normalize(p-eye);
 let dist=length(p-eye);
 var n=normalize(in.n+vec3f(.000001));
 if(mark==24.){n=normalize(n-d*max(0.,dot(d,n)+.01));} // round paint keeps its shape at the edge
 if(dot(d,n)>0.){n=-n;}
 if(f.actor[0].x>.5 && in.model==1u){
    let ship=dunaCruise(in,d,n,frag);
    let light=mix(ship,haze(d),1.-exp(-dist*.00019));
    if(in.mirror>.5){return vec4f(light,1.);}
    let boatZ=clamp(reliefDepth(p),-13.,10.);
    return vec4f(grade(light,in.clip.xy),select(1.,select(-500.,-256.+8.*boatZ,g>=20.&&g<=22.),f.actor[0].z>.5));
 }

 // Fine, three-dimensional ribs and gilded caps share the depth of the
 // building, whether viewed directly, obliquely or in the planar mirror.
 if(in.finish==239. && g==7.75){
    let local=pestLocal(p);
    let glass=riverPane(local,d,frag);
    let light=mix(glass,haze(d),1.-exp(-dist*(.00019+.00115*f.air.y)));
    if(in.mirror>.5){return vec4f(light,1.);}
    return vec4f(grade(light,in.clip.xy),reliefDepth(p));
 }
 if(in.finish==239. && g>=8. && g<=9.5){
    let metal=g<8.125;
    let lit=(.51+.49*abs(n.x))*(1.-.27*abs(n.y));
    let strength=select(select(select(.31,.83,g>8.37),1.34,g>8.86),.152,metal);
    let mark=vec2f(dot(p.xz,vec2f(-.11117,.9938)),p.y);
    let pool=.85+.28*noise(mark*vec2f(.21,.63));
    let edge=dot(p.xz-vec2f(175,-900.5),vec2f(-.11117,.9938));
    let tip=smoothstep(42.,59.,p.y)*smoothstep(33.,45.,abs(edge));
    let finial=smoothstep(83.,98.,p.y);
    let falloff=1.-.65*tip-.56*finial;
    let street=select(1.,2.37,abs(edge)>136.);
    let filament=select(1.89,2.46,in.mirror>.5);
    let tone=select(in.color*strength*lit*pool*falloff,filament*street*in.color,g>9.3);
    let local=pestLocal(p);
    var incident=tone;
    if(local.z<55.4 && abs(local.x)<134. && local.y>0.){
      let normal=localNormal(n);
      let raised=pestFlood(local,normal);
      let balance=select(select(select(.47,.99,g>8.37),1.19,g>8.86),.59,metal);
      let tooth=.90+.15*noise(p.xy*.91)+.12*noise(local.xy*vec2f(5.,8.));
      let sculpture=abs(local.x)<20. && local.z>53.1 && local.y>15.4 && local.y<20.42;
      let patina=max(.25,.77+.33*normal.z-.23*normal.y)*select(1.,.68,sculpture);
      let neutral=select(vec3f(1.),riverStone(local,normal,frag),!metal);
      let grazing=vec3f(1.,.78,.46)*roofLights(local);
      let stoneTone=in.color*balance*(raised+grazing)*tooth*patina*neutral*riverLamp(local);
      let unitLight=select(4.02,2.64,local.y>24.)*(.92+.23*rand(vec2f(round(local.x*1.8),7.9)));
      let lampAge=rand(vec2f(round(local.x*1.79),round(local.z)));
      let opal=vec3f(1.,.858+.136*lampAge,.699+.277*lampAge);
      let output=select(.66+.41*lampAge,.58+.49*lampAge,local.y<21.);
      let luminaire=in.color*unitLight*opal*output;
      incident=mix(tone,select(stoneTone,luminaire,g>9.3),f.counts.w);
    }

    let fog=1.-exp(-dist*(.00019+.00115*f.air.y));
    let fade=smoothstep(.02,.37,f.counts.z);
    let sunTint=mix(vec3f(1.,.484,.245),vec3f(1.,.963,.888),smoothstep(.02,.38,f.sun.y));
    let sunSide=max(dot(n,f.sun.xyz),0.)*shade(p,n)*smoothstep(-.05,.06,f.sun.y);
    let skyFill=mix(vec3f(.119,.143,.217),vec3f(.58,.647,.747),day())*(.83+.18*n.y);
    let stoneDay=select(vec3f(.80,.77,.69),vec3f(.30,.33,.32),metal);
    let night=lamps()*vec3f(1.29,.765,.273)*.62*(1.-.6*abs(n.y));
    let old=stoneDay*(skyFill+sunTint*.63*sunSide+night);
    let sunny=daylit(stoneDay,vec3f(.30,.37,.50)*(.72+.28*n.y)+vec3f(.16,.13,.10)*max(0.,.35-n.y),sunTint*2.1*sunSide);
    let plain=mix(mix(old,sunny,day()*(1.-lamps())),haze(d),fog);
    let radiance=mix(plain,mix(incident,haze(d),fog),fade);
    if(in.mirror>.5){return vec4f(radiance,1.);}
    return vec4f(grade(radiance,in.clip.xy),select(1.,reliefDepth(p),f.counts.w>.0));
 }
 let city=day();let lamp=lamps();let wet=f.air.x;
 let plane=vec2f(select(p.x,p.z,abs(n.x)>.58),p.y);
 let st=select(plane,p.xz,abs(n.y)>.54);
 var c=in.color;
 var extra=vec3f(0.);
 var leaf=0.;
 var crown=0.; // 1 on leaf cards near the camera
 var glass=0.;
 var filmDepth=1.;
 var shop=vec4f(0.);
 let lum=dot(c,vec3f(.23,.65,.12));
 if(g< -19.5){
    let footprint=max(length(canopyU),length(canopyV));
    let m=textureSampleLevel(grove,filt,in.uv,clamp(log2(max(.1,footprint))-.80,0.,6.));
    let facing=smoothstep(.05,.47,canopyAspect);
    if((m.w+.13*m.b)*(.48+.52*facing)<.30){discard;}
    // A card seen from the side is a hard green stroke. Drop it leaf by leaf
    // as it turns away. The patches follow the texture, so they never crawl.
    let nearby=1.-smoothstep(220.,400.,dist*3./f.up.w);
    let turned=abs(dot(facet,d))/max(length(facet),1e-12);
    if(smoothstep(.14,.52,turned)<nearby*rand(floor(in.uv*vec2f(146.,73.))+3.)){discard;}
    let tint=clamp(m.rgb/max(.10,m.w),vec3f(0.),vec3f(1.));
    let sunlit=tint.r;
    let warmth=tint.g-.5;
    let branch=vec3f(.36,.283,.193)*(.62+.70*sunlit);
    let blade=c*vec3f(.97+.49*warmth,.93,.88-.46*warmth)*(.39+.89*sunlit);
    c=mix(blade,branch,tint.b);
    leaf=1.-tint.b;
    crown=leaf*nearby;
 }else if(g< -15.){
    // Blend the four nearest map cells, so edges are smooth lines and not stairs.
    let spot=p.xz+vec2f(3071.5,3583.5);let corner=vec2i(floor(spot));let t=fract(spot);
    let moss=.62*noise(p.xz*.028)+.38*noise(p.xz*.23);
    let grass=mix(vec3f(.147,.228,.118),vec3f(.394,.526,.272),moss);
    c=vec3f(0.);leaf=0.;
    for(var k=0;k<4;k++){
        let o=vec2i(k%2,k/2);let land=landAt(corner+o);
        let w=select(1.-t.x,t.x,o.x==1)*select(1.-t.y,t.y,o.y==1);
        var paint=grass;var soft=.65;
        if(land!=0&&land!=2){
            soft=0.;paint=vec3f(.493,.465,.419);
            if(land==4||land==5){paint=vec3f(.308,.32,.356);}
            if(land==7){paint=vec3f(.14,.32,.361);}
            if(land==1){paint*=.74+.46*moss;let hill=.8*smoothstep(28.,60.,p.y)*smoothstep(-500.,-900.,p.x);paint=mix(paint,grass,hill);soft=.65*hill;}
        }
        c+=w*paint;leaf+=w*soft;
    }
 }else if(((g<-.5&&g> -3.5)||(g< -7.5&&g> -10.5))&&abs(n.y)<.56){
    // A continuous street plinth with recessed glazed shops. Stone openings
    // share proportions within each block, but blinds vary per apartment.
    let style=fract(dot(round(c*255.),vec3f(.137,.293,.511)));
    let ornate=g> -1.5;
    let modern=g< -7.5&&abs(g+9.)>.4;
    let doubleBay=g< -2.5&&g> -3.5;
    let street=p.y<13.6;
    // Mapped houses carry a quarter step in their tag. Each one gets its own bay width.
    let offset=in.ramp-round(g);
    // The flat tag is one end of the ramp, -.25 or +.25 on a mapped house.
    let frontWall=dot(tagRun,tagRun)>1e-11;
    let mapped=abs(offset)>.02||frontWall;
    let paint=vec3u(round(c*255.));
    let house=((paint.r*65536u+paint.g*256u+paint.b)*2654435761u)>>12u;
    let shift=select(0.,-.25+.6*f32(house%1000u)/1000.,mapped);
    let span=vec2f(select(select(3.32,3.64,ornate),3.96,doubleBay)+shift,select(3.72,4.04,ornate));
    let tangent=normalize(vec2f(n.z,-n.x));
    // The first floor borrows height from the storey above, so roof lines and upper rows stay put.
    let lift=select(.55,.25,ornate);
    let above=p.y-13.6;
    var storey=vec2f(floor(above/span.y)*span.y,span.y);
    if(mapped && above>=0. && above<span.y*2.){
        storey=select(vec2f(span.y+lift,span.y-lift),vec2f(0.,span.y+lift),above<span.y+lift);
    }
    let row=select(floor(above/span.y),select(1.,0.,above<span.y+lift),mapped && above>=0. && above<span.y*2.);
    let wall=vec2f(dot(p.xz,tangent)/span.x+.31,row+clamp((above-storey.x)/storey.y,0.,.9999));
    let cell=floor(wall);
    let ledger=rand(cell+style);
    let cloth=rand(cell.yx+vec2f(11.4,4.3)+style);
    let door=street&&fract((cell.x+.5)*.2)<.21;
    // Every five to seven bays one column breaks the rhythm: a balcony or a wider window.
    let period=i32(5u+house%3u);
    let column=((i32(cell.x)+i32(house%97u))%period+period)%period;
    let accent=mapped&&!street&&column==0;
    var balcony=accent&&cell.y>0.&&(house/7u)%3u!=0u;
    // Looks for mapped homes: 0 old Pest, 1 plain, 2 nineteen-thirties, 3 panel block, 4 office, 5 school.
    var look=0u;
    if(mapped&&g> -3.5){
        let roll=(house/13u)%10u;
        look=select(select(0u,1u,roll>=4u),roll-4u,roll>=6u);
    }
    let principal=(ornate||mapped)&&cell.y==0.&&look==0u;
    balcony=balcony&&(look<2u||look==3u);
    let q=vec2f(fract(wall.x)-.5,select(fract(wall.y)-.5,(p.y-11.24)/4.6,street));
    let panel=abs(q);
    let crisp=clamp(frag*.11,.005,.29);
    let fine=1.-smoothstep(.034,.18,crisp);
    var width=select(select(.184+.042*style,.261,doubleBay||modern),select(.395,.284,door),street)
        +select(0.,.085,accent&&look!=4u);
    var ht=select(select(.274,select(.319,.355,mapped),principal),.409,street);
    if(!street){
        let wider=select(0.,.085,accent&&look!=4u);
        if(look==2u){width=.3+wider;ht=.22;}
        if(look==3u){width=.31+wider;ht=.255;}
        if(look==4u){width=.45;ht=.215;}
        if(look==5u){width=.15+wider;ht=.345;}
    }
    let rise=select(0.,select(.104,.157,street),principal||door||(street&&ornate&&look==0u));
    let arch=rise*pow(min(1.,panel.x/width),2.);
    let edge=min(width-panel.x,min(ht-q.y-arch,ht+q.y));
    let aperture=smoothstep(-crisp,crisp,edge);
    shop=vec4f(wall.x,0.,0.,1.);
    let casing=smoothstep(-.06-crisp,-.045+crisp,edge)-aperture;
    let ledge=1.-smoothstep(.028,.043+crisp,abs(q.y+ht+.031));
    let lintel=1.-smoothstep(.021,.035+crisp,abs(q.y-ht-.048+arch));
    let shadow=1.-smoothstep(.023,.062+crisp,abs(q.y+ht+.096));
    let belt=1.-smoothstep(.016,.043+crisp,abs(panel.y-.473));
    let projected=1.-smoothstep(width+.056,width+.099+crisp,panel.x);
    let pier=1.-smoothstep(.023,.048+crisp,abs(panel.x-.45));
    let masonry=mix(vec3f(dot(c,vec3f(.24,.64,.12))),c,.86);
    c=masonry*(.72+.108*style)*select(1.,.79,street);
    // Stone trim strength for each look: casing, floor belt, pier, lintel.
    var trim=vec4f(.22,.16,.105,.23);
    if(look==1u){trim=vec4f(.09,0.,0.,0.);}
    if(look==2u){trim=vec4f(.06,0.,0.,.05);}
    if(look==3u){trim=vec4f(.03,0.,0.,0.);}
    if(look==4u){trim=vec4f(0.);}
    if(look==5u){trim=vec4f(.14,.08,.25,.12);}
    c*=1.+fine*(trim.x*casing+trim.y*belt+trim.z*pier+projected*(.29*ledge+trim.w*lintel-.38*shadow));
    if(!street&&look==2u){
        // Continuous sill and head bands.
        let band=1.-smoothstep(.024,.024+crisp,min(abs(q.y-ht-.04),abs(q.y+ht+.04)));
        c=mix(c,vec3f(.82,.79,.72),band*.55);
    }
    if(!street&&look==3u){
        // Cool concrete panels with open joints.
        c=mix(c,vec3f(dot(c,vec3f(.24,.64,.12)))*vec3f(.94,.98,1.02),.5);
        let joint=max(smoothstep(.482-crisp,.482+crisp,panel.x),smoothstep(.482-crisp,.482+crisp,panel.y));
        c*=1.-.3*joint*(.4+.6*fine);
    }
    if(!street&&look==4u){
        // Ribbon windows over dark spandrels.
        c*=1.-.3*smoothstep(ht+.04-crisp,ht+.04+crisp,panel.y);
    }
    if(mapped && !street && cell.y==0.){
        // Stone line between the tall first floor and the floors above.
        let band=smoothstep(.437-crisp,.437+crisp,q.y);
        c=mix(c,vec3f(.80,.75,.65)*(.92+.16*style),band*.85);
        c*=1.-.3*(1.-smoothstep(.0,.028+crisp,abs(q.y-.425)));
    }
    let slope=vec2f(dot(tangent,d.xz),d.y)/max(.15,-dot(d,n));
    let sash=q+select(.25,.105,modern)*slope/vec2f(span.x,storey.y);
    let rim=min(width-abs(sash.x),min(ht+sash.y,ht-sash.y-rise*pow(min(1.,abs(sash.x)/width),2.)));
    let visible=smoothstep(-crisp,crisp,rim);
    let backing=sash+.55*slope/vec2f(span.x,storey.y);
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
    if(balcony){
        let slabY=-ht-.035;
        let wide=1.-smoothstep(.43,.43+crisp,panel.x);
        let under=smoothstep(slabY-.13-crisp,slabY-.02,q.y)*(1.-smoothstep(slabY-.02,slabY+crisp,q.y));
        c*=1.-.42*under*wide*(.35+.65*fine);
        let slab=(1.-smoothstep(.025,.025+crisp,abs(q.y-slabY)))*wide;
        let rail=smoothstep(slabY,slabY+crisp,q.y)*(1.-smoothstep(slabY+.245,slabY+.245+crisp,q.y))*wide;
        let bars=1.-smoothstep(.07,.18+crisp*9.,abs(fract(q.x*11.)-.5));
        let top=1.-smoothstep(.012,.012+crisp,abs(q.y-slabY-.245));
        c=mix(c,vec3f(.74,.69,.6),slab);
        c=mix(c,vec3f(.07,.07,.068),max(top*wide,rail*mix(.22,bars,fine))*.82);
    }
    let lit=smoothstep(.65,.84,ledger);
    let source=backing-vec2f(.16*(cloth-.5),.077);
    let pool=.22+1.2/(1.+dot(source,source)*49.);
    extra+=pool*visible*depth*(1.-seam*fine*.84)*aperture*mix(vec3f(1.,.54,.249),vec3f(.98,.84,.56),cloth)*lamp*(.012+lit*.54);
    glass=visible*(1.-seam*fine)*aperture*(1.-lit*lamp*.8);
    if(frontWall&&street){
        // One real street door, in the bay nearest the middle of the front.
        let along=dot(p.xz,tangent);
        let perTag=dot(vec2f(dot(eastRun,tangent),dot(southRun,tangent)),tagRun)/dot(tagRun,tagRun);
        let bay=floor((along-offset*perTag)/span.x+.31);
        if(cell.x==bay){
            let s=abs(along-(bay+.5-.31)*span.x);
            let h=p.y-9.;
            let soft=max(.012,frag*.6);
            let reach=select(s-.82,length(vec2f(s,h-2.55))-.82,h>2.55);
            let leaf=1.-smoothstep(-soft,soft,reach);
            let frame=1.-smoothstep(-soft,soft,reach-.24);
            let wallCol=masonry*(.72+.108*style)*.9;
            let grain=.86+.22*noise(vec2f(s*11.,h*.9));
            var timber=mix(vec3f(.25,.135,.062),vec3f(.12,.19,.155),f32((house/11u)%2u))*grain;
            let inset=(1.-smoothstep(.022,.022+soft,abs(abs(s-.41)-.25)))*step(.3,h)*step(h,2.3)
                +(1.-smoothstep(.022,.022+soft,min(abs(h-.3),min(abs(h-1.15),abs(h-2.3)))))*step(.16,s)*step(s,.66);
            timber*=1.-.45*saturate(inset);
            timber*=smoothstep(.0,.03+soft,s);
            if(h>2.55){
                let spoke=abs(fract(atan2(h-2.55,along-(bay+.5-.31)*span.x)*1.2732)-.5);
                let pane=vec3f(.06,.085,.105);
                timber=mix(pane,timber,max(1.-smoothstep(.02,.02+soft,abs(spoke-.5)),
                    1.-smoothstep(.04,.04+soft,min(h-2.55,abs(reach+.05)))));
            }
            c=mix(wallCol,vec3f(.78,.73,.64),frame);
            c=mix(c,timber,leaf);
            c*=1.-.35*(1.-smoothstep(.0,.16,h))*frame;
            extra=vec3f(0.);glass=0.;
        }
    }
 }else{
    if(g>=0.&&c.g>c.r*1.22&&c.g>c.b*1.26&&g<.75){leaf=.93;}
    // Parliament.h uses the same dark glass by day in occupied rooms.
    let occupied=g>.4 && g<.9 && all(vec3u(round(in.color*255.))==vec3u(25,35,46));
    if(occupied){
       glass=.91;
       c*=1.-.48*glass;
       extra+=lamp*g*vec3f(.87,.54,.24);
    }else if(g>=0.&&g<=.5&&abs(n.y)<.52&&dist<610.){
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
    if(g>0. && !occupied){
       let warm=mix(amber,c,.55);
       extra+=warm*min(1.4,g)*(.17+.85*lamp);
    }
 }
 // Shops on the flat ground floors near the river: warm light from six in ten at night.
 // Their signs are rectangles from the export (tag 28).
 if(shop.w>0.&&p.y<13.62&&p.y>9.&&glass>.01){
    let kind=i32(round(-g));
    if((kind==1||kind==2||kind==3||kind==8||kind==10)&&abs(g+f32(kind))<.3&&riverGap(p)<850.&&!bespoke(p.xz)){
       let paint=vec3u(round(in.color*255.));
       let key=(paint.r*65536u+paint.g*256u+paint.b)*2246822519u;
       let other=((((u32(i32(floor(shop.x))+65536)*2654435761u)^key)>>9u)*668265263u)>>11u;
       let warm=vec3f(1.,.66,.33)*(.75+.5*noise(vec2f(p.x+p.z,p.y)*vec2f(2.3,1.4)));
       extra=select(extra*.12,warm*lamp*(.34+.16*f32((other>>3u)%3u)),other%10u<6u);
    }
 }
 // Shop signs, street names, and the letters on trams and stops.
 if(g>27.5){
    let toSigns=vec2f(768./2048.,960./1024.);
    let texels=max(length(canopyU*toSigns),length(canopyV*toSigns));
    let cover=textureSampleLevel(signs,filt,in.uv,clamp(log2(max(1.,texels))-.5,0.,3.)).r;
    if(g>29.5){
       if(cover<.4){discard;}
       extra=select(vec3f(0.),c*(.3+1.1*lamp),g<30.5);
    }else if(g>28.5){
       c=mix(vec3f(.02,.08,.3),vec3f(.9,.92,.94),smoothstep(.25,.7,cover));
       extra=vec3f(0.);
    }else{
       let ink=select(vec3f(.96,.87,.62),vec3f(.17,.09,.05),c.g>.4);
       c=mix(c,ink,smoothstep(.25,.65,cover));
       extra=c*lamp*.55;
    }
 }
 let detail=1.-smoothstep(60.,780.,dist);
 let weather=noise(st*.32);
 c*=.961+.069*weather+detail*.061*(noise(st*2.5)-.43);
 if(mark>0.){c=in.color;leaf=0.;}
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
    // Fade both the colour and relief of paving joints before they alias at shallow angles.
    if(j==6){strength*=1.-smoothstep(12.,44.,dist*sqrt(.45/grazing));}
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

 // Quay walls: cut stones 1.2 m long and a dark wet foot up to 60 cm.
 if(g< -5.1&&g> -5.4){
    if(abs(n.y)<.5){
       let row=floor(p.y/.6);
       let cell=vec2f(p.z/1.2+.5*row,p.y/.6);
       let gap=(.5-abs(fract(cell)-.5))*vec2f(1.2,.6);
       let pixel=2.*dist/(f.up.w*f.screen.y);
       let width=max(.02,pixel*.8);
       let seam=1.-smoothstep(.4*width,1.4*width,min(gap.x,gap.y));
       c*=1.-.42*seam*(1.-smoothstep(70.,260.,dist));
       c*=1.+.11*(rand(floor(cell))-.5)*(1.-smoothstep(70.,260.,dist));
    }
    let tide=1.-smoothstep(.56,.64,p.y+.05*(noise(vec2f(p.z*.9,.5))-.5));
    c*=mix(vec3f(1.),vec3f(.30,.36,.34),tide);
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
 // Near trees keep the direction away from the trunk, whichever side of the
 // card is in view. That gives one round light side and one dark side.
 let ball=normalize(in.n+vec3f(.000001));
 let ballSun=dot(ball,f.sun.xyz);
 let direct=mix(mix(max(sunDot,0.),.24+.59*abs(sunDot),leaf),1.02*smoothstep(-.35,1.,ballSun),crown)*occ*beam;
 // Light passes through the outer leaves. Interiors receive less skylight.
 c*=mix(vec3f(1.),vec3f(.99,.94,.79)*(.78+.22*occ),leaf*city);
 let amb=mix(vec3f(.119,.143,.217),vec3f(.58,.647,.747),city)*(.83+.18*n.y+.12*leaf);
 let bounce=f.screen.w*(.103*city+.041*dusk())*vec3f(1.,.749,.48)*(1.-n.y);
 let saturation=vec3f(dot(c,vec3f(.254,.672,.074)));
 c=mix(saturation,c,1.065);
 var color=c*(amb+bounce+light*(.63*direct)+.72*f.sun.w);
 let skyDay=vec3f(.30,.37,.50)*(.72+.28*mix(n.y,ball.y,crown)+.25*leaf)+vec3f(.16,.13,.10)*max(0.,.35-n.y);
 let green=smoothstep(.02,.14,c.g-max(c.r,c.b));
 let paint=c*mix(vec3f(.93),vec3f(.80,.70,.78),green);
 color=mix(color,daylit(paint,skyDay,light*2.1*direct),city*(1.-lamp));
 // Sun shining through thin leaves: a little yellow green on the side away
 // from the sun, more when you look towards it.
 let through=crown*city*(1.-lamp)*beam*(1.-smoothstep(-.75,.35,ballSun))*(.45+.55*occ);
 color+=light*through*(.24+.42*pow(saturate(dot(d,f.sun.xyz)),3.))*(vec3f(.12,.17,.02)+c*vec3f(2.1,2.,.55));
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
 if(mark==24.&&in.mirror<.5){
    // Clear coat: little mirror from the front, much more at a flat angle.
    let r=reflect(d,n);let coat=.075+.70*pow(1.-saturate(-dot(d,n)),4.);
    color=color*(1.-coat)+carSky(p,r)*coat+light*beam*occ*.75*pow(saturate(dot(r,f.sun.xyz)),260.);
 }
 if((mark==24.25||mark==25.25)&&in.mirror<.5){
    // Car glass. Find the window this ray came through and lay its reflection on top.
    var pane=n;
    if(mark==24.25){
       let car=f.actor[in.model];let turn=heading(car.w);let back=vec2f(turn.x,-turn.y);
       let q=yaw(p-car.xyz,back);let ray=yaw(d,back);
       let way=vec2f(select(1.,-1.,ray.x>0.),select(1.,-1.,ray.z>0.));
       let door=(.80-q.x*way.x)/max(.001,abs(ray.x));
       let screen=(select(1.9,1.15,way.y>0.)-q.z*way.y)/max(.001,abs(ray.z));
       pane=yaw(normalize(select(vec3f(0.,.78,.62*way.y),vec3f(way.x,.27,0.),door<screen)),turn);
    }
    let coat=.085+.72*pow(1.-saturate(-dot(d,pane)),4.);
    let r=reflect(d,pane);
    color=color*vec3f(.60,.66,.65)*(1.-coat)+carSky(p,vec3f(r.x,abs(r.y),r.z))*coat;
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
    let palace=floodZone(p,vec2f(-308.9,330.1),.719,vec2f(106.,169.),47.,1000.); // soft edges, no dimming with height
    let originalPar=par&&p.y>7.&&g>-.5;
    let royal=select(palace*step(-.5,g),1.,originalPar);
    if(royal>0.){
       let column=pow(abs(cos(select(v,u,par)*.294)),6.);
       let wash=(.39+.71*column)*exp(-max(0.,p.y-select(62.,17.,par))*.011);
       let warm=vec3f(1.29,.765,.273);
       let uplight=(1.-.78*abs(n.y))*(1.-glass*.82);
       extra*=mix(vec3f(1.),vec3f(1.,.83,.54),lamp*royal);
       extra+=lamp*c*warm*wash*uplight*royal;
       if(par && abs(u)<18. && p.y>58. && c.r>1.46*c.g){
          let crown=smoothstep(58.,66.,p.y)*(1.-smoothstep(75.,89.,p.y));
          extra+=lamp*warm*crown*c.r*1.51;
       }
    }

    var lit=0.; // pale-stone floodlight already given, so the wall boxes below do not add it twice
    if(in.model==0u&&g>-.5&&g<.8){
       var z=floodZone(p,vec2f(790.,-203.),.138,vec2f(52.,40.),11.,96.);          // Basilica
       z=max(z,.9*floodZone(p,vec2f(341.,1360.),.55,vec2f(150.,70.),118.,185.));  // Citadella + Liberty Statue
       z=max(z,.75*floodZone(p,vec2f(698.,1678.),.117,vec2f(60.,55.),9.,60.));   // Hotel Gellért
       z=max(z,.75*floodZone(p,vec2f(944.,1918.),.659,vec2f(88.,22.),9.,50.));   // BME
       z=max(z,.75*floodZone(p,vec2f(1092.,1443.),.685,vec2f(78.,40.),9.,42.));  // Corvinus
       z=max(z,.75*floodZone(p,vec2f(1120.,1320.),.68,vec2f(42.,24.),9.,45.));   // Market Hall front
       z=max(z,.70*floodZone(p,vec2f(634.,1540.),0.,vec2f(38.,46.),8.,48.));     // Cave church
       z=max(z,.60*floodZone(p,vec2f(-212.2,261.4),.719,vec2f(22.,156.),20.,80.)); // Castle lower walls + round towers
       extra+=lamp*c*vec3f(.86,.60,.31)*z*(.45+.35*(1.-abs(n.y)))*(1.-.8*glass);
       var b=floodZone(p,vec2f(859.4,1473.7),.6513,vec2f(172.,13.),3.,62.);
       b=max(b,.8*floodZone(p,vec2f(1495.4,2244.),.6175,vec2f(192.,15.),2.,22.));
       b=max(b,floodZone(p,vec2f(465.,876.),.472,vec2f(205.,16.),3.,75.));
       b=max(b,floodZone(p,vec2f(12.,1.),.282,vec2f(200.,14.),1.,14.)*(1.-smoothstep(9.,14.,p.y)));
       // Margaret Bridge stone feet: one box for each arm of the elbow.
       var m=floodZone(p,vec2f(-87.,-1743.2),.029,vec2f(96.,18.),1.,9.);
       m=max(m,floodZone(p,vec2f(86.8,-1705.9),-.476,vec2f(88.,18.),1.,9.));
       b=max(b,m*(1.-smoothstep(9.,12.,p.y)));
       extra+=lamp*c*vec3f(.92,.80,.58)*b*.85*(1.-.82*abs(n.y));
       lit=z;
    }
    // Brick, plaster and rock (materials -4 to -6) at about half the brightness. Pale trim
    // inside the same boxes is lifted to match. Flat ground stays dark.
    if(in.model==0u&&g> -6.5&&g<.8&&(g< -3.5||g>-.5)){
       var w=floodZone(p,vec2f(892.6,1957.8),.659,vec2f(70.,100.),9.,45.);        // BME, all wings
       w=max(w,floodZone(p,vec2f(1112.,1426.5),.685,vec2f(34.,88.),9.,42.));      // Corvinus, side wings
       w=max(w,floodZone(p,vec2f(1164.5,1375.),.68,vec2f(38.,76.),9.,45.));       // Market Hall walls
       w=max(w,floodZone(p,vec2f(1381.,2708.),.194,vec2f(58.,80.),9.,45.));       // ELTE North
       w=max(w,floodZone(p,vec2f(1430.,2965.),.194,vec2f(55.,60.),9.,45.));       // ELTE South
       w=max(w,floodZone(p,vec2f(634.,1540.),0.,vec2f(45.,50.),8.,48.));          // Cave church rock
       if(g< -5.5){ // Gellért cliffs. The hill's grass has the same material, so keep only stone colours.
          w=max(w,floodZone(p,vec2f(439.,1344.),.55,vec2f(50.,285.),19.,130.))*smoothstep(-.01,.025,in.color.r-in.color.g);
       }
       extra+=lamp*c*vec3f(.86,.60,.31)*max(0.,.5*w-lit)*(.45+.35*(1.-abs(n.y)))*(1.-smoothstep(.8,.95,n.y))*(1.-.8*glass);
    }
    // Parliament.h, in metres from the base of the drum grid.
    let axis=dot(a,vec2f(-.11117,.9938));
    let span=abs(axis);
    let riverZ=-dot(a,vec2f(.9938,.11117));
    let height=p.y-10.15;
    if(f.counts.z>0. && par && in.model==0u && g>=0. && height>=0. && riverZ> -20. &&
       riverZ<56. && span<134. && (riverZ<40. || span<26.5 || span>102.)){
       let centre=span<25.85;
       let wing=span>=25.85 && span<103.;
       let pitch=select(select(4.8,5.14,wing),select(6.6,5.5,span<19.25),centre);
       let offset=select(select(span-115.,span-64.45,wing),select(span-22.55,span,span<19.25),centre);
       let opening=abs(offset-pitch*round(offset/pitch));
       let pier=.5*pitch-opening;
       let facade=select(select(47.,37.,wing),52.,centre);
       let facing=abs(dot(n.xz,vec2f(-.9938,-.11117)));
       // The same radiance field is evaluated in the wide shot, mirror
       // and detail shot. Only resolvable fine surface detail changes.
       if(f.counts.w>.0){filmDepth=reliefDepth(p);}
       let q=vec3f(axis,height,riverZ);
       let norm=localNormal(n);
       let wash=pestFlood(q,norm);
       let hinge=sign(axis)*(offset-pitch*round(offset/pitch));
       let bayKey=round(10.*(axis-hinge));
       let perBay=rand(vec2f(bayKey,54.8));
       let flame=rand(vec2f(41.64,bayKey));
       let honey=mix(vec3f(1.06,.788,.466),vec3f(.922,.864,.738),flame);
       let deltaZ=riverZ-facade;
       let centrePorch=span<19.25 && riverZ>=52.02 && height>14.4 && height<24.9;
       let passage=wing && deltaZ> -3.01 && deltaZ< -2.92 && height>3.44 && height<13.28;
       let backed=centrePorch && deltaZ<.14;
       let roundel=length(vec2f(opening,height-22.259));
       let upperBay=centrePorch && riverZ<52.31 && height>20.61 && height<24.07;
       let lightHead=length(vec2f((opening-.945*round(opening/.945))/.415,(height-20.65)/.705));
       let carved=upperBay && lightHead>1. && roundel>.591;
       let pigment=in.color;
       let copperCap=height>54.12 && height<71.99 && length(vec2f(axis,riverZ-14.))<15.46;
       let rib=lum<.193 && abs(length(vec2f(axis,riverZ-14.))-14.94*cos(asin(clamp((height-54.15)/18.45,0.,1.))*1.10744))<.49;
       let isTile=pigment.r>1.65*pigment.g && pigment.r<.55;
       // The generic city shader drops its glass flag at 610 m. Read
       // Facade::window pigments directly, including occupied rooms.
       let rgb=vec3u(round(pigment*255.));
       let paint=rgb.x*65536u+rgb.y*256u+rgb.z;
       let litPane=paint==0x19232eu;
       let darkPane=paint==0x19222cu || paint==0x26282fu || paint==0x131a22u || paint==0x2b282au;
       let grain=1.-smoothstep(.026,.149,frag);
       // The clerestory openings are iron-backed rectangles in the mesh.
       // Keep iron sashes elsewhere opaque.
       let clerestory=paint==0x26272cu && centre && deltaZ>.056 && deltaZ<.084 &&
          height>10.45 && height<13. && facing>.94;
       var close=vec3f(0.);
       if(copperCap && (rib||isTile)){
          close=litShell(q,norm,frag,rib);
          // The sheet is matte under an even wash. Compress only the
          // broad hotspot above the drum, leaving the lead ribs intact.
          if(!rib){
             let plate=close.r;
             let gain=.58+.17/max(.33,plate)-.14*smoothstep(.73,1.34,plate);
             close*=vec3f(1.,1.125,1.16)*gain;
          }
       }else if(isTile && height>25.){
          let chamber=abs(span-62.)<16. && height>39.5;
          let poolHeight=select(select(26.35,28.4,centre),40.,chamber);
          let rise=max(0.,height-poolHeight);
          let slope=vec2f(select(riverZ,axis,facing>.5),height+riverZ*.25);
          let tile=slope*vec2f(2.84,4.16);
          let overlap=abs(fract(tile.y)-.5);
          let tooth=abs(fract(tile.x+.5*floor(tile.y))-.5);
          let bevel=exp(-19.*overlap)+.41*exp(-17.*tooth);
          let patina=noise(slope*vec2f(.84,.45));
          let stain=.795+.28*patina+.15*weather;
          let poolX=select(hinge,(span-62.)-8.8*round((span-62.)/8.8),chamber);
          let focus=poolX+.22*rise+.51*(patina-.5);
          let glow=exp(-focus*focus/(1.15+.39*rise)-.43*rise);
          let back=.103+.061*weather+.075*max(0.,norm.z);
          let roofGain=(back+glow*(.23+.33*perBay))*stain*(1.-.27*bevel*grain);
          close=vec3f(1.,.728,.446)*roofGain;
          if(wing && riverZ>35.6 && height>26. && height<32.){
             // Small pale fixtures tucked against each valley of the roof.
             let foot=pool(vec2f(pier*3.44,(height-26.61)*3.5));
             let washUp=pool(vec2f(pier*1.57,(height-26.7)*.73));
             close+=vec3f(.93,.864,.829)*(1.01*foot+.37*washUp);
          }
       }else if(g>.83){
          close=vec3f(2.15,1.79,1.22)*(.88+.28*perBay);
       }else if(upperBay && roundel<=.591){
          let angle=atan2(height-22.259,hinge);
          let petals=abs(roundel-(.391+.085*cos(angle*8.)));
          let rim=(1.-smoothstep(.036,.071+frag*.36,petals))*.48;
          close=vec3f(.026,.044,.087)+vec3f(.48,.337,.20)*rim;
       }else if(passage || backed || carved){
          // Limestone in the sheltered arcade is dark outside each
          // pendant's pool. The base moulding interrupts the throw.
          let pos=vec2f(hinge,height-select(8.62,17.95,centrePorch));
          let focal=pos+vec2f((perBay-.5)*.54,(flame-.5)*.66);
          let energyHere=(.66+.64*perBay)/(1.+(.227+.04*flame)*dot(focal,focal));
          let occlusion=1.-.32*smoothstep(1.51,2.68,opening);
          let soffit=select(12.85,24.1,centrePorch)-.5*opening*opening-height;
          let inset=1.-.32*exp(-2.15*abs(soffit));
          let damp=1.-.29*exp(-.5*abs(height-3.55));
          let work=limestonePatina(p,n,axis,riverZ,height,opening,pier,frag,.76);
          let ambient=(.542+.146*weather+.112*perBay)*select(.966,.887,centrePorch);
          let corner=1.-.33*smoothstep(1.73,2.61,abs(hinge));
          close=(vec3f(1.03,.854,.65)*ambient+honey*.715*energyHere)*occlusion*inset*work*damp*corner;
          if(passage){close*=.59;}
          if(carved){close+=vec3f(.165,.128,.078)*work;}
          if(centrePorch && height<15.29){close*=.41;}
       }else if(litPane || darkPane || clerestory){
          // Project a recess and the room's far wall separately. Curtain
          // edges and warm pools move behind the fixed sash as we pass.
          let eyeRay=localNormal(d);
          let along=dot(eyeRay.xz,vec2f(norm.z,-norm.x));
          let ray=vec2f(along,eyeRay.y)/max(.32,-dot(d,n));
          let level=select(select(4.3,10.47,height>9.9),select(15.38,16.04,centrePorch),height>14.);
          let floorID=select(level,29.,height>26.);
          let winglet=round(hinge/select(.982,1.161,height<14.));
          let room=rand(vec2f(bayKey,floorID));
          let paneAge=rand(vec2f(bayKey+winglet,floorID+.92));
          let curtainDrop=rand(vec2f(bayKey+winglet,floorID+.113));
          let spacing=select(.62,.4725,centrePorch);
          let uv=vec2f(hinge,height-floorID);
          let cell=uv/vec2f(spacing,1.17)+vec2f(.5,.23);
          let id=floor(cell);
          let ripple=rand(id+vec2f(bayKey,floorID))-.5;
          let wall=uv+ray*(1.68+1.14*room);
          let back=wall-vec2f((room-.5)*2.26,1.14+2.8*perBay);
          let lampSpot=1./(1.+dot(back,back)*.67);
          let casing=abs(uv.x+.29*ray.x+(room-.5)*.54);
          let drape=smoothstep(.68,1.59,casing);
          let folds=1.-.22*grain*cos(17.*(uv.x+.29*ray.x)+room);
          let glimmer=select(.42,.87+.51*room,room>.258);
          let occupancy=select(.052+.126*room,.174+.271*room,litPane)*glimmer;
          let curtainEdge=1.14+curtainDrop*3.9+winglet*.037*ray.y;
          let blind=smoothstep(curtainEdge-.06,curtainEdge+.05,uv.y);
          let veil=blind*smoothstep(.5,.86,paneAge);
          let silkRoll=1.+grain*.07*cos(uv.y*57.);
          let tint=vec3f(.491,.39,.292)*(.39+.76*paneAge)*silkRoll;
          let interior=mix(vec3f(1.,.695,.419),vec3f(.94,.856,.713),perBay)*
             occupancy*(.38+lampSpot*1.37+.31*drape*folds);
          // Ripple in old panes slightly bends the opposite bank's
          // reflection. The skyline remains continuous behind the lead.
          let rain=noise(q.xy*vec2f(4.13,.37));
          let tilt=ripple*(.026+.024*grain)+(rain-.5)*.026;
          let reflected=vec2f(along,eyeRay.y)+vec2f(tilt,-.73*tilt);
          let shore=reflected*vec2f(23.,15.)+vec2f(axis*.085,.15);
          let distant=noise(shore);
          let image=exp(-3.8*abs(shore.y-.79*distant));
          let dust=.82+.21*rain+.23*weather;
          let sheen=vec3f(.061,.081,.115)*(.48+.69*distant+.42*ripple)+
             vec3f(.64,.51,.29)*image*(.05+.5*smoothstep(.62,.89,distant));
          let edge=abs(fract(cell)-.5);
          let seam=1.-smoothstep(.007,.028+.74*frag,min((.5-edge.x)*spacing,(.5-edge.y)*1.17));
          let east=(.66+.47*room+.11*ripple)*sheen;
          let film=(mix(interior,tint,veil*.64)+east)*dust*(1.-.67*seam*grain);
          close=film+vec3f(.042,.029,.018);
          if(centre && deltaZ>0. && height<13.){
             // The lower river rooms show cool white light through the
             // paired lancets, above a warmer reflection from the terrace.
             let roomLight=pool(vec2f((wall.x+.28*(room-.5))*.94,(wall.y-1.53)*1.02));
             let windowPower=select(.116+.18*flame,.26+.61*room,span<14. && !clerestory)*(.71+.42*paneAge);
             let sillGlow=exp(-1.3*abs(uv.y-.21));
             close+=(vec3f(.86,.905,1.)*(.166+roomLight)*windowPower+
                     vec3f(.276,.201,.093)*sillGlow)*dust*(1.-.43*seam*grain);
          }
          if(span<21. && abs(riverZ-14.)<21. && height>28.){
             close+=vec3f(.23,.185,.094)*(.56+.74*rain);
          }
          if(centrePorch){
             let lampImage=pool(vec2f((hinge-.82*ray.x+tilt)*3.1,(height-17.95-.82*ray.y)*1.68));
             let backGlow=exp(-.43*abs(uv.y-1.6))*(.09+.183*flame);
             close+=honey*(.67*lampImage+backGlow)*dust;
          }
       }else{
          let stoneGain=limestonePatina(p,n,axis,riverZ,height,opening,pier,frag,lum);
          let lateral=1.-.16*(1.-facing);
          let texture=.926+.125*weather+.087*(noise(q.xy*vec2f(.49,1.02))-.5);
          let multiplier=select(1.315,1.138,lum<.45);
          close=pigment*wash*vec3f(1.04,1.025,1.)*multiplier*stoneGain*texture*lateral;
          if(centrePorch && abs(height-17.95)<3.73){
             let fixture=pool(vec2f(hinge*.83,(height-17.95)*.729));
             close+=vec3f(.157,.106,.057)*(.79+.38*perBay)*fixture;
          }
          if(height<13.5 && height>3.4 && centre && span<19.25 && riverZ>51.9 && lum>.5){
             close+=vec3f(.133,.106,.065)*pool(vec2f((height-6.1)*.31,(opening-1.34)*.62));
          }
       }
       // Lamp colour drifts across banks of fixtures. The towers above
       // the two side chambers receive little light beyond their eaves.
       let zone=noise(vec2f(.029*axis,.106*height+.057*riverZ));
       let dusk=smoothstep(26.8,37.65,height)*(1.-smoothstep(38.,51.,height));
       let edge=smoothstep(24.,33.,span);
       close*=mix(vec3f(1.064,.978,.936),vec3f(1.,1.053,1.089),zone);
       close*=1.-(.21+.12*zone)*dusk*edge;
       if(height<34.5){
          let material=(!litPane && !darkPane && !clerestory && !isTile && g<.83);
          if(material){close*=riverStone(q,norm,frag);}
          close*=riverLamp(q);
       }
       color*=1.-select(.803,.976,litPane || darkPane)*f.counts.z;
       extra=mix(extra,close,f.counts.z);
    }
    if(par && in.model==0u && g>=0. && height>25.){
       let beam=roofLights(vec3f(axis,height,riverZ));
       extra+=lamp*beam*vec3f(1.,.77,.44)*(.29+c.r)*(1.-.67*abs(n.y))*(1.-.85*glass);
    }
    let bridge=abs(dot(p.xz-vec2f(12.,1.),vec2f(.278,.96)));
    if(bridge<14.&&length(p.xz)<225.&&p.y>9.){
       extra+=lamp*vec3f(.93,.654,.304)*(.36*c+.096);
    }
    if(g< -4.5&&g> -5.5){extra+=lamp*amber*.035;}
    // Reflect the Pest quayside wall, road and lights against the same skyline.
    if(f.counts.z>0. && abs(axis)<365. && riverZ> -390. && riverZ<106.){
       let env=f.counts.z;
       let spanBank=abs(axis);
       if(in.model==0u && g> -5.5 && g< -4.5 && p.y<9.03 && riverZ>29.){
          let t=p.y;
          let s=axis;
          let ledge=smoothstep(4.56,4.77,t);
          // Granite courses are staggered. Each cap light is mounted on
          // the higher wall. Both vehicle ramps interrupt the light rhythm.
          let brick=vec2f(s/1.31+floor(t*2.47)*.5,t*2.47);
          let seam=abs(fract(brick)-.5);
          let joints=1.-.18*smoothstep(.375,.49,max(seam.x,seam.y));
          let mottled=(.87+.24*rand(floor(brick)))*(.7+.47*weather);
          let wetline=mix(.53,1.,smoothstep(.1,1.86,t+.43*weather));
          let fixture=round((p.z-2.35)*.2);
          let ageing=rand(vec2f(fixture,4.18));
          let aim=(ageing-.5)*.17;
          let along=abs(p.z-2.35-fixture*5.+aim*(8.81-t));
          let rise=max(.0,8.81-t);
          let fall=1./(1.+.26*rise+.046*rise*rise);
          let flare=.169+(.411+.198*ageing)*rise;
          let beam=exp(-along*along/(flare*flare));
          let door=smoothstep(7.1,8.8,abs(spanBank-64.45))*(1.-smoothstep(123.,133.,spanBank));
          let practical=mix(vec3f(1.,.734,.423),vec3f(1.,.859,.551),ageing);
          let pool=practical*door*(.169+1.31*beam*fall)*(.67+.54*rand(vec2f(fixture,3.)));
          let cap=exp(-abs(t-8.54)*2.72)*exp(-4.9*along*along);
          let mounts=vec3f(1.,.905,.642)*cap*door*(.38+.66*ageing);
          let splash=exp(-abs(t-8.51)*1.16)*.38;
          let granite=vec3f(.037,.038,.049)+vec3f(.019,.017,.012)*splash;
          let dirty=.093*noise(vec2f(axis*.33,p.y*3.))+.023;
          let painted=(granite+ledge*(pool+vec3f(.101,.078,.049))+dirty*vec3f(.57,.56,.61))*wetline*joints*mottled+mounts;
          color=mix(color,painted,env);extra*=1.-env;
       }else if(g<-.5 && g> -10.5 && riverZ<40. && (spanBank>130.||riverZ< -77.)){
          // The surrounding apartments vary from tungsten to cool white.
          let room=rand(floor(vec2f(axis*.274,p.y*.25)));
          let temperature=mix(vec3f(1.02,.89,.66),vec3f(.87,.92,1.12),smoothstep(.19,.83,room));
          let occupied=smoothstep(.51,.91,room);
          color*=mix(vec3f(1.),vec3f(.87,.68,.54),env);
          let shimmer=rand(floor(vec2f(axis*.2857,p.y*.265)));
          let glow=extra.r*(.68+occupied*5.54+.65*shimmer);
          extra=mix(extra,temperature*glow,env);
       }else if(p.y<4.8 && riverZ>38.){
          color*=1.-.57*env;extra*=1.-.68*env;
       }else if(p.y<10.25 && riverZ>38. && abs(n.y)>.46 && in.model==0u){
          let t=abs(fract((p.z-2.35)*.2+.5)-.5)*5.;
          let lit=exp(-.3*t*t)*smoothstep(43.,58.,riverZ)*(1.-smoothstep(61.,71.,riverZ));
          color+=env*c*vec3f(.35,.241,.136)*lit;
       }
       if(in.model==0u && g>=3. && g<5. && spanBank>138. && p.y<14.){
          let lampColor=mix(vec3f(1.,.87,.68),vec3f(.84,.89,1.07),rand(vec2f(round(p.z/12.),1.)));
          extra=mix(extra,select(2.93,4.71,in.mirror>.5)*lampColor,env);
       }
       if(in.model!=0u && p.y<7.9 && p.y>4.72 && riverZ>45. && g>0.5){
          extra+=env*.63*c;
       }
    }

 }
 // A soft white patch on the road in front of every near car.
 if(lamp>.01&&f.j.w>0.&&in.mirror<.5){
    let light=headlamps(p,n);
    extra+=lamp*light*(.05+.95*c)*vec3f(1.,.97,.89);
 }
 // Contact under the trucks and the short beam ahead of each cab.
 if(in.model==0u&&dist<188.&&p.y>8.68&&p.y<9.38&&f.actor[0].w>0.){
    for(var ids=u32(f.actor[0].w);ids>0u;ids=ids>>8u){
       let car=f.actor[ids&127u];
       let dx=p-car.xyz;
       if(dot(dx,dx)>1950.||abs(dx.y)>.43){continue;}
       let q=yaw(dx,vec2f(cos(car.w),-sin(car.w)));
       let longBody=(ids&128u)>0u;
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
 // Pools of light under every street lamp.
 if(lamp>.01){
    let spot=textureSampleLevel(lampMap,filt,(p.xz+vec2f(3072.,3584.))/8192.,0.).rg;
    let drop=spot.g*255.-p.y;
    let pool=spot.r*smoothstep(-.8,.5,drop)*exp(-.13*max(0.,drop-5.));
    extra+=lamp*(1.-f.counts.z)*pool*(c+vec3f(.03))*vec3f(.86,.60,.35)*(.30+.70*max(n.y,0.))*(1.-.7*glass);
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
 return vec4f(grade(color,in.clip.xy),filmDepth);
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

fn quayFlow(loc:vec2f,t:f32,foot:f32)->vec3f{
 let p=vec2f(dot(loc,vec2f(.994,.111)),dot(loc,vec2f(-.111,.994)));
 let bend=noise(p*vec2f(.09,.13)+vec2f(.14*t,.05*t))-.5;
 let r=p+vec2f(1.45*bend,.48*bend);
 let a=noise(vec2f(r.x*.31+r.y*.049-.47*t,r.y*.27+.11*t))-.5;
 let b=noise(vec2f(r.x*1.11-r.y*.17+.89*t,r.y*.62-.17*t)+a*.62)-.5;
 let c=noise(vec2f(r.x*3.58+r.y*.74-1.63*t,r.y*1.37+.39*t)+b*.72)-.5;
 let e=noise(vec2f(r.x*9.7-r.y*1.8+2.9*t,r.y*3.2-.47*t)+c*.85)-.5;
 // Band-limit the displacement. Unresolved slopes widen the light lobe.
 let k=vec4f(1.)-smoothstep(vec4f(.72,.18,.056,.018),vec4f(4.8,1.35,.43,.16),vec4f(foot));
 let waves=vec4f(a,b,c,e)*k;
 return vec3f(dot(waves,vec4f(.36,.535,.71,.52)),
              dot(waves,vec4f(.43,-.52,.46,-.31))+.22*bend,
              1.-dot(k,vec4f(.12,.28,.39,.21)));
}

struct Wash {
  slope:vec2f, // sideways and vertical displacement of the reflected ray
  rough:f32, foam:f32, hull:f32, contact:f32, gain:f32
};

// A packet of short, steep waves. The envelope and the spacing between
// peaks both dilate away from the pressure source. xy = slope and breaker.
fn packet(offset:f32,width:f32,foot:f32)->vec2f{
    let sigma=sqrt(width*width+.08333*foot*foot);
    let s=offset/sigma;
    let height=exp(-.5*s*s);
    let ripple=(s+2.48)*1.26;
    let second=exp(-.5*ripple*ripple);
    return vec2f(1.62*(s*height-.49*ripple*second),height*height+.26*second*second)*(width/sigma);
}

fn cruiseWake(index:i32,size:f32,pt:vec2f,loc:vec2f,ray:vec3f,t:f32,foot:f32)->Wash{
    var w:Wash;
    let vessel=f.actor[index];
    let bow=vec2f(sin(vessel.w),cos(vessel.w));
    let beam=vec2f(bow.y,-bow.x);
    let offset=(pt-vessel.xz)/size;
    let x=dot(offset,bow);
    let y=dot(offset,beam);
    // Intersect the reflected ray with the boat's centre plane. At the
    // hull a long-range average of the palace would erase the dark keel,
    // the cabin windows and their first few metres of broken reflection.
    let toShip=-y/max(.12,dot(ray.xz,beam));
    let along=x+toShip*dot(ray.xz,bow);
    let alt=-ray.y*toShip;
    w.hull=(1.-smoothstep(15.,22.,abs(along)))*smoothstep(-.3,.37,alt)*(1.-smoothstep(2.8,9.,alt));
    let r=abs(y);
    let aft=18.-x;
    if(aft< -1.6||aft>153.||r>10.+.42*aft){return w;}

    // The fronts move with the boat, the foam and eddies with the water.
    let current=vec2f(dot(loc,bow),dot(loc,beam));
    let roll=noise(current*vec2f(.34,.52)+vec2f(.23*t,-.17*t))-.5;
    let boil=noise(current*vec2f(.97,1.36)+vec2f(.75*t+roll,1.49*roll))-.5;
    let silk=noise(current*vec2f(2.47,1.21)+vec2f(.57*roll-.54*t,1.8*boil))-.5;
    let spray=noise(current*vec2f(6.71,2.16)+vec2f(1.35*t+boil,silk))-.5;
    let jag=roll+.44*boil+.21*silk;
    let width=r+jag*(1.28+.009*max(0.,aft));
    let run=max(0.,aft);
    let transom=run-37.;
    let age=max(0.,transom);
    let start=smoothstep(-1.36,.88,aft);
    let tail=1.-smoothstep(53.,149.,run);
    let stern=smoothstep(-2.,.65,transom);
    // Match the raked stem and the narrowing stern at y=0 in Boats.h.
    let tip=saturate(1.-run/7.5);
    let chine=3.43*(1.-tip*tip)*(1.-.30*smoothstep(33.5,37.,run));
    let gap=r+.67*jag-chine;
    let flank=start*(1.-stern);
    let sheet=flank*(1.-smoothstep(.59,2.72+.81*roll,abs(gap)));
    w.contact=flank*(1.-smoothstep(.89,3.49+roll,gap));

    // Divergent crests from the shoulder and the quarters. The outer
    // envelope approaches the deep-water Kelvin angle (tan = 1/sqrt(8)).
    let front=.347*run+2.02*(1.-exp(-.78*run));
    let bowWave=packet(width-front,.84+.013*run,foot/size)*
        (start*tail*exp(-.014*run)*(.97+.65*jag));
    let quarter=packet(width-3.16-.314*age,.96+.016*age,foot/size)*
        (stern*tail*exp(-.015*age)*(.92-.57*jag));
    let crests=bowWave+quarter;
    // Transverse waves in the interior of the fan. U~6.2 m/s relative
    // to the current gives a deep-water wavenumber g/U^2 of .255 rad/m.
    let field=tail*smoothstep(8.,23.,run)*(1.-smoothstep(.23,.36,width/max(run,1.)));
    let phase=.255*(run+.58*width*width/max(run,1.))+.38*jag;
    let crossWave=field*(sin(phase)+.27*sin(phase*2.+.34));
    // The two propeller jets broaden, break up and merge downstream.
    let spread=1.22+.085*age;
    let rim=(width-1.43-.049*age+.57*boil)/spread;
    let jet=stern*tail*exp(-.025*age)*exp(-.66*rim*rim);
    let shear=stern*tail*(1.-smoothstep(.1,1.62+.033*age,abs(width-3.1-.093*age+.75*boil)));
    let churn=saturate(1.18*jet+.59*shear+.73*sheet+.85*crests.y);
    let flutter=(1.17*boil+.63*silk+.42*spray);
    let face=crests.x*sign(y)*(.92+.68*boil+.44*silk);
    w.rough=churn;
    w.slope=vec2f(.006*crossWave+.008*crests.x+.036*churn*(silk-roll),
                  .079*face+.012*crossWave+.089*churn*flutter);
    // Steep back faces see the dark bank. Break the highlight before it
    // can become one long streak running parallel to the hull.
    w.gain=.44*face-.48*abs(face)+.158*crossWave+churn*(1.43*flutter-.61);
    let lace=smoothstep(-.15,.49,.69*roll+.77*boil+.94*silk+1.01*spray);
    let scum=sheet*(.15+.96*exp(-.17*run)+.56*exp(-.39*abs(transom)))+
             1.06*jet+.19*shear+crests.y*(.62+.52*exp(-.16*run));
    w.foam=saturate(scum*(.065+1.26*lace));
    return w;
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
 // Far water is calmer: the small waves die down with distance, the swell stays.
 let calm=mix(1.,.3,smoothstep(120.,800.,distance));
 var slope=(vec2f(h-.455,h2-.462)+micro*(fine-.5)*.24)*calm+vec2f(.32*swell-.16,.2*channel-.09);
 slope*=amp*(1.-.54*smoothstep(.14,.99,cover));
 let refDir=normalize(vec3f(d.x,-d.y,d.z)+vec3f(slope.x,.1*slope.y,slope.y)*.13);
 let dome=sky(refDir);
 let delta=vec2f(dot(f.right.xz,slope),slope.x*.33+slope.y*.77);
 let spread=vec2f(.006,.093+.056*lamps())*mix(.4,1.,smoothstep(.02,.22,-d.y))*(1.-.82*smoothstep(.175,1.05,cover));
 let crossing=f.actor[0].x>.5;
 let quayNight=f.counts.z*(1.-smoothstep(350.,560.,length(pt-vec2f(-45.,-925.))));
 // Every boat close to the camera gets the full wake. Far ones keep thin lines.
 var trailSlope=vec2f(0.);var trailFoam=0.;var trailGain=0.;var trailShade=0.;
 var close:array<f32,8>;
 for(var i=1;i<=7;i++){
    let craft=f.actor[i];
    close[i]=1.-smoothstep(230.,330.,length(vec3f(craft.x,0.,craft.z)-f.eye.xyz));
    if(close[i]<=0.){continue;}
    let size=select(1.,.42,i>4);
    let w=cruiseWake(i,size,pt,loc,d,t,cover/max(.034,-d.y));
    // The crossing boat already has its own wake in the night river below.
    let weight=close[i]*select(1.,1.-quayNight,crossing&&i==1);
    trailSlope+=w.slope*size*weight;
    trailFoam=max(trailFoam,w.foam*weight);
    trailGain+=w.gain*weight;
    trailShade=max(trailShade,w.contact*weight);
 }
 let distorted=uv+spread*delta*mix(1.,.45,lamps())+.5*trailSlope*vec2f(f.right.w,f.up.w);
 let r1=reflectAt(distorted,dome);
 let bleed=vec2f(.0005,.0026+lamps()*.026);
 // Seven taps up and down the wave slope, heaviest in the middle.
 var reflection=.28*r1;
 for(var k=1;k<=3;k++){
    let reach=bleed*(.6*f32(k));
    let weight=array<f32,3>(.19,.12,.05);
    reflection+=weight[k-1]*(reflectAt(distorted-reach,dome)+reflectAt(distorted+reach,dome));
 }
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
 water+=fizz*.105*micro*calm*day();
 // Thin broken streaks in the path of floodlights.
 water+=reflection*lamps()*smoothstep(.23,.68,reflection.r)*(.11+.41*fine);
 // Integrate the angular footprint of the waves over the planar reflection.
 // Near the horizon, slopes facing down are obscured by the next wave and
 // sky rays must be rejected. Short waves smear along the line of sight.
 if(quayNight>.001){
    let foot=min(1.2,cover/max(.045,-d.y));
    let wave=quayFlow(loc,t,foot);
    let depth=-d.y;
    let grazing=1.-smoothstep(.071,.223,depth);
    let scale=vec2f(f.right.w,f.up.w)*(.5+.15*wet);
    let normal=vec2f(dot(loc,vec2f(.994,.111)),dot(loc,vec2f(-.111,.994)));
    let lateral=normal.y+.054*normal.x;
    let drift=noise(vec2f(.94*normal.x-.55*t,.215*lateral+t*.16));
    let catspaw=noise(vec2f(normal.x*4.72+drift*1.32+1.63*t,.92*lateral-t*.38))-.5;
    var wash:Wash;
    if(f.actor[0].x>.5){
        wash=cruiseWake(1,1.,pt,loc,d,t,cover/max(.034,depth));
    }
    let chop=(wave.x*.20+.022*catspaw)*mix(1.34,.53,grazing);
    let spreadY=vec2f(-f.right.y*f.right.w,f.up.y*f.up.w)*.5;
    let along=wave.y*(.02+.044*depth)+.009*catspaw;
    let hotspot=uv+vec2f((along+wash.slope.x)*scale.x,0.)+
         spreadY*(chop*(1.-.66*wash.hull)+wash.slope.y);
    let tilt=.082*grazing*(1.-.944*wash.hull);
    let footprint=(.079+.005*wet+.006*wave.z)*(1.-.82*wash.hull)+.029*wash.rough;
    let kernel=hotspot+spreadY*tilt;
    let lower=spreadY*footprint;
    let wing=vec2f(.0095*scale.x,0.);
    let probe=reflectAt(kernel,dome);
    var glow=probe*probe*.2;
    for(var j=1;j<=4;j++){
       let k=f32(j);
       let step=lower*k*.316+wing*cos(4.59*k);
       let a=reflectAt(kernel+step,dome);
       let b=reflectAt(kernel-step,dome);
       glow+=.1*(a*a+b*b);
    }
    let glints=reflectAt(hotspot+spreadY*.013,dome);
    let irradiance=sqrt(mix(glints*glints,glow,.256+.694*grazing));
    // Unresolved short waves brighten the penumbra at grazing angles.
    // The nearer ripples keep their individual high-frequency highlights.
    let lace=noise(vec2f(normal.x*7.81+1.07*t+wave.y,1.48*lateral-.29*t+drift))-.5;
    let sheen=clamp(1.01+(1.26*wave.y+.51*wave.x+.49*catspaw+.39*lace+.32*(drift-.5))*(1.-.61*grazing),.04,1.97);
    let microLight=mix(1.388,1.336,grazing);
    let broken=.84+.26*noise(vec2f(normal.x*7.53+t*.74,normal.y*.87+.63*wave.x))+.17*lace;
    let channelLuma=dot(irradiance,vec3f(.215,.71,.075));
    let shoulder=1.-.253*smoothstep(.59,1.16,channelLuma);
    let edge=smoothstep(.026,.165,channelLuma)*(1.-smoothstep(.16,.4,channelLuma));
    let bright=irradiance*microLight*shoulder;
    let tint=vec3f(1.055,.982,1.006)*broken;
    let deep=vec3f(.006,.009,.014)*(.65+.53*channel);
    var river=deep+bright*tint*sheen*(.324+.687*fresnel)+edge*vec3f(.021,.017,.014);
    // Reflect each side of the moving hull onto nearby facets of water.
    // Only the first few metres after the contact can see the dark keel.
    // More distant facets also catch isolated saloon and canopy lights.
    if(f.actor[0].x>.5 && wash.hull>.001){
       let craft=f.actor[1];
       let heading=vec2f(sin(craft.w),cos(craft.w));
       let toward=vec2f(heading.y,-heading.x);
       let q=pt-craft.xz;
       let toSide=(-dot(q,toward)-3.55)/max(.28,dot(d.xz,toward));
       let virtualY=-toSide*d.y;
       let chopY=(.011*wave.x+.004*catspaw+.007*lace)*min(1.,.26+.24*max(virtualY,0.));
       let jitter=vec2f((.0011*wave.y+.001*lace)*scale.x,chopY*scale.y);
       let shot=reflectAt(uv+jitter,dome);
       let shift=vec2f(.00084*scale.x,.0018*scale.y);
       let mirror=shot*.56+.22*(reflectAt(uv+jitter-shift,dome)+reflectAt(uv+jitter+shift,dome));
       let front=1.-smoothstep(1.5,5.3,virtualY);
       let contrast=clamp(.70+.82*wave.y+.29*catspaw,.14,1.24);
       let ripple=wave.x+.55*catspaw+.42*wave.y+.21*lace;
       let shadow=1.-smoothstep(-.34,1.55,virtualY+.44*ripple);
       let occlusion=wash.hull*(.72+.27*front);
       let keel=mirror*contrast*vec3f(.964,1.,1.064);
       river=mix(river,keel,occlusion*(.74+.24*shadow));
       river*=1.-.52*shadow*wash.hull;
       // Narrow caustic paths catch the saloon lamps at grazing angles.
       let lampAxis=dot(q,heading)+toSide*dot(d.xz,heading)+.81*wave.y+.34*catspaw;
       let light=abs(fract((lampAxis+13.79)/1.88)-.5);
       let cabin=smoothstep(.38,1.95,virtualY)*(1.-smoothstep(3.55,7.15,virtualY));
       let pattern=exp(-7.3*light)*smoothstep(.025,.575,ripple);
       let facing=1.-smoothstep(12.1,15.2,abs(lampAxis+.63));
       river+=wash.hull*facing*cabin*vec3f(.70,.426,.194)*pattern;
    }
    if(f.actor[0].x>.5){
        // Self-shadow on the back faces of steep waves. Foam scatters
        // the local light diffusely, including spill from the cabins.
        river*=clamp(1.+wash.gain,.083,1.75)*(1.-.82*wash.contact);
        let bubbles=vec3f(.449,.458,.462)+.39*irradiance+
                    vec3f(.239,.161,.084)*wash.hull;
        river=mix(river,bubbles,wash.foam);
    }
    water=mix(water,river,quayNight);
 }
 var wake=0.;
 water*=clamp(1.+.55*trailGain,.45,1.5)*(1.-.4*trailShade);
 let surf=vec3f(.879,.958,.962)*(.22+.78*day())+.3*reflection*lamps();
 water=mix(water,surf,trailFoam*.58);
 for(var i=select(1,2,crossing);i<=7;i++){
    let craft=f.actor[i];
    let heading=vec2f(sin(craft.w),cos(craft.w));
    let diff=pt-craft.xz;
    let lengthHull=select(14.,4.7,i>4);
    let behind=-dot(diff,heading)-lengthHull*.33;
    let width=abs(dot(diff,vec2f(heading.y,-heading.x)));
    let ratio=select(1.,.64,i>4);
    // Far boats: ragged, patchy arms that are gone 60 m astern.
    let along=vec2f(dot(loc,heading),dot(loc,vec2f(heading.y,-heading.x)));
    let rag=noise(along*vec2f(.17,.43)+vec2f(.21*t,0.))-.5;
    let torn=noise(along*vec2f(.46,.9)+vec2f(-.33*t,.17*t));
    let patchy=mix(smoothstep(.28,.72,torn+.55*rag),.38,smoothstep(.6,2.4,cover));
    let line=width-3.*ratio-.19*behind+slope.y*1.12+2.6*rag;
    let ripple=.49+.42*sin(line*5.28-t*3.+h*1.87);
    let cone=smoothstep(-5.,3.,behind)*(1.-smoothstep(9.,60.*ratio,behind));
    let wings=(1.-smoothstep(.09,2.94,abs(line)))*ripple;
    let trail=.42*(1.-smoothstep(1.,6.*ratio+behind*.12,width))*fine;
    wake+=cone*(wings*patchy*1.5+trail)*(1.-close[i]);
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

// Detailed near figures. Poses arrive as thirteen world-space bone matrices.
struct Folk { bones:array<vec4f,39>, paint:array<vec4u,5>, info:vec4f };
@group(2) @binding(0) var<storage,read> folk:array<Folk>;
struct FolkIn {
 @location(0) p:vec3f,@location(1) normalGain:vec4f,@location(2) tag:vec4u,@builtin(instance_index) id:u32
};
fn folkPlace(id:u32,bone:u32,v:vec4f)->vec3f{
 let k=bone*3u;
 return vec3f(dot(folk[id].bones[k],v),dot(folk[id].bones[k+1u],v),dot(folk[id].bones[k+2u],v));
}
fn folkPoint(v:FolkIn,kind:u32)->Out{
 let a=v.tag.y&15u;let b=v.tag.y>>4u;let w=f32(v.tag.z)/255.;
 let p=mix(folkPlace(v.id,a,vec4f(v.p,1.)),folkPlace(v.id,b,vec4f(v.p,1.)),w);
 let n=normalize(mix(folkPlace(v.id,a,vec4f(v.normalGain.xyz,0.)),folkPlace(v.id,b,vec4f(v.normalGain.xyz,0.)),w));
 let paint=folk[v.id].paint[v.tag.x/4u][v.tag.x%4u];
 let c=min(unpack4x8unorm(paint).rgb*v.normalGain.w*1.27*(.93+.07*n.y),vec3f(1.));
 var q=p;
 if(kind==1u){q.y=-p.y;}
 let d=q-f.eye.xyz;
 var clip=vec4f(dot(d,f.right.xyz)*f.right.w,dot(d,f.up.xyz)*f.up.w,.28,dot(d,f.look.xyz));
 if(kind==2u){clip=vec4f(sunlight(p),1.);}
 // Hats, bags and hairstyles this wearer does not have collapse away.
 if(v.tag.w>0u && (u32(folk[v.id].info.x)&(1u<<v.tag.w))==0u){clip=vec4f(2.,2.,2.,1.);}
 return Out(clip,p,c,n,0.,vec2f(0.),f32(kind),0.,127u,0.);
}
@vertex fn folkSunVS(v:FolkIn)->Out{return folkPoint(v,2u);}
@vertex fn folkWorldVS(v:FolkIn)->Out{return folkPoint(v,0u);}
@vertex fn folkReflectVS(v:FolkIn)->Out{return folkPoint(v,1u);}
`
