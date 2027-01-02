"""Run ActorRunner's streamed arena with loose files, an RPAK and an RPAK + RPKC."""

import argparse
import hashlib
import json
from pathlib import Path
import re
import statistics
import struct
import subprocess
import tempfile
import time


TICK_SOURCE = "on('tick',function(t) game.log('tick',t) end)"
CELL = b"cell.json"
BODY = b"{}"
PART = b"world.rpkc"
CHECKSUM = 16446338482562249221  # Native fixed build at tick 20, seed 1.


def fnv64(data):
    h = 14695981039346656037
    for byte in data:
        h = (h ^ byte) * 1099511628211 & 0xFFFFFFFFFFFFFFFF
    return h


def pack(project, split):
    # One stored entry in the public Pack.h format. Build bytes independently
    # from the reader and avoid requiring a second executable for fixture setup.
    digest = fnv64(BODY)
    identity = fnv64(struct.pack("<I", len(CELL)) + CELL + struct.pack("<Q", digest))
    table = struct.pack("<QQQQIHBB", 32 if split else 64, len(BODY), len(BODY),
                        digest, 0, len(CELL), 0, int(split)) + CELL
    chunk_table = 0
    if split:
        chunk = struct.pack("<4sIIIQQ", b"RPKC", 1, 1, 0, identity, 0) + BODY
        (project / PART.decode()).write_bytes(chunk)
        chunk_table = len(table)
        table += struct.pack("<IQ32sH", 1, len(chunk), hashlib.sha256(chunk).digest(), len(PART)) + PART
    inline = b"" if split else BODY
    header = struct.pack("<4sIIIQQQQQQ", b"RPAK", 2 if split else 1, 0, 1, 64 + len(inline),
                         len(table), len(table), fnv64(table), identity, chunk_table)
    (project / "content.rpak").write_bytes(header + inline + table)


def create(project):
    project.mkdir()
    # Keep field order identical to tests/fledge/modules/actor_content_test.fdg.
    docs = {
        "game.json": {"module": "actor", "maps": [{"file": "map.json"}]},
        "rules.json": {"actor": {"mode": "deathmatch", "tickRate": 20, "worldLimit": 900}},
        "map.json": {
            "players": [{"team": 1}, {"team": 2}],
            "spawns": [[1, 1, 1], [10, 1, 1]],
            "colliders": [{"id": 1, "min": [-900, -2, -900], "max": [900, 0, 900]}],
            "world": {
                "async": True, "assets": {CELL.decode(): hashlib.sha256(BODY).hexdigest()},
                "chunks": [{"cell": [0, 0, 0], "file": CELL.decode(), "reservedBytes": 1024}],
            },
        },
    }
    for name, doc in docs.items():
        (project / name).write_text(json.dumps(doc, separators=(",", ":")), encoding="utf-8")
    packed = project.name != "loose"
    (project / CELL.decode()).write_bytes(b"damaged" if packed else BODY)
    if packed:
        pack(project, project.name == "split")


def check(program, project, *args, seed=1):
    result = subprocess.run([program, "--project", project.name, "--seed", str(seed),
                             "--max-seconds", "1", *args], cwd=project.parent,
                            capture_output=True, text=True, timeout=45)
    match = re.fullmatch(r"Result: winner=0 ticks=20 sim=\d+ ms\nChecksum: (\d+)\n?", result.stdout)
    if result.returncode or not match:
        raise AssertionError((project.name, args, result.returncode, result.stdout[-240:], result.stderr[-240:]))
    return int(match[1])


def shared_project(project, field="scripts", name="scripts/tick.lua"):
    # ActorRunner reads composed rules without calling the game script loader.
    # A loose view must not affect the checksum, and a declared user script
    # retains its empty save state when the source has not been embedded.
    (project / name).parent.mkdir(parents=True)
    (project / "game.json").write_text('{"module":"actor","maps":[{"file":"map.json"}]}')
    (project / "map.json").write_text(json.dumps({
        "size": [12, 12], "players": [{"team": 1}, {"team": 2}],
        "entities": [{"type": "pawn", "owner": 1, "pos": [2, 2]},
                     {"type": "pawn", "owner": 2, "pos": [9, 9]}],
        "spawns": [[6, 0.01, 4], [6, 0.01, 8]],
        "colliders": [{"id": 1, "min": [0, -2, 0], "max": [12, 0, 12]}],
    }))
    rules = {"actor": {"tickRate": 20, "mode": "deathmatch", "worldLimit": 128},
             "types": {"character": {"health": {"max": 100}}, "pawn": {"health": {"max": 40}}},
             "victory": {"mode": "survive", "seconds": 600}, field: [name]}
    (project / "rules.json").write_text(json.dumps(rules, separators=(",", ":")))
    (project / name).write_text("error('loose file must not run')")


def map_errors(root, programs):
    # The first map is read before an override, which itself precedes the
    # recording refusal. An unreadable map must not create a recording.
    project = root / "overrides"
    shared_project(project)
    main = project / "map.json"
    override = project / "other.json"
    main.rename(override)
    for reason in ("actor project: cannot read map.json", "FPS runner:", "other.json: JSON error"):
        for program in programs:
            result = subprocess.run([program, "--project", project.name, "--map", override.name,
                                     "--record", "refused.rpl"], cwd=root, capture_output=True, timeout=45)
            assert result.returncode == 2 and not result.stdout and reason.encode() in result.stderr, reason
            assert not (root / "refused.rpl").exists()
        if not main.exists():
            main.write_bytes(override.read_bytes())
        else:
            override.write_text("{")


