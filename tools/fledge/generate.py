#!/usr/bin/env python3
"""Compiles the Fledge libraries of the engine, the editor, nemibuild and Bunker Wars to the C files and headers that the build uses.

    python3 tools/fledge/generate.py                   write the folders `generated` of all
    python3 tools/fledge/generate.py nemi_editor_fdg   only that of one library
    python3 tools/fledge/generate.py --raise           the same with another compiler than the last time
    python3 tools/fledge/generate.py --check           fail if the files there are not what the sources give

Set FLEDGE_GENERATE_SERIAL=1 to run one compiler at a time on a small build volume.
The C is committed, so that building the engine needs no Fledge compiler and works with the compiler of every
platform. This script needs one: `fledge` on PATH, or FLEDGE=<path>. `VERSION` there names the commit
of the compiler that made the files; another one may write other C, so the script asks for the same, unless --raise says that this is meant.
"""
import argparse
import concurrent.futures
import difflib
import errno
from contextlib import contextmanager
import itertools
import json
import multiprocessing
import os
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import units

ROOT = Path(__file__).resolve().parents[2]
LIBRARIES = {
    "nemi_fdg": ROOT / "engine/fledge",
    "nemi_game_fdg": ROOT / "engine/fledge",
    "nemi_editor_fdg": ROOT / "apps/editor/fledge",
    "nemi_build_fdg": ROOT / "tools/nemibuild/fledge",
    "nemi_gfx_fdg": ROOT / "engine/gfx/fledge",
    "nemi_cpu_fdg": ROOT / "engine/gfx/cpu/fledge",
    "nemi_gl_fdg": ROOT / "engine/gfx/gl/fledge",
    "nemi_webgpu_fdg": ROOT / "engine/gfx/webgpu/fledge",
    "nemi_d3d_fdg": ROOT / "engine/gfx/d3d/fledge",
    "nemi_metal_fdg": ROOT / "engine/gfx/metal/fledge",
    "nemi_web_fdg": ROOT / "engine/platform/web/fledge",
    "nemi_apple_fdg": ROOT / "engine/platform/apple/fledge",
    "nemi_system_fdg": ROOT / "engine/system/fledge",
    "nemi_codecs_fdg": ROOT / "engine/video/windows/fledge",
    "nemi_menus_fdg": ROOT / "engine/ui/fledge",
    "nemi_bunker_wars_fdg": ROOT / "games/bunker-wars/fledge",
    "nemi_anatomy_fdg": ROOT / "demos/anatomy-fps-spas/fledge",
    "nemi_demos_fdg": ROOT / "demos/shared/fledge",
    "nemi_wreck_fdg": ROOT / "examples/destruction/fledge",
    "nemi_shader_tool_fdg": ROOT / "tools/webgpu/fledge",
    "nemi_tools_fdg": ROOT / "tools/programs/fledge",
}
# A library that uses the modules of another one lies in the folder of that one; its C goes to the folder of its C++ side.
OWNERS = {**LIBRARIES, "nemi_game_fdg": ROOT / "engine/game/fledge"}
# Libraries with the numbers of the simulation as a type of their own: fixed point, or doubles with this feature and macro of C.
BY_NUMBERS = {"nemi_game_fdg": ("float", "NEMI_NUMERIC_FLOAT")}
# Vulkan of Fledge's std has handles that are pointers, which are too small on 32 bits; WebAssembly and phones cannot run programs.
# Direct3D and the codecs of Windows are only in programs for 64-bit Windows, Metal on 64-bit Apple devices.
ONLY_64_BITS = {"nemi_gfx_fdg", "nemi_d3d_fdg", "nemi_codecs_fdg", "nemi_build_fdg", "nemi_metal_fdg", "nemi_apple_fdg", "nemi_shader_tool_fdg",
                "nemi_tools_fdg"}
