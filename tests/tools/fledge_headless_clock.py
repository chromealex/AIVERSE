"""Cross-check the native match loop before and after the shared Fledge clock."""
import argparse
from pathlib import Path
import re
from statistics import median
import subprocess
import tempfile
import time


def compare(original, new, project, repeats):
    programs = {"original": original, "new": new}
    with tempfile.TemporaryDirectory() as work:
        root = Path(work)
        (root / "game").symlink_to(project, target_is_directory=True)
        args = ["--project", "game", "--seed", "7", "--workers", "0", "--max-seconds", "3"]

        def run(label, *options):
            start = time.monotonic_ns()
            p = subprocess.run([programs[label], *args, *options], cwd=root,
                               capture_output=True, timeout=120, text=True)
            wall = (time.monotonic_ns() - start) / 1e6
            assert p.returncode == 0, (label, options, p.returncode, p.stderr[-250:])
            return p.stdout.splitlines(), wall

        def steps(path, first):
            rows = [tuple(map(int, row.split())) for row in (root / path).read_text().splitlines()]
            assert [tick for tick, us in rows] == list(range(first, 61)), path
            assert all(us >= 0 for tick, us in rows), path
            return sum(us for tick, us in rows) / 1000

        # The final verification sample, second checkpoint and save all fall on tick 40.
        logs = {}
        for label in programs:
            out, _ = run(label, "--record", label + ".rpl", "--save", label + ".sav",
                         "--save-at", "2", "--verify-restore-at", "1",
                         "--verify-restore-ticks", "20", "--checksum-log", label + ".log",
                         "--tick-times", label + ".times")
            steps(label + ".times", 1)
            rows = (root / (label + ".log")).read_text().splitlines()
            assert rows[0] == "# tickRate 20" and len(rows) == 5 and rows[-2] == rows[-1]
            for row, tick in zip(rows[1:], (20, 40, 60, 60)):
                assert re.fullmatch(str(tick) + r" [0-9a-f]{16}", row), row
            logs[label] = rows
            save = root / (label + ".sav")
            bot = root / (label + ".sav.ai")
            assert save.stat().st_size and bot.stat().st_size
            expected = [f"Restore OK ({name}): 20 per-tick checks, from tick 20"
                        for name in ("snapshot", "serialized", "fresh serialized")]
            expected += [f"Saved {save.name}: t=2s, {save.stat().st_size} bytes, checksum {rows[2].split()[1]}",
                         "Checksum: " + rows[-1].split()[1], f"Replay saved: {label}.rpl"]
            actual = [line for line in out if line.startswith(("Restore ", "Saved ", "Checksum:", "Replay saved:"))]
            assert actual == expected, (label, actual)
        assert logs["original"] == logs["new"], logs
        final = "Checksum: " + logs["original"][-1].split()[1]
        for suffix in (".sav", ".sav.ai"):
            assert (root / ("original" + suffix)).read_bytes() == (root / ("new" + suffix)).read_bytes(), suffix

        # Cross-load both save pairs. The resumed log must start after the saved checkpoint.
        for label, other in (("original", "new"), ("new", "original")):
            out, _ = run(label, "--load", other + ".sav", "--checksum-log", label + ".resume",
                         "--tick-times", label + ".rest", "--quiet")
            assert final in out and not any(line.startswith(("Match:", "Loaded ")) for line in out)
            steps(label + ".rest", 41)
            rows = (root / (label + ".resume")).read_text().splitlines()
            assert rows == logs[label][:1] + logs[label][-2:], rows
        replay = [run(label, "--replay", label + ".rpl")[0] for label in programs]
        assert replay[0] == replay[1] and any(re.fullmatch(
            r"Replay OK: 60 ticks, \d+ commands, 3 checkpoints", line) for line in replay[0]), replay
        print("tick 40 restore/save/checkpoint, cross-load and replay passed", final, flush=True)

        if not repeats:
            return
        times = {key: [] for key in programs}
        for i in range(repeats + 1):
            order = ("new", "original") if i % 2 == 0 else ("original", "new")
            for label in order:
                out, ms = run(label, "--quiet")
                assert final in out and not any(line.startswith("Match:") for line in out)
                if i:
                    times[label].append(ms)
        print(repeats, "pairs, median wall ms", {k: round(median(v), 3) for k, v in times.items()})


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("original", type=Path)
    parser.add_argument("new", type=Path)
    parser.add_argument("project", type=Path)
    parser.add_argument("--repeats", type=int, default=3)
    args = parser.parse_args()
    if args.repeats < 0:
        parser.error("--repeats must be nonnegative")
    compare(args.original.resolve(), args.new.resolve(), args.project.resolve(), args.repeats)
