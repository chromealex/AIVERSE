#!/usr/bin/env python3
"""Compiles the shaders of the engine in Fledge to the GLSL and MSL that it gives to its graphics backends.

    python3 tools/fledge/shaders.py            write engine/render/shaders/generated and engine/compute/shaders/generated
    python3 tools/fledge/shaders.py --check    fail if the files there are not what the sources give

Every .fdg file of engine/render/shaders that draws, or of engine/compute/shaders where a folder below engine/render needs it, becomes a header: name.fdg gives nemi::render::name::kVertex, kFragment and kMetal
for a gfx::ShaderDesc. Like the C of tools/fledge/generate.py the headers are committed, so building needs no compiler.

Fledge counts resources in the order of the parameters. The engine binds by slot (engine/gfx/Gfx.h), so this script gives
each uniform and each texture a slot: in the order of the parameters, first those of the vertex shader and then in the
fragment shader. The same name in both is the same slot. A sampler has the slot of the texture it is used with.
A file with several programs has a line `// shaders.py: program NAME = VERTEX FRAGMENT` or `... = VERTEX FRAGMENT: feature_a feature_b`
for each, and its header has nemi::render::name::NAME::kVertex, kFragment and kMetal.
Where a parameter has @slot(n), n is its slot: the shaders of a scene share those of Renderer3D::bindLitFrame. Then all of them need one.
A line `// shaders.py: switch FEATURE DEFINE` puts the text for the feature into the GLSL behind `#ifdef DEFINE`, for what only the host
knows (gfx::Device::setGlslPrelude). The MSL is made without it, or with it where the line ends with ` metal`.
A file with the line `// shaders.py: hole NAME` uses the function NAME of a file *_hole.fdg, and its text has only /*NAME*/ in that
function: the engine fills it in at run time (render::graph::fill).
A file with the line `// shaders.py: functions` has no entry points. Its header has the text of its functions, kGlsl and kMetal, for
the shaders that the engine writes at run time (texture_graph::gpu::metalSource and materializedGlsl put it in). Such a file can be in
both directories; its header is always in nemi::render.
A file with the line `// precision: medium` has mediump in its fragment shader, for phones where that is much faster.
Clip space stays that of the engine: its matrices are made for the backend, so what Fledge adds for OpenGL is taken out.

A file of engine/compute/shaders gives a function for each @compute entry point: name.fdg with `fn pair_forces` gives
nemi::compute::name::pairForces(exact), a compute::Kernel (engine/compute/shaders/Kernel.h). `exact` picks the variant made with
the feature `exact`: numbers of nemi::Fixed instead of floats. A file that begins with `// shaders.py: exact` has that variant
only. A line `// shaders.py: NAME = ENTRY: a b` adds the kernel NAME, the entry point compiled with the features a and b.
Storage buffers are bound from 0 in the order of the parameters,
the one uniform block at 8. Images to write and textures count apart, each from 0; in Metal the textures follow the images, that is
Kernel::textureSlot. A kernel has no sampler objects in Metal, so the name of a sampler says what it is: linear_clamp, nearest_clamp,
linear_repeat or nearest_repeat. Vulkan and OpenGL ES take the one of the texture.
"""
import argparse
import itertools
import os
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
RENDER = ROOT / "engine/render/shaders"
COMPUTE = ROOT / "engine/compute/shaders"
CLIP = r"^ *gl_Position\.yz = vec2\(-gl_Position\.y, gl_Position\.z \* 2\.0 - gl_Position\.w\);\n"


def compiled(compiler, file, target, *options):
    run = subprocess.run([compiler, "shader", file.name, "--target", target, *options], cwd=file.parent, capture_output=True, text=True)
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
        self.fixed = False # each parameter has its number


