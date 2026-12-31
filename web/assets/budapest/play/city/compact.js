// The compact city keeps every triangle of the full one. Repeated shapes are
// copies (moved, turned or mirrored), other corners are predicted from their
// neighbours, and leaf cards come from a small model. Positions sit on a grid
// of 1/256 m across and 1/1024 m up. Groups of eight mesh blocks share 25
// byte sections.
async function decodeCompact(stream, count, vertices, device = null) {
  const block = 32766,
    group = 8,
    sections = 25,
    head = 4 * (group + sections),
    length = 20 * vertices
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
    pos = new Float32Array(city.buffer),
    words = new Uint32Array(city.buffer),
    signed = new Int8Array(city.buffer)
  const indices = new Uint16Array(mapping?.i ?? new ArrayBuffer(count * 2), 0, count)
  const single = [1, 2, 3, 4, 5, 6, 8, 12, 16, 24],
    pairs = []
  for (let a = 1; a <= 8; a++)
    for (let b = a + 1; b <= 8; b++)
      for (let c = 1; c <= 8; c++) if (c !== a && c !== b) pairs.push([5 * a, 5 * b, 5 * c])
  const s8 = (x) => (x << 24) >> 24,
    cap = (x) => Math.max(-127, Math.min(127, x))
  let buf = new Uint8Array(1 << 21),
    at = []
  const varint = (k) => {
    let v = 0,
      m = 1,
      x
    do {
      x = buf[at[k]++]
      v += (x & 127) * m
      m *= 128
    } while (x > 127)
    return v
  }
  const delta = (k) => {
    const v = varint(k)
    return v % 2 ? -(v + 1) / 2 : v / 2
  }
  const byte = (k) => buf[at[k]++],
    u24 = (k) => byte(k) | (byte(k) << 8) | (byte(k) << 16)
  let anchorX = 0,
    anchorY = 0,
    anchorZ = 0,
    leafX = 0,
    leafY = 0,
    leafZ = 0,
    done = 0,
    base = 0
  function copy(v, n, ops) {
    const src = u24(1),
      turn = u24(2),
      t = ((turn & 65535) - 32768) / 65536,
      k = 1 + t * t,
      flip = turn >>> 18 ? -1 : 1
    let c = (1 - t * t) / k,
      s = (2 * t) / k
    for (let q = (turn >>> 16) & 3; q; q--) [c, s] = [-s, c]
    if (src >= v) throw Error('Invalid mesh copy')
    anchorX += delta(3)
    anchorY += delta(4)
    anchorZ += delta(5)
    const X = anchorX / 256,
      Y = anchorY / 1024,
      Z = anchorZ / 256,
      sx = pos[5 * src],
      sy = pos[5 * src + 1],
      sz = pos[5 * src + 2]
    for (let i = 0, a = 5 * src, d = 5 * v; i < n; i++, a += 5, d += 5) {
      const x = pos[a] - sx,
        z = flip * (pos[a + 2] - sz)
      pos[d] = Math.floor((X + x * c - z * s) * 256 + 0.5) / 256
      pos[d + 1] = Y + (pos[a + 1] - sy)
      pos[d + 2] = Math.floor((Z + x * s + z * c) * 256 + 0.5) / 256
    }
    ops.push(1, v, n, src, c, s, flip)
  }
  function corners(v, n, lo, ops) {
    for (let i = v, d = 5 * v; i < v + n; i++, d += 5) {
      const m = byte(6)
      let x = 0,
        y = 0,
        z = 0
      if (m < 49) {
        if (!m || m > i - lo) throw Error('Invalid mesh corner')
        const a = d - 5 * m
        pos[d] = pos[a]
        pos[d + 1] = pos[a + 1]
        pos[d + 2] = pos[a + 2]
        continue
      }
      if (m > 59) {
        const [p, q, r] = pairs[m - 60]
        x = pos[d - p] + pos[d - q] - pos[d - r]
        y = pos[d - p + 1] + pos[d - q + 1] - pos[d - r + 1]
        z = pos[d - p + 2] + pos[d - q + 2] - pos[d - r + 2]
      } else if (i > lo) {
        const a = d - 5 * single[m - 49]
        x = pos[a]
        y = pos[a + 1]
        z = pos[a + 2]
      }
      pos[d] = x + delta(7) / 256
      pos[d + 1] = y + delta(8) / 1024
      pos[d + 2] = z + delta(9) / 256
    }
    anchorX = pos[5 * v] * 256
    anchorY = pos[5 * v + 1] * 1024
    anchorZ = pos[5 * v + 2] * 256
    ops.push(0, v, n, 0, 0, 0, 0)
  }
  const e = new Int8Array(6)
  function leaves(v, n) {
    const first = v
    for (let i = 0; i < n; i++, v += 4) {
      const step = 2 ** (byte(20) - 16)
      leafX = (Math.round(leafX / step) + delta(17)) * step
      leafY = (Math.round(leafY / step) + delta(18)) * step
      leafZ = (Math.round(leafZ / step) + delta(19)) * step
      for (let k = 0; k < 6; k++) e[k] = byte(21)
      const nx = s8(byte(22)) * 8,
        ny = s8(byte(22)) * 8,
        nz = s8(byte(22)) * 8,
        gain = byte(22),
        g = (gain >> 4) - 3,
        h = (gain & 15) - 3
      const red = byte(23) * 4,
        green = byte(23) * 4,
        blue = byte(23) * 4,
        across = s8(byte(23)),
        rise = s8(byte(23)),
        upRed = rise + s8(byte(23)),
        upBlue = Math.round(rise * 0.48) + s8(byte(23)),
        tag = byte(24)
      const lu = Math.sqrt(e[0] * e[0] + e[1] * e[1] + e[2] * e[2]) || 1,
        lw = Math.sqrt(e[3] * e[3] + e[4] * e[4] + e[5] * e[5]) || 1
      for (let k = 0; k < 4; k++) {
        const u = k === 1 || k === 2 ? 1 : -1,
          w = k < 2 ? 1 : -1,
          d = 5 * (v + k),
          b = 4 * d,
          p = u * g * 10,
          q = w * h * 10
        pos[d] = leafX + u * step * e[0] + w * step * e[3]
        pos[d + 1] = leafY + u * step * e[1] + w * step * e[4]
        pos[d + 2] = leafZ + u * step * e[2] + w * step * e[5]
        const x = nx + p * (e[0] / lu) + q * (e[3] / lw),
          y = ny + p * (e[1] / lu) + q * (e[4] / lw),
          z = nz + p * (e[2] / lu) + q * (e[5] / lw),
          l = Math.sqrt(x * x + y * y + z * z) || 1
        signed[b + 12] = Math.round((x / l) * 127)
        signed[b + 13] = Math.round((y / l) * 127)
        signed[b + 14] = Math.round((z / l) * 127)
        city[b + 15] = tag
        const paint = (x) => Math.max(0, Math.min(255, Math.round(x)))
        city[b + 16] = paint(red + 2 * (u * across + w * upRed))
        city[b + 17] = paint(green + 2 * (u * across + w * rise))
        city[b + 18] = paint(blue + 2 * (u * across * 0.48 + w * upBlue))
        city[b + 19] = k
      }
    }
    anchorX = Math.round(pos[5 * first] * 256)
    anchorY = Math.round(pos[5 * first + 1] * 1024)
    anchorZ = Math.round(pos[5 * first + 2] * 256)
  }
  function finish(v, n, lo, hi) {
    for (let i = v, b = 20 * v; i < v + n; i++, b += 20) {
      const m = byte(10)
      if (!m) {
        for (let k = 12; k < 15; k++) signed[b + k] = s8(byte(11)) * 3
      } else if (m < 201) {
        const a = b - 20 * m
        if (a < 20 * lo) throw Error('Invalid mesh normal')
        city[b + 12] = city[a + 12]
        city[b + 13] = city[a + 13]
        city[b + 14] = city[a + 14]
      } else {
        if (i + 2 >= hi) throw Error('Invalid mesh normal')
        const a = 5 * i,
          ux = pos[a + 5] - pos[a],
          uy = pos[a + 6] - pos[a + 1],
          uz = pos[a + 7] - pos[a + 2],
          vx = pos[a + 10] - pos[a],
          vy = pos[a + 11] - pos[a + 1],
          vz = pos[a + 12] - pos[a + 2]
        const x = uy * vz - uz * vy,
          y = uz * vx - ux * vz,
          z = ux * vy - uy * vx,
          l = Math.sqrt(x * x + y * y + z * z) || 1,
          side = m % 2 ? 1 : -1
        signed[b + 12] = side * Math.floor((x / l) * 127 + 0.5)
        signed[b + 13] = side * Math.floor((y / l) * 127 + 0.5)
        signed[b + 14] = side * Math.floor((z / l) * 127 + 0.5)
        if (m > 202) for (let k = 12; k < 15; k++) signed[b + k] += delta(11)
      }
      city[b + 15] = byte(12)
      const c = byte(13)
      if (c) {
        if (c > i - lo) throw Error('Invalid mesh colour')
        words[5 * i + 4] = words[5 * (i - c) + 4]
      } else {
        city[b + 16] = byte(14)
        city[b + 17] = byte(14)
        city[b + 18] = byte(14)
      }
      city[b + 19] = byte(15)
    }
  }
  function unpack() {
    const h = new DataView(buf.buffer, 0, head)
    let off = head
    at = []
    for (let k = 0; k < sections; k++) {
      at.push(off)
      off += h.getUint32(4 * (group + k), true)
    }
    for (let g = 0; g < group && done < count; g++) {
      const u = h.getUint32(4 * g, true),
        lo = base,
        hi = base + u,
        ops = []
      if (!u || u > 65535 || hi > vertices) throw Error('Invalid mesh block')
      for (let v = lo; v < hi; ) {
        const op = varint(0),
          kind = op % 3,
          n = (op - kind) / 3
        if (!n || v + (kind === 2 ? 4 * n : n) > hi) throw Error('Invalid mesh run')
        if (kind === 2) {
          leaves(v, n)
          v += 4 * n
        } else {
          if (kind) copy(v, n, ops)
          else corners(v, n, lo, ops)
          v += n
        }
      }
      // Normals and colours follow once every corner of the block is placed.
      for (let o = 0; o < ops.length; o += 7) {
        const v = ops[o + 1],
          n = ops[o + 2]
        if (!ops[o]) {
          finish(v, n, lo, hi)
          continue
        }
        const c = ops[o + 4],
          s = ops[o + 5],
          flip = ops[o + 6]
        for (let i = 0, a = 20 * ops[o + 3], b = 20 * v; i < n; i++, a += 20, b += 20) {
          const x = signed[a + 12],
            z = flip * signed[a + 14]
          signed[b + 12] = cap(Math.floor(x * c - z * s + 0.5))
          signed[b + 13] = signed[a + 13]
          signed[b + 14] = cap(Math.floor(x * s + z * c + 0.5))
          city[b + 15] = city[a + 15]
          words[b / 4 + 4] = words[a / 4 + 4]
        }
      }
      const n = Math.min(block, count - done)
      for (let i = 0, next = 0; i < n; i++) {
        const x = next - varint(16)
        if (x < 0 || x >= u) throw Error('Invalid mesh index')
        indices[done + i] = x
        if (x === next) next++
      }
      bases[done / block] = base
      done += n
      base = hi
    }
    progress(20 + (54 * done) / count)
  }
  const reader = stream.pipeThrough(new DecompressionStream('gzip')).getReader()
  let filled = 0,
    need = head
  for (;;) {
    const { done: end, value } = await reader.read()
    if (end) break
    let offset = 0
    while (offset < value.length) {
      if (done === count) throw Error('Invalid mesh length')
      const take = Math.min(need - filled, value.length - offset)
      buf.set(value.subarray(offset, offset + take), filled)
      offset += take
      filled += take
      if (filled < need) break
      if (need === head) {
        const h = new DataView(buf.buffer, 0, head)
        for (let k = 0; k < sections; k++) need += h.getUint32(4 * (group + k), true)
        if (need > 1 << 26) throw Error('Invalid mesh block')
        if (need > buf.length) {
          const more = new Uint8Array(need)
          more.set(buf.subarray(0, filled))
          buf = more
        }
        if (filled < need) continue
      }
      unpack()
      filled = 0
      need = head
    }
  }
  if (done !== count || base !== vertices || filled) throw Error('Incomplete mesh')
  return { city, indices, geometry: { bases, block }, mapping }
}
