// TerraWeave close-up: what a plant shows from a few metres down to two centimetres.
// The sprig on a card and the sprig here are the same LeafSprig, and both read the same few leaf skins, so
// a close-up replaces a card without a change of shape, spots or veins: it only adds.
//   sprigMacroMesh   real leaves with their outline, stems, spines, hairs
//   paintLeafSheet   the skins of a species, four leaves in a square, a tenth of a millimetre a pixel
//   paintLeafMicro   repeating skin of 8 mm: cells, stomata, feet of hairs
//   paintBarkMicro   repeating bark of 20 cm: plates, cracks, moss and lichen
//   paintPalmBark    repeating stem of a palm: scars of fallen leaves, cracks along the stem
//   colourBark       either of them as base colour and occlusion with roughness
// Presentation only.
#pragma once
#include "engine/world/TerraWeaveArborMesh.h"
#include "engine/world/TerraWeaveSprigAtlas.h"
#include <array>

namespace nemi::terraweave {

// Material 0 twigs and spines, 1 leaves. uv of a leaf: its skin in the sheet; of a twig: metres / 0.2.
// Centimetres, the frame of the card: stem from the origin along +y, upper side to +z.
inline ArborMesh sprigMacroMesh(const LeafSprig& sprig) { return fledge::sprigMesh(sprig); }

inline void paintLeafSheet(SprigAtlas& out, const LeafSprig& sprig, int firstRow = 0, int lastRow = 1 << 30) { fledge::paintLeafSheet(out, sprig, firstRow, lastRow); }

// Both repeat. colour: r brightness around .5 (multiply by twice), g and b see below; normal +y up.
inline void paintLeafMicro(SprigAtlas& out, bool blade) { fledge::paintLeafMicro(out, blade); } // 8 mm; g opening of a stoma, b hair
// 20 cm; g moss, b lichen. rough 0 a smooth bark with pores (birch, young wood) .. 1 deep plates (old oak).
inline void paintBarkMicro(SprigAtlas& out, float rough, uint64_t seed = 1) { fledge::paintBarkMicro(out, rough, seed); }
// Same channels as paintBarkMicro. sizeCm: side of the square, rings: leaf scars in it.
inline void paintPalmBark(SprigAtlas& out, float sizeCm, int rings, uint64_t seed = 1) { fledge::paintPalmBark(out, sizeCm, rings, seed); }

inline constexpr std::array<float, 3> kPalmWood{.20f, .178f, .148f}; // grey stem of a coconut palm, linear
// wood: linear colour of the bare bark. Display colours out, r occlusion, g roughness.
inline void colourBark(const SprigAtlas& tile, std::array<float, 3> wood, std::vector<uint8_t>& colour, std::vector<uint8_t>& surface) {
    colour.assign(tile.colour.size(), 255);
    surface.assign(tile.colour.size(), 255);
    fledge::colourBark(tile.colour, wood, colour, surface);
}

} // namespace nemi::terraweave
