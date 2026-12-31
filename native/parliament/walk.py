"""Compare the room exports with the shipped walk or stage a private preview."""

import argparse
from array import array
import gzip
import hashlib
import io
from itertools import accumulate
import json
from operator import xor
from pathlib import Path
import re
import subprocess
import sys

HERE = Path(__file__).resolve().parent
BUILD = HERE / "build"
HOUSE = HERE.parents[1] / "web/assets/budapest/play/house"
BLOCK = 32766


def manifest(script):
    match = re.search(r"^const assetsURL\s*=\s*", script, re.MULTILINE)
    if not match:
        raise ValueError("Missing Walk.js asset manifest")
    assets, end = json.JSONDecoder().raw_decode(script, match.end())
    return assets, match.end(), end


def interior_parts(compressed, meta):
    """Reuse the room prefix and copy only the blocks needed for first-person feet."""
    room_end = max(tile[0] + tile[1] for tile in meta["tiles"] if tile[6] < 0)
    feet = [span for name, span in meta["objects"].items() if name.startswith("feet")]
    rooms = (room_end + BLOCK - 1) // BLOCK
    start = min(first for first, _ in feet) // BLOCK
    stop = (max(first + count for first, count in feet) + BLOCK - 1) // BLOCK
    if not rooms <= start < stop or stop * BLOCK > meta["count"]:
        raise ValueError("Expected complete body mesh blocks after the rooms")
    body = bytearray()
    with gzip.GzipFile(fileobj=io.BytesIO(compressed)) as stream:
        for i in range(stop):
            header = stream.read(2)
            used = int.from_bytes(header, "little")
            length = BLOCK * 2 + used * 20
            payload = stream.read(length)
            if not 0 < used <= BLOCK or len(payload) != length:
                raise ValueError(f"Bad mesh block at {i * BLOCK}")
            if i + 1 == rooms:
                room_bytes = stream.tell()
            if i >= start:
                body.extend(header)
                body.extend(payload)
    return {
        "indices": rooms * BLOCK,
        "bytes": room_bytes,
        "bodyStart": start * BLOCK,
        "bodyIndices": (stop - start) * BLOCK,
        "bodyBytes": len(body),
    }, body


def unpack(assets, count):
    """Reverse native/pack/compact.cpp one block at a time."""
    if sys.byteorder != "little":
        raise RuntimeError("The packed vertex format requires a little-endian host")
    data = b"".join((HOUSE / part).read_bytes() for part in assets["city"])
    with gzip.GzipFile(fileobj=io.BytesIO(data)) as stream:
        for start in range(0, count, BLOCK):
            size = min(BLOCK, count - start)
            used = int.from_bytes(stream.read(2), "little")
            if not 0 < used <= size:
                raise ValueError(f"Bad vertex count in block at {start}")
            # Index deltas are split into low and high byte planes.
            deltas = bytearray(size * 2)
            for i in range(2):
                deltas[i::2] = stream.read(size)
            # Restore the five interleaved words. The first three are
            # position components encoded by XOR with the previous vertex.
            raw = bytearray(used * 20)
            for i in range(20):
                raw[i::20] = stream.read(used)
            words = array("I", raw)
            for i in range(3):
                words[i::5] = array("I", accumulate(words[i::5], xor))
            raw = words.tobytes()
            vertices = [raw[i:i+20] for i in range(0, len(raw), 20)]
            yield b"".join(vertices[i & 65535] for i in accumulate(array("H", deltas)))
        if stream.read(1):
            raise ValueError("Trailing geometry data")


def compare(script, assets, meta):
    packed = b"".join((HOUSE / part).read_bytes() for part in assets["city"])
    layout, body = interior_parts(packed, meta)
    if assets["interior"] != layout or gzip.decompress((HOUSE / assets["body"]).read_bytes()) != body:
        raise ValueError("The paired viewer does not match the full room and body mesh")
    print("Paired interior and first-person body blocks match the full mesh")
    del packed, body
    blocks = unpack(assets, meta["count"])
    offset, pending = 0, bytearray()
    errors = []
    for room, tile in zip(range(7, 0, -1), meta["tiles"]):
        start, count, *_, tag = tile
        if start != offset or tag != -room:
            raise ValueError("Unexpected order of interior tiles")
        offset += count
        while len(pending) < count * 20:
            pending.extend(next(blocks))
        exported = (BUILD / f"room{room}.bin").read_bytes()
        if exported != pending[:count * 20]:
            errors.append(f"room {room}")
        else:
            print(f"Room {room}: {count // 3:,} triangles match byte for byte")
        del pending[:count * 20]
    for key in ("field", "reflectionData"):
        expected = gzip.decompress((HOUSE / assets[key]).read_bytes())
        if gzip.decompress((BUILD / f"{key}.gz").read_bytes()) != expected:
            errors.append(key)
        else:
            print(f"{key}: {len(expected):,} bytes match")
    # Walk.js allows trailing commas in its coordinate arrays.
    shipped = json.loads(re.sub(r",\s*]", "]", probe_match(script).group(1)))
    if json.loads((BUILD / "probeBounds.json").read_text()) != shipped:
        errors.append("probeBounds")
    if errors:
        raise SystemExit("Differences found in " + ", ".join(errors))


