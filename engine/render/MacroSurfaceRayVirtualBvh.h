#pragma once
// Stage 20P4a: bounded immutable face-page BVH. Geometry uses the dual
// chart basis and outward-expanded metric halfplanes, not raw UV bounds.
#include "engine/spatial/MedianSplitHierarchy.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <span>

namespace nemi::render::macro {
inline constexpr uint32_t maxSurfaceRayVirtualFaces=128;
inline constexpr uint32_t maxSurfaceRayVirtualNodes=2u*maxSurfaceRayVirtualFaces-1u;
inline constexpr uint32_t maxSurfaceRayVirtualNodeVisits=64,maxSurfaceRayVirtualFaceVisits=16;
inline constexpr uint32_t maxSurfaceRayVirtualSites=1024;
inline constexpr double surfaceRayVirtualEdgePad=.00005;
using VirtualVec3=std::array<double,3>;
struct SurfaceRayVirtualFaceInput {
    VirtualVec3 origin{},u{},v{},n{};
    std::array<std::array<double,2>,3> metres{};
};
struct SurfaceRayVirtualBounds {std::array<float,3> lo{},hi{};};
struct SurfaceRayVirtualNode {SurfaceRayVirtualBounds bounds{};uint32_t skip=0,face=0;}; // face+1; 0 internal
struct SurfaceRayVirtualBvh {std::array<SurfaceRayVirtualNode,maxSurfaceRayVirtualNodes> nodes{};uint32_t count=0;};
bool validSurfaceRayVirtualBounds(const SurfaceRayVirtualBounds& b)noexcept;
bool surfaceRayVirtualExpandedBounds(const SurfaceRayVirtualFaceInput& f,SurfaceRayVirtualBounds& out)noexcept;
bool buildSurfaceRayVirtualBvh(std::span<const SurfaceRayVirtualBounds> faces,SurfaceRayVirtualBvh& out)noexcept;
// Infinite-line broad phase: if ANY cross-product component excludes the
// expanded box, the line cannot hit it. No near-parallel division.
bool surfaceRayVirtualLineCouldHit(const SurfaceRayVirtualBounds& b,VirtualVec3 middle,VirtualVec3 toward,double slack)noexcept;
} // namespace nemi::render::macro
