#pragma once
// The shaders of one variant of the model shader: what the renderer asks for (Renderer3DPipelines.cpp) and the texts that make it, from
// engine/render/shaders/model_draw.fdg and model_shadow.fdg.
#include "engine/gfx/GpuIcbMacroContract.h"
#include "engine/render/MacroSurfaceRayText.h"
#include "engine/render/ModelDrawText.h"
#include "engine/render/shaders/generated/model_draw.h"
#include "engine/render/shaders/generated/model_shadow.h"

namespace nemi::render {

struct ModelVariant {
    enum class Pages { None, One, Levels };        // the virtual texture of the material: one mip level or all of them
    enum class Capture { None, Material, Surface }; // a picture of what the material is, in place of its light

    int instances = 1; // how many the block for them has
    int quality = 2;   // MaterialQuality
    bool shadow = false;
    bool gpuBuffer = false; // the GPU chose the instances, for Metal
    bool opaqueUnlit = false, singleCompare = false;
    bool skinned = false, baked = false, morph = false;
    bool normalMap = false, environment = false, mask = false, alphaR8 = false;
    bool materialPalette = false, instancePalette = false, lodFade = false;
    bool outline = false, maskPass = false, drawCallView = false;
    int studioView = 0;
    bool lightmap = false, probes = false, bakedLow = false;
    bool boxes = false; // the light from everywhere
    bool subsurface = false;
    int pictures = 0; // more than the colour: SurfaceGBuffer.h
    bool oldPose = false;
    bool sunPages = false, sunPagesSplit = false, pageLamps = false;
    Capture capture = Capture::None;
    Pages pages = Pages::None;

    const graph::Program* graph = nullptr;
    bool graphInTable = false;    // Metal reads its textures from the table of a draw that the GPU made
    bool graphOnlyPoints = false; // that of the wind

    model_draw_text::Macro macro;
    const macro::SurfaceRayText *rayGlsl = nullptr, *rayMetal = nullptr; // the graph of a surface that rays meet

    // Texture slots, for what the variant has.
    int graphSlot = 13, atlasSlot = -1, boxesSlot = -1, roomsSlot = -1;

