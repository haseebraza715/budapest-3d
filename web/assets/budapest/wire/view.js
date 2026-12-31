'use strict'
const $ = (id) => document.getElementById(id)
const base = 'assets/budapest/'
const views = [
  ['dome', 'Parliament dome', 22.45],
  ['danube', 'From the Danube', 22.45],
  ['arcade', 'Riverside arcade', 22.45],
  ['hill', 'Gellért Hill', 17.6],
  ['bridge', 'Chain Bridge', 16.95],
  ['tram', 'Tram 2', 16.75],
  ['lounge', 'Upper House Lounge', 16],
  ['stairs', 'Grand Stairway', 15.35],
  ['hall', 'Dome Hall', 15.2],
  ['chamber', 'Upper House Chamber', 15.6],
  ['crown', 'Holy Crown', 13.55],
]
const versions = [
  ['First façade', '170,638'],
  ['Roof and windows', '229,174'],
  ['Recessed arches', '223,684'],
  ['Uplighting', '252,670'],
  ['Floodlights', '297,604'],
  ['Stone and copper', '475,950'],
  ['Final façade', '557,893'],
]
// The Crossing, 30 fps. Each cut starts on its first displayed frame.
// Entries are [frame, live scene, optional archive build].
const shots = [
  [0, 'dome'],
  [56, 'hill'],
  [113, 'bridge'],
  [169, 'tram'],
  [225, 'stairs'],
  [281, 'lounge'],
  [319, 'hall'],
  [356, 'chamber'],
  [394, 'crown'],
  [450, 'arcade', 1],
  [469, 'arcade', 2],
  [488, 'arcade', 3],
  [506, 'arcade', 4],
  [525, 'arcade', 5],
  [544, 'arcade', 6],
  [563, 'dome', 7],
  [619, 'dome'],
  [675, 'danube'],
]
let cameraTrack,
  entryPose = null,
  paintedFrame = -1
const tabs = [...document.querySelectorAll('nav button')]
const film = $('film'),
  control = $('control'),
  stage = $('stage'),
  hour = $('hour'),
  picker = $('view')
for (const [id, title] of views) picker.add(new Option(title, id))
const opening = location.hash.slice(1)
let mode = '',
  index = Math.max(
    0,
    views.findIndex((v) => v[0] === opening)
  ),
  child,
  timeout,
  releaseTimer
