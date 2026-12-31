#!/usr/bin/env python3
"""Offline CLI test for tools/fledge/build_battle.py --app headless."""
import argparse
import json
import os
import re
import subprocess
import tempfile
from pathlib import Path


def fixture(project):
    project.mkdir(parents=True)
    (project / "game.json").write_text('{"maps":[{"file":"arena.json"}]}')
    (project / "rules.json").write_text('{"include":"base.json"}')
    rules = {
        "victory": {"mode": "score", "seconds": 100000, "keyLoses": False},
        "types": {"hall": {"structure": {"footprint": [2, 2]}, "health": {"max": 500}}},
    }
    arena = {
        "size": [12, 12], "terrain": ["." * 12] * 12,
        "players": [{"team": 1}, {"team": 2}],
        "entities": [{"type": "hall", "owner": i, "pos": [x, x]}
                     for i, x in enumerate([3, 8], start=1)],
    }
    (project / "base.json").write_text(json.dumps(rules))
    (project / "arena.json").write_text(json.dumps(arena))


def profile_files(program, root, project):
    prefix = "step profile"
    env = dict(os.environ, NEMI_LUA_PROFILE=prefix, NEMI_LUA_PROFILE_SPLIT="after last",
               NEMI_LUA_PROFILE_US="100", NEMI_LUA_PROFILE_LINES="1", NEMI_LUA_PROFILE_SLOW="0")

    def rows(suffix):
        return (root / (prefix + suffix)).read_text().splitlines()

    options = [program, "--project", project, "--quiet", "--max-seconds", "1",
               "--seed", "37", "--workers", "0", "--tick-times", "profile.times"]
    expected_ticks = []
    expected_totals = []
    for run in range(2):
        result = subprocess.run(options, cwd=root, env=env, text=True, capture_output=True, timeout=90)
        assert result.returncode == 0, (result.stdout, result.stderr)
        times = (root / "profile.times").read_text().splitlines()
        split = rows(".split")
        assert len(times) == 20 and len(split) == 20 * (run + 1)
        total = 0
        for i, line in enumerate(split[-20:], 1):
            tick, elapsed, sampled, matching, heap = map(int, line.split())
            assert tick == i and times[i - 1].split() == [str(i), str(elapsed)]
            assert sampled == matching and sampled >= elapsed >= 0 and heap == 0
            # Script.cpp luaProfileTickEnd and twin_profile.finish write
            # every split row but fold only strictly positive tails.
            if sampled:
                expected_ticks.append((tick, sampled))
                total += sampled
        if total:
            expected_totals.append(f"[after last sample] {total}")
        assert rows(".all.folded") == rows(".slow.folded") == expected_totals
        slow = rows(".ticks.folded")
        assert len(slow) == len(expected_ticks)
        for (tick, sampled), line in zip(expected_ticks, slow):
            assert re.fullmatch(rf"tick {tick} run [0-9]+;\[after last sample\] {sampled}", line), line

    env["NEMI_LUA_PROFILE"] = ""
    subprocess.run(options, cwd=root, env=env, capture_output=True, timeout=90, check=True)
    assert rows(".split") == split


def universal_replays(program, root, options, mode):
    cpus = subprocess.check_output(["lipo", "-archs", program], text=True).split()
    assert sorted(cpus) == ["arm64", "x86_64"], cpus
    recordings = {}
    for cpu in cpus:
        arch = ["/usr/bin/arch", "-" + cpu]
        if subprocess.run([*arch, "/usr/bin/true"], capture_output=True).returncode:
            print(f"{cpu} unavailable for replay")
            continue
        target = root / (cpu + ".rpl")
        command = [*arch, program, *options, "--quiet"]
        subprocess.run([*command, "--record", target], cwd=root, capture_output=True, check=True, timeout=90)
        label = "x64" if cpu == "x86_64" else cpu
        assert target.read_bytes().endswith(f"|apple-{label}|{mode}".encode()), cpu
        recordings[cpu] = command, target
    assert recordings
    for cpu, (command, _) in recordings.items():
        for source, (_, replay) in recordings.items():
            result = subprocess.run([*command, "--replay", replay], cwd=root,
                                    text=True, capture_output=True, timeout=90)
            if mode == "float" and cpu != source:
                assert result.returncode == 2 and "float replay from another build (" in result.stderr, result
            else:
                assert result.returncode == 0 and "Replay OK: 60 ticks" in result.stdout, result


