"""Cross-load one second of each actor template with the native and Fledge runners."""
import argparse
import json
import sys
import re
import statistics
import subprocess
import tempfile
import time
from pathlib import Path


def shared_documents():
    # tests/shared_match_test.cpp content() overlays two actors on the grid.
    repo = Path(__file__).resolve().parents[2]
    sys.path.insert(0, str(repo))
    try:
        from tools.pkg.asset_packs import strip_comments
    finally:
        sys.path.pop(0)
    base = repo / "tests/checksums/games/triggerlab"

    def read(name):
        return json.loads(strip_comments((base / name).read_text(encoding="utf-8")))

    rules = read("rules.json")
    rules["actor"] = dict(tickRate=20, snapshotRate=20, maxPlayers=2, worldLimit=128,
                          roundTicks=7200, mode="deathmatch", weapon=dict(intervalTicks=3, reloadTicks=40))
    grid = read("maps/valley.json")
    grid["spawns"] = [[14, 0.01, 30], [14, 0.01, 36]]
    grid["colliders"] = [{"id": 1, "min": [0, -2, 0], "max": [64, 0, 48]}]
    return {"game.json": {"module": "actor", "maps": [{"file": "map.json"}]},
            "map.json": grid, "rules.json": rules}


def run(root, program, project, seconds, *args):
    process = subprocess.run(
        [program, "--project", project, "--seed", "7", "--max-seconds", str(seconds), *args],
        cwd=root, text=True, capture_output=True, timeout=120, check=True,
    )
    result = re.fullmatch(r"Result: winner=(-?\d+) ticks=(\d+) sim=(\d+) ms\nChecksum: (\d+)\n", process.stdout)
    assert result, (project.name, process.stdout, process.stderr)
    winner, ticks, ms, checksum = result.groups()
    return (winner, ticks, checksum), int(ms)


def write_project(project, docs):
    project.mkdir()
    for name, doc in docs.items():
        (project / name).write_text(json.dumps(doc, ensure_ascii=False), encoding="utf-8")
    return project


def bench_documents(module):
    docs = shared_documents()
    docs["game.json"]["module"] = module
    for name in ("rules.json", "map.json"):
        docs[name].pop("scripts", None)
    # Mode 1 reads the existing troops every tick, without spawning dummy units.
    docs["map.json"].setdefault("initialVars", {}).update(bench_n=0, bench_mode=1)
    return docs


def check_bench_state(saved, registration):
    # The actor checksum includes both documents, so moving a registration
    # changes the checksum. Confirm actual bench execution in the canonical
    # state, where mode is 1 and sum is a nonzero fixed or float value.
    prefix = (b"{" + (3).to_bytes(8, "little") + b"s" + (4).to_bytes(8, "little") + b"modei"
              + (1).to_bytes(8, "little") + b"s" + (3).to_bytes(8, "little") + b"sumx")
    _, marker, rest = saved.partition(prefix)
    assert marker and len(rest) >= 8 and any(rest[:8]), (registration, "missing bench state")


def compare_direct(native, fledge, root):
    programs = (native, fledge)
    docs = bench_documents("actor")
    plain = write_project(root / "plain", docs)
    control, _ = run(root, native, plain, 1)
    for registration in ("rules", "map"):
        doc = docs[registration + ".json"]
        doc["fledgeRules"] = ["bench"]
        project = write_project(root / registration, docs)
        del doc["fledgeRules"]
        saves = [project / name for name in ("native.save", "fledge.save")]
        first = [run(root, exe, project, 1, "--verify-restore-at", "0", "--verify-restore-ticks", "3",
                     "--save", save, "--save-at", "1")[0] for exe, save in zip(programs, saves)]
        assert first[0] == first[1] and first[0][1] == "20", (registration, first)
        assert first[0][2] != control[2], (registration, "registration had no effect")
        saved = saves[0].read_bytes()
        assert saved and saved == saves[1].read_bytes(), registration
        check_bench_state(saved, registration)

        resumed = [run(root, exe, project, 5, "--load", save)[0]
                   for exe, save in zip(programs, reversed(saves))]
        assert resumed[0] == resumed[1] and resumed[0][1] == "100", (registration, resumed)

        # Compare uninterrupted results before timing. Use the same CLI without file I/O for all pairs.
        for exe in programs:
            assert run(root, exe, project, 5)[0] == resumed[0], registration
        samples = ([], [])
        for pair in range(7):
            for i in ((0, 1) if pair % 2 == 0 else (1, 0)):
                actual, ms = run(root, programs[i], project, 5)
                assert actual == resumed[0], (registration, pair, i, actual, resumed[0])
                samples[i].append(ms)
        print(f"direct {registration} ticks=20/100 checksum={first[0][2]}/{resumed[0][2]} "
              f"median sim native={statistics.median(samples[0])} ms fledge={statistics.median(samples[1])} ms")


