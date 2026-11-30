#pragma once
// MACRO: read-only virtual material microgeometry. Renderer presentation only.
// All positions are metres relative to the owning render origin. No ECS writes,
// per-grain entity, GPU allocation or draw submission in the reference core.
#include "Math3D.h"
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace aiverse::render::macro {

constexpr uint32_t maxSideCells = 32768;
constexpr uint32_t maxPlanNodes = 1u << 20;
enum class Representation : uint8_t { Aggregate, Point, Surfel, Mesh };

// Stable logical tier names (increasing detail: base, macro1, macro2, macro3).
// Base does not imply lod0: Renderer3D may choose any mesh LOD or STRATA.
// Do not compare enum ordinals to rank detail or choose a draw topology.
enum class DetailLevel : uint8_t { Base = 0, Macro1 = 1, Macro2 = 2, Macro3 = 3, Invalid = 255 };
constexpr DetailLevel referenceDetailLevel(Representation mode) noexcept {
    switch (mode) {
        case Representation::Aggregate: return DetailLevel::Base;
        case Representation::Point: return DetailLevel::Macro1;
        case Representation::Surfel: return DetailLevel::Macro2;
        case Representation::Mesh: return DetailLevel::Macro3;
    }
    return DetailLevel::Invalid;
}
constexpr std::string_view detailLevelName(DetailLevel level) noexcept {
    switch (level) {
        case DetailLevel::Base: return "base";
        case DetailLevel::Macro1: return "macro1";
        case DetailLevel::Macro2: return "macro2";
        case DetailLevel::Macro3: return "macro3";
        case DetailLevel::Invalid: break;
    }
    return "invalid";
}

struct GrainProfile {
    uint64_t seed = 0;
    float cellMetres = .0005f; // one virtual grain per canonical lattice cell
    float minDiameter = .00015f;
    float maxDiameter = .00045f;
    float maxHeight = .0002f; // centre height above source plane
    float minAspect = .65f;   // minor / major diameter
};

// Surface owner supplies the same stable identity and absolute cell origins
// regardless of partition, camera, streaming order, or floating-origin shifts.
// axisU/axisV are orthonormal; cross(axisU,axisV) is the surface normal.
// This affine patch can be placed in any tangent frame (including a planet).
// The owner, not MACRO, supplies curved/deformed surface sampling in later stages.
struct Patch {
    uint64_t surfaceId = 0;
    int64_t firstCellU = 0, firstCellV = 0;
    uint32_t sideCells = 1; // power of two, <= maxSideCells
    float3 origin{};
    float3 axisU{1,0,0}, axisV{0,0,-1};
    GrainProfile profile{};
};

// Stable logical identity is (surfaceId, seed, absolute cellU, absolute cellV).
// hash is a reproducible variation key, NOT a collision-free primary key.
// localCentre = (u, height, v) in the patch frame, not absolute world xyz.
struct Grain {
    uint64_t hash = 0;
    int64_t cellU = 0, cellV = 0;
    float3 localCentre{};
    float diameter = 0, aspect = 1, rotationRadians = 0;
    float variation = 0;
};
bool validatePatch(const Patch& patch);
bool sampleGrain(const Patch& patch, uint32_t u, uint32_t v, Grain& out);

struct ViewConfig {
    mat4 worldToClip{}; // actual pass transform in the same render-origin frame
    float3 cameraPosition{};
    float3 cameraForward{0,0,-1};
    float pixelScale = 540.f; // pixels/metre at 1 m depth, or orthographic pixels/metre
    float nearDepth = .01f;
    bool orthographic = false;
    bool clipDepthZeroToOne = true;
    bool frustumCull = true;
    float pointPixels = .5f, surfelPixels = 2.f, meshPixels = 8.f;
    uint32_t maxVisitedNodes = 4096;
    uint32_t maxRegions = 1024;
    uint64_t maxExplicitGrains = 65536;
};

// Disjoint half-open quadtree cell regions. Aggregate regions retain the base
// material; Point/Surfel/Mesh are procedural draw candidates, NOT actual draws.
// On budget pressure the whole unrefined region falls back to Aggregate.
struct Region {
    uint32_t u = 0, v = 0, side = 0;
    Representation representation = Representation::Aggregate;
    constexpr DetailLevel detailLevel() const noexcept { return referenceDetailLevel(representation); }
    uint64_t grainCount() const { return uint64_t(side)*side; }
};
struct ViewPlan {
    std::vector<Region> regions;
    uint64_t virtualGrains = 0, explicitGrains = 0, aggregateGrains = 0, culledGrains = 0;
    uint32_t visitedNodes = 0;
    bool budgetLimited = false;
};

// One patch and one view per invocation; caller owns a shared scene budget.
// No allocation proportional to virtual grain count. On malformed input false
// leaves out unchanged. Stable near-first refinement and conservative sphere
// frustum rejection; no temporal history or occlusion claims at this stage.
bool planView(const Patch& patch, const ViewConfig& view, ViewPlan& out,
              std::string* error = nullptr);

} // namespace aiverse::render::macro
