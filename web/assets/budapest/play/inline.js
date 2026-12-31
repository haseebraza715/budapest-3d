;(() => {
  if (parent === window || new URLSearchParams(location.search).get('inline') !== '1') return
  const send = (message) =>
    parent.postMessage('duna:' + message, location.protocol === 'file:' ? '*' : location.origin)
  const style = document.createElement('style')
  style.textContent =
    '#duna-hub{visibility:hidden!important;pointer-events:none!important} #duna-return{display:none!important} #corner{margin-inline-start:auto} #atlasOpen{white-space:nowrap} #full,#expand{display:none!important}'
  document.head.append(style)
  const onLoad = () => {
    const load = document.getElementById('load')
    const progress = load?.querySelector('progress')
    if (!load) return send('failed')
    load.dataset.embedded = 'true'
    const atlas = document.getElementById('atlasOpen')
    if (atlas) atlas.textContent = 'Full map'
    const ready = () => {
      if (load.style.display === 'none' && document.body.dataset.driver) {
        observer.disconnect()
        send('ready')
      } else if (progress?.hidden) {
        observer.disconnect()
        send('failed')
      }
    }
    const observer = new MutationObserver(ready)
    observer.observe(load, { attributes: true, subtree: true, attributeFilter: ['style', 'hidden'] })
    ready()
    // Allow ordinary trackpad scrolling to reach the article in the inline view.
    const canvas = document.getElementById('city')
    if (canvas)
      canvas.addEventListener(
        'wheel',
        (e) => {
          if (!e.ctrlKey && !e.metaKey && !e.altKey && !document.documentElement.hasAttribute('data-wide'))
            e.stopImmediatePropagation()
        },
        { capture: true, passive: true }
      )
    for (const a of document.links) {
      if (a.id === 'duna-return') continue
      a.target = '_blank'
      a.rel = 'noopener'
    }
  }
  window.addEventListener('message', (e) => {
    if (e.source !== parent || (location.protocol !== 'file:' && e.origin !== location.origin)) return
    if (e.data === 'duna:wide' || e.data === 'duna:inline')
      document.documentElement.toggleAttribute('data-wide', e.data === 'duna:wide')
  })
  window.addEventListener(
    'keydown',
    (e) => {
      if (
        e.key !== 'Escape' ||
        e.repeat ||
        document.querySelector(
          'dialog[open],#menuToggle[aria-expanded=true],#timeToggle[aria-expanded=true],body.photo,body.filming'
        )
      )
        return
      e.preventDefault()
      e.stopImmediatePropagation()
      send('exit')
    },
    true
  )
  window.addEventListener('duna-lost', () => send('failed'))
  onLoad()
})()
