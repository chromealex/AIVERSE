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
A line `// shaders.py: open NAME = CONDITION` leaves a branch for the engine, which defines what is in CONDITION before the text: `if NAME() {`
on a function `fn NAME() -> bool { return true }` of the file becomes `#if CONDITION`. For programs with more switches than one can compile
in advance. Such a function has to be the whole condition of its `if`. A texture that only such branches read is declared only with them.
A line `// shaders.py: only OWNER.NAME = CONDITION` does this for a varying (OWNER is its struct), a vertex input (OWNER is the entry point; without
it the value is 0), an output of a fragment shader, its depth or a member of a uniform block, and `// shaders.py: size U3 = NAME` gives the array in that block the size that the engine defines;
`size U4 = 34 if CONDITION else 4` gives it one of two sizes.
In Metal the member of the struct is there only under it too, so what reads it has to stand in branches on the same condition.
A line `// shaders.py: table 8 = CONDITION: 0 1 | 41 | 24` makes a table of the textures and samplers of these slots under a condition: the fragment
shader of Metal then takes them from one argument buffer (buffer 8), where the texture of slot n has the number 2n and its sampler 2n+1. Between the bars
are those that only some variants have. /*table*/ is the place in it for textures of a shader graph, /*taken*/ that for
the variables that take them.
A line `// shaders.py: flat OWNER.NAME` gives all points of a triangle the value of one corner. `// shaders.py: stored U0 = CONDITION`: under it
Metal reads that array from a buffer without a size. `// shaders.py: fragment = CONDITION`: without it Metal has no fragment shader, for programs that
only write depth.
A line `// shaders.py: inline NAME` puts the function NAME into those that call it, with its parameters as variables of their names and /*NAME*/
after them: there the engine puts lines that change these variables. `inline NAME FEATURE`: only the programs with this feature have it.
A line `// shaders.py: number NAME = DEFINE` on a function `fn NAME() -> u32 { return 0 }` leaves a number for the engine, which defines DEFINE.
A line `// shaders.py: goes on`: after discard() a pixel goes on, for the pixels next to it need its values to know how fast theirs change:
which mip level they read, how rough a surface with fine normals is.
A line `// shaders.py: medium 1 2` reads the textures of these slots in mediump in the fragment shader of GLSL ES, which phones do faster.
A line `// shaders.py: place 29 = 25 if CONDITION` gives the texture of slot 29 the slot 25 under a condition.
A file with the line `// shaders.py: hole NAME` uses the function NAME of a file *_hole.fdg or of one that it uses, and its text has only
/*NAME*/ in that function: the engine fills it in at run time (render::graph::fill). `hole NAME: OTHER` also keeps the function OTHER for it.
A line `// shaders.py: precise NAME ...` keeps Metal from changing the order of calculations, and gives the functions NAME, which return the
quotient of their two parameters, its exact division. `// shaders.py: apart NAME ...`: in Metal these stay functions, so that a long
shader does not take minutes to compile.
A file with the line `// shaders.py: functions` has no entry points. Its header has the text of its functions, kGlsl and kMetal, for
the shaders that the engine writes at run time (texture_graph::gpu::metalSource and materializedGlsl put it in). Such a file can be in
both directories; its header is always in nemi::render.
A line `// shaders.py: bytes NAME` says that the vertex input NAME is gfx::VertexFormat::UByte4: Metal reads it as whole numbers only.
A file with the line `// precision: medium` has mediump in its fragment shader, for phones where that is much faster.
Clip space stays that of the engine: its matrices are made for the backend, so what Fledge adds for OpenGL is taken out.

A file of engine/compute/shaders gives a function for each @compute entry point: name.fdg with `fn pair_forces` gives
nemi::compute::name::pairForces(exact), a compute::Kernel (engine/compute/shaders/Kernel.h). `exact` picks the variant made with
the feature `exact`: numbers of nemi::Fixed instead of floats. A file that begins with `// shaders.py: exact` has that variant
only. A line `// shaders.py: NAME = ENTRY: a b` adds the kernel NAME, the entry point compiled with the features a and b.
Storage buffers are bound from 0 in the order of the parameters,
the one uniform block at 8. Such a file can also be in engine/render/shaders, beside what it uses. Images to write and textures count apart, each from 0; in Metal the textures follow the images, that is
Kernel::textureSlot. A kernel has no sampler objects in Metal, so the name of a sampler says what it is: linear_clamp, nearest_clamp,
linear_repeat or nearest_repeat. Vulkan and OpenGL ES take the one of the texture.

