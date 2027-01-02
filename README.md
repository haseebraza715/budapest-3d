# Budapest in 3D

I built central Budapest in C++. You can pause the film and take over the camera.

**[City map](https://haseebraza715.github.io/budapest.html#map)** · [Play the film](https://haseebraza715.github.io/budapest-wireframe.html#film) · [Run locally](#run-locally)

[![View from Gellért Hill looking north along the Danube. Open this spot in 3D.](docs/images/gellert.webp)](https://haseebraza715.github.io/assets/budapest/play/city.html?enter=hill)

*The Danube from [Gellért Hill](https://haseebraza715.github.io/assets/budapest/play/city.html?enter=hill). Ride [Tram 2](https://haseebraza715.github.io/assets/budapest/play/city.html?tram=2) or walk by the river at [Vigadó tér](https://haseebraza715.github.io/assets/budapest/play/walk/Walk.html).*

## Run locally

You need Python 3.9+ and a WebGL 2 browser. The film and models come with the download (about 330 MB), so you can run it offline.

```sh
git clone --depth 1 https://github.com/haseebraza715/budapest-3d.git
cd budapest-3d
python3 run.py --open
```

This opens [the film](http://127.0.0.1:8000/#film). [Open the full-detail city](http://127.0.0.1:8000/assets/budapest/play/city.html?mesh=full) in a second tab. Press **Ctrl+C** in the terminal to stop the server.

<details>
<summary>Windows, ZIP download or a busy port</summary>

[Download the ZIP](https://github.com/haseebraza715/budapest-3d/archive/refs/heads/main.zip), extract it and open a terminal in the folder containing `run.py`. Run `py -3 run.py --open` on Windows or `python3 run.py --open` on macOS and Linux.

If port 8000 is busy, add `--port 0` and use the address printed in the terminal.

</details>

<details>
<summary>Build the native Mac app</summary>

The [Mac app](native/README.md) uses Metal. With macOS 14+ and the Xcode Command Line Tools installed, run these commands from the repository root.

```sh
zsh native/native.zsh
open native/build/Duna.app
```

Press **G** for the map, **M** for 27 viewpoints and **K** to cycle through 44 close-ups. The interactive film and walking tours run in the browser.

</details>

## Inside Parliament at 0:08

Pause [the film](https://haseebraza715.github.io/budapest-wireframe.html#film) at **0:08** and choose **Explore this view**. Drag the wireframe to look around the Grand Stairway. Both views move together. Choose **Film** to return to the same frame.

[![Frame 240. The Grand Stairway in Parliament next to its wireframe of 386,821 triangles. Open the 3D view.](docs/images/frame-240.jpg)](https://haseebraza715.github.io/budapest-wireframe.html#stairs)

<details>
<summary>How the viewer finds this exact camera</summary>

I saved the [camera position and orientation](web/assets/budapest/wire/cameras.json) for each of the film's 735 frames. At 30 fps, 0:08 is frame 240.

```sh
python3 tools/film/timeline.py --frame 240
```

This prints the camera and the source pair, `stairs-40`. The [viewer](web/assets/budapest/wire/view.js) opens the [Grand Stairway](native/parliament/rooms/Stairs.h) at that angle and draws the [triangle edges](web/assets/budapest/wire/draw.js) in the second panel. [Follow frame 240 through the code](docs/development.md#trace-one-frame).

</details>

## Seven versions of Parliament

Look at the windows under the arches. The glass started almost flush with the wall. I moved it back, added stone trim and lit each arch.

| [First model](https://haseebraza715.github.io/budapest-wireframe.html#builds-1-1) | [Final model](https://haseebraza715.github.io/budapest-wireframe.html#builds-7-1) |
| :---: | :---: |
| [![Early riverside façade with shallow windows](web/assets/budapest/wire/1-lit.webp)](https://haseebraza715.github.io/budapest-wireframe.html#builds-1-1) | [![Recessed windows and individually lit arches on the same façade](web/assets/budapest/wire/19-lit.webp)](https://haseebraza715.github.io/budapest-wireframe.html#builds-7-1) |
| [![First wireframe of the arches](web/assets/budapest/wire/1-lines.webp)](https://haseebraza715.github.io/budapest-wireframe.html#builds-1-1) | [![Final wireframe showing the added stonework](web/assets/budapest/wire/19-lines.webp)](https://haseebraza715.github.io/budapest-wireframe.html#builds-7-1) |

The model grew from 170,638 to 557,893 triangles. Compare all seven versions at the [arcade](https://haseebraza715.github.io/budapest-wireframe.html#builds-1-1), [dome](https://haseebraza715.github.io/budapest-wireframe.html#builds-1-0) or [riverbank](https://haseebraza715.github.io/budapest-wireframe.html#builds-1-2). The slider shows saved frames. **Live 3D** opens the final version.

## Explore Budapest

Each picture opens a 3D scene. Drag to look around. Scroll or pinch to zoom.

| [Ride Tram 2](https://haseebraza715.github.io/assets/budapest/play/city.html?tram=2) | [Chain Bridge](https://haseebraza715.github.io/budapest-wireframe.html#bridge) |
| :---: | :---: |
| [![Yellow tram on the Pest bank](docs/images/tram.webp)](https://haseebraza715.github.io/assets/budapest/play/city.html?tram=2) | [![Chain Bridge and Buda Castle across the water](docs/images/chain-bridge.webp)](https://haseebraza715.github.io/budapest-wireframe.html#bridge) |
| **[Grand Stairway](https://haseebraza715.github.io/assets/budapest/play/house/Walk.html?room=stairs)** | **[Dome Hall](https://haseebraza715.github.io/budapest-wireframe.html#hall)** |
| [![Red carpet on the Grand Stairway](docs/images/staircase.webp)](https://haseebraza715.github.io/assets/budapest/play/house/Walk.html?room=stairs) | [![Looking up at the ribs of the dome](docs/images/dome.webp)](https://haseebraza715.github.io/budapest-wireframe.html#hall) |

Walk with **W A S D** inside Parliament or at Vigadó tér. Ride [Tram 4](https://haseebraza715.github.io/assets/budapest/play/city.html?tram=4) or [Tram 6](https://haseebraza715.github.io/assets/budapest/play/city.html?tram=6) along the Grand Boulevard.

[How I built Budapest](https://haseebraza715.github.io/budapest.html) · [Browse 650 pictures](https://haseebraza715.github.io/budapest-pictures.html)

## Where to start in the code

I started with [14,855 building footprints](native/Budapest/map/README.md) from OpenStreetMap. I modelled [Parliament](native/Budapest/src/Parliament.h) and [Chain Bridge](native/Budapest/src/Bridge.h) separately in C++. The [browser viewer](web/README.md) draws the exported scene with WebGPU or WebGL 2.

- Change [tram motion](web/assets/budapest/play/shared/trams.js), a [viewpoint](web/assets/budapest/play/city/views.js) or a [film cut](tools/film/README.md).
- Rebuild [the city](native/pack/README.md), [Parliament's rooms](native/parliament/README.md) or [Vigadó tér](native/vigado/README.md).
- [Run tests](tests/README.md), [time browser loads](docs/development.md#measure-loading-time) or [measure Metal frame times](native/README.md#test-and-measure).

New city exports use [full detail](docs/development.md#what-can-be-rebuilt). The repository excludes the lightweight model's encoder and the original frame pairs for recutting the film.

## Credits

The [MIT license](LICENSE) covers the original code. See [credits](CREDITS.md) for maps, textures, recordings and renders. Map data © [OpenStreetMap contributors](https://www.openstreetmap.org/copyright). Weather, traffic and tram service are simulated.
