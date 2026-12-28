// Fog of war styles shared by every fog renderer: the draped Fog Sheet (fog_sheet.fdg), heightfield terrain
// (terrain.fdg) and planet surfaces (planet.fdg), all with engine/render/shaders/fog_of_war.fdg. One look (VisibilityLook: rules / game.json
// "fogOfWar", presets classic / memory / clouds / paper / tactical / pixel) packs into seven vec4, so all
// three paths draw the same style.
//
// Field value v (R8 texture, faded and blurred by VisibilityField): 0 never seen, 0.5 explored (remembered), 1 in
// sight. The cover is what lies over unexplored ground (flat colour, clouds, parchment, tactical grid); the
// explored ground is washed with its own colour and, where the renderer shades the ground itself (terrain and
// planets), graded: desaturated, tinted and darkened like an old memory. The Fog Sheet is an alpha-blended overlay
// and cannot read the colour under it, so there the grade becomes a wash of its tint (same hue, no desaturation).
//
// Rendering only: nothing here feeds the simulation (no GPU twin; the per-cell vision it shows has one).
#pragma once
#include <chrono>
#include <cstring>

namespace nemi::view {

struct VisibilityLook;

// Named looks (VisibilityField.cpp applyFogPreset); "preset" in rules / game.json "fogOfWar".
struct FogPresetInfo { const char* id; const char* name; const char* description; };
inline constexpr FogPresetInfo kFogPresets[] = {
    {"classic", "Classic", "dark cover over the unknown, dimmed explored ground"},
    {"memory", "Grey memory", "remembered ground greyed and cold, live colour only in sight"},
    {"clouds", "Clouds", "drifting clouds over the unknown, haze over the remembered"},
    {"paper", "Paper map", "parchment with an ink edge, memory in sepia"},
    {"tactical", "Tactical", "dark grid over the unknown, hologram memory, glowing sight rim"},
    {"pixel", "Pixel cells", "hard cells with dithered edges, retro"},
};

// std140-compatible: 7 x vec4, the same order in every uniform block that embeds it.
struct FogStyleGpu {
    float cover[4];      // rgb cover colour (display sRGB), a: unexplored opacity
    float explored[4];   // rgb wash over explored ground, a: its opacity
    float edge[4];       // rgb rim on the sight boundary, a: strength
    float pattern[4];    // x pattern (0 flat, 1 clouds, 2 paper, 3 tactical grid, 4 pixel dither), y scale, z noise, w time
    float grade[4];      // x desaturate, y darken, z scanlines, w hard cells (1)
    float tint[4];       // rgb grade tint, a: rim width (0..1 of the field ramp)
    float cover2[4];     // rgb second cover colour (cloud shade, paper ink / hatching, grid lines), a: pattern contrast
};
static_assert(sizeof(FogStyleGpu) == 7 * 16, "FogStyleGpu: 7 vec4");

// Animation clock for renderers without a scene time (seconds since first use; presentation only).
inline double fogStyleClock() {
    static const auto t0 = std::chrono::steady_clock::now();
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
}

// Pack a look for the shaders. `time` in seconds (wrapped by the caller); lowTier: no noise / animated patterns.
FogStyleGpu packFogStyle(const VisibilityLook& look, double time, bool lowTier);

} // namespace nemi::view
