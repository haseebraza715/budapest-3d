const assetsURL={
  "cityStreamSize": 214025038,
  "city": [
    "../stream/house-7d560c3d955ed1ae.bin",
    "../stream/house-dc01cfcd02629565.bin",
    "../stream/house-014c8f3ac052247e.bin",
    "../stream/house-1571bee2f8006b31.bin",
    "../stream/house-eac5c21212006674.bin",
    "../stream/house-f48f49ee91cf83d8.bin",
    "../stream/house-c7fb6b14a910e466.bin",
    "../stream/house-2212a99157e5acf9.bin",
    "../stream/house-3ab4b1490f60ffb5.bin",
    "../stream/house-f88896704611dd9c.bin",
    "../stream/house-a72590d5bd26666b.bin",
    "../stream/house-a54c5535f50f723d.bin"
  ],
  "meta": "../stream/meta-b0d10e52bbfda1ca.bin",
  "roads": "../stream/roads-c920705e591a9fec.bin",
  "leaves": "../stream/leaves-ff9acb54ce13d910.bin",
  "day": "../stream/day-c143aba85d4109c8.bin",
  "river": "../stream/river-b02b0c7d8407c74c.mp3",
  "plates": "../stream/plates-d03a362e9a93e87b.bin",
  "field": "../stream/field-549640f45e29dd95.bin",
  "reflectionData": "../stream/reflectionData-0830284f3f365a5c.bin",
  "dusk": "../stream/dusk-21ba69a13dfd0954.jpg",
  "map0": "../stream/map0-a310f3ab0279362f.jpg",
  "map1": "../stream/map1-4613ae88948af257.jpg",
  "map2": "../stream/map2-938d3f87755ab3c4.jpg",
  "map3": "../stream/map3-456eb490d0eb4a56.jpg",
  "map4": "../stream/map4-5357b7b39d5ec0a0.jpg",
  "map5": "../stream/map5-aa64c665ea44b08a.jpg",
  "map6": "../stream/map6-1882169d90f4ca1d.jpg",
  "map7": "../stream/map7-30650a7f1cd4829f.jpg",
  "map8": "../stream/map8-0ccc1a54bd125cc9.jpg",
  "map9": "../stream/map9-b5e17b45c6f8f942.jpg",
  "map10": "../stream/map10-4a64ded102e099c9.jpg",
  "map11": "../stream/map11-ca84b1f7777efaaf.jpg",
  "map12": "../stream/map12-475b096786639940.jpg",
  "map13": "../stream/map13-818d9958caf59827.jpg",
  "map14": "../stream/map14-373aef5c022d4e1d.jpg",
  "map15": "../stream/map15-2828d0b0f7b9ef08.jpg",
  "map16": "../stream/map16-a270d67ec0a67f65.jpg",
  "map17": "../stream/map17-b71934de808cf37a.jpg",
  "map18": "../stream/map18-e0bd90bd79a467ff.jpg",
  "map19": "../stream/map19-a1975b91d5adf735.jpg",
  "map20": "../stream/map20-a96a316ce5fef7fd.jpg",
  "map21": "../stream/map21-81f362445a130c29.jpg",
  "map22": "../stream/map22-a2ecf3e6a35a7e32.jpg",
  "map23": "../stream/map23-b7b78999d6cc56bd.jpg"
};

const plateCount = 26
const probeBounds = [
  [
    [-11.615, -4.575, -34.521],
    [-15.09, -0.0755, -15.09],
    [-15.875, -0.255, -15.875],
    [-5.515, -0.198, -14.591],
    [-2.886, -1.195, -12.531],
    [-7.532, -0.216, -6.733],
    [-3.204, -0.298, -16.415],
  ],
  [
    [11.615, 25.695, 36.135],
    [15.09, 27.10006, 15.09],
    [15.875, 19.355, 15.875],
    [5.515, 10.775, 14.591],
    [7.681, 16.815, 12.531],
    [7.532, 7.80046, 6.733],
    [3.204, 7.505, 16.415],
  ],
  [
    [0.0, 4.5, 11.0],
    [0.0, 3.5, 5.5],
    [0.0, 4.9, 6.0],
    [0.0, 2.25, 8.7],
    [0.0, 4.4, 4.1],
    [0.0, 2.4, 3.7],
    [0.0, 1.8, 7.9],
  ],
  [
    [0.0, 14.0, -8.0],
    [0.0, 7.0, -5.5],
    [0.0, 6.6, -5.8],
    [0.0, 2.25, -8.7],
    [0.0, 8.4, -5.8],
    [0.0, 2.4, -3.7],
    [0.0, 1.8, -7.9],
  ],
]
const exposureWGSL =
  '// Linear FP16 scene, metered on the GPU. One stop of exposure doubles scene light.\nstruct Settings { dt:f32, lens:f32, lock:f32, night:f32 };\n@group(0) @binding(0) var capture:texture_2d<f32>;\n@group(0) @binding(1) var bilinear:sampler;\n@group(0) @binding(2) var<uniform> settings:Settings;\n@group(0) @binding(3) var<storage,read_write> meter:vec4f;\n@group(0) @binding(4) var<storage,read> exposure:vec4f;\n@group(0) @binding(5) var flare:texture_2d<f32>;\nvar<workgroup> samples:array<vec2f,128>;\n@compute @workgroup_size(128)\nfn adapt(@builtin(local_invocation_index) i:u32){\n    let cell=vec2f(f32(i%16u),f32(i/16u));\n    var value=0.; var weight=0.;\n    for(var j=0u;j<4u;j++){\n        let uv=(cell+vec2f(f32(j%2u)*.5+.25,f32(j/2u)*.5+.25))/vec2f(16.,8.);\n        let v=uv-.5;\n        let w=1./(.125+dot(v,v));\n        let luminance=dot(textureSampleLevel(capture,bilinear,uv,0.).rgb,vec3f(.2126,.7152,.0722));\n        value+=w*log2(clamp(luminance,.005,5.));\n        weight+=w;\n    }\n    samples[i]=vec2f(value,weight);\n    workgroupBarrier();\n    for(var size=64u;size>0u;size/=2u){\n        if(i<size){samples[i]+=samples[i+size];}\n        workgroupBarrier();\n    }\n    if(i==0u){\n        let mean=samples[0].x/samples[0].y;\n        let wanted=mix(clamp((log2(.245)-mean)*.62,-1.68,1.08),.54,settings.night);\n        let previous=meter.x;\n        let rate=select(1.36,3.37,wanted<previous);\n        let t=select(1.-exp(-settings.dt*rate),1.,meter.w<.5);\n        meter=vec4f(select(mix(previous,wanted,t),0.,settings.lock>.5),mean,wanted,1.);\n    }\n}\n@vertex fn quad(@builtin(vertex_index) id:u32)->@builtin(position) vec4f{\n    let p=vec2f(f32((id<<1u)&2u),f32(id&2u));return vec4f(2.*p-1.,0.,1.);\n}\n// Soft optical scatter over five octaves. Work in the same FP16 linear\n// space as the sensor, before exposure, so a lamp affects its surroundings.\nfn gather(q:vec2f)->vec3f{\n let size=vec2f(textureDimensions(capture));\n let at=q*2./size;\n let t=.918/size;\n let c=textureSampleLevel(capture,bilinear,at,0.).rgb*.4;\n let a=textureSampleLevel(capture,bilinear,at+t,0.).rgb;\n let b=textureSampleLevel(capture,bilinear,at-t,0.).rgb;\n let d=textureSampleLevel(capture,bilinear,at+vec2f(-t.x,t.y),0.).rgb;\n let e=textureSampleLevel(capture,bilinear,at+vec2f(t.x,-t.y),0.).rgb;\n return c+.15*(a+b+d+e);\n}\n@fragment fn extract(@builtin(position) p:vec4f)->@location(0) vec4f{\n let x=gather(p.xy);\n let luminance=dot(x,vec3f(.23,.686,.084));\n return vec4f(min(x,vec3f(5.7))*smoothstep(.52,1.42,luminance),1.);\n}\n@fragment fn soften(@builtin(position) p:vec4f)->@location(0) vec4f{\n return vec4f(gather(p.xy),1.);\n}\nfn rgbAt(uv:vec2f)->vec3f{return textureSampleLevel(capture,bilinear,uv,0.).rgb;}\n@fragment fn develop(@builtin(position) point:vec4f)->@location(0) vec4f{\n    let size=vec2f(textureDimensions(capture));\n    let xy=point.xy/size-.5;let r2=dot(xy,xy);\n    // Mild barrel distortion with enough overscan to retain image at corners.\n    let uv=.5+xy*(1.+settings.lens*(.21*r2-.106));\n    let primary=textureSampleLevel(capture,bilinear,uv,0.);\n    var c=primary.rgb;\n    if(settings.lens>0.){\n        let d=xy*r2*.0024;\n        c.r=rgbAt(uv+d).r;c.b=rgbAt(uv-d).b;\n        c*=vec3f(.944,1.015,1.098);\n    }\n    if(primary.a>1.02){\n        // Compare opposite depth samples so a smooth slope cancels out.\n        var cover=0.;\n        let depth=primary.a-1.;\n        let radius=clamp(.057*size.y/(depth+.075),2.4,20.);\n        for(var k=0;k<6;k++){\n           let angle=f32(k)*1.9416;\n           let offset=vec2f(cos(angle),sin(angle))*radius*(.36+.134*f32(k))/size;\n           let a=primary.a-textureSampleLevel(capture,bilinear,uv+offset,0.).a;\n           let b=primary.a-textureSampleLevel(capture,bilinear,uv-offset,0.).a;\n           let rolloff=.095+.013*depth;\n           cover+=smoothstep(.003,rolloff,(a+b)*.5)*(1.-smoothstep(rolloff,.73+rolloff,max(abs(a),abs(b))));\n        }\n        c*=1.-cover*.087;\n    }\n\n    let scatter=textureSampleLevel(flare,bilinear,uv,.35).rgb*.024\n                +textureSampleLevel(flare,bilinear,uv,1.6).rgb*.048\n                +textureSampleLevel(flare,bilinear,uv,2.9).rgb*.064\n                +textureSampleLevel(flare,bilinear,uv,4.).rgb*.053;\n    c+=scatter*select(.36,.845,primary.a>1.02);\n    c*=exp2(exposure.x)*(1.045-(.321+.264*settings.lens)*r2);\n    let grey=dot(c,vec3f(.213,.715,.072));\n    c=mix(vec3f(grey),c,1.03+.045*settings.lens);\n    var x=pow(max(c,vec3f(0.)),vec3f(.465));\n    x=(x-.36)*(1.113+.028*settings.lens)+.359;\n    let toe=max(x-.72,vec3f(0.));\n    x=min(x,vec3f(.72))+.28*(1.-exp(-toe/.28));\n    let grain=fract(52.982*fract(dot(point.xy,vec2f(.06711056,.00583715))))-.5;\n    return vec4f(x+grain*(.010+.009*settings.lens),1.);\n}\n\n@fragment fn resolveLens(@builtin(position) point:vec4f)->@location(0) vec4f{\n    return textureLoad(capture,vec2i(point.xy),0);\n}\n'
