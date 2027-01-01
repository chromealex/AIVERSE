"""Cross-run the old and new restore contracts with actual saves and bot state."""
import argparse
from pathlib import Path
from statistics import median
import subprocess
import tempfile
import time


def compare(programs, project, repeats):
    with tempfile.TemporaryDirectory() as work:
        root = Path(work)
        (root / "game").symlink_to(project, target_is_directory=True)
        args = ["--project", "game", "--seed", "7", "--quiet", "--workers", "0", "--max-seconds", "15"]

        def run(exe, extra, status=0):
            p = subprocess.run([exe, *args, *extra], cwd=root, capture_output=True, timeout=120, text=True)
            assert p.returncode == status, (extra, p.returncode, p.stderr[-250:])
            return [line for line in p.stdout.splitlines()
                    if line.startswith(("Restore ", "Checksum:", "Player:", "Events:"))], p.stderr

        run(programs[0], ["--save", "start.sav", "--save-at", "4"])
        cases = [
            (0, 1, [], 0), (4, 40, ["--cow-snapshots"], 0),
            (4, 40, ["--load", "start.sav"], 0), (14, 20, [], 0),
            (3, 5, ["--load", "start.sav"], 2), (14, 21, [], 2),
            (0, 0, [], 2), (0, 100001, [], 2),
        ]
        for at, ticks, extra, status in cases:
            flags = [*extra, "--verify-restore-at", str(at), "--verify-restore-ticks", str(ticks)]
            expected = run(programs[0], flags, status)
            if status:
                assert "restore verification requires 1..100000 ticks" in expected[1]
            else:
                assert expected[0][:3] == [
                    f"Restore OK ({name}): {ticks} per-tick checks, from tick {20 * at}"
                    for name in ("snapshot", "serialized", "fresh serialized")]
            for exe in programs[1:]:
                assert run(exe, flags, status) == expected, (at, ticks, extra)
        print("restore cases", len(cases), flush=True)
        if not repeats:
            return
        flags = ["--verify-restore-at", "0", "--verify-restore-ticks", "300"]
        series = [[] for _ in programs]
        oracle = None
        for k in range(repeats + 1):
            order = list(range(len(programs)))
            for i in order[k % len(order):] + order[:k % len(order)]:
                start = time.monotonic_ns()
                result = run(programs[i], flags)
                elapsed = (time.monotonic_ns() - start) / 1e6
                if oracle is None:
                    oracle = result
                assert result == oracle and len([s for s in result[0] if s.startswith("Restore OK")]) == 3
                if k:
                    series[i].append(elapsed)
        print("median wall ms", [round(median(samples), 3) for samples in series])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("project", type=Path)
    parser.add_argument("programs", nargs="+", type=Path)
    parser.add_argument("--repeats", type=int, default=0)
    args = parser.parse_args()
    if len(args.programs) < 2:
        parser.error("supply the original and at least one candidate")
    compare([p.resolve() for p in args.programs], args.project.resolve(), args.repeats)
