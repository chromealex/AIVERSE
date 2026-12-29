// Writes the Metal texts that the engine puts together at run time into a directory: compute kernels, and the colour of models with a
// graph, in draws that the GPU makes itself and in the mesh stage. tools/fledge/metal_check.py reads them with clang.
#include "engine/compute/shaders/generated/all.h"
#include "engine/gfx/ColorSpace.h"
#include "engine/render/GroundTread.h"
#include "engine/render/MacroHistoryProgram.h"
#include "engine/render/ModelProgram.h"
#include "engine/render/TerraWeaveVertexWind.h"
#include "engine/render/WindRigShader.h"
#include "engine/render/graph/TextureGraph.h"
#include "tests/render/LandVariants.h"
#include <fstream>
#include <iostream>

namespace {
using namespace nemi;

std::string directory;

void write(std::string name, const std::string& text) {
    if (text.empty()) return; // no Metal in this build
    for (char& c : name)
        if (c == ' ') c = '_';
    std::ofstream(directory + "/" + name + ".metal") << text;
}

render::graph::Program graphProgram() {
    render::graph::Program graph;
    graph.textures.resize(2);
    graph.usesVirtualTexture = true;
    graph.msl = "float4 mixed=sg_input*SG_SAMPLE(sg_uv)+SG_TEXTURE0(sg_screen)*SG_SAMPLE_VIRTUAL(sg_uv*1.3f)+float4(sg_world+sg_object+sg_normal+sg_view,sg_time)*sg_color;\n";
    graph.vertexMsl = "float4 turned=SG_TEXEL0(1,2)+SG_TEXTURE_LOD1(sg_uv0,0.0f)*sg_anim+float4(sg_world+sg_object+sg_normal+sg_view,sg_time)*sg_color;\n";
    graph.outputs = {{"color", "mixed"}, {"roughness", "mixed"}, {"metallic", "mixed"}, {"occlusion", "mixed"}, {"emission", "mixed"}, {"normal", "mixed"},
                     {"subsurfaceColor", "mixed"}, {"thickness", "mixed"}, {"transmission", "mixed"}, {"vertexOffset", "turned"}, {"vertexNormal", "turned"}};
    return graph;
}

std::string line(const std::string& define) { return "#define " + define + "\n"; }

// What Renderer3DPipelines.cpp defines for a model.
std::string defines(int instances, int surfaces) {
    return line("NEMI_INST " + std::to_string(instances)) + line("NEMI_Q 2") + line("NEMI_GIQ 0") + line("STUDIO_DEBUG_VIEW 0") + line("NEMI_SURFACES " + std::to_string(surfaces));
}

void models() {
    const std::string whole = render::model_draw::whole::kMetal;
    if (whole.empty()) return;
    const auto prefix = gfx::colorShaderPrefix(true, true);
    const auto graph = graphProgram();
    for (const int instances : {1, 28}) {
        const auto some = std::to_string(instances);
        write("model_mesh_" + some, prefix + line("NEMI_MESH_STAGE 1") + defines(instances, 0) + line("NORMALMAP 1") + render::model_draw_text::withMesh(whole));
        write("model_table_" + some, prefix + line("NEMI_ICB_PBR 1") + line("GPU_INSTANCE_BUFFER 1") + defines(instances, 0) + line("NORMALMAP 1") + whole);
    }
    for (const int pages : {0, 1, 2})
        for (const bool inner : {false, true})
            for (const bool table : {false, true}) {
                auto text = line("NEMI_GRAPH 1") + (table ? line("NEMI_ICB_PBR 1") + line("GPU_INSTANCE_BUFFER 1") : line("NEMI_VERTEX_GRAPH 1")) + (inner ? line("NEMI_SUBSURFACE 1") : "") +
                            (pages ? line("NEMI_MODEL_VT 1") : "") + (pages == 2 ? line("NEMI_MODEL_VT_LEVELS 1") : "") + defines(1, 0) + whole;
                if (!table) render::model_graph::placeVertex(text, true, graph, 15);
                render::model_draw_text::placeGraph(text, true, graph, 15, pages, inner);
                render::model_draw_text::place(text, true, {pages ? 13 : -1, -1, 7, -1});
                write("model_graph_" + std::to_string(pages) + (inner ? "_inner" : "") + (table ? "_table" : ""), prefix + text);
            }
    auto light = line("DYNAMIC_GI 1") + line("NEMI_REFLECTION_PROBES 1") + defines(1, 0) + whole;
    render::model_draw_text::place(light, true, {-1, 13, 6, 14});
    write("model_light", prefix + light);
    std::string shadow = line("NEMI_VERTEX_GRAPH 1") + line("NEMI_GRAPH 1") + defines(1, 0) + render::model_shadow::whole::kMetal;
    render::model_graph::placeVertex(shadow, true, graph, 13);
    render::model_graph::placeShadow(shadow, true, graph, 13);
    write("model_shadow_graph", prefix + shadow);
}

// The graphs that the engine has itself: wind and grass under feet, with their functions from Fledge.
void engineGraphs() {
    const std::string whole = render::model_draw::whole::kMetal;
    if (whole.empty()) return;
    using render::wind::WindDebugView;
    const std::pair<const char*, std::shared_ptr<const render::graph::Program>> graphs[] = {
        {"wind_rig", render::wind::windRigGraph()},
        {"wind_rig_parts", render::wind::windRigDebugGraph(WindDebugView::Parts)},
        {"crown_near", terraweave::canopyWindGraph()},
        {"crown_far", terraweave::horizonSpatialWindGraph()},
        {"crown_field", terraweave::horizonExactFieldWindGraph()},
        {"ground_tread", render::treadGraph()}};
    for (const auto& [name, graph] : graphs) {
        auto text = line("NEMI_GRAPH 1") + line("NEMI_VERTEX_GRAPH 1") + defines(1, 0) + whole;
        render::model_graph::placeVertex(text, true, *graph, 13);
        render::model_draw_text::placeGraph(text, true, *graph, 13, 0, false);
        write(std::string("engine_graph_") + name, gfx::colorShaderPrefix(true, true) + text);
    }
}

// The history of MACRO with a pair of rays through one graph or two.
void macroHistory() {
    const auto graph = Json::parse(R"({"version":1,"size":64,"nodes":[
        {"id":"g","op":"macroGrains","inputs":[],"properties":{"tileMetresU":0.01,"tileMetresV":0.01,"featureMetresU":0.001,"featureMetresV":0.001,"jitter":0}},
        {"id":"h","op":"macroHeight","inputs":["g"],"properties":{"amplitudeMetres":0.0004,"reliefBoundMetres":0.001}},
        {"id":"n","op":"normal","inputs":["h"],"properties":{"normalMetric":"physical","tileMetresU":0.01,"tileMetresV":0.01,"reliefBoundMetres":0.001}}
    ],"outputs":{"height":"h","normal":"n"}})");
    const auto relief = render::macro::SurfaceRayProgram::compile(render::texture_graph::compile(graph));
    if (!relief) throw std::runtime_error("no relief for the history of MACRO");
    const auto prefix = gfx::colorShaderPrefix(true, true);
    write("macro_history_store", prefix + render::macro_history::storing(13 * 16).metal);
    for (const int faces : {0, 2, 16, 128})
        write("macro_history_" + std::to_string(faces), prefix + render::macro_history::texts({241 * 16, &*relief, nullptr, faces}).metal);
    write("macro_history_two", prefix + render::macro_history::texts({241 * 16, &*relief, &*relief, 0}).metal);
    write("macro_history_none", prefix + render::macro_history::texts({241 * 16}).metal);
}

