#pragma once
// The text of engine/render/shaders/model_draw.fdg for one variant. The slots of some textures depend on what else the variant has, so the
// text from Fledge gives them numbers from 41 on, and `place` puts the real ones there.
#include "engine/render/ModelGraphText.h"
#include "engine/render/ShaderText.h"
#include <cctype>
#include <string>

namespace nemi::render::model_draw_text {

struct Slots {
    int atlas = -1;        // of the virtual texture; its table is in the next one
    int boxes = -1;        // of the light from everywhere (GiDynamic.h)
    int boxesUniform = 6;
    int rooms = -1;        // of the reflection probes
    bool macro = false;    // the program `macro`: what of its slots a variant has is known by the defines (model_macro.fdg)
    bool tileCentre = false; // the first picture gets what is told about the pixel, and none its colour
};
inline constexpr int kAtlasUniform = 6;
inline constexpr int kTileStandIn = 49, kTileUniform = 7;
inline constexpr int kNativeCentre = 1, kNativeReceiver = 4; // of macro::TileModelPass

// What a variant of the program `macro` has: engine/render/shaders/model_macro.fdg.
struct Macro {
    int mode = 0; // 1 only the look, 2 grains, 3 heights, 4 both
    int side = 0; // of the edge of two materials: 1 the one below, 2 the loose one above
    int owner = 0; // whose grains the edge follows: 2, 4 as `mode`
    int kind = 0, ownerKind = 0; // GrainProfile::layoutVersion where the text is made for one
    int tile = 0; // TileModelPass
    bool sediment = false, slab = false, graph = false;
};

inline std::string macroDefines(const Macro& m) {
    const auto number = [](const char* name, int value) { return std::string("#define ") + name + " " + std::to_string(value) + "\n"; };
    std::string text = number("NEMI_MACRO", m.mode) + number("NEMI_MACRO_SIDE", m.side) + number("NEMI_MACRO_OWNER", m.owner) + number("NEMI_TILE_PASS", m.tile);
    if (m.kind >= 2) text += number("NEMI_MACRO_KIND", m.kind);
    if (m.ownerKind >= 2) text += number("NEMI_MACRO_OWNER_KIND", m.ownerKind);
    if (m.sediment) text += number("NEMI_MACRO_SEDIMENT", 1);
    if (m.slab) text += number("NEMI_MACRO_SLAB", 1);
    if (m.graph) text += number("NEMI_MACRO_GRAPH", 1);
    return text;
}

using shader_text::replaceAll, shader_text::moveTexture, shader_text::moveUniform;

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
    if (slots.macro) {
        moveUniform(fragment, metal, 45, 6);
        moveTexture(fragment, metal, 45, 13);
        moveUniform(fragment, metal, 46, 6);
        moveUniform(fragment, metal, 47, 4);
        moveTexture(fragment, metal, 47, 7);
        moveTexture(fragment, metal, 48, 15);
        moveUniform(fragment, metal, kTileStandIn, kTileUniform);
    }
    if (slots.tileCentre) {
        if (metal) replaceAll(fragment, "[[color(1)]]", "[[color(0)]]");
        else replaceAll(fragment, "layout(location = 1) out", "layout(location = 0) out");
    }
}

// The block of a tile in the vertex shader of GLSL. The text of Metal has both shaders, so `place` has moved it there.
inline void placeVertex(std::string& vertex) { moveUniform(vertex, false, kTileStandIn, kTileUniform); }

// The graph of a surface that rays meet: `functions` is the text of MacroSurfaceRayGpu.h.
inline void placeSurfaceRay(std::string& fragment, bool metal, const std::string& functions) {
    const std::string v2 = metal ? "float2" : "vec2";
    // $name is the variable of that name nearest before the place: the compiler may have put a number after it.
    const auto fill = [&](const std::string& mark, std::string code) {
        const auto at = fragment.find(mark);
        if (at == std::string::npos) throw std::logic_error("the model shader has no place for the graph of a surface");
        const auto word = [](const std::string& text, size_t from) {
            size_t end = from;
            while (end < text.size() && (std::isalnum(static_cast<unsigned char>(text[end])) || text[end] == '_')) ++end;
            return text.substr(from, end - from);
        };
        for (auto name = code.find('$'); name != std::string::npos; name = code.find('$', name)) {
            const std::string wanted = word(code, name + 1);
            const auto known = fragment.rfind(" " + wanted, at);
            if (known == std::string::npos) throw std::logic_error("the model shader has no " + wanted);
            code.replace(name, wanted.size() + 1, word(fragment, known + 1));
        }
        fragment.replace(at, mark.size(), code);
    };
    const auto first = fragment.find("/*surface_size*/");
    if (first == std::string::npos) throw std::logic_error("the model shader has no place for the graph of a surface");
    // Before the function that has the first place: its head is the last line that begins with a word and opens a brace.
    auto head = first;
    do head = fragment.rfind('\n', head - 1);
    while (head != std::string::npos && (fragment[head + 1] == ' ' || fragment[head + 1] == '#' || fragment[head + 1] == '/' || fragment[head + 1] == '\n'));
    fragment.insert(head + 1, functions + "\n");
    fill("/*surface_size*/", "{" + v2 + " m=srMetric();$sr_size.x=m.x;$sr_size.y=m.y;$sr_size.z=srBound();}");
    fill("/*surface_weight*/", "$sr_weight=srPresentationWeight($sr_fp,$sr_cosine);");
    fill("/*surface_ray*/", "{SurfaceRayShaderResult r=srTrace($sr_q,$sr_d);$sr_hit=r.hit;$sr_normal=r.normal;}");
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