Rays of the graphics card (acceleration_structure, ray_query) and addresses of buffers: Fledge has them in Metal and SPIR-V, the Vulkan side of the engine reads
GLSL. So for the GLSL of a file that uses them this script puts functions in the place of these words, and then GLSL of Vulkan into the functions. A shader
can have one scene and one query at a time there. The scene is at the binding 17, in Metal at the buffer 11, beside the table of textures at 10. All things in it are of triangles.
A line `// shaders.py: textures NAME = FUNCTION` makes the texture parameter NAME a table of NEMI_TEXTURE_TABLE_CAPACITY textures, a number that the
engine defines before the text: the same textures for all materials. The language lets only entry points read such a table, so the file has
`fn FUNCTION(NAME: texture2d, s: sampler, i: u32, uv: vec2, level: float) -> vec4`, which reads the texture i (MODULE.FUNCTION in another file). NAME may not be the last parameter of a function.
"""
import argparse
import functools
import itertools
import os
import re
import shutil
import subprocess
import sys
import tempfile
import threading
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
RENDER = ROOT / "engine/render/shaders"
COMPUTE = ROOT / "engine/compute/shaders"
CLIP = r"^ *gl_Position\.yz = vec2\(-gl_Position\.y, gl_Position\.z \* 2\.0 - gl_Position\.w\);\n"


COPYING = threading.Lock()
OPEN = re.compile(r"^// shaders\.py: open (\w+) = (.+)$", re.M)


NUMBER = re.compile(r"^// shaders\.py: number (\w+) = (\w+)$", re.M)


def opens_of(file, seen=None):
    """The open switches of a file and of the files that it uses: the function and its condition."""
    seen = set() if seen is None else seen
    if file in seen or not file.exists():
        return {}
    seen.add(file)
    source = file.read_text(encoding="utf-8")
    found = dict(OPEN.findall(source))
    for name in modules(source):
        found |= opens_of(beside(file, name), seen)
    return found


def beside(file, name):
    """The file of a module that `file` uses: next to it, or in the other of both directories."""
    here = file.with_name(f"{name}.fdg")
    there = {RENDER: COMPUTE, COMPUTE: RENDER}.get(file.parent)
    return there / here.name if there and not here.exists() else here


def modules(source):
    return re.findall(r"^use (\w+)(?: as \w+)?$", source, re.M)


def all_files(file, seen=()):
    """The file and those of the modules that it uses."""
    if file in seen or not file.exists():
        return list(seen)
    seen = [*seen, file]
    for name in modules(file.read_text(encoding="utf-8")):
        seen = all_files(beside(file, name), seen)
    return seen


@functools.cache
def copied(folder, opens, rays):
    """A copy of both directories, for what the compiler cannot read as it is. opens: "called": the functions of open switches are written so that the
    compiler calls each and does not put its value there; "off": none of them is on. rays: functions of the module vulkan_rays stand for the words of rays
    and addresses."""
    there = tempfile.TemporaryDirectory()
    if rays:
        Path(there.name, "vulkan_rays.fdg").write_text(VULKAN_RAYS, encoding="utf-8")
    for file in [*{RENDER: COMPUTE, COMPUTE: RENDER}.get(folder, folder).glob("*.fdg"), *folder.glob("*.fdg")]:
        source = file.read_text(encoding="utf-8")
        for name, _ in OPEN.findall(source):
            body = "\n\tvar on = false\n\ton = true\n\treturn on\n" if opens == "called" else " return false "
            source = replace_once(source, f"fn {name}() -> bool {{ return true }}\n", f"fn {name}() -> bool {{{body}}}\n")
        for name, _ in NUMBER.findall(source):
            source = replace_once(source, f"fn {name}() -> u32 {{ return 0 }}\n", f"fn {name}() -> u32 {{\n\tvar on = u32(1)\n\ton = 0\n\treturn on\n}}\n")
        Path(there.name, file.name).write_text(rayless(source) if rays else source, encoding="utf-8")
    return there


# What stands for the words that the GLSL of Fledge does not have: each function reads its parameters and gives what the compiler cannot know.
RAY_WORDS = {"acceleration_structure": "texture2d", "ray_hit": "vulkan_rays.Hit", "buffer_address": "uvec2", "ray_query(": "vulkan_rays.ray_begin(", "ray_proceed(": "vulkan_rays.ray_proceed(",
             "ray_candidate(": "vulkan_rays.ray_candidate(", "ray_committed(": "vulkan_rays.ray_committed(", "load_u32(": "vulkan_rays.load_whole(",
             "load_float(": "vulkan_rays.load_number(", "is_null(": "vulkan_rays.is_nothing("}
HIT_FIELDS = {"kind": "u32", "t": "float", "instance_custom_index": "u32", "instance_index": "u32", "geometry_index": "u32", "primitive_index": "u32", "barycentrics": "vec2",
              "front_face": "bool"}
HIT_VALUES = ", ".join(f"{name}: {dict(u32='on', float='float(on)', vec2='vec2(float(on))', bool='on>9')[kind]}" for name, kind in HIT_FIELDS.items())


def _unknown(head, first, result):
    return f"fn {head} {{\n\tvar on = {first}\n\ton = on+1\n\treturn {result}\n}}\n"


VULKAN_RAYS = ("struct Hit {\n" + "".join(f"\t{name}: {kind}\n" for name, kind in HIT_FIELDS.items()) + "}\n"
               + _unknown("ray_begin(scene: texture2d, from, way: vec3, near, far: float, flags, classes: u32) -> u32",
                          "u32(load(scene, ivec2(0, 0)).x+from.x+way.x+near+far)+flags+classes", "on")
               + _unknown("ray_proceed(q: u32) -> bool", "q", "on>3")
               + _unknown("ray_candidate(q: u32) -> Hit", "q", f"Hit {{ {HIT_VALUES} }}")
               + _unknown("ray_committed(q: u32) -> Hit", "q*3", f"Hit {{ {HIT_VALUES} }}")
               + _unknown("ray_confirm(q: u32) -> u32", "q*5", "on")
               + _unknown("load_whole(place: uvec2, i: u32) -> u32", "place.x+i", "on")
               + _unknown("load_number(place: uvec2, i: u32) -> float", "place.y+i", "float(on)")
               + _unknown("is_nothing(place: uvec2) -> bool", "place.x+place.y", "on==1"))
# A query is a variable of the whole shader, so the functions have no parameter for it.
RAY_TEXT = """rayQueryEXT t_ray;
S_Hit ray_candidate(uint q) {
    const uint kind = rayQueryGetIntersectionTypeEXT(t_ray, false) == gl_RayQueryCandidateIntersectionTriangleEXT ? 1u : 3u;
    return S_Hit(kind, kind == 1u ? rayQueryGetIntersectionTEXT(t_ray, false) : 0.0, uint(rayQueryGetIntersectionInstanceCustomIndexEXT(t_ray, false)),
                 uint(rayQueryGetIntersectionInstanceIdEXT(t_ray, false)), uint(rayQueryGetIntersectionGeometryIndexEXT(t_ray, false)), uint(rayQueryGetIntersectionPrimitiveIndexEXT(t_ray, false)),
                 kind == 1u ? rayQueryGetIntersectionBarycentricsEXT(t_ray, false) : vec2(0.0), kind == 1u && rayQueryGetIntersectionFrontFaceEXT(t_ray, false));
}
S_Hit ray_committed(uint q) {
    if (rayQueryGetIntersectionTypeEXT(t_ray, true) != gl_RayQueryCommittedIntersectionTriangleEXT) return S_Hit(0u, 0.0, 0u, 0u, 0u, 0u, vec2(0.0), false);
    return S_Hit(1u, rayQueryGetIntersectionTEXT(t_ray, true), uint(rayQueryGetIntersectionInstanceCustomIndexEXT(t_ray, true)), uint(rayQueryGetIntersectionInstanceIdEXT(t_ray, true)),
                 uint(rayQueryGetIntersectionGeometryIndexEXT(t_ray, true)), uint(rayQueryGetIntersectionPrimitiveIndexEXT(t_ray, true)), rayQueryGetIntersectionBarycentricsEXT(t_ray, true),
                 rayQueryGetIntersectionFrontFaceEXT(t_ray, true));
}
uint ray_begin(vec3 from, vec3 way, float near, float far, uint flags, uint classes) {
    rayQueryInitializeEXT(t_ray, t_scene, flags, classes, from, near, way, far);
    return 0u;
}
bool ray_proceed(uint q) { return rayQueryProceedEXT(t_ray); }
uint ray_confirm(uint q) { rayQueryConfirmIntersectionEXT(t_ray); return q; }
"""
ADDRESS_TEXT = """layout(buffer_reference, std430, buffer_reference_align = 4) readonly buffer Wholes { uint v[]; };
layout(buffer_reference, std430, buffer_reference_align = 4) readonly buffer Numbers { float v[]; };
uint load_whole(uvec2 place, uint i) { return Wholes(place).v[i]; }
float load_number(uvec2 place, uint i) { return Numbers(place).v[i]; }
bool is_nothing(uvec2 place) { return place == uvec2(0u); }
"""
ADDRESS_HEAD = "#extension GL_EXT_buffer_reference : require\n#extension GL_EXT_buffer_reference_uvec2 : require\n"
TABLE_HEAD = "#extension GL_EXT_nonuniform_qualifier : require\n"


def rayless(source):
    """The text with functions of the module vulkan_rays for the words of rays and addresses."""
    lines = []
    for line in source.split("\n"):
        code, sign, rest = line.partition("//")
        for word, other in RAY_WORDS.items():
            code = re.sub(rf"(?<![\w.]){re.escape(word)}" + ("" if word.endswith("(") else r"\b"), other, code)
        lines.append(re.sub(r"(?<![\w.])ray_confirm\((\w+)\)", r"\1 = vulkan_rays.ray_confirm(\1)", code) + sign + rest)
    text = "\n".join(lines)
    return text if text == source else re.sub(r"\A((?://.*\n|\n)*)", r"\1use vulkan_rays\n", text)


def with_rays(file):
    """Whether the file or one that it uses has words of rays or addresses."""
    return any(re.search(r"^[^/\n]*\b(?:acceleration_structure|buffer_address)\b", one.read_text(encoding="utf-8"), re.M) for one in all_files(file))


def without_parameter(text, code, name):
    """GLSL where the functions read the resource `code` themselves, which Fledge gives them as the parameter `name`."""
    text = re.sub(rf"\bhighp sampler2D {name}(?:_\d+)?, ", "", text)
    text = re.sub(rf"(?<=[(, ])(?:{code}|{name}(?:_\d+)?), ", "", text)
    if re.search(rf"\b{name}(?:_\d+)?\b", text):
        sys.exit(f"{name}: a function has it as its last parameter, or there is another thing of this name")
    return text


def vulkan_functions(text, given):
    """The functions of the text `given` in the place of those with their names, and what stands between them before the first one."""
    first = None
    for name in re.findall(r"^\w+ (\w+)\([^;]*\) \{", given, re.M):
        found = re.search(rf"^\w+ {name}\([^;{{]*\) \{{\n.*?^\}}\n\n?", text, re.M | re.S)
        if not found:
            continue
        first = found.start() if first is None else min(first, found.start())
        text = text[:found.start()] + text[found.end():]
    return text if first is None else text[:first] + given + "\n" + text[first:]


def vulkan_rays(text, entry, source):
    """The GLSL of Vulkan from that of the copy `rayless`."""
    head = ""
    for name, function in re.findall(r"^// shaders\.py: textures (\w+) = (?:\w+\.)?(\w+)$", source, re.M):
        code = re.search(rf"^// texture binding \d+ \({entry}_{name}\)(?: \+ sampler binding \d+ \(\w+\))?: (\w+)$", text, re.M)
        if not code:
            continue
        text = re.sub(rf"^.*(?:{entry}_{name}\)|uniform highp sampler2D {code[1]};).*\n", "", text, flags=re.M)
        text = vulkan_functions(text, f"vec4 {function}(uint i, vec2 uv, float level) {{ return textureLod(nemiTextureTable[nonuniformEXT(i)], uv, level); }}\n")
        text = without_parameter(text, code[1], name)
        text = re.sub(r"^(layout\(local_size_x.*)$", r"\1\nlayout(set = 1, binding = 0) uniform sampler2D nemiTextureTable[NEMI_TEXTURE_TABLE_CAPACITY];", text, count=1, flags=re.M)
        head += TABLE_HEAD
    code = re.search(rf"^// texture binding \d+ \({entry}_scene\): (\w+)$", text, re.M)
    if code and re.search(r"^uint ray_begin\(", text, re.M):
        kind = re.search(r"^struct (\w*Hit) \{$(?=\n    uint kind;\n    float t;\n    uint instance_custom_index;)", text, re.M)[1]
        text = re.sub(rf"^.*(?:{entry}_scene\)|uniform highp sampler2D {code[1]};).*\n", "", text, flags=re.M)
        text = vulkan_functions(text, RAY_TEXT.replace("S_Hit", kind))
        if "texelFetch(scene, ivec2(0, 0), 0)" in text:
            sys.exit(f"{entry}: the functions of rays are not where they were: has the compiler changed?")
        text = without_parameter(text, code[1], "scene")
        text = re.sub(r"^(layout\(local_size_x.*)$", r"\1\nlayout(binding = 17) uniform accelerationStructureEXT t_scene;", text, count=1, flags=re.M)
    if re.search(r"\b(?:load_whole|load_number|is_nothing)\(", text):
        text = vulkan_functions(text, ADDRESS_TEXT)
        head += ADDRESS_HEAD
    return text, head


def compiled(compiler, file, target, *options, opens="called"):
    rays = target == "glsl" and with_rays(file)
    with COPYING: # one copy for all threads
        folder = copied(file.parent, opens, rays).name if rays or opens_of(file) or {one.parent for one in all_files(file)} != {file.parent} else file.parent
    run = subprocess.run([compiler, "shader", file.name, "--target", target, *options], cwd=folder, capture_output=True, text=True)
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


def slots_of(source, features):
    """The slots before the first program is read: those of a file with @slot, and what its lines `slot` move."""
    slots = Slots()
    slots.fixed = "@slot(" in source
    for name, number, feature in re.findall(r"^// shaders\.py: slot (\w+) = (\d+) (\w+)$", source, re.M):
        if feature in features:
            slots.textures[name] = int(number)
    return slots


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


def written_samplers(body):
    """An entry point of Metal whose samplers named linear_clamp, nearest_clamp, linear_repeat or nearest_repeat are written in it."""
    for name, kind, at_edge in re.findall(r", sampler ((linear|nearest)_(clamp|repeat)) \[\[sampler\(\d+\)\]\]", body):
        body = re.sub(rf", sampler {name} \[\[sampler\(\d+\)\]\]", "", body, count=1)
        address = "clamp_to_edge" if at_edge == "clamp" else "repeat"
        body = body.replace(") {\n", f") {{\n    constexpr sampler {name}(filter::{kind}, mip_filter::{kind}, address::{address});\n", 1)
    return body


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
        text = re.sub(r"(\w+) \[\[texture\((\d+)\)\]\]", lambda m: f"{m[1]} [[texture({slots.textures.get(m[1], m[2])})]]", text)
        # Metal has 16 places for samplers, so a scene names there what the engine binds with other textures.
        head, body = text.split("\nfragment ", 1)
        body = written_samplers(body)
        text = f"{head}\nfragment {body}"
        return text.split("using namespace metal;\n", 1)[1].strip("\n") + "\n"
    text = re.sub(r"(\w+) \[\[buffer\(\d+\)\]\]", lambda m: f"{m[1]} [[buffer({1 + slot(slots.uniforms, m[1])})]]", text)
    text = re.sub(r"(\w+) \[\[texture\(\d+\)\]\]", lambda m: f"{m[1]} [[texture({slot(slots.textures, m[1])})]]", text)
    text = re.sub(r"(\w+) \[\[sampler\(\d+\)\]\]", lambda m: f"{m[1]} [[sampler({slot(slots.samplers, m[1])})]]", text)
    return text.split("using namespace metal;\n", 1)[1].strip("\n") + "\n"


def tidy(text):
    """Without what is left of an `if` on a constant."""
    text = re.sub(r"^ *if \(false\) \{\n *\}\n", "", text, flags=re.M)
    return re.sub(r"\n{3,}", "\n\n", text)


def medium_textures(text, source):
    """With a line `medium 1 2`: the textures of these slots in mediump, in a fragment shader."""
    if "_fs2p_location0;" not in text:
        return text
    for slots in re.findall(r"^// shaders\.py: medium ([\d ]+)$", source, re.M):
        text = re.sub(rf"^uniform highp (sampler2D tex(?:{'|'.join(slots.split())});)$", r"uniform mediump \1", text, flags=re.M)
    return text


def going_on(text, source):
    """With a line `goes on`: a pixel that is left out does not end the shader, as the compiler has it."""
    if not re.search(r"^// shaders\.py: goes on$", source, re.M):
        return text
    return re.sub(r"^( *)(discard|discard_fragment\(\));\n(?:\1(?! *\}).*\n)*\1return[^\n]*;\n", r"\1\2;\n", text, flags=re.M)


def used(text):
    """Without the functions and structs that nothing uses: each stage has those of the whole file."""
    item = re.compile(r"^(?:struct (\w+) \{|(?!layout|vertex|fragment|kernel)(?:inline __attribute__\(\(always_inline\)\) )?\w[\w ]*? (\w+)\([^;{]*\) \{)\n.*?^\};?\n\n?", re.M | re.S)
    words = re.compile(r"\b[A-Za-z_]\w*\b")
    there = Counter(words.findall(text))
    items = [(found[1] or found[2], found.span(), Counter(words.findall(found[0]))) for found in item.finditer(text)]
    gone = []
    while True:
        unused = [one for one in items if one[0] != "main" and there[one[0]] == one[2][one[0]]]
        if not unused:
            break
        for _, span, count in unused:
            gone.append(span)
            there.subtract(count)
        items = [one for one in items if one not in unused]
    for start, end in sorted(gone, reverse=True):
        text = text[:start] + text[end:]
    return text


def listed(text, start):
    """The places of the items in the parentheses that open at `start`, and where they close."""
    depth, at, items = 0, start + 1, []
    for i in range(start, len(text)):
        if text[i] in "([{":
            depth += 1
        elif text[i] in ")]}":
            depth -= 1
        if (text[i] == "," and depth == 1) or depth == 0:
            items.append((at, i))
            at = i + 1
        if depth == 0:
            return items, i
    sys.exit("a parenthesis that does not close")


def closing(text, start):
    return listed(text, start)[1]


def folded(text):
    """Without the branches that the features of a program switch off, also where they are only a part of a condition."""
    while True:
        text = re.sub(r"\(\((false|true)\)\)", r"(\1)", text)
        text = re.sub(r"(?<!if )(?<!while)(?<=[( ])\((false|true)\)(?= [&|]{2} )", r"\1", text)
        text = re.sub(r"!(false|true)\b", lambda m: "true" if m[1] == "false" else "false", text)
        found = re.search(r"\((false|true) (&&|\|\|) ", text)
        if not found:
            break
        end = closing(text, found.start())
        decided = (found[1] == "false") == (found[2] == "&&")
        text = f"{text[:found.start()]}({found[1] if decided else text[found.end():end]}{text[end:]}"
    while True:
        found = re.search(r"^( *)if \((false|true)\) \{\n(.*?)^\1\}(?: else \{\n(.*?)^\1\})?\n", text, re.M | re.S)
        if not found:
            return text
        body = found[3] if found[2] == "true" else found[4] or ""
        text = text[:found.start()] + (f"{found[1]}{{\n{body}{found[1]}}}\n" if body else "") + text[found.end():]


def lean(text):
    """Without the textures, samplers and uniform blocks that a program takes and does not read: a device counts them, two may have one slot, and Metal
    has no block for a number that the engine did not change."""
    head = re.compile(r"^(?!layout|struct|uniform|vertex|fragment)(?:inline __attribute__\(\(always_inline\)\) )?\w+ (\w+)(?=\([^\n]*\) \{\n)|^(?:vertex|fragment) \w+ (\w+)(?=\([^\n]*\) \{\n)", re.M)
    text = used(folded(text))
    change = True
    while change:
        change = False
        for found in list(head.finditer(text)):
            name, entry = found[1] or found[2], bool(found[2])
            here = re.search(rf"^{re.escape(found[0])}(?=\()", text, re.M)
            items, close = listed(text, here.end())
            body = text[close:text.index("\n}\n", close) + 2]
            idle = []
            for i, (a, b) in enumerate(items):
                one = re.fullmatch(r" ?(?:highp )?(?:sampler2D\w*|usampler2D\w*|isampler2D\w*|texture2d\w*<\w+>|depth2d\w*<\w+>|sampler|constant \w+ ?[&*]) ?(\w+)(?: \[\[\w+\(\d+\)\]\])?", text[a:b])
                # A map that compares stays a parameter, so that who calls has the same text as without it.
                if one and "2DShadow" not in one[0] and not re.search(rf"\b{one[1]}\b", body):
                    idle.append(i)
            if not idle:
                continue
            change = True
            starts = [here.end()] if entry else [m.end() for m in re.finditer(rf"\b{name}(?=\()", text)]
            for start in reversed(starts): # inner calls stand after the outer ones
                items, close = listed(text, start)
                kept = ", ".join(text[a:b].strip() for i, (a, b) in enumerate(items) if i not in idle)
                text = f"{text[:start]}({kept}{text[close:]}"
    for line, name in set(re.findall(r"^(uniform highp \w+ (\w+);\n)", text, re.M)):
        count = text.count(line)
        read = len(re.findall(rf"\b{name}\b", text)) > count
        if count > read:
            text = re.sub(rf"^{line}\n?", "", text, count=count - read, flags=re.M)
    return used(text)


def literal(text):
    """A C++ literal. MSVC takes at most 16380 bytes in one, but joins those that follow each other."""
    parts = [""]
    for line in text.splitlines(keepends=True):
        if len(parts[-1]) + len(line) > 12000:
            parts.append("")
        parts[-1] += line
    return "\n".join(f'R"({part})"' for part in parts)


def element(text):
    """The same in an array, where Clang asks whether a comma is missing between two parts."""
    whole = literal(text)
    return f"({whole})" if ')"\nR"(' in whole else whole


def both(plain, hdr):
    return plain if plain == hdr else f"#if NEMI_HDR\n{hdr}#else\n{plain}#endif\n"


def comparing(text, slots):
    """GLSL whose textures sun_map* compare: the function sun_compare of sun_shadow.fdg gives the depth as the level."""
    text = re.sub(r"\bsampler2D (sun_map\w*)", r"sampler2DShadow \1", text)
    for name, slot in slots.textures.items():
        if name.startswith("sun_map"):
            text = text.replace(f"uniform highp sampler2D tex{slot};", f"uniform highp sampler2DShadow tex{slot};")
    text = re.sub(r"textureLod\((sun_map\w*), vec2\((\w+)\), (\w+)\)", r"vec4(texture(\1, vec3(\2, \3)))", text)
    return text


def numbered(text):
    """GLSL whose variables have numbers that count in their function only, so a function is the same text in all variants."""
    parts = []
    for part in text.split("\n\n"):
        names, seen = {}, {}
        if re.match(r"(?!layout|struct|uniform)\w+ \w+\([^\n]*\{\n", part):
            for name in re.findall(r"(?<=[ (])(?:highp )?\w+ ([A-Za-z]\w*)(?=[,)\[;]| = )", part.replace("return ", "return;")):
                if name.startswith(("sg_", "rl_")): # the engine uses these
                    names[name] = name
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


def union(split):
    """All parts in the order that each variant has them in, None when there is none."""
    order = []
    for parts in split.values():
        at = 0
        for part in parts:
            if part in order[at:]:
                at = order.index(part, at) + 1
            elif part in order:
                return None
            else:
                order.insert(at, part)
                at += 1
    return order


def same_order(split):
    """The parts of all variants with their functions in one order, each after those that it calls: a branch that a variant does not have
    changes which function the compiler meets first."""
    named = {}
    for parts in split.values():
        for part in parts:
            head = re.match(r"(?!struct|layout|uniform)[\w() ]*?\b(\w+)\([^\n]*\) \{\n", part)
            if head and part not in named.setdefault(head[1], []):
                named[head[1]].append(part)
    order = {}

    def visit(part):
        if part in order:
            return
        for name in dict.fromkeys(re.findall(r"\b(\w+)(?=\()", part.split("\n", 1)[1])):
            for other in named.get(name, []):
                visit(other)
        order[part] = len(order)

    for parts in named.values():
        for part in parts:
            visit(part)
    return {which: [part for part in parts if part not in order] + sorted((part for part in parts if part in order), key=order.get) for which, parts in split.items()}


def joined(variants, defines):
    """One text of the texts for all variants: what is not in each of them stands behind an #if."""
    def sorted_slots(text):
        lines = sorted(re.findall(r"^uniform highp [^\n]* tex\d+;\n\n", text, re.M), key=lambda line: int(re.search(r"tex(\d+);", line)[1]))
        return re.sub(r"^uniform highp [^\n]* tex\d+;\n\n", lambda _: lines.pop(0), text, flags=re.M)

    variants = {which: sorted_slots(text) for which, text in variants.items()}
    split = {which: re.sub(r"^\};\n(?=\w)", "};\n\n", text, flags=re.M).strip("\n").split("\n\n") for which, text in variants.items()}
    order = union(split)
    if order is None:
        split = same_order(split)
        order = union(split)
    if order is None:
        sys.exit("variants have their parts in another order")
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
    if not any(f" {name}(" in text for name, _ in names):
        return text # a program that does without them
    for name, kept in names:
        wanted = re.sub(r": *\w+", "", re.search(rf"^fn {name}\((.*?)\) ->", source, re.M)[1]).split(", ")
        found = re.search(rf"^([^\n]*\b{name}\(([^\n]*)\) \{{\n)(.*?)^\}}\n", text, re.M | re.S)
        if not found:
            sys.exit(f"{name}: the compiler wrote this function into its caller")
        there = re.findall(r"(\w+)(?=,|$)", found[2])
        if there not in (wanted, [w for w in wanted if not w.endswith("_sampler")]):
            sys.exit(f"{name}: the compiler changed the names {wanted} to {there}")
        text = text.replace(found[0], f"{found[1]}    /*{name}*/{' // ' + kept if kept else ''}\n}}\n")
    return text