# The compiler takes the frameworks of Apple only for a target of Apple; the C is the same for a Mac and a phone.
FOR_APPLE = {"nemi_metal_fdg", "nemi_apple_fdg"}
# A page in a browser alone has it, with functions in JavaScript.
FOR_WEB = {"nemi_webgpu_fdg", "nemi_web_fdg"}
# Libraries that are compiled in units (units.py): one file of the engine's code took one core five minutes.
IN_UNITS = {"nemi_fdg"}
# C that a library calls, and how its names start: a part of the file of the library, so whoever compiles that one file has it too, and
# the compiler can inline it.
WITH_C = {name: ("engine/fledge/gpu.c", "nemi_gpu_") for name in ("nemi_fdg", "nemi_game_fdg")}
LAYOUT = re.compile(r'^_Static_assert\((.*), "layout"\);$', re.M)
VALUES = re.compile(r"^static ((?:S_\w+|u?int(?:8|32|64)_t|double|float) f_\w+\()", re.M)
QUICK = re.compile(r"^(\s*)if \((.*\btn_fits\(.*)\) \{$", re.M)
FILES = re.compile(r'(const char tn_prog_files\[\] = \{)([ 0-9,]*)(\};)')


def fledge(source, compiler, *args, **env):
    env = {**os.environ, **{name: str(value) for name, value in env.items()}}
    run = subprocess.run([compiler, *map(str, args)], cwd=source, env=env, capture_output=True, text=True)
    answer = run.stdout.strip().splitlines()
    if run.returncode or (answer and not json.loads(answer[-1]).get("ok")):
        sys.exit(f"fledge {args[0]} failed:\n{run.stdout}{run.stderr}")


def shared_vectors(header):
    """vec2, vec3 and vec4 belong to the language, so all libraries write the same type of them: only the first one counts."""
    return re.sub(r"^typedef struct (vec[234]) .*$", r"#ifndef FLEDGE_\1\n#define FLEDGE_\1\n\g<0>\n#endif", header, flags=re.M)


def with_sizes(code):
    """Memory functions of C that Fledge code declares with `long` for a size, which is no size_t on 32 bits: WebAssembly stops at a call
    of a function with another type than it has."""
    return re.sub(r"^extern (?:void|void \*|(int32_t)) (x_mem(?:cpy|move|cmp))\(void \*, void \*, u?int64_t\)",
                  lambda m: f"extern {m[1] or 'void *'} {m[2]}(void *, void *, size_t)", code, flags=re.M)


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
    if not count and len(code) > 1_000_000:  # a small library may have no such loop
        sys.exit("no loops without checks found in the generated C: has the compiler changed?")
    return code


def with_inlined_values(code):
    """GCC inlines a function that is not marked only if it is tiny, and a vector or a matrix that a call gives back goes through
    memory. Marked as in C++, code with vectors takes about two thirds of the time, and code with numbers a tenth less. The library does
    not grow by it. Clang does this without the mark."""
    return VALUES.sub(r"static inline \1", code)


def with_c(code, file, start, source):
    """The declarations of the C functions make place for the C file, which defines them under the names of the declarations."""
    declared = re.compile(rf"^extern [^\n]* x_{start}\w+\([^\n]*__asm__[^\n]*;\n", re.M)
    first = declared.search(code)
    before = code[:first.start()] if first else ""
    if not first or len(re.findall(r"^\s*#\s*if", before, re.M)) != len(re.findall(r"^\s*#\s*endif", before, re.M)):
        sys.exit(f"no place for {file} found in the generated C: has the compiler changed?")
    path = Path(os.path.relpath(ROOT / file, source / "generated")).as_posix()
    return code[:first.start()] + f'#define NEMI_FLEDGE_PART\n#include "{path}"\n' + declared.sub("", code[first.start():])


def stub_tools(folder):
    """What the compiler starts after it has written the C: tools that make empty files. Only the C is wanted, and to compile it
    takes minutes. The folder is the WASI SDK, its `bin` the tools for this computer."""
    clang = folder / "sdk/bin/clang"
    clang.parent.mkdir(parents=True)
    (folder / "sdk/share/wasi-sysroot").mkdir(parents=True)
    clang.write_text('#!/bin/sh\n[ "$1" = --version ] && echo "clang version 0"\n'
                     'while [ $# -gt 0 ]; do [ "$1" = -o ] && : >"$2"; shift; done\n')
    clang.chmod(0o755)
    for tool in ("clang++", "llvm-ar", "llvm-ranlib", "wasm-ld", "ar", "ranlib", "ld", "libtool", "lipo", "nm", "objcopy", "strip"):
        shutil.copy(clang, clang.parent / tool)
    # on a Mac it finds the others and the SDK
    xcrun = clang.parent / "xcrun"
    xcrun.write_text('#!/bin/sh\nfor last; do :; done\n[ "$last" = --show-sdk-path ] && echo "${0%/*}/.." && exit\necho "${0%/*}/$last"\n')
    xcrun.chmod(0o755)
    return clang.parent.parent


