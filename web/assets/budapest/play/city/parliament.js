// Procedural stonework, arches, roof and riverfront details shared by the GPU and wire passes.
function addParliamentDetails(rod, bar) {
  const ivory = 0xffebc8,
    stone = 0xd6bf99,
    gilt = 0xffcd78
  const bead = (a, b, r, m = 8.5) => bar(a, b, r, m === 9 ? ivory : stone, m, 5)
  const point = (x, z, i, r, y, n = 8) => {
    const a = (i * 2 * Math.PI) / n
    return [x + r * Math.sin(a), y, z + r * Math.cos(a)]
  }
  function collar(x, z, y, r, width, m, n = 8) {
    for (let i = 0; i < n; i++) bead(point(x, z, i, r, y, n), point(x, z, i + 1, r, y, n), width, m)
  }
  // Roll mouldings on the outer arrises of the octagonal tower stages.
  for (const s of [-1, 1]) {
    const x = s * 22.55
    for (const [y, r] of [
      [29.37, 4.8],
      [38.82, 4.96],
      [45.69, 4.09],
      [51.7, 3.35],
      [55, 2.62],
    ])
      collar(x, 49, y, r, 0.135, 9)
    for (let i = 0; i < 8; i++) {
      const at = (r, y) => point(x, 49, i, r, y)
      for (const [lo, hi, r] of [
        [29.3, 38.8, 4.68],
        [39.2, 45.5, 4.02],
        [45.7, 51.6, 3.19],
        [51.7, 55, 2.35],
      ]) {
        bead(at(r, lo), at(r, hi), 0.13, 9)
        const [u, y, v] = at(r, hi - 0.56)
        rod(u, y, v, 0.18, 0.38, 0.39, ivory, 8.5)
        rod(u, y + 0.39, v, 0.38, 0.17, 0.23, ivory, 9)
      }
      for (let j = 1; j <= 11; j++) {
        const [u, y, v] = at(2.71 - 0.19 * j, 55 + 1.1 * j)
        rod(u, y, v, 0.19, 0.055, 0.39, gilt, 8.75, 5)
      }
    }
    for (let j = 1; j <= 11; j++) collar(x, 49, 55.1 + 1.1 * j, 2.66 - 0.19 * j, 0.085, 9)
  }
  // Lantern and gilded ribs above the drum.
  for (const [y, r] of [
    [71.76, 3.68],
    [73.68, 2.63],
    [77.78, 1.68],
    [81.8, 1.25],
    [87.78, 0.63],
  ])
    collar(0, 14, y, r, 0.11, 9, 16)
  for (let i = 0; i < 8; i++) {
    const at = (r, y) => point(0, 14, i, r, y)
    bead(at(1.57, 73.71), at(1.46, 77.78), 0.14, 9)
    bead(at(1.46, 77.78), at(0.14, 90.64), 0.098, 9)
  }
  rod(0, 90.55, 14, 0.31, 0.16, 1.97, ivory, 9)
  rod(0, 93.12, 14, 0.19, 0.09, 2.97, ivory, 9)
  collar(0, 14, 92.8, 0.36, 0.103, 9)

  // Lead rolls over the chamber and end pavilion turret roofs.
  function turret(x, z, y, r, h) {
    for (const t of [0.295, 0.63]) collar(x, z, y + t * h, r * (t < 0.4 ? 1.03 : 0.53), 0.099, 9)
    for (let i = 0; i < 8; i += 2) {
      const at = (a, t) => point(x, z, i, r * a, y + h * t)
      bead(at(1, 0.305), at(0.47, 0.62), 0.085, 8.5)
      bead(at(0.55, 0.62), at(0.07, 0.935), 0.084, 9)
      const [u, b, v] = at(1, 0.26)
      rod(u, b, v, 0.25, 0.16, 1.2, stone, 8.5)
      rod(u, b + 1.2, v, 0.19, 0.015, 1.95, ivory, 9)
    }
  }
  for (const s of [-1, 1])
    for (const a of [-1, 1])
      for (const b of [-1, 1]) {
        turret(62 * s + 12.98 * a, 14 + 12.98 * b, 37.6, 2.67, 22.4)
        turret(115 * s + 10.42 * a, 35.5 + 10.3 * b, 25.88, 1.73, 17.18)
      }
  // Rounded beads project from the lips of existing string courses.
  function courses(x, z, dx, dz) {
    for (const y of [3.39, 9.49, 14.14, 24.69, 26.23]) {
      if (z === 37 && y === 9.49) continue
      const d = y < 10 ? 0.42 : 0.664,
        len = Math.hypot(dx, dz)
      const p = (t) => [x + t * dx - (d * dz) / len, y, z + t * dz + (d * dx) / len]
      bead(p(-1), p(1), 0.094, y > 13 ? 9 : 8.5)
    }
  }
  // Follow the five voussoir spans of Facade::vault at mid bevel.
  function arch(x, y, z, r, h) {
    for (const side of [-1, 1]) {
      const at = (a) => [
        x + (side * r * (Math.cos(a) - 0.34364575)) / 0.65635425,
        y + (h * Math.sin(a)) / 0.93909936,
        z,
      ]
      for (let i = 0; i < 5; i++) bead(at(0.244 * i), at(0.244 * (i + 1)), 0.095, 9)
    }
  }
  courses(0, 52, 19.25, 0)
  for (let j = -3; j <= 3; j++) arch(j * 5.5, 20.93, 53.21, 2.595, 3.33)
  for (let j = -3.5; j <= 3.5; j++) {
    const x = j * 5.5
    for (const y of [14.65, 20.87]) collar(x, 52.92, y, 0.365, 0.081, 9)
  }
  for (const s of [-1, 1]) {
    courses(s * 64.45, 37, 38.55, 0)
    courses(s * 115, 47, 12, 0)
    courses(s * 127, 35.5, 0, -s * 11.5)
    // Cresting seated on the copper caps of the hipped pavilion roofs.
    for (const side of [-1, 1]) {
      const z = 35.5 + side * 6.44
      const at = (j, h) => [115 * s + j, 35.71 + h, z]
      for (let j = -7; j < 7; j++) {
        bead(at(j, 0), at(j + 0.5, 0.58), 0.054)
        bead(at(j + 0.5, 0.58), at(j + 1, 0), 0.054)
        rod(115 * s + j + 0.5, 36.23, z, 0.105, 0.012, 0.39, gilt, 8.75, 5)
      }
    }
    for (let j = -7; j <= 7; j++) {
      const x = s * (64.45 + j * 5.14)
      if (Math.abs(j) === 2) continue
      arch(x, 10.15, 38.72, 2.44, 2.84)
      // Thin cusp surrounds over the three lancets in each wing bay.
      for (const k of [-1, 0, 1]) {
        const u = x + 1.28 * k,
          y = k ? 21.84 : 22.47
        for (const side of [-1, 1]) bead([u + 0.48 * side, y - 0.62, 37.33], [u, y + 0.07, 37.33], 0.076, 9)
      }
      if (j === 0 || Math.abs(j) === 4) continue
      for (const side of [-1, 1]) bead([x + side * 2.41, 26.19, 37.24], [x, 31.35, 36.48], 0.083, 8.5)
      rod(x, 31.94, 36.39, 0.133, 0.025, 0.85, gilt, 8.75, 5)
    }
  }
}

