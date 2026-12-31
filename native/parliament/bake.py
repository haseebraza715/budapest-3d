"""Recompute the lighting grids and two reflection probes per room."""

from pathlib import Path
import gzip
import json
import struct
import subprocess

BUILD = Path(__file__).resolve().parent / "build"
EYES = [
    [[0, 4.5, 11], [0, 14, -8]],
    [[0, 3.5, 5.5], [0, 7, -5.5]],
    [[0, 4.9, 6], [0, 6.6, -5.8]],
    [[0, 2.25, 8.7], [0, 2.25, -8.7]],
    [[0, 4.4, 4.1], [0, 8.4, -5.8]],
    [[0, 2.4, 3.7], [0, 2.4, -3.7]],
    [[0, 1.8, 7.9], [0, 1.8, -7.9]],
]
GRID = 40 * 36 * 64 * 12
REFLECTIONS = 384 * 192 * 2 * 4


def bake():
    low, high = [], []
    fields, reflections = bytearray(), bytearray()
    for room, eyes in enumerate(EYES, 1):
        path = BUILD / f"room{room}.bin"
        vertices, remainder = divmod(path.stat().st_size, 20)
        if remainder or vertices % 3 or not vertices:
            raise ValueError(f"Incomplete triangles in {path}")
        command = [BUILD / "bake", str(room), str(vertices)]
        command.extend(str(value) for eye in eyes for value in eye)
        with path.open("rb") as mesh:
            result = subprocess.check_output(command, stdin=mesh)
        if len(result) != GRID + REFLECTIONS + 24:
            raise ValueError(f"Incomplete lighting for room {room}")
        fields.extend(result[:GRID])
        reflections.extend(result[GRID:-24])
        limits = [round(x, 5) for x in struct.unpack("<6f", result[-24:])]
        low.append(limits[:3])
        high.append(limits[3:])
    (BUILD / "field.gz").write_bytes(gzip.compress(fields, 5, mtime=0))
    (BUILD / "reflectionData.gz").write_bytes(gzip.compress(reflections, 5, mtime=0))
    bounds = [low, high, *zip(*EYES)]
    (BUILD / "probeBounds.json").write_text(json.dumps(bounds) + "\n")


if __name__ == "__main__":
    bake()
