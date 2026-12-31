# Parliament walk

Generate the seven interiors of the [browser walk](../../web/assets/budapest/play/house/Walk.html) and their lighting on the CPU. Each room uses its own local coordinates in metres, with Y pointing up. The rooms are separate reconstructions of the visitor route.

## Build and compare

Use a little-endian Mac with Xcode Command Line Tools. The mesh exporter needs C++20. The lighting and comparison steps use Python 3.10+ and its standard library. Run these commands from `native/parliament`.

```sh
sh build.sh
sh build.sh --check
```

The first command writes `build/room1.bin` through `build/room7.bin` and `build/shell.bin`. The second rebuilds the meshes, bakes the lighting, then compares every packed interior vertex, the two decompressed lighting datasets and probe bounds with the local browser assets. A mismatch exits with an error. Floating-point results can vary across compilers and processors. The comparison target for the seven rooms is **2,037,017 triangles**.

| ID | Source | Visitor stop |
| --- | --- | --- |
| 1 | [Stairs.h](rooms/Stairs.h) | Grand Stairway |
| 2 | [Dome.h](rooms/Dome.h) | Dome Hall |
| 3 | [Chamber.h](rooms/Chamber.h) | Upper House Chamber |
| 4 | [Lounge.h](rooms/Lounge.h) | Upper House Lounge |
| 5 | [Seventeen.h](rooms/Seventeen.h) | Stairway XVII |
| 6 | [Ney.h](rooms/Ney.h) | Béla Ney Hall |
| 7 | [Gallery.h](rooms/Gallery.h) | Gallery |

## Preview an edit

Choose a new directory for each preview. This step also needs zlib, included in the Mac SDK. From the same folder run

```sh
sh build.sh --preview build/preview
python3 -m http.server 8765 --bind 127.0.0.1 --directory build/preview
```

Open [the Grand Stairway](http://127.0.0.1:8765/house/Walk.html?room=stairs) or [Dome Hall](http://127.0.0.1:8765/house/Walk.html?room=dome). The preview links to the existing browser files and stream assets, including the texture atlas. Keep the checkout in place and edit source files directly. The preview is local and is not a standalone distribution.

[walk.py](walk.py) replaces the interior triangles at the beginning of the browser stream, shifts the remaining tile and actor offsets and runs the shared [mesh compressor](../pack/compact.cpp). It preserves the shipped exterior and actors. [bake.py](bake.py) rebuilds the 40 × 36 × 64 lighting grid and two reflection panoramas per room. The cameras, movement limits, photo textures and shaders stay as authored in [house](../../web/assets/budapest/play/house). Large layout changes may also need updates to those files and to the probe positions in `bake.py`.

## Paired viewer

The film can enter the rooms without visiting the square. The viewer decodes the beginning of the full mesh through the last room, including the rest of its 32,766-index block. Keeping the entire block preserves wireframe quantization. The standalone walk reads the full stream.

The first-person feet are stored after the outdoor geometry. [walk.py](walk.py) copies their six complete blocks into a separate compressed asset for the paired viewer and records the offsets in the manifest. The `--check` command compares these blocks with the full mesh. A preview regenerates the asset and offsets together.

## Mesh format and scope

[Geometry.h](../Budapest/src/Geometry.h) supplies the shared mesh primitives. [Museum.h](Museum.h) smooths curved surfaces and bakes a local light factor per vertex. [export.cpp](export.cpp) writes unindexed triangles, three 20-byte records per triangle, without a header. A Python `struct` format for each record is `<3f4b4B`. The fields are XYZ, three signed normal components scaled by 127, a signed material tag scaled by four, then red, green, blue and the light factor.

[Miniature.h](rooms/Miniature.h) preserves the façade used by the 1:100 model in Béla Ney Hall. Its window tracery differs from the native city's [Parliament.h](../Budapest/src/Parliament.h). The extra shell export combines that façade at full scale with the [east entrance](rooms/East.h). It uses local coordinates and omits the city placement and exterior shading pass. The preview and byte comparisons cover the interiors only. The Mac app and the photo atlas are built separately.
