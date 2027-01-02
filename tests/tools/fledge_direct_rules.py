"""Compare migrated Lab or native-host template projects and time paired runs."""
import argparse
import json
from pathlib import Path
import re
import shutil
import statistics
import subprocess
import sys
import tempfile
import time

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.fledge.build_battle import _document
from tools.fledge.migrate_rules import migrate
from tools.fledge.headless_data import inputs

LAB = ROOT / "tests/checksums/games/lua_lab"


def snapshot(folder):
    return {f.relative_to(folder): f.read_bytes() for f in folder.rglob("*") if f.is_file()}


def historical(folder):
    from fledge_legacy_lab import materialize
    copied = materialize(folder / "lab source")
    for name in ("scripts/fire.lua", "bench/scripts/bench.lua"):
        handler = copied / name
        original = handler.read_bytes()
        handler.write_bytes(original + b"\n-- changed\n")
        dest = folder / (handler.stem + " modified")
        try:
            migrate(copied, dest)
        except ValueError:
            pass
        else:
            raise AssertionError("accepted a modified " + name)
        assert not dest.exists()
        handler.write_bytes(original)
    before = snapshot(copied)
    direct = folder / "direct lab"
    migrate(copied, direct)
    assert snapshot(copied) == before
    assert not list(direct.rglob("*.lua")), "nested Lua source survived migration"
    for old, current in ((direct, LAB), (direct / "bench", LAB / "bench")):
        assert _document(old / "rules.json") == _document(current / "rules.json")
        a, b = _document(old / "game.json"), _document(current / "game.json")
        if current == LAB / "bench":
            assert a.pop("name") == "Lua bench" and b.pop("name") == "Fledge bench"
        assert a == b
        def maps(project):
            return {f.name: _document(f) for f in (project / "maps").glob("*.json")}
        assert maps(old) == maps(current)
    view = Path("scripts/view/lab.fdg")
    assert (direct / view).read_bytes() == before[view]
    assert (LAB / view).read_text() == (direct / view).read_text()
    return copied


def prepare(folder):
    # Exercise the actual stock game; use a scratch copy only for destructive guard checks.
    assert not list(LAB.rglob("*.lua")), "nested Lua source survived migration"
    assert (LAB / "scripts/view/lab.fdg").is_file()
    direct = folder / "guard"
    shutil.copytree(LAB, direct)
    for path, name in ((direct, "lab"), (direct / "bench", "bench")):
        doc = _document(path / "rules.json")
        assert doc["fledgeRules"] == [name] and not doc.get("scripts")
    # The catalog checker also guards CLI maps absent from the manifest.
    for path in (direct / "maps/valley.json", direct / "bench/maps/n100_order.json"):
        old = path.read_bytes()
        game = path.parents[1]
        for extra in ({"fledgeRules": ["scripted"]}, {"fledgeRules": ["other"]},
                      {"scripts": ["scripts/fire.lua"]}):
            path.write_text(json.dumps(extra))
            try:
                inputs(game.resolve(), view_only=(game == direct))
            except ValueError:
                pass
            else:
                raise AssertionError("accepted unexpected map script")
            finally:
                path.write_bytes(old)
        inputs(game.resolve(), view_only=(game == direct))


def scripted_view(source, direct):
    original = snapshot(source)
    previous = source / "scripts/view/notices.lua"
    new = Path("scripts/view/notices.fdg")
    for path, contents in ((previous, previous.read_bytes() + b"\n-- custom\n"),
                           (source / new, b"existing view")):
        path.write_bytes(contents)
        try:
            migrate(source, direct)
        except ValueError:
            assert not direct.exists()
        else:
            raise AssertionError("overwrote a custom view")
        finally:
            if path == previous:
                path.write_bytes(original[path.relative_to(source)])
            else:
                path.unlink()
    migrate(source, direct)
    assert _document(direct / "rules.json")["viewScripts"] == [new.as_posix()]
    assert (direct / new).read_text() == (ROOT / "tools/fledge/views/notices.fdg").read_text()
    assert snapshot(source) == original
    stripped = direct.with_name("simulation only")
    migrate(source, stripped, omit_stock_views=True)
    assert not _document(stripped / "rules.json")["viewScripts"]
    assert not (stripped / new).exists()