// Surfaces that show grains and heights, their tiles, edges and slabs.
void macro() {
    const auto prefix = gfx::colorShaderPrefix(true, true);
    const auto add = [&](const std::string& name, const render::ModelVariant& v) { write("macro_" + name, prefix + render::modelTexts(v).metal); };
    render::ModelVariant ordinary;
    ordinary.normalMap = true;
    for (int mode = 0; mode <= 4; ++mode) {
        const auto number = std::to_string(mode);
        auto v = ordinary;
        v.macro.mode = mode;
        for (const auto capture : {render::ModelVariant::Capture::None, render::ModelVariant::Capture::Material, render::ModelVariant::Capture::Surface}) {
            v.capture = capture;
            if (mode) add(number + "_" + std::to_string(int(capture)), v);
        }
        v.capture = render::ModelVariant::Capture::None;
        for (int tile = 1; tile <= 4; ++tile) {
            v.macro.tile = tile;
            add(number + "_tile_" + std::to_string(tile), v);
        }
        v.macro.tile = 0;
        if (!mode) continue;
        v.subsurface = v.macro.sediment = true;
        v.pictures = 2;
        add(number + "_sediment", v);
        v = ordinary;
        v.macro.mode = mode;
        v.gpuBuffer = true;
        v.instances = 32;
        write("macro_" + number + "_table", prefix + line("NEMI_ICB_PBR 1") + render::modelTexts(v).metal);
    }
    for (const int side : {1, 2}) {
        auto v = ordinary;
        v.macro = {.mode = 4, .side = side, .owner = 4, .kind = side == 1 ? 10 : 3, .ownerKind = 10};
        add("side_" + std::to_string(side), v);
    }
    auto slab = ordinary;
    slab.macro.slab = true;
    add("slab", slab);
}

// The ground of a large world.
void land() {
    const auto prefix = gfx::colorShaderPrefix(true, true);
    for (const auto& [name, variant] : test::landVariants()) write(name, prefix + render::landTexts(variant).metal);
}
} // namespace

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "fledge_metal_texts DIRECTORY\n";
        return 2;
    }
    directory = argv[1];
    for (const bool exact : {false, true})
        for (const auto& [name, kernel] : compute::allKernels(exact)) write(std::string("kernel_") + name + (exact ? "_exact" : ""), kernel.metal);
    models();
    macroHistory();
    engineGraphs();
    macro();
    land();
    return 0;
}
