// SpectraFX Stage 27: opt-in bounded GPU particle shaderGraph subset.
// It reuses render::graph::compile(), and never translates untrusted strings
// directly into shader source. Unsupported graphs retain the complete CPU FX.
#pragma once
#include "engine/gfx/MetalShaderSource.h"
#include "engine/render/graph/ShaderGraph.h"
#include "engine/data/Json.h"
#include <array>
#include <cstdint>
#include <exception>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace nemi::spectra::gpu_material {

struct Material {
    render::graph::Program compiled;
    std::array<uint32_t,4> sources{0,1,3,3};
};

// Packed GPU vertex graphData source selector:
// 0 age, 1 lifetime, 2 Metal birth RNG (reserved until explicit routing opt-in),
// 3 zero, 4..11 custom attribute0..7, 12..19 instance param0..7.
inline bool decodeSources(const Json& inputs, std::array<uint32_t,4>& out,
                          std::string& reason,bool allowBirthRandom=false) {
    out={0,1,3,3};
    if(inputs.isNull()) {reason.clear();return true;}
    if(!inputs.isArray() || inputs.size()!=4) {
        reason="GPU material graphInputs requires exactly four source strings";
        return false;
    }
    for(size_t i=0;i<4;++i) {
        if(!inputs[i].isString()) {
            reason="GPU material source must be a string";
            return false;
        }
        const std::string name=inputs[i].str();
        if(name=="age")out[i]=0;
        else if(name=="lifetime")out[i]=1;
        else if(name=="zero")out[i]=3;
        else if(name=="random"&&allowBirthRandom)out[i]=2;
        else if(name=="random") {
            // CPU's stable prand(uid) has no equivalent in the fixed Metal
            // particle state. Refuse instead of drawing a different effect.
            reason="stable particle random source is not implemented in GPU VM";
            return false;
        } else {
            bool found=false;
            for(uint32_t slot=0;slot<8;++slot) {
                if(name=="attribute"+std::to_string(slot)) {out[i]=4+slot;found=true;break;}
                if(name=="param"+std::to_string(slot)) {out[i]=12+slot;found=true;break;}
            }
            if(!found) {
                reason="unsupported GPU material graph input '"+name+"'";
                return false;
            }
        }
    }
    reason.clear();
    return true;
}

inline bool compile(const Json& graph, const Json& inputs, Material& output,
                    std::string& reason,bool allowBirthRandom=false) {
    output={};
    if(!graph.isObject() || graph.getInt("version")!=1 ||
       graph.getStr("domain")!="particle") {
        reason="GPU material needs a particle-domain shaderGraph version 1";
        return false;
    }
    const Json& nodes=graph["nodes"];
    if(!nodes.isArray()||nodes.size()==0||nodes.size()>32) {
        reason="GPU material graph supports 1..32 pure fragment nodes";
        return false;
    }
    if(!graph["outputs"].isObject()||graph["outputs"].size()!=1 ||
       !graph["outputs"]["color"].isString()) {
        reason="GPU material supports only the fragment color output";
        return false;
    }
    // Explicitly bounded shader graph operations. Unsupported nodes cannot
    // silently turn into different GPU materials: they force CPU fallback.
    static const std::set<std::string> allowed={
        "constant","parameter","input","uv","texture","vertexColor",
        "particleAge","particleLifetime","particleAge01","particleRandom",
        "add","subtract","multiply","min","max","clamp","oneMinus","mix",
        "red","green","blue","alpha","combine","setAlpha"
    };
    for(const Json& node:nodes.items()) {
        const std::string op=node.getStr("op");
        if(!allowed.count(op)) {
            reason="GPU material does not support graph node '"+op+"'";
            return false;
        }
        if(op=="particleRandom" && inputs.isNull()) {
            reason="GPU material needs explicit graphInputs for the particleRandom lane";
            return false;
        }
    }
    std::array<uint32_t,4> mapping{};
    if(!decodeSources(inputs,mapping,reason,allowBirthRandom))return false;
    try {
        // This cross-backend contract bounds both generated source sizes.
        render::graph::Program compiled=render::graph::compile(graph,"particle",render::graph::SourceTarget::Both);
        if(!compiled.textures.empty() || !compiled.vertexMsl.empty() ||
           !compiled.vertexGlsl.empty() || compiled.samples>1 ||
           compiled.msl.size()>16384 || compiled.glsl.size()>16384 ||
           compiled.outputs.count("color")!=1) {
            reason="GPU material requires one builtin sprite sample, no extra textures or vertex graph";
            return false;
        }
        output.compiled=std::move(compiled);
        output.sources=mapping;
        reason.clear();
        return true;
    } catch(const std::exception& ex) {
        reason=std::string("GPU material graph compile: ")+ex.what();
        return false;
    }
}
} // namespace nemi::spectra::gpu_material
