// Presentation caster roster shared by the existing Luma and world owners.
#pragma once
#include "engine/render/GeometryClipmapCoverage.h"
#include "engine/render/GiGpuBvh.h"
#include <optional>
#include <span>
#include <functional>
#include <vector>

namespace aiverse::render {
struct GeometryClipmapLumaSceneCaster {
    GiGpuBvhTri triangle{};
    // Only the replaceable ground-heightfield owner may carry this tile
    // identity. Protected cave/mesh/STRATA/objects remain untagged.
    std::optional<GeometryClipmapTileKey> fallbackHeightfieldTile;
};
struct GeometryClipmapLumaSceneCasters {
    std::span<const GeometryClipmapLumaSceneCaster> triangles;
    GeometryClipmapRenderOriginCm origin{};
    bool complete=false; // explicit host certification; not inferred here
};
// Synchronous exact-mask source; borrowed until publication only. The
// collector owns its output, not the scene or GPU resources.
struct GeometryClipmapMaskedPlan;
using GeometryClipmapLumaCasterSource=std::function<bool(const GeometryClipmapMaskedPlan&,
        GeometryClipmapRenderOriginCm,std::vector<GeometryClipmapLumaSceneCaster>&,size_t)>;
} // namespace aiverse::render
