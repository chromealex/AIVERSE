// Calls mixed_plan.fdg for LumaWeaveHybrid{Atlas,CompactAtlas,DepthScratch,Resolution,ResolutionGovernor}.h.
#include "engine/fledge/Call.h"
#include "engine/render/LumaWeaveHybridDepthScratch.h"
#include "engine/render/LumaWeaveHybridResolution.h"
#include "engine/render/LumaWeaveHybridResolutionGovernor.h"

namespace nemi::render::hybrid {
static int32_t some(uint32_t v) { return int32_t(std::min<uint32_t>(v, INT32_MAX)); }
static int64_t bytes(uint64_t v) { return int64_t(std::min<uint64_t>(v, INT64_MAX)); }

std::optional<AtlasLayout> planAtlas(uint32_t w, uint32_t h, uint32_t maxTextureSize, uint64_t maxBytes) noexcept {
    DepthCopy levels[15]{};
    const DepthPlan p = nemi_fdg_mixed_stacked(some(w), some(h), some(maxTextureSize), bytes(maxBytes), {levels, 15});
    if (!p.count) return std::nullopt;
    AtlasLayout out{{}, uint32_t(p.count), uint32_t(p.width), uint32_t(p.height), uint64_t(p.bytes)};
    for (int i = 0; i < p.count; ++i) {
        const DepthCopy& l = levels[i];
        out.levels[i] = {uint32_t(l.width), uint32_t(l.height), uint32_t(l.y), uint32_t(l.groups_x), uint32_t(l.groups_y)};
    }
    return out;
}

std::optional<CompactAtlas> planCompactAtlas(uint32_t w, uint32_t h, uint32_t limit, uint64_t budget) noexcept {
    DepthCopy levels[15]{};
    const DepthPlan p = nemi_fdg_mixed_compact(some(w), some(h), some(limit), bytes(budget), {levels, 15});
    if (!p.count) return std::nullopt;
    CompactAtlas out{{}, uint32_t(p.count), uint32_t(p.width), uint32_t(p.height), uint64_t(p.bytes)};
    for (int i = 0; i < p.count; ++i) out.levels[i] = {uint32_t(levels[i].x), uint32_t(levels[i].y), uint32_t(levels[i].width), uint32_t(levels[i].height)};
    return out;
}

std::optional<DepthScratchPlan> planDepthScratch(const CompactAtlas& atlas, uint64_t budget) {
    DepthCopy levels[15]{};
    for (size_t i = 0; i < atlas.levels.size(); ++i) levels[i].width = some(atlas.levels[i].width), levels[i].height = some(atlas.levels[i].height);
    const DepthPair p = nemi_fdg_mixed_pair({levels, 15}, some(atlas.count), bytes(budget));
    if (!p.good) return std::nullopt;
    return DepthScratchPlan{{uint32_t(p.width), uint32_t(p.width2)}, {uint32_t(p.height), uint32_t(p.height2)}, uint64_t(p.bytes)};
}

bool TraceResolutionGovernor::observe(float gpuMs, float targetMs, bool thermalPressure) {
    const MixedPace p = nemi_fdg_mixed_trace_pace({ema_, int32_t(divisor_), 0, int32_t(over_), int32_t(under_)}, gpuMs, targetMs, thermalPressure);
    const bool changed = divisor_ != uint32_t(p.step);
    ema_ = p.time, divisor_ = uint32_t(p.step), over_ = uint32_t(p.slow), under_ = uint32_t(p.quick);
    return changed;
}

ResolutionExtent resolutionExtent(uint32_t w, uint32_t h, ResolutionTier tier) {
    return {uint32_t(nemi_fdg_mixed_part(some(w), int32_t(tier))), uint32_t(nemi_fdg_mixed_part(some(h), int32_t(tier)))};
}

void ResolutionGovernor::setQualityCeiling(ResolutionTier t) {
    const MixedPace p = nemi_fdg_mixed_pace_from({ema_, int32_t(tier_), int32_t(ceiling_), int32_t(over_), int32_t(under_)}, int32_t(t));
    tier_ = unsigned(p.step), ceiling_ = unsigned(p.best), over_ = under_ = 0;
}

bool ResolutionGovernor::observe(float gpuMs, float targetMs, ThermalPressure thermal, bool memoryPressure) {
    const MixedPace p =
        nemi_fdg_mixed_pace({ema_, int32_t(tier_), int32_t(ceiling_), int32_t(over_), int32_t(under_)}, gpuMs, targetMs, int32_t(thermal), memoryPressure);
    const bool changed = tier_ != unsigned(p.step);
    ema_ = p.time, tier_ = unsigned(p.step), over_ = unsigned(p.slow), under_ = unsigned(p.quick);
    return changed;
}
} // namespace nemi::render::hybrid
