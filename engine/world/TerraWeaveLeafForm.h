// TerraWeave leaves as real blades: the outline is geometry, the surface is a function.
// One LeafForm describes a species. engine/fledge/leaf.fdg gives the outline, the relief, brightness, transmission and
// roughness at any point down to stomata, so every level of detail (a card photographed from the blade, a mesh, a
// close-up) shows the same leaf and only adds to it.
// The brightness carries no hue: the colour of a leaf belongs to its owner (season, star, species).
// Presentation only: floats, never authoritative.
#pragma once
#include "engine/world/fledge/Plants.h"

namespace nemi::terraweave {

enum class LeafKind : int32_t { Broad, Blade, Needle, Bipinnate };

struct LeafForm {
    LeafKind kind = LeafKind::Broad;
    float lengthCm = 10.5f, widthCm = 6.2f, petioleCm = .8f;
    float widest = .5f;      // where the blade is widest, 0 base .. 1 tip
    float shoulder = .85f;   // <1 full ends, >1 pointed ends
    int32_t lobes = 0;           // rounded lobes on each side
    float lobeDepth = 0;     // 0..0.9
    float teeth = 0;         // depth of a serrated edge
    int32_t toothCount = 0;
    int32_t veins = 7;           // secondary veins on each side (Blade: parallel veins)
    float veinRise = .75f;   // forward run of a secondary vein per unit of width
    float fold = .25f;       // V along the midrib
    float curl = .22f;       // bend towards the tip
    float gloss = .5f;       // 0 dull, 1 waxy
    float hair = .15f;       // felt on the surface
    int32_t pinnae = 0, leaflets = 0; // Bipinnate: pairs of each
    int32_t hand = 0;            // a leaf cut like a hand: 1 maple, 2 plane; the outline is a table
    int32_t fingers = 0;         // leaflets that fan from the end of one stalk (horse chestnut)
};

inline LeafForm leafForm(std::string_view species) { return fledge::leafForm(species); }

} // namespace nemi::terraweave
