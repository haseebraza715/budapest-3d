// Keep at most three cacheable transfers in flight. The decompressor
// reads one byte stream in order, independent of HTTP response ordering.
function cityStream(parts = assetsURL.city, fetchPart = fetch, ahead = 3) {
  const waiting = []
  const writes = new Set()
  let next = 0
  // Large transfers can evict each other from a browser's HTTP cache.
  // Persist just the content-addressed city chunks when storage is available.
  const storage = (async () => {
    try {
      const cache = await (window.frameElement?.dunaMeshCache ||
        caches.open('duna-mesh-v1:' + new URL('.', location.href).pathname))
      // Both variants share the cache when readers switch detail levels.
      const keep = new Set(
        [...(assetsURL.compact ?? []), ...assetsURL.city].map((p) => new URL(p, location.href).href)
      )
      for (const request of await cache.keys()) if (!keep.has(request.url)) await cache.delete(request)
      return cache
    } catch {
      return null
    }
  })()
  async function readPart(path) {
    path = new URL(path, location.href).href
    // Rebuilt previews can use unversioned paths that change on each export.
    const cache = /-[0-9a-f]{16}\.bin$/.test(path) ? await storage : null
    let reload = false
    if (cache) {
      const stored = await cache.match(path).catch(() => null)
      if (stored) {
        try {
          const bytes = await stored.arrayBuffer()
          // The parent owns this cache. WebKit's decompressor needs an
          // ArrayBuffer from the current frame when a second pin opens.
          const view = new Uint8Array(bytes)
          const local = bytes instanceof ArrayBuffer ? view : new Uint8Array(view)
          // A damaged chunk would otherwise break every reload. Each file
          // name contains the first eight bytes of its SHA-256 digest.
          const hash = await crypto.subtle.digest('SHA-256', local)
          const id = Array.from(new Uint8Array(hash, 0, 8), (x) => x.toString(16).padStart(2, '0')).join('')
          if (path.endsWith('-' + id + '.bin')) return local
        } catch {
          /* Fall back to the original file if this entry is unavailable. */
        }
        reload = true
      }
    }
    const response = await fetchPart(path, reload ? { cache: 'reload' } : undefined)
    if (!response.ok) throw Error('Missing asset ' + path)
    const data = await response.arrayBuffer()
    if (cache) {
      // Decoding can consume the bytes immediately. Bound outstanding writes
      // so a slow disk cannot retain the entire city in memory.
      while (writes.size >= ahead) await Promise.race(writes)
      const write = cache.put(path, new Response(data)).catch(() => {})
      writes.add(write)
      write.then(() => writes.delete(write))
    }
    return new Uint8Array(data)
  }
  function schedule() {
    if (next === parts.length) return
    waiting.push(readPart(parts[next++]).catch((error) => ({ error })))
  }
  for (let i = 0; i < ahead; i++) schedule()
  return new ReadableStream({
    async pull(controller) {
      const part = await waiting.shift()
      if (part.error) {
        controller.error(part.error)
        return
      }
      controller.enqueue(part)
      schedule()
      if (!waiting.length) controller.close()
    },
  })
}
async function assetBytes(name) {
  return new Uint8Array(await (await getFile(name)).arrayBuffer())
}
async function decode(name, n) {
  const stream = (await getFile(name)).body
  const source = stream.pipeThrough(new DecompressionStream('gzip'))
  if (!n) return new Uint8Array(await new Response(source).arrayBuffer())
  const data = new Uint8Array(n),
    r = source.getReader()
  let offset = 0
  while (true) {
    const { done, value } = await r.read()
    if (done) break
    data.set(value, offset)
    offset += value.byteLength
  }
  if (offset !== n) throw Error('Incomplete ' + name + ' data')
  return data
}
// A paired view can replace the rest of the compressed city with a short
// independent tail. Stop the source as soon as the last complete block arrives.
function joinPrefix(stream, { bytes, tail }) {
  const reader = stream.getReader()
  let remaining = bytes
  return {
    async read() {
      if (remaining < 0) return { done: true }
      if (!remaining) {
        remaining = -1
        return { done: false, value: await tail }
      }
      const { value, done } = await reader.read()
      if (done) throw Error('Incomplete mesh prefix')
      const chunk = value.subarray(0, remaining)
      remaining -= chunk.length
      if (!remaining) await reader.cancel()
      return { value: chunk, done: false }
    },
  }
}

// compact.cpp writes up to 32766 indices per block, with a uint16 vertex
// count, two index byte planes and twenty vertex byte planes. Stream into
// final upload arrays, keeping only one block of decompressed scratch space.
async function decodeCity(stream, count, size, device = null, prefix = null) {
  const block = 32766
  const length = size - 2 * count - 2 * Math.ceil(count / block) // gzip ISIZE
  if (!(length > 0 && length <= 20 * count && length % 20 === 0)) throw Error('Invalid mesh length')
  // A block always ends after a complete triangle. Draw with its base
  // vertex so that even the largest city uses 16-bit element references.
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
    words = new Uint32Array(city.buffer)
  const indices = new Uint16Array(mapping?.i ?? new ArrayBuffer(count * 2), 0, count)
  const buf = new Uint8Array(2 + 22 * block)
  const source = stream.pipeThrough(new DecompressionStream('gzip'))
  const reader = prefix ? joinPrefix(source, prefix) : source.getReader()
  let first = 0,
    base = 0,
    filled = 0,
    need = 2
  for (;;) {
    const { done, value } = await reader.read()
    if (done) break
    let offset = 0
    while (offset < value.length) {
      const take = Math.min(need - filled, value.length - offset)
      buf.set(value.subarray(offset, offset + take), filled)
      offset += take
      filled += take
      if (filled < need) break
      const n = Math.min(block, count - first),
        u = buf[0] | (buf[1] << 8)
      if (need === 2) {
        if (!u || u > n || 20 * (base + u) > length) throw Error('Invalid mesh block')
        need = 2 + 2 * n + 20 * u
        continue
      }
      bases[first / block] = base
      let idx = 0
      for (let i = 0; i < n; i++) {
        idx = (idx + buf[2 + i] + (buf[2 + n + i] << 8)) & 65535
        if (idx >= u) throw Error('Invalid mesh index')
        indices[first + i] = idx
      }
      // Assemble one aligned word at a time. Position words are XOR deltas.
      for (let k = 0; k < 5; k++) {
        let src = 2 + 2 * n + 4 * k * u,
          dst = 5 * base + k,
          prev = 0
        const mask = k < 3 ? -1 : 0
        for (let i = 0; i < u; i++, src++, dst += 5) {
          const word = buf[src] | (buf[src + u] << 8) | (buf[src + 2 * u] << 16) | (buf[src + 3 * u] << 24)
          words[dst] = prev = (prev & mask) ^ word
        }
      }
      first += n
      base += u
      filled = 0
      need = 2
      if (((first / block) & 15) === 0) progress(20 + (54 * first) / count)
    }
  }
  if (first !== count || base * 20 !== length || filled) throw Error('Incomplete mesh')
  return { city, indices, geometry: { bases, block }, mapping }
}