// Decoding restores the rasteriser's exact RGBA8 bytes. Each row is
// independently predicted from its previous RGB pixel.
function readPlate(data, j) {
  const row = 512 * 3
  let b = j * 512 * row
  const a = new Uint8ClampedArray(512 * 512 * 4)
  for (let y = 0, i = 0; y < 512; y++) {
    let r = 0,
      g = 0,
      blue = 0
    for (let x = 0; x < 512; x++) {
      r = (r + data[b++]) & 255
      g = (g + data[b++]) & 255
      blue = (blue + data[b++]) & 255
      a[i++] = r
      a[i++] = g
      a[i++] = blue
      a[i++] = 255
    }
  }
  return a
}

const clamp = (a, b, c) => Math.max(b, Math.min(c, a)),
  sqr = (x) => x * x,
  mix = (x, y, t) => x + (y - x) * t
const pi = Math.PI,
  rad = pi / 180,
  sin = Math.sin,
  cos = Math.cos,
  unit = (a) => {
    let k = 1 / (Math.hypot(...a) || 1)
    return a.map((x) => x * k)
  },
  dot = (a, b) => a[0] * b[0] + a[1] * b[1] + a[2] * b[2],
  cross = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
const modes = {
  clear: [0, 0.045, 0.01],
  mist: [0, 0.91, 0.28],
  drizzle: [0.46, 0.47, 0.68],
  after: [0.015, 0.26, 0.26],
}
const city = $('city'),
  skyFX = $('weatherLayer'),
  paint = skyFX.getContext('2d'),
  root = document.body
const phonePreview =
  window.self !== window.top && new URLSearchParams(location.search).get('preview') === 'phone'
const handset =
  phonePreview ||
  ((matchMedia('(any-pointer:coarse)').matches ||
    navigator.maxTouchPoints > 0 ||
    /iPhone|iPod/.test(navigator.userAgent)) &&
    Math.min(screen.width, screen.height, innerWidth, innerHeight) <= 540)
root.classList.toggle('handset', handset)
const query = new URLSearchParams(location.search),
  audio = makeSound()
let hour = query.has('hour') ? clamp(+query.get('hour') || 0, 0, 23.99) : 19.78
let wind = [...modes.clear],
  time = 0,
  season = 1,
  muted = true
let mode = 'balanced',
  renderer,
  meta,
  activeUntil = 0,
  snapshot = false
let viewFPS = 0,
  frames = 0,
  fpsStart = 0,
  lastResize = 0,
  scaleFactor = 1
const stamp = (t) =>
  String(Math.floor(t) % 24).padStart(2, '0') +
  ':' +
  String(Math.floor(t * 60 + 0.00001) % 60).padStart(2, '0')
