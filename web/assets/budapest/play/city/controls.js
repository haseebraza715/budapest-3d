function normalize(s) {
  return s
    .normalize('NFD')
    .replace(/[\u0300-\u036f]/g, '')
    .toLowerCase()
    .trim()
}
function makeCard(grid, title, thumb, group, select, keywords = '') {
  const b = document.createElement('button'),
    pic = new Image()
  pic.alt = ''
  pic.loading = 'lazy'
  pic.decoding = 'async'
  pic.dataset.url = thumb
  b.dataset.tags = normalize(title + ' ' + keywords)
  b.dataset.group = group
  const caption = document.createElement('span')
  caption.textContent = title
  b.append(pic, caption)
  b.onclick = () => {
    $('views').close()
    select()
  }
  $(grid).appendChild(b)
  return b
}
function gallery() {
  const tags = [
    'Országház Kossuth',
    'Széchenyi Lánchíd',
    'Budavári Palota',
    'Gellérthegy',
    '',
    '',
    'Szabadság híd',
    'Halászbástya',
    'Margit híd',
    'Margitsziget',
    'University',
    'University',
    'club nightlife',
    'Bazilika',
    'University',
  ]
  names.forEach((title, i) => {
    $('places').add(new Option(title, i))
    const b = makeCard(
      'grid',
      title,
      thumbs[i],
      i >= 20 ? 2 : 1,
      () => {
        setView(i)
        if (i >= 20) setHour(scenes[i][4])
        else if (i === 12) setHour(19.95)
      },
      tags[i] || ''
    )
    if (i < 4) b.style.order = -2
  })
  excursions.forEach(([name, area, k, key], i) => {
    const b = makeCard(
      'rides',
      name,
      cards['cue-' + key],
      i < 4 ? 3 : 4,
      () => {
        if (i === 1 && /\b6\b/.test($('search').value)) rideTram(6)
        else excursion(i)
      },
      area + (i < 4 ? ' ride' : ' nightlife club') + (i < 2 ? ' villamos tram' + (i ? ' 4 6' : ' 2') : '')
    )
    b.dataset.badge = i < 4 ? 'Ride' : 'Nightlife'
    b.style.order = -1
  })
  surveys.forEach((q, i) =>
    makeCard(
      'surveyGrid',
      q.name,
      cards['geo-' + q.id],
      i >= 9 ? 5 : 1,
      () => visitSurvey(i),
      i >= 9 ? 'aerial' : ''
    )
  )
  const tabs = [...$$('#tabs button')],
    buttons = [...$$('#shelf button')]
  let group = 0
  function filter() {
    let n = 0
    const term = normalize($('search').value)
    for (const b of buttons) {
      b.hidden = !!(
        (group && +b.dataset.group !== group) ||
        !term.split(/\s+/).every((t) => b.dataset.tags.includes(t))
      )
      if (b.hidden) continue
      n++
      const img = b.firstElementChild
      if (!img.hasAttribute('src')) img.src = img.dataset.url
    }
    $('total').textContent = n + ' ' + (n === 1 ? 'view' : 'views')
    $('noMatches').hidden = !!n
    $('shelf').scrollTop = 0
    tabs.forEach((b, i) => b.setAttribute('aria-pressed', String(group === i)))
  }
  tabs.forEach(
    (b, i) =>
      (b.onclick = () => {
        group = i
        filter()
      })
  )
  $('search').oninput = filter
  $('search').addEventListener('keydown', (e) => {
    if (e.key !== 'Enter') return
    const visible = buttons.filter((b) => !b.hidden)
    if (visible.length === 1) visible[0].click()
    else $('search').blur()
  })
  function open() {
    group = 0
    $('search').value = ''
    $('tabs').scrollLeft = 0
    filter()
    $('views').showModal()
    $('shelf').scrollTop = 0
  }
  $('place').onclick = $('browse').onclick = open
}
let noteTimer = 0,
  oldStamp = '',
  poseTime = 0,
  photoUrl,
  photoFile,
  lastTick = 0,
  due = 0,
  hidden = false
const reduced = window.matchMedia('(prefers-reduced-motion: reduce)').matches
const welcome = 19.78
function notice(msg) {
  const n = $('toast')
  n.textContent = msg
  n.style.opacity = 1
  clearTimeout(noteTimer)
  noteTimer = setTimeout(() => (n.style.opacity = 0), 2050)
}
let panel = null,
  automatic = false
