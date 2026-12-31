const assetsURL = {
  "cityStreamSize": 219729392,
  "city": [
    "stream/city-eaea404f6504331d.bin",
    "stream/city-a1855450e996d010.bin",
    "stream/city-ea28513929654345.bin",
    "stream/city-5e6e6a4ba6ada2d8.bin",
    "stream/city-2a9a82544efb38c3.bin",
    "stream/city-3319daeb38c99e65.bin",
    "stream/city-4dc1d2bf1fa30578.bin",
    "stream/city-d77355455b4008bb.bin",
    "stream/city-b79b5f57d724c80f.bin",
    "stream/city-a599b94477a40258.bin",
    "stream/city-1571424a646e3059.bin",
    "stream/city-bf8210a0a526767b.bin",
    "stream/city-b1963be1f6706bb5.bin",
    "stream/city-048b8d9581c01110.bin"
  ],
  "compactVertices": 9319285,
  "compact": [
    "stream/compact-96f719ecc64f1f17.bin",
    "stream/compact-e2bfbeb62e1dbab9.bin",
    "stream/compact-c2a3221270c31b72.bin",
    "stream/compact-e296ab5e931447e3.bin"
  ],
  "atlas": "stream/atlas-a5be145148823176.bin",
  "meta": "stream/meta-8bb435aa2da35bed.bin",
  "leaves": "stream/leaves-ff9acb54ce13d910.bin",
  "day": "stream/day-c143aba85d4109c8.bin",
  "roads": "stream/roads-c920705e591a9fec.bin",
  "folk": "stream/folk-006f79b06572021f.bin",
  "river": "stream/river-b02b0c7d8407c74c.mp3",
  "map0": "stream/map0-a310f3ab0279362f.jpg",
  "map1": "stream/map1-4613ae88948af257.jpg",
  "map2": "stream/map2-938d3f87755ab3c4.jpg",
  "map3": "stream/map3-456eb490d0eb4a56.jpg",
  "map4": "stream/map4-5357b7b39d5ec0a0.jpg",
  "map5": "stream/map5-aa64c665ea44b08a.jpg",
  "map6": "stream/map6-1882169d90f4ca1d.jpg",
  "map7": "stream/map7-30650a7f1cd4829f.jpg",
  "map8": "stream/map8-0ccc1a54bd125cc9.jpg",
  "map9": "stream/map9-b5e17b45c6f8f942.jpg",
  "map10": "stream/map10-4a64ded102e099c9.jpg",
  "map11": "stream/map11-ca84b1f7777efaaf.jpg",
  "map12": "stream/map12-475b096786639940.jpg",
  "map13": "stream/map13-818d9958caf59827.jpg",
  "map14": "stream/map14-373aef5c022d4e1d.jpg",
  "map15": "stream/map15-2828d0b0f7b9ef08.jpg",
  "map16": "stream/map16-a270d67ec0a67f65.jpg",
  "map17": "stream/map17-b71934de808cf37a.jpg",
  "map18": "stream/map18-e0bd90bd79a467ff.jpg",
  "map19": "stream/map19-a1975b91d5adf735.jpg",
  "map20": "stream/map20-a96a316ce5fef7fd.jpg",
  "map21": "stream/map21-81f362445a130c29.jpg",
  "map22": "stream/map22-a2ecf3e6a35a7e32.jpg",
  "map23": "stream/map23-b7b78999d6cc56bd.jpg",
  "dusk": "stream/dusk-21ba69a13dfd0954.jpg",
  "signs": "stream/signs-b46e09446f3140eb.bin"
}

const compactCity = assetsURL.compact.length > 0 && new URLSearchParams(location.search).get('mesh') !== 'full'
const modes = {
  clear: [0, 0.045, 0.01],
  mist: [0, 0.91, 0.28],
  drizzle: [0.46, 0.47, 0.68],
  after: [0.015, 0.26, 0.26],
  storm: [1, 0.57, 0.98],
}
const stops = [
  ['First light', 4.85, 'clear'],
  ['Mist', 5.96, 'mist'],
  ['Sunrise', 6.53, 'after'],
  ['Morning', 8.35, 'clear'],
  ['Midday', 12.22, 'clear'],
  ['Golden hour', 17.84, 'clear'],
  ['Sunset', 18.78, 'after'],
  ['Blue hour', 19.69, 'clear'],
  ['Night', 22.7, 'clear'],
]
const city = $('city'),
  skyFX = $('weatherLayer'),
  paint = skyFX.getContext('2d'),
  root = document.body
const phonePreview =
  window.self !== window.top && new URLSearchParams(location.search).get('preview') === 'phone'
