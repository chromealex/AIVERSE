#!/usr/bin/env python3
"""Runs a program in Fledge that uses the modules of the engine (engine/fledge), such as examples/spectrafx/flame_pictures.fdg.

    python3 tools/fledge/run.py PROGRAM.fdg [ARGS...]               compile in memory and run
    python3 tools/fledge/run.py --release OUT PROGRAM.fdg [ARGS...] build the optimised program OUT, for measurements, and run it if there
                                                                    are arguments

FLEDGE is the compiler. The modules beside the program are there too, but not under the name of a module of the engine.
"""
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HOSTS = ROOT / "engine/fledge"


def main():
    args = sys.argv[1:]
    out = None
    if args[:1] == ["--release"] and len(args) > 1:
        out, args = Path(args[1]).resolve(), args[2:]
    if not args or not args[0].endswith(".fdg"):
        sys.exit(__doc__)
    compiler = shutil.which(os.environ.get("FLEDGE", "fledge"))
    if not compiler:
        sys.exit("FLEDGE has to be the path of the compiler")
    compiler = str(Path(compiler).resolve())
    program = Path(args[0]).resolve()
    with tempfile.TemporaryDirectory() as folder:
        folder = Path(folder)
        for path in [*HOSTS.glob("*.fdg"), *HOSTS.glob("fledge.*"), *HOSTS.glob("*.c")]:
            shutil.copy(path, folder)
        shutil.copytree(HOSTS / "game", folder / "game")
        for path in program.parent.glob("*.fdg"):
            if (folder / path.name).exists():
                sys.exit(f"{path.name} is the name of a module of the engine")
            shutil.copy(path, folder)
        subprocess.run([compiler, "fetch"], cwd=folder, check=True, stdout=subprocess.DEVNULL)
        source = str(folder / program.name)
        if not out:
            return subprocess.run([compiler, "run", source, *args[1:]]).returncode
        build = subprocess.run([compiler, "build", "--release", source, "-o", str(out)], stdout=subprocess.PIPE, text=True)
        if build.returncode:
            print(build.stdout)
            return build.returncode
    return subprocess.run([str(out), *args[1:]]).returncode if args[1:] else 0


if __name__ == "__main__":
    sys.exit(main())
