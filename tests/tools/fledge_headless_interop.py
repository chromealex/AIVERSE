#!/usr/bin/env python3
"""Compare the native and Fledge headless runners on a real skirmish."""
import argparse
import json
import re
import subprocess
import tempfile
from pathlib import Path


def rejected_sidecars(games, root):
    (root / "broken.sav").write_bytes((root / "native.sav").read_bytes())
    for bad, message in (('{"1":"a"}', "Load failed: bot 1 encoding"),
                         ('{"1":"00"}', "Load failed: bot 1 state"),
                         ('{"2":"a","1":"00"}', "Load failed: bot 1 state"),
                         ('{"1":"","2":"zz"}', "Load failed: bot 2 encoding"),
                         ("{", "error: JSON error at 1:2: expected key")):
        (root / "broken.sav.ai").write_text(bad, encoding="ascii")
        for quiet in ([], ["--quiet"]):
            streams = []
            for program in games.values():
                result = subprocess.run([program, "--project", "game", "--seed", "7",
                                         "--load", "broken.sav", "--record", "invalid.rpl",
                                         "--max-seconds", "15", *quiet], cwd=root,
                                        capture_output=True, text=True, timeout=90)
                assert result.returncode == 2 and not (root / "invalid.rpl").exists()
                assert message in (result.stderr if bad == "{" else result.stdout)
                assert ("Loaded broken.sav: t=8s" in result.stdout) == (not quiet)
                streams.append((result.stdout, result.stderr))
            assert streams[0] == streams[1], streams
    print("AI load errors agree for encoding, state and malformed JSON")


def compare(native, fledge, project, root, numeric_mode="deterministic"):
    (root / "game").symlink_to(project, target_is_directory=True)
    options = ["--project", "game", "--seed", "7", "--quiet", "--max-seconds", "15"]

    def run(program, *args):
        return subprocess.run([program, *options, *args], cwd=root, text=True, capture_output=True,
                              check=True, timeout=180).stdout.splitlines()

    def report(lines):
        return [s for s in lines if s.startswith(("Player:", "Events:", "Checksum:"))]

    games = {"native": native, "fledge": fledge}
    outputs = {}
    for name, program in games.items():
        outputs[name] = run(program, "--record", name + ".rpl", "--save", name + ".sav",
                            "--save-at", "8", "--checksum-log", name + ".log")
    reference = report(outputs["native"])
    assert report(outputs["fledge"]) == reference
    assert sum(line.startswith("Player:") for line in reference) == 2
    assert reference[-1].startswith("Checksum:")
    for ext in (".log", ".sav", ".sav.ai"):
        expected = (root / ("native" + ext)).read_bytes()
        assert expected and (root / ("fledge" + ext)).read_bytes() == expected, ext
    rejected_sidecars(games, root)
    # Legacy numeric slots can be out of order and upper case. Unknown
    # players never run, even when their data would fail to decode.
    seats = json.loads((root / "native.sav.ai").read_bytes())
    legacy = {key: value.upper() for key, value in reversed(list(seats.items()))}
    legacy["254"] = "ignored"
    (root / "legacy.sav").write_bytes((root / "native.sav").read_bytes())
    (root / "legacy.sav.ai").write_text(json.dumps(legacy))
    for program in games.values():
        assert run(program, "--load", "legacy.sav")[-1] == reference[-1]
    # In v3 the last field is the build ID. Different compilers have distinct IDs.
    replays = [(root / (name + ".rpl")).read_bytes() for name in games]
    prefixes = []
    for data in replays:
        assert data.startswith(b"RTRP\x03\0\0\0") and data.endswith(b"|" + numeric_mode.encode("ascii"))
        start = data.rindex(b"nemi-")
        assert int.from_bytes(data[start - 4:start], "little") == len(data) - start
        prefixes.append(data[:start - 4])
    assert prefixes[0] == prefixes[1]
    # Exercise native and Fledge rollback including the first bot write after sharing.
    def rollback(program):
        lines = run(program, "--cow-snapshots", "--verify-restore-at", "4",
                    "--verify-restore-ticks", "40", "--dump")
        assert report(lines) == reference
        assert sum(line.startswith("Restore OK") for line in lines) == 3
        return [line for line in lines if line.startswith(("Restore OK", "  "))]
    assert rollback(native) == rollback(fledge)
    for own, other in (("native", "fledge"), ("fledge", "native")):
        program = games[own]
        source = other
        if numeric_mode == "float":
            # Replay::whyNotHere requires identical build IDs in float mode.
            rejected = subprocess.run([program, *options, "--replay", other + ".rpl"],
                                      cwd=root, text=True, capture_output=True, timeout=180)
            assert rejected.returncode == 2, rejected
            assert "float replay from another build (" in rejected.stderr, rejected
            source = own
        playback = run(program, "--replay", source + ".rpl")
        assert re.fullmatch(r"Replay OK: 300 ticks, [1-9][0-9]* commands, 15 checkpoints", playback[-1])
        resumed = run(program, "--load", other + ".sav")
        assert resumed[-1] == reference[-1]
        print(own, playback[-1], resumed[-1])


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    for arg in ("native", "fledge", "project"):
        parser.add_argument(arg, type=Path)
    parser.add_argument("--numeric-mode", choices=("deterministic", "float"), default="deterministic")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(dir=args.fledge.resolve().parent) as tmp:
        compare(args.native.resolve(), args.fledge.resolve(), args.project.resolve(), Path(tmp), args.numeric_mode)
