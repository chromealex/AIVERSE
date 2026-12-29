// The ground and the forests near the horizon as one ordinary Model: a primitive for the ground and one for all pieces of forest, which share one picture.
#pragma once
#include "engine/render/Model.h"
#include "engine/render/TerraWeaveHorizonClip.h"
#include "engine/render/TerraWeaveVertexWind.h"
#include <cstddef>
#include <cstdint>
#include <memory>

namespace nemi::terraweave {

struct HorizonModelBuildStats {
    size_t clippedQuads = 0;
    size_t clippedTriangles = 0;
    bool clipBudgetFallback = false;
    size_t weldedVertices = 0;
    int32_t maxWeldHeightDeltaCm = 0;
    size_t smoothedNearNormals = 0;
    size_t matchedAuthoredNearNormals = 0; // with the light of the near ground itself
    bool nearWeldSlopeFallback = false;
};

// Null if there is nothing to draw.
std::unique_ptr<render::Model> makeHorizonModel(const HorizonBake& bake, HorizonModelBuildStats* stats = nullptr, bool lumaForestCasters = false);

} // namespace nemi::terraweave
