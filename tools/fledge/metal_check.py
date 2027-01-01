#!/usr/bin/env python3
"""Reads the Metal texts that come from Fledge with clang, where there is no Mac.

metal_stand_in.h stands in for <metal_stdlib>. This finds a name that is not there, a local that hides a texture, a wrong type or an
#if that cuts an `else if` in two; what Metal itself refuses for other reasons only a Mac shows.

    python3 tools/fledge/metal_check.py [--texts PROGRAM]

The shaders of engine/render/shaders/generated are read once as they are and once with each of their conditions. PROGRAM
(tests/render/fledge_metal_texts.cpp) writes the texts that the engine puts together at run time into a directory.
Without clang++ the answer is 77, which a test takes as skipped.
"""
import argparse
import collections
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
RENDER = ROOT / "engine/render/shaders/generated"
STAND_IN = Path(__file__).with_name("metal_stand_in.h")
NUMBERS = {"NEMI_INST": 1, "NEMI_Q": 2, "NEMI_GIQ": 2, "NEMI_SURFACES": 2, "NEMI_BONES": 20, "STUDIO_DEBUG_VIEW": 0, "NEMI_MACRO": 4,
           "NEMI_MACRO_SIDE": 0, "NEMI_MACRO_OWNER": 0, "NEMI_MACRO_KIND": 4, "NEMI_MACRO_OWNER_KIND": 4, "NEMI_TILE_PASS": 0, "NEMI_MACRO_ROWS": 241}
# These come from the compiler, or are not for Metal.
FIXED = {"GL_ES", "__METAL_VERSION__", "NEMI_VULKAN"}


def shaders():
    """The Metal texts of the shaders that draw. A text in parts (a program that shares functions) is not whole here."""
    for file in sorted(RENDER.glob("*.h")):
        found = re.findall(r'NEMI_MSL_SOURCE\((.*?\)\w*")\);\n', file.read_text(encoding="utf-8"), re.S)
        for i, source in enumerate(found):
            text = "".join(re.findall(r'R"\w*\((.*?)\)\w*"', source, re.S))
            if not re.search(r"^(?:vertex|fragment) ", text, re.M):
                continue
            head = "#define NEMI_HDR 1\nusing namespace metal;\n" + "".join(f"#define {name} {value}\n" for name, value in NUMBERS.items() if re.search(rf"\b{name}\b", text))
            yield f"{file.stem} {i + 1}", head + text
            for name in sorted(set(re.findall(r"defined\((\w+)\)", text)) - FIXED):
                yield f"{file.stem} {i + 1} with {name}", f"#define {name} 1\n" + head + text


def errors(clang, text, placed=False):
    """What clang says about a text. `float3(a, b)` is not C++: mk<float3>(a, b) of the stand-in counts the components.

    placed: the slots of the text are those that the engine binds, so Metal has to have them: 16 samplers, 31 buffers, 31 textures on phones."""
    if placed:
        for what, kind, most in (("sampler", "sampler", 16), ("texture", r"(?:texture|depth)\w+<[^<>]*>", 31), ("buffer", r"constant [\w:]+ ?[&*]", 31)):
            text = re.sub(rf"\b({kind}) (\w+) \[\[{what}\((\w+)\)\]\]", rf"nemi_slot<\1, \3, {most}>::type \2", text)
    text = re.sub(r"^#include <[^\n]*$", "", text, flags=re.M)
    text = re.sub(r"\b(float|int|uint|uchar|half|ushort|short)([234])\(", r"mk<\1\2>(", text)
    text = re.sub(r"\bNEMI_V([234])\(", r"mk<float\1>(", text)
    text = re.sub(r"\bbool([234])\(", r"mk<int\1>(", text).replace("as_type<", "as_type_<")
    done = subprocess.run([clang, "-std=c++17", "-fsyntax-only", "-w", "-include", str(STAND_IN), "-x", "c++", "-"], input=text, capture_output=True, text=True)
    return [line.replace("<stdin>:", "line ") for line in done.stderr.splitlines() if "error:" in line]


def main():
    options = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    options.add_argument("--texts", type=Path)
    options = options.parse_args()
    clang = shutil.which("clang++")
    if not clang:
        print("no clang++, nothing read")
        return 77
    texts = [(*one, False) for one in shaders()]
    if options.texts:
        with tempfile.TemporaryDirectory() as there:
            subprocess.run([options.texts, there], check=True)
            written = [(file.stem, file.read_text(encoding="utf-8"), True) for file in sorted(Path(there).glob("*.metal"))]
        if not written:
            sys.exit(f"{options.texts} wrote no texts")
        texts += written
    if not texts:
        sys.exit("no Metal texts")
    kinds = collections.defaultdict(list)
    with ThreadPoolExecutor(min(4, os.cpu_count() or 1)) as pool:
        for (name, *_), found in zip(texts, pool.map(lambda item: errors(clang, *item[1:]), texts)):
            for line in found:
                kinds[line.split("error:", 1)[1].strip()].append(f"{name}, {line.split(' error:', 1)[0]}")
    for what, where in sorted(kinds.items(), key=lambda item: -len(item[1])):
        print(f"{what}\n    {where[0]}" + (f" and {len(where) - 1} more" if len(where) > 1 else ""))
    print(f"{len(texts)} Metal texts, {len(kinds)} kinds of errors")
    return bool(kinds)


if __name__ == "__main__":
    sys.exit(main())