let moving = !matchMedia('(prefers-reduced-motion: reduce)').matches
const camera = () => child?.contentWindow?.pairedCamera
function vertical() {
  const { width, height } = $('screen').getBoundingClientRect()
  $('screen').classList.toggle('vertical', height > width * 0.94)
}
new ResizeObserver(vertical).observe($('screen'))
function track(input) {
  input.style.setProperty('--pc', (100 * (input.value - input.min)) / (input.max - input.min) + '%')
}
function light() {
  track(hour)
  const min = Math.round(hour.value * 60)
  $('clock').textContent = [Math.floor(min / 60), min % 60].map((n) => String(n).padStart(2, '0')).join(':')
  hour.setAttribute('aria-valuetext', $('clock').textContent)
  if (child) child.dataset.hour = hour.value
  camera()?.setLight(+hour.value)
}
function animation() {
  $('motion').textContent = moving ? 'Pause' : 'Resume'
  $('motion').setAttribute('aria-pressed', moving)
  if (child) child.dataset.moving = moving
  camera()?.animate(moving)
}
function images(id) {
  $('lit').src = base + 'wire/' + id + '-lit.webp'
  $('grid').src = base + 'wire/' + id + '-lines.webp'
}
function stop() {
  clearTimeout(releaseTimer)
  clearTimeout(timeout)
  if (child) {
    camera()?.suspend()
    child.remove()
    child = null
  }
  $('loading').hidden = true
  $('error').hidden = true
}
// Only keep the last ready renderer. A change of scene family replaces it
// immediately. Background tabs and phones release the GPU buffers sooner.
function park() {
  const view = camera()
  if (!view || !child.dataset.ready || document.hidden) return stop()
  view.suspend()
  clearTimeout(releaseTimer)
  releaseTimer = setTimeout(stop, matchMedia('(pointer: coarse)').matches ? 10000 : 30000)
}
function failed(el) {
  if (el !== child) return
  stop()
  $('error').hidden = mode !== 'live'
}
function change(i, refresh = false, pose = null) {
  clearTimeout(releaseTimer)
  entryPose = pose
  index = (i + views.length) % views.length
  const [id, , defaultHour] = views[index],
    indoors = index >= 6
  const hr = pose?.[1] ?? defaultHour
  picker.selectedIndex = index
  hour.max = indoors ? 19 : 23.5
  hour.value = hr
  if (refresh || child?.dataset.inside !== String(indoors)) stop()
  light()
  animation()
  $('hint').textContent = 'Drag to ' + (indoors ? 'look around' : 'rotate') + '. Pinch or scroll to zoom.'
  history.replaceState(null, '', '#' + id)
  if (child) {
    $('pictures').hidden = true
    child.dataset.view = id
    if (pose) child.dataset.pose = JSON.stringify(pose)
    else delete child.dataset.pose
    camera()?.select(id, hr, pose)
    return
  }
  $('pictures').hidden = false
  if (pose) {
    // Use the two halves of the paused film during engine startup.
    // This also gives a faithful fallback when a device has no WebGL.
    const still = document.createElement('canvas')
    still.width = 960
    still.height = 984
    if (film.readyState >= 2) {
      const ctx = still.getContext('2d')
      for (const [x, id] of [
        [0, 'lit'],
        [960, 'grid'],
      ]) {
        ctx.drawImage(film, x, 96, 960, 984, 0, 0, 960, 984)
        $(id).src = still.toDataURL('image/jpeg', 0.92)
      }
    } else images(index === 2 ? 19 : index === 1 ? 20 : 18)
  } else if (indoors || index > 2) {
    $('pictures').hidden = true
  } else images(index === 2 ? 19 : index === 1 ? 20 : 18)
  $('loading').hidden = false
  const el = document.createElement('iframe')
  child = el
  el.tabIndex = -1
  el.title = 'Linked 3D views of Budapest'
  Object.assign(el.dataset, {
    paired: '1',
    inside: String(indoors),
    moving: String(moving),
    hour: String(hr),
    view: id,
  })
  if (pose) el.dataset.pose = JSON.stringify(pose)
  el.addEventListener('scene-ready', () => {
    if (el !== child) return
    clearTimeout(timeout)
    $('loading').hidden = true
    $('pictures').hidden = true
  })
  el.addEventListener('scene-failed', () => failed(el))
  el.addEventListener('error', () => failed(el))
  timeout = setTimeout(() => failed(el), 60000)
  el.src =
    base +
    'play/' +
    (indoors
      ? 'house/Walk.html?paired=1&room=' +
        (id === 'crown' || id === 'hall' ? 'dome' : id) +
        '&locked=1&clean=1'
      : 'city.html?paired=1')
  $('mount').append(el)
}
function updateBuild() {
  const k = stage.value - 1
  const [label, count] = versions[k]
  track(stage)
  images(3 * k + $('angle').selectedIndex)
  $('change').textContent = k + 1 + ' / 7  ·  ' + label
  stage.setAttribute('aria-valuetext', $('change').textContent)
  $('builds').querySelector('.prev').disabled = k === 0
  $('builds').querySelector('.next').disabled = k === 6
  $('hint').textContent = count + ' triangles. Drag through seven builds from one camera.'
  history.replaceState(null, '', '#builds-' + (k + 1) + '-' + $('angle').selectedIndex)
}
function show(next, pose = null) {
  if (next === mode) return
  if (next !== 'film') film.pause()
  $('compare').hidden = true
  if (mode === 'live') park()
  $('mount').hidden = next !== 'live'
  mode = next
  document.body.dataset.mode = mode
  for (const tab of tabs) tab.setAttribute('aria-pressed', tab.dataset.tab === mode)
  for (const n of ['labels', 'pictures']) $(n).hidden = mode === 'film'
  film.hidden = $('soundtrack').hidden = mode !== 'film'
  $('live').hidden = control.hidden = mode !== 'live'
  $('builds').hidden = mode !== 'builds'
  if (mode === 'live') change(index, false, pose)
  if (mode === 'builds') {
    updateBuild()
    const angle = $('angle').selectedIndex
    for (let i = 0; i < 7; i++)
      for (const p of ['lit', 'lines']) {
        const img = new Image()
        img.src = base + 'wire/' + (i * 3 + angle) + '-' + p + '.webp'
      }
  }
  if (mode === 'film') {
    if (!film.getAttribute('src')) film.src = base + 'wire/crossing.mp4'
    readTrack()
    jumpLabel()
    history.replaceState(null, '', '#film')
  }
  vertical()
}
for (const btn of tabs) btn.onclick = () => show(btn.dataset.tab)
picker.onchange = () => change(picker.selectedIndex)
hour.oninput = light
$('motion').onclick = () => {
  moving = !moving
  animation()
}
$('reset').onclick = () => change(index, false, entryPose)
$('retry').onclick = () => change(index, true, entryPose)
$('go-stages').onclick = () => show('builds')
stage.oninput = $('angle').onchange = updateBuild
// The camera archive contains one pose per frame, including accelerated shots.
function readTrack() {
  if (!cameraTrack)
    cameraTrack = fetch(base + 'wire/cameras.json')
      .then((res) => {
        if (!res.ok) throw Error('Missing camera data')
        return res.json()
      })
      .catch(() => {
        cameraTrack = null
        return null
      })
  return cameraTrack
}
function filmFrame() {
  const n = Math.min(734, Math.floor(film.currentTime * 30 + 0.00001))
  return paintedFrame >= 0 && Math.abs(n - paintedFrame) <= 1 ? paintedFrame : n
}
function shotAt(n) {
  for (let i = shots.length - 1; i >= 0; i--) if (n >= shots[i][0]) return shots[i]
  return shots[0]
}
function jumpLabel() {
  if (mode !== 'film') return
  const [, id, build] = shotAt(filmFrame())
  const name = views.find((view) => view[0] === id)[1]
  const archived = build && build < 7
  $('jump').textContent = archived ? 'Explore final model →' : 'Explore this view →'
  $('compare').hidden = !build
  if (build) $('compare').textContent = 'Compare build ' + build + ' of 7 →'
  $('hint').textContent = build
    ? 'Parliament façade.'
    : film.paused && film.currentTime > 0
      ? name + ' · Take over the camera.'
      : 'Pause anywhere to explore that shot.'
}
if (film.requestVideoFrameCallback) {
  const painted = (_, meta) => {
    paintedFrame = Math.round(meta.mediaTime * 30)
    film.requestVideoFrameCallback(painted)
  }
  film.requestVideoFrameCallback(painted)
}
film.onseeking = () => {
  paintedFrame = -1
}
film.ontimeupdate = film.onseeked = film.onpause = film.onplay = jumpLabel
$('compare').onclick = () => {
  film.pause()
  const [, id, build] = shotAt(filmFrame())
  if (!build) return
  index = views.findIndex((v) => v[0] === id)
  stage.value = build
  $('angle').selectedIndex = id === 'arcade' ? 1 : 0
  show('builds')
  stage.focus({ preventScroll: true })
}
$('jump').onclick = async () => {
  film.pause()
  const n = filmFrame()
  const rows = await readTrack()
  if (mode !== 'film' || !film.paused || Math.abs(n - filmFrame()) > 1) return
  if (!rows?.[n]) {
    $('hint').textContent = 'Camera data couldn’t load. Tap Explore to retry.'
    return
  }
  const [, id] = shotAt(n)
  index = views.findIndex((v) => v[0] === id)
  moving = false
  show('live', rows[n])
  control.focus({ preventScroll: true })
}
for (const direction of ['prev', 'next']) {
  const n = direction === 'prev' ? -1 : 1
  $('live').querySelector('.' + direction).onclick = () => change(index + n)
  $('builds').querySelector('.' + direction).onclick = () => {
    stage.value = +stage.value + n
    updateBuild()
  }
}
const points = new Map()
function spacing() {
  const [a, b] = [...points.values()]
  return Math.hypot(a[0] - b[0], a[1] - b[1]) || 1
}
control.onpointerdown = (e) => {
  if (e.button !== 0) return
  control.setPointerCapture(e.pointerId)
  points.set(e.pointerId, [e.clientX, e.clientY])
}
control.onpointermove = (e) => {
  const last = points.get(e.pointerId)
  if (!last) return
  const distance = points.size === 2 ? spacing() : 0
  points.set(e.pointerId, [e.clientX, e.clientY])
  if (distance) camera()?.look(0, 0, distance / spacing())
  else {
    const rate = 1.5 / Math.min(control.clientWidth, control.clientHeight)
    camera()?.look((last[0] - e.clientX) * rate, (e.clientY - last[1]) * rate, 1)
  }
}
control.onlostpointercapture =
  control.onpointercancel =
  control.onpointerup =
    (e) => points.delete(e.pointerId)