function poses(t) {
  const list = []
  for (let key of ['boat', 'speedboat', 'tram', 'combino', 'cable'])
    for (let a of meta.paths[key]) {
      const q = (t * 2) % a.length,
        i = Math.floor(q),
        A = a[i],
        B = a[(i + 1) % a.length]
      let u = q - i
      if (sqr(A[0] - B[0]) + sqr(A[2] - B[2]) > 900) u = 0
      const da = B[3] - A[3]
      // The Liberty Bridge shuttles follow the historical bridge centreline.
      const model = key === 'tram' ? (a === meta.paths.tram[0] ? 'tram47' : 'tram47b') : key
      list.push({
        key: model,
        pos: [mix(A[0], B[0], u), mix(A[1], B[1], u), mix(A[2], B[2], u)],
        yaw: A[3] + Math.atan2(sin(da), cos(da)) * u,
      })
    }
  return list
}
// Walkers come after vehicles so the existing wake indices stay stable.
// Reserve the final slots for traffic. Slot zero belongs to the static mesh.
const passSides = new Map()
function appendWalkers(actors, eye, inside, t) {
  const paths = meta.paths.walk0
  if (!paths) return
  const candidates = []
  for (let k = 0; k < paths.length; k++) {
    const points = paths[k],
      length = points[points.length - 1][3]
    const count = Math.max(5, Math.round(length / (length > 950 ? 38 : 19)))
    for (let i = 0; i < count; i++) {
      const seed = 17 * k + 29 * i,
        speed = 1.26 + 0.029 * (seed % 7)
      const travel = t * speed
      const d = (((i + 0.56 + 0.178 * sin(seed * 1.912)) * length) / count + travel) % length
      let lo = 0,
        hi = points.length - 1
      while (hi - lo > 1) {
        const mid = (lo + hi) >> 1
        if (points[mid][3] <= d) lo = mid
        else hi = mid
      }
      const a = points[lo],
        b = points[hi],
        u = (d - a[3]) / (b[3] - a[3])
      let x = mix(a[0], b[0], u),
        y = mix(a[1], b[1], u),
        z = mix(a[2], b[2], u)
      // Stay on the same side until a walker has passed. Use local river axes
      // so the offset remains parallel to the tracks when the camera turns.
      const id = k * 1024 + i
      if (Math.abs(y - 9.33) < 0.1) {
        const side = C * (x - eye[0]) - S * (z - eye[2])
        const ahead = Math.abs(S * (x - eye[0]) + C * (z - eye[2]))
        if (ahead > 4 || Math.abs(side) > 1.45) passSides.delete(id)
        else {
          if (!passSides.has(id)) passSides.set(id, Math.sign(side) || 1)
          const ease = clamp((3.65 - ahead) / 2.97, 0, 1)
          const shift =
            passSides.get(id) * clamp(0.96 - Math.abs(side), 0, 0.96) * ease * ease * (3 - 2 * ease)
          x += C * shift
          z -= S * shift
        }
      }
      const dx = x - eye[0],
        dy = y + 1 - eye[1],
        dz = z - eye[2],
        near = dx * dx + dy * dy + dz * dz
      if (near > 420 * 420 || !inside(dx, dy, dz, 3)) continue
      const phase = Math.floor(((travel * 8) / 1.2393 + seed) % 8)
      const key = 'walk' + (8 * (seed % 5) + phase)
      candidates.push({ key, pos: [x, y, z], yaw: Math.atan2(b[0] - a[0], b[2] - a[2]), near, visible: true })
    }
  }
  candidates.sort((a, b) => a.near - b.near)
  for (let i = 0; i < Math.min(12, candidates.length) && actors.length < 33; i++) {
    const actor = candidates[i]
    actors.push(actor)
  }
}
// Both directions on the measured lower banks. Use cumulative distance for
// even speed around the bends and only upload the nearest visible cars.
function appendCars(actors, eye, inside, t) {
  const seen = []
  for (const [lane, points] of meta.paths.car0.entries()) {
    const length = points[points.length - 1][3],
      count = Math.round(length / 90)
    for (let i = 0; i < count; i++) {
      const seed = i * 41 + lane * 187
      const distance =
        (((i + 0.52 + 0.33 * sin(seed * 13.3)) * length) / count + t * (10.9 + 0.14 * lane)) % length
      let lo = 0,
        hi = points.length - 1
      while (hi - lo > 1) {
        const k = (lo + hi) >> 1
        if (points[k][3] > distance) hi = k
        else lo = k
      }
      const a = points[lo],
        b = points[hi],
        k = (distance - a[3]) / (b[3] - a[3])
      const x = mix(a[0], b[0], k),
        z = mix(a[2], b[2], k),
        y = a[1]
      const dx = x - eye[0],
        dy = y - eye[1],
        dz = z - eye[2],
        near = dx * dx + dy * dy + dz * dz
      if (near > 1200 * 1200 || !inside(dx, dy, dz, 5)) continue
      const key = 'car' + ((Math.imul(seed, 2654435761) >>> 29) & 7)
      const prev = points[Math.max(lo - 1, 0)],
        next = points[Math.min(hi + 1, points.length - 1)]
      const vx = mix(b[0] - prev[0], next[0] - a[0], k),
        vz = mix(b[2] - prev[2], next[2] - a[2], k)
      seen.push({ key, pos: [x, y, z], yaw: Math.atan2(vx, vz), near, visible: true })
    }
  }
  seen.sort((a, b) => a.near - b.near)
  for (let i = 0; i < Math.min(mode === 'eco' ? 12 : 30, seen.length) && actors.length < 63; ++i) {
    const item = seen[i]
    actors.push(item)
  }
}
function localPoint(p, a, x, z) {
  return [p[0] + x * cos(a) + z * sin(a), p[1], p[2] + z * cos(a) - x * sin(a)]
}
function appendLive(actors, eye, inside, t) {
  const road = meta.paths.chain
  if (Math.hypot(road[0] - eye[0], road[2] - eye[2]) < 1150) {
    for (const s of [-1, 1])
      for (const start of [0, 100, 179, 248, 352, 431]) {
        const a = (t * (6.8 + 0.47 * s) + start + 128 * s) / 486
        const pos = localPoint(road, road[3], ((a - Math.floor(a)) * 486 - 243) * s, 1.8 * s)
        if (!inside(pos[0] - eye[0], pos[1] - eye[1], pos[2] - eye[2], 9)) continue
        const key = start === 179 ? (s > 0 ? 'chainbus' : 'chainreturn') : 'taxi'
        actors.push({ key, pos, yaw: road[3] + (s < 0 ? pi : 0), visible: true })
      }
  }
}
function frame(dt) {
  const actors = room ? [] : poses(time)
  const { eye, forward, up, right, range, fov } = walkPose()
  const fy = Math.tan((fov * pi) / 360),
    fx = (fy * city.width) / city.height
  const d = ((hour - 12.95) * pi) / 12,
    lat = 47.5 * rad,
    decl = [0.14, 0.024, -0.096, -0.235][Math.round(season)]
  const sun = unit([
    -sin(d) * cos(decl),
    sin(lat) * sin(decl) + cos(lat) * cos(d) * cos(decl),
    sin(lat) * cos(d) * cos(decl) - cos(lat) * sin(decl),
  ])
  let weather = room ? 'clear' : $('weather').value
  wind = wind.map((x, j) => mix(x, modes[weather][j], 1 - Math.exp(-dt * 1.64)))
  const snow = wind[0] * clamp(season - 2, 0, 1),
    rain = wind[0] - snow,
    fog = wind[1],
    cloud = wind[2]
  const flash = reduced ? 0 : Math.max(0, 1 - (time % 16.86) * 2.7) * Math.max(0, rain - 0.81) * 1.25
  const tiles = [],
    shadowTiles = [],
    mirrorTiles = []
  const rx = Math.hypot(1, fx),
    ry = Math.hypot(1, fy),
    sx = eye[0],
    sy = eye[1],
    sz = eye[2]
  function inside(x, y, z, r) {
    let D = forward[0] * x + forward[1] * y + forward[2] * z
    return (
      D >= -r &&
      Math.abs(right[0] * x + right[1] * y + right[2] * z) <= D * fx + r * rx &&
      Math.abs(up[0] * x + up[1] * y + up[2] * z) <= D * fy + r * ry
    )
  }
  // Keep the facade inside the shadow frustum from across the Danube.
  const focus =
    river || canopy ? [175, 43, -900.5] : eye.map((x, i) => x + forward[i] * (site === 'square' ? 34 : range))
  const fr = canopy ? 234 : river ? 164 : site === 'square' ? 72 : 42
  const push = (list, a, b) => {
    const prev = list[list.length - 1]
    if (prev && prev[0] + prev[1] === a) prev[1] += b
    else list.push([a, b])
  }
  for (let k = 0; k < meta.tiles.length; k++) {
    const [a, b, x, y, z, r, mx] = meta.tiles[k],
      dx = x - sx,
      dy = y - sy,
      dz = z - sz
    if (mx < 0 || room) {
      if (mx === -room) {
        push(tiles, a, b)
        if (!handset && [2, 4, 6, 7].includes(room) && mode !== 'eco') push(mirrorTiles, a, b)
      }
      continue
    }
    const near = dx * dx + dy * dy + dz * dz
    if (mx > 0 && near > sqr(mx * (mode === 'eco' ? 0.8 : 1) + r)) continue
    if (inside(dx, dy, dz, r)) {
      push(tiles, a, b)
    }
    if (inside(dx, (site === 'square' ? 18.206 : 0) - y - sy, dz, r + 18) && near < sqr(2400 + r))
      push(mirrorTiles, a, b)
    if (sqr(x - focus[0]) + sqr(z - focus[2]) < sqr(fr * 1.45 + r + 90)) push(shadowTiles, a, b)
  }
  for (const a of actors) {
    const [x, y, z] = a.pos
    a.visible = inside(x - sx, y - sy, z - sz, 58) || inside(x - sx, -y - sy, z - sz, 58)
  }
  if (!room) railFleet(actors, eye, inside, time, site === 'square' ? 9.103 : 0, fy)
  if (!room) appendWalkers(actors, eye, inside, time)
  if (!room) appendLive(actors, eye, inside, time)
  if (!canopy && meta.objects.feet0 && actors.length < 63 && !query.has('probe')) {
    const key = 'feet' + (walk.pace > 0.23 ? 1 + (Math.floor((walk.steps * 16) / (2 * pi)) % 16) : 0)
    actors.push({ key, pos: here(walk.x, 0.004, walk.z), yaw: baseYaw - walk.a, visible: true })
  }
  if (!room) appendCars(actors, eye, inside, time)
  return {
    dt,
    room,
    shadowCentre: focus,
    shadowRadius: fr,
    eye,
    forward,
    up,
    right,
    range,
    fov,
    sun,
    time,
    hour,
    rain,
    fog,
    cloud,
    snow,
    season,
    flash,
    gi: $('indirect').checked,
    actors,
    tiles,
    shadowTiles,
    mirrorTiles,
    msaa:
      mode !== 'eco' &&
      city.width <= 2640 &&
      (!handset || mode === 'ultra' || (room && !snapshot && scaleFactor > 0.9)),
  }
}
function resolution(force = false) {
  const scale = Math.min(devicePixelRatio || 1, mode === 'ultra' ? 2 : handset ? 1.8 : 1.65)
  const caps = handset
    ? { eco: 1000, balanced: 1440, ultra: 1920 }
    : { eco: 1152, balanced: 1750, ultra: 2496 }
  const max = force ? (handset ? 1920 : 3840) : caps[mode] * scaleFactor
  const f = Math.min(force ? 5 : scale, max / Math.max(innerWidth, innerHeight))
  const w = Math.max(4, Math.round(innerWidth * f)),
    h = Math.max(4, Math.round(innerHeight * f))
  if (city.width !== w || city.height !== h) {
    city.width = skyFX.width = w
    city.height = skyFX.height = h
  }
}
let clearingSky = false
function particles(f) {
  if (f.rain <= 0.025 && f.snow <= 0.025 && !clearingSky) return
  clearingSky = f.rain > 0.025 || f.snow > 0.025
  const c = paint,
    w = skyFX.width,
    h = skyFX.height
  c.clearRect(0, 0, w, h)
  const t = f.time,
    r = f.rain
  if (r > 0.025 && !room) {
    c.lineCap = 'round'
    for (let z = 0; z < 3; z++) {
      c.strokeStyle = 'rgba(211,229,248,' + r * (0.23 - 0.04 * z) + ')'
      c.lineWidth = ((0.68 + 0.61 * z) * w) / 1550
      c.beginPath()
      for (let i = 0; i < 1530 * r; i++) {
        const Y = (i * 1589.32 + t * (836 + z * 414 + 75 * sin(i * 31.4))) % (h + 100),
          X = (w + 80 + ((i * 4429.42 + z * 181.4 - t * (185 + z * 31)) % (w + 80))) % (w + 80)
        c.moveTo(X - 20, Y - 60)
        c.lineTo(X - 20 - 3 - z, Y - 46 + 7 * z)
      }
      c.stroke()
    }
  }
}