// River elevation in Parliament.h coordinates. All offsets in metres.
function addLoggia(rod, bar) {
  const chalk = 0xf5e5c9,
    stone = 0xd9c5a7,
    patina = 0xb8a383
  const sides = [-1, 1]
  function bead(a, b, r, c = stone, m = 8.5, n = 4) {
    bar(a, b, r, c, m, n)
  }
  // Same two-centred profile as Facade::arch and Facade::vault.
  function hood(x, y, z, r, h, t, c, n = 5) {
    for (const s of sides) {
      const point = (a) => [
        x + (s * r * (Math.cos(a) - 0.34364575)) / 0.65635425,
        y + (h * Math.sin(a)) / 0.93909936,
        z,
      ]
      for (let i = 0; i < n; i++) bead(point((i * 1.22) / n), point(((i + 1) * 1.22) / n), t, c)
    }
  }
  function capital(x, y, z, r) {
    const band = (dy, a, b, h, c, m = 8.5) => rod(x, y + dy, z, a * r, b * r, h, c, m, 8)
    band(-0.36, 0.68, 0.84, 0.09, stone)
    band(-0.27, 0.76, 0.96, 0.2, patina)
    band(-0.07, 1, 1.06, 0.09, chalk)
    band(0.02, 1.06, 0.91, 0.07, stone)
    for (const s of sides)
      bead(
        [x + s * r * 0.36, y - 0.3, z + r * 0.62],
        [x + s * r * 0.54, y - 0.05, z + r * 0.86],
        0.071,
        chalk
      )
  }
  // Each figure is cut from the same stone stock. Change the pose,
  // headwear, cloak, hair and attributes rather than repeating silhouettes.
  function niche(x, y, z, i) {
    const seed =
      Math.abs(x) < 19 ? [1, 8, 7, 2, 5, 12][i - 1] : (i * 5 + Math.round(Math.abs(x)) + (x < 0 ? 3 : 0)) % 13
    const side = seed % 2 ? 1 : -1,
      kind = seed % 4,
      tilt = 0.087 * Math.sin(2.4 * seed)
    const p = (a, b, c) => [x + side * a + tilt * Math.max(0, b - 0.27), y + b, z + c]
    const post = (a, b, c, r, t, h, col = stone, m = 8.5, n = 7) => rod(...p(a, b, c), r, t, h, col, m, n)
    const stroke = (a, b, r, col = stone, m = 8.5) => bead(p(...a), p(...b), r, col, m, 5)
    const dark = 0xa48860,
      plinth = 0xd1b78e
    post(0, -0.54, 0.035, 0.126, 0.425, 0.41, patina)
    post(0, -0.13, 0.035, 0.427, 0.487, 0.13, plinth)
    post(0, 0, 0.035, 0.495, 0.469, 0.125, chalk)
    post(0, 0.125, 0.035, 0.45, 0.36, 0.067, stone)
    // A pleated cloak over a tunic, drawn around the raised knee.
    for (const d of sides) {
      post(d * 0.13, 0.175, 0.204, 0.128, 0.113, 0.143, dark)
      post(d * 0.13, 0.21, 0.287, 0.109, 0.087, 0.078, stone)
    }
    post(0, 0.273, 0.045, 0.3, 0.219, 0.81, plinth)
    post(0, 1.06, 0.053, 0.215, 0.29, 0.427, stone)
    post(0, 1.487, 0.055, 0.294, 0.322, 0.1, patina)
    post(0, 1.587, 0.061, 0.322, 0.141, 0.174, plinth)
    for (let j = -3; j <= 3; j++) {
      const a = j * 0.086 + 0.049 * Math.cos(seed),
        b = j * 0.057 + 0.051 * Math.sin(seed)
      const knot = [b, 0.93 + 0.142 * Math.cos(seed + j), 0.292 - 0.012 * j * j]
      stroke([a, 0.268, 0.33 - 0.014 * j * j], knot, 0.047 + (j % 2 ? 0.009 : 0), j % 2 ? patina : stone)
      stroke(knot, [b - 0.038, 1.32, 0.29 - 0.015 * j * j], 0.039, j % 2 ? patina : stone)
    }
    for (let j = 0; j < 4; j++) {
      const h = 1.55 - (kind === 2 ? 0.083 : 0.123) * j
      stroke([-0.26, h + 0.111, 0.194], [-0.07, h - 0.07, 0.339], 0.059, stone)
      stroke([-0.07, h - 0.07, 0.339], [0.252, h - 0.143, 0.18], 0.054, patina)
    }
    const left = kind === 3 ? [-0.12, 1.48, 0.414] : [-0.31, 1.21 + 0.085 * kind, 0.4]
    const right = kind === 2 ? [0.239, 0.826, 0.252] : [0.09 + 0.052 * kind, 1.19 - 0.091 * kind, 0.419]
    if (kind === 3) {
      stroke([-0.28, 1.565, 0.182], [0.155, 1.035, 0.366], 0.092, plinth)
      stroke([-0.24, 1.649, 0.211], [0.225, 1.181, 0.351], 0.053, stone)
    }
    if (kind === 2) {
      stroke([0.236, 0.388, 0.255], [0.239, 1.025, 0.241], 0.048, dark)
      stroke([0.115, 0.818, 0.242], [0.368, 0.818, 0.25], 0.035, stone)
    }
    for (const d of sides) {
      const elbow = [d * (0.293 + 0.035 * Math.sin(seed)), 1.16 + 0.019 * d, 0.173]
      const wrist = d < 0 ? left : right
      stroke([d * 0.217, 1.588, 0.123], elbow, 0.105, plinth)
      stroke(elbow, wrist, 0.083, stone)
      post(...wrist, 0.069, 0.059, 0.13, chalk)
    }
    // Head, turned face, brow and hair. Shallow cuts pick up the side light.
    const turn = 0.055 * Math.cos(seed)
    post(0, 1.707, 0.104, 0.112, 0.121, 0.109, dark)
    post(turn, 1.787, 0.126, 0.095, 0.151, 0.123, stone)
    post(turn, 1.909, 0.12, 0.151, 0.142, 0.132, stone)
    post(turn, 2.039, 0.116, 0.143, 0.091, 0.093, patina)
    post(turn * 1.66, 1.862, 0.265, 0.033, 0.013, 0.09, chalk)
    for (const d of sides) {
      stroke([turn * 1.7, 1.964, 0.253], [turn + d * 0.089, 1.953, 0.236], 0.022, patina)
      stroke([turn + d * 0.113, 2.026, 0.132], [d * 0.151, 1.776, 0.053], 0.056, patina)
      if (kind !== 2)
        stroke([turn + d * 0.083, 1.843, 0.228], [turn, 1.691 + 0.042 * kind, 0.271], 0.045, patina)
    }
    if (kind === 0) {
      post(turn, 2.023, 0.137, 0.17, 0.111, 0.111, stone)
      post(turn, 2.128, 0.137, 0.112, 0.009, 0.126, stone)
      stroke([-0.29, 0.185, 0.382], [-0.34, 2.29, 0.407], 0.031, dark)
      post(-0.34, 2.28, 0.407, 0.066, 0.009, 0.19, stone)
    } else if (kind === 1) {
      post(turn, 2, 0.119, 0.166, 0.18, 0.135, plinth)
      for (let j = -2; j <= 2; j++)
        post(turn + j * 0.078, 2.12, 0.27 - 0.024 * j * j, 0.037, 0.009, 0.112, stone)
      post(0.169, 1.216, 0.452, 0.119, 0.098, 0.152, stone)
      post(0.169, 1.366, 0.452, 0.094, 0.012, 0.099, stone)
      stroke([-0.31, 0.178, 0.38], [-0.312, 1.742, 0.407], 0.036, patina)
    } else if (kind === 2) {
      post(turn, 2, 0.109, 0.16, 0.004, 0.286, stone, 8.5, 5)
      stroke([-0.29, 0.191, 0.394], [-0.321, 2.082, 0.414], 0.035, patina)
      stroke([-0.453, 1.964, 0.411], [-0.185, 1.964, 0.411], 0.03, plinth)
    } else {
      post(turn, 1.99, 0.096, 0.162, 0.189, 0.087, patina)
      post(turn, 2.074, 0.096, 0.187, 0.03, 0.126, stone)
    }
    if (kind === 0 || kind === 3) {
      post(0.198, 0.469, 0.406, 0.027, 0.236, 0.32, plinth, 8.5, 6)
      post(0.198, 0.788, 0.406, 0.236, 0.209, 0.274, stone, 8.5, 6)
      stroke([0.198, 0.702, 0.606], [0.198, 1.024, 0.606], 0.034, patina)
      stroke([0.087, 0.93, 0.606], [0.309, 0.93, 0.606], 0.028, patina)
    }
    for (const d of sides) {
      post(d * 0.49, 0.06, -0.16, 0.079, 0.062, 2.49, stone, 8.5, 5)
      post(d * 0.49, 2.35, -0.16, 0.073, 0.141, 0.163, plinth, 8.5, 5)
      stroke([d * 0.49, 2.49, -0.15], [0, 2.89, 0.48], 0.079, stone)
      stroke([d * 0.469, 2.51, 0.143], [0, 2.86, 0.43], 0.056, patina)
      post(d * 0.38, 2.66, 0.115, 0.122, 0.014, 0.73, stone, 8.5, 6)
    }
    post(0, 2.59, -0.047, 0.422, 0.534, 0.208, patina)
    post(0, 2.798, -0.047, 0.543, 0.515, 0.126, stone)
    post(0, 2.924, -0.047, 0.51, 0.066, 1.23, plinth)
    post(0, 4.076, -0.047, 0.11, 0.012, 0.34, chalk)
    for (let j = 0; j < 4; j++) {
      const r = 0.452 - j * 0.093
      post(0, 3.113 + j * 0.25, -0.047, r + 0.048, r, 0.051, stone)
      for (const d of sides)
        post(r * d * 0.682, 3.104 + j * 0.25, r * 0.749 - 0.05, 0.048, 0.009, 0.163, stone, 8.5, 4)
    }
  }

  function rail(x, y, z, w, count) {
    // Cut stone chevrons between existing balusters.
    const dx = w / count
    for (let i = 0; i < count; i++) {
      const u = x - w / 2 + (i + 0.5) * dx
      for (const s of sides) bead([u + s * dx * 0.5, y + 0.53, z + 0.05], [u, y + 0.95, z + 0.05], 0.061)
    }
    bead([x - w / 2, y + 1.09, z + 0.2], [x + w / 2, y + 1.09, z + 0.2], 0.067, chalk)
  }
  function verge(x, y, z, half, h, dz) {
    for (const s of sides) {
      const p = (t, d) => [x + s * half * (1 - t), y + t * h, z + t * dz + d]
      bead(p(0, 0.09), p(1, 0.09), 0.121, stone)
      bead(p(0.06, 0.16), p(0.96, 0.16), 0.057, chalk)
      for (let i = 1; i < 6; i++) {
        const [u, v, w] = p(i / 6, 0.11)
        bead([u, v, w], [u + s * 0.136, v + 0.22, w + 0.06], 0.079, stone)
      }
    }
    rod(x, y + h, z + dz + 0.09, 0.148, 0.059, 0.74, stone, 8.5)
    rod(x, y + h + 0.72, z + dz + 0.09, 0.114, 0.01, 0.32, chalk, 8.5)
  }
  for (let i = -3; i <= 3; i++) {
    const x = i * 5.5

    hood(x, 20.93, 53.1, 2.455, 3.19, 0.094, patina)
    hood(x, 20.93, 53.22, 2.735, 3.47, 0.067, chalk)
    verge(x, 28.37, 52.25, 2.695, 4.2, 0)
    for (const s of sides) {
      const u = x + s * 1.962
      capital(u, 21.22, 53.08, 0.21)
      bead([u, 21.29, 53.08], [x + s * 2.45, 21.81, 53.13], 0.096)
    }
    for (let j = -2; j <= 2; j++) hood(x + j * 0.88, 27.876, 52.26, 0.42, 0.494, 0.053, stone, 3)
  }
  for (let i = -3.5; i <= 3.5; i++) {
    const x = i * 5.5
    capital(x, 21.13, 52.92, 0.515)
    if (Math.abs(i) < 3) niche(x, 16.03, 53.24, i + 3.5)
  }
  for (const s of sides) {
    for (let i = -7; i <= 7; i++) {
      const x = s * (64.45 + 5.14 * i)
      if (Math.abs(i) === 2) {
        verge(x, 28.05, 38.94, 2.57, 6.14, 0)
        continue
      }
      rail(x, 13.85, 38.25, 5.14, 9)
      if (i === 0 || Math.abs(i) === 4) verge(x, 26.27, 37.25, 2.519, 4.94, 0)
      else verge(x, 26.19, 37.15, 2.411, 5.16, -0.76)
    }
    for (let i = -7.5; i <= 7.5; i++) {
      const x = s * (64.45 + 5.14 * i)
      capital(x, 10.1, 38.23, 0.59)
      if (Math.abs(i) === 0.5 || Math.abs(i) === 4.5 || Math.abs(i) === 6.5) niche(x, 16.14, 37.69, i + 7.5)
    }
  }
}

// Limestone surrounds on the seven central river bays.
function addCarving(rod, bar) {
  const trim = 0xeedabc,
    stone = 0xd7c3a4,
    worn = 0xb59e81,
    shade = 0x89715b
  const line = (a, b, r, c, m = 8.5) => bar(a, b, r, c, m, 4)
  function ledge(x, y, z, w, r, c, m = 8.5) {
    line([x - w / 2, y, z], [x + w / 2, y, z], r, c, m)
  }
  function rose(x, y, z, r) {
    // Eight lobes follow the glazing in the gable behind the bevel.
    function rim(scale, d, w, c, m, lobes = 0) {
      const count = lobes ? 32 : 18
      function point(i) {
        const a = (2 * Math.PI * i) / count
        const radius = r * (scale - lobes * Math.cos(8 * a))
        return [x + radius * Math.cos(a), y + radius * Math.sin(a), z + d * r]
      }
      for (let j = 0; j < count; j++) line(point(j), point(j + 1), w * r, c, m)
    }
    rim(0.74, 0.19, 0.142, 0x392e2a, 8)
    rim(0.97, 0.15, 0.136, worn, 8.5)
    rim(1.105, 0.195, 0.079, trim, 8.5)
    rim(0.793, 0.327, 0.054, stone, 8.5, 0.081)
  }
  for (let i = -3; i <= 3; i++) {
    const x = i * 5.5
    rose(x, 29.84, 52.28, 0.8085)
    // The two lights share a central shaft and a layered pointed hood.
    const spring = 8.6 - 1.4025 * 1.24
    for (const s of [-1, 1]) {
      const u = x + s * 1.57
      rod(u, 4.26, 52.24, 0.14, 0.11, spring - 4.26, stone, 8.5)
      rod(u, spring - 0.17, 52.24, 0.115, 0.205, 0.17, trim, 8.5)
      rod(u, 4.27, 52.24, 0.19, 0.137, 0.29, worn, 8.5)
      function hood(offset, z, r, c, m) {
        const at = (j) => {
          const a = (1.22 * j) / 6
          return [
            x + (s * (1.4025 + offset) * (Math.cos(a) - 0.34364575)) / 0.65635425,
            spring + ((1.7391 + offset) * Math.sin(a)) / 0.93909936,
            z,
          ]
        }
        for (let j = 0; j < 6; j++) line(at(j), at(j + 1), r, c, m)
      }
      hood(0.094, 52.221, 0.102, worn, 8.5)
      hood(0.206, 52.307, 0.096, trim, 8.5)
      hood(0.33, 52.079, 0.092, shade, 8.25)
      hood(0.42, 52.054, 0.072, stone, 8.5)
      const v = x + s * 1.19
      rod(v, 4.3, 52.15, 0.087, 0.065, 2.64, stone, 8.5, 5)
      rod(v, 6.91, 52.15, 0.08, 0.135, 0.13, trim, 8.5)
    }
    rod(x, 4.29, 52.253, 0.1, 0.073, 2.6, trim, 8.5)
    rod(x, 6.88, 52.253, 0.074, 0.165, 0.18, stone, 8.5)
    ledge(x, 4.26, 52.474, 3.34, 0.069, trim)
    ledge(x, 4.098, 52.32, 3.23, 0.073, worn)

    // Paired mouldings across lintels, squared jambs and flared capitals.
    for (const j of [-1.5, -0.5, 0.5, 1.5]) {
      const u = x + j * 1.155
      rod(u, 10.43, 52.087, 0.195, 0.164, 2.39, stone, 8.5, 4)
      rod(u, 10.46, 52.228, 0.068, 0.058, 2.27, trim, 8.5, 5)
      rod(u, 12.67, 52.113, 0.16, 0.247, 0.21, worn, 8.5, 4)
      rod(u, 12.88, 52.113, 0.25, 0.25, 0.11, trim, 8.5, 4)
      rod(u, 10.39, 52.113, 0.23, 0.16, 0.22, stone, 8.5, 4)
    }
    ledge(x, 10.36, 52.094, 3.98, 0.159, stone)
    ledge(x, 10.432, 52.219, 4.02, 0.074, trim)
    ledge(x, 13.016, 52.11, 3.97, 0.143, shade, 8.25)
    ledge(x, 13.164, 52.149, 4.08, 0.193, stone)
    ledge(x, 13.273, 52.298, 4.16, 0.084, trim)
    for (const s of [-1, 1]) {
      const u = x + s * 0.77
      ledge(u, 2.69, 52.06, 1.23, 0.091, stone)
      ledge(u, 2.755, 52.114, 1.29, 0.046, trim)
    }
  }
  // Continuous plinth and drip edges below the sill and clerestory.
  for (const y of [3.39, 9.49]) {
    ledge(0, y - 0.17, 52.239, 38.5, 0.109, worn)
    ledge(0, y + 0.115, 52.413, 38.5, 0.066, trim)
  }
  ledge(0, 1.417, 52.456, 38.5, 0.087, stone)
}

