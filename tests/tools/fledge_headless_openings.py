"""Run the compiled deterministic host against the 32 native opening checksums."""
import argparse
import os
from pathlib import Path
import re
import subprocess
import tempfile


CHECKS = Path(__file__).resolve().parents[1] / "checksums"
LOCAL = {"lua_lab", "triggerlab"}


def catalog():
    rows = (CHECKS / "headless-tick20.txt").read_text(encoding="ascii").splitlines()
    result = {}
    for row in rows:
        name, digest = row.split()
        if name in result or not re.fullmatch(r"[a-z0-9_]+", name) or not re.fullmatch(r"[0-9a-f]{16}", digest):
            raise ValueError(f"invalid opening row {row!r}")
        result[name] = digest
    if len(result) != 32 or not LOCAL.issubset(result):
        raise ValueError("expected 30 installed templates and both local fixtures")
    return result


def check(program, templates):
    failures = []
    with tempfile.TemporaryDirectory(dir=program.parent) as work:
        for name, digest in catalog().items():
            project = (CHECKS / "games" if name in LOCAL else templates) / name
            log = Path(work) / (name + ".log")
            args = [program, "--project", project, "--seed", "1", "--quiet",
                    "--max-seconds", "1", "--checksum-log", log.name]
            try:
                run = subprocess.run(args, cwd=work, env=dict(os.environ, NEMI_VISION="check"),
                                     capture_output=True, text=True, timeout=120)
                if run.returncode:
                    raise ValueError(f"exit {run.returncode}")
                sums = re.findall(r"^Checksum: ([a-f0-9]{16})$", run.stdout, re.M)
                values = log.read_text(encoding="ascii").splitlines()
                if sums != [digest] or values != ["# tickRate 20", "20 "+digest, "20 "+digest]:
                    raise ValueError(f"expected {digest}, observed {sums}, rows {values[:3]}")
            except (OSError, ValueError, subprocess.TimeoutExpired) as exc:
                failures.append(name)
                print(name, str(exc) if isinstance(exc, ValueError) else type(exc).__name__, flush=True)
    if failures:
        raise SystemExit("Failed openings: " + ", ".join(failures))
    print("32/32 native checksums at tick 20, including both final rows")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("program", type=Path)
    parser.add_argument("templates", type=Path)
    args = parser.parse_args()
    check(args.program.resolve(strict=True), args.templates.resolve(strict=True))
