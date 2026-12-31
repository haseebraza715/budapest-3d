// The render and wire pass both consume the engine's frame, tile list and actors.
// Store positions only. Each index block has its own bounds so that details like
// the ribs of the dome retain precision without copying a second material atlas.
const vs = `#version 300 es
precision highp float;
layout(location=0) in vec3 point;
uniform vec3 origin,extent,eye,right,up,forward;
uniform vec2 lens;
uniform vec4 actor;
out vec3 weights;
out vec3 world;
out float depth;
void main(){
  vec3 p=origin+extent*point;
  float c=cos(actor.w),s=sin(actor.w);
  p.xz=mat2(c,-s,s,c)*p.xz;
  world=p+actor.xyz;
  vec3 delta=world-eye;
  depth=dot(delta,forward);
  gl_Position=vec4(lens*vec2(dot(delta,right),dot(delta,up)),.56-depth,depth);
  int i=gl_VertexID%3;
  weights=vec3(i==0,i==1,i==2);
}`
const fs = `#version 300 es
precision highp float;
in vec3 weights,world;
in float depth;
uniform float water,thickness;
uniform vec3 eye;
out vec4 color;
void main(){
  vec3 w=weights*gl_FragCoord.w;
  vec3 x=dFdx(w),y=dFdy(w);
  vec3 D=inversesqrt(max(vec3(1e-14),x*x+y*y));
  vec3 dist=abs(w)*D;
  float z=min(dist.x,min(dist.y,dist.z));
  float area=min(D.x,min(D.y,D.z))*gl_FragCoord.w;
  vec3 N=normalize(cross(dFdx(world),dFdy(world)));
  float light=abs(dot(N,normalize(vec3(-.37,.79,.48))));
  float rim=pow(max(0.,1.-abs(dot(N,normalize(eye-world)))),2.);
  float grain=.18+.82*smoothstep(.04,3.,area);
  float line=1.-smoothstep(.0,thickness,z);
  float edge=(.83*line+.175*exp(-z*.6))*grain;
  vec3 lit=vec3(.012,.053,.072)+vec3(.042,.114,.089)*(rim+.5*light);
  lit+=mix(vec3(.25,.91,.76),vec3(.79,1.,.96),.31*light)*(edge*(.66+.39*light)+.12*rim);
  if(water>.5 && world.y<-.028) discard;
  color=vec4(lit/(1.+depth*(water>.5?.00032:.019)),1.);
}`
function createMesh(canvas, assets, inside) {
  const gl = canvas.getContext('webgl2', { alpha: false, antialias: false, preserveDrawingBuffer: false })
  if (!gl) throw Error('WebGL 2 unavailable')
  const program = gl.createProgram()
  for (const [type, src] of [
    [gl.VERTEX_SHADER, vs],
    [gl.FRAGMENT_SHADER, fs],
  ]) {
    const shader = gl.createShader(type)
    gl.shaderSource(shader, src)
    gl.compileShader(shader)
    if (!gl.getShaderParameter(shader, gl.COMPILE_STATUS)) throw Error(gl.getShaderInfoLog(shader))
    gl.attachShader(program, shader)
    gl.deleteShader(shader)
  }
  gl.linkProgram(program)
  if (!gl.getProgramParameter(program, gl.LINK_STATUS)) throw Error(gl.getProgramInfoLog(program))
  gl.useProgram(program)
  const u = {}
  for (const key of [
    'origin',
    'extent',
    'eye',
    'right',
    'up',
    'forward',
    'actor',
    'lens',
    'water',
    'thickness',
  ])
    u[key] = gl.getUniformLocation(program, key)
  const { block, bases } = assets.geometry
  const indices = assets.indices,
    source = new Float32Array(assets.city.buffer, assets.city.byteOffset, assets.city.byteLength / 4)
  const batch = new Uint16Array(block * 3)
  const objects = assets.meta.objects
  const blocks = []
  const upload = (array, ids, total, stride) => {
    const buffer = gl.createBuffer()
    gl.bindBuffer(gl.ARRAY_BUFFER, buffer)
    gl.bufferData(gl.ARRAY_BUFFER, total * 6, gl.STATIC_DRAW)
    for (let i = 0, k = 0; i < total; i += block, k++) {
      let x = Infinity,
        y = Infinity,
        z = Infinity,
        a = -Infinity,
        b = -Infinity,
        c = -Infinity
      const end = Math.min(i + block, total)
      const offset = ids ? bases[k] : 0
      for (let j = i; j < end; j++) {
        const at = (ids ? offset + ids[j] : j) * stride
        const X = array[at],
          Y = array[at + 1],
          Z = array[at + 2]
        x = Math.min(x, X)
        y = Math.min(y, Y)
        z = Math.min(z, Z)
        a = Math.max(a, X)
        b = Math.max(b, Y)
        c = Math.max(c, Z)
      }
      a = Math.max(0.001, a - x)
      b = Math.max(0.001, b - y)
      c = Math.max(0.001, c - z)
      blocks.push([
        [x, y, z],
        [a, b, c],
      ])
      for (let j = i, m = 0; j < end; j++) {
        const at = (ids ? offset + ids[j] : j) * stride
        batch[m++] = Math.round((65535 * (array[at] - x)) / a)
        batch[m++] = Math.round((65535 * (array[at + 1] - y)) / b)
        batch[m++] = Math.round((65535 * (array[at + 2] - z)) / c)
      }
      gl.bufferSubData(gl.ARRAY_BUFFER, i * 6, batch, 0, (end - i) * 3)
    }
    return buffer
  }
  const main = upload(source, indices, indices.length, 5)
  const detailBase = blocks.length
  let ornaments = null,
    detailCount = 0
  if (!inside) {
    assets.onPest = (positions, count) => {
      detailCount = count
      ornaments = upload(positions, null, count, 5)
    }
  }
  function bind(buffer) {
    gl.bindBuffer(gl.ARRAY_BUFFER, buffer)
    gl.vertexAttribPointer(0, 3, gl.UNSIGNED_SHORT, true, 6, 0)
    gl.enableVertexAttribArray(0)
  }
  function range(first, count, base = 0) {
    for (let start = first; start < first + count; ) {
      const k = Math.floor(start / block),
        stop = Math.min(first + count, (k + 1) * block)
      const [origin, extent] = blocks[base + k]
      gl.uniform3fv(u.origin, origin)
      gl.uniform3fv(u.extent, extent)
      gl.drawArrays(gl.TRIANGLES, start, stop - start)
      start = stop
    }
  }
  gl.enable(gl.DEPTH_TEST)
  gl.depthFunc(gl.GEQUAL)
  gl.clearDepth(0)
  gl.clearColor(0.014, 0.032, 0.044, 1)
  gl.uniform1f(u.water, inside ? 0 : 1)
  return function lines(f, details) {
    const w = canvas.width,
      h = canvas.height
    gl.viewport(0, 0, w, h)
    gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT)
    gl.uniform1f(u.thickness, Math.max(1.05, Math.min(1.64, w / 630)))
    for (const k of ['eye', 'right', 'up', 'forward']) gl.uniform3fv(u[k], f[k])
    const proj = 1 / Math.tan((f.fov * Math.PI) / 360)
    gl.uniform2f(u.lens, (proj * h) / w, proj)
    bind(main)
    gl.uniform4f(u.actor, 0, 0, 0, 0)
    for (const [first, count] of f.tiles) range(first, count)
    if (details && ornaments) {
      bind(ornaments)
      range(0, detailCount, detailBase)
      bind(main)
    }
    if (!inside)
      for (const a of f.actors) {
        if (a.visible && objects[a.key]) {
          gl.uniform4f(u.actor, ...a.pos, actorYaw(a, f.time))
          const [start, count] = objects[a.key]
          range(start, count)
        }
      }
  }
}

