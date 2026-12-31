# Budapest in 3D

I built central Budapest in C++. Pause the film at any frame and take over the camera.

**[Play the film](https://haseebraza715.github.io/budapest-wireframe.html#film)** · [Open the city](https://haseebraza715.github.io/assets/budapest/play/city.html) · [Run locally](#run-locally)

[![Play the film. Parliament at night beside the wireframe of the same shot.](web/assets/budapest/wire/film.webp)](https://haseebraza715.github.io/budapest-wireframe.html#film)

At **0:08**, choose **Explore this view**. Drag the wireframe on the right to look around Parliament's Grand Stairway on the left. On a phone in portrait, the views stack. Choose **Film** to resume where you paused.

## Seven versions of Parliament

Look at the windows under the arches. In the first model the glass sat almost flush with the wall. I moved it back, added stone trim and changed where the light falls.

| [First model](https://haseebraza715.github.io/budapest-wireframe.html#builds-1-1) | [Final model](https://haseebraza715.github.io/budapest-wireframe.html#builds-7-1) |
| --- | --- |
| [![Early riverside façade with shallow windows](web/assets/budapest/wire/1-lit.webp)](https://haseebraza715.github.io/budapest-wireframe.html#builds-1-1) | [![Recessed windows and individually lit arches on the same façade](web/assets/budapest/wire/19-lit.webp)](https://haseebraza715.github.io/budapest-wireframe.html#builds-7-1) |

<details>
<summary>Compare the wireframes</summary>

| [170,638 triangles](https://haseebraza715.github.io/budapest-wireframe.html#builds-1-1) | [557,893 triangles](https://haseebraza715.github.io/budapest-wireframe.html#builds-7-1) |
| --- | --- |
| [![Wireframe of the first arcade](web/assets/budapest/wire/1-lines.webp)](https://haseebraza715.github.io/budapest-wireframe.html#builds-1-1) | [![Denser mesh around the arches and stonework](web/assets/budapest/wire/19-lines.webp)](https://haseebraza715.github.io/budapest-wireframe.html#builds-7-1) |

</details>

Drag through all seven versions at the [arcade](https://haseebraza715.github.io/budapest-wireframe.html#builds-1-1), [dome](https://haseebraza715.github.io/budapest-wireframe.html#builds-1-0) or [riverbank](https://haseebraza715.github.io/budapest-wireframe.html#builds-1-2). The slider uses stills from each version. The 3D view opens the latest model.

## Start on Gellért Hill

[![Open the city from Gellért Hill, looking down the Danube toward Buda Castle and Pest.](docs/images/gellert.webp)](https://haseebraza715.github.io/assets/budapest/play/city.html)

Ride [Tram 2](https://haseebraza715.github.io/assets/budapest/play/city.html?tram=2) along the Danube or take [Tram 4](https://haseebraza715.github.io/assets/budapest/play/city.html?tram=4) or [Tram 6](https://haseebraza715.github.io/assets/budapest/play/city.html?tram=6) around the Grand Boulevard. To explore on foot, open [Vigadó tér](https://haseebraza715.github.io/assets/budapest/play/walk/Walk.html) or [Parliament](https://haseebraza715.github.io/assets/budapest/play/house/Walk.html?room=stairs) and use **W A S D**.

Pick a picture to open its 3D view. Pinch or scroll to zoom, or move the clock to change the light.

| [Tram 2](https://haseebraza715.github.io/budapest-wireframe.html#tram) | [Chain Bridge](https://haseebraza715.github.io/budapest-wireframe.html#bridge) |
| :---: | :---: |
| [![Yellow tram at a stop on the Pest bank](docs/images/tram.webp)](https://haseebraza715.github.io/budapest-wireframe.html#tram) | [![Chain Bridge and Buda Castle across the water](docs/images/chain-bridge.webp)](https://haseebraza715.github.io/budapest-wireframe.html#bridge) |
| **[Grand Stairway](https://haseebraza715.github.io/budapest-wireframe.html#stairs)** | **[Dome Hall](https://haseebraza715.github.io/budapest-wireframe.html#hall)** |
| [![Red carpet and gold ceiling inside Parliament](docs/images/staircase.webp)](https://haseebraza715.github.io/budapest-wireframe.html#stairs) | [![Looking up at the ribs of the dome](docs/images/dome.webp)](https://haseebraza715.github.io/budapest-wireframe.html#hall) |

## Run locally

You'll need Python 3.9 or newer and a browser with WebGL 2. The download includes the film and models, about 330 MB in all. After that you can run it offline.

```sh
git clone --depth 1 https://github.com/haseebraza715/budapest-3d.git
cd budapest-3d
python3 run.py --open
```

Open [the film](http://127.0.0.1:8000/#film) or [the full city model](http://127.0.0.1:8000/assets/budapest/play/city.html?mesh=full). Press **Ctrl+C** in the terminal to stop the server.

<details>
<summary>Windows, ZIP download or a busy port</summary>

You can [download the ZIP](https://github.com/haseebraza715/budapest-3d/archive/refs/heads/main.zip) instead of cloning. Extract it and open a terminal in the folder that contains `run.py`. On Windows run `py -3 run.py --open`. On macOS or Linux run `python3 run.py --open`.

If port 8000 is busy, add `--port 0` and use the address the server prints.

</details>

<details>
<summary>Build the native Mac app</summary>

The [Mac app](native/README.md) draws the city with Metal. You'll need macOS 14 or newer and the Xcode Command Line Tools. Run these commands from the repository root.

```sh
zsh native/native.zsh
open native/build/Duna.app
```

Press **M** for the 27 viewpoints, **G** for the map and **H** for shortcuts. Use the browser for the film and both walks.

</details>

## Inside frame 240

I saved the camera position for every frame. At 30 frames per second, eight seconds into the film is frame 240. You can print its coordinates from the project folder.

```sh
python3 tools/film/timeline.py --frame 240
```

The [viewer](web/assets/budapest/wire/view.js) looks up frame 240 in the [camera track](web/assets/budapest/wire/cameras.json) and draws the [Grand Stairway](native/parliament/rooms/Stairs.h) twice. The second pass draws only the [triangle edges](web/assets/budapest/wire/draw.js). Both views share one camera.

[How I built Budapest in 3D](https://haseebraza715.github.io/budapest.html)

<details>
<summary>Change a building, a tram route or a camera</summary>

The [map generator](native/Budapest/map/README.md) starts with 14,855 building footprints. [Parliament](native/Budapest/src/Parliament.h), [Chain Bridge](native/Budapest/src/Bridge.h) and [Gellért Hill](native/Budapest/src/Gellert.h) have their own C++ models. The [browser](web/README.md) loads the exported geometry and draws it with WebGPU or WebGL 2.

- [Follow frame 240 through the code](docs/development.md#trace-one-frame) or [edit the film timeline](tools/film/README.md).
- [Change tram motion](web/assets/budapest/play/shared/trams.js) or [edit a city view](web/assets/budapest/play/city/views.js).
- Rebuild [the city](native/pack/README.md), [Parliament](native/parliament/README.md) or [Vigadó tér](native/vigado/README.md).
- [Run the tests](tests/README.md), [time browser loads](docs/development.md#measure-loading-time) or [measure Metal frame times](native/README.md#test-and-measure).

You can [rebuild the full city](docs/development.md#what-can-be-rebuilt). The smaller model comes with its decoder. The original encoder and the source frames for recutting the film are separate.

</details>

## Credits

The [MIT license](LICENSE) covers the original code. See [sources and credits](CREDITS.md) for the maps, textures, recordings and renders. Map data © [OpenStreetMap contributors](https://www.openstreetmap.org/copyright). Weather, traffic and tram service are simulated.
