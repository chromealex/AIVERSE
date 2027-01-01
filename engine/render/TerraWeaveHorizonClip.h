// Cuts the ground that is near and loaded out of the coarse far ground, and finds its heights along the cut. Any generator of ground can use this.
#pragma once
#include "engine/world/TerraWeaveHorizon.h"
#include <array>
#include <cstdint>
#include <optional>
#include <vector>

namespace nemi::terraweave {

struct HorizonClipPoint { double x = 0, z = 0; };
struct HorizonClipTriangle {
    std::array<HorizonClipPoint, 3> corners{};
    uint32_t quadIndex = 0;
    uint8_t sourceHalf = 0; // which of the two triangles of the square
};
struct HorizonTerrainClipPlan {
    std::vector<uint8_t> touchedQuads; // of each square: whether `triangles` stand for it
    std::vector<HorizonClipTriangle> triangles; // at most maxNearClipTriangles
};

// Nothing if the near ground is not valid or would need too many triangles: then the squares stay whole.
std::optional<HorizonTerrainClipPlan> planHorizonNearGroundClipping(const HorizonBake& bake);

// Fills bake.nearSeamSamples with the heights and slopes of the near ground at every corner of the cut, so that nothing asks the scene later.
// If one height is missing, or the seam would be steeper than maxNearWeldSlopePermille, there are none.
void populateHorizonNearSeamSamples(HorizonBake& bake, const HorizonSurfaceSources* source);

} // namespace nemi::terraweave
