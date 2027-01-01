#pragma once
// Stage 20O1: reference consumer of the renderer's uploaded planar chart
// certificate and actual native receiver samples. No production readback,
// shader permutation or change to temporal colour accumulation here.
#include "MacroSurfaceRayPlanarModel.h"
#include "MacroSurfaceRayReintersection.h"
#include "MacroTemporalReceivers.h"

namespace nemi::render::macro {
struct SurfaceRayPlanarRasterSample {
    uint32_t x=0,y=0; // native raster index, BEFORE backend Y flip
    float4 metadata{}; // actual replay metadata (prior may be unpacked)
    float nativeDepth=1.f;
};
struct SurfaceRayPlanarReplayView {
    // Borrowed only for the synchronous reference query.
    const SurfaceRayPlanarChart* chart=nullptr;
    const SurfaceRayProgram* program=nullptr;
    mat4 projection{},inverse{}; // mesh-space -> actual raster clip
    float3 ray{}; // local perspective eye or ortho toward
    uint32_t width=0,height=0;
    bool orthographic=false,zeroToOne=true;
};
struct SurfaceRayPlanarBaseSample {
    float3 position{},toward{};
    float2 uv{};
    float maxRay=0.f,reserve=0.f;
};
struct SurfaceRayPlanarRasterQuery {
    SurfaceRayQuery query{};
    float3 base{},toward{};
    float reserve=0.f;
};
bool validSurfaceRayPlanarSource(const TemporalReceiverSource& s)noexcept;
bool sameSurfaceRayPlanarSource(const TemporalReceiverSource& previous,
        const TemporalReceiverSource& current)noexcept;
// Shared projection reconstruction for a validated chart or triangle patch.
bool makeSurfaceRayPlanarReplayView(const TemporalReceiverSource& source,
        SurfaceRayPlanarReplayView& out)noexcept;
bool surfaceRayPlanarRasterQuery(const SurfaceRayPlanarReplayView& view,uint32_t x,uint32_t y,
        SurfaceRayPlanarRasterQuery& out)noexcept;
bool surfaceRayPlanarRootDepth(const SurfaceRayPlanarReplayView& view,
        const SurfaceRayPlanarRasterQuery& q,const SurfaceRayResult& hit,float& depth)noexcept;
bool surfaceRayPlanarPreviousCandidate(const TemporalReceiverSource& current,
        const TemporalReceiverSource& previous,const SurfaceRayPlanarRasterSample& sample,
        SurfaceRayPointCandidate& out)noexcept;
bool verifySurfaceRayPlanarReintersection(const TemporalReceiverSource& current,
        const TemporalReceiverSource& previous,const SurfaceRayPlanarRasterSample& a,
        const SurfaceRayPlanarRasterSample& b,SurfaceRayPairResult& out)noexcept;
} // namespace nemi::render::macro
