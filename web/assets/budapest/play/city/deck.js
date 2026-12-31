// Passenger geometry for the riverboat.
// The upper salon and its open promenades. Metres, +z forward.
// Each entry holds x, z, body and gaze yaw, scale, lean, wardrobe, action and seat.
// revise.py derives the head pivots directly from these same stage marks.
function makeDeckGuests(D) {
  const guests = [
    [-3.04, -15.13, -0.37, -0.04, 1.035, 0.048, 2, 'talk', 0],
    [-3.18, -14.25, -2.47, -0.64, 0.95, 0.02, 1, 'rest', 0],
    [-1.08, -13.23, 1.52, 0.18, 1.08, 0.021, 3, 'photo', 0],
    [2.85, -13.51, 1.33, 0.35, 0.99, 0.027, 6, 'rest', 0],
    [3.26, -15.74, 1.84, -0.16, 0.964, 0.071, 4, 'rail', 0],
    [-2.78, -11.4, -0.41, -0.55, 0.984, 0.074, 7, 'rest', 1],
    [-2.03, -11.4, -0.18, -0.92, 1.05, 0.102, 0, 'talk', 1],
    [1.62, -9.68, 0.31, 0.53, 0.948, 0.033, 2, 'rest', 1],
    [-2.59, -8.0, 0.36, 0.72, 1.06, 0.059, 3, 'talk', 1],
    [-1.84, -7.96, -0.28, -0.82, 0.953, 0.014, 4, 'rest', 1],
    [-1.22, -7.96, 0.23, 0.42, 1.01, 0.07, 6, 'rest', 1],
    [2.41, -6.24, 0.26, 0.61, 1.03, 0.016, 0, 'photo', 1],
    [-2.81, -6.24, -0.16, -0.95, 0.925, 0.12, 5, 'rest', 1],
    [-2.43, -4.52, -0.22, -0.24, 0.97, 0.059, 1, 'photo', 1],
    [1.47, -4.52, 0.32, 0.75, 1.014, 0.081, 7, 'rest', 1],
    [2.17, -2.8, -0.23, -0.63, 0.962, 0.074, 2, 'talk', 1],
    [1.43, -2.8, 0.12, 0.97, 1.06, 0.038, 3, 'rest', 1],
    [-2.57, -1.08, 0.26, 0.74, 1.03, 0.012, 6, 'rest', 1],
    [-1.9, -1.08, -0.3, -0.91, 0.93, 0.099, 4, 'talk', 1],
    [-2.23, 0.64, -0.23, -0.91, 0.982, 0.048, 2, 'rest', 1],
    [2.54, 2.36, 0.23, 1.11, 0.971, 0.016, 5, 'rest', 1],
    [-2.73, 2.36, -0.26, -0.84, 1.051, 0.076, 0, 'rest', 1],
    [-3.26, 4.28, -1.53, 0.62, 1.01, 0.086, 1, 'rail', 0],
    [-3.13, 5.01, -2.05, -0.7, 1.071, 0.054, 3, 'talk', 0],
    [2.97, 7.91, 1.29, 0.29, 0.96, 0.033, 7, 'rest', 0],
    [-2.86, 10.57, -1.18, -0.16, 0.959, 0.034, 4, 'photo', 0],
    [-2.97, 11.32, -2.29, -0.42, 1.041, 0.014, 0, 'rest', 0],
    [2.59, 12.18, 1.48, 0.14, 1.023, 0.04, 6, 'photo', 0],
    [-0.38, 13.74, 0.1, 0.58, 1.008, 0.089, 5, 'rail', 0],
  ]
  // Shell, trousers, knitwear, complexion, hair, hair shape, shoulder width.
  const looks = [
    [0x344359, 0x373639, 0xe3dcc7, 0xcf9272, 0x422b24, 0, 1.1],
    [0xe1c8a7, 0x313442, 0x883c39, 0xe6ae8b, 0x65331e, 1, 0.948],
    [0x63797d, 0x433830, 0xc3ab8a, 0xae6e4f, 0x241d1c, 2, 0.99],
    [0x836347, 0x283749, 0x27242a, 0xd69f7d, 0x2c211e, 0, 1.12],
    [0x983e42, 0x2c3240, 0xe7cdb3, 0xd0906a, 0x292126, 3, 0.95],
    [0x4a596c, 0x3c4044, 0xba997c, 0xeab396, 0xbc9767, 1, 0.9],
    [0xc1aea0, 0x494139, 0x435760, 0xde9e80, 0xa39a8a, 0, 1.03],
    [0x335958, 0x3c3944, 0xd19d57, 0xa6644a, 0x302225, 2, 0.922],
  ]
  const raw = new ArrayBuffer(20 * 3 * 130000),
    v = new Float32Array(raw),
    b = new Uint8Array(raw)
  const { cos, sin, PI, hypot } = Math
  const add = (a, d, t = 1) => [a[0] + d[0] * t, a[1] + d[1] * t, a[2] + d[2] * t]
  const unit = (a) => a.map((x) => x / (hypot(...a) || 1))
  const cross = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
  const rot = ([x, y, z], t) => [x * cos(t) + z * sin(t), y, z * cos(t) - x * sin(t)]
  const tint = (c, f) => [16, 8, 0].reduce((a, i) => a | (Math.min(255, ((c >> i) & 255) * f) << i), 0)
  let count = 0
  guests.forEach(([X, Z, yaw, gaze, size, lean, style, pose, sit], id) => {
    const [coat, jeans, scarf, skin, hair, cut, W] = looks[style]
    const photo = pose === 'photo',
      rail = pose === 'rail',
      detail = X < 0
    const token = id + sit * 32 + (photo || rail ? 64 : 0)
    const base = [X, sit ? 4.899 + 0.094 * size : 4.411 + 0.879 * size, Z]
    const leanX = id === 26 ? 0.076 : 0.036 * sin(2.17 * id),
      shoulder = 0.533 + 0.015 * cos(id * 1.68)
    const tilt = 0.086 * sin(5.26 * id),
      nod = photo ? 0.075 : rail ? 0.087 : 0.047 + 0.094 * sin(2.31 * id)
    const head = ([x, y, z]) => {
      const u = x * cos(tilt) - y * sin(tilt),
        h = y * cos(tilt) + x * sin(tilt)
      return add(
        [leanX, shoulder + 0.152, lean + 0.04],
        rot([u, h * cos(nod) - z * sin(nod), z * cos(nod) + h * sin(nod)], gaze)
      )
    }
    function vertex(a, n, col, m) {
      const p = add(base, rot(a, yaw), size),
        r = rot(n, yaw)
      const i = count * 5,
        j = count++ * 20 + 12
      v[i] = p[0]
      v[i + 1] = p[1]
      v[i + 2] = p[2]
      b[j] = Math.round(r[0] * 127)
      b[j + 1] = Math.round(r[1] * 127)
      b[j + 2] = Math.round(r[2] * 127)
      b[j + 3] = m
      b[j + 4] = col >> 16
      b[j + 5] = col >> 8
      b[j + 6] = col
      b[j + 7] = token
    }
    // Stitch rings with shared differential normals, so light travels continuously
    // over the temples, jaw, shoulders and cloth even on the far-side LOD.
    function loft(rings, k, col, m = 80, frame = null) {
      const rows = rings.map(([x, y, z, r, d = r, f = 1], j) =>
        Array.from({ length: k }, (_, i) => {
          const angle = (i * 2 * PI) / k
          const a = m === 82 && rings.length > 12 ? angle - 0.71 * sin(angle) : angle
          const h = sin(a),
            l = cos(a)
          const p = frame ? frame(x, y, z, r, d, h, l, j) : [x + r * h, y, z + d * l]
          return [p, null, p[3] ?? tint(col, f), m]
        })
      )
      for (let j = 0; j < rows.length; j++)
        for (let i = 0; i < k; i++) {
          const row = rows[j],
            point = row[i],
            prev = rows[Math.max(0, j - 1)][i][0],
            next = rows[Math.min(rows.length - 1, j + 1)][i][0]
          point[1] = unit(cross(add(row[(i + 1) % k][0], row[(i + k - 1) % k][0], -1), add(next, prev, -1)))
        }
      for (let j = 1; j < rows.length; j++)
        for (let i = 0; i < k; i++) {
          const a = rows[j - 1][i],
            b = rows[j - 1][(i + 1) % k],
            c = rows[j][(i + 1) % k],
            d = rows[j][i]
          vertex(...a)
          vertex(...b)
          vertex(...d)
          vertex(...b)
          vertex(...c)
          vertex(...d)
        }
    }
    function strand(a, b, r, s, col, m = 80, k = 6) {
      const axis = unit(add(b, a, -1)),
        x = unit(cross(axis, Math.abs(axis[0]) < 0.94 ? [1, 0, 0] : [0, 0, 1])),
        z = cross(x, axis)
      loft(
        [
          [...a, r],
          [...b, s],
        ],
        k,
        col,
        m,
        (u, v, w, r, d, h, l) => add(add([u, v, w], x, h * r), z, l * d)
      )
    }
    function oval(p, x, y, z, c, m, k = 7, map = null) {
      loft(
        [
          [-1, 0.07],
          [-0.6, 0.8],
          [0.04, 1],
          [0.7, 0.71],
          [1, 0.07],
        ].map(([a, f]) => [p[0], p[1] + y * a, p[2], x * f, z * f]),
        k,
        c,
        m,
        map ? (x, y, z, r, d, h, l) => map([x + r * h, y, z + d * l]) : null
      )
    }
    const k = detail ? 14 : 8
    // The knees break in different directions. Keep both soles on deck.
    for (const s of [-1, 1]) {
      const shift = s * (id === 26 ? 0.125 : 0.077 * sin(id * 1.63 + 0.22))
      const foot = sit ? -0.094 - 0.488 / size : -0.879
      const ax = s * (0.11 + 0.032 * sin(id * 1.7 + s)),
        az = sit ? 0.383 + shift : shift
      const knee = [s * 0.099, sit ? -0.017 : -0.398, sit ? 0.421 : 0.05 + 0.72 * shift]
      const ankle = [ax, foot + 0.08, az]
      strand([s * 0.084, 0.014, 0], knee, sit ? 0.1 : 0.09, 0.077, jeans, 80, 7)
      oval(knee, 0.079, 0.088, 0.082, jeans, 80, 5)
      strand(knee, ankle, 0.077, 0.054, jeans, 80, 8)
      const shoe = style % 3 === 2 ? 0xa99d8f : 0x2f2521
      loft(
        [
          [ax, foot, az + 0.054, 0.057, 0.129, 0.53],
          [ax, foot + 0.022, az + 0.054, 0.06, 0.131, 0.9],
          [ax, foot + 0.066, az + 0.05, 0.057, 0.127],
          [ax, foot + 0.093, az, 0.056, 0.071],
          [ax, foot + 0.12, az, 0.046, 0.05],
        ],
        8,
        shoe
      )
    }
    const hem = sit ? -0.094 : cut === 1 ? -0.166 : -0.082
    const chest = (y, r, d, f, z = 0) => [
      leanX * Math.max(0, y / 0.54),
      y,
      lean * Math.max(0, y / 0.54) + z,
      Math.max(y < 0.055 && !sit ? 0.212 : y < 0.1 && !sit ? 0.204 : 0, r * W),
      d,
      f,
    ]
    loft(
      [
        chest(hem, 0.192, 0.145, 0.72),
        chest(hem + 0.017, 0.201, 0.151, 0.96),
        chest(0.036, 0.203, 0.148, 0.91),
        chest(0.061, 0.199, 0.142, 1.03),
        chest(0.132, 0.175, 0.129, 0.84),
        chest(0.204, 0.168, 0.125, 0.99),
        chest(0.32, 0.183, 0.134, 1.03),
        chest(0.402, 0.202, 0.139, 1.07, 0.007),
        chest(shoulder - 0.061, 0.212, 0.116, 0.96),
        chest(shoulder - 0.018, 0.171, 0.088, 0.92),
        chest(shoulder + 0.018, 0.084, 0.072, 0.75),
        chest(shoulder + 0.019, 0.012, 0.01, 0.65),
      ],
      k,
      coat,
      80,
      (x, y, z, r, d, h, l, j) => {
        const wrinkle = 0.004 * sin(3.6 * j + 8 * h + id) + 0.003 * cos(5.1 * j + 19 * l)
        const shift = leanX * 0.39 * h
        return [x + h * (r + wrinkle), y + shift, z + l * (d + wrinkle)]
      }
    )
    // Fold lapel surfaces back against the suit instead of tubes.
    function panel(p, q, r, c, m = 80) {
      const n = unit(cross(add(q, p, -1), add(r, p, -1)))
      for (const a of [p, q, r]) vertex(a, n, c, m)
    }
    const front = (x, y, z) => [x + (leanX * y) / 0.54, y, (lean * y) / 0.54 + z]
    const shirtA = front(-0.081, shoulder, 0.103),
      shirtB = front(0.081, shoulder, 0.103)
    const shirtC = front(-0.045, 0.411, 0.156),
      shirtD = front(0.045, 0.411, 0.156)
    panel(shirtA, shirtB, shirtC, scarf)
    panel(shirtB, shirtD, shirtC, scarf)
    panel(shirtC, shirtD, front(0, 0.285, 0.148), scarf)
    for (const s of [-1, 1]) {
      const lapel = tint(coat, 1.16),
        peak = front(s * 0.094, shoulder + 0.005, 0.077)
      const notch = front(s * 0.118, 0.426, 0.12),
        fold = front(s * 0.052, 0.414, 0.156)
      panel(peak, notch, fold, lapel)
      panel(front(s * 0.088, 0.43, 0.138), front(s * 0.122, 0.403, 0.114), fold, tint(coat, 0.88))
      panel(front(s * 0.122, 0.403, 0.114), fold, front(0, 0.256, 0.14), lapel)
      strand(peak, fold, 0.003, 0.004, tint(coat, 0.82))
      strand(fold, front(0, 0.256, 0.14), 0.003, 0.002, tint(coat, 0.75))
    }
    if (detail) {
      strand(front(0, 0.254, 0.137), front(0, 0.007, 0.148), 0.004, 0.005, tint(coat, 0.68))
      for (let j = 0; j < 3; j++)
        oval(front(0.012, 0.237 - 0.087 * j, 0.14 + 0.005 * j), 0.009, 0.009, 0.006, tint(coat, 0.45), 80, 5)
    }
    loft(
      [
        [-0.021, 0.072, 0.68],
        [0.024, 0.057, 0.76],
        [0.057, 0.049, 0.62],
        [0.089, 0.056, 0.53],
        [0.13, 0.052, 0.53],
      ].map(([y, r, f]) => [leanX, shoulder + y, lean + 0.011 + y * 0.174, r, r * 1.06, f]),
      detail ? 14 : 8,
      skin,
      81
    )
    if (style % 3 !== 0) {
      oval([leanX, shoulder + 0.012, lean + 0.027], 0.111, 0.057, 0.103, scarf, 80, 10)
      loft(
        [
          [0.008, 0.26, lean * 0.5 + 0.154, 0.038, 0.008, 0.82],
          [0.016, 0.31, lean * 0.59 + 0.157, 0.038, 0.014, 1.06],
          [leanX - 0.021, 0.404, lean * 0.75 + 0.157, 0.046, 0.016],
          [leanX - 0.044, shoulder, lean + 0.103, 0.042, 0.024],
        ],
        8,
        scarf
      )
    }
    // Folded sleeves, forearms, wrists, ungloved hands and a phone held in landscape.
    const phoneY = shoulder + 0.129
    for (const s of [-1, 1]) {
      const root = [leanX + s * 0.163 * W, shoulder - 0.067 + s * 0.34 * leanX, lean]
      let elbow = [s * 0.228 * W, 0.2, 0.028 + 0.059 * sin(id + s)]
      let wrist = [s * 0.228, -0.054, 0.108 + 0.028 * sin(id + s)]
      if (id === 26) {
        elbow = [s * 0.24 + leanX, 0.199, s > 0 ? -0.038 : 0.084]
        wrist = s > 0 ? [0.15, 0.041, 0.121] : [-0.125, 0.182, 0.249]
      }
      if (sit) {
        elbow = [s * 0.225, 0.18, lean + 0.035]
        wrist = [s * 0.127, 0.111, 0.337]
      }
      if (pose === 'talk' && s === 1) {
        elbow = [s * 0.235, 0.227, lean + 0.119]
        wrist = [s * 0.145, 0.303, lean + 0.343]
      }
      if (photo) {
        elbow = [s * 0.238, 0.337, lean + 0.244]
        wrist = [s * 0.113, phoneY - 0.068, lean + 0.357]
      }
      if (rail) {
        elbow = [s * 0.231, 0.185, lean + 0.128]
        wrist = [s * 0.186, 1.043 / size - 0.879, 0.382]
      }
      const gesture = pose === 'talk' && s === 1
      const finger = gesture
        ? add(wrist, [-0.061, 0.01, 0.073])
        : photo
          ? [s * 0.067, phoneY, lean + 0.39]
          : rail
            ? [s * 0.166, wrist[1] - 0.025, 0.486]
            : sit
              ? [s * 0.07, 0.09, 0.44]
              : add(wrist, unit(add(wrist, elbow, -1)), 0.113)
      loft(
        [
          [-0.085, 0.048],
          [-0.047, 0.073],
          [-0.013, 0.08],
          [0.021, 0.073],
          [0.045, 0.063],
          [0.061, 0.046],
          [0.07, 0.026],
          [0.074, 0.003],
        ].map(([y, r]) => [root[0] - y * 0.245 * s, root[1] + y, root[2], r, r * 1.13]),
        detail ? 12 : 7,
        coat
      )
      const upper = unit(add(elbow, root, -1))
      strand(root, add(elbow, upper, -0.07), 0.076, 0.064, coat, 80, 10)
      strand(add(elbow, upper, -0.07), add(elbow, upper, -0.035), 0.064, 0.07, tint(coat, 0.92), 80, 10)
      strand(add(elbow, upper, -0.035), elbow, 0.07, 0.057, coat, 80, 10)
      oval(elbow, 0.061, 0.065, 0.061, tint(coat, 0.9), 80)
      const axis = unit(add(wrist, elbow, -1))
      strand(elbow, add(wrist, axis, -0.023), 0.064, 0.046, coat, 84, 8)
      strand(add(wrist, axis, -0.03), wrist, 0.046, 0.043, tint(coat, 0.76), 84, 8)
      strand(wrist, add(wrist, axis, 0.011), 0.043, 0.025, tint(coat, 0.54), 84, 8)
      const dir = unit(add(finger, wrist, -1))
      const side = unit(cross(photo ? [0, 0, 1] : gesture || sit || rail ? [0, 1, 0] : [s, 0, 0], dir))
      const back = unit(cross(side, dir))
      // Flatten the hand as it widens from the sleeve. Place the finger
      // roots, knuckles and thumbs in that same moving palm frame.
      const hand = (u, h, l) => add(add(add(wrist, dir, u), side, h), back, l)
      const span = hypot(...add(finger, wrist, -1))
      loft(
        [
          [-0.021, 0.026, 0.022, 0.73],
          [0.012, 0.027, 0.021, 0.87],
          [0.046, 0.036, 0.021, 0.96],
          [0.073, 0.038, 0.019, 1],
          [span - 0.01, 0.034, 0.016, 0.96],
          [span + 0.002, 0.029, 0.011, 0.89],
        ].map(([u, r, d, f]) => [u, 0, 0, r, d, f]),
        detail ? 10 : 7,
        skin,
        85,
        (u, v, w, r, d, h, l) => hand(u, h * r, l * d)
      )
      const thumb = add(hand(0.052, 0, 0), [-s * 0.031, photo ? 0.006 : 0.014, photo ? -0.01 : 0.01])
      const end = add(thumb, add([-0.008 * s, 0.005, 0.008], dir, 0.028))
      strand(hand(0.029, 0, 0), thumb, 0.02, 0.014, tint(skin, 0.92), 85, 7)
      strand(thumb, end, 0.014, 0.009, skin, 85, 7)
      oval(end, 0.009, 0.009, 0.009, tint(skin, 0.95), 85, 5)
      if (detail)
        for (let i = 0; i < 4; i++) {
          const spread = (i - 1.5) * 0.0165
          const knuckle = hand(span - 0.013, spread, 0.001)
          const bend = gesture
            ? [-0.015, -0.005, 0.026]
            : photo
              ? [-s * 0.012, 0.003, 0.018]
              : rail
                ? [0, -0.023, 0.016]
                : sit
                  ? [0, -0.02, 0.022]
                  : [-s * 0.005, -0.025, 0.008]
          const joint = add(knuckle, bend, 1.09 - 0.054 * (i - 1.3) ** 2)
          const tip = add(
            joint,
            photo
              ? [-s * 0.014, -0.002, -0.002]
              : gesture
                ? [-0.007, -0.008, 0.018]
                : [-s * 0.005, -0.014, 0.004 - 0.002 * i]
          )
          strand(knuckle, joint, 0.009, 0.008, tint(skin, 0.98), 85, 6)
          strand(joint, tip, 0.0083, 0.006, tint(skin, 0.92), 85, 6)
          strand(
            tip,
            add(tip, [photo ? -s * 0.005 : 0, -0.004, -0.002]),
            0.006,
            0.002,
            tint(skin, 0.88),
            85,
            5
          )
        }
    }
    if (photo) {
      const cell = (x, y, z) => [x, phoneY + y, lean + 0.39 + z]
      const rect = (w, h, z, c, m) => {
        const a = cell(-w, -h, z),
          b = cell(w, -h, z),
          d = cell(-w, h, z),
          e = cell(w, h, z)
        panel(a, b, d, c, m)
        panel(b, e, d, c, m)
      }
      rect(0.076, 0.038, 0.006, 0x25282a, 84)
      rect(0.076, 0.038, -0.006, 0x25282a, 84)
      rect(0.071, 0.033, -0.0065, 0x719db6, 86)
      for (const x of [0.032, 0.048]) oval(cell(x, 0.022, 0.007), 0.007, 0.007, 0.003, 0x84949e, 84, 7)
    }
    // Cranial profile, recessed orbits, cheeks, tapered jaw and chin.
    const w = 0.97 + 0.05 * sin(id * 1.53),
      beard = style === 3 || style === 2
    // Surface model in millimetres. Jaw, lips, nose, cheek pads, sockets,
    // and brow are continuous pressure fields on the same skin.
    const profile = [
      [-113, 7, 75, 58, 0.46],
      [-111, 19, 83, 45, 0.57],
      [-106, 31, 89, 26, 0.74],
      [-99, 42, 92, 8, 0.94],
      [-91, 51, 93, -9, 0.93],
      [-83, 56, 92, -22, 0.88],
      [-76, 59, 94, -29, 0.9],
      [-71, 61, 96, -35, 0.96],
      [-67, 62, 97, -39, 0.86],
      [-63, 63, 96, -44, 0.97],
      [-58, 64, 95, -49, 0.96],
      [-52, 65, 95, -53, 0.98],
      [-46, 67, 95, -59, 0.93],
      [-42, 68, 95, -64, 0.94],
      [-39, 69, 95, -68, 0.97],
      [-34, 71, 95, -74, 1],
      [-27, 73, 95, -82, 1],
      [-19, 75, 95, -90, 0.99],
      [-12, 76, 94, -96, 0.95],
      [-6, 76, 94, -102, 0.93],
      [-1, 76, 94, -106, 0.92],
      [5, 76, 95, -107, 0.94],
      [10, 76, 96, -108, 0.99],
      [16, 76, 98, -108, 1],
      [23, 76, 98, -107, 1],
      [34, 77, 98, -106, 1],
      [49, 77, 97, -102, 1],
      [66, 75, 94, -94, 0.95],
      [83, 67, 82, -80, 0.86],
      [98, 55, 65, -62, 0.8],
      [111, 28, 36, -41, 0.74],
    ]
    const bell = (x) => Math.exp(-x * x)
    const noseScale = 0.93 + 0.12 * sin(1.47 * id)
    const curve = 0.05 + 0.09 * sin(2 * id)
    function morph(x, y) {
      const u = Math.abs(x),
        eye = bell((u - 32) / 15)
      const rim = bell((y - 14) / 9) * eye
      const hollow = bell((y - 1) / 10) * eye
      const cheek = bell((y + 22) / 21) * bell((u - 36) / 18)
      const bridge = (14 * bell((y + 23) / 26) + 12 * bell((y + 35) / 8)) * bell(x / 9) * noseScale
      const wing = 6.2 * bell((y + 38) / 6) * bell((u - 11) / 5.5)
      const lipLine = y + 67 - curve * u
      const lip = bell(u / 19) * (2.6 * bell((lipLine - 3) / 4.7) + 2.7 * bell((lipLine + 4) / 4.5))
      return [3.8 * rim - 5.5 * hollow + 4.1 * cheek + bridge + wing + lip, hollow, cheek, lipLine]
    }
    function depth(x, y) {
      let i = 1
      while (i < profile.length - 1 && profile[i][0] < y) i++
      const a = profile[i - 1],
        b = profile[i],
        f = (y - a[0]) / (b[0] - a[0])
      const at = (k) => a[k] + f * (b[k] - a[k])
      const z = (at(2) + at(3)) * 0.5,
        d = (at(2) - at(3)) * 0.5
      return z + d * Math.sqrt(Math.max(0, 1 - (x / (at(1) * w)) ** 2)) + morph(x, y)[0]
    }
    const pigment = (c, r, g, b) =>
      [r, g, b].reduce(
        (acc, f, i) => acc * 256 + Math.min(255, Math.round(((c >> (16 - i * 8)) & 255) * f)),
        0
      )
    const rings = detail
      ? profile
      : profile.filter((_, j) => [0, 3, 6, 9, 13, 15, 18, 20, 23, 26, 28, 30].includes(j))
    loft(
      rings.map(([y, r, f, b]) => [0, y, 0.5 * (b + f), r, 0.5 * (f - b)]),
      detail ? 32 : 12,
      skin,
      82,
      (x, y, z, r, d, h, l, j) => {
        x = r * h * w
        const [rise, socket, cheek, lip] = morph(x, y)
        const near = Math.max(l, 0),
          side = Math.abs(h)
        const jaw = bell((y + 87) / 19) * side * side
        const u = Math.abs(x)
        const mouth = bell(lip / 5.7) * bell(u / 22) * near
        const stubble = (beard ? 0.34 : 0.018) * bell((y + 84) / 30) * (0.76 + 0.21 * side)
        const warmth = near * (0.13 * cheek + 0.14 * bell((y + 37) / 8) * bell(x / 15) + 0.26 * mouth)
        const shadow = rings[j][4] * (1 - 0.27 * socket * near - 0.11 * mouth - stubble - 0.08 * jaw)
        const tone = pigment(
          skin,
          shadow * (1 + 0.24 * warmth),
          shadow * (1 - warmth * 0.66),
          shadow * (1 - 0.45 * warmth)
        )
        return [...head([x * 0.001, (y + 7 * jaw) * 0.001, (z + l * d + (l > 0 ? rise : 0)) * 0.001]), tone]
      }
    )
    // Features follow the actual cheek and brow depths, including the
    // variation in face width. Blend the edges into the surrounding skin.
    const facePoint = (x, y, d = 0) => head([x * 0.001, y * 0.001, (depth(x, y) + d) * 0.001])
    const stroke = (path, color, m = 87) => {
      for (let i = 1; i < path.length; i++) {
        const [x, y, z, r] = path[i - 1],
          [a, b, c, t] = path[i]
        strand(facePoint(x, y, z), facePoint(a, b, c), r * 0.001, t * 0.001, color, m, 4)
      }
    }
    const brow = tint(hair, cut ? 0.95 : 1.22)
    for (const s of [-1, 1]) {
      oval([s * 0.075 * w, -0.018, -0.005], 0.012, 0.028, 0.017, tint(skin, 0.85), 82, 6, head)
      if (detail) {
        oval([s * 0.083 * w, -0.017, -0.002], 0.005, 0.017, 0.011, tint(skin, 0.62), 82, 6, head)
        const arch = 0.95 * sin(id + s)
        stroke(
          [
            [s * 15, 13, 1, 1.7],
            [s * 27, 15 + arch, 1.2, 2.5],
            [s * 39, 16 + arch, 1.2, 1.9],
            [s * 51, 11, 1, 0.45],
          ],
          brow
        )
        stroke(
          [
            [s * 17, -3, 0.4, 0.8],
            [s * 25, -1, 1, 3.3],
            [s * 34, -1, 1, 3.8],
            [s * 44, -2, 1, 1.2],
          ],
          0xd1b7a1
        )
        const x = s * 31 + 1.6 * sin(id)
        const p = facePoint(x, -1, 3)
        oval(p, 0.0044, 0.004, 0.0042, 0x392a26, 87, 6)
        oval(facePoint(x - s * 1.4, 0.4, 7.2), 0.0009, 0.0009, 0.0009, 0xffdfbe, 87, 4)
        stroke(
          [
            [s * 17, -3, 1, 0.65],
            [s * 26, 1.7, 4, 1.1],
            [s * 35, 2.1, 4, 1.3],
            [s * 46, -1, 1.2, 0.6],
          ],
          tint(brow, 0.69)
        )
        stroke(
          [
            [s * 19, -4, 0.5, 0.42],
            [s * 31, -5, 2, 0.76],
            [s * 43, -3, 0.8, 0.4],
          ],
          tint(skin, 0.7)
        )
        stroke(
          [
            [s * 6, -42, 1, 0.68],
            [s * 10, -41, 1.6, 1.43],
            [s * 14, -40, 0.6, 0.45],
          ],
          tint(skin, 0.48)
        )
        stroke(
          [
            [0, -67, 3, 1.04],
            [s * 8, -67 + curve * 8, 3, 1.39],
            [s * 16, -67 + curve * 16, 2, 0.99],
            [s * 23, -67 + curve * 23, 0.5, 0.38],
          ],
          0x713d34
        )
      }
    }
    // Hair grows back from an asymmetric hairline and gathers at
    // the nape. Thin swept locks catch light on the silhouette.
    const cap = [
      [0.079, 0.106, -0.012, 0],
      [0.083, 0.113, -0.013, 0.037],
      [0.085, 0.114, -0.012, 0.065],
      [0.077, 0.104, -0.01, 0.089],
      [0.061, 0.084, -0.009, 0.107],
      [0.042, 0.057, -0.011, 0.119],
      [0.022, 0.03, -0.013, 0.125],
      [0.001, 0.001, -0.013, 0.127],
    ]
    function scalp(a, j, offset = 0) {
      const [r, d, z, y] = cap[j],
        l = cos(a),
        h = sin(a)
      const front = Math.max(0, l)
      const line =
        -0.046 -
        0.012 * bell((l + 0.84) / 0.5) +
        0.123 * front +
        0.009 * h +
        0.009 * sin(h * 4 + id) +
        0.0019 * cos(h * 13)
      const ripple = offset + 0.0028 * sin(h * 18 + id + l * 4) + 0.0014 * sin(a * 31 + id)
      return head([
        0.013 * (j / 7) ** 2 + h * (r * w + ripple),
        j === 0
          ? line
          : j === 1
            ? 0.014 + 0.071 * front
            : j === 2
              ? y + 0.029 * front
              : y + (0.009 * front * (7 - j)) / 4,
        z + l * (d + ripple) + (j === 0 ? 0.007 - 0.006 * front : 0),
      ])
    }
    loft(
      cap.map(([r, d, z, y]) => [0, y, z, r, d]),
      detail ? 22 : 9,
      hair,
      83,
      (x, y, z, r, d, h, l, j) => {
        const a = Math.atan2(h, l)
        return [...scalp(a, j), tint(hair, 0.88 + 0.14 * sin(a * 11 + id) + 0.072 * sin(a * 32) + 0.03 * j)]
      }
    )
    if (detail) {
      for (let i = 0; i < 16; i++) {
        const a = (i * 2 * PI) / 16 + 0.07 * sin(5.78 * i + id),
          t = 0.086 * sin(id) - 0.13
        const n = 3 + (i % 4),
          shade = tint(hair, 1.06 + 0.22 * cos(i * 2.86 + id))
        let left = scalp(a - 0.018, n, 0.001),
          right = scalp(a + 0.018, n, 0.001)
        for (let j = n - 1; j >= 0; j--) {
          const k = a + (n - j) * t * 0.35
          const low = scalp(k - 0.021, j, 0.0008)
          const high = scalp(k + 0.021, j, 0.0008)
          panel(left, right, low, shade, 83)
          panel(low, right, high, tint(shade, 0.91), 83)
          left = low
          right = high
        }
        const tip = add(scalp(a + n * t * 0.35, 0), [0.003, -0.004 - 0.002 * sin(4 * i), -0.002])
        panel(left, right, tip, tint(shade, 0.81), 83)
      }
    }
    if (cut) {
      const len = cut === 1 ? 0.169 : cut === 3 ? 0.21 : 0.084
      const back = [
        [0.031, 0.014, 0.011],
        [-0.018, 0.071, 0.053],
        [-0.036, 0.093, 0.068],
        [-0.084, 0.096, 0.069],
        [-len * 0.84, 0.094, 0.052],
        [-len * 1.13, 0.081, 0.043],
        [-len * 1.29, 0.058, 0.024],
        [-len * 1.38, 0.021, 0.013],
      ]
      loft(
        back.slice(0, cut === 2 ? 4 : 8).map(([y, r, d]) => [0, y, -0.071, r, d]),
        detail ? 14 : 8,
        hair,
        83,
        (x, y, z, r, d, h, l, j) =>
          head([x + r * h + 0.009 * sin(3 * h + j), y + 0.008 * h, z + d * l + 0.011 * sin(8 * h + id)])
      )
      if (cut === 2) oval([0.004, 0.079, -0.105], 0.057, 0.056, 0.057, hair, 83, 8, head)
      else
        for (const s of [-1, 1]) {
          const lock = (j, q) => {
            const f = j / 6
            return head([
              s * (0.069 + 0.017 * sin(4 * f) + 0.008 * cos(8 * f + q) + q * 0.018),
              0.061 - (len + 0.118 + 0.019 * cos(id + q * 3)) * f,
              0.013 + 0.041 * f + 0.021 * s * f + 0.02 * q + 0.011 * sin(f * 9 + id),
            ])
          }
          loft(
            Array.from({ length: 7 }, (_, j) => [0, 0, 0, 0.034 - 0.00086 * j * j, 0.034 - 0.00086 * j * j]),
            detail ? 9 : 6,
            hair,
            83,
            (x, y, z, r, d, h, l, j) => add(lock(j, 0), [r * h, 0, d * l])
          )
          if (detail)
            for (let i = 0; i < 5; i++) {
              const q = i * 0.35 - 0.82,
                shade = tint(hair, 1.12 + 0.27 * cos(3 * i + id))
              const path = (j) => add(lock(j, q), [s * (0.016 - 0.002 * j), 0, 0.017])
              for (let j = 1; j <= 6; j++)
                strand(path(j - 1), path(j), 0.007 - 0.001 * j, 0.0065 - 0.001 * j, shade, 83, 3)
            }
        }
    }
  })
  if (count * 20 > raw.byteLength) throw Error('Passenger mesh over capacity ' + count / 3)
  const vertices = D.createBuffer({
    size: count * 20,
    usage: GPUBufferUsage.VERTEX | GPUBufferUsage.COPY_DST,
  })
  D.queue.writeBuffer(vertices, 0, new Uint8Array(raw, 0, count * 20))
  return { vertices, count }
}
