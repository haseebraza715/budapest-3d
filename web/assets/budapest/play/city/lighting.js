function streetLampMap({ lamps, shops }) {
  // Lamp light map: 4096 x 4096, 2 m a pixel. Red = brightness on the ground, green = lamp height / 256.
  const lampN = 4096,
    lampBytes = new Uint8Array(lampN * lampN * 2)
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
  // A weak pool of light on the pavement before the open shops.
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
  return { lampBytes, lampN }
}

// Compute the light atlas while the city mesh is decompressing. The same
// calculation runs inline on hosts that disable workers.
if (typeof document === 'undefined') {
  self.onmessage = ({ data }) => {
    const result = streetLampMap(data)
    self.postMessage(result, [result.lampBytes.buffer])
  }
}

async function prepareLighting(meta, includeShops) {
  const sources = { lamps: meta.lamps || [], shops: includeShops ? meta.shops || [] : [] }
  return (await backgroundTask('city/lighting.js', sources)) ?? streetLampMap(sources)
}
