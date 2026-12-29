#!/usr/bin/env python3
"""Runs the tests of the modules of the engine in Fledge: tests/fledge/modules/NAME_test.fdg calls engine/fledge/*.fdg. So does
tests/fledge/system/NAME_test.fdg, which also calls engine/system/fledge: only on Linux, with the sockets and the OpenSSL of this computer. Without
names also the tests inside of the modules that no C++ calls yet (the lists of progress.py in docs/fledge/AREA.md), and always those of IN_PLACE.

    python3 tools/fledge/module_tests.py [NAME...]

FLEDGE is the compiler, as for tools/fledge/generate.py."""
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

from progress import READY

ROOT = Path(__file__).resolve().parents[2]
IN_PLACE = {"build_queue": ROOT / "engine/gfx/gl/fledge/opengl/build_queue.fdg"}


def test(compiler, folder, name, *options):
    # CPATH: tests/fledge/system/*.c and SoundDevice.c take headers of the engine
    run = subprocess.run([compiler, "test", *options, name], cwd=folder, env={**os.environ, "CPATH": str(ROOT)}, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    lines = run.stdout.splitlines()
    good = run.returncode == 0 and bool(lines) and json.loads(lines[-1]).get("ok")
    print(f"{' '.join([str(name), *options])}: {'passed' if good else run.stdout}")
    return good


def waiting():
    names = set()
    for doc in (ROOT / "docs/fledge").glob("*.md"):
        part = doc.read_text().partition("\n" + READY + "\n")[2].split("\n## ")[0]
        for line in re.findall(r"^- `[^`]+`: (.*)$", part, re.M):
            names |= {(folder, x) for x in re.findall(r"`([\w/]+\.fdg)`", line) for folder in ("engine/fledge", "apps/editor/fledge") if (ROOT / folder / x).is_file()}
    return sorted(names)


def main():
    compiler = shutil.which(os.environ.get("FLEDGE", "fledge"))
    if not compiler:
        sys.exit("FLEDGE has to be the path of the compiler")
    tests = ROOT / "tests/fledge/modules"
    system = ROOT / "tests/fledge/system"
    of_system = {p.name.removesuffix("_test.fdg") for p in system.glob("*_test.fdg")}
    own = {p.name.removesuffix("_test.fdg") for p in tests.glob("*_test.fdg")}
    names = sys.argv[1:] or sorted(own | (of_system if sys.platform == "linux" else set()) | set(IN_PLACE))
    failed = False
    with tempfile.TemporaryDirectory() as folder:
        for path in [*(ROOT / "engine/fledge").glob("*.fdg"), *(ROOT / "engine/fledge").glob("fledge.*"), *(ROOT / "engine/fledge").glob("*.c"), *tests.glob("*.fdg"), *tests.glob("*.c"), *tests.glob("*.txt")]:
            shutil.copy(path, folder)
        if of_system & set(names):
            for path in [*(ROOT / "engine/system/fledge").glob("*.fdg"), *(ROOT / "engine/system/fledge").glob("*.c"), *system.glob("*.*"), ROOT / "tests/data/audio/tone.ogg"]:
                shutil.copy(path, folder)
        shutil.copytree(ROOT / "engine/fledge/game", Path(folder) / "game")
        subprocess.run([compiler, "fetch"], cwd=folder, check=True, stdout=subprocess.DEVNULL)
        for name in names:
            failed |= not test(compiler, folder, IN_PLACE.get(name, f"{name}_test.fdg"))
    for home, name in [] if sys.argv[1:] else waiting():
        for options in [(), ("--feature", "float")] if name.startswith("game/") else [()]:
            failed |= not test(compiler, ROOT / home, name, *options)
    sys.exit(failed)


if __name__ == "__main__":
    main()