def exercise(program, root, numeric_mode="deterministic", target_arch=None):
    project = Path("samples/skirmish")
    fixture(root / project)
    profile_files(program, root, project)

    def invoke(*args, status=0):
        proc = subprocess.run([program, *args], cwd=root, text=True, capture_output=True,
                              env=dict(os.environ, NEMI_TEMPLATES_DIR="samples"), timeout=90)
        assert proc.returncode == status, (args, proc.returncode, proc.stdout, proc.stderr)
        if status:
            assert not proc.stdout
            return proc.stderr
        assert not proc.stderr
        return proc.stdout

    # No --project selects the skirmish template. Setup alone writes no files.
    assert invoke("--max-seconds", "0", "--record", "unused.rpl") == ""
    assert not (root / "unused.rpl").exists()
    options = ["--project", project, "--seed", "7", "--max-seconds", "3"]
    out = invoke(*options, "--quiet", "--save", "one.sav", "--save-at", "2",
                 "--record", "one.rpl", "--checksum-log", "sums", "--tick-times", "ticks")
    assert "Match:" not in out and "Saved one.sav: t=2s," in out
    assert out.endswith("Replay saved: one.rpl\n")
    sums = (root / "sums").read_text().splitlines()
    assert sums[0] == "# tickRate 20"
    assert [int(row.split()[0]) for row in sums[1:]] == [20, 40, 60, 60]
    assert sums[-1] == sums[-2] and re.fullmatch(r"60 [0-9a-f]{16}", sums[-1])
    final = "Checksum: " + sums[-1].split()[1] + "\n"
    assert final in out
    ticks = (root / "ticks").read_text().splitlines()
    assert len(ticks) == 60
    for i, row in enumerate(ticks, 1):
        tick, micros = map(int, row.split())
        assert tick == i and micros >= 0
    assert set(json.loads((root / "one.sav.ai").read_text())) == {"1", "2"}
    loaded = invoke(*options, "--load", "one.sav")
    assert "Loaded one.sav: t=2s\n" in loaded and loaded.endswith(final)
    assert loaded.count(" u=  0 s= 1") == 2
    raw = (root / "one.rpl").read_bytes()
    assert raw.startswith(b"RTRP\x03\0\0\0") and b"|fledge_" in raw and raw.endswith(b"|" + numeric_mode.encode("ascii"))
    if target_arch == "universal":
        universal_replays(program, root, options, numeric_mode)
    elif target_arch:
        arch = "x64" if target_arch == "x86_64" else target_arch
        assert raw.endswith(f"-{arch}|{numeric_mode}".encode("ascii")), raw[-100:]
    # Native runPlaytest publishes its JSON even if optional writes fail.
    for folder in ("normal", "blocked"):
        run_dir = root / folder
        if folder == "blocked":
            for name in ("frames/arena-s7-final.png", "frames/arena-s7-incident-1.png",
                         "replays/arena-s7.rpl"):
                assert (root / "normal" / name).is_file()
                (run_dir / name).mkdir(parents=True)
        observed = invoke(*options, "--quiet", "--playtest", folder)
        assert final in observed
        report = json.loads((run_dir / "runs/arena-s7.json").read_text())
        if folder == "normal":
            assert report["replay"] == "replays/arena-s7.rpl"
        else:
            assert "replay" not in report and "replayCommand" in report
            assert (run_dir / "replays/arena-s7.rpl").is_dir()
    sparse = {
        "size": [8, 8],
        "terrain": {"rows": ["########"] * 3 + ["####..##"] + ["########"] * 4},
        "players": [{"team": 1}, {"team": 2}], "entities": [],
    }
    (root / project / "sparse.json").write_text(json.dumps(sparse))
    bench = [*options, "--quiet", "--map", "sparse.json"]
    paths = invoke(*bench, "--bench-paths", "2")
    nav = invoke(*bench, "--bench-nav", "2")
    assert paths.count("2 queries: found=2 ") == 4, paths
    assert "Map 8x8, 1 queries (ground layer)" in nav, nav
    playback = invoke("--replay", "one.rpl")
    assert playback == "Replay OK: 60 ticks, 0 commands, 3 checkpoints\n"
    (root / project / "base.json").write_text("{}")
    assert invoke("--replay", "one.rpl", status=2) == "replay: data files changed\n"
    (root / "broken.rpl").write_bytes(raw[:3])
    assert invoke("--replay", "broken.rpl", status=2) == "replay: not a replay file\n"
    print(final + playback, end="")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("program", type=Path)
    parser.add_argument("--numeric-mode", choices=("deterministic", "float"), default="deterministic")
    parser.add_argument("--target-arch")
    args = parser.parse_args()
    exe = args.program.resolve()
    with tempfile.TemporaryDirectory(dir=exe.parent) as temp:
        exercise(exe, Path(temp), args.numeric_mode, args.target_arch)