def compare_game_direct(native, fledge, root):
    from fledge_headless_files import playtest, replay_payload
    sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
    try:
        from tools.importers.unity_vfx.images import read_png
    finally:
        sys.path.pop(0)
    from fledge_project_hooks import checksum

    programs = (native, fledge)
    for registration in ("rules", "map"):
        docs = bench_documents("game")
        docs[registration + ".json"]["fledgeRules"] = ["bench"]
        folder = root / ("game-" + registration)
        folder.mkdir()
        write_project(folder / "game", docs)

        def invoke(index, *flags):
            cmd = [programs[index], "--project", "game", "--workers", "0", "--seed", "7",
                   "--max-seconds", "5", *flags]
            start = time.perf_counter_ns()
            p = subprocess.run(cmd, cwd=folder, text=True, capture_output=True, timeout=120)
            wall = (time.perf_counter_ns() - start) / 1e6
            assert p.returncode == 0 and "script error" not in (p.stdout + p.stderr).lower(), (
                registration, index, flags, p.returncode, p.stderr[-300:])
            return p.stdout, wall

        def read(name):
            raw = (folder / name).read_bytes()
            assert raw, (registration, name)
            return raw

        for i in range(2):
            out, _ = invoke(i, "--save", f"{i}.sav", "--save-at", "2", "--record", f"{i}.rpl",
                            "--checksum-log", f"{i}.log", "--verify-restore-at", "2",
                            "--verify-restore-ticks", "40")
            assert "[script t=0] bench: n=0 spawned=0 mode=1" in out, (registration, i, out)
            for method in ("snapshot", "serialized", "fresh serialized"):
                assert f"Restore OK ({method}): 40 per-tick checks, from tick 40" in out, (registration, i, out)
            rows = read(f"{i}.log").splitlines(keepends=True)
            assert rows[0].strip() == b"# tickRate 20"
            assert [int(r.split()[0]) for r in rows[1:]] == [20, 40, 60, 80, 100, 100]
            assert rows[-1] == rows[-2] and rows[-1].split()[1].decode() == checksum(out)
            assert f"Saved {i}.sav: t=2s, {len(read(f'{i}.sav'))} bytes, checksum {rows[2].split()[1].decode()}" in out
        for suffix in (".log", ".sav", ".sav.ai"):
            assert read("0" + suffix) == read("1" + suffix), (registration, suffix)
        check_bench_state(read("0.sav"), registration)
        assert replay_payload(folder / "0.rpl") == replay_payload(folder / "1.rpl"), registration
        final = rows[-1].split()[1].decode()
        for i in range(2):
            peer = 1 - i
            out, _ = invoke(i, "--load", f"{peer}.sav", "--checksum-log", f"{i}.resume")
            assert f"Loaded {peer}.sav: t=2s" in out and checksum(out) == final
            assert read(f"{i}.resume") == rows[0] + b"".join(rows[3:]), (registration, i, "continuation")
            replay, _ = invoke(i, "--replay", f"{peer}.rpl")
            assert re.search(r"^Replay OK: 100 ticks, \d+ commands, 5 checkpoints$", replay, re.M), replay

        def observed(label, *flags, cwd):
            cmd = [programs[int(label)], "--project", "game", "--workers", "0", "--seed", "7",
                   "--max-seconds", "3", *flags]
            p = subprocess.run(cmd, cwd=cwd, text=True, capture_output=True, timeout=120, check=True)
            return p.stdout.splitlines(), p.stderr

        before, after = [playtest(folder, (folder / "game").resolve(), str(i), observed) for i in range(2)]
        assert before[0] == after[0] and before[2:] == after[2:], (registration, "playtest")
        assert before[1].keys() == after[1].keys(), (registration, "frames")
        for name in before[1]:
            # Fledge can omit the alpha channel for opaque frames. Compare all decoded channels.
            a, b = read_png(before[1][name]), read_png(after[1][name])
            assert (a.w, a.h, a.rgba) == (b.w, b.h, b.rgba), (registration, name)

        # Discard one warm pair. No save, recording, profiling or verification in the timed runs.
        samples = ([], [])
        for pair in range(8):
            for i in (pair % 2, 1 - pair % 2):
                out, wall = invoke(i, "--quiet")
                assert checksum(out) == final, (registration, i, pair)
                sim, = re.findall(r"^Result: .*  sim=(\d+) ms ", out, re.M)
                if pair:
                    samples[i].append((int(sim), wall))
        for label, values in zip(("native", "fledge"), samples):
            sim, wall = map(statistics.median, zip(*values))
            print(f"game {registration} {label} checksum={final} 7 pairs median sim={sim} ms wall={wall:.3f} ms",
                  flush=True)


