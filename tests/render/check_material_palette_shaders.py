#!/usr/bin/env python3
"""Compile/link vertex- and instance-selected PBR palettes on GLSL 330 and GLES 300."""
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
validator = shutil.which('glslangValidator')
if not validator:
    raise SystemExit('glslangValidator is required')
source = r'''
#include "engine/render/ModelProgram.h"
#include "engine/gfx/ColorSpace.h"
#include <fstream>
#include <string>
using namespace nemi::render;
int main(){for(int es=0;es<2;++es)for(int q=0;q<3;++q)for(int gi=0;gi<3;++gi)for(int fade=0;fade<2;++fade)for(int inst=0;inst<2;++inst)for(int ip=0;ip<2;++ip){
 std::string name="shader_"+std::to_string(es)+std::to_string(q)+std::to_string(gi)+std::to_string(fade)+std::to_string(inst)+std::to_string(ip);
 const std::string prefix=std::string(es?"#version 300 es\nprecision highp float;\nprecision highp int;\n":"#version 330 core\n")+nemi::gfx::colorShaderPrefix(false,false);
 ModelVariant v;v.materialPalette=true;v.instancePalette=ip;v.instances=inst?28:1;v.quality=q;v.normalMap=q>0;v.lodFade=fade;v.lightmap=gi==1;v.probes=gi==2;
 const auto texts=modelTexts(v,false);
 std::ofstream(name+".vert")<<prefix<<texts.vertex;
 std::ofstream(name+".frag")<<prefix<<texts.fragment;
}}
'''
with tempfile.TemporaryDirectory(prefix='material-palette-shaders-') as directory:
    tmp = Path(directory)
    (tmp/'generate.cpp').write_text(source)
    subprocess.run([os.environ.get('CXX', 'c++'), '-std=c++20', '-I', str(root), str(tmp/'generate.cpp'), *[str(root/'engine'/file) for file in ('render/graph/ShaderGraph.cpp', 'data/Json.cpp', 'core/Fixed.cpp', 'render/TextureGen.cpp')], '-o', str(tmp/'generate')], check=True)
    subprocess.run([str(tmp/'generate')], cwd=tmp, check=True)
    variants = sorted(tmp.glob('*.vert'))
    for vertex in variants:
        result = subprocess.run([validator, '-l', str(vertex), str(vertex.with_suffix('.frag'))], capture_output=True, text=True)
        if result.returncode:
            raise SystemExit(result.stdout + result.stderr)
    print(f'{len(variants)} linked GLSL 330 / GLES 300 material palette variants passed')
