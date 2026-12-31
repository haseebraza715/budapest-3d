// Detailed bodies for everyone within 25 m of the camera; the light figures
// stay further away. The posture here follows Budapest/src/People.h, so a
// wearer keeps the same clothes, stance and stride when the swap happens.
const FOLK_REACH = 25,
  FOLK_MAX = 96,
  FOLK_FLOATS = 180 // 45 vec4 per person
const folkLooks = new Map()
function folkShade(c, t) {
  return [16, 8, 0].reduce((a, s) => a | (Math.min(255, Math.floor(((c >> s) & 255) * t)) << s), 0)
}
function folkBlend(c, d, t) {
  return [16, 8, 0].reduce((a, s) => a | (Math.round(mix((c >> s) & 255, (d >> s) & 255, t)) << s), 0)
}
// pose: walk, rest, seat or dance.
function folkLook(id, pose) {
  const tag = pose + id
  let l = folkLooks.get(tag)
  if (l) return l
  const key = (Math.imul(id, 2654435761) + 34587) >>> 0
  const walk = pose === 'walk',
    rest = pose === 'rest',
    seat = pose === 'seat',
    street = walk || rest
  const skin = [0xc78963, 0x8b523d, 0xe6b192, 0xae7153, 0x724432, 0xe0a47e, 0xd19a76][(key >>> 14) % 7]
  const locks = [0x312224, 0x78422b, 0x261e20, 0x50332b, 0xb48958, 0x221e1e, 0x87472a, 0x43342d][
    (key >>> 9) % 8
  ]
  let shirt = [
    0x752c3c, 0x242529, 0x343c4d, 0xe8ded2, 0x583c4c, 0xb17744, 0x677689, 0x28413b, 0x302d33, 0xb8afa2,
  ][(key >>> 16) % 10]
  let jeans = [0x2a3041, 0x404458, 0x28242e, 0x49617b, 0x63524c][(key >>> 6) % 5]
  const fitted = (key >>> 25) & 1,
    sleeveless = fitted && !street && id % 3,
    jacket = street || (!sleeveless && (key >>> 20) % 3 === 0)
  const dress = sleeveless && !seat && (key >>> 12) % 3 === 1
  const suit = street && !fitted && (key >>> 3) % 3 === 0,
    coat = street && !suit && (key >>> 6) % 4 === 1,
    hat = street && (key >>> 13) % 6 === 0
  if (suit) {
    shirt = key & 4 ? 0x20242e : 0x3a3d42
    jeans = shirt
  }
  if (coat) shirt = [0x8a6a48, 0x2b2e38, 0x5c2630, 0x6b6a5e][(key >>> 10) % 4]
  const lining = suit ? 0xf1eee6 : key & 2 ? 0xd1c9b9 : 0x27272c,
    felt = [0x2a2723, 0x6a5440, 0x3b424c, 0xc9b58d][(key >>> 18) % 4]
  const beard = !fitted && (key >>> 7) % 3 === 0,
    cut = (key >>> 11) % 5
  const mesh = fitted
    ? dress
      ? 7
      : coat
        ? 6
        : jacket
          ? 5
          : sleeveless
            ? 8
            : 9
    : suit
      ? 3
      : coat
        ? 2
        : jacket
          ? id & 1
          : 4
  // Order of Mat in Folk.h.
  const paint = [
    skin,
    locks,
    shirt,
    dress ? folkShade(skin, 0.73) : jeans,
    id % 4 ? 0x352e31 : 0xc4b59e,
    id % 3 ? 0xd8cfbc : 0x28242a,
    lining,
    folkShade(shirt, 0.65),
    folkBlend(skin, 0xa9444e, 0.46),
    0xe6dfd6,
    0x3b2317,
    folkShade(locks, 0.8),
    beard ? folkShade(locks, 1.34) : skin,
    0xe1b96d,
    key & 8 ? 0x7a1f2b : 0x1f3556,
    felt,
    folkShade(felt, 0.6),
    0x4a3b30,
    0x30262a,
    0x5c4936,
  ]
  let parts = 1
  if (hat) parts |= 1 << 1
  if (street && key % 3 === 1) parts |= 1 << 2
  if (suit) parts |= 1 << 3
  if (id % 3 === 1) parts |= 1 << 4
  if (cut === 1) parts |= 1 << 5
  if (cut === 4) parts |= 1 << 6
  if (cut === 2) parts |= 1 << 7
  if (fitted) parts |= 1 << 8
  const packed = new Uint32Array(20)
  paint.forEach((c, i) => (packed[i] = (c >> 16) | (c & 0xff00) | ((c & 255) << 16)))
  l = {
    key,
    fitted,
    parts,
    mesh,
    packed,
    scale: seat ? 1 : 0.913 + 0.015 * ((key >>> 17) % 11),
    breadth: (fitted ? 0.885 : 0.993) + 0.029 * ((key >>> 5) % 5),
    seed: (key >>> 20) * 0.014,
    mode: (key >>> 8) % 6,
    pose,
  }
  folkLooks.set(tag, l)
  return l
}
const fAdd = (a, b) => [a[0] + b[0], a[1] + b[1], a[2] + b[2]],
  fSub = (a, b) => [a[0] - b[0], a[1] - b[1], a[2] - b[2]],
  fMul = (a, s) => [a[0] * s, a[1] * s, a[2] * s]