def compare_timeline(native, fledge, root, documents=None):
    project = write_project(root / "timeline", shared_documents() if documents is None else documents)
    programs = (native, fledge)
    reference = run(root, native, project, 2)[0]
    assert reference[1] == "40", reference
    previous = None
    for save_at, verify_at, ticks in ((1, 1, 7), (0, 0, 0), (2, 1, 3), (3, 0, 2)):
        # After loading tick 20, both zero-time actions run on the next step.
        inputs = ("--load", previous) if save_at == 0 else ()
        saves = [root / f"{save_at}-{i}.fps" for i in range(2)]
        for exe, dest in zip(programs, saves):
            result, _ = run(root, exe, project, 2, *inputs, "--save", dest, "--save-at", str(save_at),
                            "--verify-restore-at", str(verify_at), "--verify-restore-ticks", str(ticks))
            assert result == reference, (save_at, result, reference)
        if save_at > 2:
            assert not any(path.exists() for path in saves)
            continue
        assert saves[0].read_bytes() == saves[1].read_bytes()
        for exe, saved in zip(programs, reversed(saves)):
            loaded, _ = run(root, exe, project, 0, "--load", saved)
            assert int(loaded[1]) == (save_at * 20 if save_at else 21), loaded
            assert run(root, exe, project, 2, "--load", saved)[0] == reference
        previous = saves[0]
    (root / "broken.fps").write_bytes(b"bad")
    for args in (("--load", "missing.fps"), ("--load", "broken.fps"),
                 ("--save", "missing/absent.fps"), ("--record", "refused.rpl")):
        errors = []
        for exe in programs:
            proc = subprocess.run([exe, "--project", project, "--max-seconds", "1", *args],
                                  cwd=root, capture_output=True, timeout=60)
            assert proc.returncode == 2 and not proc.stdout and proc.stderr, (args, proc)
            errors.append(proc.stderr)
        assert errors[0] == errors[1], (args, errors)
    print("actor timeline, cross-load, terminal boundaries and failed files passed")


