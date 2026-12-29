#!/usr/bin/env python3
"""Compiles the texts that tools/fledge/shaders.py made for virtual textures: which pages a picture needs (page_requests.fdg) and the colours
from pages (page_probe.fdg, with virtual_pages.fdg in it), for OpenGL 3.3 and ES 3.0, for Vulkan or for Metal. A missing compiler is a failure.
"""
import argparse
import pathlib
import re
import shutil
import subprocess
import sys
import tempfile

GENERATED = pathlib.Path(__file__).resolve().parents[2] / "engine/render/shaders/generated"
PRECISION = "precision highp float;\nprecision highp int;\nprecision highp sampler2D;\nprecision highp sampler2DArray;\n"


def programs(name):
    """The vertex, fragment and Metal text of each program in a header, by the name of the program."""
    text = (GENERATED / f"{name}.h").read_text(encoding="utf-8")
    found = {}
    for program, inside in re.findall(r"^namespace (\w+) \{\n(.*?)^\} // namespace \1$", text, re.M | re.S):
        texts = []
        for constant in ("kVertex", "kFragment", "kMetal"):
            value = re.search(rf'\* {constant} = \D*?((?:R"\(.*?\)"\s*)+)', inside, re.S)
            if not value:
                sys.exit(f"FAIL: {name}.h: {program} has no {constant}")
            texts.append("".join(re.findall(r'R"\((.*?)\)"', value[1], re.S)))
            if "main(" not in texts[-1]:
                sys.exit(f"FAIL: {name}.h: {program} {constant} is not whole")
        found[f"{name}.{program}"] = texts
    if not found:
        sys.exit(f"FAIL: {name}.h has no programs")
    return found


def compiled(command, label):
    result = subprocess.run(command, capture_output=True, text=True, check=False)
    if result.returncode:
        sys.exit(f"FAIL: {label}\n{result.stdout}{result.stderr}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--backend", choices=("glsl", "vulkan", "metal"), required=True)
    backend = parser.parse_args().backend
    compiler = "xcrun" if backend == "metal" else "glslangValidator"
    if not shutil.which(compiler):
        sys.exit(f"FAIL: {compiler} is not there, nothing was compiled")
    all_programs = programs("page_requests") | programs("page_probe")
    with tempfile.TemporaryDirectory() as folder:
        for label, (vertex, fragment, metal) in all_programs.items():
            if backend == "metal":
                file = pathlib.Path(folder) / "text.metal"
                file.write_text("#include <metal_stdlib>\nusing namespace metal;\n" + metal, encoding="utf-8")
                compiled(["xcrun", "-sdk", "macosx", "metal", "-c", str(file), "-o", str(file.with_suffix(".air"))], label)
                continue
            for stage, text in (("vert", vertex), ("frag", fragment)):
                file = pathlib.Path(folder) / f"text.{stage}"
                if backend == "vulkan":
                    # gfx::GfxVulkan gives the numbers itself; here the compiler does.
                    file.write_text("#version 450\n" + text.replace("gl_VertexID", "gl_VertexIndex"), encoding="utf-8")
                    compiled(["glslangValidator", "-V", "--aml", "--amb", str(file), "-o", str(file) + ".spv"], f"{label} {stage} Vulkan")
                    continue
                for version, head in (("330 core", ""), ("300 es", PRECISION)):
                    file.write_text(f"#version {version}\n{head}{text}", encoding="utf-8")
                    compiled(["glslangValidator", str(file)], f"{label} {stage} {version}")
    print(f"PASS: {len(all_programs)} programs for {backend}")


if __name__ == "__main__":
    main()