    // The program of the surfaces that show grains and heights.
    bool usesMacro() const { return !shadow && (macro.mode || macro.slab || macro.side || macro.tile || macro.graph); }
};

struct ModelTexts {
    std::string vertex, fragment, metal;
};

inline std::string modelDefines(const ModelVariant& v) {
    const auto on = [](const char* name) { return std::string("#define ") + name + " 1\n"; };
    const auto number = [](const char* name, int value) { return std::string("#define ") + name + " " + std::to_string(value) + "\n"; };
    std::string text = number("NEMI_INST", v.instances);
    if (v.gpuBuffer) {
        text += on("GPU_INSTANCE_BUFFER");
        if (v.macro.mode) text += gfx::gpuIcbMacroModeDefine(uint8_t(v.macro.mode));
    }
    if (v.opaqueUnlit) text += on("NEMI_OPAQUE_UNLIT");
    if (v.singleCompare) text += on("NEMI_MOBILE_SINGLE_COMPARE");
    if (v.skinned) text += on("SKINNED");
    if (v.baked) text += on("BAKED");
    if (v.morph) text += on("MORPH");
    if (v.normalMap) text += on("NORMALMAP");
    if (v.environment) text += on("NEMI_MODEL_ENVIRONMENT");
    if (v.roomsSlot >= 0) text += on("NEMI_REFLECTION_PROBES") + "#define REFLECTION_PROBE_SLOT " + std::to_string(v.roomsSlot) + "\n";
    if (v.mask) text += on("ALPHAMASK");
    if (v.alphaR8) text += on("VIRTUAL_ALPHA_MASK");
    if (v.pages != ModelVariant::Pages::None) text += on("NEMI_MODEL_VT");
    if (v.graph && v.graphInTable) text += on("NEMI_SG_ICB_GRAPH") + number("NEMI_SG_TEXTURE_COUNT", int(v.graph->textures.size()));
    if (v.materialPalette) text += on("MATERIAL_PALETTE");
    if (v.instancePalette) text += on("MATERIAL_INSTANCE_PALETTE");
    if (v.lodFade) text += on("LODFADE");
    if (v.outline) text += on("OUTLINE");
    if (v.maskPass) text += on("SELECTION_MASK");
    if (v.drawCallView) text += on("DRAW_CALL_VIEW");
    if (v.capture != ModelVariant::Capture::None)
        text += on((std::string(v.macro.mode >= 2 ? "NEMI_CHECKED_" : "LUMAWEAVE_") + (v.capture == ModelVariant::Capture::Surface ? "SURFACE" : "MATERIAL")).c_str());
    if (v.studioView || !v.shadow) text += number("STUDIO_DEBUG_VIEW", v.studioView);
    if (v.lightmap) text += on("LIGHTMAP");
    if (v.probes) text += on("PROBES");
    if (v.boxes) text += on("DYNAMIC_GI");
    if (v.lightmap || v.probes) text += number("NEMI_GIQ", v.bakedLow ? 1 : 2);
    text += number("NEMI_Q", v.quality);
    if (v.skinned || v.baked) text += number("NEMI_BONES", v.skinned ? 240 : 20);
    if (v.shadow) {
        if (v.graph) text += on("NEMI_VERTEX_GRAPH") + on("NEMI_GRAPH");
        return text;
    }
    text += number("NEMI_SURFACES", v.pictures);
    if (!v.lightmap && !v.probes) text += number("NEMI_GIQ", 0);
    if (v.materialPalette && !v.skinned && !v.baked) text += number("NEMI_BONES", 128);
    if (!v.subsurface && !v.graph && v.pages == ModelVariant::Pages::None && !v.lightmap && !v.probes) text += on("NEMI_ORDINARY");
    if (v.oldPose) text += on("NEMI_OLD_POSE");
    if (v.subsurface) text += on("NEMI_SUBSURFACE");
    if (v.pages == ModelVariant::Pages::Levels) text += on("NEMI_MODEL_VT_LEVELS");
    if (v.graph && !v.graphOnlyPoints) text += on("NEMI_GRAPH");
    // Metal takes no texture of a vertex graph in draws that the GPU makes itself.
    if (v.graph && !v.graphInTable) text += on("NEMI_VERTEX_GRAPH");
    if (v.sunPages) text += on("NEMI_SUN_PAGES");
    if (v.sunPagesSplit) text += on("NEMI_SUN_PAGES_SPLIT");
    if (v.pageLamps) text += on("NEMI_PAGE_LAMPS");
    if (v.usesMacro()) text += model_draw_text::macroDefines(v.macro);
    return text;
}

// metal: also the text for Metal. A build without its texts leaves that empty.
inline ModelTexts modelTexts(const ModelVariant& v, bool metal = true) {
    const std::string defines = modelDefines(v);
    const bool macro = v.usesMacro();
    const std::string source = !metal ? "" : v.shadow ? model_shadow::whole::kMetal : macro ? model_draw::macro::kMetal : model_draw::whole::kMetal;
    metal = !source.empty();
    ModelTexts texts;
    texts.vertex = defines + (v.shadow ? model_shadow::whole::kVertex : macro ? model_draw::macro::kVertex : model_draw::whole::kVertex);
    texts.fragment = defines + (v.shadow ? model_shadow::whole::kFragment : macro ? model_draw::macro::kFragment : model_draw::whole::kFragment);
    if (metal) {
        // The backend knows by these lines what its own draws can use.
        if (!v.shadow) texts.metal = "#define NEMI_MODEL_SSR 1\n";
        if (!v.shadow && v.pictures) texts.metal += "#define NEMI_SURFACE_GBUFFER 1\n";
        if (macro && v.macro.mode >= 3) texts.metal += "#define NEMI_MACRO_MDI_HEIGHT 1\n";
        if (macro && v.macro.tile == model_draw_text::kNativeReceiver) texts.metal += "#define NEMI_MACRO_NATIVE_RECEIVER_ICB 1\n";
        texts.metal += defines + source;
    }
    const bool pages = v.pages != ModelVariant::Pages::None;
    const model_draw_text::Slots slots{pages ? v.atlasSlot : -1, v.boxes ? v.boxesSlot : -1, pages || v.macro.mode ? 7 : 6, v.roomsSlot, macro,
        v.macro.tile == model_draw_text::kNativeCentre};
    for (const bool msl : {false, true}) {
        if (msl && !metal) continue;
        std::string &fragment = msl ? texts.metal : texts.fragment, &vertex = msl ? texts.metal : texts.vertex;
        if (v.graph && !v.graphInTable) model_graph::placeVertex(vertex, msl, *v.graph, v.graphSlot);
        if (v.shadow) {
            if (v.graph) model_graph::placeShadow(fragment, msl, *v.graph, v.graphSlot);
            continue;
        }
        if (v.graph && !v.graphOnlyPoints) model_draw_text::placeGraph(fragment, msl, *v.graph, v.graphSlot, int(v.pages), v.subsurface);
        if (v.macro.graph) macro::placeSurfaceRay(fragment, msl ? *v.rayMetal : *v.rayGlsl);
        model_draw_text::place(fragment, msl, slots);
    }
    if (macro && v.macro.tile) model_draw_text::placeVertex(texts.vertex);
    return texts;
}

} // namespace nemi::render
