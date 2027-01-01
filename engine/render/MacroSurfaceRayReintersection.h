#pragma once
// Stage 20O: two actual graph roots on a common calibrated planar chart.
// This is a material-local test, not a renderer visibility certificate.
// The caller must establish immutable chart/primitive identity and actual
// current/prior raster rays before this result can authorize history.
#include "MacroSurfaceRayProgram.h"

namespace nemi::render::macro {
enum class SurfaceRayPairStatus:uint32_t {
    Invalid=0, Unresolved=1, CurrentUncertified=2, PreviousUncertified=3,
    DifferentPoint=4, Match=5
};
struct alignas(16) SurfaceRayPairQuery {
    SurfaceRayQuery current{},previous{};
};
struct alignas(16) SurfaceRayPairResult {
    SurfaceRayResult current{},previous{};
    float4 match{}; // status, metric separation, uncertainty reserve, tolerance
    SurfaceRayPairStatus status()const noexcept{return SurfaceRayPairStatus(uint32_t(match.x));}
};
static_assert(sizeof(SurfaceRayPairQuery)==64&&sizeof(SurfaceRayPairResult)==80);
static_assert(alignof(SurfaceRayPairQuery)==16&&alignof(SurfaceRayPairResult)==16);
inline constexpr uint32_t maxSurfaceRayPairBatch=128;
inline constexpr float surfaceRayPairMaxMetres=.00005f;
inline constexpr float surfaceRayPairFeatureFraction=1.f/64.f;

// Whether the program can answer this ray at all, whether its pixels are fine enough to compare two rays, and whether a hit is sure.
bool validSurfaceRayPairInput(const SurfaceRayProgram& p,const SurfaceRayQuery& ray)noexcept;
bool surfaceRayPairFullyResolved(const SurfaceRayProgram& p,const SurfaceRayQuery& ray)noexcept;
bool certifiedSurfaceRayPairRoot(const SurfaceRayProgram& p,const SurfaceRayResult& r)noexcept;
SurfaceRayPairResult reintersectSurfaceRayPair(const SurfaceRayProgram& p,const SurfaceRayPairQuery& pair)noexcept; // relief_graph.fdg
} // namespace nemi::render::macro
