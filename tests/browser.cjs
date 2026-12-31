'use strict'

const assert = require('node:assert/strict')
const { chromium } = require('playwright-core')
const cameras = require('../web/assets/budapest/wire/cameras.json')

const port = Number(process.argv[2] ?? 8000)
assert(Number.isInteger(port) && port > 0 && port <= 65535, 'Expected a local port number')
const origin = `http://127.0.0.1:${port}`

async function checkScene(page, id) {
  // The viewer displays a still until the renderer draws its first frame.
  await page.locator('iframe[data-ready], #error:not([hidden])').waitFor({ timeout: 65000 })
  assert.equal(await page.locator('#error').isVisible(), false, `Could not render ${id}`)
  const scene = page.locator('iframe[data-ready]')
  assert.equal(await scene.getAttribute('data-view'), id)
  assert.equal(await page.locator('#pictures').isVisible(), false)
  const driver = await scene.getAttribute('data-ready')
  assert.match(driver, /^(WebGL 2|WebGPU)$/)
  console.log(`${id} rendered with ${driver}`)
}

async function checkFilm(page) {
  await page.goto(origin + '/#film')
  const video = page.locator('#film')
  await video.evaluate(async (film) => {
    film.muted = true
    await film.play()
    film.pause()
    film.currentTime = 8.01 // Inside frame 240, on the Grand Stairway.
  })
  await page.waitForFunction(() => {
    const film = document.querySelector('#film')
    return !film.seeking && film.readyState >= 2
  })
  await page.locator('#jump').click()
  await checkScene(page, 'stairs')
  const pose = await page.locator('iframe').getAttribute('data-pose')
  assert.deepEqual(JSON.parse(pose), cameras[240])
  assert.equal(await page.locator('#motion').getAttribute('aria-pressed'), 'false')
  await page.selectOption('#view', 'bridge')
  await checkScene(page, 'bridge')
  await page.locator('[data-tab=film]').click()
  assert(await video.evaluate((film) => film.paused && Math.floor(film.currentTime * 30) === 240))
  console.log('Film paused, handed off frame 240 and kept its place')
}

async function checkBuilds(page) {
  await page.locator('#film').evaluate((film) => { film.currentTime = 15.1 })
  await page.locator('#compare').click()
  assert.equal(new URL(page.url()).hash, '#builds-1-1')
  for (let angle = 0; angle < 3; angle++) {
    await page.selectOption('#angle', { index: angle })
    for (let build = 0; build < 7; build++) {
      await page.locator('#stage').press(build === 0 ? 'Home' : 'ArrowRight')
      const files = await page.locator('#pictures img').evaluateAll((images) =>
        Promise.all(images.map(async (img) => {
          await img.decode()
          return img.currentSrc.split('/').pop()
        }))
      )
      const id = 3 * build + angle
      assert.deepEqual(files, [`${id}-lit.webp`, `${id}-lines.webp`])
    }
  }
  console.log('Decoded 21 matching render and wireframe pairs')
}

async function main() {
  const browser = await chromium.launch({ channel: 'chrome' })
  try {
    const page = await browser.newPage({ viewport: { width: 960, height: 600 } })
    const errors = []
    page.on('pageerror', (error) => errors.push(error.message))
    page.on('response', (res) => {
      if (res.status() >= 400) errors.push(`${res.status()} ${res.url()}`)
    })
    await page.route('**/*', (route) => {
      const url = route.request().url()
      if (new URL(url).origin === origin) return route.continue()
      errors.push(`External request: ${url}`)
      return route.abort()
    })
    await checkFilm(page)
    await checkBuilds(page)
    assert.deepEqual(errors, [])
    console.log('No uncaught errors, HTTP errors or external requests')
  } finally {
    await browser.close()
  }
}

main().catch((error) => {
  console.error(error)
  process.exitCode = 1
})