control.addEventListener(
  'wheel',
  (e) => {
    if (!camera()) return
    e.preventDefault()
    camera().look(0, 0, Math.exp(Math.max(-0.25, Math.min(0.25, e.deltaY * (e.ctrlKey ? 0.012 : 0.0016)))))
  },
  { passive: false }
)
control.onkeydown = (e) => {
  const move = {
    ArrowRight: [0.08, 0, 1],
    ArrowLeft: [-0.08, 0, 1],
    ArrowUp: [0, 0.06, 1],
    ArrowDown: [0, -0.06, 1],
    '+': [0, 0, 0.9],
    '=': [0, 0, 0.9],
    '-': [0, 0, 1.1],
  }[e.key]
  if (move) {
    e.preventDefault()
    camera()?.look(...move)
  }
  if (e.key.toLowerCase() === 'r') $('reset').click()
}
control.ondblclick = () => $('reset').click()
document.addEventListener('visibilitychange', () => {
  if (document.hidden) {
    film.pause()
    if (mode !== 'live') stop()
  }
})
window.addEventListener('pagehide', () => {
  film.pause()
  stop()
})
window.addEventListener('pageshow', (e) => {
  if (e.persisted && mode === 'live') change(index, true, entryPose)
})
const match = opening.match(/^builds-([1-7])-([0-2])$/)
if (match) {
  stage.value = match[1]
  $('angle').selectedIndex = +match[2]
}
show(opening === 'film' ? 'film' : match || opening === 'builds' ? 'builds' : 'live')