def compare(folder, runner, native, source, direct, scene, *, long_lab=False):
    title = source.name + "/" + scene
    # Cross the first 30 s war chest and restore just before it fires.
    seconds, save_at = (35, 29) if source.name == "scripted" else (10, 5)
    if long_lab:
        # Fire/attrition, programs, rewind and bounty report after a minute.
        seconds, save_at = 65, 59
    ticks = seconds * 20
    cases = {"fledge": (runner, direct)}
    if native:
        cases["native"] = (native, source)

    def invoke(label, *options):
        exe, root = cases[label]
        args = [exe, "--project", root, "--map", scene, "--seed", "1",
                "--workers", "1", "--max-seconds", str(seconds), *options]
        start = time.perf_counter_ns()
        result = subprocess.run(args, cwd=folder, capture_output=True, text=True, timeout=180)
        ms = (time.perf_counter_ns() - start) / 1e6
        assert result.returncode == 0, (scene, label, options, result.stderr[-320:], result.stdout[-320:])
        return result.stdout, ms

    logs = {}
    for label in cases:
        out, _ = invoke(label, "--checksum-log", label + ".log", "--record", label + ".rpl",
                        "--save", label + ".sav", "--save-at", str(save_at),
                        "--verify-restore-at", str(save_at), "--verify-restore-ticks", "40")
        for method in ("snapshot", "serialized", "fresh serialized"):
            assert f"Restore OK ({method}): 40 per-tick checks, from tick {save_at * 20}" in out, out
        assert (folder / (label + ".sav")).stat().st_size > 0
        assert (folder / (label + ".rpl")).stat().st_size > 0
        rows = (folder / (label + ".log")).read_text().splitlines()
        assert rows[0] == "# tickRate 20"
        assert [int(r.split()[0]) for r in rows[1:]] == list(range(20, ticks + 1, 20)) + [ticks]
        assert rows[-1] == rows[-2] and re.fullmatch(str(ticks) + r" [0-9a-f]{16}", rows[-1])
        if scene == "maps/valley.json" and direct == LAB:
            assert rows[-1] == ("1300 3a0786557a6b55c0" if long_lab else "200 d26e09df573458e6")
        logs[label] = rows
        checksum = "Checksum: " + rows[-1].split()[1]
        assert checksum in out and checksum in invoke(label, "--load", label + ".sav")[0]
        # Data hashes include the project sources. Replay each recording with its own inputs.
        replay, _ = invoke(label, "--replay", label + ".rpl")
        assert re.search(rf"Replay OK: {ticks} ticks, \d+ commands, {seconds} checkpoints", replay), replay
    if native:
        assert logs["native"] == logs["fledge"], (scene, logs)
    print(title, logs["fledge"][-1], "restore, load and replay passed", flush=True)

    if not native:
        return
    times = {key: [] for key in cases}
    for i in range(11):
        for label in (("native", "fledge") if i % 2 == 0 else ("fledge", "native")):
            path = folder / (label + ".times")
            out, ms = invoke(label, "--quiet", "--tick-times", path.name)
            assert checksum in out, (scene, label, i, out)
            samples = [tuple(map(int, row.split())) for row in path.read_text().splitlines()]
            assert [tick for tick, us in samples] == list(range(1, ticks + 1))
            times[label].append((ms, sum(us for tick, us in samples) / 1000))
    for label, rows in times.items():
        wall, steps = map(statistics.median, zip(*rows))
        print(f"{title} {label} 11 pairs median wall {wall:.3f} ms, {ticks} steps {steps:.3f} ms", flush=True)


def all_bench_maps(folder, source, direct, native, runner):
    maps = sorted((source / "maps").glob("*.json"))
    for scene in maps:
        logs = []
        for exe, project in ((native, source), (runner, direct)):
            cmd = [exe, "--project", project, "--map", "maps/" + scene.name, "--quiet",
                   "--seed", "1", "--workers", "1", "--max-seconds", "2"]
            def play(*options):
                p = subprocess.run([*cmd, *options], cwd=folder, capture_output=True, text=True, timeout=180)
                assert p.returncode == 0, (scene.name, p.stderr[-250:])
                return p.stdout
            play("--checksum-log", "all.log", "--record", "all.rpl")
            assert "Replay OK: 40 ticks" in play("--replay", "all.rpl"), scene.name
            logs.append((folder / "all.log").read_text().splitlines())
        assert logs[0] == logs[1] and logs[0][-1].startswith("40 "), scene.name
    print(len(maps), "bench maps matched native logs and replays", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runner", type=Path)
    parser.add_argument("--compare", type=Path, metavar="NATIVE")
    parser.add_argument("--legacy", action="store_true", help="also check historical migration without a comparison runner")
    parser.add_argument("--templates", type=Path, help="installed stock templates directory")
    parser.add_argument("--mixed", action="store_true",
                        help="compare Lab, bench and the four stock templates on the native GameCore host")
    parser.add_argument("--bench-only", action="store_true",
                        help="exercise per-entity data and all bench maps without requiring Lab or stock templates")
    parser.add_argument("--lab-only", action="store_true",
                        help="compare Lab to the original at 10 and 65 seconds, restoring across the minute")
    args = parser.parse_args()
    if args.lab_only and (not args.compare or args.bench_only or args.mixed or args.templates):
        parser.error("--lab-only requires --compare NATIVE and no other suite options")
    if args.bench_only and (not args.compare or args.mixed or args.templates):
        parser.error("--bench-only requires --compare NATIVE and no template options")
    if args.mixed and not (args.templates and args.compare):
        parser.error("--mixed requires --templates TEMPLATES and --compare NATIVE")
    with tempfile.TemporaryDirectory() as work:
        folder = Path(work)
        runner = args.runner.resolve()
        native = args.compare.resolve() if args.compare else None
        prepare(folder)
        source = historical(folder) if native or args.legacy else LAB
        direct = LAB
        if not args.bench_only:
            compare(folder, runner, native, source, direct, "maps/valley.json")
        if args.lab_only:
            compare(folder, runner, native, source, direct, "maps/valley.json", long_lab=True)
            sys.exit(0)
        if not args.mixed and not args.bench_only:
            compare(folder, runner, native, source / "bench", direct / "bench", "maps/n100_order.json")
        compare(folder, runner, native, source / "bench", direct / "bench", "maps/n100_data.json")
        if native:
            all_bench_maps(folder, source / "bench", direct / "bench", native, runner)
        if args.templates:
            for name in ("boss_arena", "perk_arena", "extraction", "scripted"):
                case = folder / (name + " comparison")
                case.mkdir()
                source, direct = case / name, case / (name + " direct")
                shutil.copytree(args.templates / name, source)
                if name == "perk_arena":
                    try:
                        migrate(source, direct)
                    except ValueError:
                        assert not direct.exists()
                    else:
                        raise AssertionError("silently omitted a presentation script")
                if name == "scripted":
                    scripted_view(source, direct)
                else:
                    migrate(source, direct, omit_stock_views=True)
                assert not list(direct.rglob("*.lua"))
                assert _document(direct / "rules.json")["fledgeRules"] == [name]
                compare(case, runner, native, source, direct, _document(source / "game.json")["maps"][0]["file"])
