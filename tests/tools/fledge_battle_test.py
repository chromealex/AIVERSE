#!/usr/bin/env python3
"""Offline end-to-end checks for the executable made by tools/fledge/build_battle.py."""
import argparse
import hashlib
import json
import re
import socket
from concurrent.futures import ThreadPoolExecutor
import subprocess
import tempfile
from pathlib import Path


def check(program, *args, status):
    run = subprocess.run([program, *args], text=True, capture_output=True, timeout=90)
    assert run.returncode == status, (args, run.returncode, run.stdout, run.stderr)
    return run


def match(program, *options):
    run = check(program, "load", "--matches", "1", "--profile", "lan", "--json", *options, status=0)
    assert not run.stderr
    report = json.loads(run.stdout)
    assert report["matches"] == report["finished"] == report["consensus"] == 1
    assert report["desyncs"] == 0
    assert report["summary"].startswith("matches 1, finished 1, results agreed 1, aborted 0, desyncs 0")
    print(report["summary"])


def main(program):
    usage = check(program, status=2)
    assert usage.stdout == ("usage: nemi_battle keygen | ticket ... | control ... | ping host:port | "
                            "load ... (see docs/battle-net.md)\n")
    assert not usage.stderr
    bad = check(program, "load", "--profile", "unknown", status=2)
    assert bad.stderr == "unknown profile\n" and not bad.stdout
    match(program, "--seconds", "12")
    with tempfile.TemporaryDirectory(dir=program.parent) as tmp:
        project = Path(tmp) / "game"
        project.mkdir()
        (project / "game.json").write_text('{"maps":[{"file":"../outside.json"}]}')
        (project.parent / "outside.json").write_text("{}")
        outside = check(program, "load", "--project", project, status=1)
        assert "file outside project" in outside.stderr and not outside.stdout
        missing = check(program, "ticket", "--key-file", project / "missing", status=2)
        assert "does not hold a 64-digit hex key" in missing.stderr
        # Two drones as in hosted_rts_topdown_battle_agrees_on_the_outcome.
        arena = {
            "size": [24, 10], "terrain": {"rows": ["." * 24] * 10},
            "players": [{"name": "A", "team": 1}, {"name": "B", "team": 2}],
            "entities": [{"type": "drone", "owner": i, "pos": [x, 5.5]}
                         for i, x in enumerate([5.5, 18.5], start=1)],
        }
        drone = {"health": {"max": 40}, "move": {"speed": 3, "radius": 0.4}, "sight": 12,
                 "weapons": [{"range": 4, "damage": 12, "cooldown": 0.5}]}
        rules = {"types": {"drone": drone}, "topDown": {"heroes": ["drone"], "respawn": 0},
                 "victory": "noUnits", "fogOfWar": {"mode": "off"}}
        (project / "game.json").write_text('{"maps":[{"file":"arena.json"}]}')
        (project / "arena.json").write_text(json.dumps(arena))
        (project / "rules.json").write_text(json.dumps(rules))
        match(program, "--seconds", "40", "--project", project)


def loopback(program):
    # Exercise the actual system sockets, keeping all traffic on this machine.
    with ThreadPoolExecutor(max_workers=1) as pool, socket.socket(type=socket.SOCK_DGRAM) as udp:
        udp.bind(("127.0.0.1", 0))
        udp.settimeout(10)
        address = "127.0.0.1:%d" % udp.getsockname()[1]
        run = pool.submit(check, program, "ping", address, status=0)
        data, peer = udp.recvfrom(64)
        assert len(data) == 32 and data[0] == 0xA0 and data[9:] == bytes(23)
        udp.sendto(bytes([0xA5]) + data[1:9] + bytes([37]), peer)
        reply = run.result()
        assert re.fullmatch(re.escape(address) + r": [0-9]+ ms, load 37%\n", reply.stdout)
        assert not reply.stderr
        print("UDP ping passed")

        with tempfile.TemporaryDirectory(dir=program.parent) as tmp, socket.socket() as tcp:
            key = bytes(range(32))
            keyfile = Path(tmp) / "control.key"
            keyfile.write_text(key.hex())
            tcp.bind(("127.0.0.1", 0))
            tcp.listen(1)
            tcp.settimeout(10)
            address = "127.0.0.1:%d" % tcp.getsockname()[1]

            def signed(body):
                mac = hashlib.blake2b(body, key=key, digest_size=32).hexdigest()
                return mac.encode() + b" " + body + b"\n"

            for ok in (True, False):
                run = pool.submit(check, program, "control", "--address", address,
                                  "--key-file", keyfile, "status", status=0 if ok else 1)
                client, _ = tcp.accept()
                with client, client.makefile("rb") as stream:
                    client.settimeout(10)
                    line = stream.readline(4096)
                    body = line[65:-1]
                    assert line == signed(body)
                    request = json.loads(body)
                    assert request["op"] == "status" and len(bytes.fromhex(request["nonce"])) == 12
                    assert int(request["ts"]) > 0
                    response = {"ok": ok, "matches": 2}
                    client.sendall(signed(json.dumps(response).encode()))
                reply = run.result()
                assert json.loads(reply.stdout) == response and not reply.stderr
            print("TCP control passed")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("program", type=Path)
    parser.add_argument("--loopback", action="store_true", help="also check UDP and TCP locally")
    args = parser.parse_args()
    main(args.program.resolve())
    if args.loopback:
        loopback(args.program.resolve())