// Room coordinates are measured in metres, with -Z pointing into each room.
// A route stop always has its own camera, collision bounds and nominal floor.
const rooms = [
  {
    key: 'river',
    id: 0,
    label: 'Országház',
    district: 'Buda · Danube bank',
    start: [0, 0, pi * 0.5, 0.07],
    fov: 27,
  },
  {
    key: 'square',
    id: 0,
    label: 'Kossuth Lajos tér',
    district: 'Parliament · East front',
    start: [117, -15, -1.763, 0.296],
    fov: 59,
  },
  {
    key: 'xvii',
    id: 5,
    label: 'Stairway XVII',
    district: 'XVII. lépcsőház',
    start: [0, 10.2, 0, 0.31],
    fov: 68,
  },
  {
    key: 'gallery',
    id: 7,
    label: 'The gallery',
    district: 'Díszfolyosó',
    start: [0.36, 14.1, -0.032, 0.115],
    fov: 64,
  },
  {
    key: 'stairs',
    id: 1,
    label: 'Grand Stairway',
    district: 'Díszlépcsőház',
    start: [0, 18.32, 0, 0.397],
    fov: 69,
  },
  { key: 'dome', id: 2, label: 'Dome Hall', district: 'Kupolacsarnok', start: [0, 8.12, 0, 0.472], fov: 79 },
  {
    key: 'lounge',
    id: 4,
    label: 'Upper House Lounge',
    district: 'Főrendiházi társalgó',
    start: [0.21, 12.47, -0.027, 0.176],
    fov: 68,
  },
  {
    key: 'chamber',
    id: 3,
    label: 'Upper House Chamber',
    district: 'Főrendiházi ülésterem',
    start: [0, 12.55, 0, 0.198],
    fov: 70,
  },
  {
    key: 'ney',
    id: 6,
    label: 'Béla Ney Hall',
    district: 'Ney Béla-terem',
    start: [0.82, 3.71, -0.192, -0.061],
    fov: 65,
  },
]
let route = [],
  stop = 0,
  site = 'square',
  river = false,
  room = 0,
  baseYaw = 0,
  C = 1,
  S = 0,
  canopy = 0
const param = (k, n) => (query.has(k) && isFinite(+query.get(k)) ? +query.get(k) : n)
const rising = (z, edge, w, h, n) => clamp((edge - z) / w, 0, n) * h
function ground(x, z) {
  if (canopy) return 0
  if (room === 1)
    return (
      rising(z, 14, 0.33, 0.15, 24) +
      rising(z, 4, 0.33, 0.15, 24) +
      rising(z, -6, 0.33, 0.15, 24) -
      rising(-z, -22, 0.33, 0.15, 24) +
      0.074
    )
  if (room === 5) return rising(z, 7, 0.32, 0.16, 18) + rising(z, -1.24, 0.32, 0.16, 18) + 0.08
  if (room === 3) return clamp((z - 2.48) / 1.05, 0, 8) * 0.15
  if (site === 'square') return clamp((74.03 - x) / 0.46, 0, 7) * 0.16 + clamp((71.3 - x) / 0.48, 0, 9) * 0.15
  return 0
}
const here = (x, y, z) =>
  room
    ? [x, y + ground(x, z), z]
    : river
      ? [-286.8 + x, 4.8 + y, -908 + z]
      : [175 + C * x + S * z, 9.067 + ground(x, z) + y + canopy, -900.5 + C * z - S * x]