def apart(metal, source):
    """The functions of `// shaders.py: apart NAME ...` stay functions in Metal."""
    for names in re.findall(r"^// shaders\.py: apart (.+)$", source, re.M):
        for name in names.split():
            metal = re.sub(rf"^inline __attribute__\(\(always_inline\)\) (?=\w+ {name}\()", "static __attribute__((noinline)) ", metal, flags=re.M)
    return metal


def precise(metal, source):
    """Metal may change the order of a calculation and take a rough quotient or root, unless the file has `// shaders.py: precise NAME ...`."""
    for names in re.findall(r"^// shaders\.py: precise (.+)$", source, re.M):
        for name in names.split():
            found = re.search(rf"^[^\n]* {name}\((\w+) (\w+), float (\w+)\) \{{\n *return \(?(\w+) / (\w+)\)?;\n\}}\n", metal, re.M)
            if found:
                metal = metal.replace(found[0], re.sub(rf"\(?{found[4]} / {found[5]}\)?", f"metal::precise::divide({found[4]}, {found[1]}({found[5]}))", found[0]))
            elif re.search(rf"\b{name}\(", metal):
                sys.exit(f"{name}: not the quotient of its parameters")
        metal = "#pragma clang fp reassociate(off) contract(off)\n#define sqrt(x) metal::precise::sqrt(x)\n\n" + metal
    return metal


