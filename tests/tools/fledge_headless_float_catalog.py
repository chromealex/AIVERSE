#!/usr/bin/env python3
"""Compare same-architecture native and Fledge float runners on the installed RTS catalog."""
import argparse
import re
import subprocess
import tempfile
from pathlib import Path


OPENINGS = Path(__file__).resolve().parents[1] / "checksums/headless-tick20.txt"
SECONDS, SAVE_AT = 15, 2
RESTORES = ("snapshot", "serialized", "fresh serialized")


def require(ok, message):
    if not ok:
        raise ValueError(message)


def catalog():
    # The opening sums are fixed-point. Only the names belong to this comparison.
    names = [row.split()[0] for row in OPENINGS.read_text().splitlines() if row.strip()]
    require(len(names) == len(set(names)), "duplicate opening name")
    return [name for name in names if name not in ("lua_lab", "triggerlab")]


def recording(raw):
    # Replay.cpp writes numericMode followed by a length-prefixed build ID last.
    at = raw.rfind(b"nemi-")
    require(raw.startswith(b"RTRP\x03\0\0\0") and at >= 13, "invalid replay v3")
    require(raw[at-5] == 1 and int.from_bytes(raw[at-4:at], "little") == len(raw)-at,
            "invalid float replay trailer")
    build = raw[at:].decode("ascii").split("|")
    require(len(build) == 4 and build[-1] == "float" and build[2].endswith(("-x64", "-arm64")),
            "expected a float desktop build with a known architecture")
    return raw[:at-4], build


