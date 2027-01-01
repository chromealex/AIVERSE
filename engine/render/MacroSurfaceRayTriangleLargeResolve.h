#pragma once
// Complete bounded patch data in one compact UBO; no GPU texture/cache.
#include "MacroSurfaceRayTriangleResolve.h"
#include "MacroSurfaceRayTriangleLargeBudget.h"

namespace nemi::render::macro {
static_assert(maxSurfaceRayTriangleLargeFaces==maxSurfaceRayTrianglePatchFaces);
struct alignas(16) SurfaceRayTriangleLargeFacet {
    float4 origin{},u{},v{},n{},metric{},corners0{},corners1{};
    std::array<float4,3> normals{};
};
static_assert(sizeof(SurfaceRayTriangleLargeFacet)==10u*16u&&alignof(SurfaceRayTriangleLargeFacet)==16);
struct alignas(16) SurfaceRayTriangleLargeExtra {
    float4 count{};
    std::array<SurfaceRayTriangleLargeFacet,maxSurfaceRayTriangleLargeFaces> faces{};
};
static_assert(sizeof(SurfaceRayTriangleLargeExtra)==161u*16u&&alignof(SurfaceRayTriangleLargeExtra)==16);
using SurfaceRayTriangleLargeMappings=std::array<ReceiverMotionMapping,maxSurfaceRayTriangleLargeMappingRows>;
// Keeps the order of all rows and each point mapping with its inverse; false if they do not fit.
bool compactSurfaceRayTriangleMappings(const ReceiverMotionMappings& rows,SurfaceRayTriangleLargeMappings& out)noexcept;

bool packSurfaceRayTriangleLargePatch(const SurfaceRayTriangleResolvePlan& plan,
        SurfaceRayTriangleLargeExtra& out)noexcept;
} // namespace nemi::render::macro