def glsl(text, slots, wanted=None):
    """The bodies of the vertex and the fragment shader, without the lines that the backends add. wanted: the names of both."""
    stages = {}
    for part in re.split(r"^#version 300 es\n", text, flags=re.M)[1:]:
        entry, stage = re.match(r"// fledge entry (\w+) (\w+)", part).groups()
        if wanted and entry not in wanted:
            continue
        body = part.split("precision highp int;\n", 1)[1].strip("\n") + "\n"
        # The engine draws instances from 0 on.
        body = body.replace("uniform uint naga_vs_first_instance;\n\n", "").replace("(uint(gl_InstanceID) + naga_vs_first_instance)", "uint(gl_InstanceID)")
        for number, name, block in re.findall(rf"^// buffer binding (\d+) \({entry}_(\w+)\): (\w+)$", part, re.M):
            slot = slots.uniforms.setdefault(name, int(number) if slots.fixed else len(slots.uniforms))
            # Both stages of a program must have the same block: its name and those of what is in it.
            found = re.search(rf"uniform {block} \{{ \w+ (\w+)(?:\[\d+\])?; \}};", body)
            if not found:
                sys.exit(f"{entry}: no block {block}")
            body = re.sub(rf"\b{found[1]}\b", f"u{slot}", replace_once(body, f"uniform {block} {{", f"uniform U{slot} {{"))
        # The compiler lists them as the code samples them; the numbers are those of the parameters.
        for number, name, sampler, both in sorted(re.findall(
                rf"^// texture binding (\d+) \({entry}_(\w+)\)(?: \+ sampler binding \d+ \({entry}_(\w+)\))?: (\w+)$", part, re.M),
                key=lambda found: int(found[0])):
            slot = slots.textures.setdefault(name, int(number) if slots.fixed else len(slots.textures))
            if sampler:
                slots.samplers.setdefault(sampler, slot)
            body = re.sub(rf"\b{both}\b", f"tex{slot}", body)
        if "_group_0_binding" in re.sub(r"_group_0_binding_\d+_[vf]s\b", "", body) or re.search(r"uniform (?!U\d|highp)", body):
            sys.exit(f"{entry}: a resource without a slot")
        if stage == "vertex":
            if not re.search(CLIP, body, re.M): # once for each return
                sys.exit(f"{entry}: no line for the clip space of OpenGL: has the compiler changed?")
            body = re.sub(CLIP, "", body, flags=re.M)
        if stage in stages:
            sys.exit(f"{entry}: a second {stage} shader in one file")
        stages[stage] = body
    if set(stages) != {"vertex", "fragment"}:
        sys.exit("a file needs one vertex and one fragment shader")
    return stages["vertex"], stages["fragment"]


def msl(text, slots, wanted=None):
    if wanted:
        for entry in re.findall(r"^(?:vertex|fragment) \w+ (\w+)\(", text, re.M):
            if entry not in wanted:
                text = re.sub(rf"^(?:vertex|fragment) \w+ {entry}\(.*?^\}}\n", "", text, flags=re.M | re.S)
        text = re.sub(rf"^(vertex \w+) {wanted[0]}\(", r"\1 vs_main(", re.sub(rf"^(fragment \w+) {wanted[1]}\(", r"\1 fs_main(", text, flags=re.M), flags=re.M)

    def slot(names, name):
        name = name if name in names else name.rstrip("_")
        if name not in names:
            sys.exit(f"{name}: a resource that the GLSL does not have")
        return names[name]

    if slots.fixed:
        text = re.sub(r"\[\[buffer\((\d+)\)\]\]", lambda m: f"[[buffer({1 + int(m[1])})]]", text)
        return text.split("using namespace metal;\n", 1)[1].strip("\n") + "\n"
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
    item = re.compile(r"^(?:struct (\w+) \{|(?!layout|vertex|fragment|kernel)\w[\w ()]*?\b(\w+)\([^;{]*\) \{)\n.*?^\};?\n\n?", re.M | re.S)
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


def comparing(text):
    """GLSL whose sun_map is a texture that compares: the function sun_compare of sun_shadow.fdg gives the depth as the level."""
    text = re.sub(r"\bsampler2D (sun_map\w*)", r"sampler2DShadow \1", text)
    slot = re.search(r"\(fs_main_sun_map\)|(tex0)", text)
    text = text.replace("uniform highp sampler2D tex0;", "uniform highp sampler2DShadow tex0;") if slot else text
    text = re.sub(r"textureLod\((sun_map\w*), vec2\((\w+)\), (\w+)\)", r"vec4(texture(\1, vec3(\2, \3)))", text)
    return text