// Parliament.h local metres. Every bay is drawn tangent to its own facet.
function addDrum(rod, bar) {
  const { sin, cos, PI } = Math
  const stone = 0xd3b582,
    cream = 0xf9dca2,
    ochre = 0xba945e,
    bronze = 0x886435
  const sides = [-1, 1]
  function frame(x, z, a) {
    const u = sin(a),
      v = cos(a)
    return (s, y, r) => [x + u * r + v * s, y, z + v * r - u * s]
  }
  function bead(a, b, r, c = stone, m = 8.5) {
    bar(a, b, r, c, m, 4)
  }
  function post([x, y, z], r, t, h, c = stone, m = 8.5) {
    rod(x, y, z, r, t, h, c, m, 5)
  }
  function band(x, z, n, y, r, w, c, m = 8.5) {
    const at = (i) => frame(x, z, (i * 2 * PI) / n)(0, y, r)
    for (let i = 0; i < n; i++) bead(at(i), at(i + 1), w, c, m)
  }
  // A hollow chamfer at the impost, then a projecting leaf capital.
  function shaft(p, s, r, y, h, w) {
    post(p(s, y, r), 1.35 * w, w, 0.22, ochre)
    post(p(s, y + 0.2, r), w, 0.94 * w, h - 0.42)
    post(p(s, y + h - 0.24, r), w, 1.59 * w, 0.17, cream)
    post(p(s, y + h - 0.07, r), 1.61 * w, 1.47 * w, 0.085, bronze, 8.25)
  }
  function cusp(p, s, r, y, w, h, b, c = stone, m = 8.5) {
    for (const d of sides) {
      const knee = p(s + 0.725 * w * d, y + 0.61 * h, r)
      bead(p(s + d * w, y, r), knee, b, c, m)
      bead(knee, p(s, y + h, r), b, c, m)
    }
  }
  function finial(p, r, y, w, h) {
    post(p(0, y, r), w * 0.64, w, 0.22 * h, ochre)
    post(p(0, y + 0.22 * h, r), w, w * 0.47, 0.14 * h, cream)
    post(p(0, y + 0.36 * h, r), w * 0.47, 0.005, 0.64 * h, 0xeec580, 8.75)
  }

  // The original eight spokes fall midway between petal tips. Join
  // adjacent spokes with a lobed head, leaving the dark glazing visible.
  function rose(p) {
    const at = (a, r, z) => p(cos(a) * r, 47.4 + sin(a) * r, z)
    for (let i = 0; i < 24; i++) {
      const a = (i * PI) / 12,
        b = ((i + 1) * PI) / 12
      bead(at(a, 1.78, 15.12), at(b, 1.78, 15.12), 0.125, bronze, 8.25)
      bead(at(a, 1.91, 15.13), at(b, 1.91, 15.13), 0.095, cream)
    }
    for (let i = 0; i < 8; i++) {
      const a = (i * PI) / 4
      for (const d of sides) {
        const shoulder = at(a + d * 0.246, 1.29, 15.25)
        bead(at(a + (d * PI) / 8, 0.81, 15.25), shoulder, 0.078)
        bead(shoulder, at(a, 1.49, 15.25), 0.078, cream)
      }
      bead(at(a, 0.46, 15.29), at(a + PI / 4, 0.46, 15.29), 0.073, cream)
    }
  }

  for (const [y, r, w, c, m] of [
    [44.56, 15.92, 0.14, bronze, 8.25],
    [45.07, 15.88, 0.11, cream],
    [49.84, 15.7, 0.145, bronze, 8.25],
    [50.38, 15.79, 0.114, cream],
    [53.72, 15.63, 0.145, bronze, 8.25],
    [54.28, 15.7, 0.11, cream],
  ])
    band(0, 14, 16, y, r, w, c, m)

  for (let i = 0; i < 16; i++) {
    const a = (i * PI) / 8,
      p = frame(0, 14, a + PI / 16),
      edge = frame(0, 14, a)
    rose(p)
    for (let j = -2; j <= 2; j++) {
      const s = j * 0.965
      cusp(p, s, 15.206, 52.98, 0.423, 0.505, 0.071, cream)
      bead(p(s - 0.38, 50.63, 15.14), p(s + 0.38, 50.63, 15.14), 0.081, ochre)
    }
    for (let j = -2.5; j <= 2.5; j++) shaft(p, j * 0.965, 15.175, 50.39, 2.62, 0.105)
    for (const d of sides) {
      shaft(p, d * 2.62, 15.26, 45.11, 4.64, 0.133)
      shaft(p, d * 2.17, 16.49, 31.56, 11.12, 0.135)
      bead(p(d * 2.2, 42.51, 16.45), p(0, 45.34, 16.45), 0.113, ochre, 8.25)
      bead(edge(0.45 * d, 37.45, 16.02), edge(0.45 * d, 53.69, 16.02), 0.122, ochre)
      bead(edge(0.44 * d, 39.21, 19.64), edge(0.44 * d, 44.59, 16.08), 0.128, cream)
      // Narrow crocket leaves along the projecting buttress pinnacle.
      for (let k = 0; k < 4; k++) {
        const y = 55.48 + 0.74 * k,
          x = d * (0.5 - 0.12 * k)
        bead(edge(x, y, 15.62), edge(x + d * 0.19, y + 0.28, 15.62), 0.098, cream)
      }
      shaft(p, d * 0.77, 14.995, 54.99, 1.31, 0.096)
    }
    finial(edge, 15.62, 58.55, 0.155, 0.94)
    finial(p, 14.92, 57.07, 0.116, 0.83)
    // Curved roof ribs have a narrow bronze lip inset from each edge.
    for (const d of sides) {
      const rib = (t) =>
        edge(
          0.23 * d,
          54.15 + 18.45 * sin(1.21 * t) + 0.25 * t,
          14.94 * cos(1.34 * t) + 0.314 * (1 - 0.59 * t)
        )
      for (let k = 0; k < 14; k++) bead(rib(k / 14), rib((k + 1) / 14), 0.061, ochre)
    }
    // The small crown below the lantern follows the last shell segment.
    cusp(p, 0, 4.17, 70.96, 0.89, 0.97, 0.092, ochre)
    finial(edge, 14.94 * cos(1.34 * 0.86) + 0.06, 54.15 + 18.45 * sin(1.21 * 0.86) + 1.23, 0.143, 0.84)
  }
  band(0, 14, 16, 71.32, 4.26, 0.09, ochre)
  // Open arcade on the lantern, carrying a stepped copper cap.
  for (let i = 0; i < 8; i++) {
    const p = frame(0, 14, (i * PI) / 4)
    for (const d of sides) {
      shaft(p, 0.35 * d, 1.68, 73.69, 1.85, 0.078)
      bead(p(0.35 * d, 75.49, 1.68), p(0, 76.09, 1.65), 0.083, cream)
      bead(p(0.35 * d, 75.49, 1.68), p(0, 77.52, 1.4), 0.064, ochre)
    }
    finial(p, 2.09, 77.16, 0.115, 0.82)
    for (let k = 0; k < 6; k++) {
      const r = 1.65 - 0.21 * k,
        y = 77.78 + 2 * k
      bead(p(0, y, r - 0.095), p(0, y + 0.26, r + 0.129), 0.076, stone)
    }
  }
  for (let k = 1; k < 12; k++)
    if (k !== 4 && k !== 10) band(0, 14, 16, 77.76 + k, 1.7 - 0.105 * k, 0.063, k % 2 ? ochre : stone)
  band(0, 14, 8, 76.37, 2.12, 0.084, cream)
  band(0, 14, 8, 72.34, 2.45, 0.129, ochre)
  band(0, 14, 8, 73.28, 2.64, 0.093, cream)

  for (const d of sides) {
    const x = 22.55 * d
    // Recessed bands below the existing projecting rolls and an inset
    // second course at each change in tower diameter.
    for (const [y, r, wall] of [
      [29, 4.8, 4.46],
      [38.78, 4.93, 4.39],
      [45.38, 4.06, 3.68],
      [51.49, 3.32, 2.88],
      [54.8, 2.65, 2.18],
    ]) {
      band(x, 49, 8, y - 0.065, r, 0.119, bronze, 8.25)
      band(x, 49, 8, y - 0.41, wall + 0.036, 0.114, ochre)
      for (let j = 0; j < 8; j++) {
        const p = frame(x, 49, ((j + 0.5) * PI) / 4)
        for (const side of sides) {
          const s = side * wall * 0.257
          bead(p(s, y - 0.52, wall * 0.92), p(s, y - 0.04, r * 0.92), 0.132, stone)
        }
      }
    }
    for (let i = 0; i < 8; i++) {
      const p = frame(x, 49, ((i + 0.5) * PI) / 4),
        edge = frame(x, 49, (i * PI) / 4)
      for (const [r, w, y, h, rise] of [
        [4.42, 1.025, 29.55, 6.71, 1.25],
        [3.79, 0.75, 40.36, 3.19, 0.892],
        [2.97, 0.449, 46.8, 3.24, 0.51],
        [2.37, 0.42, 52.29, 1.9, 0.496],
      ]) {
        for (const s of sides) shaft(p, s * w, r, y, h, 0.102)
        cusp(p, 0, r, y + h, w, rise, 0.102, cream)
        bead(p(-w - 0.11, y - 0.05, r), p(w + 0.11, y - 0.05, r), 0.094, ochre)
        if (w > 0.44) {
          bead(p(0, y, r - 0.086), p(0, y + h - 0.42, r - 0.086), 0.062, ochre)
          for (const s of sides)
            cusp(p, 0.367 * w * s, r - 0.086, y + h - 0.42, w * 0.367, 0.47 * w, 0.054, stone)
        }
      }
      for (const [lo, hi, r] of [
        [29.4, 38.41, 4.68],
        [39.31, 45.24, 4.02],
        [45.82, 51.4, 3.18],
      ]) {
        for (const s of sides) {
          bead(edge(0.201 * s, lo, r), edge(0.201 * s, hi, r), 0.075, ochre, 8.25)
          bead(edge(0.202 * s, hi - 0.97, r), edge(0.41 * s, hi - 0.39, r + 0.14), 0.122, cream)
        }
        post(edge(0, lo, r), 0.301, 0.221, 0.43)
        post(edge(0, hi - 1.14, r), 0.18, 0.247, 0.18, ochre)
      }
      // Hooked tips meet the existing bosses at the eleven copper courses.
      for (let j = 1; j <= 11; j++) {
        const r = 2.71 - 0.19 * j,
          y = 55 + 1.1 * j,
          w = 0.225 - 0.009 * j
        bead(edge(0, y + 0.15, r), edge(0, y + 0.39, r + w), 0.098, cream)
        post(edge(0, y + 0.363, r + w), 0.118, 0.01, 0.266, ochre)
      }
      for (const [r, y, w] of [
        [4.37, 40.51, 0.25],
        [3.52, 47.66, 0.175],
        [2.73, 53.82, 0.145],
      ]) {
        for (const s of sides) {
          bead(edge(s * w, y, r), edge(s * (w + 0.16), y + 0.29, r), 0.092, cream)
          bead(edge(s * w * 0.48, y + 0.74, r), edge(s * (w * 0.48 + 0.12), y + 0.98, r), 0.077, stone)
        }
      }
    }
    band(x, 49, 8, 68.25, 0.36, 0.092, cream)
    band(x, 49, 8, 69.67, 0.39, 0.074, cream)
    post([x, 70.24, 49], 0.19, 0.255, 0.21, stone)
    post([x, 70.45, 49], 0.255, 0.069, 0.45, cream)
  }

  // Octagonal chamber turrets. Gold finials and leaded facets pick up
  // the light at grazing angles without filling the whole roof with gold.
  for (const sign of sides) {
    const cx = 62 * sign
    for (let i = 0; i < 4; i++) {
      const p = frame(cx, 14, (i * PI) / 2)
      for (let j = -2; j <= 2; j++) {
        const u = j * 4.61
        for (const d of sides) {
          bead(p(u + 2.24 * d, 39.86, 15.2), p(u, 43.15, 15.2), 0.099, ochre, 8.25)
          bead(p(u + 1.86 * d, 40.13, 15.13), p(u, 42.88, 15.13), 0.096, cream)
          shaft(p, u + d * 1.98, 15.24, 28.08, 7.28, 0.117)
        }
        cusp(p, u, 15.25, 35.28, 1.98, 2.43, 0.121, cream)
        finial((s, y, r) => p(s + u, y, r), 15.08, 44.32, 0.147, 0.92)
      }
      // Hip roof falls 8.45 m over a 5.42 m run.
      for (let j = 1; j <= 7; j++) {
        const t = j / 8,
          y = 40 + 8.45 * t,
          r = 15 - 5.42 * t
        bead(p(-r, y, r), p(r, y, r), 0.049, bronze, 8.25)
      }
      for (let j = -6; j <= 6; j++) bead(p(2.28 * j, 40.09, 15), p(j * 1.46, 48.49, 9.58), 0.057, ochre)
    }
    for (const dx of sides)
      for (const dz of sides) {
        const x = cx + dx * 12.98,
          z = 14 + dz * 12.98
        for (const [y, r, w, c, m] of [
          [43.33, 2.82, 0.15, bronze, 8.25],
          [43.65, 3.034, 0.145, cream],
          [47.13, 2.12, 0.091, ochre],
          [50.57, 1.46, 0.099, ochre],
          [52.17, 1.375, 0.089, cream],
          [55.61, 0.724, 0.081, stone],
          [58.18, 0.312, 0.078, cream],
        ])
          band(x, z, 8, y, r, w, c, m)
        for (let i = 0; i < 8; i++) {
          const p = frame(x, z, (i * PI) / 4)
          if (i % 2) {
            bead(p(0, 44.39, 2.682), p(0, 51.48, 1.32), 0.081, stone)
            bead(p(0, 51.48, 1.46), p(0, 58.57, 0.161), 0.074, cream)
          }
          post(p(0, 43.61, 2.727), 0.273, 0.211, 0.71, ochre)
          post(p(0, 44.32, 2.727), 0.218, 0.308, 0.21, cream)
          if (dz < 0) post(p(0, 44.53, 2.727), 0.25, 0.012, 1.83, stone)
          for (const [r, y] of [
            [2.11, 47.13],
            [1.41, 50.57],
            [1.36, 52.17],
            [0.71, 55.61],
          ]) {
            bead(p(0, y, r - 0.074), p(0, y + 0.267, r + 0.144), 0.082, cream)
          }
        }
        post([x, 58.64, z], 0.149, 0.24, 0.36, ochre)
        post([x, 59, z], 0.24, 0.1, 0.29, cream)
        post([x, 59.29, z], 0.106, 0.006, 1.15, 0xecc47b, 8.75)
      }
  }
}

