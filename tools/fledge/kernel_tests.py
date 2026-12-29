#!/usr/bin/env python3
"""Runs the tests of the compute kernels in Fledge on the CPU: tests/fledge/kernels/NAME.fdg for engine/compute/shaders/NAME.fdg.

    python3 tools/fledge/kernel_tests.py [NAME...]    run them and write what they record to tests/fledge/kernels/recorded
    python3 tools/fledge/kernel_tests.py --check      fail if the files there are not what the tests record

A kernel is Fledge, so Fledge can call it like any function. Its test compares it with a package, on the CPU, and prints some of its
runs (tests/fledge/kernels/record.fdg). The tests of the GPU repeat these (tests/render/recorded_kernels.h): they need neither a
second version of the kernel nor a compiler for Fledge. FLEDGE is the compiler, as for tools/fledge/shaders.py; it has to have pull
request 78 of chromealex/fledge.
"""
import argparse
import json
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HOSTS = ROOT / "engine/fledge"
KERNELS = ROOT / "engine/compute/shaders"
TESTS = ROOT / "tests/fledge/kernels"


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("names", nargs="*")
    parser.add_argument("--check", action="store_true")
    options = parser.parse_args()
    compiler = shutil.which(os.environ.get("FLEDGE", "fledge"))
    if not compiler:
        sys.exit("FLEDGE has to be the path of the compiler")
    sources = {path.stem: path for path in sorted(TESTS.glob("*.fdg"))}
    tests = {name for name, path in sources.items() if 'test "' in path.read_text(encoding="utf-8")}
    if unknown := set(options.names) - tests:
        sys.exit(f"no test in {TESTS.relative_to(ROOT)}: {', '.join(sorted(unknown))}")
    failed = False
    with tempfile.TemporaryDirectory() as folder:
        folder = Path(folder)
        for path in [*HOSTS.glob("*.fdg"), *KERNELS.glob("*.fdg"), *TESTS.glob("fledge.*")]:  # a kernel wins over a module of its name
            shutil.copy(path, folder)
        for name, path in sources.items():
            shutil.copy(path, folder / (f"{name}_test.fdg" if name in tests else path.name))
        subprocess.run([compiler, "fetch"], cwd=folder, check=True, stdout=subprocess.DEVNULL)
        for name in sorted(options.names or tests):
            run = subprocess.run([compiler, "test", "--feature", "exact", f"{name}_test.fdg"], cwd=folder, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
            lines = run.stdout.splitlines()
            if run.returncode or not lines or not json.loads(lines[-1]).get("ok"):
                print(f"{name}: {lines[-1] if lines else 'no output'}")
                failed = True
                continue
            text = "".join(line[1:] + "\n" for line in lines if line.startswith("#"))
            if not text:
                print(f"{name}: records nothing for the GPU")
                failed = True
                continue
            target = TESTS / "recorded" / f"{name}.txt"
            if options.check:
                if not target.is_file() or target.read_text(encoding="utf-8") != text:
                    print(f"not up to date: {target.relative_to(ROOT)}; run tools/fledge/kernel_tests.py")
                    failed = True
                    continue
            else:
                target.parent.mkdir(exist_ok=True)
                target.write_text(text, encoding="utf-8")
            print(f"{name}: passed, {json.loads(lines[-1])['passed']} tests")
    return failed


if __name__ == "__main__":
    sys.exit(main())
