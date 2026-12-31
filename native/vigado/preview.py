"""Check the packed walk and stage it with the repository's existing player."""
import gzip
import hashlib
import json
import math
import os
import re
from pathlib import Path

HERE = Path(__file__).resolve().parent
BUILD = HERE / "build"
PLAY = HERE.parents[1] / "web/assets/budapest/play"
PREVIEW = BUILD / "preview"


def check(scene):
    offset = 0
    for start, count, x, y, z, radius, distance in scene["tiles"]:
        if start != offset or count <= 0 or count % 3 or min(radius, distance) <= 0:
            raise ValueError(f"Bad tile at {offset}")
        if not all(map(math.isfinite, (x, y, z, radius, distance))):
            raise ValueError(f"Nonfinite tile at {offset}")
        offset += count
    print(f"{offset // 3} static triangles in {len(scene['tiles'])} tiles")
    for key, (start, count) in scene["objects"].items():
        if start != offset or count <= 0 or count % 3:
            raise ValueError(f"Bad object {key}")
        for route in scene["paths"][key]:
            if any(len(p) != 4 or not all(map(math.isfinite, p)) for p in route):
                raise ValueError(f"Bad route for {key}")
        offset += count
    if offset != scene["count"]:
        raise ValueError("Incomplete object table")
    print(f"{len(scene['objects'])} meshes and {len(scene['services'])} tram services")

    # Each block starts with a uint16 vertex count, followed by two byte
    # planes of indices and 20 byte planes of vertex attributes.
    size = 0
    with gzip.open(BUILD / "compact.gz", "rb") as stream:
        for i in range(0, offset, 32766):
            n = min(offset - i, 32766)
            used = int.from_bytes(stream.read(2), "little")
            payload = n * 2 + used * 20
            if not 0 < used <= n or len(stream.read(payload)) != payload:
                raise ValueError(f"Invalid mesh block at index {i}")
            size += 2 + payload
        if stream.read(1):
            raise ValueError("Unexpected trailing data")
    return size


def link(source, target):
    if target.is_symlink() and target.resolve() == source.resolve():
        return
    target.symlink_to(os.path.relpath(source, target.parent), target_is_directory=source.is_dir())


def stage():
    raw = (BUILD / "city.json").read_bytes()
    scene = json.loads(raw)
    size = check(scene)
    walk = PREVIEW / "walk"
    walk.mkdir(parents=True, exist_ok=True)
    # Only the manifest and the scene data change. Keep the shared textures,
    # scripts and the Full city link pointing at the local checkout.
    for source in PLAY.iterdir():
        if source.name != "walk":
            link(source, PREVIEW / source.name)
    for source in (PLAY / "walk").iterdir():
        if source.name != "Walk.js":
            link(source, walk / source.name)

    script = (PLAY / "walk/Walk.js").read_text()
    match = re.search(r"^const assetsURL\s*=\s*", script, re.MULTILINE)
    if not match:
        raise ValueError("Missing assetsURL manifest in Walk.js")
    start = match.end()
    assets, end = json.JSONDecoder().raw_decode(script, start)
    assets.update(cityStreamSize=size, city=["mesh.bin"], meta="scene.bin",
                  roads="roads.bin", leaves="leaves.bin")
    (walk / "scene.bin").write_bytes(gzip.compress(raw, mtime=0))
    link(BUILD / "compact.gz", walk / "mesh.bin")
    link(BUILD / "streets.gz", walk / "roads.bin")
    link(BUILD / "leaves.gz", walk / "leaves.bin")
    for name in assets.values():
        for path in name if isinstance(name, list) else [name]:
            if isinstance(path, str) and not (walk / path).is_file():
                raise FileNotFoundError(path)
    # The player keeps the mesh in Cache Storage across page reloads.
    digest = hashlib.sha256((BUILD / "compact.gz").read_bytes()).hexdigest()[:16]
    assets["city"] = [f"mesh.bin?v={digest}"]
    (walk / "Walk.js").write_text(script[:start] + json.dumps(assets, indent=2) + script[end:])
    print(f"Preview ready in {walk}")


if __name__ == "__main__":
    stage()