def differences(a, b):
    """The opcodes of difflib for two files of C that are nearly the same: first by functions, then by lines in those that
    differ. By lines alone it takes minutes."""
    def parts(lines):
        starts = [0] + [i for i, line in enumerate(lines) if i and line.startswith("static ") and line.endswith("{")]
        return list(zip(starts, starts[1:] + [len(lines)]))

    parts_a, parts_b = parts(a), parts(b)
    texts = (["\n".join(lines[i:j]) for i, j in found] for lines, found in ((a, parts_a), (b, parts_b)))
    for kind, i, j, k, m in difflib.SequenceMatcher(None, *texts, autojunk=False).get_opcodes():
        # a run of functions as lines; `parts` cover all lines without gaps
        from_a, from_b = (found[n][0] if n < len(found) else len(lines) for found, n, lines in ((parts_a, i, a), (parts_b, k, b)))
        to_a = parts_a[j - 1][1] if j > i else from_a
        to_b = parts_b[m - 1][1] if m > k else from_b
        if kind == "equal":
            yield kind, from_a, to_a, from_b, to_b
            continue
        for inner, o, p, q, r in difflib.SequenceMatcher(None, a[from_a:to_a], b[from_b:to_b]).get_opcodes():
            yield inner, from_a + o, from_a + p, from_b + q, from_b + r


def without_glue(name, narrow):
    """The C for 32 bits without the functions for JavaScript, the last thing in it."""
    narrow, glue, _ = narrow.partition(f"\n/* functions of {name} for JavaScript")
    if not glue:
        sys.exit("no functions for JavaScript found in the 32-bit C: has the compiler changed?")
    return narrow


def portable(wide, narrow, made_by):
    """One file for both sizes of a pointer. The compiler writes the sizes of array items as numbers, so the C for 64 bits
    corrupts arrays of texts, arrays and structs on 32 bits (WebAssembly, 32-bit ARM). Where the two differ, both stay."""
    wide = wide.splitlines()
    # the numbers of the layout checks are those of WebAssembly, and other 32-bit processors align otherwise
    lines = narrow.splitlines()
    narrow = [line for line in lines if not LAYOUT.match(line)]
    if len(narrow) < len(lines) and not any(LAYOUT.match(line) for line in wide):  # a library without structs has none
        sys.exit("no layout checks found in the generated C: has the compiler changed?")
    out = [
        f"// Made by {made_by}. Do not edit.",
        "// 32-bit ARM and x86, where only Clang has integers of this size.",
        "#ifndef __SIZEOF_INT128__",
        "#define __int128 _BitInt(128)",
        "#endif",
        "// Android has no ucontext functions. Only coroutines on 32 bits call them, and code of the engine starts none.",
        "#if defined(__ANDROID__) && !defined(__LP64__)",
        "#define getcontext(c) abort()",
        "#define makecontext(...) abort()",
        "#define swapcontext(a, b) abort()",
        "#endif",
    ]
    for kind, a, b, c, d in differences(wide, narrow):
        if kind == "equal":
            out += wide[a:b]
            continue
        if any(line.endswith("\\") for line in wide[max(a - 1, 0):b] + narrow[max(c - 1, 0):d]):
            sys.exit("a macro differs between the sizes of a pointer: tools/fledge/generate.py cannot join the two")
        out += ["#if __SIZEOF_POINTER__ == 8", *wide[a:b]]
        out += ["#else", *narrow[c:d]] if d > c else []
        out += ["#endif"]
    return "\n".join(out) + "\n"


