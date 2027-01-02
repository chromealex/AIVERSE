"""Exercise the compiled runner's restore paths before the first tick."""
import argparse
from pathlib import Path
import re
import subprocess
import tempfile

from fledge_headless_float_catalog import catalog, RESTORES


def check(program, templates, interpreter=False):
    from fledge_headless_openings import catalog_project
    failures = []
    expected = [f"Restore OK ({mode}): 3 per-tick checks, from tick 0" for mode in RESTORES]
    names = catalog()
    if len(names) != 30 or "road_race" not in names:
        raise ValueError("incomplete installed template catalog")
    with tempfile.TemporaryDirectory(dir=program.parent) as work:
        for name in names:
            args = [program, "--project", catalog_project(templates / name, work, interpreter), "--seed", "7", "--quiet",
                    "--max-seconds", "1", "--cow-snapshots", "--verify-restore-at", "0",
                    "--verify-restore-ticks", "3"]
            try:
                run = subprocess.run(args, cwd=work, text=True, capture_output=True, timeout=120)
                rows = [line for line in run.stdout.splitlines() if line.startswith("Restore OK")]
                if run.returncode or rows != expected or not re.search(
                        r"^Checksum: [0-9a-f]{16}$", run.stdout, re.M):
                    failures.append(f"{name} (exit {run.returncode}, {len(rows)} restore results)")
            except (OSError, subprocess.TimeoutExpired) as exc:
                failures.append(f"{name} ({type(exc).__name__})")
    if failures:
        raise SystemExit("Failed restore checks: " + ", ".join(failures))
    print(f"{len(names)} templates passed all three restore paths from tick zero")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("program", type=Path)
    parser.add_argument("templates", type=Path)
    parser.add_argument("--interpreter", action="store_true")
    args = parser.parse_args()
    check(args.program.resolve(strict=True), args.templates.resolve(strict=True), args.interpreter)