def inlines(source, features):
    """The functions of the lines `inline` that a program with these features has."""
    return [name for name, feature in re.findall(r"^// shaders\.py: inline (\w+)(?: (\w+))?$", source, re.M) if not feature or feature in features]


def counted(text, file):
    """The names that the engine defines, in place of the functions of the lines `number` of a file and those that it uses."""
    for name, define in NUMBER.findall("\n".join([file.read_text(encoding="utf-8"), *used_files(file, {}).values()])):
        text = re.sub(rf"^[^\n]*\buint {name}\(\) \{{\n.*?^\}}\n\n?", "", text, flags=re.M | re.S)
        text = re.sub(rf"\b{name}\(\)", f"uint({define})", text)
    return text


def inlined(text, names):
    """The calls of the functions that lines `inline` name become what is in them, with the parameters as variables of their names and
    /*NAME*/ after those: what the engine puts there can use what the caller has, change the parameters and so the result."""
    for name in names:
        found = re.search(rf"^[^\n]*\b{name}\(([^\n]*)\) \{{\n(.*?)^\}}\n\n?", text, re.M | re.S)
        if not found: # that of the other stage
            continue
        text, inside = text.replace(found[0], ""), found[2]
        taken = [re.sub(r"\bin (?=\w)", "", one.strip()) for one in found[1].split(",")]
        for i, one in enumerate(taken):
            kind, local = one.rsplit(" ", 1)
            clean = re.sub(r"_\d*$", "", local)
            taken[i] = f"{kind} {clean}"
            inside = re.sub(rf"\b{local}\b", clean, inside)
        for local in set(re.findall(r"^ *(?!return )[\w<>]+ (\w+)(?: = [^\n]*)?;$", inside, re.M)): # not those of the caller
            inside = re.sub(rf"(?<!\.)\b{local}\b", f"{local}_here", inside)

        def call(m):
            start = m.end() - 1
            items, close = listed(text, start)
            given = [text[a:b].strip() for a, b in items]
            if len(given) != len(taken):
                sys.exit(f"{name}: {len(given)} values for {len(taken)} parameters")
            before, space, target = text[:m.start()], m[1], m[3]
            body = re.sub(r"^( *)return (.*);$", rf"\1{target} = \2;", inside, flags=re.M)
            lines = "".join(f"{space}    {one} = {value};\n" for one, value in zip(taken, given))
            body = re.sub(r"^(?=.)", space, body, flags=re.M)
            head = f"{space}{m[2]}{target};\n" if m[2] else ""
            end = text.index("\n", close) + 1
            return before + head + f"{space}{{\n{lines}/*{name}*/\n{body}{space}}}\n" + text[end:]

        pattern = re.compile(rf"^( *)([\w<>]+ )?(\w+) = {name}\(", re.M)
        while (m := pattern.search(text)):
            text = call(m)
        if re.search(rf"\b{name}\(", text):
            sys.exit(f"{name}: a call has to be all that a variable gets")
    return text


