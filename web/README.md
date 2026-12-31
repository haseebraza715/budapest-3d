# Browser viewer

Run `python3 run.py --open` from the repository root. Start in [index.html](index.html) for the film or [city.html](assets/budapest/play/city.html) for the standalone city. Both use the same scene files.

## From film to camera

[view.js](assets/budapest/wire/view.js) looks up the current frame in [cameras.json](assets/budapest/wire/cameras.json). Each shot opens either the city or a room inside Parliament. [draw.js](assets/budapest/wire/draw.js) passes the same camera to the shaded and wireframe renderers. It also controls motion, idle frames and resizing.

## Find a feature

| Feature | Files |
| --- | --- |
| City startup and detail settings | [Manifest and startup](assets/budapest/play/city.js) · [Light mesh decoder](assets/budapest/play/city/compact.js) |
| City navigation | [Map](assets/budapest/play/city/map.js) · [Viewpoints](assets/budapest/play/city/views.js) · [Controls](assets/budapest/play/city/controls.js) · [Tours](assets/budapest/play/city/tours.js) |
| Moving objects | [Simulation](assets/budapest/play/city/simulation.js) · [People](assets/budapest/play/city/people.js) · [Trams](assets/budapest/play/shared/trams.js) |
| City lighting and water | [WebGPU](assets/budapest/play/city/webgpu.js) · [Shaders](assets/budapest/play/city/shaders.js) · [WebGL 2](assets/budapest/play/city/webgl.js) |
| Parliament | [Walk and rooms](assets/budapest/play/house/Walk.js) · [Exposure](assets/budapest/play/house/exposure.js) · [Traffic](assets/budapest/play/house/traffic.js) |
| Vigadó tér | [Promenade](assets/budapest/play/walk/Walk.js) · [Footsteps](assets/budapest/play/shared/footsteps.js) |

## Shared rendering code

The three entry scripts keep their asset lists at the top. Each HTML file loads its scripts in order, without a bundler. Asset paths resolve relative to the HTML page.

1. The [mesh loader](assets/budapest/play/shared/mesh.js) decodes blocks in order while a bounded queue saves chunks to the browser cache. The paired Parliament viewer reads the [interior blocks](../native/parliament/README.md#paired-viewer) and a small body mesh. The standalone walk also needs the exterior.
2. While the mesh arrives, the city prepares its WebGPU pipelines, including reflections and the HDR night pass. Workers prepare [street lighting](assets/budapest/play/city/lighting.js) and [surface textures](assets/budapest/play/shared/materials.js). Both use the same calculations on the main thread if workers are unavailable. Phones prepare one texture layer at a time.
3. [Renderer startup](assets/budapest/play/shared/renderer.js) selects WebGPU or WebGL 2 and releases the temporary upload buffers.
4. [Visibility](assets/budapest/play/shared/visibility.js) groups triangles by room and tracks the outdoor tiles needed for the camera, shadows and reflections. Moving actors update even when the camera stays still.

To change the buildings themselves, edit the [native scene](../native/Budapest/src/) and [export a separate preview](../native/pack/README.md). The [development guide](../docs/development.md) explains the camera track, benchmark and bundled assets.
