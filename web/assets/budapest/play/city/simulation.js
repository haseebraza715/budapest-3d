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
// Skip whole streets that are out of range or out of the picture.
function routeNear(points, eye, inside, range) {
  if (!points.ball) {
    let lo = [1e9, 1e9, 1e9],
      hi = [-1e9, -1e9, -1e9]
    for (const p of points)
      for (let j = 0; j < 3; j++) {
        lo[j] = Math.min(lo[j], p[j])
        hi[j] = Math.max(hi[j], p[j])
      }
    points.ball = [...lo.map((v, j) => (v + hi[j]) / 2), Math.hypot(...lo.map((v, j) => hi[j] - v)) / 2 + 4]
  }
  const [x, y, z, r] = points.ball,
    dx = x - eye[0],
    dy = y - eye[1],
    dz = z - eye[2]
  return dx * dx + dy * dy + dz * dz < sqr(range + r) && inside(dx, dy, dz, r)
}
// Walkers come after vehicles so the existing wake indices stay stable.
// Reserve the final slots for traffic. Slot zero belongs to the static mesh.
function appendWalkers(actors, eye, inside, t) {
  const paths = meta.paths.walk0
  if (!paths) return
  const candidates = []
  for (let k = 0; k < paths.length; k++) {
    const points = paths[k],
      length = points[points.length - 1][3]
    if (!routeNear(points, eye, inside, 520)) continue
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
      const x = mix(a[0], b[0], u),
        y = mix(a[1], b[1], u),
        z = mix(a[2], b[2], u)
      const dx = x - eye[0],
        dy = y + 1 - eye[1],
        dz = z - eye[2],
        near = dx * dx + dy * dy + dz * dz
      if (near > 520 * 520 || !inside(dx, dy, dz, 3)) continue
      const phase = Math.floor(((travel * 8) / 1.2393 + seed) % 8)
      const key = 'walk' + (8 * (seed % 10) + phase)
      const beat = ((travel * 8) / 1.2393 + seed) % 8
      candidates.push({
        key,
        beat,
        pos: [x, y, z],
        yaw: Math.atan2(b[0] - a[0], b[2] - a[2]),
        near,
        visible: true,
      })
    }
  }
  candidates.sort((a, b) => a.near - b.near)
  for (
    let i = 0;
    i < Math.min(mode === 'eco' || handset ? 24 : 64, candidates.length) && actors.length < 85;
    i++
  ) {
    const actor = candidates[i]
    actors.push(actor)
  }
}
// Both directions on the measured lower banks. Use cumulative distance for
// even speed around the bends and only upload the nearest visible cars.
function appendCars(actors, eye, inside, t) {
  const seen = []
  for (const [lane, points] of meta.paths.car0.entries()) {
    if (!routeNear(points, eye, inside, 1200)) continue
    // The first four lanes are the open quay roads, the others are closed city loops.
    const quay = lane < 4,
      length = points[points.length - 1][3],
      count = Math.round(length / (quay ? 90 : 58))
    for (let i = 0; i < count; i++) {
      const seed = i * 41 + lane * 187
      const distance =
        (((i + 0.52 + 0.33 * sin(seed * 13.3)) * length) / count +
          t * (quay ? 10.9 + 0.14 * lane : 8.6 + 0.17 * (lane - 4))) %
        length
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
      seen.push({ key, pos: [x, y, z], yaw: Math.atan2(vx, vz), roll: distance / 0.33, near, visible: true })
    }
  }
  seen.sort((a, b) => a.near - b.near)
  for (
    let i = 0;
    i < Math.min(mode === 'eco' ? 12 : handset ? 30 : 44, seen.length) && actors.length < 127;
    ++i
  ) {
    const item = seen[i]
    actors.push(item)
  }
}
// Elisabeth Bridge, one lane each way. Added before the walkers, so the
// bridge keeps its traffic when a busy pavement fills the other slots.
function appendBridgeCars(actors, eye, inside, t) {
  const seen = [],
    points = meta.paths.elisabeth?.[0]
  if (!points || Math.hypot(465 - eye[0], 876 - eye[2]) > 1500) return
  const length = points[points.length - 1][3],
    count = Math.round(length / 31)
  for (let i = 0; i < count; i++) {
    const distance = (((i + 0.52 + 0.3 * sin(i * 13.3)) * length) / count + t * 9.4) % length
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
    const pos = [0, 1, 2].map((j) => mix(a[j], b[j], k)),
      [dx, dy, dz] = pos.map((v, j) => v - eye[j]),
      near = dx * dx + dy * dy + dz * dz
    if (near > 1200 * 1200 || !inside(dx, dy, dz, 5)) continue
    const prev = points[Math.max(lo - 1, 0)],
      next = points[Math.min(hi + 1, points.length - 1)]
    const yaw = Math.atan2(mix(b[0] - prev[0], next[0] - a[0], k), mix(b[2] - prev[2], next[2] - a[2], k))
    seen.push({
      key: 'car' + ((Math.imul(i * 41 + 7, 2654435761) >>> 29) & 7),
      pos,
      yaw,
      near,
      visible: true,
    })
  }
  seen.sort((a, b) => a.near - b.near)
  for (const item of seen.slice(0, mode === 'eco' ? 8 : 22)) {
    if (actors.length >= 58) break
    actors.push(item)
  }
}
// Runners on the red track and the running path of Margaret Island. They
// have their own routes and take at most twelve actor slots.
function appendRunners(actors, eye, inside, t) {
  const seen = []
  for (const [k, points] of (meta.paths.run0 || []).entries()) {
    const total = points[points.length - 1][3],
      count = k < 3 ? 3 : Math.max(4, Math.floor(total / 95))
    for (let i = 0; i < count; i++) {
      const seed = 13 * k + 7 * i,
        travel = t * (2.9 + 0.13 * (seed % 6)),
        d = (((i + 0.31 * sin(seed * 2.3) + 1) * total) / count + travel) % total
      let lo = 0,
        hi = points.length - 1
      while (hi - lo > 1) {
        const j = (lo + hi) >> 1
        if (points[j][3] > d) hi = j
        else lo = j
      }
      const a = points[lo],
        b = points[hi],
        u = (d - a[3]) / Math.max(0.001, b[3] - a[3])
      const pos = [mix(a[0], b[0], u), a[1], mix(a[2], b[2], u)],
        dx = pos[0] - eye[0],
        dy = pos[1] + 1 - eye[1],
        dz = pos[2] - eye[2]
      const near = dx * dx + dy * dy + dz * dz
      if (near > 760 * 760 || !inside(dx, dy, dz, 2)) continue
      const key = 'run' + (8 * (seed % 3) + Math.floor(((travel * 8) / 2.35 + seed * 3) % 8))
      // The stadium comes first when there are more runners than slots.
      seen.push({
        key,
        pos,
        yaw: Math.atan2(b[0] - a[0], b[2] - a[2]),
        near: k < 3 ? near * 0.3 : near,
        visible: true,
      })
    }
  }
  seen.sort((a, b) => a.near - b.near)
  for (let i = 0; i < Math.min(12, seen.length) && actors.length < 57; i++) {
    actors.push(seen[i])
  }
}
// Whole turns added to a car's heading change nothing but tell the shader how
// far the wheels have rolled, in 32 steps. Speed 9.4 m/s where no distance is given.
const isCar = (a) => /^car\d/.test(a.key)
function actorYaw(a, t) {
  if (!isCar(a)) return a.yaw
  const turn = (a.roll ?? (t * 9.4) / 0.33) / (2 * pi)
  return Math.atan2(sin(a.yaw), cos(a.yaw)) + 2 * pi * Math.floor((turn - Math.floor(turn)) * 32)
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
  for (const [stage, seed] of [
    [meta.paths.stageA, 18],
    [meta.paths.stageB, 41],
  ]) {
    if (Math.hypot(stage[0] - eye[0], stage[2] - eye[2]) > 160) continue
    for (let i = 0; i < 22; i++) {
      const pos = localPoint(
        stage,
        stage[3],
        ((i % 5) - 2) * 1.43 + 0.53 * sin(i * 3.77 + seed),
        3.69 + Math.floor(i / 5) * 1.67 + 0.45 * cos(7.4 * i)
      )
      if (!inside(pos[0] - eye[0], pos[1] + 1 - eye[1], pos[2] - eye[2], 2.3)) continue
      const phase = Math.floor(t * (7.4 + 0.18 * (i % 4)) + i * 5.3) % 16
      const key = 'dance' + (16 * ((i * 5 + seed) % 8) + phase)
      actors.push({
        key,
        beat: t * (7.4 + 0.18 * (i % 4)) + i * 5.3,
        pos,
        yaw: stage[3] + pi + 0.656 * sin(i * 4.27 + seed),
        visible: true,
      })
    }
  }
}
function frame(dt) {
  const actors = poses(time)
  if (isCrossing()) {
    const v = riverlightPose(film.seconds, city.width / city.height)
    actors[0].pos = v.craft
    actors[0].yaw = v.yaw
  }
  if (ride >= 0) mapCamera = rideCamera(actors)
  const [, base, aim, fov0] = mapCamera || scenes[place],
    vec = base.map((v, i) => v - aim[i])
  // Keep the castle orbit over the river. Rise above the roofs on either bank.
  const castle = place === 2 && !mapCamera
  const radius = Math.hypot(...vec),
    basePitch = Math.asin(vec[1] / radius)
  const ease = 1 - Math.exp(-dt * 12)
  zoom = mix(zoom, magnify, ease)
  const range = radius * zoom
  const floorY = castle
    ? 26 + 40 * clamp(Math.abs(range - radius) / 100, 0, 1)
    : mapCamera?.[4] || ride >= 0
      ? 0.8
      : 3.4
  const low = Math.asin(clamp((floorY - aim[1]) / range, -0.99, 0.99))
  const pitch = castle ? Math.max(basePitch, low) : basePitch
  // Stop accumulating drag at the limit so a reverse drag responds immediately.
  if (castle) {
    yaw = clamp(yaw, -0.68, 0.28)
    elev = Math.max(elev, low - pitch)
  }
  az = mix(az, yaw, ease)
  tilt = mix(tilt, elev, ease)
  const drift = $('drift').checked && !photo && !mapCamera ? (place >= 20 ? 0.37 : 1) : 0,
    t = time - lastChange
  const turn =
    az + drift * 0.022 * sin(t * 0.24) + (touring ? (place >= 20 ? 0.11 : 0.25) * (t / 9 - 0.5) : 0)
  const bearing = Math.atan2(vec[0], vec[2]) + (castle ? clamp(turn, -0.68, 0.28) : turn)
  const polar = clamp(
    pitch + tilt + drift * 0.005 * sin(t * 0.35),
    low,
    mapCamera?.[4] ? pi * 0.5 - 0.00001 : 1.15
  )
  const eye = [
    aim[0] + range * cos(polar) * sin(bearing),
    aim[1] + range * sin(polar),
    aim[2] + range * cos(polar) * cos(bearing),
  ]
  const forward = unit(aim.map((v, i) => v - eye[i]))
  let right = unit(cross(forward, [0, 1, 0])),
    up = cross(right, forward)
  const bankAngle = (mapCamera?.[5] || 0) * Math.exp(-4 * (az * az + tilt * tilt)) + rad * film.bank
  if (bankAngle) {
    const x = right,
      y = up,
      a = bankAngle
    right = x.map((v, i) => v * cos(a) + y[i] * sin(a))
    up = y.map((v, i) => v * cos(a) - x[i] * sin(a))
  }
  const aspect = city.width / city.height
  // A tall screen gets its own framing. Keep both Parliament wings and
  // enough of the opposite bank in view, even with the browser bars open.
  const narrow = aspect < 0.85
  const composition = narrow
    ? ride === 0
      ? 1.41
      : ride === 1
        ? 1.54
        : place === 7
          ? 1.45
          : handset && place === 0
            ? 1.37
            : 1.08
    : 1.46
  const fy =
      Math.tan((fov0 * pi) / 360) * Math.max(1, Math.min(3.45, (mapCamera?.[4] || composition) / aspect)),
    fx = fy * aspect
  const fov = (Math.atan(fy) * 360) / pi
  const d = ((hour - 12.95) * pi) / 12,
    lat = 47.5 * rad,
    decl = [0.14, 0.024, -0.096, -0.235][Math.round(season)]
  const sun = unit([
    -sin(d) * cos(decl),
    sin(lat) * sin(decl) + cos(lat) * cos(d) * cos(decl),
    sin(lat) * cos(d) * cos(decl) - cos(lat) * sin(decl),
  ])
  let weather = $('weather').value
  if (weather === 'auto') weather = ['clear', 'mist', 'drizzle', 'storm', 'after'][Math.floor(time / 21) % 5]
  wind = wind.map((x, j) => mix(x, modes[weather][j], 1 - Math.exp(-dt * 1.64)))
  const snow = wind[0] * clamp(season - 2, 0, 1),
    rain = wind[0] - snow,
    fog = wind[1],
    cloud = wind[2]
  const flash = reduced ? 0 : Math.max(0, 1 - (time % 16.86) * 2.7) * Math.max(0, rain - 0.81) * 1.25
  const focus = eye.map((x, i) => x + forward[i] * Math.min(range, range > 1500 ? 1500 : 650)),
    fr = clamp(range * 0.76, 68, 2100)
  const { tiles, mirrorTiles, shadowTiles, inside } = visibleTiles(
    { eye, forward, right, up, fx, fy, focus, radius: fr },
    actors,
    { overhead: Boolean(mapCamera?.[4]) && polar > 1.4 }
  )
  railFleet(actors, eye, inside, time, 0, fy)
  appendBridgeCars(actors, eye, inside, time)
  // Reserve the island runners before filling the pedestrian slots.
  appendRunners(actors, eye, inside, time)
  appendWalkers(actors, eye, inside, time)
  appendLive(actors, eye, inside, time)
  appendCars(actors, eye, inside, time)
  actors.length = Math.min(actors.length, 127) // slot zero of the 128 is the city itself
  return folkSplit({
    crossing: isCrossing(),
    shotTime: film.seconds,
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
    msaa: mode !== 'eco' && city.width <= 2640 && (!handset || (!snapshot && scaleFactor > 0.85)),
  })
}
