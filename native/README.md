# Duna for Mac

Explore central Budapest offline. The Mac app opens at Parliament at dusk with sound off. It has 27 viewpoints, 44 close-ups and a 32-second camera tour called *Blue Hour*. The web version has its own controls and camera selection.

## Build and run

Use a Metal-capable Mac with macOS 14 or later and Xcode or its Command Line Tools. From this directory, run

```sh
zsh native.zsh
open build/Duna.app
```

The script compiles C++20 and Objective-C++, copies the assets, signs the app locally and runs the CPU tests. Metal compiles the shaders at launch. For an app-only build, run `zsh Budapest/build.sh`. You can move the whole app bundle after building. It uses an ad hoc signature and has no Apple notarization.

## Explore

| Key or gesture | Action |
| --- | --- |
| H, C, F | Keyboard guide, hide controls, full screen |
| M, ← / → | Open places, step through viewpoints |
| G, then Tab | Open the map, switch between the city and riverfront |
| K, Shift K | Next or previous close-up |
| Drag, right-drag, scroll | Orbit, look around, zoom |
| W A S D, Q E, Shift | Fly, change altitude, move faster |
| T, Space | Tour the viewpoints, pause or resume |
| J, Shift J, Esc | Toggle *Blue Hour*, replay, leave the film |
| B | Toggle the music from *The Crossing* |
| L, [ / ], Y, O | Change lighting preset, adjust the clock, cycle the day, restore the view's lighting |
| R, V, P | Toggle rain, switch resolution, save a 4K still |

## Test and measure

`zsh native.zsh` checks the map, geometry, cameras, lighting, navigation, vegetation and 16,000 human poses. Run the following in a logged-in Mac desktop session to also decode the score and test movie timing, camera takeover and the close-up shortcuts. It needs AppKit, Core Audio and Metal access.

```sh
zsh native.zsh --controls
```

For a still, two map images or performance measurements, use the built executable.

```sh
app=build/Duna.app/Contents/MacOS/Duna
"$app" --still build/parliament.png 2 22 3
"$app" --maps build
"$app" --bench
"$app" --live-bench
```

The still arguments are the output path, viewpoint number (1–27), local hour, elapsed simulation seconds and optional rain intensity (0–1). The benchmark renders 360 offscreen 1080p frames. The live test opens a window and measures 24 frames per viewpoint after warm-up. Keep it visible. Use the reported **presented** frame rate for display performance. An inactive screen can suppress presentation timestamps or trigger a timeout.

## Export a matched set of views

From `native/`, the following commands render the 27 city viewpoints at a fixed hour. Each destination receives numbered PNGs. Use an empty directory for each run.

```sh
app=build/Duna.app/Contents/MacOS/Duna
mkdir -p build/day build/night
"$app" --tour build/day 16.8
"$app" --tour build/night 22
```

[Renderer.h](Budapest/src/Renderer.h) prepares the materials, HDR skies and foliage textures while it builds the city and compiles shaders. It waits for the texture uploads before drawing. This overlaps startup work and can increase peak memory during loading.

The renderer reuses a vertex only when its full 32-byte record matches. A shared position with a different normal, colour or material stays separate. The index buffer preserves triangle order across the main view, reflections and shadows. For the bundled city, 19,958,808 corners reference 14,554,141 vertices. The vertex and index buffers together occupy about 520 MiB after compaction, down from 609 MiB.

The renderer groups static triangles by neighbourhood. Dense cells get smaller bounds so the camera, reflection and local shadow passes can skip hidden geometry. Neighbouring visible ranges still share a draw call. Foliage and clock hands include padding for animation.

[Export.h](Budapest/src/Export.h) alternates two output textures. Metal can draw the next sample while the CPU reads and encodes the previous one. The second target adds about 32 MiB at 4K. The film keeps its original shutter sampling and blend order. The `--bench` command still waits for each frame, so its serial timing is separate from the speed of a PNG export.

## Assets and scope

The city map extends beyond the detailed 3D area. Buildings and traffic are approximate, and boats, people, lighting and weather are simulated. The native build uses the three bundled map files and needs no download or Python setup.

- [Map and terrain data](Budapest/map/README.md) include © [OpenStreetMap contributors](https://www.openstreetmap.org/copyright) under ODbL and Mapzen terrain with EU-DEM data.
- [Materials](Budapest/Materials/README.md) and [sky panoramas](Budapest/Skies/README.md) come from Poly Haven under CC0.
- [The Crossing](score/Credits.md) is the only music in the app.
