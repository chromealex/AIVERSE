#!/usr/bin/env python3
"""Offline end-to-end checks for the executable made by tools/fledge/build_battle.py."""
import json
import subprocess
import sys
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


if __name__ == "__main__":
    main(Path(sys.argv[1]).resolve())
