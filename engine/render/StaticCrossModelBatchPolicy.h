#pragma once
// GPU-page compatibility for opt-in static CPU MDI batching.
//
// Each model keeps its own primitive, transform, culling, LOD selection and
// source material. Only *after* view selection can compatible rigid primitives
// from different models sharing a GPU geometry arena join one MDI submission.
// Material/pipeline equivalence is checked separately by Renderer3D; the groups and their order are made by DrawOrder.h.
#include "Model.h"
#include <cstdlib>
#include <cstring>

namespace nemi::render {

// Temporary correctness gate: enable only after Vulkan direct/indirect pixel
// parity has been verified for rigid pooled models with nonzero baseVertex.
// This controls neither arbitrary RHI draws nor Metal GPU ICB.
inline bool vulkanPooledMdiAddressingEnabled() {
    static const bool enabled = [] {
        const char* setting = std::getenv("NEMI_VULKAN_POOLED_MDI");
        return setting && std::strcmp(setting, "1") == 0;
    }();
    return enabled;
}

inline bool staticCrossModelPageCompatible(const Model& a, const Model& b) {
    return &a != &b &&
        a.geometryPoolPage && b.geometryPoolPage &&
        a.geometryPoolPage == b.geometryPoolPage &&
        a.vb.valid() && a.ib.valid() &&
        a.vb == b.vb && a.ib == b.ib &&
        !a.geometry && !b.geometry;
}

} // namespace nemi::render
