#pragma once
// The text of engine/render/shaders/model_draw.fdg for one variant. The slots of some textures depend on what else the variant has, so the
// text from Fledge gives them numbers from 41 on, and `place` puts the real ones there.
#include "engine/render/ModelGraphText.h"
#include <string>

namespace nemi::render::model_draw_text {

struct Slots {
    int atlas = -1;        // of the virtual texture; its table is in the next one
    int boxes = -1;        // of the light from everywhere (GiDynamic.h)
    int boxesUniform = 6;
    int rooms = -1;        // of the reflection probes
};
inline constexpr int kAtlasUniform = 6;

inline void replaceAll(std::string& text, const std::string& from, const std::string& to) {
    for (size_t at = 0; (at = text.find(from, at)) != std::string::npos; at += to.size()) text.replace(at, from.size(), to);
}

inline void moveTexture(std::string& text, bool metal, int from, int to) {
    const auto a = std::to_string(from), b = std::to_string(to);
    if (metal) {
        replaceAll(text, "[[texture(" + a + ")]]", "[[texture(" + b + ")]]");
        replaceAll(text, "[[id(" + std::to_string(2 * from) + ")]]", "[[id(" + std::to_string(2 * to) + ")]]");
    } else {
        replaceAll(text, "tex" + a, "tex" + b);
    }
}

inline void moveUniform(std::string& text, bool metal, int from, int to) {
    if (metal) replaceAll(text, "[[buffer(" + std::to_string(from + 1) + ")]]", "[[buffer(" + std::to_string(to + 1) + ")]]");
    else replaceAll(text, "uniform U" + std::to_string(from) + " {", "uniform U" + std::to_string(to) + " {");
}

inline void place(std::string& fragment, bool metal, const Slots& slots) {
    if (slots.atlas >= 0) {
        moveTexture(fragment, metal, 41, slots.atlas);
        moveTexture(fragment, metal, 42, slots.atlas + 1);
        moveUniform(fragment, metal, 41, kAtlasUniform);
    }
    if (slots.boxes >= 0) {
        moveTexture(fragment, metal, 43, slots.boxes);
        moveUniform(fragment, metal, 43, slots.boxesUniform);
    }
    if (slots.rooms >= 0) moveTexture(fragment, metal, 44, slots.rooms);
}

// How a node reads the virtual texture of the material: as model_fragment does for its own colour.
inline std::string virtualSample(bool metal, bool levels) {
    const std::string how = metal ? "pages_how" : "u41", whole = metal ? "int2" : "ivec2";
    const std::string from = metal ? "atlas,base_sampler,atlas_table" : "tex41,tex42";
    const std::string other = metal ? "base_map.sample(base_sampler,(uv))" : "texture(tex1,(uv))";
    const std::string x = metal ? "dfdx(uv)" : "dFdx(uv)", y = metal ? "dfdy(uv)" : "dFdy(uv)";
    const std::string first = "(" + from + ",(uv),int(" + how + "[0].x)," + how + "[0].y," + other + ",";
    const std::string modes = whole + "(" + how + "[0].zw))";
    if (!levels) return "colour_at" + first + modes;
    return "along_pixel" + first + x + "," + y + "," + how + "[1].xy," + how + "[1].w,int(" + how + "[1].z),int(" + how + "[2].x)," + modes;
}

// The graph in the colour of a model. pages: 0 the material has no virtual texture, 1 one level, 2 all levels. inner: light goes into it.
inline void placeGraph(std::string& fragment, bool metal, const graph::Program& graph, int first, int pages, bool inner) {
    const std::string v4 = metal ? "float4" : "vec4", v2 = metal ? "float2" : "vec2";
    std::string code = metal ? "#define SG_SAMPLE(uv) base_map.sample(base_sampler,uv)\n" : "#define SG_SAMPLE(uv) texture(tex1,uv)\n";
    if (graph.usesVirtualTexture) code += "#define SG_SAMPLE_VIRTUAL(uv) " + (pages ? virtualSample(metal, pages == 2) : std::string("SG_SAMPLE(uv)")) + "\n";
    code += graph::statements(graph, metal) + "sg_base=" + graph.outputs.at("color") + ";\n";
    const auto give = [&](const char* name, const std::string& before, const std::string& after) {
        if (auto it = graph.outputs.find(name); it != graph.outputs.end()) code += before + it->second + after + "\n";
    };
    give("roughness", "sg_given.x=1.0;sg_surface.x=", ".r;");
    give("metallic", "sg_given.y=1.0;sg_surface.y=", ".r;");
    give("occlusion", "sg_given.z=1.0;sg_surface.z=", ".r;");
    give("emission", "sg_emission=" + v4 + "(", ".rgb,1.0);");
    give("normal", "sg_n=" + v4 + "(", ".xyz,1.0);");
    if (inner) {
        give("subsurfaceColor", "sg_under=" + v4 + "(", ".rgb,1.0);");
        give("thickness", "sg_depth.xy=" + v2 + "(", ".r,1.0);");
        give("transmission", "sg_depth.zw=" + v2 + "(", ".r,1.0);");
    }
    if (graph.usesVirtualTexture) code += "#undef SG_SAMPLE_VIRTUAL\n";
    model_graph::place(fragment, metal, true, graph, first, code + "#undef SG_SAMPLE\n");
}

// Metal can make the corners of a rigid model in a mesh stage. It takes the index stream that STRATA selected, with merged ranges of parents:
// groups that were cooked give each vertex once, old archives up to 21 triangles of their own vertices. The fragment shader reads the
// instance itself, so the four rows of it are not written for each vertex.
inline constexpr const char* kMesh = R"(
#if defined(NEMI_MESH_STAGE)
struct MeshInput {
    packed_float3 pos, nrm;
    packed_float2 uv;
    packed_float4 tan;
    uchar4 col, joints, weights;
};
static_assert(sizeof(MeshInput) == 60, "ModelVertex ABI");
struct MeshDraw {
    ModelInstance one;
    float4x4 view_projection;
    ModelMaterial material;
};
[[mesh]] void mesh_main(
    mesh<Corner, void, 64, 124, topology::triangle> output,
    device const MeshInput* vertices [[buffer(0)]],
    device const uint* indices [[buffer(1)]],
    constant MeshDraw& draw [[buffer(2)]],
    constant uint4& range [[buffer(3)]],
#if NEMI_INST > 1
    constant ModelInstance* instances [[buffer(4)]],
#endif
    uint2 grid [[threadgroup_position_in_grid]],
    uint lane [[thread_index_in_threadgroup]]) {
    const uint group = grid.x;
    const bool table = range.w != 0;
    uint start = group * 63;
    uint n = min(63u, range.x - start);
    uint triangles = n / 3;
    if (table) {
        const uint header = 4 * (range.z + group);
        start = indices[header];
        const uint first = indices[header + 1];
        n = indices[header + 2];
        triangles = indices[header + 3];
        for (uint t = lane; t < triangles; t += 32) {
            const uint packed = indices[first + t];
            for (uint k = 0; k < 3; ++k) output.set_index(3 * t + k, (packed >> (8 * k)) & 255u);
        }
    }
    if (!lane) output.set_primitive_count(triangles);
#if NEMI_INST > 1
    const float4x4 model = instances[grid.y].model;
#else
    const float4x4 model = draw.one.model;
#endif
    for (uint i = lane; i < n; i += 32) {
        const MeshInput v = vertices[indices[start + i] + range.y];
        const float4 at = float4(float3(v.pos), 1.0f);
        const float4 place = model * at;
        Corner corner;
        corner.position = draw.view_projection * place;
        corner.place = place.xyz;
        corner.own = at.xyz;
        corner.n = outward(model, float3(v.nrm));
        corner.uv = model_cover_turned(float2(v.uv), draw.material.uv0, draw.material.uv1);
        corner.paint = float4(v.col) * (1.0f / 255.0f);
        corner.tangent = float4((model * float4(float4(v.tan).xyz, 0.0f)).xyz, v.tan[3]);
#if NEMI_INST > 1
        corner.number = int(grid.y);
#endif
        output.set_vertex(i, corner);
        if (!table) output.set_index(i, i);
    }
}
#endif
// NEMI_RIGID_MESH_ENTRY
)";

inline std::string withMesh(const std::string& metal) {
    // The text from Fledge has numbers in the names of its structs.
    std::string names;
    for (const char* name : {"Instance", "Material"}) {
        const std::string tail = std::string("_") + name + " {";
        const auto at = metal.find(tail);
        const auto start = at == std::string::npos ? at : metal.rfind(' ', at);
        if (start == std::string::npos) throw std::logic_error("the model shader has no struct for the mesh stage");
        names += std::string("using Model") + name + " = " + metal.substr(start + 1, at - start - 1) + "_" + name + ";\n";
    }
    return metal + "\n" + names + kMesh;
}

} // namespace nemi::render::model_draw_text
