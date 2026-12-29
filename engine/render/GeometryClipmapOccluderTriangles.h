// Bounded CPU extraction for the exact selected ordinary clipmap lattice.
// No GPU mesh, no new terrain source, no camera-frustum pruning of casters.
#pragma once
#include "engine/render/GeometryClipmapMaskedCoverage.h"
#include "engine/render/GeometryClipmapBakedMorph.h"

namespace nemi::render {
inline constexpr size_t kGeometryClipmapOccluderTriangleLimit=8192;
inline constexpr size_t kGeometryClipmapOccluderExpandedLimit=65536;
struct GeometryClipmapOccluderTriangle {
    std::array<std::array<float,3>,3> vertices{};
};

std::optional<std::vector<GeometryClipmapOccluderTriangle>>
extractGeometryClipmapMaskedOccluders(GeometryClipmapHeightPages& pages,
        const GeometryClipmapBlockTemplates& mesh,const GeometryClipmapHeightWindow& window,
        const GeometryClipmapMaskedPlan& mask,GeometryClipmapRenderOriginCm origin,
        size_t maxTriangles=kGeometryClipmapOccluderTriangleLimit,
        std::span<const float> displacement={},const GeometryClipmapBakedMorph* baked=nullptr);
} // namespace nemi::render
