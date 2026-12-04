#!/usr/bin/env python3
"""Private loopback device API for a TLS-terminating development gateway."""
import argparse
import json
import os
from http.server import BaseHTTPRequestHandler, HTTPServer
from store import Store, BridgeError

MAX_BODY = 24 * 1024 * 1024
ROUTES = {
    "/v1/pair": ("redeem_pairing", ("code", "build", "project"), False),
    "/v1/feedback": ("submit_feedback", ("feedback_id", "epoch", "serial", "tick", "revision",
                                          "task", "original", "marked"), True),
    "/v1/patches": ("list_patches", (), True),
    "/v1/patch": ("get_patch", ("patch_id",), True),
    "/v1/receipt": ("report_patch", ("patch_id", "status", "receipt"), True),
}


class DeviceHandler(BaseHTTPRequestHandler):
    def setup(self):
        super().setup()
        self.connection.settimeout(15)

    def log_message(self, *_):
        # Do not log request paths, tokens, feedback, or payloads.
        pass

    def send_json(self, status, value):
        data = json.dumps(value, ensure_ascii=False, separators=(",", ":")).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(data)))
        self.send_header("Cache-Control", "no-store")
        self.send_header("Connection", "close")
        self.end_headers()
        self.wfile.write(data)

    def do_POST(self):
        self.close_connection = True
        if self.path not in ROUTES:
            self.send_json(404, {"error":"unknown route"})
            return
        try:
            if (self.headers.get("Transfer-Encoding") is not None or
                len(self.headers.get_all("Content-Length", [])) != 1 or
                self.headers.get("Content-Type") != "application/json"):
                raise BridgeError("invalid request")
            size = int(self.headers["Content-Length"])
            if not 0 < size <= MAX_BODY:
                self.send_json(413, {"error":"request too large"})
                return
            raw = self.rfile.read(size)
            if len(raw) != size:
                raise BridgeError("truncated request")
            data = json.loads(raw)
            method, fields, authenticated = ROUTES[self.path]
            if not isinstance(data, dict) or set(data) != set(fields):
                raise BridgeError("invalid request fields")
            args = [data[k] for k in fields]
            if authenticated:
                auth = self.headers.get("Authorization", "")
                if not auth.startswith("Bearer ") or self.server.store.identity(auth[7:])["role"] != "device":
                    raise BridgeError("unauthorized")
                args.insert(0, auth[7:])
            result = getattr(self.server.store, method)(*args)
            self.send_json(200, result)
        except (BridgeError, ValueError, TypeError, UnicodeError, KeyError):
            self.send_json(400, {"error":"request refused"})
        except (OSError, TimeoutError):
            pass
        except Exception:
            self.send_json(500, {"error":"bridge unavailable"})


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--db", required=True)
    parser.add_argument("--port", type=int, default=8766)
    args = parser.parse_args()
    os.umask(0o077)
    # Never bind publicly or terminate TLS here. Gateway MUST enforce TLS,
    # request/rate/time limits and route only the specified endpoints.
    with HTTPServer(("127.0.0.1", args.port), DeviceHandler) as server:
        server.store = Store(args.db)
        server.serve_forever()


if __name__ == "__main__":
    main()
