# Budapest in 3D

Explore Budapest from Gellért Hill, follow Tram 2 along the Danube or step inside Parliament. Pause the film and take over the camera to see the city and its wireframe move together.

**[Play the film](https://haseebraza715.github.io/budapest-wireframe.html#film)** · [Explore the city](https://haseebraza715.github.io/assets/budapest/play/city.html) · [How I built it](https://haseebraza715.github.io/budapest.html)

[![Daylight over Budapest from Gellért Hill. The Danube runs between Buda Castle on the left and Pest on the right.](docs/images/gellert.webp)](https://haseebraza715.github.io/budapest-wireframe.html#hill)

## Run locally

You need Python 3.9+ and a browser with WebGL 2. The viewer uses WebGPU when available. The film, maps and meshes are included, so you can run it offline after downloading the project.

```sh
git clone --depth 1 https://github.com/haseebraza715/budapest-3d.git
cd budapest-3d
python3 run.py --open
```

On Windows use `py -3 run.py --open`. You can also [download the ZIP](https://github.com/haseebraza715/budapest-3d/archive/refs/heads/main.zip) and run the last command inside the extracted folder. Allow about 330 MB for the download.

With the server running, open [the film](http://127.0.0.1:8000/#film), [the city](http://127.0.0.1:8000/assets/budapest/play/city.html) or [a walk inside Parliament](http://127.0.0.1:8000/assets/budapest/play/house/Walk.html?room=stairs). Press **Ctrl+C** in the terminal to stop. If port 8000 is busy, use `python3 run.py --port 0 --open`.

## Try the film at 0:08

At eight seconds, choose **Explore this view**. The camera starts at the exact position recorded for frame 240, looking up at the ceiling of the Grand Stairway. The shaded view is on the left and the wireframe is on the right. On a phone in portrait, the two views stack.

[![Night view of the Hungarian Parliament, with the finished render on the left and a matching green wireframe on the right. Play the interactive film.](web/assets/budapest/wire/film.webp)](https://haseebraza715.github.io/budapest-wireframe.html#film)

**Drag** to look around. **Scroll or pinch** to zoom. Move the clock to change the light. Choose **Reset** to recover the original framing or **Film** to return to the same moment.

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

## How the city is built

The street plan starts with 14,855 building footprints. C++ generates the city blocks and individual landmarks such as [Parliament](native/Budapest/src/Parliament.h), [Chain Bridge](native/Budapest/src/Bridge.h) and [Gellért Hill](native/Budapest/src/Gellert.h). The Mac app draws the scene with Metal. The browser streams an exported mesh and animates the traffic, boats and people locally.

| If you want to… | Start here |
| --- | --- |
| Follow a film frame into the 3D viewer | [Frame 240 walkthrough](docs/development.md#trace-one-frame) · [Film timeline](tools/film/README.md) |
| Change a camera, tram route or material | [Browser source guide](web/README.md) |
| Trace the streets back to the data | [Map generator](native/Budapest/map/README.md) |
| Rebuild the meshes | [City](native/pack/README.md) · [Parliament](native/parliament/README.md) · [Vigadó tér](native/vigado/README.md) |
| Check a change | [Tests](tests/README.md) · [Browser timings](docs/development.md#measure-loading-time) · [Metal benchmarks](native/README.md#test-and-measure) |

The [development guide](docs/development.md#what-can-be-rebuilt) records which parts can be regenerated, including the full-detail city. The light mesh is bundled with its decoder. The original light encoder and the film’s source frame pairs are separate.

## Build the Mac app

The native version uses C++20, Objective-C++ and Metal. On a Metal-capable Mac with macOS 14 or newer and the Xcode Command Line Tools, run these from the repository root.

```sh
zsh native/native.zsh
open native/build/Duna.app
```

Press **M** for the 27 viewpoints, **G** for the map and **H** for shortcuts. See the [Mac guide](native/README.md) for still export, controls and benchmarks. The paired film viewer and the two walks run in the browser.

## Credits and licensing

The original source code is [MIT licensed](LICENSE). The maps, textures, recordings and renders have separate terms in [Sources and credits](CREDITS.md). Map data © [OpenStreetMap contributors](https://www.openstreetmap.org/copyright). Weather, traffic and tram service are simulated.
