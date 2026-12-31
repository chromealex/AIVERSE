#!/usr/bin/env python3
"""Compare deterministic C++ and Fledge BW runners on Shroom Wars Twin Valleys."""
import argparse
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from tools.fledge.build_battle import _document

# BwAITests.inc bwai_matches_finish plus a named profile from bwai_config.
CASES = {"easy": ("expert", "easy"), "bishop": ("hard", "bishop"),
         "ashley": ("ashley", "expert"), "custom": ("boss", "normal")}
CUSTOM = {"base": "expert", "minGroupSize": 8}
MAP = "maps/twin_valleys.json"
SAVE_AT = 12


def prepare(source, root, case, *, seats=None):
    seats = CASES[case] if seats is None else seats
    game = root / "game"
    (game / "maps").mkdir(parents=True)
    manifest = _document(source / "game.json")
    assert manifest["rules"] == "rules.json" and manifest["maps"][0]["file"] == MAP
    rules = _document(source / "rules.json")
    rules["ai"] = {"controller": "bw"}
    if case == "custom":
        rules["ai"]["bw"] = {"profiles": {"boss": CUSTOM}}
    level = _document(source / MAP)
    assert len(level["players"]) == 2
    for player, bot in zip(level["players"], seats):
        player["bot"] = bot
    for name, value in (("game.json", manifest), ("rules.json", rules), (MAP, level)):
        (game / name).write_text(json.dumps(value, ensure_ascii=False), encoding="utf-8")
    # Read back the same files that --project game will resolve.
    assert _document(game / "game.json") == manifest
    config = _document(game / "rules.json")["ai"]
    assert config["controller"] == "bw"
    if case == "custom":
        assert config["bw"]["profiles"]["boss"] == CUSTOM
    else:
        assert "bw" not in config
    assert tuple(p["bot"] for p in _document(game / MAP)["players"]) == seats


def replay_body(path):
    # RTRP v3 writes the build ID last. Everything before it, including
    # every serialized command and checkpoint, must agree exactly.
    data = path.read_bytes()
    assert data.startswith(b"RTRP\x03\0\0\0") and data.endswith(b"|deterministic")
    start = data.rindex(b"nemi-")
    assert int.from_bytes(data[start - 4:start], "little") == len(data) - start
    return data[:start - 4]


