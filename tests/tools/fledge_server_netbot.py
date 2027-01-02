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


def project(root, tiled=False, scripted=None):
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
    if tiled:
        # Keep the plain terrain path in the transport test. Exercise
        # project-relative tile loading in both peers and replay readers.
        del files["map.json"]["terrain"]
        files["map.json"]["tiles"] = {"tileset": "set.json", "rows": ["G" * 12] * 12}
        files["set.json"] = {"atlas": "a.png", "terrains": [
            {"id": "grass", "char": "G", "cell": ".", "tiles": [0]}]}
    if scripted:
        files["rules.json"]["scripts"] = ["scripts/rules.lua", "scripts/abilities.lua"]
        files["rules.json"]["viewScripts"] = ["scripts/view/notices.lua"]
        for file in ("rules.lua", "abilities.lua", "lib/util.lua", "view/notices.lua"):
            target = game / "scripts" / file
            target.parent.mkdir(exist_ok=True, parents=True)
            target.write_bytes((scripted / "scripts" / file).read_bytes())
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


def check_queue(root, netbot, udp):
    args = [netbot, "--project", "game", "--server", f"udp://127.0.0.1:{udp}",
            "--clients", "2", "--queue", "1v1", "--matches", "2"]
    with child(root, "players", args) as pair:
        code = pair.wait(timeout=30)
    text = log(root, "players")
    if code or "DESYNC:" in text or "error:" in text:
        raise RuntimeError(f"queue clients failed with status {code}")
    slots = []
    for name in ("Bot1", "Bot2"):
        events = re.findall(rf"^\[{name}\] (match .*?)$", text, re.MULTILINE)
        if len(events) != 4 or events[1::2] != ["match over, winner team 1"] * 2:
            raise RuntimeError(f"expected exactly two results for {name}")
        taken = []
        for start in events[::2]:
            match = re.fullmatch(r"match started on Island, slot ([12])", start)
            if not match:
                raise RuntimeError(f"missing start for {name}")
            taken.append(match[1])
        slots.append(taken)
    if any(set(round_slots) != {"1", "2"} for round_slots in zip(*slots)):
        raise RuntimeError("duplicate match slot")


def check_match(root, server, netbot, joiner=None, readers=(), repeat=False):
    udp, web = ports()
    args = [server, "--loopback", "--udp-port", str(udp), "--ws-port", str(web)]
    common = ["--project", "game", "--server"]
    if readers:
        (root / "server.json").write_text(json.dumps({
            "games": {"arena": "game"}, "replays": "records"}), encoding="utf-8")
        args.extend(["--config", "server.json"])
    with child(root, "server", args) as host:
        try:
            wait_for(root, "server", rf": udp {udp}, websocket {web}, ", [host])
            if repeat:
                check_queue(root, netbot, udp)
            with ExitStack() as stack:
                first = stack.enter_context(child(root, "Udp", [
                    netbot, *common, f"udp://127.0.0.1:{udp}", "--name", "Udp", "--create", "Island"]))
                room = wait_for(root, "Udp", r"^\[Udp\] room #([1-9][0-9]*) created, waiting for players$",
                                [host, first]).group(1)
                second = stack.enter_context(child(root, "Web", [
                    joiner or netbot, *common, f"ws://127.0.0.1:{web}/game", "--name", "Web", "--join", room]))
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


def playback(root, readers):
    files = list((root / "records").glob("*.rpl"))
    if len(files) != 1 or "desync" in files[0].name:
        raise RuntimeError("expected one clean server replay")
    reference = None
    for program in readers:
        run = subprocess.run([program, "--project", "game", "--replay", str(files[0].relative_to(root))],
                             cwd=root, capture_output=True, text=True, timeout=30)
        # Both replay drivers compare the final checksum to the server
        # recording before emitting OK. Also require a live checkpoint.
        result = run.stdout.strip()
        if run.returncode or not re.fullmatch(
                r"Replay OK: [1-9][0-9]* ticks, [0-9]+ commands, [1-9][0-9]* checkpoints", result):
            raise RuntimeError(f"server replay rejected (status {run.returncode})")
        if reference is not None and reference != result:
            raise RuntimeError("headless readers disagreed on the server replay")
        reference = result
    print(reference)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("server", type=Path)
    parser.add_argument("netbot", type=Path)
    parser.add_argument("--joiner", type=Path)
    parser.add_argument("--scripted", type=Path, help="directory of the scripted template")
    parser.add_argument("--headless", type=Path, action="append", default=[])
    parser.add_argument("--repeat", action="store_true", help="run two queue rounds before the mixed room")
    args = parser.parse_args()
    if args.repeat and args.headless:
        parser.error("--repeat needs a separate room from the single-recording test")
    with tempfile.TemporaryDirectory() as work:
        root = Path(work)
        project(root, tiled=bool(args.headless), scripted=args.scripted)
        try:
            readers = [program.resolve() for program in args.headless]
            check_match(root, args.server.resolve(), args.netbot.resolve(),
                        args.joiner.resolve() if args.joiner else None, readers, args.repeat)
            if readers:
                playback(root, readers)
        except (RuntimeError, subprocess.TimeoutExpired) as exc:
            for name in ("server", "players", "Udp", "Web"):
                if (root / name).exists():
                    print(f"[{name}]\n" + log(root, name)[-3000:].replace(work, "."))
            raise SystemExit("match timed out" if isinstance(exc, subprocess.TimeoutExpired) else str(exc))
    print("UDP + WebSocket match passed, server shut down cleanly")


if __name__ == "__main__":
    main()
