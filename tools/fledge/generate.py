#!/usr/bin/env python3
"""Compiles engine/fledge to the C file and the header that the engine build uses.

    python3 tools/fledge/generate.py            write engine/fledge/generated
    python3 tools/fledge/generate.py --check    fail if the files there are not what the sources give

The C is committed, so that building the engine needs no Fledge compiler and works with the compiler of every
platform. This script needs one: `fledge` on PATH, or FLEDGE=<path>. engine/fledge/generated/VERSION names the commit
of the compiler that made the files; another one may write other C, so --check asks for the same.
"""
import argparse
import difflib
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
QUICK = re.compile(r"^(\s*)if \((.*\btn_fits\(.*)\) \{$", re.M)
FILES = re.compile(r'(const char tn_prog_files\[\] = \{)([ 0-9,]*)(\};)')


def fledge(compiler, *args, **env):
    env = {**os.environ, **{name: str(value) for name, value in env.items()}}
    run = subprocess.run([compiler, *map(str, args)], cwd=SOURCE, env=env, capture_output=True, text=True)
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


def with_likely_loops(code):
    """A loop has a copy without checks of indexes behind one long condition. GCC takes a chain of a dozen tests for one that
    hardly ever holds, and then makes no SIMD of the loop behind it. So the condition says that it holds."""
    code, count = QUICK.subn(r"\1if (__builtin_expect_with_probability(\2, 1, 1.0)) {", code)
    if not count:
        sys.exit("no loops without checks found in the generated C: has the compiler changed?")
    return code


def stub_sdk(folder):
    """What the compiler looks for before it writes C for 32-bit pointers. Only that C is wanted: nothing is built."""
    clang = folder / "sdk/bin/clang"
    clang.parent.mkdir(parents=True)
    (folder / "sdk/share/wasi-sysroot").mkdir(parents=True)
    clang.write_text('#!/bin/sh\nwhile [ $# -gt 0 ]; do [ "$1" = -o ] && : >"$2"; shift; done\n')
    clang.chmod(0o755)
    for tool in ("clang++", "llvm-ar", "llvm-ranlib", "wasm-ld"):
        shutil.copy(clang, clang.parent / tool)
    return clang.parent.parent


def portable(wide, narrow):
    """One file for both sizes of a pointer. The compiler writes the sizes of array items as numbers, so the C for 64 bits
    corrupts arrays of texts, arrays and structs on 32 bits (WebAssembly, 32-bit ARM). Where the two differ, both stay."""
    wide = wide.splitlines()
    narrow, glue, _ = narrow.partition("\n/* functions of nemi_fdg for JavaScript")  # the last thing in it
    if not glue:
        sys.exit("no functions for JavaScript found in the 32-bit C: has the compiler changed?")
    # the numbers of the layout checks are those of WebAssembly, and other 32-bit processors align otherwise
    narrow = [line for line in narrow.splitlines() if not LAYOUT.match(line)]
    if not any(LAYOUT.match(line) for line in wide):
        sys.exit("no layout checks found in the generated C: has the compiler changed?")
    out = [
        "// Made by tools/fledge/generate.py from engine/fledge. Do not edit.",
        "// 32-bit ARM and x86, where only Clang has integers of this size.",
        "#ifndef __SIZEOF_INT128__",
        "#define __int128 _BitInt(128)",
        "#endif",
    ]
    for kind, a, b, c, d in difflib.SequenceMatcher(None, wide, narrow).get_opcodes():
        if kind == "equal":
            out += wide[a:b]
            continue
        if any(line.endswith("\\") for line in wide[max(a - 1, 0):b] + narrow[max(c - 1, 0):d]):
            sys.exit("a macro differs between the sizes of a pointer: tools/fledge/generate.py cannot join the two")
        out += ["#if __SIZEOF_POINTER__ == 8", *wide[a:b]]
        out += ["#else", *narrow[c:d]] if d > c else []
        out += ["#endif"]
    return "\n".join(out) + "\n"


def make(compiler, folder):
    fledge(compiler, "fetch", "--locked")
    fledge(compiler, "build", "--target", "wasm32-browser", "--lib", "static", "nemi_fdg.fdg",
           "-o", folder / "libnemi_fdg32.a", "--emit-c", folder / "nemi_fdg32.c", WASI_SDK_PATH=stub_sdk(folder))
    fledge(compiler, "build", "--release", "--lib", "static", "nemi_fdg.fdg",
           "-o", folder / "libnemi_fdg.a", "--emit-c", folder / "nemi_fdg.c")
    version = subprocess.run([compiler, "--version"], capture_output=True, text=True, check=True).stdout
    wide, narrow = (with_likely_loops(without_local_paths((folder / name).read_text(encoding="utf-8")))
                    for name in ("nemi_fdg.c", "nemi_fdg32.c"))
    return {
        "nemi_fdg.c": portable(wide, narrow),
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
