# Budapest in 3D

I built a model of central Budapest from 14,855 building footprints. You can ride Tram 2 along the Danube, walk up the Grand Stairway inside Parliament, or pause the film and take over the camera.

**[Play the interactive film](https://haseebraza715.github.io/budapest-wireframe.html#film)** · [Explore the city](https://haseebraza715.github.io/assets/budapest/play/city.html) · [How I built it](https://haseebraza715.github.io/budapest.html)

[![Daylight over Budapest from Gellért Hill. The Danube runs between Buda Castle on the left and Pest on the right.](docs/images/gellert.webp)](https://haseebraza715.github.io/budapest-wireframe.html#hill)

## Run it locally

You need Python 3.9 or newer and a browser with WebGPU or WebGL 2. The download is about 330 MB and includes the film and scene data. No package install, API key or Mac is required.

```sh
git clone --depth 1 https://github.com/haseebraza715/budapest-3d.git
cd budapest-3d
python3 run.py --open
```

On Windows use `py -3 run.py --open`. If you prefer a [ZIP download](https://github.com/haseebraza715/budapest-3d/archive/refs/heads/main.zip), unzip it first and run the last command inside the extracted folder.

The viewer opens at [127.0.0.1:8000](http://127.0.0.1:8000/#film). Keep the terminal open. Press **Ctrl+C** to stop. If the port is taken, use `python3 run.py --port 0 --open`.

## Take over the camera

[![Night view of the Hungarian Parliament, with the finished render on the left and a matching green wireframe on the right. Play the interactive film.](web/assets/budapest/wire/film.webp)](https://haseebraza715.github.io/budapest-wireframe.html#film)

Pause at **0:08** and choose **Explore this view**. Look up at the ceiling. The two panels use the same camera. You can trace each arch from the shaded surface to its triangles. The wireframe is on the right on desktop and below the render on a phone in portrait.

- Drag either panel to look around. Scroll or pinch to zoom.
- Move the clock to change the light. Choose **Resume** to let the scene move.
- **Reset** returns to the recorded viewpoint. **Film** takes you back to the same timestamp.
- **Full city** opens the map, tram rides and first-person walks.

## Pick a place

| [Tram 2 on the Pest bank](https://haseebraza715.github.io/budapest-wireframe.html#tram) | [Chain Bridge](https://haseebraza715.github.io/budapest-wireframe.html#bridge) |
| --- | --- |
| [![Yellow Tram 2 passing the riverfront stop](docs/images/tram.webp)](https://haseebraza715.github.io/budapest-wireframe.html#tram) | [![Chain Bridge and Buda Castle across the water](docs/images/chain-bridge.webp)](https://haseebraza715.github.io/budapest-wireframe.html#bridge) |
| **[Grand Stairway](https://haseebraza715.github.io/budapest-wireframe.html#stairs)** | **[Dome Hall](https://haseebraza715.github.io/budapest-wireframe.html#hall)** |
| [![The red carpet and gold ceiling of the Grand Stairway](docs/images/staircase.webp)](https://haseebraza715.github.io/budapest-wireframe.html#stairs) | [![Looking straight up at the ribs of the dome](docs/images/dome.webp)](https://haseebraza715.github.io/budapest-wireframe.html#hall) |

For a street-level view, try [Vigadó tér](https://haseebraza715.github.io/assets/budapest/play/walk/Walk.html) or [a walk inside Parliament](https://haseebraza715.github.io/assets/budapest/play/house/Walk.html?room=stairs). On a keyboard, use **W A S D** to move.

## Seven versions of Parliament

The first version had 170,638 triangles. In the final model there are 557,893. The easiest place to see the difference is under the arches. I moved the windows back into the wall, added stone trim and changed where each lamp casts light.

[![Seven stages of the façade, from the first flat windows to the illuminated dome. Click to compare the stages.](docs/images/iterations.gif)](https://haseebraza715.github.io/budapest-wireframe.html#builds-1-1)

[Compare the seven builds](https://haseebraza715.github.io/budapest-wireframe.html#builds-1-1) from three fixed angles. These are paired stills from the original models. The live viewer always opens the latest geometry.

## Build the Mac app

The native version uses C++20, Objective-C++ and Metal. On a Metal-capable Mac with macOS 14 or newer and the Xcode Command Line Tools, run these from the repository root.

```sh
zsh native/native.zsh
open native/build/Duna.app
```

Press **M** for the 27 viewpoints, **G** for the map and **H** for shortcuts. See the [Mac guide](native/README.md) for still export, controls and benchmarks. The paired film viewer and the two walks run in the browser.

## Where to start in the code

| If you want to change… | Start here |
| --- | --- |
| How the film opens a live scene | [Frame selection](web/assets/budapest/wire/view.js) · [735 recorded camera poses](web/assets/budapest/wire/cameras.json) |
| The wireframe and camera motion | [WebGL 2 wire pass](web/assets/budapest/wire/draw.js) |
| How the two halves of the film were cut | [Timeline and compositor](tools/film/README.md) |
| The geometry of a landmark | [Parliament](native/Budapest/src/Parliament.h) · [Gellért](native/Budapest/src/Gellert.h) · [Chain Bridge](native/Budapest/src/Bridge.h) |
| The streets and buildings | [Map generators](native/Budapest/map/README.md) · [City geometry](native/Budapest/src/City.h) |
| How the city reaches the browser | [C++ mesh exporter](native/pack/README.md) · [Browser renderer](web/assets/budapest/play/webgpu.js) |
| Reflections, stone and glass | [Metal](native/Budapest/src/Danube.metal) · [WGSL](web/assets/budapest/play/shaders.js) |
| Parliament interiors and the promenade | [Parliament rooms](native/parliament/README.md) · [Vigadó tér](native/vigado/README.md) |

The browser reads precomputed meshes. Editing a C++ header changes the next native build. To see geometry edits in the browser, follow the [full-city export guide](native/pack/README.md).

Run `python3 -m unittest discover -s tests -v` for the offline viewer checks. See [the development guide](docs/development.md) for the rendering pipeline, browser tests and troubleshooting.

## Credits and licensing

The original source code is [MIT licensed](LICENSE). The maps, textures, recordings and renders have separate terms in [Sources and credits](CREDITS.md). Map data © [OpenStreetMap contributors](https://www.openstreetmap.org/copyright). Weather, traffic and tram service are simulated.
