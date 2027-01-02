"""Compare deterministic Windows x64 headless runners under Wine."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
from statistics import median
import subprocess
import tempfile
import time
import sys

from fledge_headless_examples import CASES, EXAMPLES

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from tools.fledge import headless_speed as speed


def require(ok, message):
    if not ok:
        raise SystemExit(message)


def executable(path, label):
    with path.open("rb") as stream:
        require(stream.read(2) == b"MZ", f"{label}: expected a PE executable")
        stream.seek(60)
        stream.seek(int.from_bytes(stream.read(4), "little"))
        require(stream.read(6) == b"PE\0\0\x64\x86", f"{label}: expected Windows x64")
    return path.resolve(strict=True)


def settings(program):
    cache = (program.parent / "CMakeCache.txt").read_text()
    # The MinGW toolchain sets the compiler as a normal variable. Read
    # CMake's resolved compiler path when it has no cache entry.
    if not re.search(r"^CMAKE_C_COMPILER:", cache, re.M):
        records = list(program.parent.glob("CMakeFiles/*/CMakeCCompiler.cmake"))
        require(len(records) == 1, "expected one CMake C compiler record")
        found = re.search(r'^set\(CMAKE_C_COMPILER "([^"]+)"\)', records[0].read_text(), re.M)
        require(found, "missing C compiler identity")
        cache += f"\nCMAKE_C_COMPILER:FILEPATH={found[1]}\n"
    return speed.build_settings(cache)


def signature(lines, case):
    results = [line for line in lines if line.startswith("Result:")]
    checks = [line for line in lines if line.startswith("Checksum:")]
    require(len(results) == len(checks) == 1, f"{case}: missing or duplicate match result")
    match = re.fullmatch(r"Result: winner=(.+?)  (\d+) game-s  commands=(\d+)  sim=(\d+) ms \(\d+x realtime\)", results[0])
    checksum = re.fullmatch(r"Checksum: ([a-f0-9]{16})", checks[0])
    require(match and checksum, f"{case}: invalid match summary")
    return (match[1], int(match[2]), int(match[3]), checksum[1]), int(match[4])


def compare(base, programs, wine, project, level, seconds, repeats, *, seed=7, save_at=2, cow=False):
    case = project.name + (" " + level if level else "")
    names = tuple(programs)
    env = dict(os.environ, WINEDEBUG="-all")
    restore_at, ticks = (4, 40) if cow else (1, 20)
    args = ["--project", "game", "--seed", str(seed), "--workers", "1",
            "--max-seconds", str(seconds), "--quiet"]
    if level:
        args += ["--map", level]

    def run(label, *options, source=None, status=0):
        start = time.monotonic_ns()
        result = subprocess.run([wine, programs[label], *args, *options], cwd=base / (source or label),
                                env=env, capture_output=True, timeout=180)
        wall = (time.monotonic_ns() - start) / 1e6
        phase = options[0] if options else "timing"
        require(result.returncode == status and not result.stderr.strip(),
                f"{case} {label} {phase}: exit {result.returncode}, stderr bytes {len(result.stderr)}")
        return result.stdout.decode("utf-8").splitlines(), wall

    def capture(label):
        folder = base / label
        shutil.copytree(project, folder / "game")
        lines, _ = run(label, "--record", "play.rpl", "--checksum-log", "ticks.log",
                       "--save", "match.sav", "--save-at", str(save_at),
                       "--verify-restore-at", str(restore_at), "--verify-restore-ticks", str(ticks),
                       *(["--cow-snapshots"] if cow else []))
        summary, _ = signature(lines, case)
        require(summary[1] == seconds, f"{case} {label}: match did not reach expected duration")
        expected = [f"Restore OK ({name}): {ticks} per-tick checks, from tick {20 * restore_at}"
                    for name in ("snapshot", "serialized", "fresh serialized")]
        require([line for line in lines if line.startswith("Restore ")] == expected,
                f"{case} {label}: restore verification failed")
        save = (folder / "match.sav").read_bytes()
        ai = (folder / "match.sav.ai").read_bytes()
        require(save and ai and (folder / "play.rpl").stat().st_size, f"{case} {label}: empty artifact")
        rows = (folder / "ticks.log").read_text(encoding="ascii").splitlines()
        require(len(rows) == seconds + 2 and rows[0] == "# tickRate 20",
                f"{case} {label}: invalid checkpoint count or rate")
        for i, row in enumerate(rows[1:-1], 1):
            require(re.fullmatch(fr"{i * 20} [a-f0-9]{{16}}", row), f"{case} {label}: bad checkpoint {i}")
        require(rows[-2] == rows[-1] == f"{seconds * 20} {summary[3]}", f"{case} {label}: final checkpoint")
        require(f"Saved match.sav: t={save_at}s, {len(save)} bytes, checksum {rows[save_at].split()[1]}" in lines,
                f"{case} {label}: save checkpoint")
        report = [line for line in lines if line.startswith(("Player:", "Events:"))]
        require(any(line.startswith("Player:") for line in report) and any(line.startswith("Events:") for line in report),
                f"{case} {label}: missing players or events")
        return dict(summary=summary, report=report, checkpoints=rows, save=save, ai=ai)

    reference, candidate = [capture(name) for name in names]
    for key in reference:
        require(reference[key] == candidate[key], f"{case}: differing {key}")
    expected = reference["summary"]
    rows = reference["checkpoints"]
    # Read the other host's original artifacts from its directory. The replay
    # stores project-relative paths and a build ID specific to each executable.
    errors = []
    for label, peer in zip(names, reversed(names)):
        folder = base / peer
        replay, _ = run(label, "--replay", "play.rpl", source=peer)
        want = f"Replay OK: {seconds * 20} ticks, {expected[2]} commands, {len(rows) - 2} checkpoints"
        require(replay and replay[-1] == want, f"{case} {label}: cross-replay failed")
        loaded, _ = run(label, "--load", "match.sav", "--checksum-log", "resume.log", source=peer)
        resumed, _ = signature(loaded, case)
        require(resumed[:2] == expected[:2] and resumed[3] == expected[3], f"{case} {label}: cross-load failed")
        tail = (folder / "resume.log").read_text(encoding="ascii").splitlines()
        require(tail == rows[:1] + rows[save_at + 1:], f"{case} {label}: differing resumed checkpoints")
        (folder / "bad.sav").write_bytes(reference["save"][:7])
        failed, _ = run(label, "--load", "bad.sav", source=peer, status=2)
        require(len(failed) == 1 and failed[0].startswith("Load failed: "), f"{case} {label}: truncated save")
        errors.append(failed)
    require(errors[0] == errors[1], f"{case}: differing load errors")
    print(f"{case} {seconds}s checksum={expected[3]} commands={expected[2]} parity OK", flush=True)

    if not repeats:
        return reference
    elapsed = {name: [] for name in names}

    def measure(side):
        label = names[side]
        lines, wall = run(label)
        elapsed[label].append(wall)
        traced, _ = run(label, "--tick-times", "ticks", "--checksum-log", "timed.log")
        for log in (lines, traced):
            require(signature(log, case)[0] == expected, f"{case} {label}: timed result changed")
        folder = base / label
        checkpoints = (folder / "timed.log").read_text(encoding="ascii")
        require(checkpoints.splitlines() == rows, f"{case} {label}: timed checkpoints changed")
        return speed.parse("\n".join(lines), (folder / "ticks").read_text(encoding="ascii"), checkpoints)

    report = speed.compare(measure, repeats)
    for label in names:
        print(f"{case} {label} {repeats} runs median wall={median(elapsed[label][1:]):.3f} ms {report[label]}")
    require(not report["slower"], f"{case}: slower Fledge metrics {report['slower']}")


def factory_runs(root, programs, wine, args):
    from fledge_headless_libraries import stage as libraries
    from fledge_headless_strategy import project as strategy

    # Stage actual factory sources and declarations, not just a renamed game.
    project = root / args.factory
    if args.factory == "strategy":
        stage = strategy
        digest = "c1a248f32a3637ab7fc668af48cd0f8a5e10f0711af14a37ed27e6ccae34c819"
        tuned = {"rate": 37}
    else:
        stage = libraries
        digest = "09920862aad79cfd324ba1b62f3b190e5e2ca9d8e5e130af9d2b1f4b2011fd66"
        tuned = {"schemaVersion": 1, "abilities": {"castTicks": 3, "cooldownTicks": 2},
                 "aimSolver": {"maxIterations": 12}, "locomotion": {"coyoteTicks": 7}}
    stage(args.templates / "skirmish", project)

    def verify(path):
        result = compare(root / (path.name + "-check"), programs, wine, path, "", 12, 0,
                         seed=3, save_at=5, cow=True)
        require(result["summary"][2] == 18, f"{path.name}: expected 18 commands")
        return result["checkpoints"]

    baseline = verify(project)
    # Use the same deterministic transcript as the existing sample tests.
    payload = ("\n".join(baseline) + "\n").encode("ascii")
    require(hashlib.sha256(payload).hexdigest() == digest, f"{args.factory}: unexpected sample checksums")
    modified = root / (args.factory + "-configured")
    shutil.copytree(project, modified)
    rules = modified / "rules.json"
    document = json.loads(rules.read_bytes())
    document["nativeModules"][0]["config"] = tuned
    rules.write_text(json.dumps(document), encoding="utf-8")
    changed = verify(modified)
    require(changed != baseline, f"{args.factory}: module settings had no effect")
    if args.factory == "strategy":
        require(changed[-1] == "240 928f3394db1eca64", "Strategy rate 37 checksum")
    compare(root / "minute", programs, wine, project, "", 60, args.repeat)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--native", type=Path, required=True)
    parser.add_argument("--fledge", type=Path, required=True)
    parser.add_argument("--templates", type=Path, required=True)
    parser.add_argument("--factory", choices=("strategy", "libraries"))
    parser.add_argument("--repeat", type=int, default=12)
    args = parser.parse_args()
    require(args.repeat == 0 or args.repeat >= 4 and args.repeat % 2 == 0, "use zero or an even repeat count >=4")
    wine = shutil.which(os.environ.get("WINE", "wine"))
    require(wine, "Wine is required")
    programs = {key: executable(getattr(args, key), key) for key in ("native", "fledge")}
    require(not programs["native"].samefile(programs["fledge"]), "expected two distinct executables")
    if args.repeat:
        require(not speed.differences(*map(settings, programs.values())), "incompatible Release builds")
    with tempfile.TemporaryDirectory() as work:
        root = Path(work)
        if args.factory:
            return factory_runs(root, programs, wine, args)
        for project, level, _, _ in CASES:
            if project == "projectiles":
                compare(root / Path(level).stem, programs, wine, EXAMPLES / project, level, 4, 0)
        compare(root / "skirmish", programs, wine, args.templates / "skirmish", "", 60, args.repeat)


if __name__ == "__main__":
    try:
        main()
    except (OSError, UnicodeError, subprocess.SubprocessError) as error:
        raise SystemExit("Wine comparison failed: " + type(error).__name__) from None
