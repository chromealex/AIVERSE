"""Check playtest incidents after Lua log eviction in two fixed-point runners."""
import argparse
import json
from pathlib import Path
import statistics
import subprocess
import tempfile
import time

import fledge_project_hooks as hooks

SCRIPTS = {
    "scripts/stream.lua": (26, """on("tick", function(tick)
  if tick == 0 then error("first fault") end
end)
on("tick", function(tick)
  if tick > 0 and tick <= 502 then game.log("filler=" .. tick) end
end)
on("tick", function(tick)
  if tick == 503 then error("second fault") end
end)
"""),
    "scripts/burst.lua": (2, """on("tick", function(tick)
  if tick == 0 then error("first fault") end
end)
on("tick", function(tick)
  if tick == 0 then
    for i = 1, 502 do game.log("filler=" .. i) end
  end
end)
on("tick", function(tick)
  if tick == 1 then error("second fault") end
end)
"""),
}


def run(program, game, name, seconds, folder):
    start = time.perf_counter()
    result = subprocess.run([program, "--project", game, "--seed", "1", "--workers", "0",
                             "--max-seconds", str(seconds), "--playtest", folder, "--no-frames"],
                            cwd=game.parent, capture_output=True, text=True, timeout=180)
    elapsed = (time.perf_counter() - start) * 1000
    assert result.returncode == 1, (name, folder, result.returncode)
    lines = result.stdout.splitlines()
    assert f"Playtest: valley-s1 class=error incidents=3 frames=0 run={folder}/runs/valley-s1.json" in lines

    stream = name == "scripts/stream.lua"
    tick, handler = (503, 7) if stream else (1, 9)
    first = f"{name}:2: first fault [tick handler {name}:1 disabled]"
    second = f"{name}:{handler + 1}: second fault [tick handler {name}:{handler} disabled]"
    expected = [f"[script error t=0] {first}"]
    expected.extend(f"[script t={i if stream else 0}] filler={i}" for i in range(1, 503))
    expected.append(f"[script error t={tick}] {second}")
    assert [s for s in lines if s.startswith("[script")] == expected, (name, "script output")

    # The observer samples once after step. When every error in the retained
    # tail has already been evicted it still reports the cumulative increase.
    report = json.loads((game.parent / folder / "runs/valley-s1.json").read_bytes())
    assert report["schema"] == "aiverse.playtest.run/1" and report["deterministic"] is True
    assert report["ticks"] == seconds * 20 and report["frames"] == []
    assert report["checksum"] == hooks.checksum(result.stdout)
    assert report["commands"] == (26 if stream else 16)
    assert report["replay"] == "replays/valley-s1.rpl"
    assert report["incidents"] == [
        {"kind": "script-error", "failure": True, "tick": 1, "second": 0.1,
         "detail": first if stream else "script error"},
        {"kind": "script-error", "failure": True, "tick": tick + 1, "second": 25.2 if stream else 0.1,
         "detail": second},
        {"kind": "timeout", "failure": False, "tick": seconds * 20, "second": seconds,
         "detail": f"no winner after {seconds} game seconds (stalemate or unreachable objective)"},
    ], (name, report["incidents"])
    return report["checksum"], elapsed


def compare(programs, game, name, seconds, repeat):
    times = [[], []]
    checksum = None
    for step in range(repeat + 1):
        for i in (step % 2, 1 - step % 2):
            actual, elapsed = run(programs[i], game, name, seconds, f"out-{step}-{i}")
            if checksum is None:
                checksum = actual
            assert actual == checksum, (name, checksum, actual)
            if step:
                times[i].append(elapsed)
    for i, program in enumerate(programs):
        replay = f"out-0-{1-i}/replays/valley-s1.rpl"
        text, _ = hooks.run(program, game, "--replay", replay, seconds=seconds)
        commands = 26 if name == "scripts/stream.lua" else 16
        assert f"Replay OK: {seconds * 20} ticks, {commands} commands, {seconds} checkpoints" in text
    print(name, checksum, "two script errors, status 1, reciprocal replay OK", flush=True)
    if repeat:
        print("wall median ms (first, second)", *(round(statistics.median(t), 2) for t in times))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("native", type=Path)
    parser.add_argument("fledge", type=Path)
    parser.add_argument("--repeat", type=int, default=0, help="timed pairs after a warmup")
    args = parser.parse_args()
    programs = args.native.resolve(), args.fledge.resolve()
    for name, (seconds, source) in SCRIPTS.items():
        with tempfile.TemporaryDirectory() as work:
            game = hooks.project(Path(work), name, source)
            compare(programs, game, name, seconds, args.repeat)


if __name__ == "__main__":
    main()
