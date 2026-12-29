#pragma once
// Stage 20P1: reference-only reconstruction on a complete bounded
// piecewise-planar indexed primitive, including interpolated normals.
// No permission to consume production temporal colour history.
#include "MacroSurfaceRayPlanarReplay.h"

namespace nemi::render::macro {
struct SurfaceRayTriangleReplayView {
    const SurfaceRayTrianglePatch* patch=nullptr;
    SurfaceRayPlanarReplayView raster{};
};
struct SurfaceRayTriangleRasterQuery {
    uint32_t face=0;
    SurfaceRayPlanarRasterQuery ray{};
};
bool validSurfaceRayTriangleSource(const TemporalReceiverSource& s)noexcept;
bool sameSurfaceRayTriangleSource(const TemporalReceiverSource& previous,
        const TemporalReceiverSource& current)noexcept;
bool makeSurfaceRayTriangleReplayView(const TemporalReceiverSource& source,
        SurfaceRayTriangleReplayView& out)noexcept;
// Locate one and only one face for the actual ray. A competing face in
// the expanded uncertainty band vetoes the sample even if behind it or
// back-facing. Do not select by nearest displaced depth or guess at a seam.
bool surfaceRayTriangleLocate(const SurfaceRayTriangleReplayView& view,uint32_t x,uint32_t y,
        uint32_t& faceIndex,float* uncertainty=nullptr)noexcept;
bool surfaceRayTriangleRasterQuery(const SurfaceRayTriangleReplayView& view,uint32_t x,uint32_t y,
        SurfaceRayTriangleRasterQuery& out)noexcept;
bool surfaceRayTriangleRootDepth(const SurfaceRayTriangleReplayView& view,
        const SurfaceRayTriangleRasterQuery& query,const SurfaceRayResult& hit,uint32_t x,uint32_t y,
        float& depth)noexcept;
bool surfaceRayTrianglePreviousCandidate(const TemporalReceiverSource& current,const TemporalReceiverSource& previous,
        const SurfaceRayPlanarRasterSample& a,SurfaceRayPointCandidate& out)noexcept;
bool verifySurfaceRayTriangleReintersection(const TemporalReceiverSource& current,const TemporalReceiverSource& previous,
        const SurfaceRayPlanarRasterSample& a,const SurfaceRayPlanarRasterSample& b,
        SurfaceRayPairResult& out,uint32_t* faceIndex=nullptr)noexcept;
} // namespace nemi::render::macro
