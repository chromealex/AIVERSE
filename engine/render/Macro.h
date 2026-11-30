#pragma once
// MACRO: read-only virtual material microgeometry. Renderer presentation only.
// All positions are metres relative to the owning render origin. No ECS writes,
// per-grain entity, GPU allocation or draw submission in the reference core.
#include "Math3D.h"
#include "MacroMaterialBlock.h"
#include <cstdint>
#include <string>
#include <string_view>
#include <span>
#include <vector>

namespace aiverse::render::macro {

constexpr uint32_t maxSideCells = 32768;
constexpr uint32_t maxPlanNodes = 1u << 20;
enum class Representation : uint8_t { Aggregate, Point, Surfel, Analytic };

// Stable logical tier names (increasing detail: base, macro1, macro2, macro3).
// Base does not imply lod0: Renderer3D may choose any mesh LOD or STRATA.
// Do not compare enum ordinals to rank detail or choose a draw topology.
enum class DetailLevel : uint8_t { Base = 0, Macro1 = 1, Macro2 = 2, Macro3 = 3, Invalid = 255 };
constexpr DetailLevel referenceDetailLevel(Representation mode) noexcept {
    switch (mode) {
        case Representation::Aggregate: return DetailLevel::Base;
        case Representation::Point: return DetailLevel::Macro1;
        case Representation::Surfel: return DetailLevel::Macro2;
        case Representation::Analytic: return DetailLevel::Macro3;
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
    // Extra signed relief allowance supplied by a normal/height tile owner.
    float maxSurfaceDisplacementMetres = 0;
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
    float pointPixels = .5f, surfelPixels = 2.f, analyticPixels = 8.f;
    uint32_t maxVisitedNodes = 4096;
    uint32_t maxRegions = 1024;
    uint64_t maxExplicitGrains = 65536;
    DetailLevel maxDetail = DetailLevel::Macro3; // per-view or material quality cap
};

// Disjoint half-open quadtree cell regions. Aggregate regions retain the base
// material; Point/Surfel/Analytic are procedural draw candidates, NOT actual draws.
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

// Scene-level planning keeps all patches under one per-pass budget.
// Source charts must be disjoint; overlap/seam ownership remains with the host.
constexpr uint32_t maxScenePatches = 65536;
struct ScenePatch {
    Patch patch;
    DetailLevel maxDetail = DetailLevel::Macro3;
    // False when source relief, geometry mapping or backend path is unavailable.
    bool ready = true;
};

enum class PatchRoute : uint8_t { Planned, BaseUnavailable, BaseDisabled, BaseBudget };
struct PatchSelection {
    PatchRoute route = PatchRoute::BaseUnavailable;
    uint32_t firstRegion = 0, regionCount = 0;
    uint64_t explicitGrains = 0, aggregateGrains = 0, culledGrains = 0;
    uint32_t visitedNodes = 0;
};

struct ScenePlan {
    // One entry per input, in input order. For an implicit base route the
    // ENTIRE patch remains with the existing mesh; no region slot is needed.
    std::vector<PatchSelection> patches;
    std::vector<Region> regions;
    uint64_t virtualGrains = 0, explicitGrains = 0, aggregateGrains = 0, culledGrains = 0;
    uint32_t visitedNodes = 0;
    bool budgetLimited = false;
};

// Validate all inputs before publishing. Process nearest root bounds first;
// stable canonical tie break. Node, terminal region and explicit-cell counts
// share ViewConfig's hard limits across all patches. Root validation/sorting
// is independently bounded by maxScenePatches. No actual draws.
bool planScene(std::span<const ScenePatch> patches, const ViewConfig& view,
               ScenePlan& out, std::string* error = nullptr);

} // namespace aiverse::render::macro