def same(label, a, b):
    if a != b:
        index = next((i for i, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
        raise ValueError(f"{label} differs at offset {index} (lengths {len(a)}, {len(b)})")


def replay_pair(native, fledge):
    left, a = recording(native)
    right, b = recording(fledge)
    require(a[2] == b[2], f"different replay platforms {a[2]} and {b[2]}")
    require(a[0] == b[0] and a[1] != b[1] and b[1].startswith("fledge_"),
            "expected native then Fledge builds of the same engine version")
    same("replay before build ID", left, right)


def checkpoints(text):
    lines = text.splitlines()
    require(len(lines) >= 3 and re.fullmatch(r"# tickRate [1-9]\d*", lines[0]), "invalid checksum log")
    rate = int(lines[0].split()[2])
    require(all(re.fullmatch(r"\d+ [a-f0-9]{16}", s) for s in lines[1:]), "invalid checksum row")
    rows = [(int(s.split()[0]), s.split()[1]) for s in lines[1:]]
    end = rows[-1][0]
    require(SAVE_AT * rate < end <= SECONDS * rate, "no continuation after save or tick limit exceeded")
    # Both programs emit an unconditional final row, even on a checkpoint tick.
    same("checkpoint ticks", [t for t, _ in rows[:-1]], list(range(20, end+1, 20)))
    if end % 20 == 0:
        require(rows[-1] == rows[-2], "inconsistent final checkpoint")
    return rate, rows


def compare(native, fledge, project, root, *, native_restore_second=0, level=None):
    (root / "game").symlink_to(project, target_is_directory=True)
    programs = {"native": native, "fledge": fledge}
    map_args = ["--map", level] if level else []

    def run(name, *args, status=0):
        proc = subprocess.run([programs[name], "--project", "game", *map_args, "--seed", "7", "--quiet",
                               "--max-seconds", str(SECONDS), *args], cwd=root,
                              capture_output=True, text=True, timeout=300)
        require(proc.returncode == status,
                f"{name} {args[0]} returned {proc.returncode}: {(proc.stderr or proc.stdout)[-360:]}")
        return proc.stderr if status else proc.stdout.splitlines()

    reports = {}
    for name in programs:
        restore_second = native_restore_second if name == "native" else 0
        lines = run(name, "--record", name+".rpl", "--save", name+".sav", "--save-at", str(SAVE_AT),
                    "--checksum-log", name+".log", "--cow-snapshots",
                    "--verify-restore-at", str(restore_second), "--verify-restore-ticks", "3")
        rate, _ = checkpoints((root / (name+".log")).read_text())
        require([s for s in lines if s.startswith("Restore OK")] ==
                [f"Restore OK ({mode}): 3 per-tick checks, from tick {restore_second * rate}" for mode in RESTORES],
                f"{name} did not verify all restores")
        reports[name] = [s.partition("  sim=")[0] for s in lines if s.startswith(
            ("Result:", "Player:", "Events:", "Progression:", "Raid receipt:", "Checksum:"))]
    rate, rows = checkpoints((root / "native.log").read_text())
    other_rate, other_rows = checkpoints((root / "fledge.log").read_text())
    require(rate == other_rate, "different tick rates")
    for left, right in zip(rows, other_rows):
        require(left == right, f"first checkpoint difference: native {left}, Fledge {right}")
    replay_pair((root / "native.rpl").read_bytes(), (root / "fledge.rpl").read_bytes())
    for suffix in (".log", ".sav", ".sav.ai"):
        expected = (root / ("native"+suffix)).read_bytes()
        require(expected, f"empty {suffix}")
        same(suffix, expected, (root / ("fledge"+suffix)).read_bytes())
    end, checksum = rows[-1]
    require(any(s.startswith("Player:") for s in reports["native"]) and
            reports["native"][-1] == "Checksum: "+checksum, "missing player or final checksum")
    same("match report", reports["native"], reports["fledge"])
    for own, other in (("native", "fledge"), ("fledge", "native")):
        playback = run(own, "--replay", own+".rpl")
        require(playback and re.fullmatch(rf"Replay OK: {end} ticks, \d+ commands, {len(rows)-1} checkpoints",
                                          playback[-1]), f"{own} playback failed")
        rejected = run(own, "--replay", other+".rpl", status=2)
        require("float replay from another build (" in rejected, "wrong cross-build rejection")
        resumed = run(own, "--load", other+".sav", "--checksum-log", own+".continued")
        require("Checksum: "+checksum in resumed, f"{own} cross-load final checksum mismatch")
        expected = [f"# tickRate {rate}"] + [f"{t} {h}" for t, h in rows if t > SAVE_AT * rate]
        same(f"{own} continuation", expected, (root / (own+".continued")).read_text().splitlines())
    return f"{end} ticks {checksum}"


def self_test():
    require(len(catalog()) == 30 and "skirmish" in catalog(), "unexpected RTS catalog")

    def fixture(compiler, arch="x64", mode=1):
        build = f"nemi-test|{compiler}|apple-{arch}|float".encode()
        return b"RTRP\x03\0\0\0" + bytes([mode]) + len(build).to_bytes(4, "little") + build

    old = fixture("clang")
    replay_pair(old, fixture("fledge_test"))
    log = "# tickRate 20\n" + "".join(f"{n} {n:016x}\n" for n in (20, 40, 60, 60))
    require(checkpoints(log)[1][-1] == (60, "000000000000003c"), "wrong final row")
    for action in (lambda: replay_pair(old, fixture("fledge_test", "arm64")),
                   lambda: replay_pair(old, fixture("fledge_test", mode=0)),
                   lambda: checkpoints(log.replace("40 ", "41 ")),
                   lambda: checkpoints(log[:-1]+"d\n")):
        try:
            action()
        except ValueError:
            continue
        raise ValueError("invalid fixture passed")
    print("float catalog self-test passed (no engine invoked)")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ("native", "fledge", "templates"):
        parser.add_argument(key, type=Path, nargs="?")
    parser.add_argument("--legacy-road-race", action="store_true",
                        help="Use tick 20 for the old native road_race restore only. Fledge always checks tick 0.")
    parser.add_argument("--self-test", action="store_true")
    args = parser.parse_args()
    if args.self_test:
        return self_test()
    if not all((args.native, args.fledge, args.templates)):
        parser.error("supply native fledge templates or --self-test")
    native, fledge, templates = (p.resolve(strict=True) for p in (args.native, args.fledge, args.templates))
    failures = []
    for name in catalog():
        try:
            with tempfile.TemporaryDirectory(dir=fledge.parent) as tmp:
                legacy = args.legacy_road_race and name == "road_race"
                result = compare(native, fledge, (templates / name).resolve(strict=True), Path(tmp),
                                 native_restore_second=1 if legacy else 0)
                if legacy:
                    result += " (legacy native restore at 1s, Fledge at tick 0)"
            print(name, result, flush=True)
        except (ValueError, OSError, subprocess.TimeoutExpired) as exc:
            print(name, "FAIL", exc, flush=True)
            failures.append(name)
    if failures:
        raise SystemExit("Failed: " + ", ".join(failures))


if __name__ == "__main__":
    main()