// Copperwork in the sixteen bays between the existing principal roof ribs.
function addStraps(rod, bar) {
  const { sin, cos, PI, hypot } = Math
  const patina = 0x755033,
    copper = 0xb78950,
    leaf = 0xe3b765,
    gold = 0xf4cc85
  const step = PI / 8
  function at(a) {
    const u = sin(a),
      v = cos(a)
    return (x, y, r) => [r * u + x * v, y, 14 + r * v - x * u]
  }
  function roll(a, b, w, c = leaf, m = 8.5) {
    bar(a, b, w, c, m, 5)
  }
  function stud([x, y, z], w, t, h, c = leaf, m = 8.5) {
    rod(x, y, z, w, t, h, c, m, 5)
  }

  // Interpolate on the actual 14 flat courses, including the roof pitch.
  // Each offset is measured along the outward normal, even near the top.
  function course(t) {
    const k = Math.floor(14 * t),
      f = 14 * t - k
    const y = (j) => 54.15 + 18.45 * sin((1.21 * j) / 14),
      r = (j) => 14.94 * cos((1.34 * j) / 14)
    const dy = y(k + 1) - y(k),
      dr = r(k + 1) - r(k),
      len = hypot(dy, dr)
    return (p, x, d) => p(x, y(k) + f * dy - (d * dr) / len, r(k) + f * dr + (d * dy) / len)
  }
  for (let i = 0; i < 16; i++) {
    const a = i * step,
      rib = at(a),
      mid = at(a + step / 2)
    // Rolled central seam above the original beam, between its two lips.
    const seam = (t) => course(t)(rib, 0, 0.324)
    for (let j = 1; j < 14; j++) roll(seam(j / 14), seam((j + 1) / 14), 0.09, copper)
    for (const t of [0.235, 0.326, 0.463, 0.548, 0.682, 0.755, 0.83]) {
      const q = course(t)
      roll(q(rib, -0.313, 0.314), q(rib, 0.313, 0.314), 0.081, patina, 8.25)
      roll(q(rib, 0, 0.331), q(rib, 0, 0.515), 0.123, leaf)
      roll(q(rib, -0.068, 0.494), q(rib, 0.068, 0.494), 0.081, gold, 8.75)
    }
    // Rows of stamped copper rosettes on the panels. Their centres lie
    // halfway across the roof facets, so compensate for each facet chord.
    for (const t of [0.326, 0.548, 0.755]) {
      const q = course(t)
      for (let j = 0; j < 4; j++) {
        const p = at(a + (step * (j + 0.5)) / 4)
        const size = t > 0.7 ? 0.144 : 0.19
        roll(q(p, 0, -0.036), q(p, 0, 0.149), size, patina, 8.25)
        roll(q(p, -size * 1.19, 0.105), q(p, size * 1.19, 0.105), 0.074, copper)
        roll(q(p, 0, 0.121), q(p, 0, 0.226), size * 0.56, leaf)
        stud(q(p, 0, 0.208), 0.079, 0.005, 0.117, gold, 8.75)
      }
    }

    // Pointed hoods spring directly from the slope. Tie each ridge and
    // both eaves back into the roof so the returns read from side views.
    const hood = (s, h, d = 0) => mid(s, 68.95 + h, 7.72 + d)
    roll(hood(-0.82, 0), hood(0.82, 0), 0.143, patina, 8.25)
    roll(hood(-0.8, 0.17), hood(0.8, 0.17), 0.096, leaf)
    for (const d of [-1, 1]) {
      const foot = hood(0.58 * d, 0.17),
        spring = hood(0.58 * d, 0.81),
        tip = hood(0, 1.78)
      roll(foot, spring, 0.128, leaf)
      roll(spring, tip, 0.139, gold)
      roll(spring, hood(0.58 * d, 0.81, -1.48), 0.152, copper)
      // Overlapping copper rolls close the hood over the recessed opening.
      for (let k = 1; k <= 4; k++) {
        const t = k / 5,
          x = 0.58 * d * (1 - t),
          h = 0.81 + 0.97 * t
        roll(hood(x, h, -0.105), hood(x, h, -1.48 - 1.78 * t), 0.146, copper, 8.25)
      }
      for (const h of [0.31, 0.55])
        roll(hood(0.54 * d, h, -0.065), hood(0.54 * d, h, -1.16), 0.154, patina, 8.25)
      roll(hood(0.32 * d, 0.17), hood(0.32 * d, 0.67), 0.087, copper)
      roll(hood(0.32 * d, 0.67), hood(0, 1.15), 0.087, leaf)
      roll(hood(0.35 * d, 1.19), hood(0.51 * d, 1.49), 0.073, leaf)
      stud(hood(0.61 * d, 0.72), 0.155, 0.008, 0.593, leaf)
    }
    roll(hood(0, 1.78), hood(0, 1.78, -3.26), 0.136, copper)
    stud(hood(0, 0.12, -0.28), 0.43, 0.24, 0.81, patina, 8)
    stud(hood(0, 0.93, -0.28), 0.24, 0.012, 0.41, patina, 8)
    stud(hood(0, 1.67), 0.157, 0.084, 0.416, leaf)
    stud(hood(0, 2.04), 0.14, 0.005, 0.37, gold, 8.75)

    // Fine balustrade above the lantern skirt, carried by radial stays.
    const rail = (s, y) => mid(s, y, 3.538)
    for (const y of [72.01, 72.71]) roll(rail(-0.711, y), rail(0.711, y), y < 72.1 ? 0.076 : 0.06, leaf)
    for (const s of [-0.704, 0]) {
      stud(rail(s, 71.91), 0.085, 0.069, 0.88, copper)
      stud(rail(s, 72.76), 0.109, 0.012, 0.257, gold, 8.75)
      roll(rail(s, 72.03), mid(s * 0.7, 71.91, 2.4), 0.079, patina)
      roll(rail(s, 72.22), rail(s + 0.352, 72.57), 0.049, leaf)
      roll(rail(s + 0.352, 72.57), rail(s + 0.704, 72.22), 0.049, leaf)
    }
  }
}

