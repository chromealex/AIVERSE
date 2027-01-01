#pragma once
// Which of the programs of engine/render/shaders/terrain.fdg draws the ground.
#include "engine/render/shaders/generated/terrain.h"

namespace nemi::game {

struct TerrainProgram {
    int tier = 0;              // 0: colours of the corners, 1: materials, 2: with relief and cliffs from three sides
    bool detail = false;       // the slope of each pixel comes from a texture
    bool sharedUnits = false;  // the textures of the detail are at 4 and 14: OpenGL has 16 units. Up to tier 1
    bool normalAtlas = false;  // tier 2: the relief of the four materials is one texture, at 9
    bool bounce = false;       // light from boxes of probes, at 21
    bool compact = false;      // the same at 8, without baked light and shadows of hills. Tier 0
    bool singleCompare = false; // one read of the map of the sun. Tier 0
    bool pages = false;        // shadows of the sun from pages, at 25 and 26 (Metal, Vulkan)
    bool splitPages = false;   // what moves has its own, at 27 and 28
};

inline render::Program terrainProgram(const TerrainProgram& p) {
    namespace t = render::terrain;
    using Make = render::Program (*)();
    const auto of = [&](Make low, Make medium, Make high) { return (p.tier <= 0 ? low : p.tier == 1 ? medium : high)(); };
    if (p.compact) return t::compact();
    if (p.splitPages) return p.detail ? of(t::split_detail, t::split_detail_textured, t::split_detail_fine) : of(t::split, t::split_textured, t::split_fine);
    if (p.pages) return p.detail ? of(t::pages_detail, t::pages_detail_textured, t::pages_detail_fine) : of(t::pages, t::pages_textured, t::pages_fine);
    if (p.bounce) return p.detail ? of(t::bounce_detail, t::bounce_detail_textured, t::bounce_detail_fine) : of(t::bounce, t::bounce_textured, t::bounce_fine);
    if (p.detail) return p.sharedUnits ? of(t::shared, t::shared_textured, t::shared_textured) : of(t::detail, t::detail_textured, t::detail_fine);
    if (p.singleCompare && p.tier <= 0) {
        render::Program text = t::plain();
        text.fragment.insert(0, "#define NEMI_MOBILE_SINGLE_COMPARE 1\n");
        return text;
    }
    return of(t::plain, t::textured, p.normalAtlas ? t::fine_atlas : t::fine);
}

} // namespace nemi::game
