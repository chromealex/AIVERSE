"""Cross-check triggerlab project scripts, saves and replays with two fixed-point runners."""
import argparse
from pathlib import Path
import re
import shutil
import statistics
import subprocess
import tempfile
import time

PROJECT = Path(__file__).resolve().parents[2] / "tests/checksums/games/triggerlab"
SCRIPTS = {
    "scripts/std/triggers.lua": """std.period.triggers = 5
function std.triggers(tick)
  game.log("dispatch=" .. tick)
end
""",
    "scripts/direct.lua": """on("start", function()
  std.triggers(600)
  game.log("dispatch=600")
end)
""",
    "scripts/tick.lua": """on("tick", function(tick)
  if tick % 20 == 0 then game.log("dispatch=" .. tick) end
end)
""",
    "scripts/every.lua": """every(1, function(tick)
  game.log("dispatch=" .. tick)
end)
""",
    "scripts/format.lua": """on("tick", function(tick)
  if tick % 20 == 0 then game.log(string.format("%s=%d", "dispatch", tick)) end
end)
""",
    "scripts/settings.lua": """local period <const>, prefix, enabled, absent = 0x14, "dispatch=", true
local function report(tick) game.log(prefix .. tick) end
local cfg <const> = {period=period, report=report, enabled=enabled, unset=absent, scale=fx(1,2)}
on("tick", function(tick)
  if cfg.enabled and cfg.unset == nil and tick % cfg.period == 0 then
    state.total = (state.total or 0) + cfg.scale
    cfg.report(tick)
  end
end)
""",
}


def project(folder, name, source):
    game = folder / "game"
    shutil.copytree(PROJECT, game)
    script = game / name
    script.parent.mkdir(parents=True, exist_ok=True)
    script.write_bytes(source.encode())
    rules = game / "rules.json"
    text = rules.read_text()
    assert text.count('"victory":') == 1
    rules.write_text(text.replace('"victory":', f'"scripts":["{name}"],"victory":'))
    return game


def run(program, game, *options, seconds=3):
    start = time.perf_counter()
    result = subprocess.run([program, "--project", game, "--seed", "1", "--workers", "0",
                             "--max-seconds", str(seconds), *options], cwd=game.parent,
                            capture_output=True, text=True, timeout=180)
    elapsed = (time.perf_counter() - start) * 1000
    assert result.returncode == 0, (program.name, options, result.returncode)
    assert "script error" not in (result.stdout + result.stderr).lower()
    assert "dispatch=" not in result.stderr
    return result.stdout, elapsed


def checksum(text):
    found = re.findall(r"^Checksum: ([a-f0-9]{16})$", text, re.M)
    assert len(found) == 1
    return found[0]


def dispatch(text, name, start):
    if name == "scripts/direct.lua":
        expected = ["[script t=0] dispatch=600"] if not start else []
    else:
        step = 5 if name == "scripts/std/triggers.lua" else 20
        first = max(start, 20 if name == "scripts/every.lua" else 0)
        expected = [f"[script t={t}] dispatch={t}" for t in range(first, 60, step)]
    lines = [line for line in text.splitlines() if "dispatch=" in line]
    assert lines == expected, (name, start, lines)


def check(programs, game, name, verify=dispatch, seconds=3, different_float_builds=False):
    def read(key):
        value = (game.parent / key).read_bytes()
        assert value, key
        return value

    for i, program in enumerate(programs):
        text, _ = run(program, game, "--save", f"{i}.sav", "--save-at", "1",
                      "--record", f"{i}.rpl", "--checksum-log", f"{i}.log", seconds=seconds)
        verify(text, name, 0)
        if i == 0:
            end = checksum(text)
            lines = read("0.log").splitlines(keepends=True)
            assert lines[0].strip() == b"# tickRate 20"
            assert [int(row.split()[0]) for row in lines[1:]] == [20 * t for t in range(1, seconds + 1)] + [20 * seconds]
            assert lines[-1] == lines[-2] and lines[-1].split()[1].decode() == end
        else:
            assert checksum(text) == end
            for suffix in (".log", ".sav", ".sav.ai"):
                assert read("0" + suffix) == read("1" + suffix), (name, suffix)

    replies = []
    for i, program in enumerate(programs):
        other = 1 - i
        text, _ = run(program, game, "--load", f"{other}.sav", "--checksum-log", f"{i}.resume", seconds=seconds)
        verify(text, name, 20)
        assert checksum(text) == end
        assert read(f"{i}.resume") == lines[0] + b"".join(lines[2:])
        replay_index = other
        if different_float_builds:
            # replay.fdg requires an exact build ID for floating point.
            # Check both directions of the refusal and play each local file.
            refused = subprocess.run([program, "--project", game, "--seed", "1", "--workers", "0",
                                      "--max-seconds", str(seconds), "--replay", f"{other}.rpl"],
                                     cwd=game.parent, capture_output=True, text=True, timeout=180)
            assert refused.returncode == 2 and "float replay from another build" in refused.stdout + refused.stderr
            replay_index = i
        replay, _ = run(program, game, "--replay", f"{replay_index}.rpl", seconds=seconds)
        assert "dispatch=" not in replay
        report = re.findall(rf"^Replay OK: {seconds * 20} ticks, ([0-9]+) commands, {seconds} checkpoints$", replay, re.M)
        assert len(report) == 1 and int(report[0]) > 0
        replies.append(report[0])
    assert replies[0] == replies[1]
    print(name, end, "commands", replies[0], flush=True)


def benchmark(programs, game, repeats, seconds):
    wall, sim = [[], []], [[], []]
    expected = None
    for step in range(repeats + 1):
        for i in (step % 2, 1 - step % 2):
            text, elapsed = run(programs[i], game, "--quiet", seconds=seconds)
            actual = checksum(text)
            if expected is None:
                expected = actual
            assert actual == expected
            if step:
                wall[i].append(elapsed)
                sim[i].append(int(re.search(r"sim=([0-9]+) ms", text).group(1)))
    for label, rows in (("wall", wall), ("sim", sim)):
        print(label, "median ms (native, Fledge)", *(round(statistics.median(r), 2) for r in rows))


def main(scripts=SCRIPTS, verify=dispatch, description=__doc__, prepare=project, check_seconds=3):
    parser = argparse.ArgumentParser(description=description)
    parser.add_argument("native", type=Path)
    parser.add_argument("fledge", type=Path)
    parser.add_argument("--repeat", type=int, default=0, help="timed pairs after a warmup")
    parser.add_argument("--seconds", type=int, default=60, help="game seconds for timed runs")
    parser.add_argument("--different-float-builds", action="store_true",
                        help="require cross-build replay rejection and verify both local float replays")
    args = parser.parse_args()
    programs = args.native.resolve(), args.fledge.resolve()
    for name, source in scripts.items():
        with tempfile.TemporaryDirectory() as work:
            game = prepare(Path(work), name, source)
            check(programs, game, name, verify, check_seconds, args.different_float_builds)
            if args.repeat:
                benchmark(programs, game, args.repeat, args.seconds)


if __name__ == "__main__":
    main()