def numbered(text):
    """GLSL whose variables have numbers that count in their function only, so a function is the same text in all variants."""
    parts = []
    for part in text.split("\n\n"):
        names, seen = {}, {}
        if re.match(r"(?!layout|struct|uniform)\w+ \w+\([^\n]*\{\n", part):
            for name in re.findall(r"(?<=[ (])(?:highp )?\w+ ([A-Za-z]\w*)(?=[,)\[;]| = )", part.replace("return ", "return;")):
                base = name.rstrip("_0123456789")
                if name not in names:
                    seen[base] = seen.get(base, 0) + 1
                    names[name] = f"{base}_{seen[base]}"
            part = re.sub(r"(?<![.\w])[A-Za-z]\w*", lambda m: names.get(m[0], m[0]), part)
        parts.append(part)
    return "\n\n".join(parts)


def condition(where, defines):
    """The #if for the variants `where`, each a tuple of bools, one for each name in `defines`."""
    if not defines:
        return bool(where)
    on, off = (condition({one[1:] for one in where if one[0] == value}, defines[1:]) for value in (True, False))
    if on == off:
        return on
    yes = "NEMI_HDR" if defines[0] == "NEMI_HDR" else f"defined({defines[0]})"
    parts = [mark if inside is True else f"{mark} && ({inside})" if "||" in inside else f"{mark} && {inside}"
             for mark, inside in ((yes, on), (f"!{yes}", off)) if inside is not False]
    return " || ".join(parts)


def joined(variants, defines):
    """One text of the texts for all variants: what is not in each of them stands behind an #if."""
    order = []
    split = {which: re.sub(r"^\};\n(?=\w)", "};\n\n", text, flags=re.M).strip("\n").split("\n\n") for which, text in variants.items()}
    for parts in split.values():
        at = 0
        for part in parts:
            if part in order[at:]:
                at = order.index(part, at) + 1
            elif part in order:
                sys.exit(f"variants have their parts in another order: {part[:80]}")
            else:
                order.insert(at, part)
                at += 1
    text, before = [], True
    for part in order:
        now = condition({which for which, parts in split.items() if part in parts}, defines)
        if now != before:
            text += ["#endif"] * (before is not True) + [f"#if {now}"] * (now is not True)
        text.append(part + "\n")
        before = now
    return "\n".join(text + ["#endif"] * (before is not True)) + "\n"


def medium(text):
    """A fragment shader in mediump. GLSL ES links a uniform block only if its members have the same precision in both stages."""
    for block in re.findall(r"uniform U\d+ \{ (\w+) ", text):
        members = re.search(rf"^struct {block} \{{\n(.*?)^\}};", text, re.M | re.S)[1]
        text = text.replace(members, re.sub(r"^ +", r"\g<0>highp ", members, flags=re.M))
    return "precision mediump float;\n\n" + text.replace("uniform highp sampler2D", "uniform mediump sampler2D")


def holes(text, source, names):
    """Without the lines in the functions `names`: the engine puts its own there. They use the parameters by name."""
    for name in names:
        wanted = re.sub(r": *\w+", "", re.search(rf"^fn {name}\((.*?)\) ->", source, re.M)[1]).split(", ")
        found = re.search(rf"^([^\n]*\b{name}\(([^\n]*)\) \{{\n)(.*?)^\}}\n", text, re.M | re.S)
        if not found:
            sys.exit(f"{name}: the compiler wrote this function into its caller")
        there = re.findall(r"(\w+)(?=,|$)", found[2])
        if there not in (wanted, [w for w in wanted if not w.endswith("_sampler")]):
            sys.exit(f"{name}: the compiler changed the names {wanted} to {there}")
        text = text.replace(found[0], f"{found[1]}    /*{name}*/\n}}\n")
    return text


