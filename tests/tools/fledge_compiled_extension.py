"""Generate and exercise the compiled Pulse fixture with either C or C++ linkage.

--prepare DIR writes DIR/project, DIR/pulse.c and DIR/pulse.cpp.
Build with NEMI_NATIVE_DIR=DIR/project/native and NEMI_FLEDGE_COMPILED_BINDINGS
set to either absolute source path. Then run RUNNER DIR/project [--interpreter]
[--native OLD --repeats 11]. OLD is the original Pulse v1 headless.
"""
import argparse
import json
import os
import re
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import time
from statistics import median

from fledge_interpreted_live import LIVE, PROJECT, ROOT, check_counter, check_record, run
from fledge_interpreted_twins import run as parity

TICK = "if now%second==0 { return state+third }\nreturn state\n"
SOURCE = r'''#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef __cplusplus
#include <string>
extern "C"
#endif
int64_t nemi_project_pulse(int64_t now, int64_t period, int64_t amount, int64_t state) {
    // Test-only witness, disabled for benchmarks. Echo all four arguments
    // before applying the tick from tests/livepatch/generated/PulseModule.cpp.
    if (now == 0) {
        const char *path = getenv("NEMI_TEST_PULSE_WITNESS");
        if (path) {
            FILE *log = fopen(path, "ab");
            if (!log) abort();
#ifdef __cplusplus
            // Require the C++ runtime as well as an unmangled entry point.
            const std::string line = std::to_string(now) + " " + std::to_string(period)
                                   + " " + std::to_string(amount) + " " + std::to_string(state) + "\n";
            if (fwrite(line.data(), 1, line.size(), log) != line.size()) abort();
#else
            fprintf(log, "%lld %lld %lld %lld\n", (long long)now, (long long)period,
                    (long long)amount, (long long)state);
#endif
            fclose(log);
        }
    }
    return now % period == 0 ? state + amount : state;
}
'''


def prepare(folder):
    project = folder / "project"
    project.mkdir(parents=True)
    for name in ("game.json", "map.json", "rules.json"):
        shutil.copyfile(PROJECT / name, project / name)
    body = folder / "tick.inc"
    body.write_text(TICK, encoding="utf-8")
    subprocess.run([sys.executable, "-B", ROOT / "tools/agent_bridge/native_module.py",
                    "new", "--project", project, "--id", "pulse", "--fledge",
                    "--param", "period:int=20:1", "--param", "amount:fixed=1.5:0",
                    "--param", "unit:type=mushroom", "--compiled-tick-symbol",
                    "nemi_project_pulse", "--twin-tick", body], check=True)
    for name in ("pulse.c", "pulse.cpp"):
        with (folder / name).open("x", encoding="utf-8") as f:
            f.write(SOURCE)


def verify(runner, project, interpreter):
    twin = project / "native/pulse/pulse.twin.fdg"
    witness = project / "called.txt"
    # A generated Fledge tick with identical arithmetic could pass parity.
    # Prove that the compiled game called the linked symbol at tick zero.
    os.environ["NEMI_TEST_PULSE_WITNESS"] = str(witness)
    try:
        out = run(runner, project, "--record", "compiled.rpl", "--save-at", "1",
                  "--save", "compiled.sav", "--checksum-log", "compiled.txt",
                  "--verify-restore-at", "2", "--verify-restore-ticks", "20")
    finally:
        del os.environ["NEMI_TEST_PULSE_WITNESS"]
    assert witness.read_text().splitlines() == ["0 7 98304 0"]
    for method in ("snapshot", "serialized", "fresh serialized"):
        assert f"Restore OK ({method}): 20 per-tick checks, from tick 40" in out, out
    check_counter(project / "compiled.sav", 20, 1)
    sums = (project / "compiled.txt").read_text().splitlines()
    assert [int(s.split()[0]) for s in sums[1:]] == [20, 40, 60, 80, 80]
    final = "Checksum: " + sums[-1].split()[1]
    assert final in out
    source = twin.read_text()
    assert "extern" not in source and "state+third" in source
    twin.rename(project / "held.fdg")
    loaded = run(runner, project, "--load", "compiled.sav", "--checksum-log", "resume.txt",
                 "--save-at", "4", "--save", "end.sav")
    assert "Loaded compiled.sav: t=1s" in loaded and final in loaded, loaded
    assert (project / "resume.txt").read_text().splitlines()[1:] == sums[2:]
    check_counter(project / "end.sav", 80, 1)
    assert run(runner, project, "--replay", "compiled.rpl").strip() == (
        "Replay OK: 80 ticks, 0 commands, 4 checkpoints")
    (project / "held.fdg").rename(twin)
    if interpreter:
        ok = parity(runner, project, ticks=300)
        assert ok["twinned"] == ["pulse"] and ok["firstDivergence"] == -1
        twin.write_text(source.replace("state+third", "state+2*third"))
        diff = parity(runner, project, ticks=300, status=1)
        assert diff["firstDivergence"] == 1 and diff["differences"] == [
            {"module": "pulse", "key": "pulse", "compiled": "98304", "interpreted": "196608"}], diff
        run(runner, project, *LIVE, "--save-at", "1", "--save", "live.sav", "--record", "live.rpl")
        check_counter(project / "live.sav", 20, 2)
        check_record(project / "live.rpl", twin.read_bytes())
        twin.write_text(source)
        assert "Replay OK: 80 ticks, 1 commands, 4 checkpoints" in run(runner, project, "--replay", "live.rpl")
    else:
        rejected = subprocess.run([runner, "--project", ".", *LIVE], cwd=project,
                                  capture_output=True, text=True, timeout=30)
        assert rejected.returncode == 2 and "usage:" in rejected.stdout
        assert "--fledge-twin" not in rejected.stdout
    print("Compiled Pulse ABI, restore, saved counter and replay passed.")


