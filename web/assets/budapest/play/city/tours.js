// The same C++ camera path drives the native player and this small sample table.
// A hard cut never blends across locations. Only the current shot is interpolated.
const film = { kind: 'city', on: false, paused: false, seconds: 0, at: -1, bank: 0, silent: false },
  duration = reel.frames.length / reel.fps
const stopsBySite = [4, 0, 1, 2, 5, 4, 15, 0, 3, 6, 10, 11, 8, 9, 18, 38, 19, 7, 12, 12, 12, 4, 33, 8]
let score = null,
  ride = -1
function region(label) {
  $('region').textContent = label
  $('prev').title = names[(place + names.length - 1) % names.length]
  $('next').title = names[(place + 1) % names.length]
  const n = $('loc'),
    len = n.textContent.length
  n.classList.toggle('long', len > 13)
  n.classList.toggle('wide', len > 23)
}
function labelView(title, area) {
  $('loc').textContent = title
  region(area)
}
function onTrack() {
  icon($('music'), film.silent ? 'mute' : 'sound')
  $('music').setAttribute('aria-label', film.silent ? 'Turn on film score' : 'Mute film score')
  $('music').title = $('music').getAttribute('aria-label') + ' (M)'
}
// Single continuous take from the Buda side. Local x points downriver,
// local z points out from the river façade, and water is at world y=0.
const passageDuration = 15
function riverlightPose(seconds, aspect = 16 / 9) {
  const u = Math.min(1, Math.max(0, seconds / passageDuration))
  const smooth = (x) => x * x * (3 - 2 * x)
  const finish = smooth(Math.max(0, (u - 0.365) / 0.635))
  const glide = 0.36 * u + 0.64 * smooth(u)
  const push = 0.22 * smooth(u) + 0.78 * finish
  const a = -Math.PI / 2 - 0.1114,
    ca = Math.cos(a),
    sa = Math.sin(a)
  const site = (x, h, z) => [175 + ca * x + sa * z, 10.15 + h, -900.5 + ca * z - sa * x]
  const high = Math.max(0, Math.min(1, (1.1 - aspect) / 0.58))
  const eye = site(-19 - 26.5 * glide, 0.48 + 0.34 * glide, 410 - 7 * glide)
  const aim = site(0.8 * (1 - glide), 18.1 + 37.15 * push, 14)
  const fov = 31.6 - 18.25 * push
  const composition = 1.55 + (1.22 - 0.48 * push - 1.55) * high
  const craft = site(
    -66 + 7 * seconds,
    -10.15 + 0.029 * Math.sin(1.36 * seconds + 0.41) + 0.012 * Math.cos(2.54 * seconds),
    300
  )
  return { eye, aim, fov, composition, craft, yaw: -0.1114, clock: 35.7 + seconds }
}

// An inspection camera rides parallel to the hull, without inheriting its roll.
// Each target uses boat metres, a horizontal span and a fixed eye position.
const crossingLenses = {
  deck: ['Upper deck', -2.46, 5.39, -7.96, 4.94, 6.05, 10.85],
  rail: ['Open deck', -3.19, 5.51, 4.65, 4.5, 3.58, -1.04],
  bow: ['Bow', -2.92, 5.61, 10.97, 4.72, 3.61, 4.12],
  cabin: ['Saloon', -2.48, 2.79, 0.31, 5.78, 3.31, 1.6],
  table: ['Window seat', -2.48, 2.81, 0.31, 3.48, 3.51, -0.69],
  broadside: ['Riverboat', -2.08, 4.05, -3.11, 18.6, 4.44, 2.83],
}
function deckView(take, shot) {
  if (!Object.hasOwn(crossingLenses, shot)) return take
  const [, x, y, z, span, h, slip] = crossingLenses[shot]
  const c = Math.cos(take.yaw),
    s = Math.sin(take.yaw)
  const local = (a, b, w) => [take.craft[0] + c * a + s * w, take.craft[1] + b, take.craft[2] + c * w - s * a]
  const eye = local(x - 34, h, z + slip)
  const aim = local(x, y, z)
  const len = Math.hypot(34, h - y, slip)
  const fov = (Math.atan((span * 9) / 32 / len) * 360) / Math.PI
  return { ...take, eye, aim, fov, composition: 1.37 }
}