def by_numbers(fixed, floating, macro):
    """One file of C for both kinds of numbers: whole functions stay twice where they differ, and an `#if` of portable() is never cut."""
    def parts(code):
        out, depth = [[]], 0
        for line in code.splitlines():
            if depth == 0 and line.startswith("static ") and line.endswith("{"):
                out.append([])
            out[-1].append(line)
            if directive := re.match(r"\s*#\s*(if|endif)", line):
                depth += 1 if directive[1] == "if" else -1
        # the temporaries of a function are counted through the whole library
        return [re.sub(r"\bt\d+\b", lambda m, names=names: names.setdefault(m[0], f"t{len(names)}"), text, count=0)
                if text.startswith("static ") else text for text in map("\n".join, out) for names in [{}]]

    a, b = parts(fixed), parts(floating)
    out = []
    for kind, i, j, k, m in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        if kind == "equal":
            out += a[i:j]
            continue
        out += [f"#if !{macro}", *a[i:j], "#else", *b[k:m], "#endif"]
    return "\n".join(out) + "\n"


def with_calls_in_callbacks(code):
    """The library lets go what the call before the last one gave when the host calls it again, but only outside of calls. In a callback of
    Objective-C, such as a method of a plugin that sends an event, the arena is that of the callback, and what the compiler's runtime then ends is not
    what it thinks: the next call ends a pool of objects that is gone. So a call in a callback is one within a call."""
    for old in ("if (top && tn_lib_depth == 0 && !tn_guard", "if (TN_LIKELY(tn_lib_ready && !tn_lib_check && tn_lib_depth == 0 && !tn_guard"):
        if code.count(old) != 1:
            sys.exit("no start of a call found in the generated C: has the compiler changed?")
        code = code.replace(old, old.replace("tn_lib_depth == 0", "!tn_cb_top && tn_lib_depth == 0"))
    return code


def wide_only(code, made_by):
    return f"// Made by {made_by}. Do not edit.\n#if __SIZEOF_POINTER__ == 8\n{code}#endif\n"


def ordered(workers, function, inputs):
    if os.environ.get("FLEDGE_GENERATE_SERIAL") == "1":
        return list(map(function, inputs))
    with ThreadPoolExecutor(workers) as pool:
        return list(pool.map(function, inputs))


@contextmanager
def scratch(parent=None):
    work = tempfile.TemporaryDirectory(prefix=".nemi-generate-", dir=parent)
    folder = Path(work.name)
    try:
        yield folder
    finally:
        try:
            work.cleanup()
        except OSError as error:
            # Finder can recreate its index between the directory scan and
            # rmdir on a removable volume. Never hide a leftover build input
            # or an exception raised by the compiler inside this context.
            if error.errno != errno.ENOTEMPTY or [p.name for p in folder.iterdir()] != [".DS_Store"]:
                raise


def make(name, compiler, folder, made_by=""):
    if name in BY_NUMBERS:
        feature, macro = BY_NUMBERS[name]

        def variant(features):
            # Release the compiler output of each mode as soon as its text
            # has been read. The combined library needs only the two texts.
            with scratch(folder) as work:
                return make_one(name, compiler, work, made_by, features)

        fixed, floating = ordered(2, variant, [[], ["--feature", feature]])
        if fixed[f"{name}.h"] != floating[f"{name}.h"]:
            sys.exit(f"the exports of {name} depend on the kind of numbers")
        return {**fixed, f"{name}.c": by_numbers(fixed[f"{name}.c"], floating[f"{name}.c"], macro)}
    return make_one(name, compiler, folder, made_by, [])


