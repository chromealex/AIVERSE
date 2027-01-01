"""Compare a recorded match across two builds, including detailed diagnosis."""
from pathlib import Path
import subprocess
import argparse
import tempfile


def compare(before, after, project, separate_builds):
    with tempfile.TemporaryDirectory() as work:
        def run(exe, *args, status=0):
            p = subprocess.run([exe, "--project", project, "--quiet", *args],
                               cwd=work, capture_output=True, timeout=90)
            assert p.returncode == status, (args, p.returncode, p.stdout, p.stderr)
            return p.stdout, p.stderr

        for exe, name in [(before, "before"), (after, "after")]:
            if name == "after" and separate_builds:
                # A float replay may only be read by the build that recorded it.
                _, err = run(exe, "--replay", "game.rpl", status=2)
                assert b"float replay from another build (" in err, err
            if name == "before" or separate_builds:
                run(exe, "--seed", "1", "--workers", "0", "--max-seconds", "3",
                    "--record", "game.rpl", "--verify-restore-at", "1", "--verify-restore-ticks", "10")
            run(exe, "--replay", "game.rpl", "--at", "20", "--detail", "2",
                "--with-state", "--desync-report", name)
        first = Path(work, "before").read_bytes()
        second = Path(work, "after").read_bytes()
        # The build ID and snapshot encoding can vary across hosts.
        assert first[:36] == second[:36]
        for name, pos in [("sum", 12), ("tick", 8)]:
            data = bytearray(first)
            data[pos] ^= 1
            Path(work, name).write_bytes(data)
        Path(work, "short").write_bytes(first[:9])
        for name, status in [("after", 0), ("sum", 1), ("tick", 2), ("short", 2)]:
            args = ("--desync-diff", "before", name)
            expected = run(before, *args, status=status)
            actual = run(after, *args, status=status)
            assert actual == expected, (name, expected, actual)
        print("Detailed reports and diff output agree for identical, changed, incompatible and truncated inputs.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--distinct-float-builds", action="store_true")
    parser.add_argument("paths", type=Path, nargs=3)
    args = parser.parse_args()
    compare(*(p.resolve() for p in args.paths), args.distinct_float_builds)