function hide(v, fromIdle = false) {
  if (photo) return
  if (v) collapse()
  hidden = v
  automatic = v && fromIdle
  root.classList.toggle('hidden', v)
  $('controls').inert = v
}
function awake() {
  clearTimeout(idleID)
  if (!$('idle').checked || hidden || panel || photo || film.on) return
  idleID = setTimeout(() => {
    if (!document.querySelector('dialog[open], #controls :focus-visible') && !photo && !film.on && !panel)
      hide(true, true)
  }, 5600)
}
function collapse(focus = false) {
  if (!panel) return
  const target = panel
  panel = null
  $(target.getAttribute('aria-controls')).hidden = true
  target.setAttribute('aria-expanded', 'false')
  if (focus) target.focus({ preventScroll: true })
  awake()
}
function bindTools() {
  const toggles = [$('menuToggle'), $('timeToggle')]
  for (const btn of toggles)
    btn.onclick = () => {
      const old = panel
      collapse()
      if (old === btn) return
      panel = btn
      clearTimeout(idleID)
      const sheet = $(btn.getAttribute('aria-controls'))
      btn.setAttribute('aria-expanded', 'true')
      sheet.hidden = false
      sheet.scrollTop = 0
      if (sheet.id === 'bar') stampTrack(true)
    }
  const elsewhere = (el) =>
    panel && !panel.contains(el) && !$(panel.getAttribute('aria-controls')).contains(el)
  document.addEventListener(
    'pointerdown',
    (e) => {
      if (!elsewhere(e.target)) return
      collapse()
      // One tap dismisses a sheet. It must not also switch off the interface.
      if (e.target === city) e.stopPropagation()
    },
    true
  )
  document.addEventListener('focusin', (e) => {
    if (elsewhere(e.target)) collapse()
  })
  document.addEventListener(
    'keydown',
    (e) => {
      if ((automatic && e.key.toLowerCase() !== 'h') || (e.key === 'Tab' && hidden)) hide(false)
      if (e.key === 'Escape' && panel) {
        collapse(true)
        e.preventDefault()
        e.stopPropagation()
        return
      }
      if (
        panel &&
        !['Tab', 'Enter', ' ', 'Shift', 'Control', 'Alt', 'Meta'].includes(e.key) &&
        e.target.tagName !== 'INPUT'
      )
        collapse()
      awake()
    },
    true
  )
  $('drawer').addEventListener(
    'click',
    (e) => {
      const b = e.target.closest('button')
      if (b && !['audio', 'full'].includes(b.id)) collapse(true)
    },
    true
  )
  for (const d of $$('dialog')) d.addEventListener('close', awake)
  $('placeCount').textContent = names.length + surveys.length + excursions.length
  $('full').hidden = !(document.fullscreenEnabled || document.webkitFullscreenEnabled)
  window.addEventListener('pointerdown', awake, { passive: true })
  window.addEventListener(
    'pointermove',
    (e) => {
      if (automatic && e.pointerType === 'mouse' && !e.buttons) hide(false)
      awake()
    },
    { passive: true }
  )
}
function reset() {
  yaw = elev = tilt = az = 0
  magnify = zoom = 1
}
function scene(n, trans = false) {
  releaseMotion(false)
  mapCamera = null
  surveyIndex = -1
  place = (n + names.length) % names.length
  lastChange = time
  reset()
  labelView(names[place], district[place])
  $('places').selectedIndex = place
  $('grid')
    .querySelectorAll('button')
    .forEach((el, i) => el.setAttribute('aria-current', String(i === place)))
  if (place === 7) {
    $('ramparts').hidden = false
    rampartAngle('river', false)
  }
  if (trans && !reduced) {
    $('veil').animate([{ opacity: 0.45 }, { opacity: 0 }], { duration: 640 })
  }
}
function cycle(on) {
  playing = on
  icon($('play'), on ? 'pause' : 'play')
  $('play').title = (on ? 'Pause' : 'Play') + ' day cycle'
  $('play').setAttribute('aria-label', $('play').title)
  if (on) $('local').checked = false
}
function tour(on) {
  if (on && film.on) releaseMotion()
  if (on && (ride >= 0 || mapCamera)) scene(place)
  if (!on && touring && $('toast').textContent.startsWith('Tour ·')) $('toast').style.opacity = 0
  touring = on
  $('tour').setAttribute('aria-pressed', String(on))
  $('auto').checked = on
  poseTime = time
  if (on) {
    notice('Tour · ' + names[place])
    lastChange = time
  }
}
function stampTrack(force = false) {
  const stampNow = stamp(hour)
  if (!force && oldStamp === stampNow) return
  const c = $('scale'),
    box = c.getBoundingClientRect()
  oldStamp = stampNow
  $('clock').textContent = stampNow
  $('hour').value = Math.floor(hour * 60)
  $('hour').setAttribute('aria-valuetext', stampNow)
  if (box.width < 1) return
  const scale = 2,
    w = (c.width = Math.round(box.width * scale)),
    h = (c.height = Math.round(box.height * scale)),
    g = c.getContext('2d')
  const left = 14,
    right = w - 14,
    x = mix(left, right, hour / 24)
  const ramp = g.createLinearGradient(left, 0, right, 0)
  ;[
    [0, '#a0b5e1'],
    [0.2, '#d3a4c8'],
    [0.28, '#ffbf84'],
    [0.5, '#ffefcf'],
    [0.72, '#ffbe81'],
    [0.81, '#dfa0ae'],
    [1, '#a0b5e1'],
  ].forEach((a) => ramp.addColorStop(...a))
  g.fillStyle = ramp
  const ticks = w < 305 ? 48 : 96
  for (let j = 0; j <= ticks; j++) {
    const b = left + ((right - left) * j) / ticks,
      whole = j % (ticks / 24) === 0,
      l = j % (ticks / 4) === 0 ? 29 : whole ? 19 : 10
    g.globalAlpha = whole ? 0.97 : 0.62
    g.fillRect(Math.round(b) - 1, h - l - 5, 2, l)
  }
  g.globalAlpha = 1
  g.shadowColor = '#07132088'
  g.shadowBlur = 7
  g.fillStyle = '#ffe3b2'
  g.fillRect(x - 2, h - 39, 4, 36)
  g.beginPath()
  g.arc(x, h - 38, 7.5, 0, pi * 2)
  g.fill()
}
function setHour(h) {
  $('local').checked = false
  cycle(false)
  hour = h % 24
  stampTrack()
}
function setView(n) {
  tour(false)
  scene(n, true)
}
function closeView(back = false) {
  const total = names.length - 20
  const n = place < 20 ? (back ? names.length - 1 : 20) : 20 + ((place - 20 + (back ? total - 1 : 1)) % total)
  setView(n)
  setHour(scenes[n][4])
  $('weather').value = 'clear'
}
function photoMode(on) {
  collapse()
  hide(false)
  photo = on
  $('controls').inert = on
  root.classList.toggle('photo', on)
  $('photoBar').hidden = !on
  if (on) {
    if (film.on) releaseMotion()
    tour(false)
    cycle(false)
    $('local').checked = false
  } else awake()
}
async function sounds() {
  try {
    muted = !muted
    await audio.enable(!muted)
    $('audio').setAttribute('aria-pressed', String(!muted))
  } catch {
    muted = true
    notice('The browser blocked sound. Tap to try again.')
  }
}
function resize() {
  resolution()
  stampTrack(true)
}
function visitSurvey(index) {
  const i = (index + surveys.length) % surveys.length
  const q = surveys[i]
  tour(false)
  scene(q.scene)
  surveyIndex = i
  mapCamera = [0, q.eye, q.aim, q.fov, q.aspect]
  $('drift').checked = false
  labelView(q.name, i >= 9 ? 'Aerial view' : district[q.scene])
  $('weather').value = 'clear'
  setHour(q.hour)
  time = lastChange = q.time
}
function trackPhoneViewport() {
  const view = window.visualViewport
  const sync = () => {
    const available = view?.height || innerHeight
    const keyboard =
      !!document.querySelector('dialog[open] input[type=search]:focus') && available < innerHeight * 0.84
    root.classList.toggle('keyboard', keyboard)
    root.style.setProperty('--vh', Math.round(available) + 'px')
    root.style.setProperty('--vo', Math.round(view?.offsetTop || 0) + 'px')
  }
  sync()
  view?.addEventListener('resize', sync)
  view?.addEventListener('scroll', sync)
  window.addEventListener('orientationchange', () => setTimeout(sync, 240))
  document.addEventListener('focusout', () => requestAnimationFrame(sync))
  document.addEventListener('focusin', sync)
  const active = () => {
    activeUntil = performance.now() + 900
  }
  window.addEventListener('pointerdown', active, { passive: true })
  window.addEventListener(
    'pointermove',
    (e) => {
      if (e.buttons) active()
    },
    { passive: true }
  )
  $('expand').hidden = !(document.fullscreenEnabled || document.webkitFullscreenEnabled)
  $('expand').onclick = () => {
    $('prefs').close()
    $('full').click()
  }
  $('quality').options[0].text = 'Adaptive'
}
function configure() {
  if (!document.documentElement.hasAttribute('data-inline')) {
    const toggle = $('meshSwitch')
    toggle.hidden = !assetsURL.compact.length
    toggle.textContent = compactCity ? 'Reload in full detail · ~67 MB' : 'Reload in light mode · ~19 MB'
    toggle.onclick = () => {
      const url = new URL(location.href)
      if (compactCity) url.searchParams.set('mesh', 'full')
      else url.searchParams.delete('mesh')
      location.replace(url.href)
    }
  }
  if (handset) {
    trackPhoneViewport()
    city.setAttribute(
      'aria-label',
      'Budapest in 3D. Drag to orbit, pinch or double tap to zoom, tap once to hide or show controls.'
    )
  }
  gallery()
  filmControls()
  bindTools()
  if (reduced) $('drift').checked = false
  $('brand').onclick = () => {
    setView(0)
    setHour(welcome)
    $('weather').value = 'clear'
    $('season').value = 1
  }
  for (const [index, [name, h, w]] of stops.entries()) {
    const b = document.createElement('button')
    b.innerHTML = name + '<span>' + stamp(h) + '</span>'
    b.dataset.index = index
    b.onclick = () => {
      if (index === 8 && place === 0 && ride < 0 && !film.on && !photo) {
        showParliamentNight()
        setHour(h)
      } else {
        setHour(h)
        $('weather').value = w
      }
      $('prefs').close()
    }
    $('moments').appendChild(b)
  }
  $('hour').oninput = (e) => setHour(+e.target.value / 60)
  $('speed').onclick = () => {
    speed = speed >= 8 ? 0.5 : speed * 2
    $('speed').textContent = speed + '×'
  }
  $('play').onclick = () => {
    if ($('local').checked) {
      $('local').checked = false
      cycle(false)
    } else cycle(!playing)
  }
  $('prev').onclick = () => setView(place - 1)
  $('next').onclick = () => setView(place + 1)

  $('places').onchange = () => {
    setView($('places').selectedIndex)
    $('prefs').close()
  }
  $('auto').onchange = () => tour($('auto').checked)
  $('tour').onclick = () => tour(!touring)
  $('audio').onclick = sounds
  $('local').onchange = () => {
    if ($('local').checked) {
      cycle(false)
      syncClock()
    }
  }
  $('quality').onchange = () => {
    mode = $('quality').value
    due = 0
    scaleFactor = 1
    resize()
  }
  $('idle').onchange = awake
  $('settings').onclick = () => {
    for (const b of $('moments').children) {
      if (!b.style.backgroundImage)
        b.style.backgroundImage =
          'linear-gradient(#06112336,#061123b8),url(' + lightThumbs[b.dataset.index] + ')'
    }
    $('prefs').showModal()
    $('prefs').scrollTop = 0
  }
  $$('dialog').forEach((m) =>
    m.addEventListener('click', (e) => {
      if (e.target === m) {
        const r = m.getBoundingClientRect()
        if (e.clientX < r.left || e.clientX > r.right || e.clientY < r.top || e.clientY > r.bottom) m.close()
      }
    })
  )
  $$('.close').forEach((b) => (b.onclick = () => b.closest('dialog').close()))
  $('full').onclick = async () => {
    try {
      if (document.fullscreenElement) await document.exitFullscreen()
      else if (document.webkitFullscreenElement) document.webkitExitFullscreen()
      else if (document.documentElement.requestFullscreen) await document.documentElement.requestFullscreen()
      else if (document.documentElement.webkitRequestFullscreen)
        document.documentElement.webkitRequestFullscreen()
      else notice('Open in a full-screen browser for a larger view')
    } catch {
      notice('Full screen is unavailable here')
    }
  }
  document.onfullscreenchange = document.onwebkitfullscreenchange = () => {
    const on = !!(document.fullscreenElement || document.webkitFullscreenElement)
    $('full').textContent = on ? 'Leave full screen' : 'Full screen'
    $('expand').textContent = on ? 'Leave full screen' : 'Full screen'
  }
  $('photo').onclick = () => photoMode(true)
  $('cancelPhoto').onclick = () => photoMode(false)
  $('shutter').onclick = () => (snapshot = true)
  $('reset').onclick = reset
  $('done').onclick = () => $('result').close()
  $('share').onclick = async () => {
    try {
      await navigator.share({ title: 'Duna · ' + $('loc').textContent, files: [photoFile] })
    } catch (e) {
      if (e.name !== 'AbortError') $('size').textContent = 'Try Save PNG'
    }
  }
  $('result').onclose = () => {
    URL.revokeObjectURL(photoUrl)
    photoUrl = null
    photoFile = null
  }
  const hands = new Map()
  let mark = null,
    separation = 0,
    tapTimer = 0,
    priorTap = null
  const clearTap = () => {
    clearTimeout(tapTimer)
    tapTimer = 0
    priorTap = null
  }
  document.addEventListener(
    'pointerdown',
    (e) => {
      if (e.target !== city) clearTap()
    },
    { capture: true }
  )
  function tap(e) {
    if (!handset || e.pointerType !== 'touch' || film.on) {
      if (!photo) hide(!hidden)
      return
    }
    if (priorTap && Math.hypot(priorTap[0] - e.clientX, priorTap[1] - e.clientY) < 40) {
      clearTap()
      if (touring) tour(false)
      magnify = magnify < 0.82 ? 1 : 0.59
      return
    }
    clearTap()
    priorTap = [e.clientX, e.clientY]
    tapTimer = setTimeout(() => {
      clearTap()
      if (!photo) hide(!hidden)
    }, 245)
  }
  const gap = () => {
    const a = [...hands.values()]
    return Math.hypot(a[0][0] - a[1][0], a[0][1] - a[1][1])
  }
  city.onpointerdown = (e) => {
    if (e.button !== 0) return
    city.setPointerCapture(e.pointerId)
    hands.set(e.pointerId, [e.clientX, e.clientY])
    if (hands.size === 1) mark = [e.clientX, e.clientY, performance.now()]
    else {
      clearTap()
      mark = null
      separation = gap()
    }
  }
  city.onpointermove = (e) => {
    let a = hands.get(e.pointerId)
    if (!a) return
    const dx = e.clientX - a[0],
      dy = e.clientY - a[1]
    hands.set(e.pointerId, [e.clientX, e.clientY])
    if (hands.size > 1) {
      if (film.on) releaseMotion()
      if (touring) tour(false)
      const sep = gap()
      if (separation > 6 && sep > 6) zoom = magnify = clamp((magnify * separation) / sep, 0.41, 2.25)
      separation = sep
      return
    }
    if (mark && Math.hypot(mark[0] - e.clientX, mark[1] - e.clientY) < (e.pointerType === 'touch' ? 8 : 4))
      return
    clearTap()
    mark = null
    if (film.on) releaseMotion()
    if (touring) tour(false)
    yaw = clamp(yaw - (dx * 2.12) / innerWidth, -1.51, 1.51)
    elev = clamp(elev + (dy * 1.25) / innerHeight, -0.48, 1.01)
    az = yaw
    tilt = elev
  }
  city.onpointerup = (e) => {
    hands.delete(e.pointerId)
    if (mark && performance.now() - mark[2] < 440) tap(e)
    mark = null
  }
  window.addEventListener('blur', () => {
    clearTap()
    hands.clear()
    mark = null
  })
  city.onpointercancel = city.onlostpointercapture = (e) => {
    if (hands.delete(e.pointerId)) {
      clearTap()
      mark = null
    }
  }
  city.addEventListener(
    'wheel',
    (e) => {
      e.preventDefault()
      if (film.on) releaseMotion()
      magnify = clamp(magnify * Math.exp(0.00155 * e.deltaY), 0.41, 2.25)
      zoom = mix(zoom, magnify, 0.72)
    },
    { passive: false }
  )
  window.addEventListener('keydown', (e) => {
    if (document.querySelector('dialog[open]') || e.ctrlKey || e.metaKey || e.altKey) return
    if (e.target.tagName === 'INPUT' && e.key.startsWith('Arrow')) return
    if ((e.key === 'Enter' || e.key === ' ') && ['BUTTON', 'A', 'INPUT'].includes(e.target.tagName)) return
    if (film.on) {
      const command = {
        j: releaseMotion,
        escape: releaseMotion,
        ' ': toggleFilmPause,
        m: toggleMusic,
        h: () => hide(!hidden),
        f: () => $('full').click(),
      }[e.key.toLowerCase()]
      if (command) {
        e.preventDefault()
        command()
        return
      }
      if (e.key.startsWith('Arrow') || ['c', 'u', 'k', 't'].includes(e.key.toLowerCase())) releaseMotion()
      else return
    }
    if (!photo && e.key.toLowerCase() === 'n') {
      e.preventDefault()
      showParliamentNight()
      return
    }
    if (!photo && ['2', '4', '6'].includes(e.key)) {
      e.preventDefault()
      rideTram(+e.key)
      return
    }
    if (e.key === 'Escape') {
      if (photo) photoMode(false)
      else if (ride >= 0) setView(place)
      else {
        hide(false)
        tour(false)
        reset()
      }
      return
    }
    if (e.key === 'Enter' && !photo) return
    const cmd = {
      j: toggleFilm,
      u: () =>
        visitSurvey(
          surveyIndex < 0 ? (e.shiftKey ? surveys.length - 1 : 0) : surveyIndex + (e.shiftKey ? -1 : 1)
        ),
      k: () => closeView(e.shiftKey),
      arrowleft: () => setView(place - 1),
      arrowright: () => setView(place + 1),
      ' ': () => cycle(!playing),
      m: sounds,
      t: () => tour(!touring),
      h: () => hide(!hidden),
      r: () => {
        $('weather').value = $('weather').value === 'clear' ? 'drizzle' : 'clear'
      },
      c: () => photoMode(!photo),
      enter: () => {
        if (photo) snapshot = true
      },
      f: () => $('full').click(),
    }[e.key.toLowerCase()]
    if (cmd) {
      e.preventDefault()
      cmd()
    }
  })
  window.addEventListener('resize', resize)
  window.addEventListener('orientationchange', resize)
  for (const b of $$('#tramShortcuts button')) b.onclick = () => rideTram(+b.dataset.ride)
  for (const b of $$('#pestViews button')) b.onclick = () => showParliamentNight(b.dataset.lens)
  for (const b of $$('#ramparts button'))
    b.onclick = () => {
      tour(false)
      rampartAngle(b.dataset.angle)
    }
  scene(place)
  if (query.has('night') || location.hash === '#parliament-night') showParliamentNight(query.get('night'))
  if (query.has('bastion')) {
    scene(7)
    rampartAngle(query.get('bastion'))
  }
  const requested = Number(query.get('tram'))
  if ([2, 4, 6].includes(requested)) rideTram(requested)
  if (requested === 2 && query.has('leg') && Number.isFinite(+query.get('leg'))) {
    const run = meta.services[railLine]
    const start = run.path[run.stops[7]][4],
      end = run.path[run.stops[8] + 1][4]
    time = lastChange =
      (start + clamp(+query.get('leg'), 0, end - start) - run.epoch + run.period) % run.period
    mapCamera = rideCamera(poses(time))
  }

  if ((query.has('bastion') || query.has('tram')) && query.has('hour'))
    setHour(clamp(+query.get('hour') || 0, 0, 23.99))
  const inspect = surveys.findIndex((q) => q.id === query.get('survey'))
  if (inspect >= 0) visitSurvey(inspect)
  resize()
  awake()
}
function capture() {
  const tmp = document.createElement('canvas')
  tmp.width = city.width
  tmp.height = city.height
  const c = tmp.getContext('2d')
  c.drawImage(city, 0, 0)
  c.drawImage(skyFX, 0, 0)
  c.shadowColor = '#000'
  c.shadowBlur = 5
  c.fillStyle = '#fff'
  const w = tmp.width
  c.font = Math.max(w / 132, 11) + 'px system-ui'
  c.fillText('© OpenStreetMap contributors   ·   Mapzen   ·   EU-DEM', w * 0.022, tmp.height - w * 0.019)
  tmp.toBlob((b) => {
    if (!b) {
      notice('Photo unavailable')
      return
    }
    photoUrl = URL.createObjectURL(b)
    photoFile = new File(
      [b],
      'Duna-' + $('loc').textContent.replaceAll(' ', '-') + '-' + stamp(hour).replace(':', '') + '.png',
      { type: 'image/png' }
    )
    $('shot').src = $('save').href = photoUrl
    $('save').download = photoFile.name
    $('share').hidden = !navigator.canShare?.({ files: [photoFile] })
    $('size').textContent = tmp.width + ' × ' + tmp.height
    $('result').showModal()
  })
}