const tracks = new Map()
function isCrossing() {
  return film.on && film.kind === 'parliament'
}
function syncPlayback() {
  if (!film.on || document.hidden || film.paused) {
    score?.pause()
    return
  }
  const key = 'crossingTrack'
  if (!tracks.has(key)) {
    const clip = new Audio('data/crossing-962b01f908d2d8.m4a')
    clip.loop = true
    tracks.set(key, clip)
  }
  const clip = tracks.get(key)
  if (score !== clip) {
    score?.pause()
    score = clip
  }
  clip.muted = film.silent
  clip.volume = isCrossing() ? 0.93 : 0.84
  clip.currentTime = film.seconds % passageDuration
  clip.play().catch((e) => {
    if (score !== clip || film.paused || !film.on || e.name === 'AbortError') return
    film.silent = true
    clip.muted = true
    onTrack()
    if (e.name === 'NotAllowedError') {
      notice('Tap the speaker for sound')
      clip.play().catch(() => {})
    } else notice('This browser could not play the soundtrack')
  })
}
function playhead(length) {
  $('position').textContent = '0:' + String(Math.floor(film.seconds)).padStart(2, '0')
  $('seek').value = film.seconds
  $('seek').style.setProperty('--progress', (100 * film.seconds) / length + '%')
}
function sampleCrossing() {
  const aspect = city.width / city.height
  const take = deckView(riverlightPose(film.seconds, aspect), film.lens)
  if (film.at !== 0) {
    film.at = place = 0
    $('places').selectedIndex = 0
    $('chapter').textContent = film.lens ? crossingLenses[film.lens][0] : 'Parliament at night'
    labelView('Parliament', 'Danube · Buda bank')
  }
  time = take.clock
  hour = 22.43
  film.bank = 0
  mapCamera = [0, take.eye, take.aim, take.fov, take.composition]
  playhead(passageDuration)
}