def program(compiler, file, wanted, features):
    """The three texts of one program, as C++ constants."""
    variants, glsl_variants = [], ({}, {})
    source = file.read_text(encoding="utf-8")
    switches = re.findall(r"^// shaders\.py: switch (\w+) (\w+)( metal)?$", source, re.M)
    names = re.findall(r"^// shaders\.py: hole (\w+)$", source, re.M)
    low = re.search(r"^// precision: medium$", source, re.M)
    holed = "".join(f.read_text(encoding="utf-8") for f in file.parent.glob("*_hole.fdg")) if names else ""
    if switches:
        for which in itertools.product((False, True), repeat=1 + len(switches)):
            here = [name for name, on in zip(["hdr", *(name for name, _, _ in switches)], which) if on]
            slots = Slots()
            slots.fixed = "@slot(" in source
            texts = glsl(compiled(compiler, file, "webgl2", *(["--feature", ",".join(features + here)] if features + here else [])), slots, wanted)
            for text, found in zip(texts, glsl_variants):
                text = comparing(text) if "hardware_shadow" in here else text
                found[which] = numbered(used(tidy(text)))
    for hdr in ([], ["hdr"]):
        hdr = hdr + [name for name, _, metal in switches if metal]
        options = ["--feature", ",".join(features + hdr)] if features + hdr else []
        slots = Slots()
        slots.fixed = "@slot(" in source
        vertex, fragment = glsl(compiled(compiler, file, "webgl2", *options), slots, wanted)
        if low:
            fragment = medium(fragment)
        metal = msl(compiled(compiler, file, "msl", *options), slots, wanted)
        variants.append([used(tidy(vertex)), used(holes(tidy(fragment), holed, names)), used(holes(tidy(metal), holed, names))])
    vertex, fragment, metal = (both(*pair) for pair in zip(*variants))
    if switches:
        metal = joined({(False,): variants[0][2], (True,): variants[1][2]}, ["NEMI_HDR"])
        vertex, fragment = (joined(found, ["NEMI_HDR", *(define for _, define, _ in switches)]) for found in glsl_variants)
    vertex, fragment, metal = (literal("\n" + text) for text in (vertex, fragment, metal))
    return f"""inline constexpr const char* kVertex = {vertex};

inline constexpr const char* kFragment = {fragment};

inline constexpr const char* kMetal = NEMI_MSL_SOURCE({metal});
"""


def header(compiler, file):
    found = re.findall(r"^// shaders\.py: program (\w+) = (\w+) (\w+)(?:: (.+))?$", file.read_text(encoding="utf-8"), re.M)
    text = "\n".join(f"namespace {name} {{\n\n{program(compiler, file, (vertex, fragment), features.split())}\n}} // namespace {name}\n"
                     for name, vertex, fragment, features in found) or program(compiler, file, None, [])
    return f"""// Made by tools/fledge/shaders.py from {file.name}. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::{file.stem} {{

{text}
}} // namespace nemi::render::{file.stem}
"""


def parameters(text):
    """The names and types in `a, b: int, c: float`."""
    found, waiting = [], []
    for part in text.split(","):
        name, _, kind = part.partition(":")
        waiting.append(name.strip())
        if kind:
            found += [(name, kind.strip()) for name in waiting]
            waiting = []
    return found


def functions(compiler, file):
    """A header with the functions of a file. A shader that calls each of them twice keeps the compiler from writing them into their callers."""
    source = file.read_text(encoding="utf-8")
    make = {"float": "{}.x", "int": "int({}.x)", "u32": "u32({}.x)", "bool": "{}.x>0.5", "vec2": "{}.xy", "vec3": "{}.xyz", "vec4": "{}"}
    wide = {"float": "vec4({})", "int": "vec4(float({}))", "u32": "vec4(float({}))", "vec2": "vec4({}, 0.0, 0.0)", "vec3": "vec4({}, 0.0)", "vec4": "{}"}
    found = [(name, parameters(inside), result) for name, inside, result in re.findall(r"^fn (\w+)\((.*?)\) -> (\w+)", source, re.M)]
    lines = "".join(f"\tsum += {wide[result].format(f'{name}({chr(44).join(make[kind].format(at) for _, kind in inside)})')}\n"
                    for name, inside, result in found for at in ("first", "second"))
    source += ("\nstruct AllOut {\n\t@builtin(position) at: vec4\n\t@location(0) first: vec4\n\t@location(1) second: vec4\n}\n"
               "\n@vertex\nfn all_vertex(@location(0) first: vec4, @location(1) second: vec4) -> AllOut {\n"
               "\treturn AllOut { at: first, first: first, second: second }\n}\n"
               "\n@fragment\nfn all_fragment(all: AllOut) -> vec4 {\n"
               f"\tlet first = all.first\n\tlet second = all.second\n\tvar sum = vec4(0.0)\n{lines}\treturn sum\n}}\n")
    with tempfile.TemporaryDirectory() as folder:
        whole = Path(folder) / file.name
        whole.write_text(source, encoding="utf-8")
        texts = glsl(compiled(compiler, whole, "webgl2"), Slots())[1], msl(compiled(compiler, whole, "msl"), Slots())
    names = [name for name, _, _ in found]
    result = []
    for text in texts:
        # They are called from many places of long shaders: the Metal compiler decides what to inline.
        text = text.replace("inline __attribute__((always_inline)) ", "")
        there = list(re.finditer(r"^(?!layout|vertex|fragment)\w+ (\w+)\(([^\n]*)\) \{\n.*?^\}\n", text, re.M | re.S))
        for name, inside, _ in found:
            wanted = [parameter for parameter, _ in inside]
            # GLSL numbers a name that is there twice.
            if [re.findall(r"(\w+?)_?(?:_\d+)?(?=,|$)", given) for other, given in ((m[1], m[2]) for m in there) if other == name] != [wanted]:
                sys.exit(f"{name}: the compiler changed this function")
        extra = {m[1] for m in there} - {*names, "main"}
        if extra or re.search(r"^struct (?!all_|AllOut)", text, re.M):
            sys.exit(f"{file.name}: the compiler added {extra or 'a struct'}")
        result.append("\n".join(m[0] for m in there if m[1] in names))
    plain, metal = (literal("\n" + text) for text in result)
    return f"""// Made by tools/fledge/shaders.py from {file.name}. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::{file.stem} {{

inline constexpr const char* kGlsl = {plain};

inline constexpr const char* kMetal = NEMI_MSL_SOURCE({metal});

}} // namespace nemi::render::{file.stem}
"""


