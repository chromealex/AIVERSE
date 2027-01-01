#pragma once
// Puts a shader graph into the texts of the model shaders from Fledge: engine/render/shaders/model_graph.fdg has the names that both sides use.
#include "engine/render/graph/ShaderGraph.h"
#include <stdexcept>
#include <string>

namespace nemi::render::model_graph {

// The textures of the graph have the slots from `first` on. Metal has 16 samplers that a draw binds; textures after them repeat and are smooth.
inline std::string samplerParameter(int slot) {
    return slot < 16 ? ", sampler s" + std::to_string(slot) + " [[sampler(" + std::to_string(slot) + ")]]" : std::string();
}

inline std::string macros(const graph::Program& graph, bool metal, int first, bool fragment) {
    std::string text;
    for (size_t i = 0; i < graph.textures.size(); ++i) {
        const auto n = std::to_string(i), slot = std::to_string(first + int(i)), t = "tex" + slot, s = "s" + slot;
        const auto define = [&](const char* name, const std::string& gl, const std::string& msl) {
            text += "#define " + std::string(name).insert(std::string(name).find('('), n) + " " + (metal ? msl : gl) + "\n";
        };
        if (fragment) {
            define("SG_TEXTURE(uv)", "texture(" + t + ",uv)", t + ".sample(" + s + ",uv)");
            define("SG_TEXTURE_GRAD(uv,dx,dy)", "textureGrad(" + t + ",uv,dx,dy)", t + ".sample(" + s + ",uv,gradient2d(dx,dy))");
        }
        define("SG_TEXTURE_LOD(uv,lod)", "textureLod(" + t + ",uv,lod)", t + ".sample(" + s + ",uv,level(lod))");
        text += "#define SG_PICTURE" + n + " " + t + "\n";
        // Without a filter.
        define("SG_TEXEL(x,y)", "texelFetch(" + t + ",ivec2(x,y),0)", t + ".read(uint2(uint(x),uint(y)))");
    }
    return text;
}

// Puts `code` where the text has /*name*/ and the textures of the graph where the entry point can use them.
inline void place(std::string& text, bool metal, bool fragment, const graph::Program& graph, int first, const std::string& code) {
    if (text.empty()) return; // no Metal text in a web page
    const std::string mark = fragment ? "/*fragment_graph*/" : "/*vertex_graph*/";
    const auto at = text.find(mark);
    if (at == std::string::npos) throw std::logic_error("the model shader has no place for a graph");
    text.replace(at, mark.size(), "\n" + macros(graph, metal, first, fragment) + code);
    std::string declared, taken, fixed, held, given;
    for (size_t i = 0; i < graph.textures.size(); ++i) {
        const int slot = first + int(i);
        const auto n = std::to_string(slot);
        declared += "uniform sampler2D tex" + n + ";\n";
        taken += ", texture2d<float> tex" + n + " [[texture(" + n + ")]]" + samplerParameter(slot);
        held += "    texture2d<float> tex" + n + " [[id(" + std::to_string(2 * slot) + ")]];\n";
        given += "    texture2d<float> tex" + n + " = table.tex" + n + ";\n";
        if (slot < 16) {
            held += "    sampler s" + n + " [[id(" + std::to_string(2 * slot + 1) + ")]];\n";
            given += "    sampler s" + n + " = table.s" + n + ";\n";
        }
        const auto s = "constexpr sampler s" + n + "(coord::normalized, address::repeat, filter::linear, mip_filter::linear);\n";
        if (slot >= 16 && text.find(s) == std::string::npos) fixed += s;
    }
    // Both graphs of a model may use the same ones.
    const std::string functions = metal ? graph.mslFunctions : graph.glslFunctions;
    const bool there = functions.empty() || text.find(functions) != std::string::npos;
    if (!metal) {
        text = declared + (there ? "" : functions) + text;
        return;
    }
    const auto entry = text.find(fragment ? "\nfragment " : "\nvertex ");
    const auto end = entry == std::string::npos ? entry : text.find(") {", entry);
    if (end == std::string::npos) throw std::logic_error("the model shader has no entry point");
    // Draws that the GPU makes itself take the textures from one table (tools/fledge/shaders.py, `table`).
    const std::string tableMark = "/*table*/\n", takenMark = "/*taken*/\n";
    const bool table = fragment && !taken.empty() && text.find(tableMark) != std::string::npos;
    text.insert(end, table ? "\n#if !defined(NEMI_ICB_PBR)\n    " + taken + "\n#endif\n" : taken);
    if (table) {
        text.insert(text.find(takenMark) + takenMark.size(), given);
        text.insert(text.find(tableMark) + tableMark.size(), held);
    }
    text = fixed + (there ? "" : functions) + text;
}

inline void placeVertex(std::string& text, bool metal, const graph::Program& graph, int first) {
    std::string code = metal ? graph.vertexMsl : graph.vertexGlsl;
    if (auto it = graph.outputs.find("vertexOffset"); it != graph.outputs.end()) code += "sg_at.xyz += " + it->second + ".xyz;\n";
    if (auto it = graph.outputs.find("vertexNormal"); it != graph.outputs.end()) code += "sg_turn = " + it->second + ".xyz;\n";
    place(text, metal, false, graph, first, code);
}

// For shadows, which need the opacity only.
inline void placeShadow(std::string& text, bool metal, const graph::Program& graph, int first) {
    std::string code = metal ? "#define SG_SAMPLE(uv) base.sample(base_sampler,uv)\n" : "#define SG_SAMPLE(uv) texture(tex1,uv)\n";
    if (graph.usesVirtualTexture) code += "#define SG_SAMPLE_VIRTUAL(uv) SG_SAMPLE(uv)\n";
    place(text, metal, true, graph, first, code + graph::statements(graph, metal) + "sg_base=" + graph.outputs.at("color") + ";\n#undef SG_SAMPLE\n");
}

} // namespace nemi::render::model_graph
