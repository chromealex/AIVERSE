#!/usr/bin/env python3
"""Capture actual independent Studio previews via a running aiversemcp.
No editor launch, project writes, mock rendering, or third-party dependencies.
"""
import argparse
import base64
import json
from pathlib import Path
import queue
import struct
import subprocess
import threading
import time


class Mcp:
    def __init__(self, binary, engine, port):
        self.proc = subprocess.Popen(
            [binary, "--engine", engine, "--port", str(port), "--no-editor"],
            stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True, encoding="utf-8",
        )
        self.responses = queue.Queue()
        self.seq = 0

        def read():
            try:
                for line in self.proc.stdout:
                    try:
                        self.responses.put(json.loads(line))
                    except ValueError:
                        continue
            finally:
                self.responses.put(None)

        self.reader = threading.Thread(target=read, daemon=True)
        self.reader.start()

    def request(self, method, params, timeout=40):
        self.seq += 1
        self.proc.stdin.write(json.dumps({
            "jsonrpc": "2.0", "id": self.seq, "method": method, "params": params
        }) + "\n")
        self.proc.stdin.flush()
        deadline = time.monotonic() + timeout
        while True:
            remaining = deadline - time.monotonic()
            if remaining <= 0:
                raise TimeoutError("MCP request timed out: " + method)
            try:
                reply = self.responses.get(timeout=remaining)
            except queue.Empty as exc:
                raise TimeoutError("MCP request timed out: " + method) from exc
            if reply is None:
                raise RuntimeError("MCP executable exited")
            if reply.get("id") != self.seq:
                continue
            if "error" in reply:
                raise RuntimeError(str(reply["error"]))
            return reply["result"]

    def call(self, project, action, **args):
        reply = self.request("tools/call", {
            "name": "studio_preview_session",
            "arguments": {"action": action, "expectedProject": project, **args},
        })
        items = reply.get("content", [])
        texts = [item["text"] for item in items if item.get("type") == "text"]
        if len(texts) != 1:
            raise RuntimeError("Missing or ambiguous MCP preview metadata")
        result = json.loads(texts[0])
        if reply.get("isError") or result.get("error"):
            raise RuntimeError(result.get("error") or texts[0])
        images = [item for item in items if item.get("type") == "image"]
        if len(images) > 1:
            raise RuntimeError("Unexpected multiple preview images")
        return result, images[0] if images else None

    def close(self):
        try:
            self.proc.stdin.close()
            self.proc.wait(timeout=3)
        except (OSError, subprocess.TimeoutExpired):
            self.proc.kill()
            self.proc.wait(timeout=3)
        finally:
            self.proc.stdout.close()


def capture(client, project, session, width, height):
    deadline = time.monotonic() + 40
    ticket = None
    while time.monotonic() < deadline:
        reply, _ = client.call(project, "submit", session=session, width=width, height=height)
        if reply.get("accepted"):
            ticket = reply["ticket"]
            break
        time.sleep(0.1)
    if ticket is None:
        raise TimeoutError("GPU frame was not admitted")
    while time.monotonic() < deadline:
        frame, image = client.call(project, "poll", session=session)
        if frame.get("ready"):
            if frame.get("ticket") != ticket or not image or image.get("mimeType") != "image/png":
                raise RuntimeError("Unexpected preview frame or missing PNG")
            png = base64.b64decode(image["data"], validate=True)
            if (len(png) < 33 or png[:8] != b"\x89PNG\r\n\x1a\n" or png[12:16] != b"IHDR"
                    or struct.unpack(">II", png[16:24]) != (width, height)
                    or (frame.get("width"), frame.get("height")) != (width, height)):
                raise RuntimeError("Invalid preview PNG dimensions")
            return png, frame
        if not frame.get("pending"):
            raise RuntimeError("Preview ticket retired without an image; request a fresh frame")
        time.sleep(0.1)
    raise TimeoutError("Preview frame did not finish")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mcp", required=True, help="Path to built aiversemcp")
    parser.add_argument("--engine", required=True)
    parser.add_argument("--port", type=int, default=47321)
    parser.add_argument("--project", required=True, help="Exact current Studio project path")
    parser.add_argument("--map", help="Optional saved project-relative map")
    parser.add_argument("--output", type=Path, required=True, help="Separate capture directory")
    parser.add_argument("--target", type=float, nargs=3, default=(4, 1, 4))
    parser.add_argument("--distance", type=float, default=12)
    args = parser.parse_args()
    client = Mcp(args.mcp, args.engine, args.port)
    try:
        client.request("initialize", {
            "protocolVersion": "2025-06-18", "capabilities": {},
            "clientInfo": {"name": "independent-preview-example", "version": "1"},
        })
        client.proc.stdin.write(json.dumps({
            "jsonrpc": "2.0", "method": "notifications/initialized", "params": {}
        }) + "\n")
        client.proc.stdin.flush()
        tools = client.request("tools/list", {})["tools"]
        if not any(t["name"] == "studio_preview_session" for t in tools):
            raise RuntimeError("Build aiversemcp with independent preview support")
        sessions = []
        for yaw in (35, 145):
            camera = dict(zip(("x", "y", "z"), args.target))
            camera.update(distance=args.distance, yaw=yaw, pitch=35, ortho=False)
            options = {"camera": camera}
            if args.map:
                options["map"] = args.map
            reply, _ = client.call(args.project, "open", **options)
            sessions.append(reply["session"])
        args.output.mkdir(parents=True, exist_ok=True)
        for index, session in enumerate(sessions, 1):
            png, frame = capture(client, args.project, session, 384, 384)
            filename = args.output / f"preview-{index}.png"
            # Never silently overwrite existing evidence.
            with filename.open("xb") as out:
                out.write(png)
            print(f"{filename} (ticket {frame['ticket']})")
    finally:
        try:
            client.call(args.project, "closeAll")
        except Exception as exc:
            print("Preview cleanup via connection teardown:", exc)
        client.close()


if __name__ == "__main__":
    main()
