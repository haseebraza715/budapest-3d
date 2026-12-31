#!/usr/bin/env python3
"""Serve the Budapest viewer on loopback with byte ranges for video seeking."""

import argparse
import re
import shutil
import sys
import webbrowser
from http import HTTPStatus
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from mimetypes import guess_type
from pathlib import Path
from urllib.parse import unquote, urlsplit

WEB = Path(__file__).resolve().parent / "web"
TYPES = {
    ".bin": "application/octet-stream",
    ".js": "text/javascript",
    ".m4a": "audio/mp4",
    ".mp4": "video/mp4",
    ".webp": "image/webp",
    ".wgsl": "text/plain",
}


def byte_range(header, size):
    """Return inclusive endpoints. Ignore multi-range or unrecognized units."""
    match = re.fullmatch(r"bytes=([0-9]*)-([0-9]*)", header.strip())
    if not match:
        return None
    start, end = match.groups()
    if not start and not end:
        return None
    if not start:
        start, end = max(0, size - int(end)), size - 1
    else:
        start, end = int(start), min(int(end), size - 1) if end else size - 1
    if start > end:
        raise ValueError("Unsatisfiable range")
    return start, end


class Viewer(BaseHTTPRequestHandler):
    def do_GET(self):
        self.serve(body=True)

    def do_HEAD(self):
        self.serve(body=False)

    def serve(self, body):
        try:
            path = unquote(urlsplit(self.path).path).lstrip("/")
            target = (WEB / (path or "index.html")).resolve()
            relative = target.relative_to(WEB)
            if any(part.startswith(".") for part in relative.parts) or not target.is_file():
                raise FileNotFoundError
            size = target.stat().st_size
        except (ValueError, OSError, RuntimeError):
            self.send_error(HTTPStatus.NOT_FOUND)
            return
        try:
            span = byte_range(self.headers.get("Range", ""), size)
        except ValueError:
            self.send_response(HTTPStatus.REQUESTED_RANGE_NOT_SATISFIABLE)
            self.send_header("Content-Range", f"bytes */{size}")
            self.send_header("Content-Length", "0")
            self.end_headers()
            return

        start, end = span or (0, size - 1)
        self.send_response(HTTPStatus.PARTIAL_CONTENT if span else HTTPStatus.OK)
        if span:
            self.send_header("Content-Range", f"bytes {start}-{end}/{size}")
        mime = TYPES.get(target.suffix.lower()) or guess_type(target.name)[0]
        self.send_header("Content-Type", mime or "application/octet-stream")
        self.send_header("Content-Length", str(end - start + 1))
        self.send_header("Accept-Ranges", "bytes")
        self.send_header("Cache-Control", "no-cache")
        self.end_headers()
        if not body:
            return

        try:
            with target.open("rb") as stream:
                if not span:
                    shutil.copyfileobj(stream, self.wfile)
                    return
                stream.seek(start)
                remaining = end - start + 1
                while remaining:
                    data = stream.read(min(remaining, 64 * 1024))
                    if not data:
                        break
                    self.wfile.write(data)
                    remaining -= len(data)
        except (BrokenPipeError, ConnectionResetError, ConnectionAbortedError):
            pass  # Browsers cancel pending requests when seeking or changing views.

    def log_request(self, code="-", size="-"):
        if isinstance(code, int) and code >= 400:
            super().log_request(code, size)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", type=int, default=8000, help="Local port, or 0 for an available port")
    parser.add_argument("--open", action="store_true", help="Open the film in your default browser")
    args = parser.parse_args()
    if not 0 <= args.port <= 65535:
        parser.error("Choose a port from 0 to 65535.")
    if not (WEB / "index.html").is_file():
        parser.error("Missing web/index.html. Run from a complete checkout.")
    try:
        server = ThreadingHTTPServer(("127.0.0.1", args.port), Viewer)
    except OSError as exc:
        sys.exit(f"Could not start the viewer ({exc}). Try --port 0.")
    with server:
        url = f"http://127.0.0.1:{server.server_port}/"
        print(f"Film      {url}#film\nLive 3D   {url}\nStop with Ctrl+C.", flush=True)
        if args.open:
            webbrowser.open(url + "#film")
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass


if __name__ == "__main__":
    main()