def kernel(compiler, file, entry, features):
    """The MSL and the GLSL of a compute shader, and the rest of what compute::Kernel has."""
    options = ["--entry", entry, *(["--feature", ",".join(features)] if features else [])]
    text = compiled(compiler, file, "glsl", *options)
    size = re.search(r"^layout\(local_size_x = (\d+), local_size_y = (\d+), local_size_z = 1\) in;$", text, re.M)
    if not size:
        sys.exit(f"{entry}: groups have two sizes")
    slots, uniforms, images, textures = {}, [], {}, {}
    found = re.findall(rf"^// texture binding (\d+) \({entry}_(\w+)\)(?: \+ sampler binding \d+ \({entry}_\w+\))?: (\w+)$", text, re.M)
    codes = {name: code for _, name, code in found}
    # Each has the slot of its place in the parameters, also where a variant does not use all of them.
    inside = re.search(rf"^fn {entry}\((.*)\) \{{$", file.read_text(encoding="utf-8"), re.M)[1]
    for name, kind in parameters(re.sub(r"@\w+(\([^)]*\))? ?", "", inside)):
        if not re.match(r"(texture|depth|image)\w*$", kind):
            continue
        of = images if kind.startswith("image") else textures
        of[name] = len(of)
        code = codes.get(name) or codes.get(name.rstrip("_"))
        if not code:
            continue
        line = re.search(rf"^layout\(binding = \d+(,\w+)?\) (.* {code};)$", text, re.M)
        # The layout of Vulkan: images at 0, textures at 4 and, after 8 of them, at 18.
        number = of[name] if line[1] else 4 + of[name] if of[name] < 8 else 10 + of[name]
        text = text.replace(line[0], f"layout(binding = {number}{line[1] or ''}) {line[2]}")
        text = re.sub(rf"\b{code}\b", f"t_{name}", text)
    draws = bool(images or textures)
    found = re.findall(rf"^// buffer binding (\d+) \({entry}_(\w+)\): (\w+)$", text, re.M)
    for _, name, block in sorted(found, key=lambda one: int(one[0])): # Fledge lists them in the order of first use
        line = re.search(rf"^layout\((std430|std140), binding = \d+\) (.*\b{block} \{{.* (\w+)(?:\[\d*\])?; \}};)$", text, re.M)
        if not line:
            sys.exit(f"{entry}: no block {block}")
        if line[1] == "std140":
            uniforms.append(name)
        slots[name] = 8 if line[1] == "std140" else len(slots) - len(uniforms)
        number = slots[name] if not draws else 16 if line[1] == "std140" else 12 + slots[name]
        text = text.replace(line[0], f"layout({line[1]}, binding = {number}) {line[2]}")
        text = re.sub(rf"\b{line[3]}\b", f"b_{name}", re.sub(rf"\b{block}\b", f"Block{slots[name]}", text))
    if len(uniforms) != 1 or len(slots) > (5 if draws else 9) or len(images) > 4 or len(textures) > 12 or "_group_0_binding" in text:
        sys.exit(f"{entry}: a kernel has one uniform block and up to 8 storage buffers, or 4 with up to 4 images and 12 textures")
    # GLSL has no atomic read, so Fledge writes atomicOr(x, 0u): that takes the item for itself, and loops over it get twice as
    # slow. A plain read of a 32-bit word is what the engine always used there.
    text = re.sub(r"\batomicOr\((b_\w+\[[^;]*\]|\w+\[\d+\]), 0u\);", r"\1;", text)
    group = "local_size_x = 64" if (size[1], size[2]) == ("64", "1") else f"local_size_x = {size[1]}, local_size_y = {size[2]}"
    # The device adds the version to a kernel with textures.
    glsl_text = f"{'' if draws else '#version 450' + chr(10)}layout({group}) in;\n" + text.split(size[0], 1)[1]

    def slot(names, name):
        return names[name if name in names else name.rstrip("_")]

    text = compiled(compiler, file, "msl", *options).split("using namespace metal;\n", 1)[1]
    text = without(entry, text, slots)
    text = re.sub(r"(\w+) \[\[buffer\(\d+\)\]\]", lambda m: f"{m[1]} [[buffer({slot(slots, m[1])})]]", text)
    places = images | {name: len(images) + place for name, place in textures.items()}
    text = re.sub(r"(\w+) \[\[texture\(\d+\)\]\]", lambda m: f"{m[1]} [[texture({slot(places, m[1])})]]", text)
    head, body = replace_once(text, f"kernel void {entry}(", "kernel void cs_main(").split("kernel void cs_main(", 1)
    for name in re.findall(r", sampler (\w+) \[\[sampler\(\d+\)\]\]", body):
        kind = re.fullmatch(r"(linear|nearest)_(clamp|repeat)", name)
        if not kind:
            sys.exit(f"{entry}: the name of the sampler {name} does not say what it is")
        body = re.sub(rf", sampler {name} \[\[sampler\(\d+\)\]\]", "", body)
        address = "clamp_to_edge" if kind[2] == "clamp" else "repeat"
        body = body.replace(") {\n", f") {{\n    constexpr sampler {name}(filter::{kind[1]}, mip_filter::{kind[1]}, address::{address});\n", 1)
    text = f"#include <metal_stdlib>\nusing namespace metal;\n{head}kernel void cs_main({body}"
    rest = [str(len(slots) - 1)]
    if draws or group != "local_size_x = 64":
        rest += [size[1], size[2], str(len(images)), str(len(textures))]
    return used(tidy(text)), used(tidy(glsl_text)), ", ".join(rest)


