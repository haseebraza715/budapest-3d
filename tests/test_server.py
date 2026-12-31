"""Integration tests for the local server. No browser or external services needed."""

import http.client
import threading
import unittest

import run


class TestViewer(run.Viewer):
    def log_message(self, format, *args):
        # The range and private path tests intentionally provoke HTTP errors.
        pass


class ServerTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.server = run.ThreadingHTTPServer(("127.0.0.1", 0), TestViewer)
        cls.thread = threading.Thread(target=cls.server.serve_forever)
        cls.thread.start()

    @classmethod
    def tearDownClass(cls):
        cls.server.shutdown()
        cls.thread.join()
        cls.server.server_close()

    def request(self, path, method="GET", **headers):
        connection = http.client.HTTPConnection(*self.server.server_address, timeout=5)
        try:
            connection.request(method, path, headers=headers)
            response = connection.getresponse()
            return response.status, response.headers, response.read()
        finally:
            connection.close()

    def test_viewer(self):
        status, headers, body = self.request("/")
        self.assertEqual(status, 200)
        self.assertEqual(headers.get_content_type(), "text/html")
        self.assertEqual(body, (run.WEB / "index.html").read_bytes())

    def test_javascript_module(self):
        status, headers, _ = self.request("/assets/budapest/wire/draw.js?test")
        self.assertEqual(status, 200)
        self.assertEqual(headers.get_content_type(), "text/javascript")

    def test_video_seeking(self):
        path = "/assets/budapest/wire/crossing.mp4"
        total = (run.WEB / path[1:]).stat().st_size
        status, headers, body = self.request(path, "HEAD")
        self.assertEqual((status, body), (200, b""))
        self.assertEqual(headers["Accept-Ranges"], "bytes")
        self.assertEqual(headers["Content-Type"], "video/mp4")
        self.assertEqual(int(headers["Content-Length"]), total)
        for value, start, end in [
            ("0-127", 0, 127),
            ("1024-70000", 1024, 70000),
            ("-99", total - 99, total - 1),
            (f"{total - 11}-", total - 11, total - 1),
            (f"{total - 9}-{total + 7}", total - 9, total - 1),
        ]:
            with self.subTest(value=value):
                status, headers, data = self.request(path, Range="bytes=" + value)
                self.assertEqual(status, 206)
                self.assertEqual(headers["Content-Range"], f"bytes {start}-{end}/{total}")
                self.assertEqual(int(headers["Content-Length"]), end - start + 1)
                with (run.WEB / path[1:]).open("rb") as stream:
                    stream.seek(start)
                    self.assertEqual(data, stream.read(end - start + 1))

    def test_outside_range(self):
        status, headers, body = self.request("/", Range="bytes=10-3")
        self.assertEqual((status, body), (416, b""))
        self.assertEqual(headers["Content-Range"], f"bytes */{(run.WEB / 'index.html').stat().st_size}")

    def test_private_paths(self):
        for path in ("/../run.py", "/%2e%2e/README.md", "/.git/config", "/assets/"):
            with self.subTest(path=path):
                self.assertEqual(self.request(path)[0], 404)
