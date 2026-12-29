// Whole-cell masked coverage over immutable clipmap blocks. Blocks crossing
// a tile boundary are not clipped or guessed: keep the original tile unless
// complete non-overlapping triangle area and all exposed seams are certified.
#pragma once
#include "engine/render/GeometryClipmapBlocks.h"
#include "engine/render/GeometryClipmapCoverage.h"
#include "engine/render/GeometryClipmapSeamTransition.h"

namespace nemi::render {
struct GeometryClipmapMaskedSettings {
    GeometryClipmapRouteSettings route{};
    uint32_t maxBlocks=16384; // cap planner work across all levels
    GeometryClipmapTransitionSettings transition{};
};
struct GeometryClipmapMaskedPlan {
    GeometryClipmapHeightWindow window{};
    uint64_t coverageVersion=0;
    int64_t tileSpanCm=0;
    GeometryClipmapRouteReason reason=GeometryClipmapRouteReason::Disabled;
    std::vector<GeometryClipmapTileKey> suppressed;
    std::vector<GeometryClipmapBlockDraw> blocks;
    GeometryClipmapTransitionMesh transition;
    float morphCells=0.f;
    uint64_t transitionBlocks=0;
    uint64_t fallbackTriangles=0,fallbackDrawCalls=0,clipmapTriangles=0,clipmapDrawCalls=0;
    bool selected()const noexcept{return reason==GeometryClipmapRouteReason::Selected;}
};

// Optional masked spatial morph is pinned at every tile boundary; transition
// replacements use the identical morph reference for their interior vertices.
GeometryClipmapMaskedPlan planGeometryClipmapMaskedCoverage(
        const GeometryClipmapBlockTemplates& mesh,
        const GeometryClipmapHeightWindow& window,GeometryClipmapHeightStamp current,
        uint64_t coverageVersion,int64_t tileSpanCm,
        std::span<const GeometryClipmapCoverageTile> roster,const GeometryClipmapHeightAt& sample,
        GeometryClipmapMaskedSettings settings={});
} // namespace nemi::render
