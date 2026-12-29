// FUR authoring kernel (engine/fledge/fur_coat.fdg). The undercoat is integrated in linear light before encoding
// a tileable opaque base texture. Runtime cost is independent of fiber density.
#pragma once
#include "engine/render/fledge/FurCoat.h"

namespace nemi::modeling {

using fledge::FurTile;
using fledge::FurSample;

inline bool validFurTile(const FurTile& t) {
    return (t.size == 64 || t.size == 128 || t.size == 256 || t.size == 512) &&
           t.columns >= 8 && t.columns <= t.size / 2 && t.rows >= 2 && t.rows <= t.size / 4 &&
           t.density >= 0 && t.density <= 1 && t.comb >= -1 && t.comb <= 1 &&
           t.occlusion >= 0 && t.occlusion <= 1 && t.variation >= 0 && t.variation <= 1 && (t.style == 0 || t.style == 1 || t.style == 2 || t.style == 3);
}

// UV cell coordinates.
inline FurSample furPoint(const FurTile& t, float x, float y) { return fledge::furSpot(t, x, y); }
inline FurSample furTexel(const FurTile& t, uint32_t index) { return fledge::furPixel(t, index); }
} // namespace nemi::modeling