def compare(root, case, programs, seconds, *, legacy_bishop=False):
    def run(key, *options):
        proc = subprocess.run([programs[key], "--project", "game", "--seed", "3", "--quiet",
                               "--max-seconds", str(seconds), *options], cwd=root,
                              capture_output=True, text=True, timeout=600)
        if proc.returncode:
            raise AssertionError((case, key, options, proc.returncode, proc.stderr[-500:], proc.stdout[-500:]))
        return proc.stdout.splitlines()

    def log(key):
        rows = (root / (key + ".log")).read_text(encoding="ascii").splitlines()
        assert rows[0] == "# tickRate 20" and len(rows) > 2
        return rows[1:]

    reference = None
    for key in programs:
        lines = run(key, "--record", key + ".rpl", "--save", key + ".sav",
                    "--save-at", str(SAVE_AT), "--checksum-log", key + ".log")
        rows = log(key)
        end, checksum = rows[-1].split()
        assert int(end) > SAVE_AT * 20 and "Checksum: " + checksum in lines
        assert [int(s.split()[0]) for s in rows[:-1]] == list(range(20, int(end) + 1, 20))
        players = [s for s in lines if s.startswith("Player:")]
        assert len(players) == 2 and all(re.search(r" commands=[1-9]\d*$", s) for s in players), (case, players)
        winner = next(s.split("  ")[0] for s in lines if s.startswith("Result:"))
        save = (root / (key + ".sav")).read_bytes()
        seats = _document(root / (key + ".sav.ai"))
        # The C++ host looks up numeric seat keys only. Keep comparing
        # those exact archive bytes, with planner continuation checked
        # independently in fledge_headless_bw_finish.py.
        if key == "fledge" and case == "bishop" and "continuation.2" in seats:
            assert bytes.fromhex(seats.pop("continuation.2"))
        assert save and set(seats) == {"1", "2"}
        bots = {slot: bytes.fromhex(raw) for slot, raw in seats.items()}
        assert all(b"\x02\0\0\0bw" in raw for raw in bots.values()), (case, key, "missing bw seat")
        observed = {"checkpoints": rows, "players": players, "result": winner,
                    "replay": replay_body(root / (key + ".rpl")), "save": save, "bots": bots}
        if reference is None:
            reference = observed
        else:
            for field, value in observed.items():
                if field == "checkpoints":
                    for a, b in zip(reference[field], value):
                        assert a == b, (case, field, a, b)
                assert reference[field] == value, (case, field)

    expected = rows[SAVE_AT:]
    if case == "bishop" and legacy_bishop:
        # Legacy archiveBwAI omits the scan arrays. Measure the old reader
        # on its own bytes first. Both cross-loads must match that exact
        # trajectory. Only Fledge can consume the additional continuation.
        run("native", "--load", "native.sav", "--checksum-log", "legacy.log")
        expected = log("legacy")
        assert expected[-1] == "1411 5e036aa71645b496", expected[-1]
        assert rows[-1] == "1481 bef721816859f942", rows[-1]
        restored = run("fledge", "--load", "fledge.sav", "--checksum-log", "complete.log")
        assert "Checksum: " + checksum in restored
        assert log("complete") == rows[SAVE_AT:]
        print("Bishop legacy resume", expected[-1], "complete resume", rows[-1], flush=True)

    for key, other in (("native", "fledge"), ("fledge", "native")):
        playback = run(key, "--replay", other + ".rpl")
        assert playback[-1].startswith(f"Replay OK: {end} ticks,"), (case, key, playback[-1])
        suffix = key + "-continued"
        resumed = run(key, "--load", other + ".sav", "--checksum-log", suffix + ".log")
        assert "Checksum: " + expected[-1].split()[1] in resumed, (case, key, "resumed final checksum")
        assert log(suffix) == expected, (case, key, "resumed checkpoints")
    print(case, winner, end, checksum, "OK", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("native", type=Path, nargs="?")
    parser.add_argument("fledge", type=Path, nargs="?")
    defaults = Path(os.environ.get("NEMI_PACKAGES_HOME", Path.home() / ".nemi/packages")) / "templates"
    parser.add_argument("--templates", type=Path, default=os.environ.get("NEMI_TEMPLATES_DIR", defaults))
    parser.add_argument("--self-test", action="store_true", help="prepare and read back projects only")
    parser.add_argument("--seconds", type=int, default=60)
    parser.add_argument("--case", choices=CASES)
    parser.add_argument("--legacy-bishop", action="store_true",
                        help="also verify the original incomplete Bishop archive against its own reader")
    args = parser.parse_args()
    if args.legacy_bishop and args.seconds < 75:
        parser.error("legacy Bishop comparison requires the full match (at least 75 seconds)")
    if args.self_test:
        if args.native or args.fledge:
            parser.error("--self-test does not take binaries")
    elif not args.native or not args.fledge or args.seconds <= SAVE_AT:
        parser.error(f"pass native and Fledge runners and --seconds greater than {SAVE_AT}")
    else:
        programs = {key: getattr(args, key).resolve(strict=True) for key in ("native", "fledge")}
        if programs["native"].samefile(programs["fledge"]):
            parser.error("two different builds are required")
    for case in [args.case] if args.case else CASES:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            prepare(args.templates / "shroomwars", root, case)
            if args.self_test:
                print(case, "project OK")
            else:
                compare(root, case, programs, args.seconds, legacy_bishop=args.legacy_bishop)


if __name__ == "__main__":
    main()