def shared_inputs(root, programs, floating):
    for field, name, fixed, real in (
        ("viewScripts", "scripts/view/main.lua", 9074496246277048313, 18228577992136597985),
        ("scripts", "scripts/tick.lua", 6320791823382133615, 8251407604373878063),
    ):
        # A runner with an explicit project binding rejects unrelated user
        # chunks. Exercise this case in the generic native comparison only.
        if field == "scripts" and len(programs) == 1:
            continue
        expected = real if floating else fixed
        project = root / field
        shared_project(project, field, name)
        saves = []
        for i, program in enumerate(programs):
            (project / name).write_text(TICK_SOURCE)
            save = f"{field}-{i}.sav"
            actual = check(program, project, "--verify-restore-at", "0", "--verify-restore-ticks", "2",
                           "--save", save, "--save-at", "0", seed=7)
            saves.append((root / save).read_bytes())
            # Neither a fresh start nor restoring an existing save may
            # start executing a loose actor script after its contents change.
            (project / name).write_text("error('loose file must not run')")
            if check(program, project, seed=7) != expected:
                raise AssertionError((field, "changed loose source affected a fresh start"))
            resumed = check(programs[(i + 1) % len(programs)], project, "--load", save, seed=7)
            if actual != expected or resumed != expected or not saves[-1] or saves[-1] != saves[0]:
                raise AssertionError((field, actual, resumed, expected))
        print("shared actor", field, expected, flush=True)


def benchmark(root, programs, repeat):
    project = root / "shared"
    shared_project(project)
    flags = ["--project", project.name, "--seed", "7", "--workers", "1", "--max-seconds", "60"]
    samples = [[], []]
    expected = None
    # Check the warm-up pair too, but exclude it from both medians.
    for pair in range(repeat + 1):
        for index in ((0, 1) if pair % 2 else (1, 0)):
            start = time.perf_counter_ns()
            result = subprocess.run([programs[index], *flags], cwd=root,
                                    capture_output=True, text=True, timeout=90)
            wall = (time.perf_counter_ns() - start) / 1e6
            match = re.fullmatch(r"Result: winner=(-?\d+) ticks=(\d+) sim=(\d+) ms\nChecksum: (\d+)\n?", result.stdout)
            if result.returncode or not match:
                raise AssertionError(("shared actor", pair, index, result.returncode, result.stdout[-240:]))
            winner, ticks, sim, checksum = map(int, match.groups())
            outcome = winner, ticks, checksum
            if ticks != 1200 or winner != 0:
                raise AssertionError(("shared actor", pair, index, outcome))
            if expected is None:
                expected = outcome
            if outcome != expected:
                raise AssertionError(("shared actor", pair, index, outcome, expected))
            if pair:
                samples[index].append((wall, sim))
    for label, rows in zip(("native", "fledge"), samples):
        wall, sim = map(statistics.median, zip(*rows))
        print(f"shared actor {label} winner={winner} ticks={ticks} checksum={checksum} "
              f"{repeat} pairs median wall={wall:.3f} ms sim={sim} ms",
              flush=True)


def compare(root, runner, native, floating):
    programs = [runner] if native is None else [native, runner]
    shared_inputs(root, programs, floating)
    map_errors(root, programs)
    expected = None if floating else CHECKSUM
    for name in ("loose", "stored", "split"):
        project = root / name
        create(project)
        for i, program in enumerate(programs):
            save = f"{name}-{i}.sav"
            actual = check(program, project, "--verify-restore-at", "0", "--verify-restore-ticks", "2",
                           "--save", save, "--save-at", "0")
            if expected is None:
                expected = actual
            if actual != expected or not (root / save).stat().st_size:
                raise AssertionError((name, i, expected, actual))
            # The next binary resumes the first tick. Without --native the
            # same executable must independently recreate and restore its world.
            resumed = check(programs[(i + 1) % len(programs)], project, "--load", save)
            if resumed != expected:
                raise AssertionError((name, i, "resume", expected, resumed))
        print(f"actor {name}, verification and resume, tick 20, checksum {expected}", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runner", type=Path, nargs="?")
    parser.add_argument("--native", type=Path)
    parser.add_argument("--float", action="store_true", help="compare within this numeric build")
    parser.add_argument("--fixture", type=Path, help="write the loose shared actor project to an empty directory")
    parser.add_argument("--repeat", type=int, help="also time N alternating pairs with --native")
    options = parser.parse_args()
    if options.fixture is not None:
        if options.runner or options.native or options.repeat is not None or options.float:
            parser.error("--fixture must be used alone")
        path = options.fixture
        if path.is_symlink() or (path.exists() and (not path.is_dir() or any(path.iterdir()))):
            parser.error("--fixture expects a new or empty directory")
        shared_project(path)
    else:
        if not options.runner:
            parser.error("provide a runner or --fixture")
        if options.repeat is not None and (not options.native or options.repeat < 1):
            parser.error("--repeat requires a positive count and --native")
        runner = options.runner.resolve()
        native = options.native.resolve() if options.native else None
        with tempfile.TemporaryDirectory(prefix="actor-content-") as directory:
            root = Path(directory).resolve()
            compare(root, runner, native, options.float)
            if options.repeat:
                benchmark(root, [native, runner], options.repeat)
