"""Check Skirmish before and after the mixed host skips the simulation Lua VM."""
import argparse
from pathlib import Path
import re
from statistics import median
import subprocess
import tempfile
import time

from fledge_headless_files import replay_payload


TIMING = re.compile(r"  sim=(\d+) ms \(\d+x realtime\)$", re.MULTILINE)


def compare(before, after, project, seconds, repeats):
    with tempfile.TemporaryDirectory() as work:
        folders = {}
        programs = {"before": before, "after": after}
        for label in programs:
            folder = Path(work) / label
            folder.mkdir()
            (folder / "game").symlink_to(project, target_is_directory=True)
            folders[label] = folder

        def run(label, *flags, source=None):
            cmd = [programs[label], "--project", "game", "--seed", "7", "--workers", "0",
                   "--max-seconds", str(seconds), "--quiet", *flags]
            start = time.monotonic_ns()
            p = subprocess.run(cmd, cwd=folders[source or label], capture_output=True,
                               text=True, timeout=120)
            wall = (time.monotonic_ns() - start) / 1e6
            assert p.returncode == 0 and not p.stderr, (label, flags, p.returncode)
            return p.stdout, wall

        def signature(out):
            final, = re.findall(r"^Checksum: ([a-f0-9]{16})$", out, re.MULTILINE)
            result, = re.findall(r"^Result: (.+?)  sim=", out, re.MULTILINE)
            assert f"  {seconds} game-s  commands=" in result
            return result, final

        def capture(label):
            folder = folders[label]
            out, _ = run(label, "--checksum-log", "sums", "--record", "play.rpl",
                         "--save", "match.sav", "--save-at", "1")
            result, final = signature(out)
            log = (folder / "sums").read_bytes()
            rows = log.decode("ascii").splitlines()
            assert rows[0] == "# tickRate 20" and len(rows) == seconds + 2
            for i, row in enumerate(rows[1:-1], 1):
                assert re.fullmatch(fr"{i * 20} [a-f0-9]{{16}}", row), (label, i)
            assert rows[-2] == rows[-1] == f"{seconds * 20} {final}"
            save = (folder / "match.sav").read_bytes()
            ai = (folder / "match.sav.ai").read_bytes()
            assert save and ai
            assert f"Saved match.sav: t=1s, {len(save)} bytes, checksum {rows[1].split()[1]}" in out.splitlines()
            replay = replay_payload(folder / "play.rpl")
            playback, _ = run(label, "--replay", "play.rpl")
            commands = int(result.rsplit("commands=", 1)[1])
            assert playback.splitlines()[-1] == (
                f"Replay OK: {seconds * 20} ticks, {commands} commands, {seconds} checkpoints")
            return dict(signature=(result, final), log=log, save=save, bots=ai, replay=replay,
                        playback=playback, output=TIMING.sub("", out))

        reference = capture("before")
        candidate = capture("after")
        for key in reference:
            assert candidate[key] == reference[key], (seconds, key)
        for label, peer in (("after", "before"), ("before", "after")):
            out, _ = run(label, "--load", "match.sav", "--checksum-log", "resume", source=peer)
            assert signature(out)[1] == reference["signature"][1], (seconds, label, "cross-load")
            rows = reference["log"].splitlines()
            assert (folders[peer] / "resume").read_bytes().splitlines() == rows[:1] + rows[2:]
        print(f"{seconds}s: logs, saves, cross-load and replay agree, checksum {reference['signature'][1]}",
              flush=True)
        if not repeats:
            return

        # No recording or timing files during the measurement. Discard one warm pair.
        samples = {name: [] for name in programs}
        for i in range(repeats + 1):
            for label in (("after", "before") if i % 2 == 0 else ("before", "after")):
                out, wall = run(label)
                assert signature(out) == reference["signature"], (seconds, label, i)
                sim, = TIMING.findall(out)
                if i:
                    samples[label].append((wall, int(sim)))
        for label, runs in samples.items():
            wall, sim = zip(*runs)
            print(f"{seconds}s {label} ({repeats} runs): median wall={median(wall):.3f} ms "
                  f"sim={median(sim):g} ms")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("before", type=Path)
    parser.add_argument("after", type=Path)
    parser.add_argument("project", type=Path)
    parser.add_argument("--repeats", type=int, default=11)
    args = parser.parse_args()
    if args.repeats < 0:
        parser.error("--repeats must be nonnegative")
    for seconds in (3, 15):
        compare(args.before.resolve(), args.after.resolve(), args.project.resolve(), seconds, args.repeats)