def opened(text, opens):
    """The branches on the functions `opens` stand behind an #if on their conditions, and with them the textures that only these branches read."""
    if not opens:
        return text
    names = "|".join(opens)
    functions = re.split(r"(?<=^\}\n)", text, flags=re.M)
    for i, body in enumerate(functions): # GLSL calls them first
        for local, name in re.findall(rf"^ *bool (_e\d+) = ({names})\(\);\n", body, re.M):
            body = re.sub(rf"^ *bool {local} = {name}\(\);\n", "", body, flags=re.M)
            body = re.sub(rf"\(!\({local}\)\)|\b{local}\b", lambda m: f"(!{name}())" if m[0][0] == "(" else f"{name}()", body)
        functions[i] = body
    text = re.sub(rf"^[^\n]*\bbool ({names})\(\) \{{\n.*?^\}}\n\n?", "", "".join(functions), flags=re.M | re.S)

    def branch(m):
        when = f"!({opens[m[3]]})" if m[2] else opens[m[3]]
        yes, no = (f"{m[1]}{{\n{one}{m[1]}}}\n" if one else "" for one in (m[4], m[5]))
        return f"#if {when}\n{yes}#else\n{no}#endif\n" if no else f"#if {when}\n{yes}#endif\n"

    # The compiler writes "else if" for Metal: after an open switch it is an if of its own in the else.
    chain = re.compile(rf"^( *)(if \(!?(?:{names})\(\)\) \{{\n.*?^)\1\}} else (if [^\n]* \{{\n.*?^\1\}}(?: else (?:if [^\n]* )?\{{\n.*?^\1\}})*)\n", re.M | re.S)
    while chain.search(text):
        text = chain.sub(lambda m: f"{m[1]}{m[2]}{m[1]}}} else {{\n{m[1]}    " + m[3].replace("\n", "\n    ") + f"\n{m[1]}}}\n", text)

    pattern = re.compile(rf"^( *)if \((!?)({names})\(\)\) \{{\n(.*?)^\1\}}(?: else \{{\n(.*?)^\1\}})?\n", re.M | re.S)
    while pattern.search(text):
        text = pattern.sub(branch, text)
    left = re.search(rf"^.*\b(?:{names})\(.*$", text, re.M)
    if left:
        sys.exit(f"an open switch can only be the whole condition of an if: {left[0].strip()}")

    # GLSL: a function that only such branches call is there only with them, for what it reads may not be.
    kinds = {}

    def readers(body, name):
        """The ways to where `body` reads `name`, each a set of conditions; [frozenset()] when it always does."""
        stack, found, inside = [], [], [frozenset()]
        # Variants have functions of the same name, so they are counted from the end.
        left = Counter(re.findall(r"^\w[\w ]* (\w+)\([^;\n]*\) \{$", body, re.M))
        for line in body.splitlines():
            head = re.match(r"\w[\w ]* (\w+)\([^;]*\) \{$", line)
            if head:
                inside = kinds.get((head[1], left[head[1]]), [frozenset()])
                left[head[1]] -= 1
            if line.startswith("#if "):
                stack.append(line[4:])
            elif line == "#else" and stack:
                stack[-1] = negated(stack[-1])
            elif line == "#endif" and stack: # else of an #if around the function itself
                stack.pop()
            elif re.search(rf"\b{name}\b", line) and not (head and head[1] == name):
                found += [way | frozenset(stack) for way in inside]
        return shortest(found)

    # GLSL: main copies a block first. One that only such branches read is read there, for it may not be there else.
    start = re.search(r"^void main\(\) \{\n", text, re.M)
    for copy in re.findall(r"^    \w+ (\w+) = (u\d+);\n", text[start.end():], re.M) if start else ():
        line = re.search(rf"^    \w+ {copy[0]} = {copy[1]};\n", text[start.end():], re.M)
        rest = text[start.end() + line.end():]
        if either(readers(rest, copy[0])):
            text = text[:start.end() + line.start()] + re.sub(rf"(?<!\.)\b{copy[0]}\b", copy[1], rest)

    if not re.search(r"^(?:vertex|fragment) ", text, re.M):
        found = list(re.finditer(r"^\w[\w ]* (\w+)\([^;\n]*\) \{\n.*?^\}\n", text, re.M | re.S))
        places, count = [], Counter()
        for head in reversed(found):
            count[head[1]] += 1
            ways = [frozenset()] if head[1] == "main" else readers(text[head.end():], head[1])
            if ways and frozenset() not in ways:
                kinds[head[1], count[head[1]]] = ways
                places.append((head, ways))
        for head, ways in places:
            text = f"{text[:head.start()]}#if {either(ways)}\n{head[0]}#endif\n{text[head.end():]}"
        kinds = {} # their #if says it now

    def declared(m):
        when = either(readers(text[m.end():], m[1] or m[2]))
        return f"#if {when}\n{m[0]}#endif\n" if when else m[0]

    text = re.sub(r"^(?:uniform highp \w+ (\w+);|layout\(std140\) uniform U\d+ \{ [^\n]*?(\w+)(?:\[\w+\])?; \};)\n", declared, text, flags=re.M)
    parts = re.split(r"(?=^(?:vertex|fragment) )", text, flags=re.M)
    for i, part in enumerate(parts[1:], 1):
        head, body = part.split("\n", 1)
        body = "\n" + body
        body = body[:body.index("\n}\n")] # one without lines too
        for item, name in re.findall(r"(, (?:texture\w+<\w+>|sampler|constant \w+[&*]) (\w+) \[\[\w+\(\d+\)\]\])", head):
            when = either(readers(body, name))
            if when:
                head = head.replace(item, f"\n#if {when}\n    {item}\n#endif\n    ")
        parts[i] = head + "\n" + part.split("\n", 1)[1]
    return re.sub(r"\n {4}(?=\n#if )", "", "".join(parts))


def negated(condition):
    if re.fullmatch(r"!?(?:defined\(\w+\)|\w+)", condition):
        return condition[1:] if condition[0] == "!" else f"!{condition}"
    return condition[2:-1] if re.fullmatch(r"!\([^()]*(?:\([^()]*\)[^()]*)*\)", condition) else f"!({condition})"


def shortest(ways):
    """The same ways without those that others include, and without a condition where both it and its opposite lead there."""
    ways = list(dict.fromkeys(ways))
    while True:
        for one, other in itertools.permutations(ways, 2):
            if one < other:
                ways.remove(other)
                break
            apart = one ^ other
            if len(apart) == 2 and len(one - other) == 1 and negated(*(one - other)) in other:
                ways = [way for way in dict.fromkeys(way if way not in (one, other) else one & other for way in ways)]
                break
        else:
            return ways


