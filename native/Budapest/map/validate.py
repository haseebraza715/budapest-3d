"""Check all three map packs offline. Run python validate.py [directory] [--release]."""
import argparse
import hashlib
from pathlib import Path
import struct

import numpy as np
import shapely as sh


RELEASE = {
    "Region.bin": "3022d2c4f855b89e16ccbf25abf699ef89d44279bcd9e44abfcf90aab3d60e38",
    "Budapest.bin": "1dc2848351a1ac1ad5c3e44077acb5cd8434bd3918b7b32578c83f609450cf79",
    "StreetPlan.bin": "2d9adc24c8f6074fc8d456ae8c6aef9b845150dac58db8f2c9e79c5eb5a633c3",
}


def check(condition, message):
    if not condition:
        raise ValueError(message)


class Reader:
    def __init__(self, data, signature):
        check(data.startswith(signature), "wrong file signature")
        self.data = data
        self.offset = len(signature)

    def unpack(self, fmt="I"):
        layout = struct.Struct("<" + fmt)
        result = layout.unpack_from(self.data, self.offset)
        self.offset += layout.size
        return result

    def array(self, dtype, count):
        values = np.frombuffer(self.data, dtype, count, self.offset)
        self.offset += values.nbytes
        return values

    def floats(self, rows, cols):
        values = self.array("<f4", rows * cols).reshape(rows, cols)
        check(np.isfinite(values).all(), f"nonfinite values before byte {self.offset}")
        return values

    def finish(self):
        check(self.offset == len(self.data), f"trailing data at byte {self.offset}")


def region(data):
    src = Reader(data, b"DUNAOSM3")
    names = ("green", "water", "water holes", "rail", "local roads", "secondary/tertiary",
             "major roads", "footprints", "districts", "city", "reserved", "centre batches")
    areas = {i: [] for i in (0, 1, 2, 7, 8, 9)}
    refs, batches, counts = set(), [], []
    for layer, name in enumerate(names):
        count, = src.unpack()
        check(0 <= count <= 2_000_000 and (count == 0) == (layer == 10),
              f"unexpected {name} count {count}")
        counts.append(count)
        points = 0
        for i in range(count):
            ref, n = src.unpack("II")
            check(2 <= n <= 180_000, f"{name} record {i} length {n}")
            xy = src.array("<i2", 2 * n).reshape(n, 2)
            points += n
            if layer == 8:
                refs.add(ref)
            if layer in areas:
                check(n >= 4 and np.array_equal(xy[0], xy[-1]), f"{name} ring {i} open or short")
                areas[layer].append(sh.Polygon(xy))
            elif layer == 11:
                batches.append(xy)
        if layer in areas:
            bad = np.flatnonzero(~sh.is_valid(areas[layer]) | (sh.area(areas[layer]) <= 0))
            check(not bad.size, f"{name} invalid rings {bad[:10]}")
        print(f"  {name}: {count:,} records, {points:,} points")
    src.finish()
    check(refs == set(range(1, 24)), f"unexpected district IDs {sorted(refs)}")
    districts = sh.union_all(areas[8])
    city = sh.union_all(areas[9])
    overlap = sh.area(areas[8]).sum() - districts.area
    outside = districts.difference(city).area
    gap = city.difference(districts)
    coverage = city.intersection(districts).area / city.area
    print(f"  {sum(counts[4:7]):,} road paths, {len(refs)} district IDs")
    print(f"  city {city.area:,.1f} m², district coverage {coverage:.6%}")
    print(f"  gap {gap.area:,.1f} m², outside {outside:,.1f} m², overlap {overlap:,.1f} m²")
    if not gap.is_empty:
        print(f"  gap bounds (min x, min z, max x, max z) {gap.bounds} m")
    x, z = np.concatenate(batches).T
    sh.prepare(city)
    print(f"  {sh.contains_xy(city, x, z).sum():,} outlying centres strictly inside city")
    check(coverage >= 0.99 and outside <= 1 and overlap <= 1, "district coverage regression")


