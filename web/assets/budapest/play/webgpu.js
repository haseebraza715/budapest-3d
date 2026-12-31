// WebGPU device, textures, pipelines and frame submission.
// One colour and one normal image per surface, just like the native renderer.
async function createMaterials(device) {
  // WebGL uses procedural materials and never needs these 24 images.
  const N = 512,
    levels = 8,
    count = 24,
    usage = GPUTextureUsage
  const T = device.createTexture({
    size: [N, N, count],
    format: 'rgba8unorm',
    usage: usage.COPY_DST | usage.TEXTURE_BINDING,
    mipLevelCount: levels,
  })
  const c = document.createElement('canvas')
  c.width = c.height = N
  const ctx = c.getContext('2d', { willReadFrequently: true })
  const images = await Promise.all(
    Array.from({ length: count }, async (_, i) =>
      createImageBitmap(new Blob([await assetBytes('map' + i)], { type: 'image/jpeg' }), {
        colorSpaceConversion: 'none',
      })
    )
  )
  for (let layer = 0; layer < count; layer++) {
    const img = images[layer]
    ctx.drawImage(img, 0, 0, N, N)
    img.close()
    const raw = ctx.getImageData(0, 0, N, N).data
    if (layer % 2 === 0) {
      let sums = [0, 0, 0]
      for (let j = 0; j < raw.length; j += 4) {
        sums[0] += raw[j]
        sums[1] += raw[j + 1]
        sums[2] += raw[j + 2]
      }
      const gain = sums.map((x) => (127.5 * N * N) / Math.max(x, 1))
      for (let j = 0; j < raw.length; j += 4) {
        raw[j] *= gain[0]
        raw[j + 1] *= gain[1]
        raw[j + 2] *= gain[2]
      }
    }
    let size = N,
      src = new Uint8Array(raw.buffer)
    for (let m = 0; m < levels; m++) {
      device.queue.writeTexture(
        { texture: T, mipLevel: m, origin: [0, 0, layer] },
        src,
        { bytesPerRow: 4 * size },
        [size, size, 1]
      )
      const next = new Uint8Array(size * size)
      for (let y = 0, o = 0; y < size; y += 2)
        for (let x = 0; x < size * 4; x += 8) {
          const index = y * size * 4 + x
          for (let j = 0; j < 4; ++j) {
            const a = index + j,
              b = a + size * 4
            next[o++] = (src[a] + src[b] + src[a + 4] + src[b + 4] + 2) >> 2
          }
        }
      size >>= 1
      src = next
    }
  }
  return T.createView({ dimension: '2d-array' })
}

// Duna | native WebGPU. One city mesh drives the direct, mirrored and sun views.
async function openGPU() {
  if (
    !query.has('gpu') &&
    (navigator.vendor?.startsWith('Apple') || CSS.supports('-webkit-touch-callout', 'none'))
  )
    return null
  if (query.has('gl') || !navigator.gpu) return null
  const adapter = await navigator.gpu.requestAdapter({
    powerPreference: handset ? 'low-power' : 'high-performance',
  })
  return adapter?.requestDevice()
}

function streetLampMap(assets) {
  // Lamp light map: 4096 x 4096, 2 m a pixel. Red = brightness on the ground, green = lamp height / 256.
  const lampN = 4096,
    lampBytes = new Uint8Array(lampN * lampN * 2),
    lamps = assets.meta.lamps || []
  for (let i = 0; i < lamps.length; i += 3) {
    const cx = (lamps[i] + 3072) / 2,
      cz = (lamps[i + 2] + 3584) / 2,
      top = Math.max(1, Math.min(255, lamps[i + 1]))
    for (let z = Math.floor(cz) - 9; z <= cz + 9; z++)
      for (let x = Math.floor(cx) - 9; x <= cx + 9; x++) {
        if (x < 0 || z < 0 || x >= lampN || z >= lampN) continue
        const d = 2 * Math.hypot(x + 0.5 - cx, z + 0.5 - cz),
          k = 2 * (z * lampN + x)
        lampBytes[k] = Math.min(255, lampBytes[k] + 230 * Math.exp((-d * d) / 52) * Math.max(0, 1 - d / 18))
        lampBytes[k + 1] = Math.max(lampBytes[k + 1], top)
      }
  }
  return { lampBytes, lampN }
}