def outcome(out):
    lines = out.splitlines()
    result = re.fullmatch(r"(Result: winner=.+  120 game-s  commands=0)  sim=\d+ ms \(\d+x realtime\)", lines[0])
    assert result and re.fullmatch(r"Checksum: [0-9a-f]{16}", lines[-1]), out
    # Keep every player and event line. Only wall-clock ms and derived speed vary.
    return [result[1], *lines[1:]]


def compare(old, runner, project, repeats):
    run(old, project, "--record", "old.rpl", "--save-at", "1", "--save", "old.sav",
        "--checksum-log", "old.txt")
    for suffix in ("sav", "txt"):
        assert (project / f"old.{suffix}").read_bytes() == (project / f"compiled.{suffix}").read_bytes(), suffix
    for exe, replay in ((runner, "old.rpl"), (old, "compiled.rpl")):
        assert "Replay OK: 80 ticks, 0 commands, 4 checkpoints" in run(exe, project, "--replay", replay)
    def match(exe, *extra):
        return subprocess.check_output([exe, "--project", ".", "--seed", "5",
                                        "--max-seconds", "120", "--workers", "0", "--quiet", *extra],
                                       cwd=project, text=True, timeout=60)

    # Record every checkpoint once, outside the timed pairs.
    baseline = outcome(match(old, "--checksum-log", "old-long.txt"))
    assert outcome(match(runner, "--checksum-log", "compiled-long.txt")) == baseline
    log = (project / "old-long.txt").read_bytes()
    assert log == (project / "compiled-long.txt").read_bytes()
    rows = log.decode().splitlines()[1:]
    assert [int(row.split()[0]) for row in rows] == [*range(20, 2401, 20), 2400]
    assert rows[-1] == "2400 " + baseline[-1].split()[1]
    times = [[], []]
    for i in range(repeats):
        for index in ((1, 0) if i % 2 else (0, 1)):
            start = time.perf_counter()
            out = match((old, runner)[index])
            times[index].append((time.perf_counter() - start) * 1000)
            assert outcome(out) == baseline, out
    print(f"Pulse save bytes, checksum logs and cross-replay passed. {repeats} pairs, 2400 ticks "
          f"including startup: native {median(times[0]):.2f} ms, compiled {median(times[1]):.2f} ms median.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--prepare", type=Path)
    parser.add_argument("runner", nargs="?", type=Path)
    parser.add_argument("project", nargs="?", type=Path)
    parser.add_argument("--interpreter", action="store_true")
    parser.add_argument("--native", type=Path)
    parser.add_argument("--repeats", type=int, default=11)
    args = parser.parse_args()
    if args.prepare:
        prepare(args.prepare.resolve())
        return
    if not args.runner or not args.project or args.repeats < 1:
        parser.error("expected RUNNER PROJECT and positive repeats")
    runner = args.runner.resolve()
    with tempfile.TemporaryDirectory() as tmp:
        project = Path(tmp) / "game"
        shutil.copytree(args.project, project)
        verify(runner, project, args.interpreter)
        if args.native:
            compare(args.native.resolve(), runner, project, args.repeats)
        rules = json.loads((project / "rules.json").read_text())
        rules["nativeModules"][0]["config"]["period"] = 0
        (project / "rules.json").write_text(json.dumps(rules))
        assert "period: below 1" in run(runner, project, error=True)


if __name__ == "__main__":
    main()