function resolveSteps(oldX = walk.x, oldZ = walk.z) {
  const keep = (x1, x2, z1, z2) => {
    walk.x = clamp(walk.x, x1, x2)
    walk.z = clamp(walk.z, z1, z2)
  }
  const outside = (xc, zc, min, max = 999) => {
    let x = walk.x - xc,
      z = walk.z - zc,
      r = Math.hypot(x, z)
    if (!r) {
      r = 0.01
      z = r
    }
    const k = clamp(r, min, max) / r
    walk.x = xc + k * x
    walk.z = zc + k * z
  }
  if (canopy) {
    keep(232, 780, -520, 560)
    return
  }
  if (river) {
    keep(-1.36, 0.57, -50, 50)
    return
  }
  switch (room) {
    case 1:
      keep(-4.07, 4.07, -20.94, 35.04)
      if (walk.z < -13.92 && walk.z > -16.09 && Math.abs(walk.x) > 1.32) {
        if (Math.abs(oldX) > 1.32 && (oldZ <= -16.09 || oldZ >= -13.92)) walk.z = oldZ
        else keep(-1.32, 1.32, -20.94, 35.04)
      }
      break
    case 2:
      outside(0, 0, 2.69, 8.6)
      break
    case 3: {
      const w = walk.z > 11.7 ? 10.1 : walk.z < 1.94 ? 2.41 : 0.64
      if (Math.abs(oldX) > w && Math.abs(walk.x) > w && oldZ !== walk.z) walk.z = oldZ
      const limit = walk.z > 11.7 ? 10.1 : walk.z < 1.94 ? 2.41 : 0.64
      keep(-limit, limit, -7.62, 12.92)
      break
    }
    case 4:
      keep(-2.6, 2.6, -12.62, 12.62)
      outside(0, 5.8, 2.12)
      outside(0, -5.8, 2.12)
      break
    case 5:
      keep(-1.66, 1.66, -10.95, 10.95)
      break
    case 6:
      keep(-5.95, 5.95, -5.06, 5.06)
      if (Math.abs(walk.x) < 2.08 && Math.abs(walk.z) < 1.42) {
        if (2.08 - Math.abs(walk.x) < 1.42 - Math.abs(walk.z)) walk.x = Math.sign(walk.x || 1) * 2.08
        else walk.z = Math.sign(walk.z || 1) * 1.42
      }
      break
    case 7:
      keep(-1.68, 1.68, -14.39, 14.39)
      break
    default: {
      if (walk.x < 74.51 && Math.abs(walk.z) > 8.11 && Math.abs(oldZ) <= 8.11) walk.z = oldZ
      // Walk around the reflecting basin. Project onto its long sloping
      // sides or stop at the ends depending on the previous position.
      if (walk.x > 119.5 && Math.abs(walk.z) > 35.2) {
        if (Math.abs(oldZ) > 35.2) walk.x = 119.5
        else walk.z = clamp(walk.z, -35.2, 35.2)
      }
      keep(Math.abs(walk.z) <= 8.11 ? 68.95 : 74.51, 144.21 + 0.145 * walk.z, -50, 50)
      outside(119.85467, -1.30503, 1.63)
      const px = walk.x - 0.134 * walk.z
      if (px > 128.94 && px < 134.88 && walk.z > -33.08 && walk.z < 31.46) {
        if (oldZ <= -33.08) walk.z = -33.08
        else if (oldZ >= 31.46) walk.z = 31.46
        else walk.x = (oldX - 0.134 * oldZ < 131.91 ? 128.94 : 134.88) + 0.134 * walk.z
      }
    }
  }
}
function stats() {
  let frac = (walk.z + 50) * 0.01,
    txt = Math.round(frac * 100) + ' / 100 m'
  if (room) {
    frac = (stop + 0.5) / route.length
    const height = ground(walk.x, walk.z)
    txt =
      room === 1
        ? Math.round(clamp((height + 3.526) / 0.15, 0, 96)) + ' / 96 steps'
        : room === 5
          ? Math.round(clamp((height - 0.08) / 0.16, 0, 36)) + ' / 36 steps'
          : String(stop + 1).padStart(2, '0') + ' / ' + String(route.length).padStart(2, '0')
  }
  if (canopy) {
    frac = 0.5
    txt = 'Aerial view'
  }
  const left = (100 * frac).toFixed(2) + '%'
  if ($('here').style.left !== left) $('here').style.left = left
  if ($('distance').textContent !== txt) $('distance').textContent = txt
  const reached =
    (site === 'square' && walk.x < 70.9) ||
    (room === 1 && walk.z < -17.7) ||
    (room === 5 && walk.z < -9) ||
    (room === 3 && walk.z < -6) ||
    (room === 4 && walk.z < -10) ||
    (room === 7 && walk.z < -12) ||
    (room === 2 && walk.z < -6)
  $('next').classList.toggle('ready', !!reached)
}
function home() {
  const start = canopy ? [451, -229, -2.02, -0.46] : route[stop].start
  Object.assign(walk, {
    x: param('x', start[0]),
    z: param('z', start[1]),
    a: param('a', start[2]),
    pitch: clamp(param('p', start[3]), -1.53, 1.5),
    steps: 0,
    pace: 0,
  })
  resolveSteps()
  time = Math.max(0, param('time', 38.25))
  stats()
}
function choose(k, initial = false) {
  stop = (k + route.length) % route.length
  const entry = route[stop],
    next = route[(stop + 1) % route.length],
    inside = entry.id > 0
  room = entry.id
  site = entry.key
  river = site === 'river'
  canopy = site === 'square' && initial && query.has('overview') ? clamp(param('alt', 232), 80, 510) : 0
  baseYaw = river || room ? 0 : -0.1114
  C = cos(baseYaw)
  S = sin(baseYaw)
  if (!initial) {
    for (let n of ['x', 'z', 'a', 'p', 'fov', 'time', 'probe', 'height', 'floor', 'alt', 'overview'])
      query.delete(n)
    query.set('room', site)
    try {
      history.replaceState(null, '', location.pathname + '?' + query)
    } catch {}
    root.classList.remove('hidden')
    if (!reduced) city.animate([{ opacity: 0.38 }, { opacity: 1 }], { duration: 450, easing: 'ease-out' })
  }
  if (initial || !room) hour = clamp(param('hour', river ? 19.57 : room ? 15.3 : 9.55), 6, 21.5)
  $('clock').textContent = stamp(hour)
  $('hour').value = hour
  $('browse').close()
  resetInputs()
  home()
  document.querySelector('h1').textContent = canopy ? 'The east front' : entry.label
  document.querySelector('#title small').textContent = (room ? 'Országház   /   ' : '') + entry.district
  document.title = entry.label + ' · Duna'
  $('next').textContent = (canopy ? 'Walk the square' : site === 'square' ? 'Go inside' : next.label) + '   →'
  $('next').title = 'Next stop · E'
  $('last').title = route[(stop + route.length - 1) % route.length].label + ' · Q'
  $('from').textContent = room ? 'Entrance' : 'North'
  $('to').textContent = room ? 'Exit' : 'South'
  $('audio').title = room ? 'Footsteps' : 'River sounds'
  $('weather').parentElement.hidden = inside
  Array.from($('stations').children).forEach((node, i) =>
    node.setAttribute('aria-current', i === stop ? 'true' : 'false')
  )
  root.classList.toggle('indoor', inside)
  root.dataset.place = site
  activeUntil = performance.now() + 700
}
function visit() {
  route = rooms.filter((v) => !v.id || meta.tiles.some((t) => t[6] === -v.id))
  $('camera').value = query.get('camera') || (reduced ? 'steady' : 'walk')
  route.forEach((v, i) => {
    const b = document.createElement('button')
    b.innerHTML = '<span>' + ('0' + (i + 1)).slice(-2) + '</span>' + v.label + '<span>↗</span>'
    b.onclick = () => choose(i)
    $('stations').append(b)
  })
  // Detail views retain the same collision model. Start moving to
  // ease back to the walking lens instead of getting stuck in a telephoto view.
  const details = [
    ['The Crown', 'dome', 0, 2.72, 0, -0.133, 19.8],
    ['Stained glass', 'stairs', 3.91, -13.68, 1.89, 0.399, 54],
    ['Lotz frescoes', 'stairs', 0, 7.6, 0, 1.381, 47],
    ['Cigar rests', 'gallery', -0.68, 9.875, -1.57, -0.211, 35],
    ['Gilded doorway', 'stairs', 0, -12.9, Math.PI, 0.145, 21.9],
    ['Writing desks', 'chamber', -2.9, 12.68, 0.43, 0.005, 58],
    ['Craft figures', 'lounge', 2.46, 4.15, 0.765, 0.486, 41],
    ['Landing XVII', 'xvii', 0.42, -10.68, 2.53, -0.102, 68],
  ]
  for (const [name, key, x, z, a, p, fov] of details) {
    const b = document.createElement('button')
    b.textContent = name + ' ↗'
    b.onclick = () => {
      for (const n of ['alt', 'overview', 'height', 'time', 'floor', 'probe']) query.delete(n)
      for (const [k, v] of Object.entries({ room: key, x, z, a, p, fov, hour })) query.set(k, v)
      try {
        history.replaceState(null, '', location.pathname + '?' + query)
      } catch {}
      choose(
        route.findIndex((r) => r.key === key),
        true
      )
    }
    $('details').append(b)
  }
  $('platform').onclick = () => {
    for (const n of ['alt', 'height', 'probe', 'overview']) query.delete(n)
    const side = { room: 'square', x: 140.1, z: 22, a: 0.223, p: -0.006, fov: 38, time: 42.3 }
    for (const [k, v] of Object.entries(side)) query.set(k, v)
    try {
      history.replaceState(null, '', location.pathname + '?' + query)
    } catch {}
    choose(
      route.findIndex((r) => r.key === 'square'),
      true
    )
  }
  $('overhead').onclick = () => {
    for (let n of ['x', 'z', 'a', 'p', 'fov', 'time', 'alt', 'height']) query.delete(n)
    query.set('room', 'square')
    query.set('overview', '1')
    try {
      history.replaceState(null, '', location.pathname + '?' + query)
    } catch {}
    choose(
      route.findIndex((r) => r.key === 'square'),
      true
    )
  }
  $('list').onclick = () => {
    resetInputs()
    $('browse').showModal()
  }
  $('back').onclick = () => $('browse').close()
  $('last').onclick = () => choose(stop - 1)
  $('next').onclick = () => choose(stop + (canopy ? 0 : 1))
  const n = route.findIndex((v) => v.key === (query.get('room') || 'stairs'))
  choose(n < 0 ? 1 : n, true)
}

