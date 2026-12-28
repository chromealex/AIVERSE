#!/usr/bin/env python3
"""Compile/link model LOD fade GLSL 330 and GLES 300 variants with glslangValidator."""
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
int main(){for(int es=0;es<2;++es)for(int shadow=0;shadow<2;++shadow)for(int mask=0;mask<2;++mask)for(int skin=0;skin<4;++skin){
 std::string name="shader_"+std::to_string(es)+std::to_string(shadow)+std::to_string(mask)+std::to_string(skin);
 const std::string prefix=std::string(es?"#version 300 es\nprecision highp float;\nprecision highp int;\n":"#version 330 core\n")+nemi::gfx::colorShaderPrefix(false,false);
 ModelVariant v;v.instances=28;v.lodFade=true;v.shadow=shadow;v.mask=mask;v.skinned=skin==1;v.baked=skin==2;v.morph=skin==3;
 const auto texts=modelTexts(v,false);
 std::ofstream(name+".vert")<<prefix<<texts.vertex;
 std::ofstream(name+".frag")<<prefix<<texts.fragment;
}}
'''
with tempfile.TemporaryDirectory(prefix='model-lod-shaders-') as directory:
    tmp = Path(directory)
    (tmp/'generate.cpp').write_text(source)
    subprocess.run([os.environ.get('CXX', 'c++'), '-std=c++20', '-I', str(root), str(tmp/'generate.cpp'), *[str(root/'engine'/file) for file in ('render/graph/ShaderGraph.cpp', 'data/Json.cpp', 'core/Fixed.cpp', 'render/TextureGen.cpp')], '-o', str(tmp/'generate')], check=True)
    subprocess.run([str(tmp/'generate')], cwd=tmp, check=True)
    variants = sorted(tmp.glob('*.vert'))
    for vertex in variants:
        result = subprocess.run([validator, '-l', str(vertex), str(vertex.with_suffix('.frag'))], capture_output=True, text=True)
        if result.returncode:
            raise SystemExit(result.stdout + result.stderr)
    print(f'{len(variants)} linked GLSL 330 / GLES 300 model LOD variants passed')
