#!/usr/bin/env python3
"""Compiles the shaders of engine/render/shaders to the GLSL and MSL that the engine gives to its graphics backends.

    python3 tools/fledge/shaders.py            write engine/render/shaders/generated
    python3 tools/fledge/shaders.py --check    fail if the files there are not what the sources give

Every .fdg file there with entry points becomes a header: name.fdg gives nemi::render::name::kVertex, kFragment and kMetal
for a gfx::ShaderDesc. Like the C of tools/fledge/generate.py the headers are committed, so building needs no compiler.

Fledge counts resources in the order of the parameters. The engine binds by slot (engine/gfx/Gfx.h), so this script gives
each uniform and each texture a slot: in the order in which their names first appear, in the vertex shader and then in the
fragment shader. The same name in both is the same slot. A sampler has the slot of the texture it is used with.
Clip space stays that of the engine: its matrices are made for the backend, so what Fledge adds for OpenGL is taken out.
"""
import argparse
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT / "engine/render/shaders"
OUT = SOURCE / "generated"
CLIP = "    gl_Position.yz = vec2(-gl_Position.y, gl_Position.z * 2.0 - gl_Position.w);\n"


def compiled(compiler, file, target, hdr):
    run = subprocess.run([compiler, "shader", file.name, "--target", target, *(["--feature", "hdr"] if hdr else [])],
                         cwd=SOURCE, capture_output=True, text=True)
    if run.returncode or run.stdout.startswith("{"):
        sys.exit(f"fledge shader {file.name} --target {target} failed:\n{run.stdout}{run.stderr}")
    return run.stdout


def replace_once(text, old, new):
    if text.count(old) != 1:
        sys.exit(f"{old.strip()!r} is {text.count(old)} times in the generated code, not once: has the compiler changed?")
    return text.replace(old, new)


class Slots:
    def __init__(self):
        self.uniforms, self.textures, self.samplers = {}, {}, {}


def glsl(text, slots):
    """The bodies of the vertex and the fragment shader, without the lines that the backends add."""
    stages = {}
    for part in re.split(r"^#version 300 es\n", text, flags=re.M)[1:]:
        entry, stage = re.match(r"// fledge entry (\w+) (\w+)", part).groups()
        body = part.split("precision highp int;\n", 1)[1].strip("\n") + "\n"
        for name, block in re.findall(rf"^// buffer binding \d+ \({entry}_(\w+)\): (\w+)$", part, re.M):
            slot = slots.uniforms.setdefault(name, len(slots.uniforms))
            # Both stages of a program must have the same block: its name and those of what is in it.
            found = re.search(rf"uniform {block} \{{ \w+ (\w+); \}};", body)
            if not found:
                sys.exit(f"{entry}: no block {block}")
            body = re.sub(rf"\b{found[1]}\b", f"u{slot}", replace_once(body, f"uniform {block} {{", f"uniform U{slot} {{"))
        for name, sampler, both in re.findall(
                rf"^// texture binding \d+ \({entry}_(\w+)\)(?: \+ sampler binding \d+ \({entry}_(\w+)\))?: (\w+)$", part, re.M):
            slot = slots.textures.setdefault(name, len(slots.textures))
            if sampler:
                slots.samplers.setdefault(sampler, slot)
            body = re.sub(rf"\b{both}\b", f"tex{slot}", body)
        if "_group_0_binding" in re.sub(r"_group_0_binding_\d+_[vf]s\b", "", body) or re.search(r"uniform (?!U\d|highp)", body):
            sys.exit(f"{entry}: a resource without a slot")
        if stage == "vertex":
            body = replace_once(body, CLIP, "")
        if stage in stages:
            sys.exit(f"{entry}: a second {stage} shader in one file")
        stages[stage] = body
    if set(stages) != {"vertex", "fragment"}:
        sys.exit("a file needs one vertex and one fragment shader")
    return stages["vertex"], stages["fragment"]