const keys = new Set(),
  pad = { x: 0, z: 0 },
  reduced = matchMedia('(prefers-reduced-motion:reduce)').matches
const walk = { x: 3.6, z: -50, a: 0, pitch: 0, pace: 0, steps: 0 }
let lastTick = 0,
  due = 0,
  lastStamp = '',
  viewTouch = null,
  padId = null
function aim(x, y) {
  walk.a += x
  walk.pitch = clamp(walk.pitch + y, -1.535, 1.5)
  activeUntil = performance.now() + 1150
}
function walkPose() {
  const body = $('camera').value === 'body',
    steady = $('camera').value === 'steady'
  const mag = steady ? 0 : (body ? 1.6 : 0.72) * Math.min(1, walk.pace / 1.65),
    q = walk.steps
  const a = walk.a - baseYaw,
    p = walk.pitch + 0.005 * mag * sin(q * 2 + 0.4)
  const eye = here(walk.x, clamp(param('height', 1.645), 0.18, 2.1) + 0.024 * mag * sin(q * 2), walk.z)
  const forward = [sin(a) * cos(p), sin(p), -cos(a) * cos(p)]
  const axis = [cos(a), 0, sin(a)],
    vertical = cross(axis, forward),
    roll = 0.011 * mag * sin(q)
  const right = axis.map((v, i) => v * cos(roll) + vertical[i] * sin(roll))
  const up = cross(right, forward)
  const fov =
    clamp(param('fov', canopy ? 29 : route[stop].fov + (body ? 9 : 0)), 12, 105) +
    Math.max(0, 1 - city.width / city.height) * (river ? 55 : 30)
  return { eye, forward, right, up, range: 19, fov }
}
function move(dt) {
  const down = (a, b) => Number(keys.has(a) || keys.has(b)),
    side = down('d', 'arrowright') - down('a', 'arrowleft') + pad.x,
    forward = down('w', 'arrowup') - down('s', 'arrowdown') - pad.z
  const strength = Math.hypot(side, forward),
    speed = (keys.has('shift') ? 3.32 : 1.68) * (canopy ? 10 : 1)
  const step = (dt * speed) / Math.max(1, strength),
    a = walk.a
  const x = walk.x,
    z = walk.z
  walk.x = x + step * (cos(a) * side + sin(a) * forward)
  walk.z = z + step * (sin(a) * side - cos(a) * forward)
  if (strength) {
    resolveSteps(x, z)
    if (room && query.has('fov')) {
      const target = route[stop].fov
      const lens = mix(param('fov', target), target, 1 - Math.exp(-dt * 3.9))
      if (Math.abs(lens - target) < 0.2) query.delete('fov')
      else query.set('fov', lens.toFixed(3))
    }
  }
  const d = Math.hypot(walk.x - x, walk.z - z)
  walk.steps += d * 4.25
  walk.pace = mix(walk.pace, d / Math.max(0.0001, dt), 1 - Math.exp(-13 * dt))
  if (strength) activeUntil = performance.now() + 800
  if (strength) stats()
}
function resetInputs() {
  keys.clear()
  padId = viewTouch = null
  pad.x = pad.z = 0
  $('pad').firstElementChild.style.transform = ''
}
function resize() {
  if (!snapshot) resolution()
}
let feedbackTimer = 0
async function takePhoto() {
  if (snapshot || !renderer) return
  clearTimeout(feedbackTimer)
  resetInputs()
  if ($('settings').open) $('settings').close()
  const message = $('processing')
  message.hidden = false
  message.textContent = 'Taking photograph…'
  snapshot = true
  try {
    resolution(true)
    const f = frame(0)
    const frames = f.room && renderer.settled && mode !== 'eco' ? (handset ? 8 : 32) : 1
    for (let i = 0; i < frames; i++) {
      if (i % 4 === 0) {
        await new Promise(requestAnimationFrame)
        message.textContent = frames > 1 ? 'Exposing ' + (i + 1) + ' / ' + frames : 'Taking photograph…'
      }
      renderer.draw(f)
      if ((i + 1) % 4 === 0 && i !== frames - 1) await renderer.flushed()
    }
    const photo = await new Promise((ok, bad) =>
      city.toBlob((blob) => (blob ? ok(blob) : bad(new Error('Cannot encode photograph'))), 'image/png')
    )
    const a = document.createElement('a')
    a.download = 'Duna-' + site + '-' + stamp(hour).replace(':', '') + '.png'
    a.href = URL.createObjectURL(photo)
    a.click()
    setTimeout(() => URL.revokeObjectURL(a.href), 45000)
    message.textContent = city.width + ' × ' + city.height + '   ·   PNG'
  } catch (e) {
    console.warn('Photograph', e.message)
    message.textContent = 'Could not save photograph'
  } finally {
    snapshot = false
    lastTick = 0
    due = 0
    resize()
    feedbackTimer = setTimeout(() => (message.hidden = true), 1850)
  }
}
function configure() {
  visit()
  resize()
  $('lock').checked = query.has('locked')
  $('indirect').checked = !query.has('noGI')
  root.classList.toggle('hidden', query.has('clean'))
  window.addEventListener('resize', resize)
  window.addEventListener('blur', resetInputs)
  document.addEventListener('visibilitychange', resetInputs)
  window.addEventListener('keydown', (e) => {
    if (snapshot || e.metaKey || e.altKey || e.ctrlKey || $('browse').open || $('settings').open) return
    let k = e.key.toLowerCase()
    if (['a', 'd', 's', 'w', 'arrowup', 'arrowdown', 'arrowleft', 'arrowright', 'shift'].includes(k)) {
      keys.add(k)
      e.preventDefault()
    }
    if (e.repeat) return
    if (k === 'e' || k === 'q') {
      e.preventDefault()
      choose(stop + (k === 'e' ? 1 : -1))
      return
    }
    if (k === 'p') {
      takePhoto()
      return
    }
    if (k === 'g') $('list').click()
    if (/^[1-9]$/.test(k) && Number(k) <= route.length) choose(Number(k) - 1)
    if (k === 'h' || k === 'escape')
      root.classList.toggle('hidden', k === 'escape' ? false : !root.classList.contains('hidden'))
    if (k === 'r') {
      resetInputs()
      home()
    }
    if (k === 'm') $('audio').click()
  })
  window.addEventListener('keyup', (e) => keys.delete(e.key.toLowerCase()))
  city.onpointerdown = (e) => {
    if (snapshot || viewTouch || e.button !== 0) return
    city.setPointerCapture(e.pointerId)
    viewTouch = { id: e.pointerId, x: e.clientX, y: e.clientY, m: 0, s: performance.now() }
  }
  city.onpointermove = (e) => {
    if (!viewTouch || viewTouch.id !== e.pointerId) return
    const dx = e.clientX - viewTouch.x,
      dy = e.clientY - viewTouch.y
    viewTouch.x = e.clientX
    viewTouch.y = e.clientY
    viewTouch.m += Math.abs(dx) + Math.abs(dy)
    const v = 2.87 / Math.max(310, Math.min(innerWidth, innerHeight))
    aim(-v * dx, v * dy)
  }
  city.onpointerup = (e) => {
    if (viewTouch?.id === e.pointerId) {
      if (viewTouch.m < 6 && performance.now() - viewTouch.s < 420) root.classList.toggle('hidden')
      viewTouch = null
    }
  }
  city.onpointercancel = city.onlostpointercapture = (e) => {
    if (viewTouch?.id === e.pointerId) viewTouch = null
  }
  const stick = $('pad')
  function steer(e) {
    if (e.pointerId !== padId) return
    const r = stick.getBoundingClientRect(),
      x = e.clientX - r.x - r.width / 2,
      z = e.clientY - r.y - r.height / 2,
      dist = Math.max(32, Math.hypot(x, z))
    pad.x = x / dist
    pad.z = z / dist
    stick.firstElementChild.style.transform = 'translate(' + pad.x * 32 + 'px,' + pad.z * 32 + 'px)'
  }
  stick.onpointerdown = (e) => {
    padId = e.pointerId
    stick.setPointerCapture(padId)
    steer(e)
  }
  stick.onpointermove = steer
  stick.onpointercancel =
    stick.onpointerup =
    stick.onlostpointercapture =
      (e) => {
        if (padId === e.pointerId) {
          pad.x = pad.z = 0
          padId = null
          stick.firstElementChild.style.transform = ''
        }
      }
  $('reset').onclick = home
  $('options').onclick = () => {
    resetInputs()
    $('settings').showModal()
  }
  $('print').onclick = takePhoto
  $('close').onclick = () => $('settings').close()
  $('settings').onclick = (e) => {
    const r = e.currentTarget.getBoundingClientRect()
    if (
      e.target === e.currentTarget &&
      (e.clientX < r.left || e.clientX > r.right || e.clientY < r.top || e.clientY > r.bottom)
    )
      e.currentTarget.close()
  }
  $('hour').oninput = (e) => {
    hour = +e.target.value
    $('clock').textContent = stamp(hour)
  }
  $('quality').onchange = (e) => {
    mode = e.target.value
    scaleFactor = 1
    resize()
  }
  $('audio').onclick = async () => {
    try {
      await audio.enable(muted)
      muted = !muted
      icon($('audio'), muted ? 'mute' : 'sound')
      $('audio').setAttribute('aria-pressed', String(!muted))
    } catch (e) {
      console.error(e)
    }
  }
}
function tick(now) {
  if (!renderer) return
  requestAnimationFrame(tick)
  if (document.hidden || snapshot) return
  const target = mode === 'eco' ? 24 : handset && now > activeUntil ? 30 : 60,
    period = 1000 / target
  if (now + 0.8 < due) return
  due = (now - due >= period ? now : due) + period
  const dt = lastTick ? clamp((now - lastTick) * 0.001, 0.001, 0.08) : 0.016
  lastTick = now
  if (!query.has('freeze')) time += dt
  move(dt)
  const f = frame(dt)
  renderer.draw(f)
  particles(f)
  if (!muted) audio.update(f)
  if (!fpsStart) fpsStart = now
  if (++frames && now - fpsStart > 1100) {
    viewFPS = Math.round((frames * 1000) / (now - fpsStart))
    frames = 0
    fpsStart = now
    if (mode === 'balanced' && now - lastResize > 3500) {
      const next = clamp(scaleFactor + (viewFPS < 23 ? -0.12 : viewFPS > target * 0.94 ? 0.06 : 0), 0.68, 1)
      if (next !== scaleFactor) {
        scaleFactor = next
        lastResize = now
        resize()
      }
    }
  }
}

