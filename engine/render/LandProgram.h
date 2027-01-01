#pragma once
// The shaders of one variant of the ground of a large world: what GeometryClipmapGpuRenderer.h asks for and the texts that make it, from
// engine/render/shaders/land.fdg.
#include "engine/render/ShaderText.h"
#include "engine/render/shaders/generated/land.h"
#include <cstddef>
#include <cstdint>
#include <string>

namespace nemi::render {

struct LandVariant {
    enum class Shows { Light, Material, Surface, Pages, Plain, Depth };
    // What of MACRO stands out of the mesh: grains; also heights; what the points of the mesh left out of heights that it has.
    enum class Relief { None, Grains, Heights, Rest };

    Shows shows = Shows::Light;
    bool seam = false;    // the meshes between two grids
    bool pages = false;   // the materials are virtual textures
    bool farMaps = false; // cells beyond the near map
    bool look = false;    // fine colours of MACRO
    bool lamps = false;
    bool tile = false, tileCentre = false; // a part of the picture again with more pixels; only what is told about each
    Relief relief = Relief::None;          // not with lamps
    bool tileCandidate = false;            // a tile over another one, that counts where MACRO stands out

    constexpr bool lit() const { return shows == Shows::Light || shows == Shows::Material || shows == Shows::Surface; }
    // The pixels look for the relief and change their depth. The tile below the others only says where it may be.
    constexpr bool traces() const { return relief != Relief::None && (!tile || tileCentre || tileCandidate); }
};

struct LandTexts {
    std::string vertex, fragment, metal;
};

inline constexpr int kLandHeights = 1, kLandLampsUniform = 6, kLandGrainsUniform = 6, kLandReliefSlot = 14;
inline constexpr int landFarSlot(bool pages) { return pages ? 13 : 7; }
inline constexpr int landLampsSlot(bool pages, bool farMaps) { return landFarSlot(pages) + (farMaps ? 1 : 0); }
// What picks a variant with materials in the tables of the renderer.
inline constexpr size_t landKey(bool seam, bool pages, bool farMaps, bool look) { return size_t(seam) + 2u * size_t(farMaps) + 4u * size_t(look) + 8u * size_t(pages); }

// What LumaWeave takes from the ground: the colour of the material, and its direction with roughness.
inline constexpr uint8_t kGeometryClipmapMaterialReceiver = 1u, kGeometryClipmapSurfaceReceiver = 2u, kGeometryClipmapReceivers = 3u;
inline constexpr bool validGeometryClipmapReceivers(uint8_t mask) { return mask && !(mask & ~kGeometryClipmapReceivers); }
inline constexpr size_t landReceiverKey(bool surface, bool seam, bool pages, bool farMaps, bool look) { return landKey(seam, pages, farMaps, look) + 16u * size_t(surface); }
inline constexpr size_t landReliefReceiverKey(bool surface, bool seam, bool heights) { return size_t(seam) + 2u * size_t(heights) + 4u * size_t(surface); }

inline LandTexts landTexts(const LandVariant& v) {
    using Shows = LandVariant::Shows;
    const auto on = [](bool is, const char* name) { return is ? std::string("#define ") + name + " 1\n" : std::string(); };
    const std::string defines = "#define NEMI_LAND_GRAINS " + std::to_string(int(v.relief)) + "\n#define NEMI_LAND_CAPTURE " + std::string(v.shows == Shows::Material ? "1" : v.shows == Shows::Surface ? "2" : "0") + "\n" +
        on(v.seam, "NEMI_LAND_SEAM") + on(v.pages, "NEMI_LAND_PAGES") + on(v.farMaps, "NEMI_LAND_FAR") + on(v.look, "NEMI_LAND_LOOK") + on(v.lamps, "NEMI_LAND_LAMPS") +
        on(v.tile, "NEMI_LAND_TILE") + on(v.tileCentre, "NEMI_LAND_CENTRE") + on(v.tileCandidate, "NEMI_LAND_CANDIDATE") + on(v.traces(), "NEMI_LAND_TRACE");
    LandTexts texts;
    const auto take = [&](const char* vertex, const char* fragment, const char* metal) {
        texts.vertex = defines + vertex;
        texts.fragment = defines + fragment;
        if (*metal) texts.metal = defines + metal;
    };
    if (v.shows == Shows::Plain) take(land::plain::kVertex, land::plain::kFragment, land::plain::kMetal);
    else if (v.shows == Shows::Depth) take(land::depth::kVertex, land::depth::kFragment, land::depth::kMetal);
    else if (v.shows == Shows::Pages) take(land::pages::kVertex, land::pages::kFragment, land::pages::kMetal);
    else take(land::whole::kVertex, land::whole::kFragment, land::whole::kMetal);
    const int far = landFarSlot(v.pages && v.lit());
    for (const bool metal : {false, true}) {
        std::string &vertex = metal ? texts.metal : texts.vertex, &fragment = metal ? texts.metal : texts.fragment;
        shader_text::moveTexture(vertex, metal, 41, kLandHeights);
        shader_text::moveTexture(fragment, metal, 43, far);
        shader_text::moveTexture(fragment, metal, 44, landLampsSlot(v.pages, v.farMaps));
        shader_text::moveTexture(fragment, metal, 45, kLandReliefSlot);
        shader_text::moveUniform(fragment, metal, 8, kLandGrainsUniform);
        if (v.tileCentre) {
            if (metal) shader_text::replaceAll(fragment, "[[color(1)]]", "[[color(0)]]");
            else shader_text::replaceAll(fragment, "layout(location = 1) out", "layout(location = 0) out");
        }
    }
    return texts;
}

} // namespace nemi::render
