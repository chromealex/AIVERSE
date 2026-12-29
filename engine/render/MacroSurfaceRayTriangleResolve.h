#pragma once
// Stage 20P2: opt-in native paired resolve for a COMPLETE one/two-face
// indexed patch. Reuse the planar owner/matrix/schedule prefix. Do not
// truncate a larger patch: all competing faces must be represented.
#include "MacroSurfaceRayTriangleReplay.h"
#include "MacroSurfaceRayPlanarResolve.h"

namespace nemi::render::macro {
inline constexpr uint32_t maxSurfaceRayTriangleResolveFaces=2;
struct alignas(16) SurfaceRayTriangleResolveExtra {
    std::array<float4,3> firstNormals{}; // firstNormals[0].w = total faces
    float4 origin{},u{},v{},n{},metric{},corners0{},corners1{};
    std::array<float4,3> secondNormals{};
};
static_assert(sizeof(SurfaceRayTriangleResolveExtra)==13u*16u&&alignof(SurfaceRayTriangleResolveExtra)==16);
struct SurfaceRayTriangleResolvePlan {
    SurfaceRayPlanarResolvePlan base{};
    SurfaceRayTriangleResolveExtra extra{};
    const SurfaceRayTrianglePatch* patch=nullptr; // borrowed synchronously from receiver proof
};
bool makeSurfaceRayTriangleResolvePlan(std::span<const TemporalReceiverSource> current,
        std::span<const TemporalReceiverSource> previous,const ReceiverMotionMappings& mappings,
        uint32_t w,uint32_t h,SurfaceRayTriangleResolvePlan& out,
        uint32_t faceLimit=maxSurfaceRayTriangleResolveFaces)noexcept;
} // namespace nemi::render::macro
