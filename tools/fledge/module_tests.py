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
from build_battle import stage_ai_modules

ROOT = Path(__file__).resolve().parents[2]
IN_PLACE = {"build_queue": ROOT / "engine/gfx/gl/fledge/opengl/build_queue.fdg"}


def _report(line):
    try:
        value = json.loads(line)
    except json.JSONDecodeError:
        return {}
    return value if isinstance(value, dict) else {}


def _no_tests(result, earlier):
    # Fledge also runs tests in imports. Only the compiler knows whether the entire graph is empty.
    if result.get("ok") is not False or result.get("passed") != 0 or result.get("failed") != 0:
        return False
    errors = result.get("errors")
    if not isinstance(errors, list) or len(errors) != 1 or not isinstance(errors[0], dict):
        return False
    if errors[0].get("code") != "FDG0031":
        return False
    for line in earlier:
        warning = _report(line)
        if warning.get("ok") is not True or not warning.get("warnings") or warning.get("errors"):
            return False
    return True


def test(compiler, folder, name, *options, discovered=False):
    # CPATH: tests/fledge/system/*.c and SoundDevice.c take headers of the engine
    run = subprocess.run([compiler, "test", *options, name], cwd=folder, env={**os.environ, "CPATH": str(ROOT)}, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    lines = run.stdout.splitlines()
    result = _report(lines[-1]) if lines else {}
    label = " ".join([str(name), *options])
    if discovered and run.returncode == 2 and _no_tests(result, lines[:-1]):
        print(f"{label}: skipped (no tests, FDG0031)")
        return True
    good = run.returncode == 0 and result.get("ok") is True
    print(f"{label}: {'passed' if good else run.stdout or f'exit {run.returncode}'}")
    return good


def waiting():
    names = set()
    for doc in (ROOT / "docs/fledge").glob("*.md"):
        part = doc.read_text().partition("\n" + READY + "\n")[2].split("\n## ")[0]
        for line in re.findall(r"^- `[^`]+`: (.*)$", part, re.M):
            names |= {(folder, x) for x in re.findall(r"`([\w/]+\.fdg)`", line) for folder in ("engine/fledge", "apps/editor/fledge") if (ROOT / folder / x).is_file()}
    return sorted(names)


def waiting_tests(compiler, staged, modules):
    for home, name in modules:
        # Project decisions are available only in the staged package.
        folder = staged if name.startswith("game/bw_ai_") else ROOT / home
        for options in [(), ("--feature", "float")] if name.startswith("game/") else [()]:
            yield test(compiler, folder, name, *options, discovered=True)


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
        if {"headless_lab", "project_attrition", "project_programs", "twin_fields"}.intersection(names):
            # Only these historical tests need the pre-migration project.
            sys.path.insert(0, str(ROOT / "tests/tools"))
            try:
                from fledge_legacy_lab import materialize
            finally:
                sys.path.pop(0)
            materialize(Path(folder) / "legacy_lab")
        if "actor_authority_stress" in names:
            # Keep the native stress workload and Fledge on identical data.
            for name in ("rules", "map"):
                shutil.copyfile(ROOT / "examples/actor/last-standing" / f"{name}.json",
                                Path(folder) / f"authority_{name}.json")
        if of_system & set(names):
            for path in [*(ROOT / "engine/system/fledge").glob("*.fdg"), *(ROOT / "engine/system/fledge").glob("*.c"), *system.glob("*.*"), ROOT / "tests/data/audio/tone.ogg"]:
                shutil.copy(path, folder)
        shutil.copytree(ROOT / "engine/fledge/game", Path(folder) / "game")
        if any(name.startswith("bw_ai_") for name in names):
            stage_ai_modules(Path(folder), ROOT / "games/bunker-wars/native/project_ai.fdg")
        subprocess.run([compiler, "fetch"], cwd=folder, check=True, stdout=subprocess.DEVNULL)
        for name in names:
            failed |= not test(compiler, folder, IN_PLACE.get(name, f"{name}_test.fdg"))
        if not sys.argv[1:]:
            for passed in waiting_tests(compiler, Path(folder), waiting()):
                failed |= not passed
    sys.exit(failed)


if __name__ == "__main__":
    main()