const fUp = [0, 1, 0],
  fDown = [0, -1, 0]
const fYaw = (v, a) => {
  const s = sin(a),
    c = cos(a)
  return [v[0] * c + v[2] * s, v[1], v[2] * c - v[0] * s]
}
// A rotation is three columns: where the rest X, Y and Z axes end up.
const fTurn = (R, v) => [
  R[0][0] * v[0] + R[1][0] * v[1] + R[2][0] * v[2],
  R[0][1] * v[0] + R[1][1] * v[1] + R[2][1] * v[2],
  R[0][2] * v[0] + R[1][2] * v[1] + R[2][2] * v[2],
]
const fThen = (A, B) => B.map((c) => fTurn(A, c))
const fSpin = (a) => [fYaw([1, 0, 0], a), [0, 1, 0], fYaw([0, 0, 1], a)]
// The shortest rotation that takes direction a to direction b.
function fAim(a, b) {
  const v = cross(a, b),
    c = dot(a, b)
  if (c < -0.9995)
    return [
      [1, 0, 0],
      [0, -1, 0],
      [0, 0, -1],
    ]
  const k = 1 / (1 + c)
  return [
    [1, 0, 0],
    [0, 1, 0],
    [0, 0, 1],
  ].map((e) => {
    const w = cross(v, e),
      u = cross(v, w)
    return [e[0] + w[0] + u[0] * k, e[1] + w[1] + u[1] * k, e[2] + w[2] + u[2] * k]
  })
}
// Thirteen bones in model space, each as [rotation, rest pivot, posed pivot].
function folkRig(l, phase) {
  const { key, fitted, seed, mode, scale, breadth } = l
  const walk = l.pose === 'walk',
    seat = l.pose === 'seat',
    dance = l.pose === 'dance'
  const a = dance ? phase * 5.88 + 1.41 * sin(seed) + 0.21 * sin(0.94 * phase + seed) : walk ? phase : 0
  const beat = sin(a),
    rock = walk ? sin(seed) : sin(0.5 * a + seed),
    stride = cos(a),
    slow = walk ? sin(seed) : sin(0.247 * a + seed)
  const sway = dance
    ? (0.057 + 0.012 * (mode % 4)) * rock + 0.017 * slow
    : walk
      ? 0.023 * beat
      : 0.054 * sin(seed)
  const twist = dance ? 0.28 * cos(0.5 * a + seed) + 0.23 * slow : walk ? 0.135 * stride : 0.23 * sin(seed)
  const H = [
    sway,
    seat
      ? 0.576
      : dance
        ? 0.873 + (0.019 + 0.009 * (mode % 3)) * beat
        : walk
          ? 0.907 - 0.036 * stride * stride
          : 0.918,
    dance ? 0.032 * stride : 0,
  ]
  const S = fAdd(H, [
    dance ? -0.081 * rock + 0.046 * slow : walk ? -0.009 * beat : seat ? 0 : -0.026 * sin(seed),
    0.493 + 0.006 * ((key >>> 11) % 6),
    seat ? 0.09 : dance ? 0.054 + 0.042 * stride : walk ? 0.055 : 0.074,
  ])
  const tilt = dance ? 0.144 * sin(a * 0.5 + seed + 0.4) : walk ? -0.039 * beat : 0.092 * sin(seed)
  const x = fYaw([1, 0, 0], twist),
    tx = fAdd(fMul(x, cos(tilt)), fMul(fUp, sin(tilt)))
  const bw = clamp(breadth / (fitted ? 0.943 : 1.051), 0.93, 1.07)
  const bones = new Array(13)
  const pt = -0.3 * twist
  bones[0] = [[fMul(fYaw([1, 0, 0], pt), bw), fUp, fYaw([0, 0, 1], pt)], [0, 0.918, 0], H]
  const spine = fSub(S, H),
    U = unit(spine),
    X = unit(fSub(tx, fMul(U, dot(tx, U)))),
    Z = cross(X, U)
  bones[1] = [[fMul(X, bw), fMul(U, Math.hypot(...spine) / 0.492), Z], [0, 1.41, 0], S]
  // Head.
  const nod = dance ? 0.141 * stride - 0.074 + 0.106 * slow : seat ? 0.112 : 0.046 + 0.043 * sin(seed)
  const headYaw = twist * 0.72 + 0.43 * sin(seed + (dance ? a * 0.31 : 0)) + 0.081 * slow
  const h = fAdd(fAdd(S, fMul(fUp, 0.187 + (dance ? 0.009 * beat : 0))), fMul(fYaw([0, 0, 1], twist), 0.032))
  let hx = fYaw([1, 0, 0], headYaw),
    hz = fYaw([0, 0, 1], headYaw),
    hy = fAdd(fMul(fUp, cos(nod)), fMul(hz, sin(nod)))
  hz = cross(hx, hy)
  const roll = 0.53 * tilt + 0.036 * slow
  hx = fAdd(fMul(hx, cos(roll)), fMul(hy, sin(roll)))
  hy = cross(hz, hx)
  bones[2] = [[fMul(hx, fitted ? 0.95 : 1), fMul(hy, 0.96 + 0.01 * (key % 5)), hz], [0, 1.597, 0.035], h]
  const w = fitted ? 0.164 : 0.19
  for (const s of [-1, 1]) {
    const side = s < 0 ? 0 : 1
    // Arms.
    const wave = sin(a * 0.5 + s + seed),
      lead = s * (key & 1 ? 1 : -1) > 0
    const raised = dance && (mode === 2 || (mode === 4 && lead))
    const root = fAdd(fAdd(S, fMul(tx, s * w * bw)), [
      0,
      -0.045 + (raised ? 0.034 : dance ? s * 0.023 * rock : walk ? -0.012 * s * beat : 0),
      0,
    ])
    const arm = raised
      ? [s * (0.48 + 0.25 * wave), 0.63 + 0.42 * beat + 0.17 * s * rock, 0.24 + 0.24 * slow]
      : dance
        ? [s * (0.31 + 0.18 * wave + (mode === 3 ? 0.47 : 0)), -0.81, 0.12 + 0.31 * stride]
        : [s * 0.175, -1, walk ? -0.38 * s * stride - 0.14 : seat ? 0.23 : -0.11]
    const fore = raised
      ? [s * 0.49 * wave, 1, 0.19 + 0.36 * stride + 0.12 * s * rock]
      : dance
        ? mode === 0
          ? [-0.16 * s, -0.84, 0.45 + 0.29 * wave]
          : [-0.42 * s, 0.24 + 0.63 * wave + (mode === 1 && lead ? 0.61 : 0), 0.67 + 0.27 * slow]
        : seat
          ? [-0.29 * s, -0.49, 1]
          : walk
            ? [0.012 * s, -1, 0.27 - 0.47 * s * stride]
            : [-0.19 * s, -0.82, lead ? 1.43 : 0.42]
    const upperDir = fYaw(unit(arm), twist),
      foreDir = fYaw(unit(fore), twist)
    const R1 = fThen(fAim(fDown, upperDir), fSpin(twist)),
      R2 = fThen(fAim(upperDir, foreDir), R1)
    bones[3 + side * 2] = [R1, [s * w, 1.36, 0], root]
    bones[4 + side * 2] = [R2, [s * w, 1.065, 0], fAdd(root, fMul(upperDir, 0.295))]
    // Legs: the same footfall and knee solution as the light figure.
    let u = a / (2 * pi) + (s < 0 ? 0.5 : 0)
    u -= Math.floor(u)
    const swing = Math.max(0, (u - 0.56) / 0.44),
      reach = 0.347 / scale
    let advance = walk
      ? reach * (u < 0.56 ? 1 - (2 * u) / 0.56 : -cos(pi * swing))
      : seat
        ? 0.391
        : s * (dance ? 0.079 : 0.119 * sin(seed * 2))
    const step = Math.max(0, -s * rock)
    let lift = walk ? 0.119 * sin(pi * swing) * (1.19 - 0.55 * swing) : dance ? 0.067 * step : 0
    if (dance) advance += s * (0.046 * slow + 0.083 * step * beat)
    const pitch = walk ? -0.46 * sin(2 * pi * swing) * sin(pi * swing) : dance ? -0.25 * step : 0
    lift = Math.max(lift, -0.205 * pitch, 0.081 * pitch)
    const ankle = [
      s * (walk ? 0.072 : dance ? 0.137 + 0.052 * step : 0.097 + 0.019 * slow),
      0.089 + lift,
      advance,
    ]
    const joint = fAdd(H, fMul(fYaw([1, 0, 0], -twist * 0.69), s * 0.093))
    const span = fSub(ankle, joint),
      axis = unit(span)
    const bend = unit(
      fAdd(fSub([0, 0, 1], fMul(axis, axis[2])), fMul([1, 0, 0], s * (dance ? 0.23 + 0.12 * rock : 0.086)))
    )
    const knee = fAdd(
      fMul(fAdd(joint, ankle), 0.5),
      fMul(bend, Math.sqrt(Math.max(0, 0.427 * 0.427 - dot(span, span) * 0.25)))
    )
    const turned = fSpin(-twist * 0.45)
    const limb = (from, to) => {
      const d = fSub(to, from),
        R = fThen(fAim(fDown, unit(d)), turned)
      R[1] = fMul(R[1], Math.hypot(...d) / 0.427)
      return R
    }
    bones[7 + side * 3] = [limb(joint, knee), [s * 0.092, 0.918, 0], joint]
    bones[8 + side * 3] = [limb(knee, ankle), [s * 0.092, 0.491, 0], knee]
    const toe = fAdd(fMul(fYaw([0, 0, 1], s * 0.113), cos(pitch)), fMul(fUp, sin(pitch))),
      across = fYaw([1, 0, 0], s * 0.113)
    bones[9 + side * 3] = [[across, cross(toe, across), toe], [s * 0.092, 0.064, 0], ankle]
  }
  return bones
}
// Fill one instance: bone rows in world space, palette and visible parts.
function folkWrite(floats, words, slot, item) {
  const l = item.look,
    base = slot * FOLK_FLOATS,
    k = l.scale
  const c = cos(item.yaw),
    s = sin(item.yaw),
    pos = item.pos
  const bones = folkRig(l, item.phase)
  for (let b = 0; b < 13; b++) {
    const [R, rest, posed] = bones[b]
    const t = fSub(posed, fTurn(R, rest))
    const cols = R.map((v) => [(v[0] * c + v[2] * s) * k, v[1] * k, (v[2] * c - v[0] * s) * k])
    const move = [(t[0] * c + t[2] * s) * k + pos[0], t[1] * k + pos[1], (t[2] * c - t[0] * s) * k + pos[2]]
    for (let row = 0; row < 3; row++)
      floats.set([cols[0][row], cols[1][row], cols[2][row], move[row]], base + b * 12 + row * 4)
  }
  words.set(l.packed, base + 156)
  floats.set([l.parts, 0, 0, 0], base + 176)
}
let folkData = null
// Choose who gets a detailed body this frame, take the walkers and dancers
// among them out of the light list, and mark baked figures to be hidden.
function folkSplit(f) {
  const F = meta.folk
  if (!F) return f
  const eye = f.eye,
    reach = FOLK_REACH * FOLK_REACH
  const away = (p) => (p[0] - eye[0]) ** 2 + (p[1] + 1 - eye[1]) ** 2 + (p[2] - eye[2]) ** 2
  const seen = []
  for (const a of f.actors) {
    const m = /^(walk|dance)(\d+)$/.exec(a.key)
    if (!m) continue
    const d = away(a.pos)
    if (d >= reach) continue
    const n = +m[2],
      walking = m[1] === 'walk',
      per = walking ? 8 : 16,
      wardrobe = Math.floor(n / per)
    const look = folkLook((walking ? F.walkIds : F.danceIds)[wardrobe], m[1])
    const beat = a.beat ?? n % per
    seen.push({
      d,
      actor: a,
      look,
      pos: a.pos,
      yaw: a.yaw,
      // Dancers keep an unwrapped beat: the slow sway has no jump at a loop's end.
      phase: walking ? (beat / 8) * 2 * pi : (4 * pi * beat) / (5.88 * 16),
    })
  }
  for (const [x, y, z, yaw, id, mode, tag] of F.people) {
    const pos = [x, y, z],
      d = away(pos)
    if (d < reach) seen.push({ d, tag, look: folkLook(id, mode === 3 ? 'seat' : 'rest'), pos, yaw, phase: 0 })
  }
  seen.sort((a, b) => a.d - b.d)
  const near = seen.slice(0, FOLK_MAX).sort((a, b) => a.look.mesh - b.look.mesh)
  const hide = new Uint32Array(4),
    taken = new Set(),
    batches = []
  folkData ??= new Float32Array(FOLK_MAX * FOLK_FLOATS)
  const words = new Uint32Array(folkData.buffer)
  near.forEach((item, slot) => {
    if (item.actor) {
      taken.add(item.actor)
    } else hide[item.tag >>> 5] |= 1 << (item.tag & 31)
    folkWrite(folkData, words, slot, item)
    const last = batches[batches.length - 1]
    if (last && last[0] === item.look.mesh) last[2]++
    else batches.push([item.look.mesh, slot, 1])
  })
  if (taken.size) f.actors = f.actors.filter((a) => !taken.has(a))
  f.folk = { data: folkData, count: near.length, batches, hide }
  return f
}
function folkBuffers(assets) {
  const F = assets.meta.folk,
    bytes = assets.folk,
    split = F.vertices * 20
  return { verts: bytes.subarray(0, split), index: bytes.subarray(split, split + F.indices * 2), F }
}
// WebGPU: one storage buffer of poses, one instanced draw per body.
async function folkGPU(D, assets, layouts, module, format) {
  const { verts, index, F } = folkBuffers(assets),
    U = GPUBufferUsage
  const buffer = (data, usage) => {
    const b = D.createBuffer({ size: (data.byteLength + 3) & ~3, usage: usage | U.COPY_DST })
    const whole = data.byteLength & 3 ? new Uint8Array((data.byteLength + 3) & ~3) : data
    if (whole !== data) whole.set(data)
    D.queue.writeBuffer(b, 0, whole)
    return b
  }
  const vb = buffer(verts, U.VERTEX),
    ib = buffer(index, U.INDEX)
  const poses = D.createBuffer({ size: FOLK_MAX * FOLK_FLOATS * 4, usage: U.STORAGE | U.COPY_DST })
  const own = D.createBindGroupLayout({
    entries: [{ binding: 0, visibility: GPUShaderStage.VERTEX, buffer: { type: 'read-only-storage' } }],
  })
  const none = D.createBindGroupLayout({ entries: [] })
  const group = D.createBindGroup({ layout: own, entries: [{ binding: 0, resource: { buffer: poses } }] })
  const empty = D.createBindGroup({ layout: none, entries: [] })
  const data = [
    {
      arrayStride: 20,
      attributes: [
        { shaderLocation: 0, offset: 0, format: 'float32x3' },
        { shaderLocation: 1, offset: 12, format: 'snorm8x4' },
        { shaderLocation: 2, offset: 16, format: 'uint8x4' },
      ],
    },
  ]
  const cache = new Map()
  function pipe(kind, samples, colour) {
    const tag = kind + ' ' + samples + ' ' + colour
    if (!cache.has(tag))
      cache.set(
        tag,
        D.createRenderPipeline({
          layout: D.createPipelineLayout({
            bindGroupLayouts: [layouts[0], kind === 0 ? none : layouts[1], own],
          }),
          vertex: { module, entryPoint: ['folkSunVS', 'folkReflectVS', 'folkWorldVS'][kind], buffers: data },
          fragment: {
            module,
            entryPoint: kind === 0 ? 'shadowFS' : 'surfaceFS',
            targets: kind === 0 ? [] : [{ format: colour }],
          },
          primitive: { topology: 'triangle-list', cullMode: 'none' },
          depthStencil: {
            format: kind === 0 ? 'depth32float' : 'depth24plus',
            depthWriteEnabled: true,
            depthCompare: kind === 0 ? 'less' : 'greater-equal',
            depthBias: kind === 0 ? 1 : 0,
            depthBiasSlopeScale: kind === 0 ? 1.65 : 0,
          },
          multisample: { count: samples },
        })
      )
    return cache.get(tag)
  }
  // Build every variant up front so the first close walker does not stall.
  pipe(0, 1, '')
  for (const c of ['rgba8unorm', 'rgba16float']) pipe(1, 1, c)
  for (const n of [1, 4]) for (const c of [format, 'rgba16float']) pipe(2, n, c)
  return {
    upload(frame) {
      const q = frame.folk
      if (q?.count) D.queue.writeBuffer(poses, 0, q.data, 0, q.count * FOLK_FLOATS)
    },
    draw(r, frame, env, sun, kind, samples, colour) {
      const q = frame.folk
      if (!q?.count) return
      r.setPipeline(pipe(kind, kind === 2 ? samples : 1, kind === 0 ? '' : colour))
      r.setBindGroup(0, env)
      r.setBindGroup(1, kind === 0 ? empty : sun)
      r.setBindGroup(2, group)
      r.setVertexBuffer(0, vb)
      r.setIndexBuffer(ib, 'uint16')
      for (const [mesh, first, count] of q.batches) {
        const [start, size, base] = F.meshes[mesh]
        r.drawIndexed(size, count, start, base, first)
      }
    },
  }
}
// WebGL 2: the same poses as uniforms, one draw per person.
function folkGL(gl, assets, program, fragment) {
  const { verts, index, F } = folkBuffers(assets)
  const { id, loc } = program(
    `
uniform vec4 pose[45];
layout(location=0) in vec3 pos;
layout(location=1) in vec4 normalGain;
layout(location=2) in uvec4 tag;
out vec3 world,n,color;
out vec2 card;
flat out float g,mark;
vec3 place(int b,vec4 v){return vec3(dot(pose[b*3],v),dot(pose[b*3+1],v),dot(pose[b*3+2],v));}
void main(){
 int a=int(tag.y&15u),b=int(tag.y>>4);float w=float(tag.z)/255.;
 world=mix(place(a,vec4(pos,1.)),place(b,vec4(pos,1.)),w);
 n=normalize(mix(place(a,vec4(normalGain.xyz,0.)),place(b,vec4(normalGain.xyz,0.)),w));
 int slot=39+int(tag.x/4u);
 uint paint=floatBitsToUint(pose[slot][int(tag.x%4u)]);
 vec3 c=vec3(float(paint&255u),float((paint>>8)&255u),float((paint>>16)&255u))/255.;
 c=min(c*normalGain.w*1.27*(.93+.07*n.y),vec3(1.));
 color=c*c;g=0.;mark=0.;card=vec2(0.);
 vec3 q=world*vec3(1.,mirror,1.)-eye;
 float z=dot(q,forward);
 gl_Position=vec4(dot(q,right)/lens.x,dot(q,up)/lens.y,z-.5,z);
 if(tag.w>0u&&(uint(pose[44].x)&(1u<<tag.w))==0u)gl_Position=vec4(2.,2.,2.,1.);
}`,
    fragment
  )
  const home = gl.getParameter(gl.VERTEX_ARRAY_BINDING),
    vao = gl.createVertexArray()
  gl.bindVertexArray(vao)
  const points = gl.createBuffer()
  gl.bindBuffer(gl.ARRAY_BUFFER, points)
  gl.bufferData(gl.ARRAY_BUFFER, verts, gl.STATIC_DRAW)
  for (const i of [0, 1, 2]) gl.enableVertexAttribArray(i)
  // Core WebGL 2 has no base vertex, so each body moves the attribute origin.
  // That keeps the indices at two bytes each.
  const aim = (base) => {
    gl.vertexAttribPointer(0, 3, gl.FLOAT, false, 20, base * 20)
    gl.vertexAttribPointer(1, 4, gl.BYTE, true, 20, base * 20 + 12)
    gl.vertexAttribIPointer(2, 4, gl.UNSIGNED_BYTE, 20, base * 20 + 16)
  }
  aim(0)
  gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, gl.createBuffer())
  gl.bufferData(gl.ELEMENT_ARRAY_BUFFER, index, gl.STATIC_DRAW)
  gl.bindVertexArray(home)
  return {
    id,
    loc,
    draw(frame) {
      const q = frame.folk
      gl.bindVertexArray(vao)
      const before = gl.getParameter(gl.ARRAY_BUFFER_BINDING)
      gl.bindBuffer(gl.ARRAY_BUFFER, points)
      for (const [mesh, first, count] of q.batches) {
        const [start, size, base] = F.meshes[mesh]
        aim(base)
        for (let k = first; k < first + count; k++) {
          gl.uniform4fv(loc.pose, q.data.subarray(k * FOLK_FLOATS, (k + 1) * FOLK_FLOATS))
          gl.drawElements(gl.TRIANGLES, size, gl.UNSIGNED_SHORT, 2 * start)
        }
      }
      gl.bindBuffer(gl.ARRAY_BUFFER, before)
      gl.bindVertexArray(home)
    },
  }
}
