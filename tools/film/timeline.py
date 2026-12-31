"""Inspect The Crossing or regenerate its panel manifest and browser poses."""
import argparse
import json
import math
from pathlib import Path
from typing import NamedTuple

WIRE = Path(__file__).resolve().parents[2] / "web/assets/budapest/wire"
FPS, LENGTH = 30, 735
ROOMS = {"stairs", "lounge", "hall", "chamber", "crown"}
CITY = {"hill", "bridge", "tram"}


class Shot(NamedTuple):
    start: int
    scene: str
    take: str
    first: int
    label: str
    count: int
    speed: int = 1
    build: int = 0


SHOTS = [
    Shot(0, "dome", "build", 31, "Budapest · Parliament", 557893),
    Shot(56, "hill", "hill4", 20, "Gellért Hill", 14855),
    Shot(113, "bridge", "chain", 33, "Chain Bridge", 205300),
    Shot(169, "tram", "tram", 13, "Tram 2", 13098),
    Shot(225, "stairs", "stairs", 25, "Grand Stairway", 386821),
    Shot(281, "lounge", "lounge", 21, "Upper House Lounge", 368190, speed=2),
    Shot(319, "hall", "dome", 9, "Dome Hall", 346814, speed=2),
    Shot(356, "chamber", "chamber", 11, "Upper House Chamber", 305431, speed=2),
    Shot(394, "crown", "crown", 23, "Holy Crown", 30958),
    Shot(450, "arcade", "build", 720, "First façade", 170638, build=1),
    Shot(469, "arcade", "build", 765, "Windows", 229174, build=2),
    Shot(488, "arcade", "build", 810, "Recesses", 223684, build=3),
    Shot(506, "arcade", "build", 855, "Uplighting", 252670, build=4),
    Shot(525, "arcade", "build", 900, "Floodlights", 297604, build=5),
    Shot(544, "arcade", "build", 945, "Stone and copper", 475950, build=6),
    Shot(563, "dome", "build", 990, "Final façade", 557893, build=7),
    Shot(619, "dome", "orbit", 158, "Parliament dome", 557893),
    Shot(675, "danube", "build", 1199, "Parliament on the Danube", 557893),
]


def frames():
    for index, shot in enumerate(SHOTS):
        stop = SHOTS[index + 1].start if index + 1 < len(SHOTS) else LENGTH
        duration = stop - shot.start
        for offset in range(duration):
            # Each early façade stage compresses 45 source frames into one beat.
            if 1 <= shot.build <= 6:
                delta = int(45 * offset / duration + 0.5)
            elif shot.build == 7:
                delta = offset + min(4, offset)
            else:
                delta = offset * shot.speed
            source = shot.first + delta
            unit = "building outlines" if shot.scene == "hill" else "triangles"
            yield {
                "frame": shot.start + offset,
                "scene": shot.scene,
                "pair": f"{shot.take}-{source}",
                "label": shot.label,
                "measure": f"{shot.count:,} {unit}",
                "osm": shot.scene in CITY,
                "build": shot.build,
                "progress": (offset + 1) / duration,
                "crownPan": source / 92 if shot.scene == "crown" else 0,
            }


def browser_pose(path, scene):
    data = json.loads(path.read_text())
    eye, _, _, direction, fov, u, v = data["pose"] if isinstance(data, dict) else data
    clock, hour = (u, v) if scene in ROOMS | CITY else (v, u)
    if scene in ROOMS:
        yaw = math.atan2(direction[0], -direction[2])
        params = [eye[0], eye[2], yaw, math.asin(direction[1]), fov]
    else:
        # Preserve the orbit radius when handing control to the viewer.
        radius = math.hypot(eye[0] - 175, eye[2] + 900.5)
        distance = {"hill": 1300, "bridge": 74, "tram": 36}.get(
            scene, radius - (46 if scene == "arcade" else 14)
        )
        if distance <= 1:
            raise ValueError(f"{path}: camera too close to orbit center")
        target = [x + distance * d for x, d in zip(eye, direction)]
        params = [*eye, *target, fov]
    return [round(x, 7) for x in [clock, hour, *params]]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--frame", type=int, help="show one source pair and camera")
    mode.add_argument("--manifest", action="store_true", help="emit compositor JSON")
    mode.add_argument("--poses", type=Path, help="convert raw pose directory to viewer JSON")
    args = parser.parse_args()
    rows = list(frames())
    if [row["frame"] for row in rows] != list(range(LENGTH)):
        parser.error("cuts must cover the timeline exactly once")
    if len({row["pair"] for row in rows}) != LENGTH:
        parser.error("repeated source pair")
    track = ([browser_pose(args.poses / (r["pair"] + ".json"), r["scene"]) for r in rows]
             if args.poses else json.loads((WIRE / "cameras.json").read_text()))
    if len(track) != LENGTH:
        parser.error(f"expected {LENGTH} poses, got {len(track)}")
    for row, pose in zip(rows, track):
        width = 7 if row["scene"] in ROOMS else 9
        if not (isinstance(pose, list) and len(pose) == width
                and all(type(x) in (float, int) and math.isfinite(x) for x in pose)
                and 6 <= pose[1] < 24 and 0 < pose[-1] < 180):
            parser.error(f"invalid camera at frame {row['frame']}")
    if args.frame is not None:
        if not 0 <= args.frame < LENGTH:
            parser.error(f"frame must be in 0..{LENGTH - 1}")
        print(json.dumps(dict(rows[args.frame], pose=track[args.frame]), ensure_ascii=False))
    elif args.poses or args.manifest:
        print(json.dumps(track if args.poses else rows, separators=(",", ":")))
    else:
        for shot in SHOTS:
            print(f"{shot.start:3d}  {shot.start / FPS:5.2f}s  {shot.scene:8}  {shot.label}")
        print(f"{len(SHOTS)} shots, {LENGTH} poses, {LENGTH / FPS:g} s at {FPS} fps")


if __name__ == "__main__":
    main()