async function makeGPU(canvas, assets) {
  const D = assets.device,
    fmt = navigator.gpu.getPreferredCanvasFormat()
  D.pushErrorScope('validation')
  const VB = GPUBufferUsage,
    T = GPUTextureUsage,
    S = GPUShaderStage,
    both = S.VERTEX | S.FRAGMENT
  const { block, bases } = assets.geometry
  const verts =
    assets.mapping?.verts ?? D.createBuffer({ size: assets.city.byteLength, usage: VB.VERTEX | VB.COPY_DST })
  const indices =
    assets.mapping?.elements ??
    D.createBuffer({ size: (assets.indices.byteLength + 3) & ~3, usage: VB.INDEX | VB.COPY_DST })
  if (!assets.mapping) {
    D.queue.writeBuffer(verts, 0, assets.city)
    const data = assets.indices
    const upload = data.length % 2 ? new Uint16Array(data.length + 1) : data
    if (upload !== data) upload.set(data)
    D.queue.writeBuffer(indices, 0, upload)
  }
  const ub = D.createBuffer({ size: 16 * 141, usage: VB.UNIFORM | VB.COPY_DST })
  const vals = new Float32Array(141 * 4),
    hidden = new Uint32Array(vals.buffer, 140 * 16, 4)
  const tex = (
    w,
    h,
    format = 'rgba8unorm',
    usage = T.TEXTURE_BINDING | T.RENDER_ATTACHMENT,
    sampleCount = 1,
    mipLevelCount = 1
  ) => D.createTexture({ size: [w, h], format, usage, sampleCount, mipLevelCount })
  function pixels(src, w, h, bpp, levels = 1) {
    const ft = tex(w, h, bpp === 2 ? 'rg8unorm' : 'rgba8unorm', T.COPY_DST | T.TEXTURE_BINDING, 1, levels)
    for (let j = 0; j < levels; j++) {
      D.queue.writeTexture({ texture: ft, mipLevel: j }, src, { bytesPerRow: w * bpp }, [w, h])
      if (j === levels - 1) break
      const half = new Uint8Array(w * h)
      for (let y = 0, k = 0; y < h; y += 2)
        for (let i = 0; i < w * 4; i += 8) {
          const q = y * w * 4 + i
          for (let a = 0; a < 4; a++)
            half[k++] = (src[q + a] + src[q + a + 4] + src[q + a + w * 4] + src[q + a + w * 4 + 4] + 2) >> 2
        }
      src = half
      w /= 2
      h /= 2
    }
    return ft.createView()
  }
  function skyImg(src) {
    const t = tex(src.width, src.height, 'rgba8unorm', T.COPY_DST | T.RENDER_ATTACHMENT | T.TEXTURE_BINDING)
    D.queue.copyExternalImageToTexture({ source: src }, { texture: t }, [src.width, src.height])
    return t.createView()
  }
  const surfaces = await createMaterials(D)
  const stoneSampler = D.createSampler({
    minFilter: 'linear',
    magFilter: 'linear',
    mipmapFilter: 'linear',
    addressModeU: 'repeat',
    addressModeV: 'repeat',
  })
  const foliage = pixels(assets.leaves, 2048, 1024, 4, 7),
    roads = pixels(assets.roads, 2048, 2304, 2)
  const clear = skyImg(assets.day),
    rose = skyImg(assets.dusk)
  const sampler = D.createSampler({
    minFilter: 'linear',
    magFilter: 'linear',
    mipmapFilter: 'linear',
    addressModeU: 'repeat',
  })
  const shadowSize = handset ? 1536 : 4096
  const sunMap = tex(shadowSize, shadowSize, 'depth32float').createView()
  const sunSampler = D.createSampler({ compare: 'less-equal', minFilter: 'linear', magFilter: 'linear' })
  const { lampN, lampBytes } = streetLampMap(assets)
  const lampTex = D.createTexture({
    size: [lampN, lampN],
    format: 'rg8unorm',
    usage: T.COPY_DST | T.TEXTURE_BINDING,
  })
  // A weak pool of light on the pavement before the open shops.
  const shops = assets.meta.shops || []
  for (let i = 0; i < shops.length; i += 2) {
    const cx = (shops[i] + 3072) / 2,
      cz = (shops[i + 1] + 3584) / 2
    for (let z = Math.floor(cz) - 3; z <= cz + 3; z++)
      for (let x = Math.floor(cx) - 3; x <= cx + 3; x++) {
        if (x < 0 || z < 0 || x >= lampN || z >= lampN) continue
        const d = 2 * Math.hypot(x + 0.5 - cx, z + 0.5 - cz),
          k = 2 * (z * lampN + x),
          add = 34 * Math.exp((-d * d) / 10)
        if (add < 1) continue
        lampBytes[k] = Math.min(255, lampBytes[k] + add)
        lampBytes[k + 1] = Math.max(lampBytes[k + 1], 12)
      }
  }
  D.queue.writeTexture({ texture: lampTex }, lampBytes, { bytesPerRow: lampN * 2 }, [lampN, lampN])
  // Shop signs, letters and street names: one byte a texel, four mip levels.
  const signTex = D.createTexture({
    size: [768, 960],
    format: 'r8unorm',
    mipLevelCount: 4,
    usage: T.COPY_DST | T.TEXTURE_BINDING,
  })
  for (let j = 0, w = 768, h = 960, src = assets.signs; j < 4; j++) {
    D.queue.writeTexture({ texture: signTex, mipLevel: j }, src, { bytesPerRow: w }, [w, h])
    const half = new Uint8Array((w * h) / 4)
    for (let y = 0, k = 0; y < h; y += 2)
      for (let x = 0; x < w; x += 2) {
        const q = y * w + x
        half[k++] = (src[q] + src[q + 1] + src[q + w] + src[q + w + 1] + 2) >> 2
      }
    src = half
    w /= 2
    h /= 2
  }
  const signs = signTex.createView()
  const lampMap = lampTex.createView()
  const binds1 = D.createBindGroupLayout({
    entries: [
      { binding: 0, visibility: both, buffer: { type: 'uniform' } },
      { binding: 1, visibility: S.FRAGMENT, sampler: {} },
      { binding: 6, visibility: S.FRAGMENT, texture: { viewDimension: '2d-array' } },
      { binding: 7, visibility: S.FRAGMENT, sampler: {} },
      ...[2, 3, 4, 5, 8, 9].map((binding) => ({ binding, visibility: S.FRAGMENT, texture: {} })),
    ],
  })
  const binds2 = D.createBindGroupLayout({
    entries: [
      { binding: 0, visibility: S.FRAGMENT, texture: { sampleType: 'depth' } },
      { binding: 1, visibility: S.FRAGMENT, sampler: { type: 'comparison' } },
    ],
  })
  const binds3 = D.createBindGroupLayout({ entries: [{ binding: 0, visibility: S.FRAGMENT, texture: {} }] })
  const bg = (layout, args) =>
    D.createBindGroup({ layout, entries: args.map((resource, binding) => ({ binding, resource })) })
  const env = bg(binds1, [
      { buffer: ub },
      sampler,
      foliage,
      roads,
      clear,
      rose,
      surfaces,
      stoneSampler,
      lampMap,
      signs,
    ]),
    sun = bg(binds2, [sunMap, sunSampler])
  const module = D.createShaderModule({ code: wgsl })
  const errors = (await module.getCompilationInfo()).messages.filter((m) => m.type === 'error')
  if (errors.length) throw Error(errors.map((m) => m.lineNum + ' / ' + m.message).join('\n'))
  const data = [
    {
      arrayStride: 20,
      attributes: [
        { shaderLocation: 0, offset: 0, format: 'float32x3' },
        { shaderLocation: 1, offset: 12, format: 'sint8x4' },
        { shaderLocation: 2, offset: 16, format: 'unorm8x4' },
      ],
    },
  ]
  // Four corners of a leaf card sit side by side in the vertex buffer. Read
  // them as one instance, and let groveVS cut the card into smaller ones.
  const cards = [
    {
      arrayStride: 80,
      stepMode: 'instance',
      attributes: [0, 1, 2, 3].flatMap((k) =>
        data[0].attributes.map((a) => ({
          ...a,
          shaderLocation: a.shaderLocation + 3 * k,
          offset: a.offset + 20 * k,
        }))
      ),
    },
  ]
  const groves = []
  for (const [first, count, x, y, z, r, , leaves] of assets.meta.tiles) {
    if (!leaves) continue
    const parts = []
    for (let at = first; at < first + count; ) {
      const b = Math.floor(at / block),
        n = Math.min(first + count, (b + 1) * block) - at,
        v = assets.indices[at]
      if (at % 6 || n % 6 || assets.indices[at + n - 1] !== v + (n / 6) * 4 - 1)
        throw Error('Leaf cards are not aligned')
      parts.push([20 * (bases[b] + v), n / 6])
      at += n
    }
    groves.push({ first, count, x, y, z, r, parts })
  }
  const pipe = (vs, fs, kind, samples = 1, format = kind === 1 ? 'rgba8unorm' : fmt) =>
    D.createRenderPipeline({
      layout: D.createPipelineLayout({
        bindGroupLayouts: kind === 0 ? [binds1] : kind === 3 ? [binds1, binds2, binds3] : [binds1, binds2],
      }),
      vertex: { module, entryPoint: vs, buffers: kind === 3 ? [] : vs.startsWith('grove') ? cards : data },
      fragment: { module, entryPoint: fs, targets: kind === 0 ? [] : [{ format }] },
      primitive: { topology: 'triangle-list', cullMode: 'none' },
      depthStencil: {
        format: kind === 0 ? 'depth32float' : 'depth24plus',
        depthWriteEnabled: kind !== 3,
        depthCompare: kind === 0 ? 'less' : 'greater-equal',
        depthBias: kind === 0 ? 1 : 0,
        depthBiasSlopeScale: kind === 0 ? 1.65 : 0,
      },
      multisample: { count: samples },
    })
  const shadowP = pipe('sunVS', 'shadowFS', 0),
    groveShadow = pipe('groveSunVS', 'shadowFS', 0),
    mirrorP = pipe('reflectionVS', 'surfaceFS', 1)
  const variants = [1, 4].map((n) => [
    pipe('worldVS', 'surfaceFS', 2, n),
    pipe('fullVS', 'riverFS', 3, n),
    pipe('groveVS', 'surfaceFS', 2, n),
  ])
  // Only low nighttime views of the riverbank allocate the HDR attachment.
  const lensModule = D.createShaderModule({ code: nightLens })
  const lensErrors = (await lensModule.getCompilationInfo()).messages.filter((m) => m.type === 'error')
  if (lensErrors.length) throw Error(lensErrors.map((m) => m.lineNum + ' / ' + m.message).join('\n'))
  const clampLens = D.createSampler({ magFilter: 'linear', minFilter: 'linear' })
  function finishPass(fragment, format) {
    return D.createRenderPipeline({
      layout: 'auto',
      vertex: { module: lensModule, entryPoint: 'plane' },
      fragment: { module: lensModule, entryPoint: fragment, targets: [{ format }] },
    })
  }
  const highlight = finishPass('lamps', 'rgba16float'),
    print = finishPass('expose', fmt)
  const warmP = [1, 4].map((n) => [
    pipe('worldVS', 'surfaceFS', 2, n, 'rgba16float'),
    pipe('fullVS', 'riverFS', 3, n, 'rgba16float'),
    pipe('groveVS', 'surfaceFS', 2, n, 'rgba16float'),
  ])
  const lightMirror = pipe('reflectionVS', 'surfaceFS', 1, 1, 'rgba16float')
  let plate, veil, lightGroup, filmGroup, pest, deckGuests
  function resetFilm(w, h, hdr) {
    plate?.destroy()
    veil?.destroy()
    plate = veil = lightGroup = filmGroup = null
    if (!hdr) return
    plate = tex(w, h, 'rgba16float')
    veil = tex(Math.ceil(w / 4), Math.ceil(h / 4), 'rgba16float')
    lightGroup = D.createBindGroup({
      layout: highlight.getBindGroupLayout(0),
      entries: [
        { binding: 0, resource: plate.createView() },
        { binding: 1, resource: clampLens },
        { binding: 3, resource: { buffer: ub } },
      ],
    })
    filmGroup = bg(print.getBindGroupLayout(0), [
      plate.createView(),
      clampLens,
      veil.createView(),
      { buffer: ub },
    ])
  }
  function develop(cmd, target, pass, group) {
    const r = cmd.beginRenderPass({
      colorAttachments: [{ view: target, loadOp: 'clear', clearValue: clearTo, storeOp: 'store' }],
    })
    r.setPipeline(pass)
    r.setBindGroup(0, group)
    r.draw(3)
    r.end()
  }
  function pestLight(f) {
    const ramp = (a, b, x) => {
      let v = Math.max(0, Math.min(1, (x - a) / (b - a)))
      return v * v * (3 - 2 * v)
    }
    const offset = Math.hypot(f.eye[0] + 55, f.eye[2] + 928)
    return (
      (1 - ramp(-0.34, -0.155, f.sun[1])) *
      (1 - ramp(245, 505, offset)) *
      (1 - ramp(115, 305, f.eye[1])) *
      ramp(0.12, 0.77, f.forward[0]) *
      (1 - ramp(0.2, 0.94, f.fog + f.rain * 0.6))
    )
  }
  const folks = await folkGPU(D, assets, [binds1, binds2], module, fmt)
  let err = await D.popErrorScope()
  if (err) throw Error(err.message)
  const ctx = canvas.getContext('webgpu')
  ctx.configure({ device: D, format: fmt, alphaMode: 'opaque' })
  if (assets.mapping) {
    verts.unmap()
    indices.unmap()
  }
  let lastSwap = '',
    dims = '',
    mColor,
    mDepth,
    anti,
    depth,
    flip,
    lastShadow = -1,
    oldFocus = [0, 0, 0],
    oldLight = [0, 0, 0],
    fail = false
  const clearTo = { r: 0, g: 0, b: 0, a: 0 }
  D.addEventListener('uncapturederror', (e) => {
    if (!fail) {
      fail = true
      console.error(e.error.message)
    }
  })
  D.lost.then(() => {
    if (document.body.isConnected) window.dispatchEvent(new Event('duna-lost'))
  })
  function draw(f) {
    const w = canvas.width,
      h = canvas.height
    const lensPower = pestLight(f)
    const hdr = lensPower > 0.001
    const nearPest = Math.hypot(f.eye[0] - 175, f.eye[2] + 900.5) < 900 && f.eye[1] < 420
    const multi = f.msaa ? 4 : 1,
      size = w + 'x' + h + '-' + multi + '-' + hdr
    const [mesh, river, grove] = (hdr ? warmP : variants)[Number(multi === 4)]
    if (dims !== size) {
      ;[mColor, mDepth, anti, depth].forEach((x) => x?.destroy())
      resetFilm(w, h, hdr)
      const reflection = handset ? 0.5 : hdr ? 0.8 : 0.59,
        mw = Math.ceil(w * reflection),
        mh = Math.ceil(h * reflection)
      mColor = tex(mw, mh, hdr ? 'rgba16float' : 'rgba8unorm')
      mDepth = tex(mw, mh, 'depth24plus', T.RENDER_ATTACHMENT)
      depth = tex(w, h, 'depth24plus', T.RENDER_ATTACHMENT, multi)
      anti = multi === 4 ? tex(w, h, hdr ? 'rgba16float' : fmt, T.RENDER_ATTACHMENT, multi) : null
      flip = bg(binds3, [mColor.createView()])
      dims = size
    }
    const proj = 1 / Math.tan((f.fov * Math.PI) / 360),
      far = f.range
    const dir = f.sun
    const focus = f.eye.map((x, i) => x + f.forward[i] * Math.min(far, far > 1500 ? 1500 : 650))
    const radius = Math.max(68, Math.min(2100, far * 0.76))
    const set = (i, a, b) => {
      vals.set(a, 4 * i)
      if (b !== undefined) vals[4 * i + 3] = b
    }
    set(0, f.eye, f.time)
    set(1, f.right, (proj * h) / w)
    set(2, f.up, proj)
    set(3, f.forward, f.hour)
    set(4, dir, f.flash)
    set(5, [f.rain, f.fog, f.cloud, f.snow])
    set(6, [w, h, f.season, f.gi ? 1 : 0])
    const swapped = String(f.folk?.hide ?? '')
    let update =
      swapped !== lastSwap ||
      f.time - lastShadow > 0.12 ||
      f.time < lastShadow ||
      lastShadow < 0 ||
      Math.hypot(...oldFocus.map((v, i) => v - focus[i])) > 4 ||
      Math.abs(oldLight[1] - dir[1]) > 0.008
    if (update) {
      lastShadow = f.time
      oldFocus = focus
      oldLight = dir
      lastSwap = swapped
      const sa = unit([dir[0], Math.max(0.1, dir[1]), dir[2]]),
        sr = unit([-sa[2], 0, sa[0]]),
        su = cross(sr, sa)
      set(7, focus, radius)
      set(8, sa, 1)
      set(9, sr, 1)
      set(10, su, 1)
    }
    const depthAtParliament =
      (175 - f.eye[0]) * f.forward[0] + (34 - f.eye[1]) * f.forward[1] + (-900.5 - f.eye[2]) * f.forward[2]
    const scale = (proj * Math.max(1, (1.61 * h) / w) * 400) / Math.max(24, depthAtParliament)
    // Keep all visible ornament present through the full take. Fade
    // contact shading according to projected size, never at a cut point.
    const detail = hdr && depthAtParliament > 0 ? Math.min(1, Math.max(0, (scale - 1.17) / 4.45)) : 0
    // Cars go last, nearest first, so the shader finds the headlamps in one range:
    // the first slot times 16, plus how many of them light the road.
    f.actors.sort((a, b) => isCar(a) - isCar(b) || (isCar(a) ? a.near - b.near : 0))
    const firstCar = f.actors.findIndex(isCar),
      beams = firstCar < 0 ? 0 : Math.min(12, f.actors.filter((a) => isCar(a) && a.near < sqr(280)).length)
    vals[43] = beams ? (firstCar + 1) * 16 + beams : 0
    set(12, [f.crossing ? 1 : 0, f.crossing ? f.shotTime : 0, f.crossing && film.lens ? 1 : 0, 0])
    set(11, [
      f.actors.filter((o) => o.key === 'boat' || o.key === 'speedboat').length,
      far,
      hdr ? lensPower : 0,
      detail,
    ])
    for (let i = 0; i < f.actors.length; i++) set(13 + i, f.actors[i].pos, actorYaw(f.actors[i], f.time))
    // Three one-byte actor references fit exactly in one uniform float.
    // The high flag distinguishes the longer Combino footprint.
    let cast = 0,
      shift = 0
    for (let i = 0; i < f.actors.length && shift < 24; i++) {
      const a = f.actors[i]
      if (!a.visible || (a.line == null && !a.key.startsWith('tram47'))) continue
      if (Math.hypot(f.eye[0] - a.pos[0], f.eye[2] - a.pos[2]) > 162) continue
      cast |= ((i + 1) | (a.longCar ? 128 : 0)) << shift
      shift += 8
    }
    vals[51] = cast
    if (f.folk) hidden.set(f.folk.hide)
    else hidden.fill(0)
    folks.upload(f)
    D.queue.writeBuffer(ub, 0, vals)
    // Leaf cells close enough to split.
    const lens = (proj / 3) * (handset ? 0.6 : 1),
      lush = []
    for (const c of groves) {
      const gap = (Math.hypot(c.x - f.eye[0], c.y - f.eye[1], c.z - f.eye[2]) - c.r) / lens
      if (gap < 330) lush.push([c, gap < 78 ? 216 : gap < 120 ? 72 : 24])
    }
    const cmd = D.createCommandEncoder()
    function pass(kind, col, dv, pipe) {
      const ca = col ? [{ view: col, loadOp: 'clear', clearValue: clearTo, storeOp: 'store' }] : []
      if (kind === 2 && anti) {
        ca[0].resolveTarget = col
        ca[0].view = anti.createView()
        ca[0].storeOp = 'discard'
      }
      const r = cmd.beginRenderPass({
        colorAttachments: ca,
        depthStencilAttachment: {
          view: dv,
          depthLoadOp: 'clear',
          depthClearValue: kind === 0 ? 1 : 0,
          depthStoreOp: kind === 0 ? 'store' : 'discard',
        },
      })
      r.setPipeline(pipe)
      r.setVertexBuffer(0, verts)
      r.setIndexBuffer(indices, 'uint16')
      r.setBindGroup(0, env)
      if (kind !== 0) r.setBindGroup(1, sun)
      const batches = kind === 0 ? f.shadowTiles : kind === 1 ? f.mirrorTiles : f.tiles
      const split = []
      if (kind !== 0 || dir[1] > -0.02) {
        function drawRange([first, count], instance) {
          const end = first + count
          for (let b = Math.floor(first / block); first < end; ++b) {
            const stop = Math.min(end, (b + 1) * block)
            r.drawIndexed(stop - first, 1, first, bases[b], instance)
            first = stop
          }
        }
        for (const [first, count] of batches) {
          let from = first
          if (kind !== 1)
            for (const item of lush) {
              const c = item[0]
              if (c.first < from || c.first >= first + count) continue
              if (c.first > from) drawRange([from, c.first - from], 0)
              split.push(item)
              from = c.first + c.count
            }
          if (from < first + count) drawRange([from, first + count - from], 0)
        }
        for (let j = 0; j < f.actors.length; j++) {
          const a = f.actors[j],
            o = assets.meta.objects[a.key]
          if (o && a.visible) {
            // The low seven instance bits index World.actor. Higher bits
            // carry signed curvature and car type without a second upload.
            // The gradient keeps the top seven bits, in steps of 2 mm a metre.
            const curve = railFlags(a.bend, a.longCar, a.slope),
              grade = Math.floor(curve / 262144)
            drawRange(
              o,
              j + 1 + (curve % 262144) * 128 + (grade ? 64 + Math.round((grade - 128) / 2) : 0) * 33554432
            )
          }
        }
      }
      if (kind !== 0 && f.crossing && f.actors[0]?.visible) {
        deckGuests ??= makeDeckGuests(D)
        r.setVertexBuffer(0, deckGuests.vertices)
        r.draw(deckGuests.count, 1, 0, 1)
      }
      if (kind !== 0 && (lensPower > 0.02 || nearPest)) {
        pest ??= makePestDetails(D)
        r.setVertexBuffer(0, pest.vertices)
        r.draw(
          (kind === 2 && (nearPest || detail > 0.12)) || (f.crossing && detail > 0.12)
            ? pest.count
            : pest.wideCount
        )
      }
      if (split.length) {
        r.setPipeline(kind === 0 ? groveShadow : grove)
        for (const [c, n] of split)
          for (const [offset, count] of c.parts) {
            r.setVertexBuffer(0, verts, offset, 80 * count)
            r.draw(n, count)
          }
      }
      folks.draw(r, f, env, sun, kind, multi, hdr ? 'rgba16float' : kind === 1 ? 'rgba8unorm' : fmt)
      if (kind === 2) {
        r.setPipeline(river)
        r.setBindGroup(2, flip)
        r.draw(3)
      }
      r.end()
    }
    if (update) pass(0, null, sunMap, shadowP)
    pass(1, mColor.createView(), mDepth.createView(), hdr ? lightMirror : mirrorP)
    const screen = ctx.getCurrentTexture().createView()
    pass(2, hdr ? plate.createView() : screen, depth.createView(), mesh)
    if (hdr) {
      develop(cmd, veil.createView(), highlight, lightGroup)
      develop(cmd, screen, print, filmGroup)
    }
    D.queue.submit([cmd.finish()])
  }
  return { draw, name: 'WebGPU' }
}