def make_one(name, compiler, folder, made_by, features):
    source = LIBRARIES[name]
    if name == "nemi_game_fdg":
        # Native content callbacks are synchronous and borrowed for one call.
        # Avoid emitting task capture descriptors for the whole match graph.
        features = [*features, "--feature", "serial_cell_loads"]
    made_by = made_by or f"tools/fledge/generate.py from {source.relative_to(ROOT).as_posix()}"
    if (source / "fledge.lock").is_file():
        fledge(source, compiler, "fetch", "--locked")
    if name in FOR_WEB:
        return for_web(name, source, compiler, folder, made_by)
    tools = stub_tools(folder)
    small = folder / "32"
    small.mkdir()
    target = ["--target", "aarch64-apple-ios"] if name in FOR_APPLE else []
    def native():
        # This compiler only stages C. Keep stub objects out of the system cache.
        # Fledge keys its precompiled header by the path of the compiler. If
        # writing repeated headers filled the volume, the compiler has since
        # released its unit files. Retry once with the same private SDK and
        # header. --emit-c always generates fresh C, including on a cache hit.
        for attempt in range(2):
            try:
                fledge(source, compiler, "build", "--release", *target, *features, "--lib", "static",
                       f"{name}.fdg", "-o", folder / f"lib{name}.a", "--emit-c", folder / f"{name}.c",
                       FLEDGE_CACHE=folder / "objects", PATH=f"{tools / 'bin'}{os.pathsep}{os.environ['PATH']}")
                return
            except SystemExit as error:
                # The stub shell reports ENOSPC in words when creating an
                # object. The compiler reports errno when writing a C unit.
                reason = str(error)
                exhausted = "os error 28)" in reason or ("clang failed:" in reason and "No space left on device" in reason)
                if attempt or not exhausted or os.environ.get("FLEDGE_GENERATE_SERIAL") != "1":
                    raise
                print(f"{name}: temporary storage exhausted, retrying with the same compiler cache", file=sys.stderr)

    builds = [native]
    if name not in ONLY_64_BITS:
        builds.append(lambda: fledge(source, compiler, "build", "--target", "wasm32-browser", *features, "--lib", "static", f"{name}.fdg",
                                     "-o", small / f"lib{name}.a", "--emit-c", small / f"{name}.c", WASI_SDK_PATH=tools))
    ordered(2, lambda build: build(), builds)
    version = subprocess.run([compiler, "--version"], capture_output=True, text=True, check=True).stdout
    if name in ONLY_64_BITS:
        code = with_inlined_values(with_sizes(without_local_paths((folder / f"{name}.c").read_text(encoding="utf-8"))))
        code = wide_only(with_calls_in_callbacks(code) if name in FOR_APPLE else code, made_by)
    else:
        wide, narrow = (with_inlined_values(with_likely_loops(with_sizes(without_local_paths((folder / file).read_text(encoding="utf-8")))))
                        for file in (f"{name}.c", f"32/{name}.c"))
        narrow = without_glue(name, narrow)
        if not LAYOUT.search(wide):
            sys.exit("no layout checks found in the generated C: has the compiler changed?")
        if name == "nemi_fdg" and "static inline S_" not in wide:
            sys.exit("no functions with struct results found in the generated C: has the compiler changed?")
        if name in IN_UNITS:
            return in_units(name, source, wide, narrow, made_by, version, (folder / f"{name}.h").read_text(encoding="utf-8"))
        code = portable(wide, narrow, made_by)
    if name != "nemi_fdg":
        code = code.replace("tn_prog_files", f"{name}_files")  # a global name that all libraries would have
        code = re.sub(r"\b(_?)fledge_(cb|objc)_", rf"\1{name}_\2_", code)  # and those of Objective-C, which stand in assembly too
    if name in WITH_C:
        code = with_c(code, *WITH_C[name], OWNERS.get(name, source))
    return {
        f"{name}.c": code,
        f"{name}.h": shared_vectors((folder / f"{name}.h").read_text(encoding="utf-8")),
        "VERSION": version,
    }


def for_web(name, source, compiler, folder, made_by):
    fledge(source, compiler, "build", "--release", "--target", "wasm32-emscripten", "--lib", "static", f"{name}.fdg", "-o", folder / f"{name}.c")
    code, header, glue = ((folder / f"{name}.{end}").read_text(encoding="utf-8") for end in ("c", "h", "js"))
    version = subprocess.run([compiler, "--version"], capture_output=True, text=True, check=True).stdout
    return {f"{name}.c": f"// Made by {made_by}. Do not edit.\n{with_sizes(without_local_paths(code)).replace('tn_prog_files', f'{name}_files')}",
            f"{name}.h": shared_vectors(header), f"{name}.js": f"// Made by {made_by}. Do not edit.\n{glue}", "VERSION": version}


