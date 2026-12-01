// Presentation caster roster shared by the existing Luma and world owners.
#pragma once
#include "engine/render/GeometryClipmapCoverage.h"
#include "engine/render/GiGpuBvh.h"
#include <optional>
#include <span>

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
} // namespace aiverse::render