def without(entry, text, slots):
    """MSL without the buffers that this set of features leaves unread; the GLSL does not have them."""
    for name in re.findall(r"(\w+) \[\[buffer\(\d+\)\]\]", text):
        if name in slots or name.rstrip("_") in slots:
            continue
        text = re.sub(rf"((?:const )?device \w+\* {name}(?: \[\[buffer\(\d+\)\]\])?|(?<=[(, ]){name}), ", "", text)
        if re.search(rf"\b{name}\b", text):
            sys.exit(f"{entry}: the buffer {name} is in the MSL and not in the GLSL")
    return text


def every(files):
    """A header with all kernels, for the test that compiles each of them."""
    names = {file: re.findall(r"^inline Kernel (\w+)\((bool exact)?\)", text, re.M) for file, text in sorted(files.items()) if "\ninline Kernel " in text}
    lines = [f"        {{{chr(34)}{file} {name}{chr(34)}, {file}::{name}({'exact' if exact else ''})}},\n" for file in names for name, exact in names[file]]
    includes = "".join(f"#include {chr(34)}engine/compute/shaders/generated/{file}.h{chr(34)}\n" for file in names)
    return f"""// Made by tools/fledge/shaders.py. Do not edit. All kernels, for tests.
#pragma once
{includes}#include <vector>

namespace nemi::compute {{

struct NamedKernel {{
    const char* name;
    Kernel kernel;
}};

inline std::vector<NamedKernel> allKernels([[maybe_unused]] bool exact) {{
    return {{
{"".join(lines)}    }};
}}

}} // namespace nemi::compute
"""


