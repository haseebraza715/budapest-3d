const exposureWGSL = `// Linear FP16 scene, metered on the GPU. One stop of exposure doubles scene light.
struct Settings { dt:f32, lens:f32, lock:f32, night:f32 };
@group(0) @binding(0) var capture:texture_2d<f32>;
@group(0) @binding(1) var bilinear:sampler;
@group(0) @binding(2) var<uniform> settings:Settings;
@group(0) @binding(3) var<storage,read_write> meter:vec4f;
@group(0) @binding(4) var<storage,read> exposure:vec4f;
@group(0) @binding(5) var flare:texture_2d<f32>;
var<workgroup> samples:array<vec2f,128>;
@compute @workgroup_size(128)
fn adapt(@builtin(local_invocation_index) i:u32){
    let cell=vec2f(f32(i%16u),f32(i/16u));
    var value=0.; var weight=0.;
    for(var j=0u;j<4u;j++){
        let uv=(cell+vec2f(f32(j%2u)*.5+.25,f32(j/2u)*.5+.25))/vec2f(16.,8.);
        let v=uv-.5;
        let w=1./(.125+dot(v,v));
        let luminance=dot(textureSampleLevel(capture,bilinear,uv,0.).rgb,vec3f(.2126,.7152,.0722));
        value+=w*log2(clamp(luminance,.005,5.));
        weight+=w;
    }
    samples[i]=vec2f(value,weight);
    workgroupBarrier();
    for(var size=64u;size>0u;size/=2u){
        if(i<size){samples[i]+=samples[i+size];}
        workgroupBarrier();
    }
    if(i==0u){
        let mean=samples[0].x/samples[0].y;
        let wanted=mix(clamp((log2(.245)-mean)*.62,-1.68,1.08),.54,settings.night);
        let previous=meter.x;
        let rate=select(1.36,3.37,wanted<previous);
        let t=select(1.-exp(-settings.dt*rate),1.,meter.w<.5);
        meter=vec4f(select(mix(previous,wanted,t),0.,settings.lock>.5),mean,wanted,1.);
    }
}
@vertex fn quad(@builtin(vertex_index) id:u32)->@builtin(position) vec4f{
    let p=vec2f(f32((id<<1u)&2u),f32(id&2u));return vec4f(2.*p-1.,0.,1.);
}
// Soft optical scatter over five octaves. Work in the same FP16 linear
// space as the sensor, before exposure, so a lamp affects its surroundings.
fn gather(q:vec2f)->vec3f{
 let size=vec2f(textureDimensions(capture));
 let at=q*2./size;
 let t=.918/size;
 let c=textureSampleLevel(capture,bilinear,at,0.).rgb*.4;
 let a=textureSampleLevel(capture,bilinear,at+t,0.).rgb;
 let b=textureSampleLevel(capture,bilinear,at-t,0.).rgb;
 let d=textureSampleLevel(capture,bilinear,at+vec2f(-t.x,t.y),0.).rgb;
 let e=textureSampleLevel(capture,bilinear,at+vec2f(t.x,-t.y),0.).rgb;
 return c+.15*(a+b+d+e);
}
@fragment fn extract(@builtin(position) p:vec4f)->@location(0) vec4f{
 let x=gather(p.xy);
 let luminance=dot(x,vec3f(.23,.686,.084));
 return vec4f(min(x,vec3f(5.7))*smoothstep(.52,1.42,luminance),1.);
}
@fragment fn soften(@builtin(position) p:vec4f)->@location(0) vec4f{
 return vec4f(gather(p.xy),1.);
}
fn rgbAt(uv:vec2f)->vec3f{return textureSampleLevel(capture,bilinear,uv,0.).rgb;}
@fragment fn develop(@builtin(position) point:vec4f)->@location(0) vec4f{
    let size=vec2f(textureDimensions(capture));
    let xy=point.xy/size-.5;let r2=dot(xy,xy);
    // Mild barrel distortion with enough overscan to retain image at corners.
    let uv=.5+xy*(1.+settings.lens*(.21*r2-.106));
    let primary=textureSampleLevel(capture,bilinear,uv,0.);
    var c=primary.rgb;
    if(settings.lens>0.){
        let d=xy*r2*.0024;
        c.r=rgbAt(uv+d).r;c.b=rgbAt(uv-d).b;
        c*=vec3f(.944,1.015,1.098);
    }
    if(primary.a>1.02){
        // Compare opposite depth samples so a smooth slope cancels out.
        var cover=0.;
        let depth=primary.a-1.;
        let radius=clamp(.057*size.y/(depth+.075),2.4,20.);
        for(var k=0;k<6;k++){
           let angle=f32(k)*1.9416;
           let offset=vec2f(cos(angle),sin(angle))*radius*(.36+.134*f32(k))/size;
           let a=primary.a-textureSampleLevel(capture,bilinear,uv+offset,0.).a;
           let b=primary.a-textureSampleLevel(capture,bilinear,uv-offset,0.).a;
           let rolloff=.095+.013*depth;
           cover+=smoothstep(.003,rolloff,(a+b)*.5)*(1.-smoothstep(rolloff,.73+rolloff,max(abs(a),abs(b))));
        }
        c*=1.-cover*.087;
    }

    let scatter=textureSampleLevel(flare,bilinear,uv,.35).rgb*.024
                +textureSampleLevel(flare,bilinear,uv,1.6).rgb*.048
                +textureSampleLevel(flare,bilinear,uv,2.9).rgb*.064
                +textureSampleLevel(flare,bilinear,uv,4.).rgb*.053;
    c+=scatter*select(.36,.845,primary.a>1.02);
    c*=exp2(exposure.x)*(1.045-(.321+.264*settings.lens)*r2);
    let grey=dot(c,vec3f(.213,.715,.072));
    c=mix(vec3f(grey),c,1.03+.045*settings.lens);
    var x=pow(max(c,vec3f(0.)),vec3f(.465));
    x=(x-.36)*(1.113+.028*settings.lens)+.359;
    let toe=max(x-.72,vec3f(0.));
    x=min(x,vec3f(.72))+.28*(1.-exp(-toe/.28));
    let grain=fract(52.982*fract(dot(point.xy,vec2f(.06711056,.00583715))))-.5;
    return vec4f(x+grain*(.010+.009*settings.lens),1.);
}

@fragment fn resolveLens(@builtin(position) point:vec4f)->@location(0) vec4f{
    return textureLoad(capture,vec2i(point.xy),0);
}
`
