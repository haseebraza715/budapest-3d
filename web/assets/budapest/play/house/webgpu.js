// WebGPU device, textures, pipelines and frame submission.
// One colour and one normal image per surface, just like the native renderer.
async function createMaterials(device, art) {
  const N = 512,
    levels = 8,
    count = 24 + plateCount,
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
    Array.from({ length: 24 }, async (_, i) =>
      createImageBitmap(new Blob([await assetBytes('map' + i)], { type: 'image/jpeg' }), {
        colorSpaceConversion: 'none',
      })
    )
  )
  for (let layer = 0; layer < count; layer++) {
    let raw
    if (layer >= 24) raw = readPlate(art, layer - 24)
    else {
      const img = images[layer]
      ctx.drawImage(img, 0, 0, N, N)
      img.close()
      raw = ctx.getImageData(0, 0, N, N).data
    }
    if ((layer < 24 && layer % 2 === 0) || [36, 38, 41].includes(layer)) {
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
  if (query.has('gl') || !navigator.gpu) return null
  const adapter = await navigator.gpu.requestAdapter({
    powerPreference: handset ? 'low-power' : 'high-performance',
  })
  return adapter?.requestDevice()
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
  const ub = D.createBuffer({ size: 16 * 76, usage: VB.UNIFORM | VB.COPY_DST })
  const vals = new Float32Array(76 * 4)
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
  // Per-room visibility, two diffuse transfers and a pair of local
  // environment maps. Decode alongside surface preparation.
  const [surfaces, volume, panoramas] = await Promise.all([
    createMaterials(D, assets.art),
    decode('field', 120 * 36 * 448 * 4),
    decode('reflectionData', 384 * 192 * 14 * 4),
  ])
  function fieldTexture(data) {
    const size = [120, 36, 448]
    const t = D.createTexture({
      size,
      format: 'rgba8unorm',
      dimension: '3d',
      usage: T.COPY_DST | T.TEXTURE_BINDING,
    })
    D.queue.writeTexture({ texture: t }, data, { bytesPerRow: 480, rowsPerImage: 36 }, size)
    return t.createView()
  }
  function probeTexture(data) {
    let w = 384,
      h = 192
    const t = D.createTexture({
      size: [w, h, 14],
      format: 'rgba8unorm',
      mipLevelCount: 7,
      usage: T.COPY_DST | T.TEXTURE_BINDING,
    })
    for (let m = 0; m <= 6; m++) {
      D.queue.writeTexture({ texture: t, mipLevel: m }, data, { bytesPerRow: w * 4, rowsPerImage: h }, [
        w,
        h,
        14,
      ])
      if (m === 6) break
      const next = new Uint8Array(data.length / 4)
      for (let y = 0, o = 0; y < h * 14; y += 2)
        for (let x = 0; x < w * 4; x += 8) {
          let j = y * w * 4 + x
          for (let v = 0; v < 4; v++, j++)
            next[o++] = (data[j] + data[j + 4] + data[j + w * 4] + data[j + w * 4 + 4] + 2) >> 2
        }
      data = next
      w >>= 1
      h >>= 1
    }
    return t.createView({ dimension: '2d-array' })
  }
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
  const shadowSize = handset ? 1536 : 2048
  const sunMap = tex(shadowSize, shadowSize, 'depth32float').createView()
  const sunSampler = D.createSampler({ compare: 'less-equal', minFilter: 'linear', magFilter: 'linear' })
  const binds1 = D.createBindGroupLayout({
    entries: [
      { binding: 0, visibility: both, buffer: { type: 'uniform' } },
      { binding: 1, visibility: S.FRAGMENT, sampler: {} },
      { binding: 6, visibility: S.FRAGMENT, texture: { viewDimension: '2d-array' } },
      { binding: 7, visibility: S.FRAGMENT, sampler: {} },
      { binding: 8, visibility: S.FRAGMENT, texture: { viewDimension: '3d' } },
      { binding: 9, visibility: S.FRAGMENT, texture: { viewDimension: '2d-array' } },
      ...[2, 3, 4, 5].map((binding) => ({ binding, visibility: S.FRAGMENT, texture: {} })),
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
      fieldTexture(volume),
      probeTexture(panoramas),
    ]),
    sun = bg(binds2, [sunMap, sunSampler])
  const placeholder = bg(binds3, [clear])
  const module = D.createShaderModule({
    code: handset ? wgsl.replace('if(f.counts.y<0.){return roomShade(in,d,n,dist,frag);}', '') : wgsl,
  })
  const errors = (await module.getCompilationInfo()).messages.filter((m) => m.type === 'error')
  if (errors.length) throw Error(errors.map((m) => m.lineNum + ' / ' + m.message).join('\n'))
  const sensor = D.createShaderModule({ code: exposureWGSL })
  const diagnostics = (await sensor.getCompilationInfo()).messages.filter((m) => m.type === 'error')
  if (diagnostics.length) throw Error(diagnostics.map((m) => m.lineNum + ' sensor / ' + m.message).join('\n'))
  const meter = D.createBuffer({ size: 16, usage: VB.STORAGE })
  const settings = D.createBuffer({ size: 16, usage: VB.UNIFORM | VB.COPY_DST })
  const read = D.createComputePipeline({ layout: 'auto', compute: { module: sensor, entryPoint: 'adapt' } })
  const develop = D.createRenderPipeline({
    layout: 'auto',
    vertex: { module: sensor, entryPoint: 'quad' },
    fragment: { module: sensor, entryPoint: 'develop', targets: [{ format: fmt }] },
  })
  const optics = ['extract', 'soften'].map((entryPoint) =>
    D.createRenderPipeline({
      layout: 'auto',
      vertex: { module: sensor, entryPoint: 'quad' },
      fragment: { module: sensor, entryPoint, targets: [{ format: 'rgba16float' }] },
    })
  )
  const lensSampler = D.createSampler({ minFilter: 'linear', magFilter: 'linear', mipmapFilter: 'linear' })
  // Take sub-pixel samples only while the eye is still. The current frame
  // immediately replaces the history on a change of pose, materials or light.
  const weighting = { operation: 'add', srcFactor: 'constant', dstFactor: 'one-minus-constant' }
  const combine = D.createRenderPipeline({
    layout: 'auto',
    vertex: { module: sensor, entryPoint: 'quad' },
    fragment: {
      module: sensor,
      entryPoint: 'resolveLens',
      targets: [{ format: 'rgba16float', blend: { color: weighting, alpha: weighting } }],
    },
  })
  let capture, readGroup, displayGroup, glow, levels, raw, rawGroup
  let previous = '',
    count = 0,
    maxSamples = 1
  const signature = (f) =>
    [
      f.room,
      ...f.eye,
      ...f.forward,
      ...f.up,
      f.fov,
      f.hour,
      f.gi,
      f.actors.at(0)?.key,
      query.get('floor'),
      mode,
      snapshot,
    ].join(',')
  function halton(i, base) {
    let x = 0,
      step = 1
    while (i > 0) {
      step /= base
      x += step * (i % base)
      i = Math.floor(i / base)
    }
    return x
  }
  const sensorGroup = (pipeline, slot) =>
    D.createBindGroup({
      layout: pipeline.getBindGroupLayout(0),
      entries: [
        { binding: 0, resource: capture.createView() },
        { binding: 1, resource: lensSampler },
        { binding: 2, resource: { buffer: settings } },
        { binding: slot, resource: { buffer: meter } },
        ...(slot === 4 ? [{ binding: 5, resource: glow.createView() }] : []),
      ],
    })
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
  const pipe = (vs, fs, kind, samples = 1) =>
    D.createRenderPipeline({
      layout: D.createPipelineLayout({ bindGroupLayouts: kind === 0 ? [binds1] : [binds1, binds2, binds3] }),
      vertex: { module, entryPoint: vs, buffers: kind === 3 ? [] : data },
      fragment: {
        module,
        entryPoint: fs,
        targets: kind === 0 ? [] : [{ format: kind === 1 ? 'rgba8unorm' : 'rgba16float' }],
      },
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
    mirrorP = pipe('reflectionVS', 'surfaceFS', 1)
  const roomP = handset ? [1, 4].map((n) => pipe('worldVS', 'roomFS', 2, n)) : null
  const variants = [1, 4].map((n) => [pipe('worldVS', 'surfaceFS', 2, n), pipe('fullVS', 'riverFS', 3, n)])
  let err = await D.popErrorScope()
  if (err) throw Error(err.message)
  const ctx = canvas.getContext('webgpu')
  ctx.configure({ device: D, format: fmt, alphaMode: 'opaque' })
  if (assets.mapping) {
    verts.unmap()
    indices.unmap()
  }
  let dims = '',
    mColor,
    mDepth,
    anti,
    depth,
    flip,
    lastRoom = -1,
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
    const lens = f.room > 0 && !query.has('probe') && mode !== 'eco' && (!handset || snapshot)
    const multi = f.msaa ? 4 : 1,
      size = w + 'x' + h + '-' + multi + '-' + lens
    if (dims !== size) {
      ;[mColor, mDepth, anti, depth, capture, glow, raw].forEach((x) => x?.destroy())
      const reflection = handset ? 0.5 : 0.59,
        mw = Math.ceil(w * reflection),
        mh = Math.ceil(h * reflection)
      mColor = tex(mw, mh)
      mDepth = tex(mw, mh, 'depth24plus', T.RENDER_ATTACHMENT)
      depth = tex(w, h, 'depth24plus', T.RENDER_ATTACHMENT, multi)
      capture = tex(w, h, 'rgba16float')
      previous = ''
      count = 0
      raw = lens ? tex(w, h, 'rgba16float') : null
      rawGroup = lens ? bg(combine.getBindGroupLayout(0), [raw.createView()]) : null
      glow = tex(
        Math.max(16, w >> 1),
        Math.max(16, h >> 1),
        'rgba16float',
        T.TEXTURE_BINDING | T.RENDER_ATTACHMENT,
        1,
        5
      )
      let source = capture.createView()
      levels = Array.from({ length: 5 }, (_, i) => {
        const target = glow.createView({ baseMipLevel: i, mipLevelCount: 1 })
        const pipeline = optics[i === 0 ? 0 : 1]
        const group = bg(pipeline.getBindGroupLayout(0), [source, lensSampler])
        source = target
        return { pipeline, target, group }
      })
      readGroup = sensorGroup(read, 3)
      displayGroup = sensorGroup(develop, 4)
      anti = multi === 4 ? tex(w, h, 'rgba16float', T.RENDER_ATTACHMENT, multi) : null
      flip = bg(binds3, [mColor.createView()])
      dims = size
    }
    const proj = 1 / Math.tan((f.fov * Math.PI) / 360)
    const key = lens ? signature(f) : ''
    maxSamples = lens ? (snapshot ? (handset ? 8 : 32) : 12) : 1
    if (!lens || key !== previous) {
      count = 0
      previous = key
    }
    const resample = count < maxSamples
    let ox = 0,
      oy = 0,
      centre = f.eye
    if (resample && count > 0) {
      // Small off-axis aperture. Shift both position and projection so
      // near enamel is sharp and distant highlights fall out of focus.
      const angle = count * 2.39996323
      const display = f.room === 2 && f.fov < 33 && Math.abs(f.eye[2]) > 2.4
      const focus = display
        ? Math.max(1.8, Math.hypot(f.eye[0], f.eye[2]))
        : f.room === 7 && f.fov < 43
          ? 1.18
          : 5.5
      const radius = (display ? 0.0077 : f.fov < 53 ? 0.00275 : 0.0019) * Math.sqrt(halton(count, 5))
      const du = radius * Math.cos(angle),
        dv = radius * Math.sin(angle)
      centre = f.eye.map((x, i) => x + du * f.right[i] + dv * f.up[i])
      ox = (du * proj * h) / w / focus + (1.76 * (halton(count, 2) - 0.5)) / w
      oy = (dv * proj) / focus + (1.76 * (halton(count, 3) - 0.5)) / h
    }
    const dir = f.sun
    const focus =
      f.room === 2 ? [0, 1.34, 0] : f.room ? (f.room === 1 ? [0, 9, 6] : [0, 6, 0]) : f.shadowCentre
    const radius = f.room === 2 ? 0.858 : f.room ? (f.room === 1 ? 34 : 19) : f.shadowRadius
    const ray =
      f.room === 2
        ? unit([0, 1, 0.021])
        : f.room
          ? unit([
              f.room === 7 || f.hour < 13 ? -1 : 1,
              clamp(dir[1], 0.14, 0.78),
              0.34 * Math.sin(f.hour * 0.52) + 0.06,
            ])
          : unit([dir[0], Math.max(0.1, dir[1]), dir[2]])
    const set = (i, a, b) => {
      vals.set(a, 4 * i)
      if (b !== undefined) vals[4 * i + 3] = b
    }
    set(0, centre, f.time)
    set(1, f.right, (proj * h) / w)
    set(2, f.up, proj)
    set(3, f.forward, f.hour)
    set(4, dir, f.flash)
    set(5, [f.rain, f.fog, f.cloud, f.snow])
    set(6, [w, h, f.season, f.gi ? 1 : 0])
    const update =
      f.room !== lastRoom ||
      (!f.room &&
        (f.time - lastShadow > 0.12 ||
          f.time < lastShadow ||
          lastShadow < 0 ||
          Math.hypot(...oldFocus.map((v, i) => v - focus[i])) > 4)) ||
      Math.hypot(...oldLight.map((v, i) => v - ray[i])) > 0.003
    if (update) {
      lastShadow = f.time
      lastRoom = f.room
      oldFocus = focus
      oldLight = ray
      const sa = ray,
        sr = unit([-sa[2], 0, sa[0]]),
        su = cross(sr, sa)
      set(7, focus, radius)
      set(8, sa, 1)
      set(9, sr, 1)
      set(10, su, 1)
    }
    const floorTest = query.get('floor')
    const feet = f.actors.findIndex((o) => o.key.startsWith('walk'))
    const people = f.actors.filter((o) => o.key.startsWith('walk')).length
    set(11, [
      f.actors.filter((o) => o.key === 'boat' || o.key === 'speedboat').length,
      floorTest === 'red' ? 1 : floorTest === 'blue' ? 2 : 0,
      feet + 1,
      people,
    ])
    if (f.room)
      set(11, [
        0,
        -f.room,
        floorTest === 'red' ? 1 : floorTest === 'blue' ? 2 : 0,
        f.mirrorTiles.length ? 1 : 0,
      ])
    set(12, [site === 'square' ? 9.103 : 0, ox, oy, 0])
    for (let i = 0; i < f.actors.length; i++) set(13 + i, f.actors[i].pos, f.actors[i].yaw)
    // Three one-byte actor references fit exactly in one uniform float.
    // The high flag distinguishes the longer Combino footprint.
    let cast = 0,
      shift = 0
    for (let i = 0; i < f.actors.length && shift < 24; i++) {
      const a = f.actors[i]
      if (!a.visible || (a.line == null && !a.key.startsWith('tram47'))) continue
      if (Math.hypot(f.eye[0] - a.pos[0], f.eye[2] - a.pos[2]) > 162) continue
      cast |= ((i + 1) | (a.longCar ? 64 : 0)) << shift
      shift += 8
    }
    vals[51] = cast
    // Public rooms contain a single body mesh. The last four unused
    // transforms double as read-only probe metadata for the entire draw.
    if (f.room) {
      const k = f.room - 1
      for (let j = 0; j < 4; j++)
        set(
          72 + j,
          probeBounds[j][k],
          j === 0 ? [14, 12, 6, 8.9, 7, 2.1, 7.6][k] : j === 1 ? [2.7, 4.7, 2.7, 1.21, 3.3, 1.17, 1.22][k] : 0
        )
    }
    D.queue.writeBuffer(ub, 0, vals)
    D.queue.writeBuffer(
      settings,
      0,
      new Float32Array([
        f.dt,
        $('camera').value === 'body' ? 1 : 0,
        $('lock').checked ? 1 : 0,
        clamp((0.08 - f.sun[1]) / 0.16, 0, 1),
      ])
    )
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
      if (kind !== 0) {
        r.setBindGroup(1, sun)
        r.setBindGroup(2, kind === 1 ? placeholder : flip)
      }
      const batches = kind === 0 ? (f.room ? f.tiles : f.shadowTiles) : kind === 1 ? f.mirrorTiles : f.tiles
      if (kind !== 0 || f.room || dir[1] > -0.02) {
        function drawRange([first, count], instance) {
          const end = first + count
          for (let b = Math.floor(first / block); first < end; ++b) {
            const stop = Math.min(end, (b + 1) * block)
            r.drawIndexed(stop - first, 1, first, bases[b], instance)
            first = stop
          }
        }
        for (const part of batches) drawRange(part, 0)
        for (let j = 0; j < f.actors.length; j++) {
          const a = f.actors[j],
            o = assets.meta.objects[a.key]
          if (o && a.visible) {
            // The low six instance bits index World.actor. Higher bits
            // carry signed curvature and car type without a second upload.
            const curve = railFlags(a.bend, a.longCar, a.slope)
            drawRange(o, j + 1 + curve * 64)
          }
        }
      }
      if (kind === 2 && !f.room) {
        r.setPipeline(variants[Number(multi === 4)][1])
        r.setBindGroup(2, flip)
        r.draw(3)
      }
      r.end()
    }
    if (resample) {
      if (update && (!f.room || [1, 2, 4, 5, 7].includes(f.room))) pass(0, null, sunMap, shadowP)
      // For the ground-level view across the square, cull reflection draws
      // when all four corners of the basin are behind the camera.
      const poolBehind =
        site === 'square' &&
        !canopy &&
        [
          [125, -33],
          [130.2, -33],
          [133.6, 31.4],
          [138.7, 31.4],
        ].every(
          ([x, z]) =>
            dot(
              here(x, 0.04, z).map((v, i) => v - f.eye[i]),
              f.forward
            ) < -0.45
        )
      if ((!f.room || f.mirrorTiles.length) && !poolBehind)
        pass(1, mColor.createView(), mDepth.createView(), mirrorP)
      pass(
        2,
        (raw || capture).createView(),
        depth.createView(),
        f.room && roomP ? roomP[Number(multi === 4)] : variants[Number(multi === 4)][0]
      )
      if (lens) {
        const resolve = cmd.beginRenderPass({
          colorAttachments: [
            {
              view: capture.createView(),
              loadOp: count ? 'load' : 'clear',
              storeOp: 'store',
              clearValue: clearTo,
            },
          ],
        })
        const alpha = 1 / (count + 1)
        resolve.setBlendConstant({ r: alpha, g: alpha, b: alpha, a: alpha })
        resolve.setPipeline(combine)
        resolve.setBindGroup(0, rawGroup)
        resolve.draw(3)
        resolve.end()
      }
      count++
      for (const { target, group, pipeline } of levels) {
        const reduce = cmd.beginRenderPass({
          colorAttachments: [{ view: target, loadOp: 'clear', storeOp: 'store', clearValue: clearTo }],
        })
        reduce.setPipeline(pipeline)
        reduce.setBindGroup(0, group)
        reduce.draw(3)
        reduce.end()
      }
    }
    // Meter and expose the same frame on-device. No readback or CPU wait.
    const adapt = cmd.beginComputePass()
    adapt.setPipeline(read)
    adapt.setBindGroup(0, readGroup)
    adapt.dispatchWorkgroups(1)
    adapt.end()
    const post = cmd.beginRenderPass({
      colorAttachments: [
        {
          view: ctx.getCurrentTexture().createView(),
          loadOp: 'clear',
          clearValue: clearTo,
          storeOp: 'store',
        },
      ],
    })
    post.setPipeline(develop)
    post.setBindGroup(0, displayGroup)
    post.draw(3)
    post.end()
    D.queue.submit([cmd.finish()])
  }
  return {
    draw,
    name: 'WebGPU',
    settled: () => count === maxSamples,
    flushed: () => D.queue.onSubmittedWorkDone(),
  }
}
