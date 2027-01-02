"""Run real city clients against both generations of the server on loopback."""
import argparse
import json
from pathlib import Path
import re
import subprocess
import tempfile


def fixture(d):
    rules = {"types": {"pilot": {"health": {"max": 40}, "move": {"speed": 3, "radius": 0.4}}},
             "directControl": {"heroes": ["pilot"]}, "victory": {"mode": "survive", "seconds": 600}}
    level = {"size": [24, 24], "terrain": ["."*24]*24,
             "city": {"junctions": [{"x": 4, "z": 4}, {"x": 17, "z": 17}]},
             "players": [{"team": 1}], "entities": [{"type": "pilot", "pos": [4, 4], "owner": 1}]}
    for path, obj in (("game.json", {"maps": [{"file": "first.json"}]}),
                      ("rules.json", rules), ("first.json", level)):
        (d / path).write_text(json.dumps(obj))


def session(d, server, client):
    # Synthetic test key. The server selects a free port, including under parallel CTest.
    common = ["--project", ".", "--seats", "2", "--key", "a1"*32]
    with subprocess.Popen([server, "serve", *common, "--port", "0", "--seconds", "4"],
                          cwd=d, text=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE) as process:
        try:
            line = process.stdout.readline()
            match = re.fullmatch(r"city server: port (\d+), 2 seats, content ([a-f0-9]{16})\n", line)
            assert match and int(match[1]) > 0, (line, process.poll())
            peer = subprocess.run([client, "bots", *common, "--connect", "127.0.0.1:"+match[1],
                                   "--players", "2", "--seconds", "2", "--mirror", "1"],
                                  cwd=d, capture_output=True, text=True, timeout=10)
            assert peer.returncode == 0, (peer.returncode, peer.stdout, peer.stderr)
            traffic, view = map(json.loads, peer.stdout.splitlines())
            assert traffic["ready"] == traffic["bots"] == 2, traffic
            assert min(traffic[k] for k in ("snapshotsPerSec", "downBytesPerSec", "upBytesPerSec")) > 0, traffic
            assert view["mirror"] and view["localTick"] == 0 and view["told"] == 2, view
            assert view["shown"] == view["localUnits"] == 2 and view["hero"] != [0, 0], view
            out, err = process.communicate(timeout=10)
            assert process.returncode == 0, (out, err)
            return match[2]
        finally:
            if process.poll() is None:
                process.kill()
                process.wait()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("city", type=Path)
    parser.add_argument("--native", type=Path)
    args = parser.parse_args()
    city = args.city.resolve()
    with tempfile.TemporaryDirectory() as work:
        d = Path(work)
        fixture(d)
        content = session(d, city, city)
        print("city loopback passed", content, flush=True)
        if args.native:
            old = args.native.resolve()
            for s, c in ((old, old), (old, city), (city, old)):
                assert session(d, s, c) == content
            print("native and mixed city sessions passed", flush=True)


if __name__ == "__main__":
    main()
