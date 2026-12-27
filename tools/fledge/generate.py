#!/usr/bin/env python3
"""Compiles engine/fledge to the C file and the header that the engine build uses.

    python3 tools/fledge/generate.py            write engine/fledge/generated
    python3 tools/fledge/generate.py --check    fail if the files there are not what the sources give

The C is committed, so that building the engine needs no Fledge compiler and works with the compiler of every
platform. This script needs one: `fledge` on PATH, or FLEDGE=<path>. engine/fledge/generated/VERSION names the commit
of the compiler that made the files; another one may write other C, so --check asks for the same.
"""
import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT / "engine/fledge"
OUT = SOURCE / "generated"
LAYOUT = re.compile(r'^_Static_assert\((.*), "layout"\);$', re.M)
FILES = re.compile(r'(const char tn_prog_files\[\] = \{)([ 0-9,]*)(\};)')


def fledge(compiler, *args):
    run = subprocess.run([compiler, *map(str, args)], cwd=SOURCE, capture_output=True, text=True)
    answer = run.stdout.strip().splitlines()
    if run.returncode or (answer and not json.loads(answer[-1]).get("ok")):
        sys.exit(f"fledge {args[0]} failed:\n{run.stdout}{run.stderr}")


def without_local_paths(code):
    """The table of source files, for messages about errors, names the packages by their place on this computer."""
    def clean(match):
        text = bytes(int(n) for n in match[2].split(",") if n.strip()).decode()
        text = re.sub(r'"[^"\n]*/pkg/[0-9a-f]+/', '"<package>/', text)
        if re.search(r'"(/|[A-Za-z]:)', text):
            sys.exit("a path of this computer is left in the generated C")
        return match[1] + ",".join(str(b) for b in text.encode()) + match[3]

    code, count = FILES.subn(clean, code)
    if count != 1:
        sys.exit("no table of source files found in the generated C: has the compiler changed?")
    return code


def portable(code):
    # The numbers in these checks are those of 64-bit pointers; the code itself is the same for 32 bits (WebAssembly).
    code, count = LAYOUT.subn(r'NEMI_FDG_LAYOUT(\1);', code)
    if not count:
        sys.exit("no layout checks found in the generated C: has the compiler changed?")
    head = (
        "// Made by tools/fledge/generate.py from engine/fledge. Do not edit.\n"
        "#if __SIZEOF_POINTER__ == 8\n"
        '#define NEMI_FDG_LAYOUT(x) _Static_assert(x, "layout")\n'
        "#else\n"
        '#define NEMI_FDG_LAYOUT(x) _Static_assert(1, "layout")\n'
        "#endif\n"
        "// 32-bit ARM and x86, where only Clang has integers of this size.\n"
        "#ifndef __SIZEOF_INT128__\n"
        "#define __int128 _BitInt(128)\n"
        "#endif\n"
    )
    return head + code


def make(compiler, folder):
    fledge(compiler, "fetch", "--locked")
    fledge(compiler, "build", "--release", "--lib", "static", "nemi_fdg.fdg",
           "-o", folder / "libnemi_fdg.a", "--emit-c", folder / "nemi_fdg.c")
    version = subprocess.run([compiler, "--version"], capture_output=True, text=True, check=True).stdout
    return {
        "nemi_fdg.c": portable(without_local_paths((folder / "nemi_fdg.c").read_text(encoding="utf-8"))),
        "nemi_fdg.h": (folder / "nemi_fdg.h").read_text(encoding="utf-8"),
        "VERSION": version,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--check", action="store_true")
    check = parser.parse_args().check
    compiler = shutil.which(os.environ.get("FLEDGE") or "fledge")
    if not compiler:
        sys.exit("no Fledge compiler: put `fledge` on PATH or set FLEDGE (https://github.com/chromealex/fledge)")
    with tempfile.TemporaryDirectory() as folder:
        files = make(compiler, Path(folder))
    old = {name: (OUT / name).read_text(encoding="utf-8") if (OUT / name).is_file() else "" for name in files}
    if check:
        if old["VERSION"] != files["VERSION"]:
            sys.exit(f"these files were made by {old['VERSION'].strip()}, this is {files['VERSION'].strip()}")
        stale = [name for name in files if old[name] != files[name]]
        if stale:
            sys.exit(f"not up to date: {', '.join(stale)}; run tools/fledge/generate.py")
        print("engine/fledge/generated is up to date")
        return
    OUT.mkdir(exist_ok=True)
    for name, text in files.items():
        (OUT / name).write_text(text, encoding="utf-8", newline="\n")
    print("wrote " + ", ".join(sorted(files)))


if __name__ == "__main__":
    main()
