// LumaWeave explicit quality and correctness-first GPU work admission.
// The *entire* source registry remains eligible even on cluster overflow;
// target resolution/sample count shrink to a strict upper bound instead of
// truncating light counts or casting unbudgeted rays.
// This is an opt-in capability policy, NOT a claimed FPS performance tier.
// Exact is the deterministic tier: full view resolution, EVERY candidate light
// of the receiver's cluster evaluated (no light sampling), one shadow ray per
// shadow-casting candidate, no spatial blur and no temporal history. Its cost
// is bounded by the bounded cluster grid's worst cell, not the registry size.
// The code is Fledge: engine/fledge/luma_lights.fdg.
#pragma once
#include "LumaWeaveScreenMetal.h"
#include <cstddef>
#include <cstdint>

namespace nemi::render {

enum class LumaWeaveQuality : uint8_t { Off=0, Mobile=1, Balanced=2, High=3, Ultra=4, Exact=5 };

// Material (GGX) receiver tiers.
inline bool lumaWeavePbrTier(LumaWeaveQuality q) {
    return q==LumaWeaveQuality::High || q==LumaWeaveQuality::Ultra || q==LumaWeaveQuality::Exact;
}

struct LumaWeaveDecision {
    bool admitted=false;
    uint32_t width=0,height=0,samples=0,downsample=0;
    uint64_t worstCandidateEvaluations=0;
    uint64_t maximumShadowRays=0;
    size_t outputBytes=0; // one raw RGBA16F + two filtered + two normal/depth
};

class LumaWeaveQualityPolicy {
public:
    // `Exact` goes up to 3840x2160 at full resolution with 1 G candidate evaluations (e.g. 1080p x 480 candidates per receiver).
    static LumaScreenSettings settingsFor(LumaWeaveQuality quality);

    // worstCandidates: the most lights any receiver can evaluate (the worst
    // cluster of a bounded grid, otherwise every source). Exact only.
    static LumaWeaveDecision choose(LumaWeaveQuality quality,
                                   uint32_t viewWidth,uint32_t viewHeight,
                                   size_t sources,
                                   const LumaScreenSettings& limits,
                                   size_t worstCandidates=SIZE_MAX,
                                   size_t worstShadowCasters=SIZE_MAX);
};

} // namespace nemi::render