function toggleMusic() {
  film.silent = !film.silent
  if (score) score.muted = film.silent
  if (!film.silent && !film.paused && (!score || score.paused)) syncPlayback()
  onTrack()
}
function toggleFilmPause() {
  film.paused = !film.paused
  icon($('hold'), film.paused ? 'play' : 'pause')
  $('hold').setAttribute('aria-label', film.paused ? 'Resume film' : 'Pause film')
  $('hold').title = (film.paused ? 'Resume' : 'Pause') + ' (Space)'
  syncPlayback()
}
function sampleFilm() {
  if (isCrossing()) {
    sampleCrossing()
    return
  }
  const n = clamp(film.seconds * reel.fps, 0, reel.frames.length - 0.0001)
  let k = 0
  while (k + 1 < reel.cues.length && reel.cues[k + 1][0] <= n) k++
  const [first, site, name] = reel.cues[k],
    i = Math.floor(n),
    next = i + 1
  const a = reel.frames[i],
    b = next === reel.cues[k + 1]?.[0] ? a : reel.frames[next % reel.frames.length]
  const p = a.map((v, j) => mix(v, b[j], n - i))
  if (film.at !== k) {
    film.at = k
    place = stopsBySite[site]
    $('places').selectedIndex = place
    $('chapter').textContent = name
    labelView(name, district[place])
  }
  time = p[0]
  hour = p[1]
  film.bank = p[9]
  mapCamera = [0, p.slice(2, 5), p.slice(5, 8), p[8], 1.38]
  $('position').textContent = '0:' + String(Math.floor(film.seconds)).padStart(2, '0')
  $('seek').value = film.seconds
  $('seek').style.setProperty('--progress', (100 * film.seconds) / duration + '%')
}
function runFilm(dt) {
  if (!film.paused) {
    // Only The Crossing matches the length of the looping score.
    const pos =
      isCrossing() && score && !score.paused && score.readyState >= 2 ? score.currentTime : film.seconds + dt
    film.seconds = pos % (isCrossing() ? passageDuration : duration)
  }
  sampleFilm()
}
function startFilm(crossing = !$('pestViews').hidden, autoplay = false) {
  if (photo || film.on) return
  tour(false)
  cycle(false)
  hide(false)
  reset()
  ride = surveyIndex = -1
  $('local').checked = false
  $('weather').value = 'clear'
  wind = [...modes.clear]
  $('season').value = '1'
  season = 1
  $('ramparts').hidden = true
  root.classList.add('filming')
  $('player').hidden = false
  $('pestViews').hidden = true
  const lens = query.get('shot') || location.hash.slice(1).replace(/^parliament-/, '')
  film.lens = crossing && Object.hasOwn(crossingLenses, lens) ? lens : null
  Object.assign(film, {
    on: true,
    kind: crossing ? 'parliament' : 'city',
    paused: true,
    at: -1,
    seconds: 0,
    silent: autoplay,
  })
  score = null
  $('seek').max = (crossing ? passageDuration : duration) - 0.01
  $('player').setAttribute('aria-label', crossing ? 'Parliament at night playback' : 'Blue Hour playback')
  document.querySelector('#now span').textContent = crossing ? 'DANUBE  /  0:15' : 'BLUE HOUR'
  if (!muted) audio.enable(false)
  sampleFilm()
  onTrack()
  toggleFilmPause()
  city.focus({ preventScroll: true })
}
function releaseMotion(returnToView = true) {
  ride = -1
  $('ramparts').hidden = true
  $('pestViews').hidden = true
  for (const b of $$('#tramShortcuts button')) b.setAttribute('aria-pressed', 'false')
  if (!film.on) return
  const crossing = isCrossing()
  film.on = false
  film.paused = false
  film.bank = 0
  lastChange = time
  fpsStart = frames = 0
  syncPlayback()
  if (!muted) audio.enable(true)
  $('player').hidden = true
  root.classList.remove('filming')
  awake()
  if (crossing && returnToView) {
    $('pestViews').hidden = false
    for (const b of $$('#pestViews button')) b.setAttribute('aria-pressed', 'false')
  }
  stampTrack(true)
  hide(false)
  $('grid')
    .querySelectorAll('button')
    .forEach((b) => b.setAttribute('aria-current', 'false'))
}
function toggleFilm() {
  if (film.on) releaseMotion()
  else startFilm()
}
function filmControls() {
  $('movie').onclick = () => startFilm(true)
  $('leave').onclick = () => releaseMotion()
  $('hold').onclick = toggleFilmPause
  $('music').onclick = toggleMusic
  $('seek').oninput = (e) => {
    film.seconds = +e.target.value
    if (score) score.currentTime = film.seconds % passageDuration
    sampleFilm()
  }
  document.addEventListener('visibilitychange', () => {
    if (film.on) syncPlayback()
  })
}
// The moving cameras use the same vehicle transforms as the renderer. Club
// and hill views use the film's camera while city time continues to run.
const excursions = [
  ['Tram 2', 'Pest · Riverside', 4, '23', 7, 15.3, 17.52],
  ['Trams 4 & 6', 'Margaret Bridge', 12, '63', 15, 5.8, 17.65],
  ['Danube cruise', 'On the river', 15, '78', 0, 46, 19.56],
  ['Castle Funicular', 'Buda · District I', 7, '38', -1, 2, 9.57],
  ['A38 roof terrace', 'Buda · District XI', 18, '93', -1, 8.25, 20.8],
  ['Szimpla Kert', 'Pest · District VII', 19, '98', -1, 3, 20.8],
  ['A38 Hajó', 'Buda · District XI', 17, '88', -1, 7, 19.95],
]
let railLine = 1
function rideCamera(a) {
  const [name, area, k, thumb, actor] = excursions[ride]
  const c = reel.frames[Math.floor((reel.cues[k][0] + reel.cues[k + 1][0]) / 2)]
  if (actor < 0) return [0, c.slice(2, 5), c.slice(5, 8), c[8]]
  const onTram = ride === 0 || ride === 1
  const car = onTram ? onRails(railLine, railPosition(railLine, time)) : a[actor]
  const { pos, yaw: y } = car
  const wobble = sin((time - lastChange) * 0.14)
  const local = (x, h, z) => [pos[0] + x * cos(y) + z * sin(y), pos[1] + h, pos[2] + z * cos(y) - x * sin(y)]
  if (onTram) {
    // A wide chase lens over open water would put the camera through
    // apartment walls in Pest. Retract the arm before either abutment.
    const [x, , z] = pos,
      short = ride === 0
    const smooth = (v) => {
      const q = clamp(v, 0, 1)
      return q * q * (3 - 2 * q)
    }
    const quay = smooth((z + 797) / 178) * smooth((690 - z) / 198)
    const margit = z < -1350 ? smooth((346 - Math.abs(x - 4)) / 105) : 0
    const petofi = z > 1880 ? smooth((221 - Math.hypot(x - 1444, z - 2233)) / 92) : 0
    const water = short ? quay : Math.max(margit, petofi)
    const p = meta.services[railLine].path,
      u = railPosition(railLine, time)[3]
    const offset = short ? 22 : 40,
      front = railSample(p, 3, u + offset),
      rear = railSample(p, 3, u - (short ? 12 : 22))
    const after = railSample(p, 3, u + offset + 6),
      before = railSample(p, 3, u + offset - 6)
    const missing = Math.max(0, u + offset - p[p.length - 1][3])
    const dir =
      missing > 0
        ? Math.atan2(front[0] - before[0], front[2] - before[2])
        : Math.atan2(after[0] - before[0], after[2] - before[2])
    // The rail centreline ends under the train midpoint. Hold a cab
    // view through the dwell instead of collapsing onto its roof.
    const end = missing > 0 ? smooth(missing / offset) : 0
    const curve = smooth((Math.abs(sin(dir - car.along)) - 0.055) / 0.57) * (1 - end)
    const lateral = (short ? 6.7 : -8.5) * (1 - 0.66 * curve)
    const grade = Math.max(pos[1], front[1])
    const streetEye = [
      front[0] + lateral * cos(dir) + missing * sin(dir),
      grade + (short ? 4.85 : 7.8) + 6.1 * curve,
      front[2] - lateral * sin(dir) + missing * cos(dir),
    ]
    const streetAim = pos.map((q, i) => mix(q, front[i], 0.32) + 0.065 * (rear[i] - q))
    streetAim[0] += 0.32 * missing * sin(dir)
    streetAim[2] += 0.32 * missing * cos(dir)
    streetAim[1] += 1.84
    const wideEye = short
      ? local(13.9 + 2 * wobble, 3.42, 25.9)
      : local(52, 7.4 + 2 * wobble, 26 + 3 * wobble)
    const wideAim = short ? local(0, 1.8, 3.3) : local(10.3, 1.87, 0)
    const blend = (a, b) => a.map((v, i) => mix(v, b[i], water))
    const fov = mix(37 + curve * 9, short ? 33 : 29, water)
    return [0, blend(streetEye, wideEye), blend(streetAim, wideAim), fov]
  }
  return [0, local(-27 + 4 * wobble, 8, -42), local(0, 4.1, 2), 39]
}
function rideTram(number, stopXY) {
  if (photo) photoMode(false)
  const line = number === 2 ? 1 : number === 4 ? 3 : 5
  railLine = line
  let [t, h] = number === 2 ? [15.3, 16.73] : number === 4 ? [6.4, 16.46] : [6.7, 9.66]
  const r = meta.services[line]
  if (stopXY) {
    let best = Infinity
    for (let i = 0; i < r.stops.length; i++) {
      let p = r.path[r.stops[i]],
        d = Math.hypot(p[0] - stopXY[0], p[2] - stopXY[1])
      if (d < best) {
        best = d
        t = (p[4] - r.epoch + (i === 0 ? 5 : -7) + r.period) % r.period
      }
    }
  }
  setView(number === 2 ? 5 : 8)
  ride = number === 2 ? 0 : 1
  time = lastChange = t
  setHour(h)
  $('weather').value = 'clear'
  labelView('Tram ' + number, ['', 'Jászai Mari tér', '', 'Újbuda-központ', '', 'Széll Kálmán tér'][line])
  mapCamera = rideCamera(poses(time))
  $('grid')
    .querySelectorAll('button')
    .forEach((b) => b.setAttribute('aria-current', 'false'))
  for (const b of $$('#tramShortcuts button'))
    b.setAttribute('aria-pressed', String(+b.dataset.ride === number))
  hide(false)
  awake()
}
function excursion(i) {
  if (i === 0 || i === 1) {
    rideTram(i === 0 ? 2 : 4)
    return
  }
  const [name, area, k, thumb, actor, t, h] = excursions[i]
  setView(stopsBySite[reel.cues[k][1]])
  ride = i
  time = lastChange = t
  setHour(h)
  $('weather').value = 'clear'
  labelView(name, area)
  mapCamera = rideCamera(poses(time))
  $('grid')
    .querySelectorAll('button')
    .forEach((b) => b.setAttribute('aria-current', 'false'))
}
const rampartViews = {
  river: [[146, 17, 55], [6, 8, -4], 46, 8.63],
  north: [[73, 21, -161], [9, 8.5, -43], 37.5, 8.24],
  south: [[64, 16, 143], [7, 6.5, 32], 35.5, 9.85],
  court: [[-55, 12, 89], [1, 4, 18], 43, 15.52],
  steps: [[58, -9, 1], [9, 4, 1], 42, 8.79],
}
function rampartAngle(key, light = true) {
  if (!Object.hasOwn(rampartViews, key)) key = 'river'
  const [eye, aim, fov, h] = rampartViews[key]
  const hill = ([x, y, z]) => [
    -697 + (x + 65) * cos(0.44) + (z - 4) * sin(0.44),
    59 + y,
    -337.79 + (z - 4) * cos(0.44) - (x + 65) * sin(0.44),
  ]
  reset()
  mapCamera = [18, hill(eye), hill(aim), fov]
  if (light) setHour(h)
  for (const b of $$('#ramparts button')) b.setAttribute('aria-pressed', String(key === b.dataset.angle))
}
// The river view is a measured composition. Dragging or zooming keeps
// the same point of interest. Roll eases off as the camera moves away.
const pestStudy = {
  eye: [-32, 0.2, 409],
  aim: [0.2, 24.5, 14],
  fov: 30.2,
  roll: 0.016,
  clock: 35.7,
  hour: 22.43,
}
const pestAngles = {
  wide: {
    label: 'River',
  },
  arcade: {
    fov: 5.9,
    aim: [0, 17.45, 52],
    eye: [4, 1, 409],
    roll: 0,
    label: 'Arcade',
  },
  column: {
    fov: 2.45,
    aim: [3, 13.8, 52],
    eye: [-24, 1, 409],
    roll: 0,
    label: 'Stone',
  },
  wing: {
    fov: 5.3,
    aim: [-63, 17, 38],
    eye: [-32, 1, 409],
    roll: 0,
    label: 'Wing',
  },
  dome: {
    fov: 12.1,
    aim: [0, 57, 14],
    eye: [4, 1, 409],
    roll: 0,
    label: 'Dome',
  },
  lantern: {
    fov: 6.5,
    aim: [0, 64.5, 14],
    eye: [4, 1, 409],
    roll: 0,
    label: 'Crown',
  },
  spire: {
    fov: 4.68,
    aim: [22.55, 44, 49],
    roll: 0,
    label: 'Spire',
  },
  raking: {
    fov: 7.1,
    aim: [0, 27, 52],
    eye: [278, 43, 230],
    roll: 0,
    label: 'South',
  },
}
function showParliamentNight(key = 'wide') {
  const a = -pi / 2 - 0.1114
  const site = ([x, y, z]) => [175 + cos(a) * x + sin(a) * z, 10.15 + y, -900.5 + cos(a) * z - sin(a) * x]
  if (!Object.hasOwn(pestAngles, key)) key = 'wide'
  const lens = { ...pestStudy, ...pestAngles[key] }
  tour(false)
  scene(0)
  mapCamera = [0, site(lens.eye), site(lens.aim), lens.fov, 1.63, lens.roll]
  time = lastChange = lens.clock
  setHour(lens.hour)
  $('weather').value = 'clear'
  wind = [...modes.clear]
  labelView('Parliament', key === 'wide' ? 'Danube · Buda bank' : 'River front · ' + lens.label)
  $('pestViews').hidden = false
  for (const b of $$('#pestViews button')) b.setAttribute('aria-pressed', String(b.dataset.lens === key))
}
/* Start the offline gallery at a chosen Duna view. The original controls take over immediately. */
function enterCollection() {
  if (query.has('point')) {
    const pair = query.get('point').split(',').map(Number)
    const [x, z] = pair
    if (
      pair.length === 2 &&
      Number.isFinite(x) &&
      Number.isFinite(z) &&
      x >= -2150 &&
      x <= 3210 &&
      z >= -2830 &&
      z <= 3490
    ) {
      const west = x < -150,
        high = west || Math.hypot(x - 250, z - 1290) < 425
      releaseMotion()
      tour(false)
      reset()
      lastChange = time
      surveyIndex = -1
      setHour(16.45)
      mapCamera = [0, [x + (west ? 92 : -62), high ? 341 : 221, z + 135], [x, high ? 74 : 13, z], 46]
      labelView('Budapest', 'City map')
      $('grid')
        .querySelectorAll('button')
        .forEach((b) => b.setAttribute('aria-current', 'false'))
      hide(false)
      awake()
      return
    }
  }

  const q = new URLSearchParams(location.search)
  q.delete('mesh')
  const which = q.get('enter') || (!q.size && !location.hash ? 'hill' : '')
  if (!which) return
  const t = clamp(parseFloat(q.get('at')) || 0, 0, 87)
  const blend = (a, b, x) => (Array.isArray(a) ? a.map((v, i) => blend(v, b[i], x)) : a + (b - a) * x)
  const smooth = (x) => x * x * (3 - 2 * x)
  const camera = (c) => {
    // A vertical phone needs less sky and foreground than the desktop overview.
    const portrait = innerWidth < innerHeight * 0.76
    if (portrait && which === 'hill' && !q.has('at')) c[1][0] -= 63
    mapCamera = [0, ...c, portrait ? 1.01 : 1.46]
  }
  const hill = [[304.5719, 163.305, 1265.3816], [40, 28, 61], 36]
  switch (which) {
    case 'hill': {
      // A plain Explore click should continue the handheld or wide cover.
      if (!q.size && !location.hash) {
        scene(3)
        setHour(8.72)
        time = lastChange = 17.03
        const aspect = innerWidth / innerHeight
        const c =
          aspect <= 0.8 ? [[302, 190, 1247], [-96, -21, 65], 68] : [[265, 212, 1395], [68, 17, 180], 36]
        mapCamera = [0, ...c, Math.min(1.46, aspect)]
        break
      }
      const u = q.has('at') ? clamp(t / 9, 0, 1) : 0.185
      scene(3)
      setHour(17.7)
      time = lastChange = 8.65 + u * 9
      camera(blend([[265, 217, 1395], [172, -103, 204], 47.5], hill, 0.57 * u + 0.43 * (1 - (1 - u) ** 2)))
      break
    }
    case 'clock': {
      const u = clamp(((t - 9) * 30 - 10) / 60, 0, 1)
      scene(3)
      setHour(Math.round(1062 + 102 * smooth(u)) / 60)
      time = lastChange = 8.65 + t
      break
    }
    case 'map': {
      scene(3)
      setHour(query.has('inline') ? 16.45 : 19.4)
      showAtlas(t)
      break
    }
    case 'ride':
      rideTram(2)
      time = 15.3 + clamp(t - 17.5, 0, 5)
      break
    case 'sunset': {
      const u = clamp((t - 49.4) / 5, 0, 1)
      scene(4)
      setHour(18.74)
      time = lastChange = 19.6 + u * 5
      camera(
        blend(
          [[568, 138, 842], [-65, 17, 54], 42],
          [[222, 78, 406], [-220, 32, -107], 39],
          0.7 * u + 0.3 * smooth(u)
        )
      )
      break
    }
    case 'back': {
      const u = clamp((t - 82) / 5, 0, 1)
      scene(3)
      setHour(19.36 + 0.11 * smooth(u))
      time = lastChange = 42 + u * 5
      camera(
        blend(
          [[313, 150, 1242], [9, 19, 62], 31.5],
          [[291, 176, 1300], [69, -16, 76], 37.6],
          1 - (1 - u) ** 1.35
        )
      )
      break
    }
    case 'a38':
      excursion(4)
      break
    case 'kert':
      excursion(5)
      break
  }
}
