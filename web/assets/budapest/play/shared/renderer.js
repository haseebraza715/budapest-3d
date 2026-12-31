// Clone the inputs so a blocked or failed worker can use the same local
// implementation. Outputs are transferred, never copied back from the worker.
function backgroundTask(url, input) {
  return new Promise((resolve) => {
    let worker
    const finish = (result) => {
      worker?.terminate()
      resolve(result)
    }
    try {
      worker = new Worker(url)
      worker.onmessage = (event) => finish(event.data)
      worker.onmessageerror = () => finish(null)
      worker.onerror = (event) => {
        event.preventDefault()
        finish(null)
      }
      worker.postMessage(input)
    } catch {
      finish(null)
    }
  })
}

// Starting shader validation during mesh decoding hides the GPU round trips.
// Keep errors with the result until startup can select the WebGL fallback.
async function compileShaders(device, ...sources) {
  if (!device) return null
  try {
    const modules = await Promise.all(sources.map(async (code) => {
      const module = device.createShaderModule({ code })
      const errors = (await module.getCompilationInfo()).messages.filter(m => m.type === 'error')
      if (errors.length) throw Error(errors.map(m => m.lineNum + ' / ' + m.message).join('\n'))
      return module
    }))
    return { modules }
  } catch (error) {
    return { error }
  }
}

async function startRenderer(canvas, assets) {
  try {
    if (assets.surfaces) {
      try {
        if (assets.shaders?.error) throw assets.shaders.error
        return await makeGPU(canvas, assets)
      } catch (error) {
        console.warn('Selecting WebGL 2', error.message)
      }
    }
    const fallback = await makeGL(canvas, assets)
    assets.device?.destroy()
    return fallback
  } finally {
    assets.day.close()
    assets.dusk.close()
    // Upload buffers are large. Renderers keep the metadata for animation.
    for (const name of ['surfaces', 'lighting', 'shaders', 'probes', 'city', 'indices', 'mapping', 'roads', 'leaves', 'art', 'signs', 'folk']) {
      if (name in assets) assets[name] = null
    }
  }
}
