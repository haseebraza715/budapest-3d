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
