"""Compare the standalone actor host with the native SessionProbe and server."""
import argparse
import json
from pathlib import Path
import re
import socket
import subprocess
import tempfile
import time

RULES = {"actor": {"mode": "deathmatch", "maxPlayers": 2, "tickRate": 60,
                   "snapshotRate": 20, "interestRadius": 200}}
MAP = {"players": [{"name": "Alice", "team": 1}, {"name": "Bob", "team": 2}],
       "spawns": [[0, 1, 0], [10, 1, 0]],
       "colliders": [{"id": 1, "min": [-100, -2, -100], "max": [100, 0, 100]}]}


def port():
    for _ in range(32):
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as udp, socket.socket() as tcp:
            udp.bind(("127.0.0.1", 0))
            value = udp.getsockname()[1]
            if value < 65535:
                try:
                    tcp.bind(("127.0.0.1", value + 1))
                    return value
                except OSError:
                    continue
    raise RuntimeError("no adjacent UDP and TCP ports")


def baseline(exe, root):
    proc = subprocess.run([exe, "--project", ".", "--loopback", "--port", str(port()), "--ticks", "60"],
                          cwd=root, text=True, capture_output=True, timeout=120)
    assert proc.returncode == 0, (proc.returncode, proc.stderr[-250:])
    last = proc.stdout.splitlines()[-1]
    assert re.fullmatch(r"ticks=60 checksum=[0-9]+ rejected=0", last), last
    print(last, flush=True)
    return last


def exchange(exe, root, probe):
    token = "local-probe"
    (root / "ticket.txt").write_text(token + "\n", encoding="ascii")
    table = root / "tickets.json"
    table.write_text(json.dumps({"version": 1, "tickets": [
        {"token": token, "player": "alice", "audience": "match", "slot": 1,
         "expires": int(time.time()) + 240}]}), encoding="utf-8")
    n = port()
    server = subprocess.Popen([exe, "--project", ".", "--port", str(n), "--loopback",
                               "--admission-file", table.name, "--audience", "match"],
                              cwd=root, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    try:
        until = time.monotonic() + 90
        while time.monotonic() < until:
            if server.poll() is not None:
                raise RuntimeError(server.stdout.read()[-300:])
            try:
                with socket.create_connection(("127.0.0.1", n + 1), timeout=.2):
                    break
            except OSError:
                time.sleep(.05)
        else:
            raise TimeoutError("actor host did not start")
        for protocol, number in (("udp", n), ("ws", n + 1)):
            revoke = protocol == "ws"
            command = [probe, ".", f"{protocol}://127.0.0.1:{number}", "ticket.txt"]
            if revoke:
                command.append("--expect-revoke")
            with subprocess.Popen(command, cwd=root, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                  text=True) as client:
                try:
                    if revoke:
                        time.sleep(2)
                        next_table = root / "new.json"
                        next_table.write_text('{"version":1,"tickets":[]}', encoding="ascii")
                        next_table.replace(table)
                    output, _ = client.communicate(timeout=60)
                finally:
                    if client.poll() is None:
                        client.terminate()
                        client.wait(timeout=5)
                assert client.returncode == 0 and "acknowledged inputs OK" in output, (
                    protocol, client.returncode, output[-240:])
            print(protocol, "reconnect and revocation" if revoke else "admission", "OK", flush=True)
            time.sleep(.3)
    finally:
        if server.poll() is None:
            server.terminate()
        server.wait(timeout=5)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runner", type=Path)
    parser.add_argument("--native", type=Path)
    parser.add_argument("--probe", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as folder:
        root = Path(folder)
        for name, doc in (("rules", RULES), ("map", MAP)):
            (root / (name + ".json")).write_text(json.dumps(doc), encoding="utf-8")
        result = baseline(args.runner.resolve(), root)
        if args.native:
            assert baseline(args.native.resolve(), root) == result
        if args.probe:
            exchange(args.runner.resolve(), root, args.probe.resolve())
