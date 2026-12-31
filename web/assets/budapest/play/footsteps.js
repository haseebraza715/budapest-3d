// Scene ambience and music controls.
// Danube waterfront. Embedded stereo stems cut from the project's music-free
// foley.wav, plus a synthesized rain bed. All offsets in seconds.
function makeSound() {
  let ctx,
    master,
    loading,
    bed,
    rain,
    rail,
    wake,
    wanted = false,
    timer,
    active = false
  let nextBird = 2,
    nextBell = 0,
    last = -1
  const rand = (a, b) => a + Math.random() * (b - a)
  const cap = (x) => Math.min(1, Math.max(0, x))
  function voice(node, pan = 0) {
    const gain = ctx.createGain(),
      p = ctx.createStereoPanner()
    gain.gain.value = 0
    p.pan.value = pan
    node.connect(gain).connect(p).connect(master)
    return { node, g: gain.gain, p: p.pan }
  }
  function play(buffer, start, len, loop = true, rate = 1) {
    const src = ctx.createBufferSource(),
      v = voice(src)
    src.buffer = buffer
    src.playbackRate.value = rate
    if (loop) {
      src.loop = true
      src.loopStart = start + 0.055
      src.loopEnd = start + len - 0.055
      src.start(0, start + 0.1)
    } else src.start(ctx.currentTime, start, len)
    return v
  }
  async function load() {
    const bytes = await assetBytes('river')
    const buf = await ctx.decodeAudioData(bytes.buffer)
    // Crossfade again after lossy decoding to cover encoder delay and resampling.
    for (const [a, d] of [
      [0.5, 22],
      [23, 10],
      [33.5, 2],
      [36, 4],
    ]) {
      for (let c = 0; c < buf.numberOfChannels; c++) {
        const x = buf.getChannelData(c),
          n = Math.round(0.045 * buf.sampleRate)
        const i = Math.round((a + 0.055) * buf.sampleRate),
          j = Math.round((a + d - 0.055) * buf.sampleRate)
        for (let k = 0; k < n; k++) {
          const u = (Math.PI * 0.5 * k) / n
          x[j - n + k] = Math.cos(u) * x[j - n + k] + Math.sin(u) * x[i - n + k]
        }
      }
    }
    bed = play(buf, 0.5, 22, true, 0.959)
    rain = play(buf, 23, 10)
    rail = play(buf, 33.5, 2, true, 0.93)
    wake = play(buf, 36, 4)
  }
  function envelope(v, t, d, volume, attack) {
    v.g.setValueAtTime(0, t)
    v.g.linearRampToValueAtTime(volume, t + attack)
    v.g.exponentialRampToValueAtTime(0.00001, t + d)
  }
  function birds(t, strength) {
    const pan = rand(-0.9, 0.9),
      pitch = rand(1850, 3250),
      count = Math.floor(rand(2, 6))
    for (let i = 0; i < count; i++) {
      const osc = ctx.createOscillator(),
        v = voice(osc, pan)
      const d = rand(0.095, 0.22),
        f = pitch * rand(0.88, 1.09)
      osc.frequency.setValueAtTime(f * 0.86, t)
      osc.frequency.exponentialRampToValueAtTime(f * rand(1.08, 1.36), t + d * 0.32)
      osc.frequency.exponentialRampToValueAtTime(f * 0.78, t + d)
      envelope(v, t, d, strength * rand(0.009, 0.022), 0.025)
      osc.start(t)
      osc.stop(t + d)
      t += d + rand(0.01, 0.15)
    }
  }
  // An alternating heel and soft sole sound, locked to actual distance.
  let lastFoot = 0
  function stepSound(t, side) {
    const samples = Math.ceil(ctx.sampleRate * 0.152)
    const buf = ctx.createBuffer(1, samples, ctx.sampleRate),
      out = buf.getChannelData(0)
    const tone = rand(76, 94)
    let gravel = 0
    for (let i = 0; i < samples; i++) {
      const u = i / ctx.sampleRate,
        v = Math.max(u - 0.046, 0)
      const n = Math.random() * 2 - 1
      gravel = gravel * 0.83 + 0.17 * n
      out[i] =
        (0.33 * Math.sin(6.283 * tone * u) + gravel * 1.13) * Math.exp(-u * 42) +
        (v > 0 ? (0.6 * gravel + 0.04 * n) * Math.exp(-v * 33) : 0)
    }
    const src = ctx.createBufferSource(),
      a = voice(src, side * 0.16)
    src.buffer = buf
    a.g.value = Math.min(0.115, 0.035 + 0.023 * walk.pace)
    src.start(t)
  }
  function update(f) {
    if (!active || !bed || ctx.state !== 'running') return
    const t = ctx.currentTime
    const foot = Math.floor(walk.steps / Math.PI)
    if (foot !== lastFoot) {
      if (walk.pace > 0.48) stepSound(t, foot % 2 === 0 ? -1 : 1)
      lastFoot = foot
    }
    if (t - last < 0.065) return
    last = t
    if (f.room) {
      for (const v of [bed, rain, rail, wake]) v.g.setTargetAtTime(0, t, 0.09)
      return
    }
    const light = cap(Math.sin(((f.hour - 6) * Math.PI) / 12) * 4)
    const height = 1 / (1 + Math.max(0, f.eye[1] - 6) / 130)
    const air = height * (1 - 0.45 * f.snow - 0.25 * f.fog)
    bed.g.setTargetAtTime((0.39 + 0.43 * air) * (0.72 + 0.28 * light), t, 0.32)
    rain.g.setTargetAtTime(0.83 * f.rain * (1 - 0.77 * f.snow), t, 0.44)
    if (t >= nextBird) {
      const strength = air * light * (1 - f.rain) * (1 - 0.57 * f.cloud) * (f.season === 3 ? 0.42 : 1)
      if (strength > 0.09) birds(t + 0.04, strength)
      nextBird = t + rand(4, 15) * (f.hour < 9 ? 0.65 : 1)
    }
    let train = null,
      boat = null
    for (const actor of f.actors) {
      const x = actor.pos[0] - f.eye[0],
        y = actor.pos[1] - f.eye[1],
        z = actor.pos[2] - f.eye[2]
      const d = Math.hypot(x, y, z),
        pan = (0.88 * (x * f.right[0] + y * f.right[1] + z * f.right[2])) / Math.max(1, d)
      if (actor.line != null || actor.key.startsWith('tram47')) {
        if (!train || d < train.d) train = { d, pan, speed: actor.speed ?? 7.1 }
      } else if (actor.key === 'boat' || actor.key === 'speedboat') {
        if (!boat || d < boat.d) boat = { d, pan, fast: actor.key === 'speedboat' }
      }
    }
    for (const [v, a, r] of [
      [rail, train, 48],
      [wake, boat, 82],
    ]) {
      const amount = a?.d < r * 4 ? 1 / (1 + (a.d / r) ** 2) : 0
      const rolling = v === rail && a ? cap(a.speed * 0.14) : 1
      v.g.setTargetAtTime(0.78 * amount * rolling, t, 0.23)
      if (v === rail && a) v.node.playbackRate.setTargetAtTime(0.64 + 0.041 * a.speed, t, 0.19)
      v.p.setTargetAtTime(a?.pan || 0, t, 0.14)
      if (v === wake) v.node.playbackRate.setTargetAtTime(a?.fast ? 1.37 : 0.91, t, 0.47)
    }
    if (train && train.d < 73 && train.speed > 1 && t >= nextBell) {
      const bell = play(bed.node.buffer, 40.5, 2, false, rand(0.975, 1.025))
      bell.p.value = train.pan
      bell.g.value = 0.48 / (1 + train.d / 58)
      nextBell = t + rand(56, 117)
    }
  }
  async function sync() {
    clearTimeout(timer)
    active = wanted && !document.hidden
    if (!ctx) return
    const t = ctx.currentTime
    master.gain.cancelScheduledValues(t)
    master.gain.setTargetAtTime(active ? 0.78 : 0, t, active ? 0.16 : 0.023)
    if (active) await ctx.resume()
    else
      timer = setTimeout(() => {
        if (!active) ctx.suspend()
      }, 170)
  }
  async function enable(on) {
    wanted = !!on
    if (wanted && !ctx) {
      ctx = new AudioContext()
      master = ctx.createGain()
      master.gain.value = 0
      master.connect(ctx.destination)
      document.addEventListener('visibilitychange', sync)
      loading = load()
    }
    await sync()
    await loading
  }
  return { enable, update }
}
