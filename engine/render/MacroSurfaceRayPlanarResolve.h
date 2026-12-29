#pragma once
// Stage 20O2: bounded per-view admission of a graph-specialized temporal
// receiver. Reuse an existing point row for nearest native texel lookup;
// the selected row must pass the independent paired-root GPU consumer.
#include "MacroSurfaceRayPlanarReplay.h"
#include "MacroSurfaceRayPlanarSchedule.h"
#include <string>
#include <vector>

namespace nemi::render::macro {
static_assert(maxSurfaceRayPlanarSchedulePixels==maxTemporalReceiverPixels);
inline constexpr size_t maxSurfaceRayPlanarResolvePrograms=4;
inline constexpr size_t maxSurfaceRayPlanarResolveSourceBytes=512u*1024u;

struct alignas(16) SurfaceRayPlanarResolveUniforms {
    float4 gate{}; // current owner, prior owner, site stride, native width
    float4 origin{},u{},v{},n{},metric{}; // origin.w=triangle count, u/v.w=origin UV; n.w=phaseCode; metric.z=route, w=native height
    std::array<float4,3> corners{}; // two unwrapped UVs per vec4
    float4 currentRay{},previousRay{}; // local eye or direction, w=ortho
    std::array<float4,4> currentProjection{},currentInverse{},previousProjection{},previousInverse{};
};
static_assert(sizeof(SurfaceRayPlanarResolveUniforms)==27u*16u&&alignof(SurfaceRayPlanarResolveUniforms)==16);

struct SurfaceRayPlanarResolvePlan {
    SurfaceRayPlanarResolveUniforms uniforms{};
    const SurfaceRayProgram* program=nullptr; // borrowed synchronously from receiver proof
    uint32_t sites=0,estimatedPixels=0; // projected base-chart AABB, not measured visibility
};
uint32_t surfaceRayPlanarResolveStride(uint32_t w,uint32_t h)noexcept;
bool surfaceRayPlanarResolveSite(uint32_t x,uint32_t y,uint32_t w,uint32_t h,uint32_t stride)noexcept;
// Bounded ranking proxy: clip the projected base-chart AABB to the native
// viewport. Unprojectable corners conservatively get full-view priority.
// This is neither displaced coverage nor an occlusion query; never grants
// history permission or affects either native root/depth predicate.
uint32_t surfaceRayPlanarProjectedPixels(const SurfaceRayPlanarReplayView& v)noexcept;
// Legacy callers select the first certified row. Multi-source callers rank
// by projected coverage and exclude the already selected owner. Exact
// grid and ordinary rows retain their existing priority and ABI.
bool makeSurfaceRayPlanarResolvePlan(std::span<const TemporalReceiverSource> current,
        std::span<const TemporalReceiverSource> previous,const ReceiverMotionMappings& mappings,
        uint32_t w,uint32_t h,SurfaceRayPlanarResolvePlan& out,
        uint32_t skipOwner=0,bool preferCoverage=false)noexcept;
// Rebudget only an already certified pair; no change to mapping admission.
bool applySurfaceRayPlanarResolveSchedule(SurfaceRayPlanarResolvePlan& plan,
        uint32_t w,uint32_t h,uint32_t cap,uint64_t ordinal,bool rotating)noexcept;
// A failed optional specialization must not silently fall back to the
// approximate route for the selected source. Leave other rows untouched.
bool disableSurfaceRayPlanarResolveRow(const SurfaceRayPlanarResolvePlan& plan,
        ReceiverMotionMappings& mappings)noexcept;
// Multi-source mode fails closed for point rows without a selected
// certified plan. Exact-grid and ordinary rows are NOT removed.
uint32_t restrictSurfaceRayPlanarPointRows(ReceiverMotionMappings& mappings,
        const SurfaceRayPlanarResolvePlan& a,const SurfaceRayPlanarResolvePlan& b)noexcept;
// Portable point mappings are provisional until the exact triangle
// specialization has selected that current/prior owner pair. This guard
// applies even when the triangle runtime flag was disabled after storage.
uint32_t restrictSurfaceRayStrataPointRows(ReceiverMotionMappings& mappings,
        std::span<const TemporalReceiverSource> sources,const SurfaceRayPlanarResolvePlan& selected)noexcept;
} // namespace nemi::render::macro
