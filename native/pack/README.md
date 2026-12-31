# Rebuild the full-detail city

Run these commands from the repository root on a Mac with Python 3.9+, Xcode Command Line Tools, C++20 and zlib. Python needs no extra packages. The exporter reads [the native scene](../Budapest/src/) and its [bundled map data](../Budapest/map/README.md) offline.

```sh
native/pack/run.sh
python3 native/pack/web.py --check
```

The build generates browser-specific headers in the ignored `native/pack/build/include/` directory, exports the scene and actor routes, indexes the mesh and packs the roads. It checks tile and object ranges, triangle tags, buffer sizes and all 67,108,864 road cells. The separate `--check` compares 14 mesh chunks plus metadata, people, foliage and roads byte for byte with the shipped full-detail viewer. Different compilers, CPUs or compression libraries can change the bytes.

## Preview an edit

Change the native scene and run the following with a fresh preview directory.

```sh
native/pack/run.sh
python3 native/pack/web.py --preview native/pack/build/preview
python3 -m http.server 8001 --bind 127.0.0.1 --directory native/pack/build/preview
```

Open [the rebuilt city](http://127.0.0.1:8001/assets/budapest/play/city.html). Stop the server with Ctrl+C. The preview copies the site and updates only that copy. The script refuses existing destinations and paths inside `web/`.

`compact.cpp` creates the **full-detail** indexed mesh. Light mode uses a separate encoder and shares the original mesh offsets, so the preview disables it. The preview reuses the shipped textures, shaders, film and walking tours. Review `partition.py` when changing the native scene assembly or detail settings.