function addLanterns(rod, bar) {
  const bronze = 0x483426,
    brass = 0xc89954
  function pendant(x, y, z, ceiling, s) {
    const turn = (h, r, t, length, color = bronze, tag = 8) =>
      rod(x, y + h * s, z, r * s, t * s, length * s, color, tag, 8)
    const stem = y + 0.77 * s
    rod(x, stem, z, 0.037, 0.037, ceiling - stem, bronze, 8, 6)
    rod(x, ceiling - 0.22, z, 0.06, 0.24, 0.26, bronze, 8, 8)
    rod(x, ceiling - 0.12, z, 0.23, 0.25, 0.12, brass, 8.75, 8)
    turn(0.59, 0.112, 0.051, 0.24)
    turn(0.55, 0.14, 0.135, 0.055, brass, 8.75)
    turn(0.32, 0.41, 0.096, 0.26)
    turn(0.286, 0.413, 0.415, 0.052, brass, 8.75)
    turn(-0.28, 0.218, 0.354, 0.57, 0xffebc2, 9.5)
    turn(-0.334, 0.256, 0.256, 0.064)
    turn(-0.438, 0.066, 0.256, 0.11, brass, 8.75)
    turn(-0.59, 0.012, 0.098, 0.165)
    for (let i = 0; i < 8; i++) {
      const a = (i * Math.PI) / 4
      const at = (r, h) => [x + s * r * Math.cos(a), y + s * h, z - s * r * Math.sin(a)]
      bar(at(0.228, -0.299), at(0.369, 0.311), 0.022 * s, bronze, 8, 5)
      bar(at(0.407, 0.344), at(0.105, 0.588), 0.014 * s, brass, 8.75, 4)
    }
  }
  for (let k = -3; k <= 3; k++) pendant(k * 5.5, 17.95, 52.96, 24.31, 1.14)
  for (const sign of [-1, 1])
    for (let j = -7; j <= 7; j++) {
      if (Math.abs(j) !== 2) pendant(sign * (64.45 + j * 5.14), 8.62, 38.13, 13.05, 0.94)
    }
  // Spotlights on short yokes bolted to the cornice above each pier.
  for (let k = -3.5; k <= 3.5; k++) {
    const x = k * 5.5
    const at = (y, z, dx = 0) => [x + dx, y, z]
    bar(at(25.02, 52.48), at(25.02, 53.08), 0.223, bronze, 8, 8)
    for (const side of [-1, 1]) {
      bar(at(24.94, 53.04, 0.14 * side), at(25.08, 53.29, 0.155 * side), 0.038, bronze, 8, 5)
    }
    bar(at(25.13, 53.14), at(25.03, 53.4), 0.162, bronze, 8, 8)
    bar(at(25.05, 53.36), at(25.025, 53.422), 0.176, brass, 8.75, 8)
    rod(x, 24.919, 53.44, 0.098, 0.098, 0.202, 0xe1e7ff, 9.5, 8)
  }
}

// Recessed rear order of the loggia. Grouped shafts are set behind the
// suspended lamps and the sculpted piers, at the actual back of the gallery.
function addInnerOrder(rod, bar) {
  const stone = 0xc9af87,
    shadow = 0x826443,
    cream = 0xe9d3ad
  const line = (a, b, r, c = stone, m = 8.5) => bar(a, b, r, c, m, 5)
  for (let i = -3; i <= 3; i++) {
    const x = i * 5.5
    for (const f of [-1, 1]) {
      const u = x + f * 1.625
      rod(u, 15.94, 52.35, 0.17, 0.122, 5.15, stone, 8.5, 7)
      rod(u, 20.95, 52.35, 0.131, 0.212, 0.33, cream, 8.5, 7)
      rod(u, 21.22, 52.35, 0.212, 0.182, 0.115, stone, 8.5, 7)
      for (const j of [-1, 1]) {
        rod(u + j * 0.117, 16.11, 52.407, 0.05, 0.049, 4.94, cream, 8.5, 5)
        rod(u + j * 0.117, 20.98, 52.407, 0.063, 0.098, 0.18, stone, 8.5, 5)
      }
      for (let j = 0; j < 9; j++) {
        const pos = (t, r, d) => [
          x + f * Math.cos((t * 1.57) / 9) * r,
          20.9 + Math.sin((t * 1.57) / 9) * 2.51,
          52.31 + d,
        ]
        line(pos(j, 1.69, 0.03), pos(j + 1, 1.69, 0.03), 0.14, stone)
        line(pos(j, 1.86, 0.009), pos(j + 1, 1.86, 0.009), 0.097, shadow, 8.25)
        line(pos(j, 1.51, 0.13), pos(j + 1, 1.51, 0.13), 0.05, cream)
      }
    }
    for (const j of [-1, 0, 1]) {
      const u = x + 0.945 * j
      for (const y of [16.68, 17.84, 19.08, 20.31])
        line([u - 0.424, y, 52.339], [u + 0.424, y, 52.339], 0.038, 0x74533b, 8)
    }
    for (const j of [-0.5, 0.5]) {
      const u = x + 0.945 * j
      rod(u, 15.97, 52.423, 0.114, 0.104, 4.73, stone, 8.5, 7)
      rod(u, 20.47, 52.423, 0.121, 0.187, 0.169, cream, 8.5, 7)
      rod(u, 20.629, 52.423, 0.183, 0.129, 0.101, stone, 8.5, 7)
    }
    // Broad, carved keystones on each outer archivolt.
    for (const side of [-1, 1]) {
      for (let j = 1; j < 8; j++) {
        const t = (1.22 * (j + 0.12)) / 8,
          xx = (Math.cos(t) - 0.34364575) / 0.65635425
        const v = (r, z) => [x + side * (2.455 + r) * xx, 20.93 + ((3.19 + r) * Math.sin(t)) / 0.93909936, z]
        line(v(0.046, 53.171), v(0.29, 53.205), 0.027, shadow, 8.25)
      }
    }
  }
}