def kernels(compiler, file):
    metal, glsl_parts = {}, {} # the functions and declarations of all kernels, each once

    def places(parts, text):
        pieces = [f"{piece}\n\n" for piece in text.strip("\n").split("\n\n")]
        return "{" + ", ".join(str(parts.setdefault(piece, len(parts))) for piece in pieces) + "}"

    functions, source = "", file.read_text(encoding="utf-8")
    for entry in re.findall(r"^@compute\b[^\n]*\nfn (\w+)\(", source, re.M):
        exact = kernel(compiler, file, entry, ["exact"])
        plain = exact if source.startswith("// shaders.py: exact\n") else kernel(compiler, file, entry, [])
        texts = [f"{{joined(kMetal, {places(metal, m)}),\n            joined(kGlsl, {places(glsl_parts, g)}), {count}}}" for m, g, count in (plain, exact)]
        name = re.sub(r"_(\w)", lambda m: m[1].upper(), entry)
        if plain == exact:
            functions += f"\ninline Kernel {name}() {{\n    return {texts[0]};\n}}\n"
        else:
            functions += f"\ninline Kernel {name}(bool exact) {{\n    if (exact)\n        return {texts[1]};\n    return {texts[0]};\n}}\n"
        for name, features in re.findall(rf"^// shaders\.py: (\w+) = {entry}: (.+)$", source, re.M):
            m, g, count = kernel(compiler, file, entry, features.split())
            text = f"{{joined(kMetal, {places(metal, m)}),\n            joined(kGlsl, {places(glsl_parts, g)}), {count}}}"
            name = re.sub(r"_(\w)", lambda m: m[1].upper(), name)
            functions += f"\ninline Kernel {name}() {{\n    return {text};\n}}\n"
    metal = ",\n".join(f"NEMI_MSL_SOURCE({literal(part)})" for part in metal)
    glsl_parts = ",\n".join(f"NEMI_COMPUTE_GLSL({literal(part)})" for part in glsl_parts)
    functions = f"\ninline constexpr const char* kMetal[] = {{\n{metal}}};\n\ninline constexpr const char* kGlsl[] = {{\n{glsl_parts}}};\n{functions}"
    return f"""// Made by tools/fledge/shaders.py from {file.name}. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::{file.stem} {{
{functions}
}} // namespace nemi::compute::{file.stem}
"""


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--check", action="store_true")
    check = parser.parse_args().check
    compiler = shutil.which(os.environ.get("FLEDGE") or "fledge")
    if not compiler:
        sys.exit("no Fledge compiler: put `fledge` on PATH or set FLEDGE (https://github.com/chromealex/fledge)")
    files, there = {}, {}
    with ThreadPoolExecutor() as pool:
        for source, entry, make in ((RENDER, "fragment", header), (COMPUTE, "fragment", header), (RENDER, "functions", functions), (COMPUTE, "functions", functions), (COMPUTE, "compute", kernels)):
            for path in (source / "generated").glob("*.h"):
                there[path] = path.read_text(encoding="utf-8")
            for file in sorted(source.glob("*.fdg")):
                if re.search(r"^// shaders\.py: functions$" if entry == "functions" else rf"^@{entry}\b", file.read_text(encoding="utf-8"), re.M):
                    files[source / "generated" / f"{file.stem}.h"] = pool.submit(make, compiler, file)
    files = {path: text.result() for path, text in files.items()}
    files[COMPUTE / "generated/all.h"] = every({path.stem: text for path, text in files.items() if COMPUTE in path.parents})
    if check:
        stale = sorted(path.relative_to(ROOT).as_posix() for path in files.keys() | there.keys() if files.get(path) != there.get(path))
        if stale:
            sys.exit(f"not up to date: {', '.join(stale)}; run tools/fledge/shaders.py")
        print("the shaders from Fledge are up to date")
        return
    for path in there.keys() - files.keys():
        path.unlink()
    for path, text in files.items():
        path.parent.mkdir(exist_ok=True)
        path.write_text(text, encoding="utf-8", newline="\n")
    print("wrote " + ", ".join(path.name for path in files))


if __name__ == "__main__":
    main()
