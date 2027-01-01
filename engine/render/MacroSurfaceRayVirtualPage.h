#pragma once
// Immutable GPU-ready page of the exact selected patch, independent of view.
// RGBA32F integer fetches: two header texels, ten per face, two per BVH node.
#include "MacroSurfaceRayPlanarModel.h"
#include "MacroSurfaceRayVirtualBvh.h"

namespace nemi::render::macro {
static_assert(maxSurfaceRayVirtualFaces==maxSurfaceRayTriangleVirtualPatchFaces);
inline constexpr uint32_t surfaceRayVirtualPageWidth=64;
inline constexpr uint32_t maxSurfaceRayVirtualPageHeight=(2u+10u*maxSurfaceRayVirtualFaces+
    2u*maxSurfaceRayVirtualNodes+surfaceRayVirtualPageWidth-1u)/surfaceRayVirtualPageWidth;
inline constexpr size_t maxSurfaceRayVirtualPageBytes=surfaceRayVirtualPageWidth*maxSurfaceRayVirtualPageHeight*16u;
inline constexpr size_t maxSurfaceRayVirtualPrograms=2;
struct SurfaceRayVirtualPage {
    float4 info{}; // face count, BVH node count, width, height
    std::vector<float4> texels;
    SurfaceRayVirtualBvh bvh{};
};
bool packSurfaceRayVirtualPage(const SurfaceRayTrianglePatch& patch,SurfaceRayVirtualPage& out)noexcept;
} // namespace nemi::render::macro
