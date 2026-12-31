// The mesh is ordered by tile. Adjacent ranges can share a draw call.
function appendRange(list, first, count) {
  const last = list[list.length - 1]
  if (last && last[0] + last[1] === first) last[1] += count
  else list.push([first, count])
}

function createVisibility(source) {
  const rooms = new Map()
  const outdoor = []
  for (const tile of source) {
    const id = -tile[6]
    if (id <= 0) outdoor.push(tile)
    else {
      if (!rooms.has(id)) rooms.set(id, [])
      appendRange(rooms.get(id), tile[0], tile[1])
    }
  }

  // A stationary camera can reuse the three range lists while actors move.
  let previous, ranges
  return function visible(camera, actors, options = {}) {
    const { eye, forward, right, up, fx, fy, focus, radius } = camera
    const { room, reflectRoom, mirrorHeight = 0, overhead = false } = options
    if (room) {
      const tiles = rooms.get(room) ?? []
      return { tiles, mirrorTiles: reflectRoom ? tiles : [], shadowTiles: [] }
    }
    const [sx, sy, sz] = eye
    const rx = Math.hypot(1, fx),
      ry = Math.hypot(1, fy)
    function inside(x, y, z, r) {
      const depth = forward[0] * x + forward[1] * y + forward[2] * z
      return (
        depth >= -r &&
        Math.abs(right[0] * x + right[1] * y + right[2] * z) <= depth * fx + r * rx &&
        Math.abs(up[0] * x + up[1] * y + up[2] * z) <= depth * fy + r * ry
      )
    }
    for (const actor of actors) {
      const [x, y, z] = actor.pos
      actor.visible = inside(x - sx, y - sy, z - sz, 58) || inside(x - sx, -y - sy, z - sz, 58)
    }

    const eco = mode === 'eco'
    const key = [...eye, ...forward, ...right, ...up, fx, fy, ...focus, radius, eco, overhead, mirrorHeight]
    if (previous && key.every((v, i) => previous[i] === v)) return ranges

    const tiles = [],
      mirrorTiles = [],
      shadowTiles = []
    for (let k = 0; k < outdoor.length; k++) {
      const tile = outdoor[k]
      const x = tile[2],
        y = tile[3],
        z = tile[4],
        r = tile[5],
        limit = tile[6]
      const dx = x - sx,
        dy = y - sy,
        dz = z - sz
      const near = dx * dx + dy * dy + dz * dz
      const reach = overhead && limit >= 1800 && !eco ? Math.max(1.45 * sy, limit) : limit
      if (limit > 0 && near > sqr(reach * (eco ? 0.8 : 1) + r)) continue
      if (inside(dx, dy, dz, r)) appendRange(tiles, tile[0], tile[1])
      if (near < sqr(2400 + r) && inside(dx, 2 * mirrorHeight - y - sy, dz, r + 18))
        appendRange(mirrorTiles, tile[0], tile[1])
      if (sqr(x - focus[0]) + sqr(z - focus[2]) < sqr(radius * 1.45 + r + 90))
        appendRange(shadowTiles, tile[0], tile[1])
    }
    previous = key
    ranges = { tiles, mirrorTiles, shadowTiles, inside }
    return ranges
  }
}
