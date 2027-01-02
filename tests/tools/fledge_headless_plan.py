"""Compare native headless manifest selection with the original executable."""
import argparse
import json
from pathlib import Path
import re
import subprocess
import tempfile

from fledge_headless_softlock import project


def compare(hosts):
    with tempfile.TemporaryDirectory() as work:
        root = Path(work)
        game = root / "level"
        project(game)
        manifest = game / "game.json"
        doc = json.loads(manifest.read_text())
        (game / "rules.json").rename(game / "rules with spaces.json")
        doc["rules"] = "rules with spaces.json"
        manifest.write_text(json.dumps(doc))
        results = []

        def same(label, args, expected=None, marker=None):
            rows = []
            for host in hosts:
                p = subprocess.run([host, "--quiet", "--workers", "0", *args],
                                   cwd=root, capture_output=True, timeout=60)
                assert p.returncode in (0, 1, 2), (label, p.returncode, p.stderr)
                if expected is not None:
                    assert p.returncode == expected, (label, p.stdout, p.stderr)
                if marker:
                    assert marker in p.stdout, (label, p.stdout, p.stderr)
                rows.append((p.returncode, re.sub(rb"sim=\d+ ms \(\d+x realtime\)", b"sim=TIME", p.stdout), p.stderr))
            assert rows[0] == rows[1], (label, rows)
            results.append(label)

        play = ["--project", "level", "--max-seconds", "1"]
        twin = ["--lua-twin-parity", "--twin-ticks", "2"]
        same("default", play + ["--record", "out.rpl"], 0, b"Checksum:")
        same("replay", ["--project", "absent", "--replay", "out.rpl"], 0, b"Replay OK")
        same("twin", play + twin, marker=b"LUA TWIN PARITY")
        same("twin before replay", play + twin + ["--replay", "absent"], marker=b"LUA TWIN PARITY")
        doc["maps"][0]["file"] = "absent.json"
        manifest.write_text(json.dumps(doc))
        same("missing default", play, 2)
        same("override", play + ["--map", "maps/fixed.json"], 0, b"Checksum:")
        same("override twin", play + twin + ["--map", "maps/fixed.json"], marker=b"LUA TWIN PARITY")
        doc["module"] = "unknown"
        manifest.write_text(json.dumps(doc))
        same("bad module", play, 2)
        doc["module"] = "actor"
        manifest.write_text(json.dumps(doc))
        same("actor before twin", play + twin, 2)
        manifest.write_text("{")
        same("broken manifest", play, 2)
        print(len(results), "manifest and dispatch cases matched")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("hosts", nargs=2, type=Path)
    compare([f.resolve() for f in parser.parse_args().hosts])