def probe_match(script):
    match = re.search(r"^const probeBounds\s*=\s*(\[.*?^\])", script, re.MULTILINE | re.DOTALL)
    if not match:
        raise ValueError("Missing probe bounds in Walk.js")
    return match


def repack(assets, meta):
    """Replace the interior prefix, preserving the exterior and actor records."""
    rooms = meta["tiles"][:7]
    old_end = rooms[-1][0] + rooms[-1][1]
    offset = 0
    with gzip.open(BUILD / "city.gz", "wb", compresslevel=1) as output:
        for tile in rooms:
            room = -tile[-1]
            data = (BUILD / f"room{room}.bin").read_bytes()
            tile[:2] = [offset, len(data) // 20]
            offset += tile[1]
            output.write(data)
        # One block can span the last room and first exterior triangle.
        for index, block in enumerate(unpack(assets, meta["count"])):
            output.write(block[max(0, old_end - index * BLOCK) * 20:])
    adjustment = offset - old_end
    for tile in meta["tiles"][7:]:
        tile[0] += adjustment
    for obj in meta["objects"].values():
        obj[0] += adjustment
    meta["count"] += adjustment
    subprocess.run([BUILD / "compact", BUILD], check=True)


def preview(dest, script, assets, start, end, meta):
    dest = dest.resolve()
    web = HOUSE.parents[3]
    if dest.exists() or dest == web or web in dest.parents:
        raise SystemExit("Choose a new directory outside web/")
    repack(assets, meta)
    house = dest / "house"
    house.mkdir(parents=True)
    # Serve existing textures, sound, scripts and the map through
    # symlinks. New geometry and lighting live alongside the new Walk.js.
    for source, target, exclude in ((HOUSE.parent, dest, "house"), (HOUSE, house, "Walk.js")):
        for path in source.iterdir():
            if path.name != exclude:
                (target / path.name).symlink_to(path)

    def store(key, data):
        filename = f"{key}-{hashlib.sha256(data).hexdigest()[:16]}.bin"
        with (house / filename).open("xb") as file:
            file.write(data)
        return filename

    data = (BUILD / "compact.gz").read_bytes()
    chunk = 4 * 1024**2
    assets["city"] = [store("house", data[i:i+chunk]) for i in range(0, len(data), chunk)]
    assets["cityStreamSize"] = int.from_bytes(data[-4:], "little")
    assets["interior"], body = interior_parts(data, meta)
    assets["body"] = store("body", gzip.compress(body, mtime=0))
    assets["meta"] = store("meta", gzip.compress(json.dumps(meta).encode(), mtime=0))
    for key in ("field", "reflectionData"):
        assets[key] = store(key, (BUILD / f"{key}.gz").read_bytes())
    script = script[:start] + json.dumps(assets, indent=2) + script[end:]
    low, high = probe_match(script).span(1)
    bounds = (BUILD / "probeBounds.json").read_text().strip()
    (house / "Walk.js").write_text(script[:low] + bounds + script[high:])
    print(f"Serve {dest} and visit /house/Walk.html")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    modes = parser.add_mutually_exclusive_group(required=True)
    modes.add_argument("--check", action="store_true")
    modes.add_argument("--preview", type=Path, metavar="DIR")
    args = parser.parse_args()
    script = (HOUSE / "Walk.js").read_text()
    assets, start, end = manifest(script)
    meta = json.loads(gzip.decompress((HOUSE / assets["meta"]).read_bytes()))
    if [tile[-1] for tile in meta["tiles"] if tile[-1] < 0] != list(range(-7, 0)):
        raise ValueError("Expected seven interior tiles")
    if args.check:
        compare(script, assets, meta)
    else:
        preview(args.preview, script, assets, start, end, meta)


if __name__ == "__main__":
    main()
