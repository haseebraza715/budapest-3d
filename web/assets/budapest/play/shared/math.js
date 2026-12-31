const clamp = (a, b, c) => Math.max(b, Math.min(c, a)),
  sqr = (x) => x * x,
  mix = (x, y, t) => x + (y - x) * t
const pi = Math.PI,
  rad = pi / 180,
  sin = Math.sin,
  cos = Math.cos,
  unit = (a) => {
    let k = 1 / (Math.hypot(...a) || 1)
    return a.map((x) => x * k)
  },
  dot = (a, b) => a[0] * b[0] + a[1] * b[1] + a[2] * b[2],
  cross = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
