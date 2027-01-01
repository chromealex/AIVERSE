// The C++ side of engine/fledge/shader_graph.fdg.
#include "ShaderGraph.h"
#include "engine/fledge/Call.h"
#include "engine/fledge/generated/nemi_fdg.h"
#include <algorithm>
#include <array>
#include <span>
#include <stdexcept>

namespace nemi::render::graph {
using namespace fledge::detail;

namespace {
void check(const fl_str& wrong) {
    if (const std::string why = text(wrong); !why.empty()) throw std::runtime_error("shader graph: " + why);
}
} // namespace

bool supports(const Op& op, const std::string& domain) { return op.domains & (domain == "material" ? 1u : domain == "postfx" ? 2u : 4u); }

const std::vector<Op>& catalog() {
    static const std::vector<Op> ops = [] {
        std::array<int32_t, 512> about{};
        static std::string names;   // with a 0 after each
        {
            const OutsideMemory memory;
            names = text(nemi_fdg_shader_graph_nodes({about.data(), int64_t(about.size())}));
        }
        std::replace(names.begin(), names.end(), '\n', '\0');
        std::vector<Op> all;
        for (size_t at = 0; at < names.size(); at += std::string_view(names.c_str() + at).size() + 1) {
            const int32_t* n = &about[2 * all.size()];
            all.push_back({names.c_str() + at, n[0], unsigned(n[1] & 7), (n[1] & 8) != 0});
        }
        return all;
    }();
    return ops;
}

Program compile(const Json& graph, const std::string& expected, SourceTarget target) {
    JsonRows rows;
    rows.add(graph);
    std::array<int32_t, 6> about{};
    const OutsideMemory memory;
    const auto all = nemi_fdg_shader_graph(items(std::span(reinterpret_cast<const uint8_t*>(rows.texts.data()), rows.texts.size())), items(std::span(rows.rows)),
                                           given(expected), target == SourceTarget::Both, {about.data(), 6});
    check(all.ptr[0]);
    Program p;
    p.domain = text(all.ptr[1]);
    p.glsl = text(all.ptr[2]);
    p.msl = text(all.ptr[3]);
    p.vertexGlsl = text(all.ptr[4]);
    p.vertexMsl = text(all.ptr[5]);
    int64_t at = 6;
    for (int32_t i = 0; i < about[0]; ++i) p.textures.push_back(text(all.ptr[at++]));
    for (; at < all.len; at += 2) p.outputs[text(all.ptr[at])] = text(all.ptr[at + 1]);
    p.linearRadianceSlots = unsigned(about[1]);
    p.nodes = about[2];
    p.samples = about[3];
    p.usesVirtualTexture = about[4] != 0;
    p.minQuality = about[5];
    return p;
}

Program compile(const Json& graph, const std::string& expected) {
#if defined(__EMSCRIPTEN__)
    return compile(graph, expected, SourceTarget::GlslOnly);
#else
    return compile(graph, expected, SourceTarget::Both);
#endif
}

std::string statements(const Program& p, bool metal) { return metal ? p.msl : p.glsl; }

std::string fill(const char* shader, const Program& p, bool metal, const std::vector<std::array<float, 4>>& regions) {
    const OutsideMemory memory;
    const std::string whole = shader, lines = statements(p, metal), colour = p.outputs.at("color");
    const auto all = nemi_fdg_shader_graph_fill(given(whole), given(lines), given(colour), int32_t(p.textures.size()), metal,
                                                {const_cast<float*>(regions.empty() ? nullptr : regions[0].data()), int64_t(4 * regions.size())});
    check(all.ptr[0]);
    return text(all.ptr[1]);
}

Json makeDefault(const std::string& domain) {
    std::string usual;
    {
        const OutsideMemory memory;
        usual = text(nemi_fdg_shader_graph_usual(given(domain)));
    }
    Json graph = Json::parse(usual);
    compile(graph);
    return graph;
}
} // namespace nemi::render::graph
