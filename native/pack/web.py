"""Compare the full city with the viewer or stage a separate preview."""

import argparse
import gzip
import hashlib
import json
from pathlib import Path
import re
import shutil

HERE = Path(__file__).resolve().parent
BUILD = HERE / "build"
WEB = HERE.parents[1] / "web"
PLAY = Path("assets/budapest/play")
CHUNK = 4 * 1024**2


def manifest(script):
    match = re.search(r"^const assetsURL\s*=\s*", script, re.MULTILINE)
    if not match:
        raise ValueError("Missing assetsURL in city.js")
    start = match.end()
    assets, end = json.JSONDecoder().raw_decode(script, start)
    return assets, start, end


def rebuild():
    files = {}

    def add(key, data):
        digest = hashlib.sha256(data).hexdigest()[:16]
        name = f"stream/{key}-{digest}.bin"
        files[name] = data
        return name

    # compact.cpp indexes the full mesh. Light mode uses a different codec.
    data = (BUILD / "compact.gz").read_bytes()
    assets = {
        "cityStreamSize": int.from_bytes(data[-4:], "little"),
        "city": [add("city", data[i:i + CHUNK]) for i in range(0, len(data), CHUNK)],
        "meta": add("meta", gzip.compress((BUILD / "city.json").read_bytes(), compresslevel=6, mtime=0)),
    }
    for key, name in (("leaves", "leaves.gz"), ("roads", "streets.gz"), ("folk", "folk.gz")):
        assets[key] = add(key, (BUILD / name).read_bytes())
    return assets, files


def check(old, new, files):
    changes = [key for key, value in new.items() if old.get(key) != value]
    if changes:
        raise SystemExit("Full city differs from city.js for " + ", ".join(changes))
    for name, data in files.items():
        if (WEB / PLAY / name).read_bytes() != data:
            raise SystemExit(f"Byte mismatch in {name}")
    print(f"{len(files)} full-city files match byte for byte, including {len(new['city'])} mesh chunks.")


def preview(dest, script, new, files):
    dest = dest.resolve()
    if WEB == dest or WEB in dest.parents or dest.exists():
        raise SystemExit("Choose a new directory outside web/.")
    assets, start, end = manifest(script)
    # Both modes share tile offsets and actor metadata. An edited scene cannot
    # safely fall back to the original light mesh, even for one frame.
    assets.update(new, compact=[], compactVertices=0)
    script = script[:start] + json.dumps(assets, indent=2) + script[end:]
    for pattern, replacement in (
        (r"const compactCity\s*=[^;\n]+;?", "const compactCity = false;"),
        (r"toggle\.hidden\s*=\s*false;?", "toggle.hidden = true;"),
    ):
        script, count = re.subn(pattern, replacement, script)
        if count != 1:
            raise SystemExit("Unexpected mesh selector in city.js. Update web.py before staging.")

    shutil.copytree(WEB, dest)
    for name, data in files.items():
        (dest / PLAY / name).write_bytes(data)
    (dest / PLAY / "city.js").write_text(script)
    print(f"Full city staged in {dest}. Open /{PLAY}/city.html on the preview server.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    modes = parser.add_mutually_exclusive_group(required=True)
    modes.add_argument("--check", action="store_true", help="Compare against the shipped full city")
    modes.add_argument("--preview", type=Path, metavar="DIR", help="Stage web/ in a new directory")
    args = parser.parse_args()
    script = (WEB / PLAY / "city.js").read_text()
    new, files = rebuild()
    if args.check:
        check(manifest(script)[0], new, files)
    else:
        preview(args.preview, script, new, files)


if __name__ == "__main__":
    main()