def in_units(name, source, wide, narrow, made_by, version, header):
    """A library in a unit of C for each area, a file `exports/<area>.fdg` each, and one with the state of the runtime that all share."""
    areas = {file.stem: re.findall(r"^@export\((\w+)\)", file.read_text(encoding="utf-8"), re.M) for file in sorted((source / "exports").glob("*.fdg"))}
    areas["base"] = re.findall(r"^@export\((\w+)\)", (source / f"{name}.fdg").read_text(encoding="utf-8"), re.M)
    with concurrent.futures.ProcessPoolExecutor(mp_context=multiprocessing.get_context("spawn")) as pool:  # the texts are long, and each part takes one core
        (start, wide, generic), (narrow_start, narrow, _) = pool.map(units.cut, (wide, narrow), (areas, areas))
        joined = dict(zip(wide, pool.map(portable, wide.values(), (narrow[area] for area in wide), itertools.repeat(made_by))))
    files = {f"{name}_start.h": portable(start, narrow_start, made_by)}
    for area, code in joined.items():
        if name in WITH_C and f" x_{WITH_C[name][1]}" in code:
            code = with_c(code, *WITH_C[name], OWNERS.get(name, source))
        head = "" if area else "#define TN_UNIT_RT // the state of the runtime and of the standard library is here\n#define FDG_HOME\n"
        files[f"{name}_{area}.c" if area else f"{name}.c"] = f'{head}#include "{name}_start.h"\n{code}'
    return {**files, f"{name}.h": shared_vectors(units.with_instances(header, generic)), "VERSION": version}


def same_types():
    """C++ of the editor includes the headers of several libraries, so a type may not have the same name in two. That of a game
    keeps the types of its library in a namespace."""
    names = [set(re.findall(r"^typedef struct (\w+) ", (folder / f"generated/{name}.h").read_text(encoding="utf-8"), re.M))
             for name, folder in OWNERS.items() if name != "nemi_bunker_wars_fdg"]
    for one, other in itertools.combinations(names, 2):
        if both := (one & other) - {"vec2", "vec3", "vec4", "fl_memory"}:
            sys.exit(f"two libraries export a type with this name: {', '.join(sorted(both))}; rename one")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("library", nargs="*", metavar="library", help=f"{' or '.join(LIBRARIES)}; without a name all")
    parser.add_argument("--check", action="store_true")
    parser.add_argument("--raise", action="store_true", dest="other")
    options = parser.parse_args()
    for name in options.library:
        if name not in LIBRARIES:
            parser.error(f"no library {name}")
    compiler = shutil.which(os.environ.get("FLEDGE") or "fledge")
    if not compiler:
        sys.exit("no Fledge compiler: put `fledge` on PATH or set FLEDGE (https://github.com/chromealex/fledge)")
    this = subprocess.run([compiler, "--version"], capture_output=True, text=True, check=True).stdout.strip()
    for library in options.library or LIBRARIES:
        version = OWNERS[library] / "generated/VERSION"
        if not options.other and version.is_file() and (last := version.read_text(encoding="utf-8").strip()) != this:
            sys.exit(f"{version.relative_to(ROOT).as_posix()} says {last}, this compiler is {this}: build that one, or add --raise")

    def made(library):
        with scratch() as folder:
            return make(library, compiler, folder)

    libraries = options.library or list(LIBRARIES)
    results = ordered(4, made, libraries)
    for library, files in zip(libraries, results):
        # Keep the checked-in C reproducible across compiler formatting changes.
        for name in files:
            if name.endswith((".c", ".h")):
                files[name] = re.sub(r"[ \t]+\n", "\n", files[name])
        out = OWNERS[library] / "generated"
        old = {name: (out / name).read_text(encoding="utf-8") if (out / name).is_file() else "" for name in files}
        if options.check:
            stale = [name for name in files if old[name] != files[name]] + [f.name for f in out.iterdir() if f.name not in files]
            if stale:
                sys.exit(f"not up to date: {', '.join(stale)}; run tools/fledge/generate.py")
            print(f"{library} is up to date")
            continue
        out.mkdir(exist_ok=True)
        for file in out.glob("*.c"):
            if file.name not in files:
                file.unlink()  # of an area that is gone
        for name, text in files.items():
            (out / name).write_text(text, encoding="utf-8", newline="\n")
        print("wrote " + ", ".join(sorted(files)))
    same_types()

if __name__ == "__main__":
    main()