def either(ways):
    """The condition for any of these ways, "" when there is always one."""
    if frozenset() in ways or not ways:
        return ""
    texts = [" && ".join(f"({one})" for one in sorted(way)) if len(way) > 1 else next(iter(way)) for way in ways]
    return " || ".join(f"({one})" for one in texts) if len(texts) > 1 else texts[0]


ONLY = re.compile(r"^// shaders\.py: only (\w+)\.(\w+) = (.+)$", re.M)


def struct_with(text, owner, name, when):
    """The member `name` of a struct of Metal behind an #if, and what stands for it in the lists that make one."""
    if "[[user(" not in text and "[[color(" not in text:
        return text
    found = re.search(rf"^struct {owner} \{{\n(.*?)^\}};", text, re.M | re.S)
    if not found: # of another program of the file
        return text
    members = re.findall(r"^ *\w+ (\w+)(?: \[\[[^\n]*\]\])?;$", found[1], re.M)
    place = members.index(name)
    body = re.sub(rf"^ *\w+ {name} [^\n]*;\n", lambda m: f"#if {when}\n{m[0]}#endif\n", found[1], flags=re.M)
    text = text.replace(found[1], body, 1)
    out, at = "", 0
    for m in re.finditer(rf"(?<!struct )\b{owner} ?\{{", text):
        items, close = listed(text, m.end() - 1)
        if re.fullmatch(r"\s*(?:#endif\s*)?", text[slice(*items[-1])]): # the last one has a comma after it already
            items.pop()
        if len(items) != len(members):
            sys.exit(f"{owner}: a list of {len(items)} values for {len(members)} members")
        # Each takes the comma after it along: C++ allows one before the end.
        start, end = items[place]
        start += re.match(r"(?:\s*#endif\n)?", text[start:end]).end()
        out += f"{text[at:start]}\n#if {when}\n{text[start:end].strip()},\n#endif\n"
        at = end + (text[end] == ",")
    return out + text[at:]


def tabled(text, source):
    """What a line `table` says, for the fragment shader of Metal."""
    line = re.search(r"^// shaders\.py: table (\d+) = (.+?): (.+)$", source, re.M)
    if not line or "\nfragment " not in text:
        return text
    groups = [[int(n) for n in part.split()] for part in line[3].split("|")]
    before, after = text.split("\nfragment ", 1)
    head, body = after.split(") {\n", 1)
    # Each parameter with the condition that it is there under.
    items = [(m[1] or "", f", {one.strip()}") for m in re.finditer(r"\n#if ([^\n]*)\n(.*?)\n#endif|([^\n#]+)", head, re.S)
             for one in re.split(r", (?=\w)", (m[2] or m[3]).strip().removeprefix(", ")) if one.strip()]
    entries, given, kept = {}, [], []
    for when, item in items:
        one = re.fullmatch(r", (texture\w+<\w+>|sampler) (\w+) \[\[(?:texture|sampler)\((?:PLACE_)?(\d+)\)\]\]", item)
        if not one or int(one[3]) not in sum(groups, []):
            kept.append((when, item))
            continue
        entries.setdefault(int(one[3]), []).append((one[1] == "sampler", one[1], one[2], when))
        given.append((when, f"    {one[1]} {one[2]} = table.{one[2]};"))
        kept.append((f"({when}) && !defined({line[2]})" if when else f"!defined({line[2]})", item))

    def lines(pairs, before=""):
        """The lines, with one #if around those that follow each other under the same condition."""
        text = ""
        for when, some in itertools.groupby(pairs, key=lambda pair: pair[0]):
            inside = "".join(f"{before}{one}\n" for _, one in some)
            text += f"#if {when}\n{inside}#endif\n" if when else inside
        return text

    members = []
    for i, group in enumerate(groups):
        for slot in group:
            there = {smooth: (name, when) for smooth, _, name, when in entries.get(slot, [])}
            kinds = {smooth: kind for smooth, kind, _, _ in entries.get(slot, [])}
            for smooth in (False, True) if i == 0 else sorted(there): # the engine fills in all of the first ones
                name, when = there.get(smooth, (f"idle{slot}", ""))
                members.append((when if i == 1 else "", f"    {kinds.get(smooth, 'sampler')} {name} [[id({2 * slot + smooth})]];"))
        if i == 0:
            members.append(("", "/*table*/"))
    first = kept[0][1].removeprefix(", ")
    head = first + "\n" + lines(kept[1:], "    ") + f"#if defined({line[2]})\n    , constant Table& table [[buffer({line[1]})]]\n#endif\n"
    body = f"#if defined({line[2]})\n{lines(given)}/*taken*/\n#endif\n{body}"
    return f"{before}\n#if defined({line[2]})\nstruct Table {{\n{lines(members)}}};\n#endif\n\nfragment {head}) {{\n{body}"


def used_files(file, seen):
    """The texts of the files that a file uses."""
    for name in re.findall(r"^use (\w+)$", file.read_text(encoding="utf-8"), re.M):
        there = file.with_name(f"{name}.fdg")
        if there not in seen and there.exists():
            seen[there] = there.read_text(encoding="utf-8")
            used_files(there, seen)
    return seen