export function prepare(assets, inside) {
  const mesh = document.createElement('canvas')
  const draw = createMesh(mesh, assets, inside)
  return (renderer) => start(mesh, draw, inside, renderer)
}

const outside = {
  dome: [[45, 32, 326], [0, 48, 14], 23],
  danube: [[4, 8, 436], [0, 13, 14], 39.7],
  arcade: [[38, 12, 144], [24, 18.5, 46], 18.7],
  hill: [[557, 189, 1515], [175, -77, 288], 38],
  bridge: [[-144, 24, 64], [-81, 21, 26], 36],
  tram: [null, null, 47],
}
const rooms = {
  lounge: ['lounge', 0.15, 10.94, -0.01, 0.26, 72],
  stairs: ['stairs', -0.27, -5.7, 0.015, 0.52, 76],
  hall: ['dome', -0.14, 5.25, 0.04, 0.97, 67],
  crown: ['dome', 0.24, 2.7, -0.085, -0.128, 18],
  chamber: ['chamber', -5, 12.3, 0.24, 0.14, 71],
}
function local([x, y, z]) {
  const a = -Math.PI * 0.5 - 0.1114,
    c = Math.cos(a),
    s = Math.sin(a)
  return [175 + x * c + z * s, 10.15 + y, -900.5 - x * s + z * c]
}
function start(mesh, draw, inside, render) {
  const host = window.frameElement
  const css = document.createElement('style')
  css.textContent =
    'body>*:not(#city):not(#edges){display:none!important} body,html{width:100%;height:100%;margin:0;overflow:hidden;background:#05090c}body :is(#city,#edges){display:block!important;position:fixed!important;inset:auto!important;top:0!important;left:0!important;width:50%!important;height:100%!important;transform:none!important;opacity:1!important;filter:none!important;}body #edges{left:50%!important}body.vertical :is(#city,#edges){width:100%!important;height:50%!important}body.vertical #edges{left:0!important;top:50%!important}'
  mesh.id = 'edges'
  document.head.append(css)
  root.append(mesh)
  root.dataset.driver = render.name
  mode = 'ultra'
  $('weather').value = 'clear'
  if (inside) {
    $('lock').checked = true
    $('camera').value = 'steady'
  } else {
    cycle(false)
    $('drift').checked = false
    season = 1
    wind = [...modes.clear]
    film.bank = 0
    film.on = false
  }
  let key = '',
    dx = 0,
    dy = 0,
    scale = 1,
    clock = 22.43,
    natural = true,
    smooth = 1
  let last = 0,
    fromFilm = null,
    suspended = false,
    ticket = 0,
    submitted = 0,
    elapsed = 0,
    frames = 0,
    epoch = 0
  let tx = 0,
    ty = 0,
    ts = 1,
    aspect = 1
  function requestDraw() {
    if (!ticket && !suspended && !document.hidden) ticket = requestAnimationFrame(play)
  }
  function suspend() {
    suspended = true
    cancelAnimationFrame(ticket)
    ticket = 0
  }
  function select(view, hr, pose = null) {
    if (inside) {
      const [id, x, z, a, p, fy] = rooms[view]
      for (const [k, v] of Object.entries({ room: id, x, z, a, p, fov: fy, hour: hr })) query.set(k, v)
      choose(
        route.findIndex((a) => a.key === id),
        true
      )
    } else {
      ride = -1
      yaw = elev = tilt = az = 0
      zoom = magnify = 1
      if (view === 'tram') {
        railLine = 1
        ride = 0
      }
    }
    tx = dx = ty = dy = 0
    ts = scale = 1
    key = view
    clock = hr
    elapsed = 0
    last = frames = epoch = 0
    suspended = false
    fromFilm = pose
    requestDraw()
  }
  function size() {
    const vertical = innerHeight > innerWidth * 0.94
    root.classList.toggle('vertical', vertical)
    const width = innerWidth / (vertical ? 1 : 2),
      height = innerHeight / (vertical ? 2 : 1)
    const cap = (handset ? 744 : 1050) * smooth
    const ratio = Math.min(devicePixelRatio || 1.25, cap / Math.max(width, height))
    const w = Math.max(2, Math.round(width * ratio)),
      h = Math.max(2, Math.round(height * ratio))
    aspect = w / h
    if (city.width !== w || city.height !== h || mesh.width !== w || mesh.height !== h) {
      city.width = mesh.width = w
      city.height = mesh.height = h
    }
  }
  function look(x, y, s) {
    tx = clamp(
      tx + x,
      inside ? -0.98 : key === 'arcade' ? -0.47 : -0.92,
      inside ? 0.98 : key === 'arcade' ? 0.47 : 0.92
    )
    ty = clamp(ty + y, -0.62, 0.75)
    ts = clamp(ts * s, 0.44, 1.66)
    requestDraw()
  }
  function pose(dt) {
    hour = clock
    const ease = 1 - Math.exp(-dt * 17)
    dx += (tx - dx) * ease
    dy += (ty - dy) * ease
    scale += (ts - scale) * ease
    const drift = Math.sin(elapsed * 0.27)
    const fit = Math.max(1, 0.94 / aspect)
    if (inside) {
      const [x, z, a, p, fy] = fromFilm ? fromFilm.slice(2) : rooms[key].slice(1)
      const close = key === 'crown'
      Object.assign(walk, {
        x,
        z,
        a: a + dx * (close ? 0.2 : 1) + drift * (close ? 0.009 : 0.029),
        pitch: clamp(p + dy * (close ? 0.16 : 1), -1.42, 1.53),
      })
      // walkPose adds its own portrait correction. The recorded FOV
      // already includes the one used by the film camera.
      const extra = fromFilm ? Math.max(0, 1 - aspect) * 30 : 0
      query.set('fov', Math.min(104, fy * scale * fit - extra))
      time = (fromFilm?.[0] ?? 28) + elapsed
    } else if (key === 'tram' && (!fromFilm || elapsed > 0)) {
      ride = 0
      time = (fromFilm?.[0] ?? 16.78) + elapsed
      lastChange = 15.3
      yaw = az = dx
      tilt = elev = dy
      zoom = magnify = scale
    } else {
      ride = -1
      const landscape = key === 'hill' || key === 'bridge'
      const [E, A, defaultLens] = outside[key]
      const lens = fromFilm?.[8] ?? defaultLens
      const aim = fromFilm ? fromFilm.slice(5, 8) : landscape ? A : local(A)
      const from = fromFilm ? fromFilm.slice(2, 5) : landscape ? E : local(E)
      const delta = from.map((x, i) => x - aim[i])
      const r = Math.hypot(...delta)
      const bearing =
        Math.atan2(delta[0], delta[2]) + dx + drift * (key === 'dome' ? 0.18 : key === 'hill' ? 0.03 : 0.055)
      const polar = clamp(Math.asin(delta[1] / r) + dy, Math.asin((3.7 - aim[1]) / r), 1.2)
      const eye = [
        aim[0] + r * Math.sin(bearing) * Math.cos(polar),
        aim[1] + r * Math.sin(polar),
        aim[2] + r * Math.cos(bearing) * Math.cos(polar),
      ]
      time = (fromFilm?.[0] ?? (key === 'hill' ? 11.7 : 34.8)) + elapsed
      mapCamera = [0, eye, aim, Math.min(94, lens * scale * fit), 0.15]
      yaw = elev = az = tilt = 0
      zoom = magnify = 1
    }
    return frame(dt)
  }
  function failure() {
    suspend()
    host.dispatchEvent(new Event('scene-failed'))
  }
  function play(now) {
    ticket = 0
    if (suspended || document.hidden || !key) return
    // Allow one frame to render while the next is encoded. Never queue a
    // backlog of stale camera positions when the GPU falls behind.
    const limit = handset ? 28 : render.flushed ? 60 : 40
    if (submitted >= 2 || (last && now - last < 1000 / limit - 1)) return requestDraw()
    const dt = last ? Math.min(0.08, (now - last) / 1000) : 0.025
    if (natural) elapsed += dt
    last = now
    try {
      size()
      const f = pose(dt)
      render.draw(f)
      if (render.flushed) {
        submitted++
        render.flushed().then(() => submitted--, failure)
      }
      draw(f, !inside && render.name === 'WebGPU' && ['dome', 'danube', 'arcade'].includes(key))
      const moving = Math.abs(tx - dx) + Math.abs(ty - dy) + Math.abs(ts - scale) > 0.0001
      if (natural || moving || (render.settled && !render.settled())) requestDraw()
      if (natural) {
        if (!epoch) epoch = now
        frames++
        if (now - epoch > 1600) {
          const fps = (1000 * frames) / (now - epoch)
          host.dataset.fps = Math.round(fps)
          if (fps < 20 && smooth > 0.7) smooth *= 0.85
          frames = 0
          epoch = now
        }
      }
      if (!host.dataset.ready) {
        host.dataset.ready = render.name
        host.dispatchEvent(new Event('scene-ready'))
      }
    } catch (error) {
      console.error(error)
      failure()
    }
  }
  addEventListener('resize', requestDraw)
  document.addEventListener('visibilitychange', requestDraw)
  addEventListener('duna-lost', failure, { once: true })
  mesh.addEventListener('webglcontextlost', failure, { once: true })
  addEventListener('pagehide', suspend, { once: true })
  window.pairedCamera = {
    select,
    look,
    suspend,
    setLight(v) {
      clock = v
      requestDraw()
    },
    animate(v) {
      natural = v
      last = frames = epoch = 0
      requestDraw()
    },
  }
  natural = host.dataset.moving === 'true'
  select(host.dataset.view, +host.dataset.hour, host.dataset.pose ? JSON.parse(host.dataset.pose) : null)
}