root.classList.toggle('phonePreview', phonePreview)
const handset =
  phonePreview ||
  ((matchMedia('(any-pointer:coarse)').matches ||
    navigator.maxTouchPoints > 0 ||
    /iPhone|iPod/.test(navigator.userAgent)) &&
    Math.min(screen.width, screen.height, innerWidth, innerHeight) <= 540)
root.classList.toggle('handset', handset)
const query = new URLSearchParams(location.search),
  audio = makeSound()
let mapCamera = null,
  surveyIndex = -1
let place = clamp(parseInt(query.get('view')) || 0, 0, names.length - 1),
  hour = query.has('hour') ? clamp(+query.get('hour') || 0, 0, 23.99) : 19.78
let yaw = 0,
  elev = 0,
  magnify = 1,
  az = 0,
  tilt = 0,
  zoom = 1,
  wind = [...modes.clear],
  speed = 1,
  time = 0,
  season = 1,
  playing = false,
  muted = true,
  touring = false
let mode = 'balanced',
  renderer,
  meta,
  activeUntil = 0,
  idleID,
  lastChange = 0,
  photo = false,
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
function resolution(force = false) {
  const scale = Math.min(devicePixelRatio || 1, mode === 'ultra' ? 2 : handset ? 1.8 : 1.65)
  const caps = handset
    ? { eco: 1000, cinema: 1480, balanced: 1440, ultra: 1920 }
    : { eco: 1152, cinema: 2048, balanced: 1750, ultra: 2496 }
  const max = force ? (handset ? 2160 : 2560) : caps[mode] * scaleFactor
  const f = Math.min(force ? 3 : scale, max / Math.max(innerWidth, innerHeight))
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
    r = f.rain,
    s = f.snow
  if (r > 0.025) {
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
  if (s > 0.025) {
    for (let i = 0; i < 880 * s; i++) {
      const x = ((w * 7 + ((i * 947.1 + 22 * sin(1.63 * t + i) - t * 12) % (w + 16))) % (w + 16)) - 8,
        y = ((i * 749 + t * (42 + 9 * (i % 9))) % (h + 40)) - 20
      c.fillStyle = 'rgba(254,252,249,' + (0.35 + 0.06 * (i % 9)) + ')'
      c.beginPath()
      c.arc(x, y, 0.55 + 0.3 * (i % 9), 0, 2 * pi)
      c.fill()
    }
  }
}
const clockFormatter = new Intl.DateTimeFormat('en-GB', {
  timeZone: 'Europe/Budapest',
  hourCycle: 'h23',
  hour: '2-digit',
  minute: '2-digit',
  second: '2-digit',
})
function syncClock() {
  const a = clockFormatter.format(new Date()).split(':').map(Number)
  hour = (a[0] + a[1] / 60 + a[2] / 3600) % 24
}
function tick(now) {
  if (!renderer) return
  requestAnimationFrame(tick)
  if (document.hidden || $('result').open || $('atlas').open || $('views').open) return
  // On phones, spend the extra frames on direct manipulation. The clock,
  // moving vehicles and the movie still run at their original wall speed.
  const relaxed = handset && now >= activeUntil
  const target = { balanced: relaxed ? 30 : 60, cinema: 30, ultra: 60, eco: 24 }[mode]
  if (
    film.on &&
    film.paused &&
    film.lastPaused === film.seconds &&
    city.width === film.w &&
    city.height === film.h
  )
    return
  if (film.on) {
    film.lastPaused = film.paused ? film.seconds : -1
    film.w = city.width
    film.h = city.height
  }
  if (now + 0.9 < due && !snapshot && !film.paused) return
  // Carry fractional refresh periods, e.g. alternate two and three display
  // intervals at 24 fps on a 60 Hz panel. Discard any backlog after a pause.
  const period = 1000 / target
  due = (now - due >= period || !due ? now : due) + period
  if (now - lastTick > 475) {
    frames = fpsStart = 0
  }
  const dt = lastTick ? clamp((now - lastTick) / 1000, 0.001, 0.14) : 0.016
  lastTick = now
  if (film.on) runFilm(dt)
  else time += dt
  if ($('local').checked) syncClock()
  else if (playing) hour = (hour + speed * dt * 0.21) % 24
  if (touring && time - poseTime >= 9) {
    poseTime = time
    scene(place + 1, true)
  }
  const which = +$('season').value
  if (which < 0) season = 1.5 - 1.5 * cos((time * pi) / 32)
  else season = mix(season, which, 1 - Math.exp(-dt * 3.6))
  if (snapshot) resolution(true)
  const f = frame(dt)
  renderer.draw(f)
  particles(f)
  if (!film.on && !muted) audio.update(f)
  if (snapshot) {
    capture()
    snapshot = false
    resolution()
  }
  if (!film.on) stampTrack()
  root.classList.toggle('day', f.sun[1] > -0.066 && f.cloud < 0.72)
  if (!fpsStart) fpsStart = now
  ++frames
  if (now - fpsStart >= 1100) {
    const fpsWindow = fpsStart
    viewFPS = Math.round((frames * 1000) / (now - fpsStart))
    frames = 0
    fpsStart = now
    $('engine').textContent =
      renderer.name + '   ·   ' + viewFPS + ' fps   ·   ' + city.width + ' × ' + city.height
    if (mode === 'balanced' && now - lastResize > 3200 && time > 3 && now - fpsWindow < 1450) {
      let v = scaleFactor
      if (viewFPS < (handset ? 24 : 43) && v > 0.72) v -= 0.1
      else if (viewFPS > (handset ? 28 : 53) && v < 0.98) v += 0.065
      if (v !== scaleFactor) {
        scaleFactor = clamp(v, 0.7, 1)
        lastResize = now
        resize()
      }
    }
  }
}

const compactTextures = compactCity
  ? {
      map0: 'stream/compact-map0-c91fea297e34e7a1.jpg',
      map1: 'stream/compact-map1-255b834d73bdb069.jpg',
      map2: 'stream/compact-map2-836342ea76c1e7e4.jpg',
      map3: 'stream/compact-map3-8beeadd619d09314.jpg',
      map4: 'stream/compact-map4-29d35b366bddf27e.jpg',
      map5: 'stream/compact-map5-2b5294391671942c.jpg',
      map6: 'stream/compact-map6-2c2c910b207616e1.jpg',
      map7: 'stream/compact-map7-8ac15c8a687c26c6.jpg',
      map8: 'stream/compact-map8-e089a363d360643a.jpg',
      map9: 'stream/compact-map9-33570411266d5fa7.jpg',
      map10: 'stream/compact-map10-d8bba6e008c79b2d.jpg',
      map11: 'stream/compact-map11-209476c0f7a2ee10.jpg',
      map12: 'stream/compact-map12-d44531652d8c1567.jpg',
      map13: 'stream/compact-map13-ac8cf1f77eebde8f.jpg',
      map14: 'stream/compact-map14-d8483d9453785755.jpg',
      map15: 'stream/compact-map15-c2b89469a14725c8.jpg',
      map16: 'stream/compact-map16-1f51962e04115061.jpg',
      map17: 'stream/compact-map17-a25577b910011b51.jpg',
      map18: 'stream/compact-map18-b74d268681c9845b.jpg',
      map19: 'stream/compact-map19-e8789947d8b1d5dd.jpg',
      map20: 'stream/compact-map20-d4abc5f2d4f7c05c.jpg',
      map21: 'stream/compact-map21-3b72b15bc88da5cc.jpg',
      map22: 'stream/compact-map22-3ccc6668a1c58e03.jpg',
      map23: 'stream/compact-map23-09ea4b295cdd396c.jpg',

      day: 'stream/compact-day-a0908b26e6175adb.bin',
      leaves: 'stream/compact-leaves-50b1315e6f6e3ee1.bin',
      roads: 'stream/compact-roads-cfbfbc82d82a5459.bin',
    }
  : null
function hosted(name) {
  return compactTextures?.[name] ?? assetsURL?.[name]
}
let receivedBytes = 0,
  lastReport = 0
async function fetchScene(path, options) {
  const response = await fetch(path, options)
  if (!response.ok || !response.body || root.dataset.driver || !window.TransformStream) return response
  // Mesh parts can take minutes on a slow connection. Show actual bytes arriving
  // between decode steps without buffering a second copy of the response.
  const body = response.body.pipeThrough(
    new TransformStream({
      transform(chunk, controller) {
        receivedBytes += chunk.byteLength
        const now = performance.now()
        if (now - lastReport > 700 && !document.querySelector('progress').hidden) {
          lastReport = now
          if (parent !== window && query.get('inline') === '1') {
            parent.postMessage({ type: 'duna:bytes', value: receivedBytes }, location.origin)
          } else {
            $('loadText').textContent = 'Loading Budapest… ' + (receivedBytes / 1e6).toFixed(1) + ' MB'
          }
        }
        controller.enqueue(chunk)
      },
    })
  )
  return new Response(body)
}
async function getFile(name) {
  const response = await fetchScene(hosted(name))
  if (!response.ok) throw Error('Missing asset ' + name + ' (' + response.status + ')')
  return response
}
function progress(n) {
  document.querySelector('progress').value = n
  if (parent !== window && query.get('inline') === '1') {
    parent.postMessage(
      { type: 'duna:progress', value: Math.round(n) },
      location.protocol === 'file:' ? '*' : location.origin
    )
  }
}
function loadingError(e, message) {
  console.error(e)
  $('load').style.opacity = 1
  $('load').style.display = 'grid'
  $('load').style.pointerEvents = 'auto'
  $('loadText').textContent = message
  $('loadText').style.letterSpacing = 'normal'
  document.querySelector('progress').hidden = true
}
window.addEventListener('duna-lost', (e) => {
  renderer = null
  if (!window.pairedCamera && $('load').style.display !== 'none') e.stopImmediatePropagation()
  loadingError(e, 'Lost graphics device. Reload to continue.')
})
city.addEventListener('webglcontextlost', () => window.dispatchEvent(new Event('duna-lost')))
async function leafPixels() {
  if (!compactTextures) return decode('leaves', 8388608)
  // Restore the original UV footprint and explicit shadow LOD. Mip 1
  // is exactly the reduced atlas in both renderers.
  const mip = new Uint32Array((await decode('leaves', 1024 * 512 * 4)).buffer)
  const rgba = new Uint32Array(2048 * 1024)
  for (let y = 0; y < 512; y++) {
    let k = y * 4096
    for (let x = 0; x < 1024; x++, k += 2) rgba[k] = rgba[k + 1] = mip[y * 1024 + x]
    rgba.copyWithin(k, k - 2048, k)
  }
  return new Uint8Array(rgba.buffer)
}
async function roadPixels() {
  if (!compactTextures) return decode('roads', 2048 * 2304 * 2)
  // All 4x4 tiles fit on dictionary row zero. Expand X indices to RG8.
  const n = 2048 * 2048,
    packed = await decode('roads', n + 4096)
  const rg = new Uint8Array(2048 * 2304 * 2)
  for (let i = 0; i < n; i++) rg[2 * i] = packed[i]
  rg.set(packed.subarray(n), 2 * n)
  return rg
}

let visibleTiles
async function loadAssets() {
  progress(19)
  const image = async (tag) => createImageBitmap(new Blob([await assetBytes(tag)], { type: 'image/jpeg' }))
  const gpu = openGPU().catch(() => null)
  const cityData = cityStream(compactCity ? assetsURL.compact : assetsURL.city, fetchScene)
  let lighting
  const mesh = Promise.all([decode('meta'), cityData, gpu]).then(([data, file, device]) => {
    meta = JSON.parse(new TextDecoder().decode(data))
    visibleTiles = createVisibility(meta.tiles)
    lighting = prepareLighting(meta, Boolean(device))
    if (compactCity) return decodeCompact(file, meta.count, assetsURL.compactVertices, device)
    return decodeCity(file, meta.count, assetsURL.cityStreamSize, device)
  })
  const [device, surfaces, shaders, day, dusk, leaves, roads, signs, meshData, folk] = await Promise.all([
    gpu,
    gpu.then(prepareMaterials),
    gpu.then(prepareCityShaders),
    image('day'),
    image('dusk'),
    leafPixels(),
    roadPixels(),
    decode('signs', 768 * 960),
    mesh,
    decode('folk'),
  ])
  return { lighting, device, surfaces, shaders, day, dusk, leaves, roads, signs, folk, meta, ...meshData }
}
async function boot(assets) {
  progress(75)
  configure()
  // Capture positions before the GPU unmaps this mesh, only for the paired viewer.
  const paired =
    query.get('paired') === '1' && window.frameElement?.hasAttribute('data-paired')
      ? (await import('../wire/draw.js')).prepare(assets, false)
      : null
  renderer = await startRenderer(city, assets)
  if (paired) {
    paired(renderer)
    return
  }
  $('engine').textContent = renderer.name
  root.dataset.driver = renderer.name
  enterCollection()
  progress(100)
  if (
    query.get('film') === 'parliament' ||
    location.hash === '#parliament-film' ||
    (location.hash.startsWith('#parliament-') && Object.hasOwn(crossingLenses, location.hash.slice(12)))
  )
    startFilm(true, true)
  tick(performance.now())
  requestAnimationFrame(() => {
    if (!renderer) return
    $('load').style.opacity = 0
    $('load').style.pointerEvents = 'none'
    setTimeout(() => {
      if (renderer) $('load').style.display = 'none'
    }, 205)
  })
}
loadAssets()
  .then(boot, (e) => loadingError(e, 'Couldn’t load the city data. Check the connection and reload.'))
  .catch((e) =>
    loadingError(
      e,
      'This view needs hardware graphics. Try opening the file in a current version of Chrome or Safari.'
    )
  )
