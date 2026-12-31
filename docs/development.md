# Changing Budapest

Start with `python3 run.py --open` at the repository root. The server binds to loopback, serves only [web/](../web/) and supports seeking inside the film. The links below use port 8000. If you choose a different port, use the address printed by the server.

## Trace one frame

1. Open [the film](http://127.0.0.1:8000/#film) and pause at 8 seconds. At 30 frames per second, this is frame 240, the sixteenth frame of the Grand Stairway shot.
2. Run `python3 tools/film/timeline.py --frame 240`. The output identifies the source pair `stairs-40` and the camera saved for that frame.
3. Choose **Explore this view**. [view.js](../web/assets/budapest/wire/view.js) uses the displayed frame to find the room and read its pose from [cameras.json](../web/assets/budapest/wire/cameras.json). The film stays paused while the room loads.
4. Drag either side. The [room renderer](../web/assets/budapest/play/house/Walk.js) and [wireframe pass](../web/assets/budapest/wire/draw.js) share the camera. The right panel draws triangle edges from the mesh. The lines stay attached to the arches as you move.

The [film tools](../tools/film/README.md) include the edit timeline, camera converter and macOS compositor. The finished film and camera track are bundled. Recutting the film requires the separate source frame pairs. The [build comparison](http://127.0.0.1:8000/#builds-1-1) has 21 pairs of stills. Jumping into 3D from an early build opens the current model.

## Choose a layer

| Change | Edit | See the result |
| --- | --- | --- |
| Film controls and scene selection | [Viewer](../web/index.html) and [view.js](../web/assets/budapest/wire/view.js) | Refresh [the viewer](http://127.0.0.1:8000/#hill) |
| Tram motion or the river | [Transit](../web/assets/budapest/play/shared/trams.js), [WebGPU shaders](../web/assets/budapest/play/city/shaders.js) and [WebGL fallback](../web/assets/budapest/play/city/webgl.js) | Refresh [the city](http://127.0.0.1:8000/assets/budapest/play/city.html) |
| Landmark geometry | [C++ model](../native/Budapest/src/) | [Build the Mac app](../native/README.md) or [export a full-detail web preview](../native/pack/README.md) |
| Interior geometry or baked lighting | [Room sources and light transport](../native/parliament/README.md) | Rebuild [the Parliament walk](http://127.0.0.1:8000/assets/budapest/play/house/Walk.html?room=stairs) in a separate preview directory |
| Promenade and first-person body | [Vigadó tér](../native/vigado/README.md) | Rebuild [the river walk](http://127.0.0.1:8000/assets/budapest/play/walk/Walk.html) in a separate preview directory |

Landmarks have their own C++ files, including [Parliament](../native/Budapest/src/Parliament.h), [Gellért Hill](../native/Budapest/src/Gellert.h) and [Chain Bridge](../native/Budapest/src/Bridge.h). See [City.h](../native/Budapest/src/City.h) for surrounding streets and [Danube.metal](../native/Budapest/src/Danube.metal) for native shading.

The [map tools](../native/Budapest/map/README.md) turn an OpenStreetMap extract and elevation tiles into three packed maps and two headers. The C++ scene combines these with hand-built structures. The native app uses Metal. The browser reads precomputed chunks and renders with WebGPU or WebGL 2. A change to a Metal shader needs a corresponding browser edit to appear on both platforms.

The city, river walk and Parliament walk have separate manifests at the top of their scripts. File names in [stream/](../web/assets/budapest/play/stream/) contain the first 16 hex digits of each file’s SHA-256 digest. The viewers share textures and other assets. Use the export guides to preview geometry changes in isolation.

### What can be rebuilt

- The [full-detail city](http://127.0.0.1:8000/assets/budapest/play/city.html?mesh=full) and seven rooms have comparison commands in their guides. Raw map downloads are optional because the packed maps are included.
- The city opens in light mode. Its compressed mesh and decoder are bundled. The separate light encoder is unavailable, so new city exports use full detail.
- The bundled river walk preserves the earlier city model used for the demo. Rebuilding it uses the newer shared buildings, people and trees.

## Measure loading time

Start the local server and install Playwright Core once using the [browser test setup](../tests/README.md). Run either [benchmark](../tools/benchmark.cjs) from a second terminal at the repository root.

| Command | What it measures |
| --- | --- |
| `node tools/benchmark.cjs 8000 --first` | First entry from the film at 0.6 seconds and 8.01 seconds, then direct navigation to the default and full city. The direct tests require WebGPU. |
| `node tools/benchmark.cjs 8000` | First entry into each scene family and five quick returns per family. Checks 12 camera poses against the film track. |

Each scene family starts in a fresh Chrome context with a 1100 × 720 viewport and reduced motion. The browser process, GPU and operating system can still have warm caches. To compare two revisions, alternate the order across runs and use the median for each route. Keep the device, browser, graphics backend and canvas sizes the same.

For a film shot, the timer starts at **Explore this view** after seeking finishes. For a direct city load, it starts at navigation. Both stop on the animation frame after the first scene draw is submitted. The monitor may display that frame later. The first entry also reports **bytes**, the sum of encoded resource sizes in the scene 500 ms after the sample. This excludes the parent film page and any HTTP headers.

The default run reports **firstMs**, **medianReturnMs** and individual samples in **rows**. For frame times and image comparisons on macOS, use the [native benchmarks](../native/README.md#test-and-measure).

When you leave 3D, the viewer stops drawing and holds one loaded scene for up to 30 seconds, or 10 seconds on a coarse pointer. Switching between the city and Parliament replaces it immediately. Hiding the tab while watching the film or comparing builds releases it early. A return after release pays the loading cost again.

## Checks and troubleshooting

Run `python3 -B -m unittest discover -s tests -v` from the root. The [browser test](../tests/README.md) also plays the movie, checks the handoff and decodes each comparison.

- **Port busy** — run `python3 run.py --port 0 --open` to choose an available port.
- **Blank canvas** — open the HTTP address printed in the terminal. Enable hardware acceleration and WebGL 2 in a current browser. The wireframe uses WebGL 2 even when the shaded panel runs on WebGPU.
- **Low memory** — close other 3D tabs and use the default city detail setting. The [comparison stills](http://127.0.0.1:8000/#builds-1-1) also work without loading the scene.
- **Film fails to play** — use a browser with H.264 and AAC playback. Check the movie and its seek responses with the Python tests.
