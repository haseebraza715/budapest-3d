"""Check the packed geometry, tile ranges, actor paths and per-triangle tags."""

from collections import Counter
import gzip
import json
import math
from pathlib import Path

BUILD = Path(__file__).resolve().parent / "build"
BLOCK = 32766
LIMIT = 256 * 1024**2


def check_ranges(meta):
    pos = 0
    for base, count, x, y, z, radius, distance, *leaves in meta["tiles"]:
        assert not leaves or base % 6 == count % 6 == 0
        assert pos == base and count % 3 == 0 and radius > 0 and distance > 0
        assert all(map(math.isfinite, (x, y, z, radius, distance)))
        pos += count
    print(pos // 3, "static triangles in", len(meta["tiles"]), "tiles")
    routes = 0
    for name, (base, count) in meta["objects"].items():
        assert pos == base and count % 3 == 0 and count > 0, name
        pos += count
        paths = meta["paths"][name]
        assert all(len(point) == 4 and all(map(math.isfinite, point)) for path in paths for point in path), name
        routes += len(paths)
    assert pos == meta["count"] and pos * 4 <= LIMIT
    print(len(meta["objects"]), "objects,", routes, "routes")


def check_blocks(count):
    vertices = 0
    with gzip.open(BUILD / "compact.gz", "rb") as stream:
        for first in range(0, count, BLOCK):
            indices = min(count - first, BLOCK)
            unique = int.from_bytes(stream.read(2), "little")
            assert 0 < unique <= indices
            size = 2 * indices + 20 * unique
            assert len(stream.read(size)) == size
            vertices += unique
        assert not stream.read(1)
    assert vertices * 20 <= LIMIT
    print(vertices, "packed vertices,", count, "indices")


def check_sizes(meta):
    folk = meta["folk"]
    sizes = {
        "city": meta["count"] * 20,
        "roads": 8192**2,
        "streets": 2048 * 2304 * 2,
        "leaves": 2048 * 1024 * 4,
        "folk": folk["vertices"] * 20 + folk["indices"] * 2,
    }
    for name, expected in sizes.items():
        with gzip.open(BUILD / f"{name}.gz", "rb") as stream:
            size = sum(map(len, iter(lambda: stream.read(1048576), b"")))
            assert size == expected, (name, size, expected)


def check_tags():
    surfaces = Counter()
    leaves = letters = 0
    with gzip.open(BUILD / "city.gz", "rb") as stream:
        # Three 20-byte vertices per triangle. Each vertex ends with its tag.
        while block := stream.read(6000000):
            for a, glow, b, c in zip(block[19::60], block[15::60], block[39::60], block[59::60]):
                if 129 <= glow < 178:
                    assert a == 0 and (b, c) in ((1, 2), (2, 3))
                    leaves += 1
                elif 112 <= glow <= 124:
                    # Shop signs and plates use a corner per vertex.
                    assert a // 4 == b // 4 == c // 4
                    assert (a % 4, b % 4, c % 4) in ((0, 1, 2), (0, 2, 3))
                    letters += 1
                else:
                    assert b == c == a
                    if 128 <= a < 224:
                        a = 0  # A figure that can be swapped for a detailed one.
                    surfaces[a] += 1
    assert set(surfaces) == set(range(13)) and leaves > 200000
    print(letters, "sign triangles,", leaves, "leaf triangles,", len(surfaces), "surface classes")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Validation requires Python assertions. Remove -O or PYTHONOPTIMIZE.")
    metadata = json.loads((BUILD / "city.json").read_text())
    check_ranges(metadata)
    check_sizes(metadata)
    check_blocks(metadata["count"])
    check_tags()
