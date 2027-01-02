"""Compare City CLI parsing, tickets and virtual load with the native executable."""
import argparse
import json
from pathlib import Path
import statistics
import subprocess
import tempfile
import time


def fixture(d):
    rules = {"types": {"pilot": {"health": {"max": 40}, "move": {"speed": 1, "radius": 0.4}}},
             "directControl": {"heroes": ["pilot"]}, "victory": {"mode": "survive", "seconds": 600}}
    level = {"size": [24, 24], "terrain": ["." * 24] * 24,
             "city": {"junctions": [{"x": 3 + 5 * (i % 4), "z": 3 + 5 * (i // 4)} for i in range(12)]},
             "players": [{"team": 1}], "entities": [{"type": "pilot", "pos": [3, 3], "owner": 1}]}
    (d / "game.json").write_text('{"rules":"patch.json","maps":[{"file":"first.json"}]}')
    (d / "patch.json").write_text('{"include":"base.json"}')
    (d / "base.json").write_text(json.dumps(rules))
    (d / "first.json").write_text(json.dumps(level))
    level["entities"][0]["pos"] = [15, 15]
    (d / "second.json").write_text(json.dumps(level))


def invoke(d, executable, args, expected):
    start = time.monotonic_ns()
    run = subprocess.run([executable, *args], cwd=d, capture_output=True, timeout=30, text=True)
    wall_ms = (time.monotonic_ns() - start) / 1e6
    if run.returncode != expected:
        raise AssertionError(f"city {args[0] if args else '(empty)'} returned {run.returncode}, expected {expected}")
    return run.stdout, run.stderr, wall_ms


def options(d, native, city):
    # Both stderr and the absence of a report matter on a failed command.
    for args in ([], ["load"], ["ticket"], ["ticket", "--player", "pilot", "--key", "oops"],
                 ["serve", "--bad", "x"], ["bogus", "--project", ".", "--ignored"],
                 ["bots", "--project", ".", "--connect", "missing-port"],
                 ["load", "--project", ".", "--key", "01"]):
        expected = invoke(d, native, args, 1)[:2]
        assert expected[0] == "" and expected[1]
        assert invoke(d, city, args, 1)[:2] == expected
    # Match the complete ticket at the same encoded expiry even across a
    # second boundary. Only public, synthetic test material is used.
    args = ["ticket", "--player", "pilot", "--key", "01" * 32, "--seconds", "37"]
    for _ in range(5):
        old, new = (invoke(d, binary, args, 0)[:2] for binary in (native, city))
        assert not old[1] and not new[1]
        assert len(bytes.fromhex(old[0])) == len(bytes.fromhex(new[0])) == 40
        if old[0][:16] == new[0][:16]:
            assert old == new
            break
    else:
        raise AssertionError("no tickets with a common expiry")


def load(d, binary, n, seconds):
    args = ["load", "--project", ".", "--players", "7", "--players", f" +{n}suffix",
            "--seconds", str(seconds), "--seed", "17", "--churn", "1",
            "--rules-patch", '{"types":{"pilot":{"move":{"speed":3}}}}']
    if n == 4:
        args += ["--map", "second.json", "--seats", "6", "--replicate", "involved"]
    elif n == 1:
        args += ["--rate", "7"]
    else:
        args += ["--radius", "5"]
    out, err, wall = invoke(d, binary, args, 0)
    row = json.loads(out)
    assert row["players"] == n and row["seconds"] == seconds
    assert row["replicate"] == ("involved" if n == 4 else "all")
    assert row["snapshotsPerSec"] > 0 and "snapshot entries by type: pilot" in err
    rejoined = sum(len(range(t % 10, n, 10)) for t in range(3, seconds + 2))
    if rejoined:
        assert err.startswith(f"rejoined {rejoined} times\n")
    else:
        assert "rejoined" not in err
    step = row["stepAvgMs"]
    for name in ("setupMs", "stepAvgMs", "stepP99Ms", "stepMaxMs", "broadcastAvgMs", "cpuShare", "rssMb"):
        assert row.pop(name) >= 0
    return (row, err), (step * 1000, wall)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("native", type=Path)
    parser.add_argument("city", type=Path)
    parser.add_argument("--repeats", type=int, default=5)
    parser.add_argument("--seconds", type=int, default=4)
    args = parser.parse_args()
    if not 1 <= args.seconds <= 600:
        parser.error("--seconds must be between 1 and 600")
    if args.repeats < 1:
        parser.error("--repeats must be positive")
    binaries = args.native.resolve(), args.city.resolve()
    with tempfile.TemporaryDirectory(prefix="city-cli-") as work:
        d = Path(work)
        fixture(d)
        options(d, *binaries)
        for n in (1, 4, 12):
            times = [[], []]
            baseline = None
            for i in range(args.repeats + 1):
                for j in (i % 2, 1 - i % 2):
                    result, timing = load(d, binaries[j], n, args.seconds)
                    if baseline is None:
                        baseline = result
                    assert result == baseline, f"{n} players, run {i}, different city report"
                    if i:
                        times[j].append(timing)
            medians = [[statistics.median(c) for c in zip(*samples)] for samples in times]
            print(n, "players (step us, wall ms), C++ / Fledge", *medians)


if __name__ == "__main__":
    main()