def msl(text, slots):
    def slot(names, name):
        name = name if name in names else name.rstrip("_")
        if name not in names:
            sys.exit(f"{name}: a resource that the GLSL does not have")
        return names[name]

    text = re.sub(r"(\w+) \[\[buffer\(\d+\)\]\]", lambda m: f"{m[1]} [[buffer({1 + slot(slots.uniforms, m[1])})]]", text)
    text = re.sub(r"(\w+) \[\[texture\(\d+\)\]\]", lambda m: f"{m[1]} [[texture({slot(slots.textures, m[1])})]]", text)
    text = re.sub(r"(\w+) \[\[sampler\(\d+\)\]\]", lambda m: f"{m[1]} [[sampler({slot(slots.samplers, m[1])})]]", text)
    return text.split("using namespace metal;\n", 1)[1].strip("\n") + "\n"


def tidy(text):
    """Without what is left of an `if` on a constant."""
    text = re.sub(r"^ *if \(false\) \{\n *\}\n", "", text, flags=re.M)
    return re.sub(r"\n{3,}", "\n\n", text)


def used(text):
    """Without the functions and structs that nothing uses: each stage has those of the whole file."""
    item = re.compile(r"^(?:struct (\w+) \{|(?!layout|vertex|fragment)\w[\w ()]*?\b(\w+)\([^;{]*\) \{)\n.*?^\};?\n\n?", re.M | re.S)
    while True:
        for found in item.finditer(text):
            name = found[1] or found[2]
            if name != "main" and len(re.findall(rf"\b{name}\b", text)) == len(re.findall(rf"\b{name}\b", found[0])):
                text = text[:found.start()] + text[found.end():]
                break
        else:
            return text


def literal(text):
    """A C++ literal. MSVC takes at most 16380 bytes in one, but joins those that follow each other."""
    parts = [""]
    for line in text.splitlines(keepends=True):
        if len(parts[-1]) + len(line) > 12000:
            parts.append("")
        parts[-1] += line
    return "\n".join(f'R"({part})"' for part in parts)


def both(plain, hdr):
    return plain if plain == hdr else f"#if NEMI_HDR\n{hdr}#else\n{plain}#endif\n"


def header(compiler, file):
    variants = []
    for hdr in (False, True):
        slots = Slots()
        vertex, fragment = glsl(compiled(compiler, file, "webgl2", hdr), slots)
        variants.append([used(tidy(t)) for t in (vertex, fragment, msl(compiled(compiler, file, "msl", hdr), slots))])
    vertex, fragment, metal = (literal("\n" + both(*pair)) for pair in zip(*variants))
    return f"""// Made by tools/fledge/shaders.py from {file.name}. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::{file.stem} {{

inline constexpr const char* kVertex = {vertex};

inline constexpr const char* kFragment = {fragment};

inline constexpr const char* kMetal = NEMI_MSL_SOURCE({metal});

}} // namespace nemi::render::{file.stem}
"""


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--check", action="store_true")
    check = parser.parse_args().check
    compiler = shutil.which(os.environ.get("FLEDGE") or "fledge")
    if not compiler:
        sys.exit("no Fledge compiler: put `fledge` on PATH or set FLEDGE (https://github.com/chromealex/fledge)")
    files = {f"{file.stem}.h": header(compiler, file) for file in sorted(SOURCE.glob("*.fdg"))
             if re.search(r"^@fragment\b", file.read_text(encoding="utf-8"), re.M)}
    there = {path.name: path.read_text(encoding="utf-8") for path in OUT.glob("*.h")}
    if check:
        stale = sorted(name for name in files.keys() | there.keys() if files.get(name) != there.get(name))
        if stale:
            sys.exit(f"not up to date: {', '.join(stale)}; run tools/fledge/shaders.py")
        print("engine/render/shaders/generated is up to date")
        return
    OUT.mkdir(exist_ok=True)
    for name in there.keys() - files.keys():
        (OUT / name).unlink()
    for name, text in files.items():
        (OUT / name).write_text(text, encoding="utf-8", newline="\n")
    print("wrote " + ", ".join(files))


if __name__ == "__main__":
    main()
