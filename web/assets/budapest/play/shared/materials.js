// Start surface downloads alongside the mesh. The WebGL renderer is procedural.
async function surfaceImages(device) {
  if (!device) return null
  const files = Array.from({ length: 24 }, async (_, i) =>
    createImageBitmap(new Blob([await assetBytes('map' + i)], { type: 'image/jpeg' }), {
      colorSpaceConversion: 'none',
    })
  )
  const images = await Promise.allSettled(files)
  if (images.some((image) => image.status === 'rejected')) {
    for (const image of images) image.value?.close()
    return null
  }
  return images.map((image) => image.value)
}

// Decoding restores the rasteriser's exact RGBA8 bytes. Each row is
// independently predicted from its previous RGB pixel.
function readPlate(data, j) {
  const row = 512 * 3
  let b = j * 512 * row
  const a = new Uint8ClampedArray(512 * 512 * 4)
  for (let y = 0, i = 0; y < 512; y++) {
    let r = 0,
      g = 0,
      blue = 0
    for (let x = 0; x < 512; x++) {
      r = (r + data[b++]) & 255
      g = (g + data[b++]) & 255
      blue = (blue + data[b++]) & 255
      a[i++] = r
      a[i++] = g
      a[i++] = blue
      a[i++] = 255
    }
  }
  return a
}

// Each colour/normal pair needs exactly the same white balance and
// integer mip rounding in the worker and the low-memory path.
const materialScript = typeof document === 'undefined' ? null : document.currentScript.src
const textureSize = 512
const mipCount = 8

function buildLayers({ images, art }, emit) {
  const N = textureSize
  const count = images.length + (art ? art.length / (3 * N * N) : 0)
  const c = materialScript ? document.createElement('canvas') : new OffscreenCanvas(N, N)
  c.width = c.height = N
  const ctx = c.getContext('2d', { willReadFrequently: true })
  for (let layer = 0; layer < count; layer++) {
    let raw
    if (layer >= 24) raw = readPlate(art, layer - 24)
    else {
      const img = images[layer]
      ctx.drawImage(img, 0, 0, N, N)
      img.close()
      raw = ctx.getImageData(0, 0, N, N).data
    }
    if (layer < 24 ? layer % 2 === 0 : [12, 14, 17].includes(layer - 24)) {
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
    for (let m = 0; m < mipCount; m++) {
      emit(layer, m, src)
      if (m === mipCount - 1) break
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
}

if (!materialScript) {
  self.onmessage = ({ data }) => {
    const layers = []
    buildLayers(data, (layer, level, pixels) => layers.push(pixels))
    self.postMessage(layers, layers.map((pixels) => pixels.buffer))
  }
}

async function prepareMaterials(device, artData = null) {
  if (!device) return null
  const [images, art] = await Promise.all([surfaceImages(device), artData])
  if (!images) return null
  try {
    const input = { images, art }
    // On small devices, upload one layer at a time to limit peak memory.
    const layers = !handset && typeof OffscreenCanvas !== 'undefined'
      ? await backgroundTask(materialScript, input)
      : null
    const count = images.length + (art ? art.length / (3 * textureSize * textureSize) : 0)
    const texture = device.createTexture({
      size: [textureSize, textureSize, count],
      format: 'rgba8unorm',
      usage: GPUTextureUsage.COPY_DST | GPUTextureUsage.TEXTURE_BINDING,
      mipLevelCount: mipCount,
    })
    function upload(layer, level, pixels) {
      const size = textureSize >> level
      device.queue.writeTexture(
        { texture, mipLevel: level, origin: [0, 0, layer] },
        pixels, { bytesPerRow: 4 * size }, [size, size, 1]
      )
    }
    if (layers) {
      for (let i = 0; i < layers.length; i++) upload(Math.floor(i / mipCount), i % mipCount, layers[i])
    } else buildLayers(input, upload)
    return texture.createView({ dimension: '2d-array' })
  } catch (error) {
    console.warn('Material preparation failed', error.message)
    return null
  } finally {
    for (const img of images) img.close()
  }
}