def compare_arena_host(native, fledge, root):
    """Compare two native hosts across the GameCore world-space/grid boundary."""
    root.mkdir()
    docs = shared_documents()
    actor = docs["rules.json"]["actor"]
    docs["rules.json"] = {"actor": actor}
    level = {key: docs["map.json"][key] for key in ("spawns", "colliders")}
    level["players"] = [{"team": 1}, {"team": 2}]
    docs["map.json"] = level
    # The simulation installs the environment after actor setup, before sealing the save.
    climate = {"grid": {"originX": 0, "originZ": 0, "width": 4, "height": 3,
                        "cellSizeMeters": 2, "seed": 62}, "trackedFields": True,
               "climate": {"baseTemperature": -8, "baseHumidity": 0.67}}
    compare_timeline(native, fledge, root, {**docs, "map.json": {**level, "physis": climate}})
    shared = root / "grid"
    shared.mkdir()
    compare_timeline(native, fledge, shared)

    def case(name, rules=None, changes=None, *, args=(), expected=("0", "20"), error=None):
        data = {**docs, "rules.json": {"actor": actor, **(rules or {})},
                "map.json": {**level, **(changes or {})}}
        project = write_project(root / name, data)
        if error:
            failures = []
            for exe in (native, fledge):
                proc = subprocess.run([exe, "--project", name, "--seed", "7", "--max-seconds", "1", *args],
                                      cwd=root, text=True, capture_output=True, timeout=60)
                assert proc.returncode == 2 and not proc.stdout and error in proc.stderr, (name, proc.stderr)
                failures.append(proc.stderr)
            assert failures[0] == failures[1], (name, failures)
            return
        results = [run(root, exe, project, 1, *args)[0] for exe in (native, fledge)]
        assert results[0] == results[1] and results[0][:2] == expected, (name, results)
        return results[0][2]

    # In a pure arena the actor host wins over other factories. Unused sections
    # are part of the content hash, but must not trigger registration or loading.
    plain = case("plain")
    foreign = {"nativeModules": [{"id": "foreign"}]}
    types = {"types": {"hall": {"health": {"max": 10}}}}
    size = {"size": [64, 48]}
    for name, rules, changes in (
            ("native", foreign, {}), ("scripts", {"scripts": ["unknown.lua"]}, {}),
            ("voxel", {"voxelGame": {}}, {}), ("direct", {"fledgeRules": ["bench"]}, {}),
            ("size_only", {}, size), ("types_only", types, {}), ("empty_colliders", {}, {"colliders": []})):
        assert case(name, rules, changes) != plain, name
    case("short", {"actor": {**actor, "roundTicks": 5}}, expected=("-1", "5"),
         args=("--save", "late.fps", "--save-at", "1"))
    assert not (root / "late.fps").exists()
    case("defaults", {"actor": {}}, expected=("0", "60"))
    case("bad_rate", {"actor": {"tickRate": 0}}, error="actor.tickRate: outside supported range")
    case("empty_players", changes={"players": []}, error="actor: invalid player count")
    case("empty_spawns", changes={"spawns": []}, error="actor.spawns: one spawn per player required")
    case("generate", args=("--generate", "arena"), error="RTS map generation are not supported")
    case("missing", args=("--map", "missing.json"), error="cannot open missing/missing.json")
    case("non_world", types, {**size, "spawns": None}, error="does not run a world-space map")
    case("shared_foreign", {**types, **foreign}, size, error="native module 'foreign': not compiled")
    case("shared_array", {"types": [{"id": "hall"}]}, size, error="rules: no types defined")
    # Explicit map selection must precede the grid decision in both directions.
    case("to_grid", {**types, **foreign}, args=("--map", "../shared_foreign/map.json"),
         error="native module 'foreign': not compiled")
    assert case("to_arena", {**types, **foreign}, size, args=("--map", "../plain/map.json")) == case(
        "no_override", {**types, **foreign})
    print("native actor host, pure arena data, map overrides and shared factory boundaries passed")


def compare(native, fledge, templates, root, shared=False):
    projects = [templates / n for n in ("fps_training", "fps_arena", "fps_tactical", "fps_survival", "racing")]
    if shared:
        projects.append(write_project(root / "shared_triggerlab", shared_documents()))
    for project in projects:
        name = project.name
        saves = [root / (name + ext) for ext in (".native", ".fledge")]
        before = [run(root, exe, project, 1, "--verify-restore-at", "0", "--verify-restore-ticks", "3",
                      "--save", save, "--save-at", "1")[0]
                  for exe, save in zip((native, fledge), saves)]
        assert before[0] == before[1], (name, before)
        assert saves[0].stat().st_size and saves[0].read_bytes() == saves[1].read_bytes(), name
        after = [run(root, exe, project, 2, "--load", save)[0]
                 for exe, save in zip((native, fledge), reversed(saves))]
        assert after[0] == after[1] and int(after[0][1]) == 2 * int(before[0][1]), (name, after)
        print(name, before[0][2], after[0][2])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ("native", "fledge"):
        parser.add_argument(key, type=Path)
    parser.add_argument("templates", type=Path, nargs="?")
    parser.add_argument("--arena-host", action="store_true", help="compare old and new native FPS hosts")
    parser.add_argument("--timeline", action="store_true", help="check the FPS clock without templates")
    parser.add_argument("--direct", action="store_true", help="check direct bench registrations without templates")
    parser.add_argument("--game-direct", action="store_true", help="cross-check shared game saves, AI and replays")
    parser.add_argument("--shared", action="store_true", help="also check a grid with two actors")
    args = parser.parse_args()
    if not args.templates and (not (args.direct or args.timeline or args.game_direct or args.arena_host) or args.shared):
        parser.error("templates are required unless using --arena-host, --direct, --game-direct or --timeline")
    with tempfile.TemporaryDirectory() as tmp:
        if args.templates:
            compare(args.native.resolve(), args.fledge.resolve(), args.templates.resolve(), Path(tmp), args.shared)
        if args.arena_host:
            compare_arena_host(args.native.resolve(), args.fledge.resolve(), Path(tmp) / "arena_host")
        if args.timeline:
            compare_timeline(args.native.resolve(), args.fledge.resolve(), Path(tmp))
        if args.direct:
            compare_direct(args.native.resolve(), args.fledge.resolve(), Path(tmp))
        if args.game_direct:
            compare_game_direct(args.native.resolve(), args.fledge.resolve(), Path(tmp))