// Kossuth Lajos tér and the Pest quay, in the local grid of Parliament.h.
// The same mesh is rendered in both the camera and reflected views.
function makePestDetails(D, onPest) {
  const raw = new ArrayBuffer(20 * 3 * 288000),
    v = new Float32Array(raw),
    b = new Uint8Array(raw)
  const sa = Math.sin(-Math.PI / 2 - 0.1114),
    ca = Math.cos(-Math.PI / 2 - 0.1114)
  let count = 0
  function vert(p, n, col, tag) {
    const i = count++ * 5
    v[i] = 175 + ca * p[0] + sa * p[2]
    v[i + 1] = 10.15 + p[1]
    v[i + 2] = -900.5 + ca * p[2] - sa * p[0]
    const j = i * 4 + 12
    b[j] = Math.round(127 * (ca * n[0] + sa * n[2]))
    b[j + 1] = Math.round(n[1] * 127)
    b[j + 2] = Math.round(127 * (ca * n[2] - sa * n[0]))
    b[j + 3] = tag * 4
    b[j + 4] = col >> 16
    b[j + 5] = col >> 8
    b[j + 6] = col
    b[j + 7] = 239
  }
  function tube(a, z, r, t, col, m, k) {
    const axis = unit([z[0] - a[0], z[1] - a[1], z[2] - a[2]])
    const u = unit(cross(axis, Math.abs(axis[1]) < 0.91 ? [0, 1, 0] : [0, 0, 1])),
      q = cross(axis, u)
    const slope = (r - t) / Math.max(1e-6, Math.hypot(z[0] - a[0], z[1] - a[1], z[2] - a[2]))
    const dir = (i) => {
      const angle = (i * 2 * Math.PI) / k,
        ca = Math.cos(angle),
        sa = Math.sin(angle)
      return [u[0] * ca + q[0] * sa, u[1] * ca + q[1] * sa, u[2] * ca + q[2] * sa]
    }
    const offset = (p, n, s) => [p[0] + n[0] * s, p[1] + n[1] * s, p[2] + n[2] * s]
    let left = offset(a, u, r),
      top = offset(z, u, t)
    for (let i = 1; i <= k; i++) {
      const d = dir(i),
        normal = unit(dir(i - 0.5).map((x, j) => x + axis[j] * slope)),
        right = offset(a, d, r),
        end = offset(z, d, t)
      vert(left, normal, col, m)
      vert(right, normal, col, m)
      vert(top, normal, col, m)
      if (t > 0) {
        vert(top, normal, col, m)
        vert(right, normal, col, m)
        vert(end, normal, col, m)
      }
      left = right
      top = end
    }
  }
  const rod = (x, y, z, r, t, h, c, m, k = 6) => tube([x, y, z], [x, y + h, z], r, t, c, m, k)
  const bar = (a, z, r, c, m, k = 6) => tube(a, z, r, r, c, m, k)
  addParliamentDetails(rod, bar)
  // Further ironwork and sculpted stone. Match the chamber roof rails
  // and the ring of roses in the 16 sides of the cupola drum.
  for (const sign of [-1, 1]) {
    const x = sign * 62
    rod(x, 48.55, 14, 0.119, 0.071, 12.93, 0x947445, 8.5, 5)
    bar([x - 9.3, 49.53, 19.42], [x + 9.3, 49.53, 19.42], 0.092, 0xccab75, 8.5, 4)
    for (let j = -6; j <= 6; j++) {
      rod(x + 1.515 * j, 48.55, 19.42, 0.119, 0.052, 1.58, 0xe8c88c, 8.5, 5)
      if (j % 2 === 0) rod(x + 1.515 * j, 50.03, 19.42, 0.176, 0.023, 0.46, 0xeeb567, 8.75, 5)
    }
    for (let j = -7; j <= 7; j++) {
      if (Math.abs(j) === 2) continue
      const u = sign * (64.45 + 5.14 * j)
      for (let q of [-1, 1]) {
        const X = u + q * 2.235
        rod(X, 25.93, 37.28, 0.204, 0.154, 2.71, 0xd4c194, 8.5, 5)
        rod(X, 28.64, 37.28, 0.233, 0.013, 2.23, 0xf2d599, 8.5, 5)
        rod(X, 30.86, 37.28, 0.082, 0.031, 0.43, 0xffcd86, 9, 4)
      }
    }
  }
  for (let i = 0; i < 16; i++) {
    const a = ((i + 0.5) * pi) / 8
    const pt = (s, y, z) => [
      Math.sin(a) * z + Math.cos(a) * s,
      y + 47.4,
      14 + Math.cos(a) * z - Math.sin(a) * s,
    ]
    for (let j = 0; j < 16; j++) {
      const t = (pi * j) / 8
      const point = (q) => pt(Math.cos(q) * 1.18, Math.sin(q) * 1.18, 15.265)
      bar(point(t), point(t + pi / 8), 0.082, 0xd4b37e, 8.5, 4)
      if (j % 2) bar(pt(Math.cos(t) * 0.46, Math.sin(t) * 0.46, 15.28), point(t), 0.069, 0xeac488, 8.5, 4)
    }
  }

  // Banded copper ends cap the two spires. The narrow fittings remain
  // visible edge-on when the river view is rotated to the north.
  for (const side of [-1, 1]) {
    const x = 22.55 * side
    rod(x, 68.76, 49, 0.22, 0.177, 1.15, 0xeddfb2, 8.5, 8)
    rod(x, 69.91, 49, 0.139, 0.024, 2.23, 0xecc498, 8.5, 6)
    for (let i = 0; i < 8; i++) {
      const a = (i * pi) / 4
      const p = (r, y) => [x + r * Math.sin(a), y, 49 + r * Math.cos(a)]
      bar(p(2.22, 56.2), p(0.335, 68.16), 0.069, 0x826845, 8.25, 4)
    }
    for (let i = -2; i <= 2; i++) {
      const u = (115 + 4.8 * i) * side
      for (let k of [-1, 1]) {
        rod(u + k * 1.39, 14.8, 47.24, 0.118, 0.096, 7.68, 0xfbe9cf, 8.5)
        rod(u + k * 1.39, 22.48, 47.24, 0.19, 0.11, 0.27, 0xffedcb, 9)
      }
    }
    // Calmer beacon light at the base of each turret.
    for (let v of [-1, 1]) {
      const X = 62 * side + 12.98 * v
      for (let j = 0; j < 8; j++) {
        const a = (j * pi) / 4,
          sn = Math.sin(a),
          cs = Math.cos(a)
        const p = (r, y) => [X + sn * r, y, 26.98 + cs * r]
        bar(p(2.63, 44.43), p(0.82, 53.74), 0.105, 0xdcc392, 8.5, 5)
        rod(X + sn * 2.83, 43.8, 26.98 + cs * 2.83, 0.174, 0.011, 2.61, 0xdbc8a6, 9, 5)
      }
    }
  }
  for (let k = -3; k <= 3; k++) {
    const x = 5.5 * k
    for (let j = -2; j <= 2; j++) {
      const u = x + 0.602 * j
      bar([u, 26.21, 52.34], [u, 28.1, 52.34], 0.068, 0x93785b, 8.5, 4)
    }
    for (let j of [-1, 1]) {
      rod(x + 1.962 * j, 14.12, 53.08, 0.108, 0.086, 6.74, 0xece0cf, 8.5, 6)
      rod(x + 1.962 * j, 20.84, 53.08, 0.18, 0.074, 0.53, 0xece0d6, 8.75)
    }
  }

  // Shore samples every ten metres from Budapest.bin and StreetPlan.bin.
  // Keep the parapet clear of moving traffic on the lower carriageway.
  const shore = [
    [-1260, 151.196, 1.01223, 12.38],
    [-1250, 149.6308, 1.01204, 12.38],
    [-1240, 148.0812, 1.01181, 12.3763],
    [-1230, 146.5479, 1.01158, 12.3708],
    [-1220, 145.0301, 1.01135, 12.3688],
    [-1210, 143.5268, 1.01113, 12.3613],
    [-1200, 142.0372, 1.01093, 12.3398],
    [-1190, 140.5623, 1.01076, 12.3056],
    [-1180, 139.0984, 1.01063, 12.2608],
    [-1170, 137.6419, 1.01055, 12.2082],
    [-1160, 136.189, 1.01051, 12.1499],
    [-1150, 134.7361, 1.0105, 12.0837],
    [-1140, 133.2833, 1.0105, 12.0073],
    [-1130, 131.8304, 1.01123, 11.9318],
    [-1120, 130.3775, 1.01292, 11.8953],
    [-1110, 128.7006, 1.01574, 11.9411],
    [-1100, 126.8079, 1.01976, 12.0422],
    [-1090, 124.7064, 1.02212, 12.0755],
    [-1080, 122.3868, 1.02218, 11.9079],
    [-1070, 120.2877, 1.02005, 11.5605],
    [-1060, 118.3834, 1.01637, 11.2703],
    [-1050, 116.6504, 1.01379, 11.18],
    [-1040, 115.1192, 1.01199, 11.18],
    [-1030, 113.6053, 1.01061, 11.18],
    [-1020, 112.1564, 1.00956, 11.18],
    [-1010, 110.8187, 1.00838, 11.18],
    [-1000, 109.58, 1.00742, 11.18],
    [-990, 108.4104, 1.00692, 11.18],
    [-980, 107.2647, 1.00687, 11.18],
    [-970, 106.0952, 1.00723, 11.18],
    [-960, 104.8747, 1.00786, 11.18],
    [-950, 103.5855, 1.00856, 11.18],
    [-940, 102.2392, 1.00918, 11.18],
    [-930, 100.8538, 1.00958, 11.18],
    [-920, 99.4474, 1.00965, 11.18],
    [-910, 98.0391, 1.00926, 11.18],
    [-900, 96.6775, 1.00836, 11.18],
    [-890, 95.4079, 1.00695, 11.18],
    [-880, 94.2759, 1.00542, 11.18],
    [-870, 93.3243, 1.00408, 11.18],
    [-860, 92.5076, 1.00313, 11.18],
    [-850, 91.7805, 1.00262, 11.18],
    [-840, 91.0976, 1.0024, 11.18],
    [-830, 90.4146, 1.00233, 11.18],
    [-820, 89.7317, 1.00233, 11.18],
    [-810, 89.0487, 1.00233, 11.18],
    [-800, 88.3658, 1.00233, 11.18],
    [-790, 87.6828, 1.00233, 11.18],
    [-780, 86.9999, 1.00233, 11.18],
    [-770, 86.3169, 1.00229, 11.18],
    [-760, 85.634, 1.00215, 11.18],
    [-750, 84.9784, 1.00186, 11.18],
    [-740, 84.3813, 1.00137, 11.18],
    [-730, 83.8864, 1.00082, 11.18],
    [-720, 83.5474, 1.00035, 11.18],
    [-710, 83.3634, 1.00007, 11.2578],
    [-700, 83.3256, 1.0, 11.5056],
    [-690, 83.4004, 1.00004, 11.8656],
    [-680, 83.534, 1.00011, 12.1856],
    [-670, 83.7054, 1.00017, 12.3478],
    [-660, 83.9072, 1.00026, 12.38],
    [-650, 84.1455, 1.00042, 12.38],
    [-640, 84.4573, 1.00068, 12.38],
    [-630, 84.8694, 1.00112, 12.38],
    [-620, 85.3889, 1.00176, 12.38],
    [-610, 86.0469, 1.00259, 12.38],
    [-600, 86.8352, 1.00363, 12.38],
    [-590, 87.7513, 1.00475, 12.38],
    [-580, 88.8021, 1.00587, 12.38],
    [-570, 89.948, 1.00687, 12.38],
    [-560, 91.1686, 1.00764, 12.38],
    [-550, 92.4435, 1.00825, 12.38],
    [-540, 93.7522, 1.00878, 12.38],
  ]
  const local = ([z, x, g], off, y) => {
    const X = x + g * off - 175,
      Z = z + 900.5
    return [ca * X - sa * Z, y - 10.15, sa * X + ca * Z]
  }
  const metal = 0x272e33,
    bronze = 0x78644b,
    stone = 0xd4bc97
  const lerp3 = (a, z, t) => a.map((v, k) => v + (z[k] - v) * t)
  for (let i = 0; i < shore.length - 1; i++) {
    const row = shore[i],
      next = shore[i + 1]
    const upper = (s, h) => local(s, Math.max(16, s[3] + 3.61) + 0.23, h)
    const rail = (s, h) => local(s, 1.08, h)
    const A = upper(row, 9.07),
      B = upper(next, 9.07)
    bar(A, B, 0.119, stone, 8.25, 5)
    bar(upper(row, 10.01), upper(next, 10.01), 0.058, bronze, 8.25, 4)
    bar(rail(row, 5.42), rail(next, 5.42), 0.058, metal, 8, 4)
    bar(rail(row, 5.73), rail(next, 5.73), 0.071, metal, 8, 5)
    for (let j = 0; j < 5; j++) {
      let [x, y, z] = lerp3(A, B, j / 5)
      rod(x, y, z, 0.054, 0.055, 0.94, metal, 8, 4)
      ;[x, y, z] = lerp3(rail(row, 4.77), rail(next, 4.77), j / 5)
      rod(x, y, z, 0.082, 0.062, 1.01, metal, 8, 5)
      if (j === 0) rod(x, y + 0.93, z, 0.09, 0.05, 0.19, bronze, 8.25)
    }
    // Downlights, lower landing lamps and alternating dark service bays.
    if (Math.abs(A[0]) < 131) {
      for (let j = 0; j < 2; j++) {
        const [x, y, z] = lerp3(A, B, (j + 0.47) / 2)
        if (Math.abs(Math.abs(x) - 64.4) < 8) continue
        rod(x, y - 0.31, z + 0.37, 0.109, 0.154, 0.17, 0xffdb85, 9.5)
        rod(x, y - 0.14, z + 0.37, 0.185, 0.112, 0.12, bronze, 8.25)
      }
    }
    if (Math.abs(A[0]) >= 138) {
      // Street lamps continue beyond the grounds, including the lower
      // quay. Seen at a grazing angle they cast thin silver paths.
      const [x, y, z] = local(row, row[3] - 4.18, 4.77)
      rod(x, y, z, 0.075, 0.056, 6.62, metal, 8, 5)
      rod(x, y + 6.61, z, 0.16, 0.28, 0.48, i % 4 ? 0xcfd9f7 : 0xffd597, 9.5)
      rod(x, y + 7.08, z, 0.292, 0.04, 0.24, metal, 8)
    }
    if ((i % 3 === 1 && Math.abs(A[0]) < 139) || (i % 2 === 1 && Math.abs(A[0]) >= 139)) {
      const [x, y, z] = upper(row, 9)
      rod(x, y, z, 0.185, 0.096, 1.44, metal, 8)
      rod(x, y + 1.35, z, 0.085, 0.056, 2.77, metal, 8)
      for (const s of [-1, 1]) {
        bar([x, y + 3.54, z], [x + 0.45 * s, y + 3.87, z], 0.041, metal, 8)
        rod(x + 0.45 * s, y + 3.87, z, 0.132, 0.251, 0.45, Math.abs(x) > 138 ? 0xd8e0ff : 0xffdfa4, 9.5)
        rod(x + 0.45 * s, y + 4.32, z, 0.28, 0.024, 0.31, bronze, 8)
      }
    }
    if (i % 3 === 0) {
      let [x, y, z] = rail(row, 4.78)
      rod(x, y, z, 0.27, 0.21, 0.71, 0x252521, 8)
      rod(x, y + 0.68, z, 0.25, 0.253, 0.105, 0x807561, 8.25)
    }
  }
  // Render the original low-detail range for wide shots and reflections.
  const wideCount = count
  addLoggia(rod, bar)
  addCarving(rod, bar)
  addDrum(rod, bar)
  addStraps(rod, bar)
  addLanterns(rod, bar)
  addInnerOrder(rod, bar)
  riverMasonry(vert, rod, bar)
  if (count * 20 > raw.byteLength) throw Error('Night geometry buffer capacity')
  const vertices = D.createBuffer({ size: count * 20, usage: GPUBufferUsage.VERTEX, mappedAtCreation: true })
  new Uint8Array(vertices.getMappedRange()).set(b.subarray(0, count * 20))
  vertices.unmap()
  // The wire pass can consume the same positions before we release the CPU copy.
  onPest?.(v, count)
  return { count, wideCount, vertices }
}

