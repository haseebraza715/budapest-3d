# The Crossing

Run these commands from the repository root with Python 3.9 or newer. The first
prints all 18 cuts and checks the [camera track](../../web/assets/budapest/wire/cameras.json).
The second shows the exact source pair and pose at 8 seconds, on the Grand Stairway.

```sh
python3 tools/film/timeline.py
python3 tools/film/timeline.py --frame 240
```

Frames run from 0 to 734 at 30 fps. A cut includes its starting frame. Each
[shot](timeline.py) ties a live scene to a source take, starting index and
caption. For example, frame 240 maps to `stairs-40`. When changing a cut, update
the `shots` array in [view.js](../../web/assets/budapest/wire/view.js) too.
The viewer uses the film frame number to index the camera track directly.

## Recompose the panels on macOS

This optional step needs the Xcode Command Line Tools, FFmpeg with libx264,
and your own source pairs. The repository includes the finished film, camera
track and comparison stills. The 1,470 full source images are separate inputs.

```sh
mkdir -p build
python3 tools/film/timeline.py --manifest > build/manifest.json
xcrun clang++ -O3 -std=c++20 -fobjc-arc -framework AppKit -framework ImageIO \
  -framework CoreGraphics -framework CoreText tools/film/panels.mm -o build/panels
```

For each `pair` in the manifest, put two matching JPEGs in a flat `pairs/`
directory, e.g. `pairs/stairs-40-lit.jpg` and `pairs/stairs-40-lines.jpg`.
Use the same dimensions, lens, pose and simulation time for both. The
compositor crops each to 960 × 984, adds the labels and divider, then writes
1920 × 1080 BGRA pixels to standard output. Pipe the frames directly to the
encoder. This command makes a silent preview and leaves the bundled movie intact.

```sh
set -o pipefail
build/panels pairs < build/manifest.json | ffmpeg -v error \
  -f rawvideo -pix_fmt bgra -s 1920x1080 -framerate 30 -i pipe:0 \
  -c:v libx264 -crf 18 -pix_fmt yuv420p -movflags +faststart build/preview.mp4
```

## Regenerate the browser track

For each source pair, supply a matching JSON file such as `pairs/stairs-40.json`.
It can contain the pose directly or an object with a `pose` field. A pose is
`[eye, right, up, forward, verticalFovDegrees, u, v]`. The first four entries
are XYZ vectors. Use a unit forward vector. The city and interior takes store
`[clockSeconds, hour]` in `[u, v]`. The Parliament exterior takes reverse them.

```sh
python3 tools/film/timeline.py --poses pairs > build/cameras.json
cmp build/cameras.json web/assets/budapest/wire/cameras.json
```

The browser rows begin with clock seconds and local hour and end with the
vertical field of view in degrees. The middle values are eye and target XYZ
for outdoor scenes, or X, Z, yaw and pitch in radians for indoor scenes.
