const showAtlas = (() => {
  const modal = $('atlas'),
    canvas = $('atlasCanvas'),
    plot = $('atlasPlot'),
    ctx = canvas.getContext('2d', { alpha: false })
  const trigger = $('atlasOpen')
  const list = $('atlasList'),
    choice = $('atlasChoice')
  const district = [
    '',
    'Várkerület',
    'II',
    'Óbuda-Békásmegyer',
    'Újpest',
    'Belváros-Lipótváros',
    'Terézváros',
    'Erzsébetváros',
    'Józsefváros',
    'Ferencváros',
    'Kőbánya',
    'Újbuda',
    'Hegyvidék',
    'XIII',
    'Zugló',
    'Rákospalota',
    'XVI',
    'Rákosmente',
    'Pestszentlőrinc',
    'Kispest',
    'Pesterzsébet',
    'Csepel',
    'Budafok-Tétény',
    'Soroksár',
  ]
  const roman =
    'I II III IV V VI VII VIII IX X XI XII XIII XIV XV XVI XVII XVIII XIX XX XXI XXII XXIII'.split(' ')
  const centers = [
    [-621, 242],
    [-4633, -3568],
    [-1350, -7598],
    [4010, -8820],
    [549, -500],
    [2130, -1480],
    [2673, -608],
    [3055, 1180],
    [3547, 3140],
    [8334, 2140],
    [-1384, 4261],
    [-4744, -53],
    [2214, -4027],
    [5620, -2497],
    [7312, -7093],
    [12320, -2645],
    [16310, 3161],
    [11585, 8254],
    [6854, 5558],
    [5631, 7380],
    [1730, 8518],
    [-3269, 10262],
    [7862, 12263],
  ]
  const cap = (v, a, b) => Math.max(a, Math.min(b, v))
  let data,
    W,
    H,
    scale,
    cx,
    cy,
    pixel,
    loading = false,
    entryTime = 0,
    queued = false,
    hot = -1,
    hits = [],
    overview = false
  const point = ([x, y]) => [W * 0.5 + (x - cx) * scale, H * 0.5 + (y - cy) * scale]
  const base = document.createElement('canvas'),
    g = base.getContext('2d', { alpha: false })
  const queryInput = $('atlasQuery'),
    results = $('atlasResults')
  const normalized = (str) =>
    str
      .normalize('NFD')
      .replace(/[\u0300-\u036f]/g, '')
      .toLowerCase()
      .replace(/[^a-z0-9]+/g, ' ')
      .trim()
  let catalog = [],
    match = [],
    cursor = 0,
    selection
  let lineNo = 0
  const lineChoices = [...$('tramLines').querySelectorAll('button')]
  function route(number, fitRoute) {
    if (!data) return
    lineNo = number
    lineChoices.forEach((b) => b.setAttribute('aria-pressed', String(+b.dataset.line === number)))
    if (number && fitRoute) {
      const line = data.trams.find((l) => l.route === number).line
      const x = line.map((q) => q[0]),
        z = line.map((q) => q[1])
      const w = Math.max(...x) - Math.min(...x),
        h = Math.max(...z) - Math.min(...z)
      cx = (Math.min(...x) + Math.max(...x)) / 2
      cy = (Math.min(...z) + Math.max(...z)) / 2
      // Leave both termini visible above the tram selector, including 44px touch targets.
      const top = 74
      const bottom = Math.max(top, H - $('tramLines').offsetTop + 16)
      scale = Math.min(Math.max(1, W - 90) / w, Math.max(H * 0.35, H - top - bottom) / h)
      cy += (bottom - top) / (2 * scale)
      overview = false
      selection = null
      results.hidden = true
      queryInput.value = ''
    }
    nav()
  }
  lineChoices.forEach(
    (b) => (b.onclick = () => route(+b.dataset.line === lineNo ? 0 : +b.dataset.line, true))
  )
  function prepare(meta) {
    function add(title, where, xy, id, alias = '') {
      catalog.push({ title, where, xy, id, key: normalized(title), alt: normalized(alias + ' ' + where) })
    }
    const aliases = [
      'Országház orszaggyules',
      'Széchenyi lánchíd',
      'Budavári Palota',
      'Gellért-hegy Szabadság-szobor',
      'Duna',
      'Pesti rakpart',
      'Szabadság híd',
      'Halászbástya',
      'Margit híd',
      'Margitsziget',
      'Budapesti Műszaki és Gazdaságtudományi Egyetem',
      'Eötvös Loránd',
      'A38',
      'Szent István-bazilika',
      'Budapesti Corvinus Egyetem',
      'Várhegy',
      'Citadella',
      'Petőfi híd',
      'Fővám tér',
      'Gellért Gyógyfürdő',
    ]
    meta.pins.forEach((xy, id) => add(names[id], 'View ' + (id + 1), xy, id, aliases[id] || ''))
    const transit = new Set()
    for (const trip of meta.trams)
      for (const [name, x, y] of trip.stops) {
        if (transit.has(name + trip.route)) continue
        transit.add(name + trip.route)
        add(name, 'Tram ' + trip.route, [x, y], null, 'villamos ' + trip.route + ' ' + name)
      }
    const lang = [
      'Nagyvásárcsarnok',
      'Szent Gellért',
      'Budavári Sikló',
      '',
      'Erzsébet híd',
      'Mátyás-templom',
      '',
      'Kiskirálylány',
    ]
    Object.entries(meta.labels).forEach(([name, xy], i) => add(name, 'Landmark', xy, null, lang[i]))
    for (const [name, d, spots] of meta.roads) add(name, roman[d - 1] + ' · district', spots[0], null)
  }
  function showMatches() {
    const term = normalized(queryInput.value)
    cursor = 0
    match = []
    results.replaceChildren()
    if (!term || !data) {
      results.hidden = true
      selection = null
      annotate()
      return
    }
    match = catalog.filter((c) => c.key.includes(term) || c.alt.includes(term))
    function rank({ key, alt }) {
      return key === term || alt === term ? 0 : key.startsWith(term) || alt.startsWith(term) ? 1 : 2
    }
    match.sort((a, b) => rank(a) - rank(b) || a.key.length - b.key.length)
    match = match.slice(0, 8)
    match.forEach(({ title, where }, i) => {
      const b = document.createElement('button'),
        small = document.createElement('small')
      small.textContent = where
      b.append(title, small)
      b.classList.toggle('active', i === 0)
      b.onpointerdown = (e) => e.preventDefault()
      b.onclick = () => choose(i)
      results.append(b)
    })
    if (!match.length) {
      const p = document.createElement('p')
      p.textContent = 'No streets or landmarks found'
      results.append(p)
    }
    results.hidden = false
  }
  function choose(i) {
    if (!match[i]) return
    selection = match[i]
    if (selection.where.startsWith('Tram ')) route(Number(selection.where.slice(5)), false)
    queryInput.value = selection.title
    results.hidden = true
    queryInput.blur()
    cx = selection.xy[0]
    cy = selection.xy[1]
    scale = Math.max(0.88, scale)
    overview = false
    nav()
  }
  queryInput.oninput = showMatches
  queryInput.onfocus = showMatches
  queryInput.onkeydown = (e) => {
    if (e.key === 'Escape') {
      e.preventDefault()
      e.stopPropagation()
      results.hidden = true
      queryInput.blur()
    } else if (results.hidden) return
    else if (e.key === 'Enter') {
      e.preventDefault()
      choose(cursor)
    } else if (['ArrowUp', 'ArrowDown'].includes(e.key) && match.length) {
      e.preventDefault()
      cursor = (cursor + (e.key === 'ArrowDown' ? 1 : -1) + match.length) % match.length
      Array.from(results.children).forEach((b, i) => b.classList.toggle('active', cursor === i))
      results.children[cursor].scrollIntoView({ block: 'nearest' })
    }
  }
  modal.addEventListener('pointerdown', (e) => {
    if (!$('atlasSearch').contains(e.target)) results.hidden = true
  })
  const nav = () => {
    if (!queued && modal.open) {
      queued = true
      requestAnimationFrame(() => {
        queued = false
        if (modal.open && data) draw()
      })
    }
  }
  const fit = (city) => {
    selection = null
    queryInput.value = ''
    results.hidden = true
    overview = city
    cx = city ? 5870 : 422
    cy = city ? 1560 : 419
    scale = city ? Math.min(W / 35500, H / 33300) : Math.min(W / 3540, H / 6040)
    nav()
  }
  function resize() {
    if (!modal.open) return
    const oldW = W,
      oldH = H
    W = Math.max(1, plot.clientWidth)
    H = Math.max(1, plot.clientHeight)
    pixel = Math.min(devicePixelRatio, 2)
    // Reframe the district overview on rotation. Preserve hand-zoomed maps.
    if (oldW && oldH && !selection && !lineNo) {
      const full = (w, h) => (overview ? Math.min(w / 35500, h / 33300) : Math.min(w / 3540, h / 6040))
      if (Math.abs(scale - full(oldW, oldH)) < 1e-6) scale = full(W, H)
    }
    canvas.width = base.width = Math.round(W * pixel)
    canvas.height = base.height = Math.round(H * pixel)
    nav()
  }
  // Pack paths by neighbourhood. Long paths are always culled by their own bounds.
  async function load() {
    const raw = await decode('atlas'),
      dv = new DataView(raw.buffer, raw.byteOffset, raw.length)
    const n = dv.getUint32(0, true),
      meta = JSON.parse(new TextDecoder().decode(raw.subarray(4, 4 + n)))
    let off = 4 + Math.ceil(n / 4) * 4
    if (new TextDecoder().decode(raw.subarray(off, off + 8)) !== 'DUNAOSM3') throw Error('Atlas data')
    off += 8
    const layers = [],
      read = () => {
        const v = dv.getUint32(off, true)
        off += 4
        return v
      }
    const density = document.createElement('canvas')
    density.width = 2300
    density.height = 2330
    const dots = density.getContext('2d'),
      pixels = dots.createImageData(2300, 2330)
    for (let layer = 0; layer < 12; layer++) {
      const groups = new Map(),
        total = read()
      for (let j = 0; j < total; j++) {
        read()
        const size = read(),
          p = new Int16Array(raw.buffer, raw.byteOffset + off, size * 2)
        off += size * 4
        if (layer === 11) {
          for (let i = 0; i < p.length; i += 2) {
            const x = (p[i] + 13600) >> 4,
              y = (p[i + 1] + 16000) >> 4
            if (x < 0 || x >= 2300 || y < 0 || y >= 2330) continue
            const k = 4 * (y * 2300 + x)
            pixels.data[k] = 162
            pixels.data[k + 1] = 148
            pixels.data[k + 2] = 129
            pixels.data[k + 3] += 95
          }
          continue
        }
        let x0 = p[0],
          x1 = x0,
          y0 = p[1],
          y1 = y0
        for (let i = 2; i < p.length; i += 2) {
          x0 = Math.min(x0, p[i])
          x1 = Math.max(x1, p[i])
          y0 = Math.min(y0, p[i + 1])
          y1 = Math.max(y1, p[i + 1])
        }
        const span = Math.max(x1 - x0, y1 - y0),
          small = span < 72
        const key =
          span > 900 ? -1 - j : (((x0 + 32768) >> 9) * 128 + ((y0 + 32768) >> 9)) * 2 + Number(small)
        let group = groups.get(key)
        if (!group) {
          group = { path: new Path2D(), x0, x1, y0, y1, small }
          groups.set(key, group)
        }
        const path = group.path
        path.moveTo(p[0], p[1])
        for (let i = 2; i < p.length; i += 2) path.lineTo(p[i], p[i + 1])
        if (layer < 3 || layer > 6) path.closePath()
        group.x0 = Math.min(group.x0, x0)
        group.x1 = Math.max(group.x1, x1)
        group.y0 = Math.min(group.y0, y0)
        group.y1 = Math.max(group.y1, y1)
      }
      layers.push([...groups.values()])
    }
    if (off !== raw.length || meta.pins.length !== names.length) throw Error('Atlas format')
    prepare(meta)
    dots.putImageData(pixels, 0, 0)
    return { ...meta, layers, density }
  }
  function draw() {
    const S = scale * pixel
    g.setTransform(S, 0, 0, S, W * 0.5 * pixel - cx * S, H * 0.5 * pixel - cy * S)
    g.lineCap = 'round'
    g.lineJoin = 'round'
    const dx = (W * 0.51) / scale,
      dy = (H * 0.51) / scale
    function paint(layer, fill, width = 0, skip = false) {
      g.fillStyle = g.strokeStyle = fill
      g.lineWidth = (width || 1) / scale
      for (const cell of data.layers[layer]) {
        if (
          (skip && cell.small) ||
          cell.x0 > cx + dx ||
          cell.x1 < cx - dx ||
          cell.y0 > cy + dy ||
          cell.y1 < cy - dy
        )
          continue
        if (width) g.stroke(cell.path)
        else g.fill(cell.path)
      }
    }
    g.fillStyle = '#ddd9c9'
    g.fillRect(cx - dx, cy - dy, 2 * dx, 2 * dy)
    paint(9, '#f3ebda')
    g.drawImage(data.density, -13600, -16000, 36800, 37280)
    paint(0, '#bad2ad', 0, scale < 0.033)
    paint(1, '#77b6c2')
    paint(2, '#aecba2')
    if (scale > 0.048) paint(7, '#d5c6b1')
    const large = scale > 0.065
    paint(4, large ? '#fffdf6' : '#fffaf1aa', cap(8 * scale, 0.45, 12), scale < 0.035)
    paint(5, '#fffdf9', cap(12 * scale, 0.7, 20))
    paint(6, '#c5945e', cap(17 * scale, 1.35, 26))
    paint(6, '#f7d49d', cap(15 * scale, 0.87, 25))
    paint(3, '#7669669c', cap(scale * 2, 0.48, 2))
    if (scale > 0.22) {
      g.setLineDash([4 / scale, 3 / scale])
      paint(3, '#fdf5ec', 0.52)
      g.setLineDash([])
    }
    if (scale < 0.1) {
      g.setLineDash([4 / scale, 3 / scale])
      paint(8, '#3853509c', 0.94)
      g.setLineDash([])
    }
    paint(9, '#40675d', 1.75)
    if (lineNo) {
      const lines = data.trams.filter((l) => l.route === lineNo)
      for (const border of [true, false])
        for (const trip of lines) {
          g.beginPath()
          trip.line.forEach(([x, y], i) => (i ? g.lineTo(x, y) : g.moveTo(x, y)))
          g.strokeStyle = border ? '#fffcf5' : '#b14328'
          g.lineWidth = (border ? 6.3 : 3.05) / scale
          g.stroke()
        }
      for (const [name, x, y] of lines[0].stops) {
        g.beginPath()
        g.arc(x, y, 3.9 / scale, 0, 2 * Math.PI)
        g.fillStyle = 'white'
        g.fill()
        g.lineWidth = 1.85 / scale
        g.strokeStyle = '#93361e'
        g.stroke()
      }
    }
    const meters = 10 ** Math.floor(Math.log10(90 / scale))
    const length = [5, 2, 1].find((v) => v * meters * scale <= 90) * meters
    $('atlasMeasure').style.width = length * scale + 'px'
    $('atlasMeasure').textContent = length >= 1000 ? length / 1000 + ' km' : length + ' m'
    $('atlasRiver').setAttribute('aria-pressed', String(!overview))
    $('atlasCity').setAttribute('aria-pressed', String(overview))
    annotate()
  }
  function annotate() {
    if (!data || !modal.open) return
    ctx.setTransform(1, 0, 0, 1, 0, 0)
    ctx.drawImage(base, 0, 0)
    ctx.setTransform(pixel, 0, 0, pixel, 0, 0)
    ctx.textAlign = 'center'
    ctx.textBaseline = 'middle'
    ctx.lineJoin = 'round'
    const occupied = [
      [W - 65, 0, W, 82],
      [W - 67, H - 152, W, H],
      [0, H - 31, W, H],
    ]
    const free = ([x, y, r, b]) =>
      x > 3 &&
      y > 3 &&
      r < W - 3 &&
      b < H - 3 &&
      !occupied.some(([l, t, u, v]) => r > l && b > t && x < u && y < v)
    occupied.push([0, 0, $('atlasSearch').offsetWidth + 20, 61])
    const fly = $('atlasFly')
    const inCity =
      selection &&
      selection.xy[0] > -2150 &&
      selection.xy[0] < 3210 &&
      selection.xy[1] > -2830 &&
      selection.xy[1] < 3490
    const train = lineNo && (!selection || selection.where === 'Tram ' + lineNo)
    fly.textContent = train ? 'Follow tram ' + lineNo + ' ↗' : 'View in 3D ↗'
    fly.hidden = !train && (!selection || (!inCity && selection.id === null))
    if (!fly.hidden && selection) {
      const [x, y] = point(selection.xy)
      if (x < 0 || x > W || y < 0 || y > H) fly.hidden = true
    }
    for (const control of [$('tramLines'), fly]) {
      if (control.hidden) continue
      const { offsetLeft: x, offsetTop: y, offsetWidth: w, offsetHeight: h } = control
      occupied.push([x - 4, y - 4, x + w + 4, y + h + 4])
    }
    hits = []
    function text(label, x, y, size, color) {
      ctx.font = '600 ' + size + 'px system-ui'
      let w = ctx.measureText(label).width / 2 + 4
      const box = [x - w, y - size * 0.68, x + w, y + size * 0.68]
      if (!free(box)) return
      occupied.push(box)
      ctx.lineWidth = 3
      ctx.strokeStyle = '#fff8eac9'
      ctx.strokeText(label, x, y)
      ctx.fillStyle = color
      ctx.fillText(label, x, y)
    }
    if (selection && selection.id === null) {
      const [x, y] = point(selection.xy)
      ctx.fillStyle = '#a23924'
      ctx.beginPath()
      ctx.arc(x, y, 6, 0, Math.PI * 2)
      ctx.fill()
      ctx.lineWidth = 2
      ctx.strokeStyle = 'white'
      ctx.stroke()
      if (selection.title !== 'Budapest') text(selection.title, x, y - 22, 14, '#90331d')
      occupied.push([x - 10, y - 10, x + 10, y + 10])
    }
    if (lineNo) {
      const stops = data.trams.find((t) => t.route === lineNo).stops
      for (const k of [...new Set([0, stops.length - 1, ...stops.keys()])]) {
        const [name, a, b] = stops[k],
          [x, y] = point([a, b])
        const size = k === 0 || k === stops.length - 1 ? 13 : 11
        ctx.font = '600 ' + size + 'px system-ui'
        const half = ctx.measureText(name).width * 0.5
        for (const [tx, ty] of [
          [x + half + 11, y],
          [x - half - 11, y],
          [x, y - 15],
          [x, y + 15],
        ]) {
          const count = occupied.length
          text(name, tx, ty, size, '#91351e')
          if (count !== occupied.length) break
        }
      }
    }
    const order = [
      ...new Set([selection?.id, hot, place, 0, 1, 2, 3, 6, 7, 8, 9, 12, 13, 10, 11, ...names.keys()]),
    ].filter((i) => data.pins[i])
    const far = overview && scale < 0.056
    for (const id of order) {
      const focus = id === hot || id === place || id === selection?.id
      if (far || (lineNo && !focus && scale < 0.33) || (!focus && id >= 20 && scale < 0.44)) continue
      const [x, y] = point(data.pins[id])
      if (x < 0 || x > W || y < 0 || y > H) continue
      ctx.font = '600 ' + (W < 550 ? 11 : 12) + 'px system-ui'
      const name = names[id],
        tw = ctx.measureText(name).width
      const left = data.pins[id][0] < 200 || [3, 7, 10, 11, 16, 19].includes(id)
      let found = false
      for (const compact of [false, true]) {
        if (found) break
        const w = compact ? 26 : tw + 40,
          h = 26
        for (const shift of [0, -33, 33, -66, 66, -99, 99]) {
          if (found || (!focus && Math.abs(shift) > 66)) break
          for (const dir of left ? [-1, 1] : [1, -1]) {
            const l = x + (dir < 0 ? -w - 13 : 13),
              t = y - h / 2 + shift
            const box = [l - 2, t - 2, l + w + 2, t + h + 2]
            const stem = [
              Math.min(x, x + dir * 13) - 2,
              Math.min(y, y + shift) - 2,
              Math.max(x, x + dir * 13) + 2,
              Math.max(y, y + shift) + 2,
            ]
            if (
              !free(box) ||
              occupied.some(([l, t, r, b]) => stem[2] > l && stem[3] > t && stem[0] < r && stem[1] < b)
            )
              continue
            occupied.push(stem)
            occupied.push(box)
            hits.push({ box, id })
            const ink = focus ? '#9c3723' : '#173e42'
            ctx.strokeStyle = ink
            ctx.lineWidth = 1.3
            ctx.beginPath()
            ctx.moveTo(x, y)
            ctx.lineTo(l + (dir < 0 ? w : 0), t + h / 2)
            ctx.stroke()
            ctx.fillStyle = ink
            ctx.beginPath()
            ctx.arc(x, y, 4, 0, Math.PI * 2)
            ctx.fill()
            ctx.strokeStyle = '#fff9eb'
            ctx.stroke()
            ctx.beginPath()
            ctx.roundRect(l, t, w, h, 13)
            ctx.fillStyle = focus ? ink : '#fffaf0'
            ctx.fill()
            ctx.strokeStyle = focus ? '#fff9eb' : '#173e4275'
            ctx.lineWidth = 1
            ctx.stroke()
            ctx.beginPath()
            ctx.arc(l + 13, t + 13, 10.6, 0, Math.PI * 2)
            ctx.fillStyle = focus ? '#ffdda1' : ink
            ctx.fill()
            if (!compact) {
              ctx.fillStyle = focus ? '#fffaf0' : ink
              ctx.fillText(name, l + 29 + tw / 2, t + 13)
            }
            ctx.font = 'bold 10px system-ui'
            ctx.fillStyle = focus ? ink : '#fffaf0'
            ctx.fillText(id + 1, l + 13, t + 13.5)
            found = true
            break
          }
        }
      }
    }
    if (scale > 0.24)
      for (const [name, xy] of Object.entries(data.labels))
        text(name.replace('Budapest Castle Hill', 'Castle Hill'), ...point(xy), 11, '#744e39')
    centers.forEach((p, i) => {
      const [x, y] = point(p)
      const label =
        scale > 0.042 && district[i + 1] !== roman[i] ? roman[i] + ' · ' + district[i + 1] : roman[i]
      if (far) {
        const size = scale < 0.016 ? 9 : 11
        ctx.font = 'bold ' + size + 'px system-ui'
        const half = ctx.measureText(roman[i]).width / 2 + 2
        for (let k = 0; k < 60; k++) {
          const a = x + 3.6 * Math.sqrt(k) * Math.cos(2.4 * k),
            b = y + 3.6 * Math.sqrt(k) * Math.sin(2.4 * k)
          const box = [a - half, b - 6, a + half, b + 6]
          if (!free(box)) continue
          occupied.push(box)
          ctx.strokeStyle = '#fff9eb'
          ctx.lineWidth = 3
          ctx.strokeText(roman[i], a, b)
          ctx.fillStyle = '#2a4745'
          ctx.fillText(roman[i], a, b)
          break
        }
      } else text(label, x, y, 12, '#425d55')
    })
    if (scale > 0.103) {
      const used = new Set()
      ctx.save()
      const available = []
      for (const [title, , positions] of data.roads) {
        for (const [a, b, angle, len, level] of positions) {
          if (
            scale < [0.103, 0.18, 0.37][level] ||
            Math.abs(a - cx) * scale > W * 0.5 ||
            Math.abs(b - cy) * scale > H * 0.5
          )
            continue
          available.push([level, -len, title, a, b, angle])
        }
      }
      available.sort((a, b) => a[0] - b[0] || a[1] - b[1])
      for (const [level, len, title, a, b, angle] of available) {
        if (used.has(title) || title === selection?.title) continue
        const [x, y] = point([a, b]),
          r = (angle * Math.PI) / 180
        const size = level === 0 ? 12 : 11
        ctx.font = (level === 0 ? '600 ' : '500 ') + size + 'px system-ui'
        const half = ctx.measureText(title).width * 0.5
        const pad = Math.min(10, 3 / scale),
          wx = Math.abs(Math.cos(r)) * half + pad,
          wy = Math.abs(Math.sin(r)) * half + pad
        if (half > Math.max(17, -len * scale * 1.12)) continue
        const box = [x - wx - 5, y - wy - 7, x + wx + 5, y + wy + 7]
        if (!free(box)) continue
        occupied.push(box)
        used.add(title)
        ctx.save()
        ctx.translate(x, y)
        ctx.rotate(r)
        ctx.lineWidth = 3
        ctx.strokeStyle = '#fff8ebf5'
        ctx.strokeText(title, 0, 0)
        ctx.fillStyle = level === 0 ? '#6d4727' : '#55574f'
        ctx.fillText(title, 0, 0)
        ctx.restore()
      }
      ctx.restore()
    }
  }
  $('atlasFly').onclick = () => {
    if (lineNo && (!selection || selection.where === 'Tram ' + lineNo)) {
      modal.close()
      rideTram(lineNo, selection?.xy)
      return
    }
    if (!selection) return
    if (selection.id !== null) {
      visit(selection.id)
      return
    }
    const [x, z] = selection.xy
    const west = x < -150,
      high = west || Math.hypot(x - 250, z - 1290) < 425
    const y = high ? 74 : 13,
      eye = high ? 341 : 221
    modal.close()
    releaseMotion()
    tour(false)
    reset()
    lastChange = time
    surveyIndex = -1
    mapCamera = [0, [x + (west ? 92 : -62), eye, z + 135], [x, y, z], 46]
    labelView(selection.title, 'City map')
    $('grid')
      .querySelectorAll('button')
      .forEach((b) => b.setAttribute('aria-current', 'false'))
    hide(false)
    awake()
  }
  function visit(id) {
    modal.close()
    setView(id)
    hide(false)
    awake()
  }
  function highlight(id) {
    if (hot === id) return
    list.children[hot]?.classList.remove('hot')
    hot = id
    list.children[hot]?.classList.add('hot')
    annotate()
  }
  names.forEach((name, id) => {
    const b = document.createElement('button'),
      num = document.createElement('span')
    num.textContent = String(id + 1).padStart(2, '0')
    b.append(num, name)
    b.onclick = () => visit(id)
    b.onmouseenter = () => highlight(id)
    b.onmouseleave = () => highlight(-1)
    b.onfocus = () => highlight(id)
    b.onblur = () => highlight(-1)
    list.append(b)
    choice.add(new Option(id + 1 + ' · ' + name, id))
  })
  choice.onchange = () => visit(choice.selectedIndex)
  async function show(at = 0) {
    if (photo || document.querySelector('dialog[open]')) return
    if (film.on) releaseMotion()
    hide(false)
    modal.showModal()
    resize()
    fit(false)
    if (data) route(0, false)
    choice.selectedIndex = place
    Array.from(list.children).forEach((b, i) => b.setAttribute('aria-current', String(place === i)))
    list.children[place]?.scrollIntoView({ block: 'nearest' })
    entryTime = at
    if (loading) return
    if (!data) {
      loading = true
      const status = $('atlasStatus')
      status.textContent = 'Drawing Budapest…'
      try {
        data = await load()
        status.hidden = true
      } catch (e) {
        status.textContent = 'Map unavailable'
        console.error(e)
        return
      } finally {
        loading = false
      }
    }
    if (!modal.open) return
    if (queryInput.value && document.activeElement === queryInput) {
      showMatches()
      nav()
    } else if (entryTime >= 15.1) route(2, true)
    else if (entryTime >= 13.433) fit(true)
    else nav()
  }
  const pointers = new Map()
  modal.addEventListener('close', () => {
    hot = -1
    pointers.clear()
    awake()
  })
  trigger.onclick = () => show()
  $('atlasExit').onclick = () => modal.close()
  $('atlasCity').onclick = () => fit(true)
  $('atlasRiver').onclick = () => fit(false)
  new ResizeObserver(resize).observe(plot)
  function move(x, y, a, b, zoom = 1) {
    const old = scale
    scale = cap(old * zoom, Math.min(W / 37500, H / 37000), 2.8)
    cx = cap(cx + (x - W / 2) / old - (a - W / 2) / scale, -13100, 22400)
    cy = cap(cy + (y - H / 2) / old - (b - H / 2) / scale, -15400, 20600)
    overview = scale < Math.min(W / 7000, H / 10400)
    nav()
  }
  const step = (z) => move(W / 2, H / 2, W / 2, H / 2, z)
  $('atlasIn').onclick = () => step(1.55)
  $('atlasOut').onclick = () => step(1 / 1.55)
  canvas.addEventListener(
    'wheel',
    (e) => {
      e.preventDefault()
      const x = e.offsetX,
        y = e.offsetY
      move(x, y, x, y, Math.exp(cap(-e.deltaY * (e.deltaMode ? 0.035 : 0.0028), -0.55, 0.55)))
    },
    { passive: false }
  )
  function locate(x, y) {
    return hits.find(({ box: [l, t, r, b] }) => x >= l && x <= r && y >= t && y <= b)?.id ?? -1
  }
  function gesture() {
    const [[x, y], [a, b] = [x, y]] = [...pointers.values()]
    return [(x + a) * 0.5, (y + b) * 0.5, Math.max(1, Math.hypot(x - a, y - b))]
  }
  let tap
  canvas.onpointerdown = (e) => {
    if (e.button !== 0) return
    canvas.setPointerCapture(e.pointerId)
    pointers.set(e.pointerId, [e.offsetX, e.offsetY])
    tap = pointers.size === 1 ? [e.offsetX, e.offsetY, locate(e.offsetX, e.offsetY)] : null
    canvas.style.cursor = 'grabbing'
  }
  canvas.onpointermove = (e) => {
    if (!pointers.has(e.pointerId)) {
      if (pointers.size) return
      const id = locate(e.offsetX, e.offsetY)
      canvas.style.cursor = id < 0 ? 'grab' : 'pointer'
      list.children[hot]?.classList.remove('hot')
      hot = id
      list.children[hot]?.classList.add('hot')
      return
    }
    const [x, y, len] = gesture()
    pointers.set(e.pointerId, [e.offsetX, e.offsetY])
    if (tap && Math.hypot(e.offsetX - tap[0], e.offsetY - tap[1]) < 5) return
    tap = null
    const [a, b, next] = gesture()
    move(x, y, a, b, next / len)
  }
  canvas.onpointerleave = () => {
    if (!pointers.size) highlight(-1)
  }
  canvas.onpointerup = (e) => {
    pointers.delete(e.pointerId)
    if (tap && tap[2] >= 0) visit(tap[2])
    else if (tap && data) {
      const xy = [cx + (tap[0] - W * 0.5) / scale, cy + (tap[1] - H * 0.5) / scale]
      let best = null,
        dist = 16
      if (lineNo)
        for (const [name, x, y] of data.trams.find((t) => t.route === lineNo).stops) {
          const d = Math.hypot(xy[0] - x, xy[1] - y) * scale
          if (d < dist) {
            best = { title: name, where: 'Tram ' + lineNo, xy: [x, y], id: null }
            dist = d
          }
        }
      selection = best || { title: 'Budapest', xy, id: null }
      queryInput.value = best?.title || ''
      annotate()
    }
    tap = null
    canvas.style.cursor = 'grab'
  }
  canvas.onpointercancel = canvas.onlostpointercapture = (e) => {
    pointers.delete(e.pointerId)
    tap = null
  }
  window.addEventListener('keydown', (e) => {
    if (e.metaKey || e.altKey || e.ctrlKey || e.target.matches('input,textarea')) return
    if (e.key.toLowerCase() === 'g' && !e.repeat) {
      if (modal.open) modal.close()
      else show()
      e.preventDefault()
      return
    }
    if (!modal.open || e.target.matches('select')) return
    const delta = { ArrowRight: [-65, 0], ArrowLeft: [65, 0], ArrowDown: [0, -65], ArrowUp: [0, 65] }[e.key]
    if (delta) move(0, 0, ...delta)
    else if (e.key === '+' || e.key === '=') step(1.45)
    else if (e.key === '-') step(1 / 1.45)
    else return
    e.preventDefault()
  })
  return show
})()
