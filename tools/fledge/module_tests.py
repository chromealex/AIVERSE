#!/usr/bin/env python3
"""Runs the tests of the modules of the engine in Fledge: tests/fledge/modules/NAME_test.fdg calls engine/fledge/*.fdg.

    python3 tools/fledge/module_tests.py [NAME...]

FLEDGE is the compiler, as for tools/fledge/generate.py."""
import json
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def main():
    compiler = shutil.which(os.environ.get("FLEDGE", "fledge"))
    if not compiler:
        sys.exit("FLEDGE has to be the path of the compiler")
    tests = ROOT / "tests/fledge/modules"
    names = sys.argv[1:] or sorted(p.name.removesuffix("_test.fdg") for p in tests.glob("*_test.fdg"))
    failed = False
    with tempfile.TemporaryDirectory() as folder:
        for path in [*(ROOT / "engine/fledge").glob("*.fdg"), *(ROOT / "engine/fledge").glob("fledge.*"), *tests.glob("*.fdg"), *tests.glob("*.txt")]:
            shutil.copy(path, folder)
        shutil.copytree(ROOT / "engine/fledge/game", Path(folder) / "game")
        subprocess.run([compiler, "fetch"], cwd=folder, check=True, stdout=subprocess.DEVNULL)
        for name in names:
            run = subprocess.run([compiler, "test", f"{name}_test.fdg"], cwd=folder, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
            lines = run.stdout.splitlines()
            good = run.returncode == 0 and bool(lines) and json.loads(lines[-1]).get("ok")
            print(f"{name}: {'passed' if good else run.stdout}")
            failed |= not good
    sys.exit(failed)


if __name__ == "__main__":
    main()
