// Interpolate the tram path and place the articulated cars.
// The ordered paths are shared with the native simulation. Stops carry two
// timestamps at one chainage, so even a stationary cab faces along the rails.
const railModels = ['tram', 'northtram', 'combino', 'combino4p', 'combino6b', 'combino6']

function railSample(path, field, value) {
  let lo = 0,
    hi = path.length - 1
  if (value <= 0) return path[0]
  if (value >= path[hi][field]) return path[hi]
  while (hi - lo > 1) {
    const k = (lo + hi) >> 1
    if (path[k][field] <= value) lo = k
    else hi = k
  }
  const a = path[lo],
    b = path[hi],
    f = (value - a[field]) / (b[field] - a[field])
  return [mix(a[0], b[0], f), mix(a[1], b[1], f), mix(a[2], b[2], f), mix(a[3], b[3], f), mix(a[4], b[4], f)]
}

function railPosition(line, t, car = 0) {
  const r = meta.services[line],
    s = t + r.epoch + (car * r.period) / r.count
  return railSample(r.path, 4, s - r.period * Math.floor(s / r.period))
}

function onRails(line, pos) {
  const path = meta.services[line].path,
    longCar = line > 1,
    range = longCar ? 10 : 6
  const tangent = (at) => {
    at = clamp(at, 0, path[path.length - 1][3])
    const a = railSample(path, 3, at - 4),
      b = railSample(path, 3, at + 4)
    return Math.atan2(b[0] - a[0], b[2] - a[2])
  }
  const u = pos[3],
    along = tangent(u),
    delta = tangent(u + range) - tangent(u - range)
  const curvature = clamp(Math.atan2(sin(delta), cos(delta)) / (2 * range), -0.05, 0.05)
  const motion = railSample(path, 4, pos[4] + 0.18)[3] - railSample(path, 4, pos[4] - 0.18)[3]
  return {
    key: railModels[line],
    pos: pos.slice(0, 3),
    yaw: along - (longCar ? pi * 0.5 : 0),
    along,
    line,
    longCar,
    speed: motion / 0.36,
    slope: longCar ? (railSample(path, 3, u + 17)[1] - railSample(path, 3, u - 17)[1]) / 34 : 0,
    bend: Math.abs(curvature) < 0.00032 ? 0 : curvature,
  }
}

function railFlags(bend, longCar, slope) {
  const grade = longCar && Math.abs(slope) > 0.0004 ? 128 + Math.round(clamp(slope, -0.12, 0.12) * 1000) : 0
  return bend || grade ? 65536 + Math.round((bend || 0) * 1e6) + (longCar ? 131072 : 0) + grade * 262144 : 0
}

function railFleet(actors, eye, inside, t, reflection, halfFov) {
  // Only the nearest visible vehicles consume GPU slots. Keep distant
  // services moving in the timetable even when they are outside the frustum.
  const seen = []
  for (const [line, r] of meta.services.entries())
    for (let car = 0; car < r.count; car++) {
      const p = railPosition(line, t, car),
        dx = p[0] - eye[0],
        dy = p[1] + 2 - eye[1],
        dz = p[2] - eye[2]
      const d = dx * dx + dy * dy + dz * dz,
        R = line > 1 ? 32 : 18
      if (d > sqr(mode === 'eco' ? 995 : 1760)) continue
      if (d > 65 * 65 && !inside(dx, dy, dz, R) && !inside(dx, 2 * reflection - 4 - p[1] - eye[1], dz, R))
        continue
      seen.push({ line, p, d })
    }
  seen.sort((a, b) => a.d - b.d)
  for (let i = 0; i < Math.min(seen.length, mode === 'eco' ? 6 : 10); i++) {
    const { line, p } = seen[i],
      a = onRails(line, p)
    // Use the projected size so zooming back in restores the full car.
    const reach = (mode === 'eco' ? 112 : 148) * Math.max(0.8, city.height / 1000)
    if (seen[i].d * halfFov * halfFov > reach * reach) a.key = a.longCar ? 'combinoFar' : 'tramFar'
    a.visible = true
    actors.push(a)
  }
}
