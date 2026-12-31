# Vigadó tér river walk

Build a local version of the 100 m walk beside the Danube. The C++ generator places the concert hall, square, café, landing and tram tracks in the surrounding Budapest scene. The [browser player](../../web/assets/budapest/play/walk/Walk.html) handles movement, collisions, lighting and weather.

## Build and preview

On macOS, install the Xcode Command Line Tools and Python 3. The build uses C++20, zlib, a POSIX shell and the Python standard library. Run these commands from this directory.

```sh
sh run.sh
python3 -m http.server 8765 --bind 127.0.0.1 --directory build/preview
```

Open [the rebuilt walk](http://127.0.0.1:8765/walk/Walk.html) in a browser with WebGPU or WebGL 2. Use **W A S D** or the arrow keys to walk, drag to look around and press **R** to return to the start. Stop the server with **Ctrl C**.

The build writes to the ignored `build/` directory. It uses [the shared city headers](../Budapest/src), [map files](../Budapest/map/README.md) and [browser packing tools](../pack). It checks tile and object offsets, route coordinates, mesh blocks and the preview's asset paths. The street encoder also checks every reconstructed map cell. To repeat the packing checks and refresh the browser files after a player edit, run `python3 preview.py`. For C++ changes, rerun `sh run.sh`.

## Edit the scene

- [Alignment.h](Alignment.h) sets the origin at the Little Princess railing. Local coordinates are in metres with X inland, Y up and Z downstream. The player can walk from −50 to +50 m along Z. Geometry extends past those limits.
- [Quay.h](Quay.h) assembles the paving, trees, statue and street furniture. [Streetcraft.h](Streetcraft.h), [Landing.h](Landing.h), [Tracks.h](Tracks.h) and [KorzoCafe.h](KorzoCafe.h) generate the individual structures.
- [VigadoHall.h](VigadoHall.h) builds the concert hall in its own façade coordinates. [VigadoGarden.h](VigadoGarden.h) lays out planting, ironwork and the fountain.
- [WalkingBody.h](WalkingBody.h) builds the first-person clothing and shoes. [export.cpp](export.cpp) stores one idle pose and 16 stride phases alongside the other actors, their paths and the scenery.
- [prepare.py](prepare.py) adjusts temporary headers in `build/include/` to remove overlapping city geometry and align the tram tracks. These changes depend on specific fragments in the shared headers. The script stops if a fragment changes.

## Scope

This build uses the current shared buildings, trees and people. The shipped walk was exported from an earlier city revision, so geometry, materials and mesh counts can differ. The layout and elevations are approximate. The walk omits distant details outside its viewing area.

The preview links to the checkout's existing scripts, [textures](../Budapest/Materials/README.md), sky images and sound. Keep it inside the checkout. The build leaves the shipped web files and Mac app unchanged.

Map data © [OpenStreetMap contributors](https://www.openstreetmap.org/copyright). See the [map credits](../Budapest/map/README.md) and [sky credits](../Budapest/Skies/README.md).