def local(data):
    src = Reader(data, b"DUNAOSM2")
    terrain = src.array("<i2", 833 * 833)
    banks = src.floats(1001, 4)
    check((banks[:, 0] < banks[:, 1]).all(), "crossed outer riverbanks")
    count, = src.unpack()
    runs = src.array([("size", "<u2"), ("land", "u1")], count)
    check((runs["size"] > 0).all() and runs["size"].sum() == 8192 ** 2, "invalid raster runs")
    check(((runs["land"] >= 1) & (runs["land"] <= 7)).all(), "unknown raster class")
    print(f"  {terrain.size:,} elevations, {len(banks):,} bank samples, {count:,} raster runs")

    buildings, = src.unpack()
    rings = vertices = triangles = 0
    for i in range(buildings):
        _, kind, h, roof, x, z, nr, nv, nf = src.unpack("IIffffIII")
        check(kind in (1, 2, 3, 8, 9, 10) and np.isfinite([h, roof, x, z]).all()
              and h > 0 and roof >= 0, f"building {i} attributes")
        check(1 <= nr <= 5000 and 3 <= nv <= 5000 and 3 <= nf <= 60000 and nf % 3 == 0,
              f"building {i} counts")
        ends = src.array("<u2", nr)
        check(ends[-1] == nv and (np.diff(ends, prepend=0) >= 3).all(), f"building {i} ring ends")
        loops = np.split(src.floats(nv, 2), ends[:-1])
        check(sh.Polygon(loops[0], loops[1:]).is_valid, f"building {i} footprint")
        check(src.array("<u2", nf).max() < nv, f"building {i} roof index")
        rings += nr
        vertices += nv
        triangles += nf // 3
    trees = src.floats(*src.unpack(), 3)
    roads = src.floats(*src.unpack(), 5)
    src.finish()
    check(buildings and len(trees) and len(roads), "empty 3D layer")
    check((trees[:, 2] > 0).all() and (roads[:, 4] > 0).all(), "invalid tree height or road width")
    print(f"  {buildings:,} footprints, {rings:,} rings, {vertices:,} vertices, {triangles:,} roof triangles")
    print(f"  {len(trees):,} tree records, {len(roads):,} road segments")
    check_segments(roads)
    return len(roads)


def check_segments(lines):
    lengths = np.linalg.norm(lines[:, :2] - lines[:, 2:4], axis=1)
    check((lengths > .09).all(), "degenerate road or tram segment")


def streets(data, expected):
    src = Reader(data, b"DUNAROA1")
    base, extra, crossings, rails = src.unpack("4I")
    check(base == expected, "base road count differs from Budapest.bin")
    check(max(base, extra) <= 400_000 and crossings <= 100_000 and rails <= 200_000,
          "street plan exceeds renderer capacity")
    banks = src.floats(2, 1001)
    check(((banks >= 11) & (banks <= 17.5)).all(), "quay axis out of bounds")
    records = src.floats(base + extra, 7)
    lanes = records[:, -1].view("<u4")
    check(((lanes & 7) >= 1).all() and ((lanes & 7) <= 6).all() and (lanes < 256).all(),
          "invalid lane count or flags")
    check(((records[:, 0] > 1) & (records[:, 0] <= 22)).all(), "invalid road width")
    check(((records[:, 1] >= 0) & (records[:, 1] <= 7.5)).all(), "invalid road paint phase")
    check_segments(src.floats(extra, 5))
    walk = src.floats(crossings, 8)
    check((walk[:, 4] > 1).all() and np.allclose(np.linalg.norm(walk[:, 2:4], axis=1), 1)
          and np.isin(walk[:, 5:], [0, 1]).all(), "invalid crossing")
    check_segments(src.floats(rails, 4))
    src.finish()
    print(f"  {base:,} base roads, {extra:,} extra roads, {crossings:,} crossings, {rails:,} tram segments")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", nargs="?", type=Path, default=Path(__file__).resolve().parents[1])
    parser.add_argument("--release", action="store_true", help="require exact local map SHA-256 hashes")
    args = parser.parse_args()
    def load(filename):
        path = args.directory / filename
        try:
            data = path.read_bytes()
            digest = hashlib.sha256(data).hexdigest()
            print(f"{filename} {len(data):,} bytes, SHA-256 {digest}")
            check(not args.release or digest == RELEASE[filename], "local map checksum mismatch")
            return data
        except (OSError, ValueError, struct.error, sh.errors.ShapelyError) as error:
            raise SystemExit(f"{path}: {error}")
    try:
        region(load("Region.bin"))
        road_count = local(load("Budapest.bin"))
        streets(load("StreetPlan.bin"), road_count)
    except (ValueError, struct.error, sh.errors.ShapelyError) as error:
        raise SystemExit(str(error))
    print("All three map packs passed" + (" including local map checksums" if args.release else ""))