def partial(text, source, file):
    """What the lines `only` say: a varying, a vertex input or a member of a uniform block that is there under a condition."""
    lines = [(source, *line) for line in ONLY.findall(source)]
    lines += [(other, *line) for other in used_files(file, {file: ""}).values() for line in ONLY.findall(other)]
    for where, owner, name, when in lines:
        whole = re.search(rf"^(?:struct {owner} \{{(.*?)^\}}|fn {owner}\((.*?)\) ->)", where, re.M | re.S)
        found = whole and re.search(rf"(?:@location\((\d+)\) (?:@\w+ )?)?\b{name}: *\[?(\w+)", whole[1] or whole[2])
        if not found:
            sys.exit(f"{owner}.{name}: a line `only` for something that is not there")
        if re.search(rf"@builtin\(frag_depth\) {name}:", whole[1] or ""):
            text = re.sub(rf"^ *gl_FragDepth = [^\n]*;\n", lambda m: f"#if {when}\n{m[0]}#endif\n", text, flags=re.M)
            text = struct_with(text, owner, name, when)
            continue
        kind = {"vec2": "vec2", "vec3": "vec3", "vec4": "vec4", "float": "float", "int": "int", "ivec2": "ivec2", "u32": "uint"}.get(found[2], found[2])
        zero = f"{kind}({'0' if kind in ('int', 'uint', 'ivec2') else '0.0'})"
        if found[1] and whole[2] is not None: # a vertex input
            text = re.sub(rf"^layout\(location = {found[1]}\) in \w+ (_p2vs_location{found[1]});\n", lambda m: f"#if {when}\n{m[0]}#else\n#define {m[1]} {zero}\n#endif\n", text, flags=re.M)
            text = re.sub(rf"^ *\w+ {name} \[\[attribute\({found[1]}\)\]\];\n", lambda m: f"#if {when}\n{m[0]}#endif\n", text, flags=re.M)
            text = re.sub(rf"^( *(\w+) {name} = )[^\n]*\bin_\.{name}\b[^\n]*;\n", lambda m: f"#if {when}\n{m[0]}#else\n{m[1]}{m[2]}(0.0);\n#endif\n", text, flags=re.M)
        elif found[1] and re.search(rf"^@fragment\nfn \w+\([^{{]*\) -> {owner} \{{", source, re.M):
            # One of several outputs.
            text = re.sub(rf"^(?:layout\(location = {found[1]}\) out \w+| *) ?_fs2p_location{found[1]}(?: = [^\n]*)?;\n", lambda m: f"#if {when}\n{m[0]}#endif\n", text, flags=re.M)
        elif found[1]:
            place = f"_vs2fs_location{found[1]}"
            text = re.sub(rf"^\w+ in \w+ {place};\n", lambda m: f"#if {when}\n{m[0]}#else\n#define {place} {zero}\n#endif\n", text, flags=re.M)
            text = re.sub(rf"^\w+ out (\w+) {place};\n", lambda m: f"#if {when}\n{m[0]}#else\n{m[1]} {place};\n#endif\n", text, flags=re.M)
        else:
            text = re.sub(rf"^struct (?:S\d+_)?{owner} \{{\n.*?^\}}", lambda m: re.sub(rf"^ *(?:highp )?\w+ {name}(?:\[\d+\])?;\n", lambda one: f"#if {when}\n{one[0]}#endif\n", m[0], flags=re.M), text, flags=re.M | re.S)
        if found[1] and whole[2] is None:
            text = struct_with(text, owner, name, when)
    for owner, name in re.findall(r"^// shaders\.py: flat (\w+)\.(\w+)$", source, re.M):
        place = re.search(rf"^struct {owner} \{{.*?@location\((\d+)\) {name}:", source, re.M | re.S)[1]
        text = re.sub(rf"^smooth (?=(?:in|out) \w+ _vs2fs_location{place};)", "flat ", text, flags=re.M)
        text = re.sub(rf"^( *\w+ {name} \[\[user\(\w+\))\]\];", r"\1, flat]];", text, flags=re.M)
    for slot, when in re.findall(r"^// shaders\.py: stored U(\d+) = (.+)$", source, re.M):
        text = re.sub(rf"\bconstant (?=\w+\* \w+ \[\[buffer\({int(slot) + 1}\)\]\])", "NEMI_STORED ", text)
        if "NEMI_STORED " in text:
            text = f"#if {when}\n#define NEMI_STORED device const\n#else\n#define NEMI_STORED constant\n#endif\n" + text
    for when in re.findall(r"^// shaders\.py: fragment = (.+)$", source, re.M):
        text = re.sub(r"^fragment .*?^\}\n", lambda m: f"#if {when}\n{m[0]}#endif\n", text, flags=re.M | re.S)
    for slot, size in re.findall(r"^// shaders\.py: size U(\d+) = (\w+)$", source, re.M):
        text = re.sub(rf"^(layout\(std140\) uniform U{slot} \{{ \w+ \w+\[)\d+(?=\]; \}};)", rf"\g<1>{size}", text, flags=re.M)
        for block in re.findall(rf"constant (\w+)& \w+ \[\[buffer\({int(slot) + 1}\)\]\]|uniform U{slot} \{{ (\w+) \w+; \}};", text):
            text = re.sub(rf"^(struct {''.join(block)} \{{\n *\w+ \w+\[)\d+(?=\];\n\}};)", rf"\g<1>{size}", text, flags=re.M)
    for slot, size, when, other in re.findall(r"^// shaders\.py: size U(\d+) = (\d+) if (.+) else (\d+)$", source, re.M):
        text = re.sub(rf"^(layout\(std140\) uniform U{slot} \{{ \w+ \w+\[)\d+(\]; \}};)", rf"#if {when}\n\g<1>{size}\g<2>\n#else\n\g<1>{other}\g<2>\n#endif", text, flags=re.M)
    for slot, other, when in re.findall(r"^// shaders\.py: place (\d+) = (\d+) if (.+)$", source, re.M):
        text = re.sub(rf"^(uniform \w+ \w+ tex){slot};\n", rf"#if {when}\n\g<1>{other};\n#define tex{slot} tex{other}\n#else\n\g<0>#endif\n", text, flags=re.M)
        if f"[[texture({slot})]]" in text:
            text = f"#if {when}\n#define PLACE_{slot} {other}\n#else\n#define PLACE_{slot} {slot}\n#endif\n" + text.replace(f"[[texture({slot})]]", f"[[texture(PLACE_{slot})]]")
    return text


def program(compiler, file, wanted, features, switches, merged):
    """The three texts of one program. merged: what the variants share is there once."""
    source = file.read_text(encoding="utf-8")
    names = re.findall(r"^// shaders\.py: hole (\w+)(?:: (.+))?$", source, re.M)
    low = re.search(r"^// precision: medium$", source, re.M)
    holed = "".join(f.read_text(encoding="utf-8") for f in [*file.parent.glob("*_hole.fdg"), *used_files(file, {})]) if names else ""

    def texts(target, more):
        options = ["--feature", ",".join(features + more)] if features + more else []
        return compiled(compiler, file, target, *options)

    glsl_variants = ({}, {})
    if merged:
        for which in itertools.product((False, True), repeat=1 + len(switches)):
            here = [name for name, on in zip(["hdr", *(name for name, _, _ in switches)], which) if on]
            slots = slots_of(source, features)
            for text, found in zip(glsl(texts("webgl2", here), slots, wanted), glsl_variants):
                text = inlined(counted(text, file), inlines(source, features))
                text = comparing(text, slots) if "hardware_shadow" in here and "sun_map" in used(tidy(text)) else text
                text = going_on(text, source)
                text = holes(tidy(text), holed, names) if names else tidy(text)
                found[which] = numbered(lean(text) if slots_of(source, []).fixed else used(text))
    variants = []
    for hdr in ([], ["hdr"]):
        hdr = hdr + [name for name, _, metal in switches if metal]
        slots = slots_of(source, features)
        vertex, fragment = glsl(texts("webgl2", hdr), slots, wanted)
        if low:
            fragment = medium(fragment)
        metal = msl(texts("msl", hdr), slots, wanted)
        for name in re.findall(r"^// shaders\.py: bytes (\w+)$", source, re.M):
            metal = re.sub(rf"\bfloat4 (?={name} \[\[attribute)", "uchar4 ", metal).replace(f"= in_.{name};", f"= float4(in_.{name});")
        vertex, fragment, metal = (going_on(text, source) for text in (vertex, fragment, metal))
        metal = precise(apart(metal, source), source)
        if slots.fixed:
            vertex, fragment, metal = (lean(tidy(text)) for text in (vertex, fragment, metal))
        vertex, fragment, metal = (inlined(counted(text, file), inlines(source, features)) for text in (vertex, fragment, metal))
        for name in inlines(source, features):
            if any(f"/*{name}*/" not in text for text in (vertex + fragment, metal)):
                sys.exit(f"{name}: the compiler wrote this function into its caller")
        variants.append([used(tidy(vertex)), used(holes(tidy(fragment), holed, names)), used(holes(tidy(metal), holed, names))])
    opens = opens_of(file)
    if not merged:
        return tuple(medium_textures(tabled(partial(opened(both(*pair), opens), source, file), source), source) for pair in zip(*variants))
    metal = joined({(False,): variants[0][2], (True,): variants[1][2]}, ["NEMI_HDR"])
    return tuple(medium_textures(tabled(partial(opened(text, opens), source, file), source), source) for text in (*(joined(found, ["NEMI_HDR", *(define for _, define, _ in switches)]) for found in glsl_variants), metal))


def constants(vertex, fragment, metal):
    vertex, fragment, metal = (literal("\n" + text) for text in (vertex, fragment, metal))
    return f"""inline constexpr const char* kVertex = {vertex};

inline constexpr const char* kFragment = {fragment};

inline constexpr const char* kMetal = NEMI_MSL_SOURCE({metal});
"""