// The Danube elevation has four different window orders. Dimensions use
// Parliament.h local metres. Only the close geometry is extended here.
function riverMasonry(vert, rod, bar) {
  const block = 0xcfc1ab,
    pale = 0xe6d8c2,
    worn = 0xb19f88,
    cut = 0x897763,
    oak = 0x4a3429
  const side = [-1, 1],
    tau = 2 * Math.PI
  function face(a, b, c, col = block, g = 8.5) {
    const edge = (p) => [p[0] - a[0], p[1] - a[1], p[2] - a[2]]
    const n = unit(cross(edge(b), edge(c)))
    vert(a, n, col, g)
    vert(b, n, col, g)
    vert(c, n, col, g)
  }
  function quad(a, b, c, d, col, g) {
    face(a, b, c, col, g)
    face(c, d, a, col, g)
  }
  function panel(x, y, z, w, h, col = block, g = 8.5) {
    const a = x - w * 0.5,
      b = x + w * 0.5
    quad([a, y, z], [b, y, z], [b, y + h, z], [a, y + h, z], col, g)
  }
  function bead(a, b, r, c = pale, m = 8.5) {
    bar(a, b, r, c, m, 4)
  }
  function ledge(x, y, z, w, r, c = pale, m = 8.5) {
    bead([x - w * 0.5, y, z], [x + w * 0.5, y, z], r, c, m)
  }
  // Cut the profile of the archivolt into the spandrel. The two centres
  // also allow a shallow rounded head on the small lights of the loggia.
  function opening(x, y, z, r, spring, h, half, top, depth, border, glass = true, bend = 0.32) {
    const f = z + depth,
      shade = 0x27232a
    const steps = r < 0.6 ? 5 : 8
    if (glass) panel(x, y, z, r * 2, spring - y, shade, 7.75)
    for (const s of side) {
      function point(i, w, d) {
        const a = (i * Math.acos(bend)) / steps
        return [
          x + (s * (r + w) * (Math.cos(a) - bend)) / (1 - bend),
          spring + ((h + w) * Math.sin(a)) / Math.sqrt(1 - bend * bend),
          z + d,
        ]
      }
      const strip = [
        [0, 0],
        [border * 0.28, depth * 0.8],
        [border * 0.44, depth * 0.8],
        [border * 0.65, depth + 0.05],
        [border, depth],
      ]
      const colors = [cut, worn, pale, block]
      for (let j = 1; j < strip.length; j++) {
        const p = (i) => point(i, ...strip[j - 1]),
          q = (i) => point(i, ...strip[j])
        const low = (a) => [a[0], y, a[2]]
        quad(low(p(0)), low(q(0)), q(0), p(0), colors[j - 1])
        for (let i = 0; i < steps; i++) quad(p(i), q(i), q(i + 1), p(i + 1), colors[j - 1])
      }
      const at = (i) => point(i, border, depth)
      const edge = x + s * half,
        inner = x + s * (r + border)
      quad([inner, y, f], [edge, y, f], [edge, top, f], [inner, top, f])
      for (let i = 0; i < steps; i++) {
        if (glass) face([x, spring, z], point(i, 0, 0), point(i + 1, 0, 0), shade, 7.75)
        const a = at(i),
          b = at(i + 1)
        quad(a, b, [b[0], top, f], [a[0], top, f])
      }
    }
  }
  // Ocular tracery sits in a square of stone cut right through to the pane.
  function eye(x, y, z, r, outer, depth, glass = true) {
    const n = 24
    const pos = (i, k, d, square = false) => {
      const a = (i * tau) / n,
        u = Math.sin(a),
        v = Math.cos(a)
      if (square) k /= Math.max(Math.abs(u), Math.abs(v))
      return [x + k * u, y + k * v, z + d]
    }
    for (let i = 0; i < n; i++) {
      if (glass) face([x, y, z], pos(i, r, 0), pos(i + 1, r, 0), 0x22222a, 7.75)
      const row = [
        [r, 0],
        [r + 0.057, depth * 0.75],
        [r + 0.135, depth + 0.055],
        [r + 0.195, depth],
        [outer, depth, true],
      ]
      for (let j = 1; j < row.length; j++) {
        const a = (k) => pos(k, ...row[j - 1]),
          b = (k) => pos(k, ...row[j])
        quad(a(i), b(i), b(i + 1), a(i + 1), [cut, pale, worn, block][j - 1])
      }
    }
    if (!glass) {
      const foil = (i) => pos(i, r * (0.8 - 0.115 * Math.cos((i * tau) / 6)), depth * 0.6)
      for (let i = 0; i < n; i++) bead(foil(i), foil(i + 1), 0.033, worn)
    }
  }
  function spire(x, y, z, h, w) {
    rod(x, y, z, w * 0.63, w * 0.88, h * 0.22, worn, 8.5, 5)
    rod(x, y + h * 0.22, z, w, w * 0.92, 0.08 * h, pale, 8.5, 5)
    rod(x, y + h * 0.3, z, w * 0.87, 0.012, 0.7 * h, block, 8.5, 5)
    rod(x, y + h * 0.82, z, w * 0.29, 0, h * 0.29, pale, 8.5, 5)
  }
  function colonette(x, y, z, h, w) {
    rod(x, y, z, w * 1.37, w, 0.22, worn, 8.5, 6)
    rod(x, y + 0.21, z, w, w * 0.84, h - 0.48, block, 8.5, 6)
    rod(x, y + h - 0.28, z, w * 0.92, w * 1.52, 0.21, worn, 8.5, 6)
    rod(x, y + h - 0.09, z, w * 1.65, w * 1.6, 0.115, pale, 8.5, 6)
  }
  // Steep copings rise above the entrance bays. Spires stand well clear
  // of the ridge, casting the stepped shadows seen on the tower cheeks.
  function portal(x, z, r, w) {
    opening(x, 15.06, z, r, 20.32, 1.31, w, 24.103, 0.47, 0.38)
    const f = z + 0.5
    for (const d of side) {
      const u = x + d * (r + 0.35),
        p = (t) => [x + d * 1.93 * (1 - t), 20.4 + 3.09 * t, f + 0.16]
      colonette(u, 14.88, f, 5.55, 0.18)
      const q = (t) => {
        const [a, b, c] = p(t)
        return [a, b - 0.237, c - 0.097]
      }
      quad(p(0), p(1), q(1), q(0), cut)
      bead(q(0), q(1), 0.065, worn)
      bead(p(0), p(1), 0.146, pale)
      for (let j = 1; j < 7; j++) {
        const [a, b, c] = p(j / 7)
        rod(a, b, c, 0.107, 0.021, 0.31, worn, 8.5, 5)
      }
      spire(x + d * (r + 0.69), 19.95, f, 2.17, 0.24)
      const a = x + d * (w - 0.279)
      colonette(a, 15.066, f, 3.283, 0.145)
      spire(a, 18.204, f + 0.114, 2.479, 0.254)
      for (const m of side) {
        colonette(a + 0.17 * m, 15.06, f + 0.043, 2.039, 0.082)
        spire(a + 0.17 * m, 17.018, f + 0.126, 1.676, 0.139)
      }
      if (z > 50) {
        // A recessed lintel and splayed jambs wrap the window group
        // below each main tower balcony, set out on the original grid.
        for (const j of [0.693, 2.079]) {
          const v = x + d * j
          colonette(v, 10.39, 52.16, 2.515, 0.184)
        }
        for (let i = 0; i < 7; i++) {
          const p = (n, r, h) => [
            x + (d * r * (Math.cos((n * 1.22) / 7) - 0.34364575)) / 0.65635425,
            6.516 + (h * Math.sin((n * 1.22) / 7)) / 0.93909936,
            52.334,
          ]
          bead(p(i, 1.79, 2.21), p(i + 1, 1.79, 2.21), 0.128, pale)
        }
        colonette(x + d * 1.792, 4.244, 52.297, 2.331, 0.152)
        opening(x + d * 0.773, 4.3, 52.214, 0.586, 6.654, 0.734, 0.773, 7.611, 0.165, 0.151, false, 0.127)
        face([x, 7.611, 52.367], [x + d * 1.546, 7.611, 52.367], [x, 8.702, 52.367], block)
      }
      quad(
        [x + d * w, 15.06, f - 0.03],
        [x + d * w, 24.103, f - 0.03],
        [x + d * w, 24.103, z - 0.31],
        [x + d * w, 15.06, z - 0.31],
        worn
      )
      for (let j = 0; j < 3; j++)
        panel(x + d * r * 0.485, 15.29 + j * 0.43, z + 0.025, r * 0.79, 0.36, oak, 8)
    }
    if (z > 50) {
      ledge(x, 13.064, 52.226, 4.739, 0.149, block)
      ledge(x, 13.179, 52.244, 4.955, 0.076, pale)
      ledge(x, 10.387, 52.238, 4.746, 0.085, block)
      ledge(x, 4.261, 52.408, 3.891, 0.085, pale)
      panel(x, 14.395, 52.769, 2.999, 0.722, worn)
      for (let j = -6; j <= 6; j++) colonette(x + j * 0.215, 14.395, 52.852, 0.74, 0.061)
      ledge(x, 15.035, 52.881, 3.144, 0.109)
    }
    spire(x, 23.34, f + 0.15, 0.83, 0.147)
    ledge(x, 15.06, f, r * 2 + 0.8, 0.118)
    ledge(x, 16.62, z + 0.096, r * 2, 0.084, oak, 8)
    ledge(x, 20.21, z + 0.05, r * 2, 0.074, oak, 8)
    panel(x, 15.06, z + 0.012, r * 2, 1.59, 0x855638, 8.25)
    ledge(x, 24.12, z + 0.42, 2 * w, 0.139)
  }
  // The right and left wings carry ranks of separate lancets with their
  // own crocketed peaks. Only the projecting stair bays have a single portal.
  for (const s of side) {
    portal(s * 22.55, 52.55, 1.14, 2.97)
    for (let k = -7; k <= 7; k++) {
      const x = s * (64.45 + k * 5.14)
      if (Math.abs(k) === 2) {
        portal(x, 39.1, 1.08, 2.23)
        continue
      }
      for (let j = -1; j <= 1; j++) {
        const u = x + j * 1.28
        opening(u, 15.38, 37.29, 0.43, 21.23, 0.66, 0.64, 24.14, 0.267, 0.185)
        const tip = 22.23 + 0.03 * Math.cos(1.83 * u)
        for (const a of side) bead([u + a * 0.591, 21.46, 37.628], [u, tip, 37.627], 0.091)
        spire(u, tip - 0.11, 37.66, 1.63, 0.194)
        for (let t = 0; t < 3; t++) {
          const v = u + (t - 1) * 0.414
          rod(v, 23.866, 37.625, 0.089, 0.159, 0.205, worn, 8.5, 5)
        }
      }
      for (const d of side) {
        panel(x + d * 2.19, 15.38, 37.557, 0.54, 8.76)
        colonette(x + d * 0.64, 15.34, 37.633, 5.93, 0.139)
        colonette(x + d * 1.94, 15.33, 37.636, 5.94, 0.147)
        spire(x + d * 1.94, 21.23, 37.67, 1.64, 0.158)
      }
      ledge(x, 15.3, 37.6, 4.35, 0.114)
      ledge(x, 24.125, 37.61, 4.7, 0.112)
      // Projecting hoods under the wing vaults, with a small crocket
      // crowning the pier between adjacent arches.
      for (const d of side) {
        const pt = (i, r) => [
          x + (d * r * (Math.cos(i * 0.244) - 0.34364575)) / 0.65635425,
          10.15 + ((r + 0.4) * Math.sin(i * 0.244)) / 0.93909936,
          38.79,
        ]
        for (let i = 0; i < 5; i++) bead(pt(i, 2.315), pt(i + 1, 2.315), 0.092, worn)
        spire(x + d * 1.905, 11.93, 38.89, 1.26, 0.237)
      }
    }
    // Five two-light windows per end with a single deep round opening, framed
    // by a larger archivolt. No third lancet at the end pavilions.
    for (let k = -2; k <= 2; k++) {
      const x = s * (115 + k * 4.8)
      for (const d of side) {
        opening(x + d * 0.68, 15.38, 47.55, 0.56, 20.39, 0.9, 0.68, 21.482, 0.34, 0.117)
        panel(x + d * 1.48, 21.482, 47.89, 1.16, 2.64)
        panel(x + d * 1.71, 15.38, 47.89, 0.7, 6.102)
        colonette(x + d * 1.35, 15.32, 47.93, 5.14, 0.151)
        colonette(x + d * 1.78, 15.32, 47.94, 6.36, 0.137)
        for (const [r, h, t, c] of [
          [1.76, 2.48, 0.092, pale],
          [1.6, 2.29, 0.075, worn],
        ]) {
          const pt = (i) => [
            x + (d * r * (Math.cos(i * 0.1525) - 0.34364575)) / 0.65635425,
            21.58 + (h * Math.sin(i * 0.1525)) / 0.93909936,
            47.96,
          ]
          for (let i = 0; i < 8; i++) bead(pt(i), pt(i + 1), t, c)
        }
        quad(
          [x + d * 2.06, 15.38, 47.89],
          [x + d * 2.06, 24.122, 47.89],
          [x + d * 2.06, 24.122, 47.32],
          [x + d * 2.06, 15.38, 47.32],
          worn
        )
      }
      // Flat stone below the eye stops short of the heads of the lights.
      eye(x, 22.29, 47.55, 0.65, 0.9, 0.364)
      panel(x, 23.19, 47.89, 1.8, 0.932)
      colonette(x, 15.32, 47.96, 5.14, 0.135)
      ledge(x, 15.31, 47.87, 4.14, 0.17)
      ledge(x, 24.16, 47.87, 4.14, 0.152)
    }
  }
  // The heavier five-light gables over the projecting bays continue the
  // stone parapet. The bottom of each opening follows the same sill.
  function tallGable(x, z, y, h, w) {
    const at = (d, t, f) => [x + w * d * (1 - t), y + h * t, z + f]
    face(at(-1, 0, 0.177), at(1, 0, 0.177), at(1, 1, 0.177), block)
    for (let j = -2; j <= 2; j++) {
      const u = x + j * w * 0.294,
        r = w * 0.081
      const v = y + h * (0.684 - 0.218 * Math.abs(j))
      panel(u, y + 0.076, z + 0.213, r * 2, v - y - 0.076, 0x362d2b, 8)
      face([u - r, v, z + 0.213], [u + r, v, z + 0.213], [u, v + 0.42, z + 0.213], 0x362d2b, 8)
      for (const d of side) {
        bead([u + d * (r + 0.071), y, z + 0.272], [u + d * (r + 0.071), v, z + 0.272], 0.082, pale)
        bead([u + d * (r + 0.071), v, z + 0.272], [u, v + 0.533, z + 0.272], 0.085, pale)
      }
    }
    for (const d of side) bead(at(d, 0, 0.232), at(d, 1, 0.232), 0.099, pale)
    ledge(x, y, z + 0.213, w * 2, 0.126)
  }
  for (const s of side) {
    for (let k = -7; k <= 7; k++) {
      const x = s * (64.45 + 5.14 * k)
      if (Math.abs(k) === 2) {
        tallGable(x, 38.94, 28.05, 6.14, 2.57)
        continue
      }
      if (k === 0 || Math.abs(k) === 4) tallGable(x, 37.25, 26.27, 4.94, 2.519)
      for (const d of side) {
        const u = x + d * 1.905
        panel(u, 12.126, 38.861, 0.804, 0.805, block)
        bead([u, 12.138, 38.921], [u + d * 0.294, 12.775, 38.931], 0.078, worn)
        bead([u, 12.138, 38.921], [u - d * 0.294, 12.775, 38.931], 0.078, pale)
      }
      // A small pierced course below each steep copper roof.
      for (let i = -2; i <= 2; i++) {
        const u = x + i * 0.824
        panel(u, 25.061, 37.12, 0.592, 0.5, 0x49362a, 8.25)
        ledge(u, 25.062, 37.17, 0.783, 0.08)
      }
    }
    // Battered lower supports carry the forward corners. The square
    // sections are bridged by a sloping weathering up to the sill.
    for (let k = 0; k <= 5; k++) {
      const x = s * (103 + 4.8 * k)
      const at = (d, y, z, r) => [x + d * r, y, z]
      for (const [bottom, top] of [
        [
          [0.47, 49.832, 0.514],
          [1.75, 49.832, 0.514],
        ],
        [
          [1.75, 49.832, 0.514],
          [2.21, 49.657, 0.397],
        ],
        [
          [2.21, 49.657, 0.397],
          [7.817, 49.657, 0.397],
        ],
        [
          [7.817, 49.657, 0.397],
          [13.932, 47.512, 0.352],
        ],
      ]) {
        quad(at(-1, ...bottom), at(1, ...bottom), at(1, ...top), at(-1, ...top), block)
        for (const d of side) {
          const rear = (a) => [a[0], a[1], 47.29]
          const a = at(d, ...bottom),
            b = at(d, ...top)
          quad(a, b, rear(b), rear(a), worn)
        }
      }
      spire(x, 7.492, 49.671, 2.31, 0.228)
      ledge(x, 7.662, 49.677, 0.931, 0.097)
      ledge(x, 1.796, 49.832, 1.147, 0.106)
    }
  }
  // The seven loggias share a vaulted gallery, a pierced parapet and
  // three narrow lights under each carved head. Keep the old glass.
  for (let k = -3; k <= 3; k++) {
    const x = k * 5.5
    for (const j of [-1, 0, 1]) {
      opening(x + 0.945 * j, 16.04, 52.336, 0.349, 20.647, 0.596, 0.4725, 21.427, 0.184, 0.105, false, 0.083)
    }
    eye(x, 22.259, 52.354, 0.572, 0.832, 0.166, false)
    // Close the sides of the tympanum against the outer archivolt.
    for (const d of side) {
      const a = x + d * 0.832
      quad(
        [a, 21.427, 52.52],
        [x + d * 1.4175, 21.427, 52.52],
        [x + d * 1.037, 23.091, 52.52],
        [a, 23.091, 52.52]
      )
      face([x + d * 1.037, 23.091, 52.52], [x, 23.091, 52.52], [x, 23.43, 52.52])
      panel(x + d * 1.52, 16.04, 52.48, 0.205, 5.387)
      // A standing shaft with rolled nosing ties the springing to the
      // sculpted capitals, either side of the recessed wall.
      colonette(x + d * 2.175, 15.16, 52.905, 5.86, 0.155)
      for (let i = 0; i < 8; i++) {
        const p = (t, v, z) => [
          x + (d * (2.455 + v) * (Math.cos(t * 0.1525) - 0.34364575)) / 0.65635425,
          20.93 + ((3.19 + v) * Math.sin(t * 0.1525)) / 0.93909936,
          z,
        ]
        quad(
          p(i, -0.025, 53.046),
          p(i + 1, -0.025, 53.046),
          p(i + 1, -0.241, 52.8),
          p(i, -0.241, 52.8),
          i % 3 ? block : worn
        )
        bead(p(i, -0.225, 52.837), p(i + 1, -0.225, 52.837), 0.064, worn)
      }
      // Carved leaves in place of the small square marks in each haunch.
      const u = x + d * 2.134
      panel(u, 23.036, 53.353, 0.873, 0.851, block)
      for (let i = 0; i < 6; i++) {
        const a = (i * tau) / 6
        bead(
          [u, 23.46, 53.402],
          [u + 0.326 * Math.cos(a), 23.46 + 0.326 * Math.sin(a), 53.478],
          0.106,
          i % 2 ? worn : pale
        )
      }
      rod(u, 23.31, 53.525, 0.148, 0.162, 0.29, block, 8.5, 6)
      // Stone hood over a pair of lower lights. The real blind tracery
      // is pale and solid here, below the tripled rectangular windows.
      for (let i = 0; i < 8; i++) {
        const pt = (t, w, z) => [
          x + (d * w * (Math.cos(t * 0.1525) - 0.34364575)) / 0.65635425,
          6.861 + ((w + 0.337) * Math.sin(t * 0.1525)) / 0.93909936,
          z,
        ]
        // Continuous stone tympanum right up to the arch, including
        // the haunches where the outer curve meets the paired lights.
        const a = pt(i, 1.427, 52.321),
          b = pt(i + 1, 1.427, 52.321)
        const c = pt(i + 1, 1.221, 52.424),
          e = pt(i, 1.221, 52.424)
        quad(a, b, c, e, i % 3 ? block : pale)
        if (i >= 1) {
          const edge = (t) => [t[0], 7.25, 52.321]
          const l = i === 1 ? [a[0], 6.872, 52.321] : edge(a)
          quad(l, edge(b), b, a)
        }
        bead(e, c, 0.039, pale)
      }
      opening(x + d * 0.645, 4.3, 52.214, 0.491, 6.8, 0.536, 0.645, 7.511, 0.151, 0.124, false, 0.143)
    }
    // Blind wheel cut above the lower pair.
    for (let j = 0; j < 5; j++) {
      const a = (tau * j) / 5
      bead([x, 7.785, 52.39], [x + 0.291 * Math.sin(a), 7.785 + 0.27 * Math.cos(a), 52.431], 0.092, worn)
    }
    // Deep coping over the blind stone panels and alternating balcony fronts.
    panel(x, 14.355, 53.232, 5.5, 0.811, worn)
    for (let j = -1; j <= 1; j++) {
      const u = x + j * 1.512
      panel(u, 14.497, 53.274, 1.447, 0.52, block)
      if (j === 0 && k % 2 !== 0) {
        panel(u, 14.429, 53.33, 1.562, 0.722, 0x533728, 8.25)
        ledge(u, 15.101, 53.386, 1.692, 0.068, oak, 8)
        for (let d = -1; d <= 1; d++) panel(u + 0.458 * d, 14.481, 53.359, 0.389, 0.533, 0x633e2a, 8)
      } else {
        for (let d = -3; d <= 3; d++) panel(u + 0.183 * d, 14.576, 53.312, 0.097, 0.352, worn)
      }
    }
    ledge(x, 14.382, 53.36, 5.5, 0.083, block)
    ledge(x, 15.209, 53.344, 5.5, 0.091, pale)
    // Narrow arcaded cornice and spaced crockets on the stepped gables.
    for (let j = -2; j <= 2; j++) {
      const u = x + j * 0.88
      if (j !== 0) panel(u, 26.53, 52.189, 0.555, 1.39, 0x574837, 8.25)
      spire(u, 28.244, 52.421, 0.83, 0.132)
      for (const d of side) bead([u + d * 0.41, 27.852, 52.403], [u, 28.447, 52.403], 0.064)
    }
    for (const j of [-2.5, -1.5, -0.5, 0.5, 1.5, 2.5]) colonette(x + j * 0.88, 26.422, 52.387, 1.47, 0.119)
  }
  for (let j = -3.5; j <= 3.5; j++) {
    const x = j * 5.5
    spire(x, 22.273, 53.375, 2.08, 0.314)
    spire(x, 27.026, 52.516, 3.91, 0.326)
    colonette(x, 24.976, 52.557, 2.262, 0.193)
    for (let d = -2; d <= 2; d++) {
      const a = d * 0.49
      const p = (r, h) => [x + r * Math.sin(a), h, 52.924 + r * Math.cos(a)]
      bead(p(0.35, 20.67), p(0.583, 20.912), 0.094, worn)
      bead(p(0.583, 20.912), p(0.551, 21.139), 0.082, block)
      bead(p(0.551, 21.139), p(0.691, 21.073), 0.069, pale)
    }
    if (Math.abs(j) > 3) continue
    // Fluted corbels and a projecting three-sided, crocketed canopy at
    // each standing figure. The support sits behind the carving.
    for (const d of side) {
      const X = x + d * 0.445
      colonette(X, 16.216, 53.473, 2.35, 0.055)
      spire(X, 18.688, 53.481, 1.13, 0.123)
      for (let i = 0; i < 3; i++) {
        const p = (t) => [x + d * 0.445 * (1 - t * t), 18.555 + 0.43 * t, 53.493 + 0.246 * t]
        bead(p(i / 3), p((i + 1) / 3), 0.067, pale)
        const a = 0.24 * i + 0.177
        rod(x + d * 0.439 * (1 - a), 18.699 + a * 0.551, 53.53 + 0.237 * a, 0.051, 0.015, 0.167, pale, 8.5, 4)
      }
      bead([X, 18.685, 53.521], [x, 19.19, 53.765], 0.052, worn)
      bead([x + d * 0.337, 19.09, 53.506], [x, 20.307, 53.226], 0.058, pale)
    }
    for (let k = -2; k <= 2; k++) {
      const a = k * 0.488
      const p = (r, y) => [x + r * Math.sin(a), y, 53.275 + r * Math.cos(a)]
      bead(p(0.136, 15.548), p(0.426, 15.958), 0.066, worn)
      rod(...p(0.403, 15.874), 0.063, 0.102, 0.143, block, 8.5, 5)
    }
  }
}
