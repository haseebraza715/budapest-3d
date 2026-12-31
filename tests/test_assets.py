"""Offline checks for the runtime, data files, and film camera handoff."""

import ast
import hashlib
import json
import math
import re
import unittest
from html.parser import HTMLParser
from urllib.parse import unquote, urlsplit

from run import WEB
from tools.film.timeline import SHOTS, frames


PLAY = WEB / "assets/budapest/play"
WIRE = WEB / "assets/budapest/wire"


class Links(HTMLParser):
    def __init__(self):
        super().__init__()
        self.local = []

    def handle_starttag(self, tag, attrs):
        for key, value in attrs:
            if key not in {"href", "src", "poster"} or not value:
                continue
            url = urlsplit(value)
            if not url.scheme and not url.netloc and url.path:
                self.local.append(unquote(url.path))


class AssetTests(unittest.TestCase):
    def test_internal_links(self):
        for page in WEB.rglob("*.html"):
            links = Links()
            links.feed(page.read_text(encoding="utf-8"))
            for link in links.local:
                with self.subTest(page=page.name, link=link):
                    target = (page.parent / link).resolve()
                    target.relative_to(WEB)
                    self.assertTrue(target.is_file())

    def test_streams(self):
        # The suffix is the first 16 hex digits of the content's SHA-256.
        files = set((PLAY / "stream").iterdir())
        self.assertTrue(files)
        for file in files:
            digest = hashlib.sha256(file.read_bytes()).hexdigest()
            self.assertTrue(file.stem.endswith(digest[:16]), file.name)

        for file in [PLAY / "city.js", PLAY / "house/Walk.js", PLAY / "walk/Walk.js"]:
            script = file.read_text(encoding="utf-8")
            start = re.search(r"^const assetsURL\s*=\s*", script).end()
            manifest, _ = json.JSONDecoder().raw_decode(script, start)
            for key, value in manifest.items():
                for path in value if isinstance(value, list) else [value]:
                    if isinstance(path, str):
                        with self.subTest(scene=file, key=key, path=path):
                            self.assertTrue((file.parent / path).is_file())

    def test_build_history(self):
        for i in range(7 * 3):
            for kind in ("lit", "lines"):
                data = (WIRE / f"{i}-{kind}.webp").read_bytes()
                self.assertEqual(data[0:4], b"RIFF")
                self.assertEqual(data[8:12], b"WEBP")
                self.assertEqual(len(data), int.from_bytes(data[4:8], "little") + 8)

    def test_film_cuts(self):
        # The edit tools and viewer must switch scenes on the same frame.
        script = (WIRE / "view.js").read_text(encoding="utf-8")
        cuts = re.search(r"const shots\s*=\s*(\[.*?^\])", script, re.MULTILINE | re.DOTALL)
        self.assertIsNotNone(cuts)
        expected = [[s.start, s.scene] + ([s.build] if s.build else []) for s in SHOTS]
        self.assertEqual(ast.literal_eval(cuts[1]), expected)
        rows = list(frames())
        self.assertEqual([row["frame"] for row in rows], list(range(735)))
        self.assertEqual(len({row["pair"] for row in rows}), 735)
        self.assertEqual(rows[240]["pair"], "stairs-40")

    def test_film_track(self):
        track = json.loads((WIRE / "cameras.json").read_text())
        self.assertEqual(len(track), 735)
        for frame, pose in enumerate(track):
            with self.subTest(frame=frame):
                indoors = 225 <= frame < 450
                self.assertEqual(len(pose), 7 if indoors else 9)
                self.assertTrue(all(math.isfinite(v) for v in pose))
                self.assertTrue(0 <= pose[1] < 24)
                self.assertTrue(0 < pose[-1] < 180)

        movie = WIRE / "crossing.mp4"
        with movie.open("rb") as stream:
            header = stream.read(1024)
        self.assertEqual(header[4:8], b"ftyp")
        self.assertIn(b"moov", header, "Keep the movie header at the front for fast playback")
