#!/usr/bin/env python3
"""Local web server for AIVERSE web builds: COOP/COEP headers (threads need cross-origin isolation),
revalidated caching, wasm MIME type and automatic negotiation of staged --gzip files.

  python3 tools/web/serve.py <dir> [--port 8000] [--no-isolation]

--no-isolation leaves the headers out, like GitHub Pages, to test a staged build's service worker.
"""
import argparse
import functools
import http.server
import os
from pathlib import Path


def accepts_gzip(header):
    wildcard = False
    for part in header.lower().split(","):
        name, _, params = part.strip().partition(";")
        if name.strip() not in ("gzip", "*"):
            continue
        try:
            allowed = not params or (params.strip().startswith("q=") and 0 < float(params.strip()[2:]) <= 1)
        except ValueError:
            allowed = False
        if name.strip() == "gzip":
            return allowed
        wildcard = allowed
    return wildcard


class Handler(http.server.SimpleHTTPRequestHandler):
    isolation = True
    extensions_map = {**http.server.SimpleHTTPRequestHandler.extensions_map, ".wasm": "application/wasm"}

    def send_head(self):
        path = Path(self.translate_path(self.path))
        if not path.is_file() or path.suffix == ".gz":
            return super().send_head()

        # Keep the original URL and MIME so streaming WebAssembly and integrity
        # checks operate on the decoded representation. Never use an older copy.
        sidecar = path.with_name(path.name + ".gz")
        compressed = (accepts_gzip(self.headers.get("Accept-Encoding", ""))
                      and sidecar.is_file() and sidecar.stat().st_mtime_ns >= path.stat().st_mtime_ns)
        stream = (sidecar if compressed else path).open("rb")
        try:
            stat = os.fstat(stream.fileno())
            tag = f'"{stat.st_ino:x}-{stat.st_mtime_ns:x}-{stat.st_size:x}-{int(compressed)}"'
            cached = tag in [v.strip() for v in self.headers.get("If-None-Match", "").split(",")]
            self.send_response(304 if cached else 200)
            self.send_header("Vary", "Accept-Encoding")
            self.send_header("ETag", tag)
            if not cached:
                self.send_header("Content-Type", self.guess_type(str(path)))
                self.send_header("Content-Length", str(stat.st_size))
                if compressed:
                    self.send_header("Content-Encoding", "gzip")
            self.end_headers()
            if not cached:
                return stream
        except Exception:
            stream.close()
            raise
        stream.close()
        return None

    def end_headers(self):
        if self.isolation:
            self.send_header("Cross-Origin-Opener-Policy", "same-origin")
            self.send_header("Cross-Origin-Embedder-Policy", "require-corp")
        self.send_header("Cache-Control", "no-cache")
        super().end_headers()


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("dir")
    p.add_argument("--port", type=int, default=8000)
    p.add_argument("--bind", default="127.0.0.1")
    p.add_argument("--no-isolation", action="store_true")
    a = p.parse_args()
    Handler.isolation = not a.no_isolation
    server = http.server.ThreadingHTTPServer((a.bind, a.port), functools.partial(Handler, directory=a.dir))
    print(f"serving {a.dir} on http://{a.bind}:{a.port}/ (COOP/COEP {'on' if Handler.isolation else 'off'})")
    server.serve_forever()


if __name__ == "__main__":
    main()