def header(compiler, file):
    source = file.read_text(encoding="utf-8")
    line = r"^// shaders\.py: program (\w+) = (\w+) (\w+)(?:: (.+))?$"
    switches = re.findall(r"^// shaders\.py: switch (\w+) (\w+)( metal)?$", source, re.M)
    found = re.findall(line, source, re.M)
    native = re.split(r"^// shaders\.py: native$", source, flags=re.M)
    native = {name for name, *_ in re.findall(line, native[1], re.M)} if len(native) > 1 else set()
    if native:
        # The parts of the texts: those of the programs that only Metal and Vulkan have are not in a web page.
        parts, bodies = ({}, {}), ""
        for name, vertex, fragment, features in found:
            texts = program(compiler, file, (vertex, fragment), features.split(), [one for one in switches if name not in native or one[0] != "hardware_shadow"], True)
            metal = parts[1].setdefault("metal", {})
            places = []
            for text, table in zip(texts, (parts[0], parts[0], metal)):
                pieces = [f"{piece}\n\n" for piece in text.strip("\n").split("\n\n")]
                places.append("{" + ", ".join(str(table.setdefault(piece, (len(table), name in native))[0]) for piece in pieces) + "}")
            bodies += f"\ninline Program {name}() {{\n    return {{compute::joined(kGlsl, {places[0]}),\n            compute::joined(kGlsl, {places[1]}),\n            compute::joined(kMetal, {places[2]})}};\n}}\n"
        glsl_parts = ",\n".join(f"NEMI_COMPUTE_GLSL({element(part)})" if only else element(part) for part, (_, only) in parts[0].items())
        metal = ",\n".join(f"NEMI_MSL_SOURCE({element(part)})" for part in parts[1]["metal"])
        text = f"inline constexpr const char* kGlsl[] = {{\n{glsl_parts}}};\n\ninline constexpr const char* kMetal[] = {{\n{metal}}};\n{bodies}"
    else:
        text = "\n".join(f"namespace {name} {{\n\n{constants(*program(compiler, file, (vertex, fragment), features.split(), switches, bool(switches)))}\n}} // namespace {name}\n"
                         for name, vertex, fragment, features in found) or constants(*program(compiler, file, None, [], switches, bool(switches)))
    include = '#include "engine/render/shaders/Program.h"' if native else '#include "engine/gfx/MetalShaderSource.h"'
    return f"""// Made by tools/fledge/shaders.py from {file.name}. Do not edit.
#pragma once
{include}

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
    pictures = sorted({name for inside in re.findall(r"^fn \w+\((.*?)\) ->", source, re.M) for name, kind in parameters(inside) if kind == "texture2d"})
    wide = {"float": "vec4({})", "int": "vec4(float({}))", "u32": "vec4(float({}))", "vec2": "vec4({}, 0.0, 0.0)", "vec3": "vec4({}, 0.0)", "vec4": "{}"}
    found = [(name, parameters(inside), result) for name, inside, result in re.findall(r"^fn (\w+)\((.*?)\) -> (\w+)", source, re.M)]
    structs = re.findall(r"^struct (\w+)", source, re.M)
    wide |= {name: "vec4({}." + re.search(rf"^struct {name} \{{\n\t(\w+): \w+", source, re.M)[1] + ", 0.0)" for name in structs}
    lines = "".join(f"\tsum += {wide[result].format(f'{name}({chr(44).join(make[kind].format(at) if kind in make else of for of, kind in inside)})')}\n"
                    for name, inside, result in found for at in ("first", "second"))
    source += ("\nstruct AllOut {\n\t@builtin(position) at: vec4\n\t@location(0) first: vec4\n\t@location(1) second: vec4\n}\n"
               "\n@vertex\nfn all_vertex(@location(0) first: vec4, @location(1) second: vec4) -> AllOut {\n"
               "\treturn AllOut { at: first, first: first, second: second }\n}\n"
               f"\n@fragment\nfn all_fragment(all: AllOut{''.join(f', {name}: texture2d' for name in pictures)}) -> vec4 {{\n"
               f"\tlet first = all.first\n\tlet second = all.second\n\tvar sum = vec4(0.0)\n{lines}\treturn sum\n}}\n")
    with tempfile.TemporaryDirectory() as folder:
        whole = Path(folder) / file.name
        whole.write_text(source, encoding="utf-8")
        slots = Slots()
        texts = glsl(compiled(compiler, whole, "webgl2"), slots)[1], msl(compiled(compiler, whole, "msl"), slots)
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
        used_structs = re.findall(r"^struct (?!all_|AllOut)\w+ \{\n.*?^\};\n", text, re.M | re.S)
        if extra or len(used_structs) != len(structs):
            sys.exit(f"{file.name}: the compiler added {extra or 'a struct'}")
        result.append("\n".join([*used_structs, *(m[0] for m in there if m[1] in names)]))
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
    text, head = vulkan_rays(compiled(compiler, file, "glsl", *options, opens="off"), entry, file.read_text(encoding="utf-8"))
    size = re.search(r"^layout\(local_size_x = (\d+), local_size_y = (\d+), local_size_z = 1\) in;$", text, re.M)
    if not size:
        sys.exit(f"{entry}: groups have two sizes")
    slots, uniforms, images, textures = {}, [], {}, {}
    found = re.findall(rf"^// texture binding (\d+) \({entry}_(\w+)\)(?: \+ sampler binding \d+ \({entry}_\w+\))?: (\w+)$", text, re.M)
    codes = {name: code for _, name, code in found}
    # Each has the slot of its place in the parameters, also where a variant does not use all of them.
    inside = re.search(rf"^fn {entry}\((.*?),?\n?\) \{{$", file.read_text(encoding="utf-8"), re.M | re.S)[1].replace(",\n\t", ", ").strip()
    tables = [one for one in re.findall(r"^// shaders\.py: textures (\w+) = (?:\w+\.)?(\w+)$", file.read_text(encoding="utf-8"), re.M) if re.search(rf"\b{one[0]}\b", inside)]
    for name, kind in parameters(re.sub(r"@\w+(\([^)]*\))? ?", "", inside)):
        if name in dict(tables):
            continue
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
    rays = "accelerationStructureEXT" in text
    draws = bool(images or textures or tables or rays)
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
    glsl_text = f"{head}{'' if draws else '#version 450' + chr(10)}layout({group}) in;\n" + text.split(size[0], 1)[1]

    def slot(names, name):
        return names[name if name in names else name.rstrip("_")]

    text = compiled(compiler, file, "msl", *options, opens="off").split("using namespace metal;\n", 1)[1]
    for name, function in tables:
        text = re.sub(rf"texture2d<float> {name}(?: \[\[texture\(\d+\)\]\])?(?=[,)])", lambda m: f"constant TextureTable& {name}" + (" [[buffer(10)]]" if "[[" in m[0] else ""), text)
        text, count = re.subn(rf"(\b{function}\(constant TextureTable& {name}, sampler (\w+), uint (\w+), float2 (\w+), float (\w+)\) \{{\n).*?^\}}", rf"\1    return {name}.textures[\3].sample(\2, \4, level(\5));\n}}", text, flags=re.M | re.S)
        if count != 1:
            sys.exit(f"{function}: not the function that reads a table of textures")
        text = "struct TextureTable {\n    array<texture2d<float>, NEMI_TEXTURE_TABLE_CAPACITY> textures;\n};\n\n" + text
    text = without(entry, text, slots)
    if rays:
        text = replace_once(text, "    intersection_params p;\n", "    intersection_params p;\n    p.assume_geometry_type(geometry_type::triangle);\n")
        text = re.sub(r"instance_acceleration_structure scene \[\[buffer\(\d+\)\]\]", f"instance_acceleration_structure scene [[buffer(11)]]", text)
    text = re.sub(r"(\w+) \[\[buffer\(\d+\)\]\]", lambda m: m[0] if m[1] in ("scene", *dict(tables)) else f"{m[1]} [[buffer({slot(slots, m[1])})]]", text)
    places = images | {name: len(images) + place for name, place in textures.items()}
    text = re.sub(r"(\w+) \[\[texture\(\d+\)\]\]", lambda m: f"{m[1]} [[texture({slot(places, m[1])})]]", text)
    head, body = replace_once(text, f"kernel void {entry}(", "kernel void cs_main(").split("kernel void cs_main(", 1)
    body = written_samplers(body)
    if "[[sampler(" in body:
        sys.exit(f"{entry}: the name of a sampler does not say what it is")
    text = f"#include <metal_stdlib>\n{'#include <metal_raytracing>' + chr(10) if rays else ''}using namespace metal;\n{head}kernel void cs_main({body}"
    source = file.read_text(encoding="utf-8")
    names = re.findall(r"^// shaders\.py: hole (\w+)(?:: (.+))?$", source, re.M)
    if names:
        holed = "".join(used_files(file, {}).values())
        text, glsl_text = holes(text, holed, names), holes(glsl_text, holed, names)
    rest = [str(len(slots) - 1)]
    if draws or group != "local_size_x = 64":
        rest += [size[1], size[2], str(len(images)), str(len(textures))]
    if rays:
        rest += ["true"]
    return used(tidy(text)), used(tidy(glsl_text)), ", ".join(rest)


def without(entry, text, slots):
    """MSL without the buffers that this set of features leaves unread; the GLSL does not have them."""
    for name in re.findall(r"(\w+) \[\[buffer\(\d+\)\]\]", re.sub(r"instance_acceleration_structure scene \[\[\w+\(\d+\)\]\]|TextureTable& \w+ \[\[\w+\(\d+\)\]\]", "", text)):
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
    metal = ",\n".join(f"NEMI_MSL_SOURCE({element(part)})" for part in metal)
    glsl_parts = ",\n".join(f"NEMI_COMPUTE_GLSL({element(part)})" for part in glsl_parts)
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
        for source, entry, make in ((RENDER, "fragment", header), (COMPUTE, "fragment", header), (RENDER, "functions", functions), (COMPUTE, "functions", functions), (RENDER, "compute", kernels), (COMPUTE, "compute", kernels)):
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