function hosted(name) {
  return assetsURL[name]
}
async function getFile(name) {
  const response = await fetch(hosted(name))
  if (!response.ok) throw Error('Missing asset ' + name + ' (' + response.status + ')')
  return response
}
// Keep at most three cacheable transfers in flight. The decompressor
// reads one byte stream in order, independent of HTTP response ordering.
function cityStream() {
  const parts = assetsURL.city,
    waiting = []
  let next = 0
  // Large transfers can evict each other from a browser's HTTP cache.
  // Persist just the content-addressed city chunks when storage is available.
  const storage = (async () => {
    try {
      const cache = await caches.open('duna-mesh-v1:' + new URL('.', location.href).pathname)
      const keep = new Set(parts.map((p) => new URL(p, location.href).href))
      for (const request of await cache.keys()) if (!keep.has(request.url)) await cache.delete(request)
      return cache
    } catch {
      return null
    }
  })()
  async function readPart(path) {
    const cache = await storage
    if (cache) {
      const stored = await cache.match(path).catch(() => null)
      if (stored) return new Uint8Array(await stored.arrayBuffer())
    }
    const response = await fetch(path)
    if (!response.ok) throw Error('Missing asset ' + path)
    const data = await response.arrayBuffer()
    if (cache) await cache.put(path, new Response(data)).catch(() => {})
    return new Uint8Array(data)
  }
  function schedule() {
    if (next === parts.length) return
    waiting.push(readPart(parts[next++]).catch((error) => ({ error })))
  }
  for (let i = 0; i < 3; i++) schedule()
  return new ReadableStream({
    async pull(controller) {
      const part = await waiting.shift()
      if (part.error) {
        controller.error(part.error)
        return
      }
      controller.enqueue(part)
      schedule()
      if (!waiting.length) controller.close()
    },
  })
}
async function assetBytes(name) {
  return new Uint8Array(await (await getFile(name)).arrayBuffer())
}
async function decode(name, n) {
  const stream = (await getFile(name)).body
  const source = stream.pipeThrough(new DecompressionStream('gzip'))
  if (!n) return new Uint8Array(await new Response(source).arrayBuffer())
  const data = new Uint8Array(n),
    r = source.getReader()
  let offset = 0
  while (true) {
    const { done, value } = await r.read()
    if (done) break
    data.set(value, offset)
    offset += value.byteLength
  }
  if (offset !== n) throw Error('Incomplete ' + name + ' data')
  return data
}
// compact.cpp writes up to 32766 indices per block, with a uint16 vertex
// count, two index byte planes and twenty vertex byte planes. Stream into
// final upload arrays, keeping only one block of decompressed scratch space.
async function decodeCity(stream, count, size, device = null) {
  const block = 32766
  const length = size - 2 * count - 2 * Math.ceil(count / block) // gzip ISIZE
  if (!(length > 0 && length <= 20 * count && length % 20 === 0)) throw Error('Invalid mesh length')
  // A block always ends after a complete triangle. Draw with its base
  // vertex so that even the largest city uses 16-bit element references.
  const bases = new Uint32Array(Math.ceil(count / block))
  let mapping = null
  if (device) {
    try {
      const verts = device.createBuffer({
        size: length,
        usage: GPUBufferUsage.VERTEX,
        mappedAtCreation: true,
      })
      const elements = device.createBuffer({
        size: Math.ceil(count / 2) * 4,
        usage: GPUBufferUsage.INDEX,
        mappedAtCreation: true,
      })
      mapping = { device, verts, elements, v: verts.getMappedRange(), i: elements.getMappedRange() }
    } catch (e) {
      console.warn('Using a staged upload', e.message)
    }
  }
  const city = new Uint8Array(mapping?.v ?? new ArrayBuffer(length)),
    words = new Uint32Array(city.buffer)
  const indices = new Uint16Array(mapping?.i ?? new ArrayBuffer(count * 2), 0, count)
  const buf = new Uint8Array(2 + 22 * block)
  const reader = stream.pipeThrough(new DecompressionStream('gzip')).getReader()
  let first = 0,
    base = 0,
    filled = 0,
    need = 2
  for (;;) {
    const { done, value } = await reader.read()
    if (done) break
    let offset = 0
    while (offset < value.length) {
      const take = Math.min(need - filled, value.length - offset)
      buf.set(value.subarray(offset, offset + take), filled)
      offset += take
      filled += take
      if (filled < need) break
      const n = Math.min(block, count - first),
        u = buf[0] | (buf[1] << 8)
      if (need === 2) {
        if (!u || u > n || 20 * (base + u) > length) throw Error('Invalid mesh block')
        need = 2 + 2 * n + 20 * u
        continue
      }
      bases[first / block] = base
      let idx = 0
      for (let i = 0; i < n; i++) {
        idx = (idx + buf[2 + i] + (buf[2 + n + i] << 8)) & 65535
        if (idx >= u) throw Error('Invalid mesh index')
        indices[first + i] = idx
      }
      // Assemble one aligned word at a time. Position words are XOR deltas.
      for (let k = 0; k < 5; k++) {
        let src = 2 + 2 * n + 4 * k * u,
          dst = 5 * base + k,
          prev = 0
        const mask = k < 3 ? -1 : 0
        for (let i = 0; i < u; i++, src++, dst += 5) {
          const word = buf[src] | (buf[src + u] << 8) | (buf[src + 2 * u] << 16) | (buf[src + 3 * u] << 24)
          words[dst] = prev = (prev & mask) ^ word
        }
      }
      first += n
      base += u
      filled = 0
      need = 2
      if (typeof progress === 'function' && ((first / block) & 15) === 0) progress(20 + (54 * first) / count)
    }
  }
  if (first !== count || base * 20 !== length || filled) throw Error('Incomplete mesh')
  return { city, indices, geometry: { bases, block }, mapping }
}
const bar = document.querySelector('progress')
function progress(n) {
  bar.value = n
}
function loadingError(
  e,
  message = 'This view needs hardware graphics. Try opening the file in a current version of Chrome or Safari.'
) {
  if (bar.hidden) return
  renderer = null
  console.error(e)
  $('load').style.opacity = 1
  $('load').style.display = 'grid'
  $('load').style.pointerEvents = ''
  $('loadText').textContent = message
  $('loadText').style.letterSpacing = 'normal'
  bar.hidden = true
}
window.addEventListener('duna-lost', (e) => {
  // Until the cover closes, inline.js reports failure by observing the progress bar.
  if ($('load').style.display !== 'none') e.stopImmediatePropagation()
  loadingError(e, 'Lost graphics device. Reload to continue.')
})
city.addEventListener('webglcontextlost', () => window.dispatchEvent(new Event('duna-lost')))
async function loadAssets() {
  progress(19)
  const image = async (tag) => createImageBitmap(new Blob([await assetBytes(tag)], { type: 'image/jpeg' }))
  const gpu = openGPU().catch(() => null)
  const cityData = cityStream()
  const mesh = Promise.all([decode('meta'), cityData, gpu]).then(([data, file, device]) => {
    meta = JSON.parse(new TextDecoder().decode(data))
    return decodeCity(file, meta.count, assetsURL.cityStreamSize, device)
  })
  const [device, day, dusk, leaves, roads, art, meshData] = await Promise.all([
    gpu,
    image('day'),
    image('dusk'),
    decode('leaves', 8388608),
    decode('roads', 2048 * 2304 * 2),
    decode('plates', plateCount * 512 * 512 * 3),
    mesh,
  ])
  return { device, day, dusk, leaves, roads, art, meta, ...meshData }
}
async function boot(assets) {
  progress(75)
  configure()
  // Capture positions before the GPU unmaps this mesh, only for the paired viewer.
  const paired =
    query.get('paired') === '1' && window.frameElement?.hasAttribute('data-paired')
      ? (await import('../../wire/draw.js')).prepare(assets, true)
      : null
  try {
    if (!assets.device) throw Error('Use alternate driver')
    renderer = await makeGPU(city, assets)
  } catch (e) {
    console.warn('Selecting WebGL 2', e.message)
    renderer = await makeGL(city, assets)
    assets.device?.destroy()
  }
  assets.art = null
  assets.day.close()
  assets.dusk.close()
  assets.city = assets.indices = assets.roads = assets.leaves = assets.mapping = null
  if (paired) {
    paired(renderer)
    return
  }
  $('metering').hidden = renderer.name !== 'WebGPU'
  $('engine').textContent = renderer.name
  root.dataset.driver = renderer.name
  progress(100)
  tick(performance.now())
  requestAnimationFrame(() => {
    if (bar.hidden) return
    $('load').style.opacity = 0
    $('load').style.pointerEvents = 'none'
    setTimeout(() => {
      if (!bar.hidden) $('load').style.display = 'none'
    }, 550)
  })
}
loadAssets()
  .then(boot, (e) => loadingError(e, 'Couldn’t load the city data. Check the connection and reload.'))
  .catch(loadingError)
