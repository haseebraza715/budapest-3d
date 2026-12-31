'use strict'

const assert = require('node:assert/strict')
const { chromium } = require('playwright-core')
const port = Number(process.argv[2] ?? 8000)
assert(Number.isInteger(port) && port > 0 && port <= 65535, 'Expected a local port number')
const origin = 'http://127.0.0.1:' + port
const firstOnly = process.argv.includes('--first')
const options = { viewport: { width: 1100, height: 720 }, reducedMotion: 'reduce' }

async function freshPage(browser, errors) {
  const page = await browser.newPage(options)
  page.on('pageerror', (e) => errors.push(e.message))
  page.on('console', (m) => {
    if (m.type() === 'error') errors.push(m.text())
  })
  page.on('response', (r) => {
    if (r.status() >= 400) errors.push(r.status() + ' ' + r.url())
  })
  return page
}

function resourceBytes() {
  return performance.getEntriesByType('resource').reduce((n, r) => n + r.encodedBodySize, 0)
}

// Direct city loads have no wireframe. Observe WebGPU submissions after
// startup so uploads and texture preparation do not count as a visible draw.
async function measureCity(browser, errors, suffix) {
  const page = await freshPage(browser, errors)
  await page.addInitScript(() => {
    if (!window.GPUQueue) return
    const submit = GPUQueue.prototype.submit
    GPUQueue.prototype.submit = function (commands) {
      submit.call(this, commands)
      if (!document.body?.dataset.driver || window.submitted) return
      window.submitted = true
      requestAnimationFrame(() => {
        window.drawMs = Math.round(performance.now())
      })
    }
  })
  await page.goto(origin + '/assets/budapest/play/city.html' + suffix)
  await page.waitForFunction(() => window.drawMs || document.body.dataset.driver === 'WebGL 2', null, {
    timeout: 65000,
  })
  const result = await page.evaluate(() => ({
    ms: window.drawMs,
    engine: document.body.dataset.driver,
    size: [document.querySelector('#city').width, document.querySelector('#city').height],
  }))
  assert.equal(result.engine, 'WebGPU', 'Direct city timings require WebGPU')
  await page.waitForTimeout(500)
  result.bytes = await page.evaluate(resourceBytes)
  await page.close()
  return result
}

// The wire canvas clears once per paired draw, after the shaded pass. Count
// actual draws so an already loaded iframe cannot satisfy a new measurement.
function observeDraws() {
  if (window === top) return
  const clear = WebGL2RenderingContext.prototype.clear
  WebGL2RenderingContext.prototype.clear = function (mask) {
    clear.call(this, mask)
    if (this.canvas.id !== 'edges') return
    const sample = parent.sample
    if (!sample || sample.startedDrawing) return
    sample.startedDrawing = true
    const host = frameElement
    requestAnimationFrame(() => {
      if (parent.sample !== sample || !host.dataset.ready || !host.getBoundingClientRect().width) return
      sample.result = {
        ms: Math.round(parent.performance.now() - sample.start),
        view: host.dataset.view,
        engine: host.dataset.ready,
        size: [this.canvas.width, this.canvas.height],
        pose: JSON.parse(host.dataset.pose),
      }
    })
  }
}

async function measure(page, seconds, track, first) {
  await page.evaluate((s) => {
    document.querySelector('#film').currentTime = s
  }, seconds)
  await page.waitForFunction(() => {
    const video = document.querySelector('#film')
    return !video.seeking && video.readyState >= 2
  })
  await page.evaluate(() => {
    window.sample = { start: performance.now() }
    document.querySelector('#jump').click()
  })
  await page.waitForFunction(() => window.sample.result || !document.querySelector('#error').hidden, null, {
    timeout: 65000,
  })
  const result = await page.evaluate(() => window.sample.result)
  assert(result, '3D handoff failed')
  const { pose, ...timing } = result
  assert.deepEqual(pose, track[Math.floor(seconds * 30 + 0.00001)])
  if (first) {
    // Collect resource sizes and deferred GPU validation errors outside the timer.
    await page.waitForTimeout(500)
    const scene = page.frames().find((frame) => frame.parentFrame())
    timing.bytes = await scene.evaluate(resourceBytes)
  }
  await page.evaluate(() => {
    window.sample = null
    document.querySelector('[data-tab=film]').click()
  })
  await page.waitForFunction(() => document.body.dataset.mode === 'film')
  return timing
}

async function run() {
  const browser = await chromium.launch({ channel: 'chrome' })
  try {
    const errors = []
    const shots = {
      city: [0.6, 2.6, 4.2, 6.1, 0.6, 2.6],
      parliament: [8.01, 10.1, 11.6, 12.35, 13.7, 8.01],
    }
    const results = {}
    for (const [region, times] of Object.entries(shots)) {
      const page = await freshPage(browser, errors)
      await page.addInitScript(observeDraws)
      await page.goto(origin + '/#film')
      await page.evaluate(async () => {
        const video = document.querySelector('#film')
        video.muted = true
        await video.play()
        video.pause()
      })
      const track = await page.evaluate(() =>
        fetch('assets/budapest/wire/cameras.json').then((r) => r.json())
      )
      const rows = []
      for (const seconds of times) {
        rows.push(await measure(page, seconds, track, !rows.length))
        if (firstOnly) break
      }
      await page.close()
      const returns = rows
        .slice(1)
        .map((r) => r.ms)
        .sort((a, b) => a - b)
      results[region] = firstOnly ? rows[0] : { firstMs: rows[0].ms, medianReturnMs: returns[2], rows }
    }
    if (firstOnly) {
      results.direct = await measureCity(browser, errors, '')
      results.full = await measureCity(browser, errors, '?mesh=full')
    }
    assert.deepEqual(errors, [])
    console.log(JSON.stringify({ chrome: browser.version(), results }, null, 2))
  } finally {
    await browser.close()
  }
}
run().catch((e) => {
  console.error(e)
  process.exitCode = 1
})
