// LumaWeave CPU correctness reference for importance-sampled DIRECT lighting.
// This is NOT a spatial/temporal ReSTIR reservoir or GPU lighting resolve.
// One sample = at most one shadow ray through the SHARED Hybrid GI GPU BVH.
// No sun, sky, baked/indirect bounce, lightmap or historical color is added.
// Sampling is unbiased for the exact candidate set if every nonzero candidate
// retains positive sampling probability. Cluster overflow ALWAYS scans all
// registry sources, never silently discards potentially contributing lights.
// The code is Fledge: engine/fledge/luma_lights.fdg.
#pragma once
#include "LumaWeaveClusters.h"
#include "GiGpuBvh.h"
#include <cstddef>
#include <cstdint>

namespace nemi::render {

struct LumaDirectQuery {
    float3 position{};
    float3 normal{0,1,0};
    uint64_t randomSeed=1;      // caller should mix pixel/frame IDs to de-correlate noise
    ShadowVisibilityStamp shadowStamp{}; // explicit current source/world/geometry/frame
};

struct LumaDirectStats {
    size_t sourcesVisited=0, candidates=0;
    size_t samples=0, shadowRays=0;
    bool fullScan=false;
    size_t virtualMapHits=0,virtualMapMisses=0,unavailableShadows=0;
};

struct LumaDirectResult {
    float3 direct{};              // linear RGB incident cosine-weighted, BEFORE material albedo/BRDF
    LumaDirectStats stats{};
    bool complete()const{return stats.unavailableShadows==0;}
};

class LumaWeaveDirectReference {
public:
    static constexpr uint32_t kMaxShadowSamples=64;

    // O(eligible sources) exhaustive reference; expensive by design.
    static LumaDirectResult exact(const LumaWeaveRegistry& registry,
                                  const LumaDirectQuery& query,
                                  const GiGpuBvh* shadowBvh=nullptr,
                                  const LumaWeaveClusters* clusters=nullptr,
                                  const ShadowVisibilityProvider* provider=nullptr) {
        return gather(registry,query,0,shadowBvh,clusters,provider);
    }

    // Exactly sampleBudget trials with replacement, each drawing one candidate
    // according to its positive importance weight. No shadow ray is cast for
    // candidates whose castsShadows=false; upper bound is sampleBudget rays.
    static LumaDirectResult estimate(const LumaWeaveRegistry& registry,
                                     const LumaDirectQuery& query,
                                     uint32_t sampleBudget,
                                     const GiGpuBvh* shadowBvh=nullptr,
                                     const LumaWeaveClusters* clusters=nullptr,
                                     const ShadowVisibilityProvider* provider=nullptr);

private:
    static LumaDirectResult gather(const LumaWeaveRegistry& registry,const LumaDirectQuery& query,uint32_t samples,
                                   const GiGpuBvh* shadowBvh,const LumaWeaveClusters* clusters,
                                   const ShadowVisibilityProvider* provider);
};

} // namespace nemi::render
