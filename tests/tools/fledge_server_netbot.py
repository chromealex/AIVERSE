"""One private mixed-transport room on the standalone POSIX Fledge hosts."""
import argparse
from contextlib import contextmanager, ExitStack
import json
import os
from pathlib import Path
import re
import signal
import socket
import subprocess
import tempfile
import time


def project(root):
    # Only team one can survive. Keep the match live for a second so both
    # peers have to exchange inputs before the victory deadline.
    game = root / "game"
    game.mkdir()
    files = {
        "game.json": {"id": "arena", "maps": [{"file": "map.json", "title": "Island"}]},
        "rules.json": {"victory": {"mode": "survive", "seconds": 1},
                       "types": {"hall": {"key": True, "structure": {"footprint": [2, 2]},
                                          "health": {"max": 300}}}},
        "map.json": {"size": [12, 12], "terrain": ["." * 12] * 12,
                     "players": [{"team": 1}, {"team": 2}],
                     "entities": [{"type": "hall", "owner": 1, "pos": [3, 3]}]},
    }
    for name, value in files.items():
        (game / name).write_text(json.dumps(value), encoding="utf-8")


def ports():
    with socket.socket(type=socket.SOCK_DGRAM) as udp, socket.socket() as web:
        for sock in (udp, web):
            sock.bind(("127.0.0.1", 0))
        return udp.getsockname()[1], web.getsockname()[1]


@contextmanager
def child(root, name, args):
    with (root / name).open("wb") as stream:
        proc = subprocess.Popen(args, cwd=root, env={**os.environ, "NEMI_LANG": "en"},
                                stdout=stream, stderr=subprocess.STDOUT)
        try:
            yield proc
        finally:
            # Exceptional cleanup only. Never signal a process group or look
            # up an existing listener by name or port.
            if proc.poll() is None:
                proc.kill()
            proc.wait()


def log(root, name):
    return (root / name).read_text(encoding="utf-8", errors="replace")


def wait_for(root, name, pattern, processes):
    deadline = time.monotonic() + 10
    while time.monotonic() < deadline:
        if any(proc.poll() is not None for proc in processes):
            raise RuntimeError(f"early exit waiting for {name}")
        found = re.search(pattern, log(root, name), re.MULTILINE)
        if found:
            return found
        time.sleep(0.025)
    raise RuntimeError(f"timed out waiting for {name}")


def check_match(root, server, netbot):
    udp, web = ports()
    args = [server, "--loopback", "--udp-port", str(udp), "--ws-port", str(web)]
    common = [netbot, "--project", "game", "--server"]
    with child(root, "server", args) as host:
        try:
            wait_for(root, "server", rf": udp {udp}, websocket {web}, ", [host])
            with ExitStack() as stack:
                first = stack.enter_context(child(root, "Udp", [
                    *common, f"udp://127.0.0.1:{udp}", "--name", "Udp", "--create", "Island"]))
                room = wait_for(root, "Udp", r"^\[Udp\] room #([1-9][0-9]*) created, waiting for players$",
                                [host, first]).group(1)
                second = stack.enter_context(child(root, "Web", [
                    *common, f"ws://127.0.0.1:{web}/game", "--name", "Web", "--join", room]))
                deadline = time.monotonic() + 15
                for slot, (name, proc) in enumerate([("Udp", first), ("Web", second)], 1):
                    code = proc.wait(timeout=max(0, deadline - time.monotonic()))
                    lines = log(root, name).splitlines()
                    events = [line for line in lines if line.startswith(
                        (f"[{name}] match started", f"[{name}] match over"))]
                    if (code or events != [f"[{name}] match started on Island, slot {slot}",
                                           f"[{name}] match over, winner team 1"]
                            or any("DESYNC:" in line or "error:" in line for line in lines)):
                        raise RuntimeError(f"{name} failed match, status {code}")
        finally:
            if host.poll() is None:
                host.send_signal(signal.SIGTERM)
                host.wait(timeout=5)
            else:
                raise RuntimeError(f"server exited before SIGTERM, status {host.returncode}")
        if host.returncode != 0 or "shutting down" not in log(root, "server").splitlines():
            raise RuntimeError("server did not shut down cleanly")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("server", type=Path)
    parser.add_argument("netbot", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        root = Path(work)
        project(root)
        try:
            check_match(root, args.server.resolve(), args.netbot.resolve())
        except (RuntimeError, subprocess.TimeoutExpired) as exc:
            for name in ("server", "Udp", "Web"):
                if (root / name).exists():
                    print(f"[{name}]\n" + log(root, name)[-3000:].replace(work, "."))
            raise SystemExit("match timed out" if isinstance(exc, subprocess.TimeoutExpired) else str(exc))
    print("UDP + WebSocket match passed, server shut down cleanly")


if __name__ == "__main__":
    main()
