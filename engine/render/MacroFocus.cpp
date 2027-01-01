// Calls engine/fledge/lens_focus.fdg.
#include "MacroFocus.h"
#include "engine/fledge/Call.h"
#include <bit>

namespace nemi::render::macro {
using namespace fledge::detail;
namespace {

static_assert(offsetof(MacroFocusSettings, bokehTargetGpuMs) == offsetof(LensSettings, target_ms) &&
              offsetof(MacroFocusSettings, bokehMode) == offsetof(LensSettings, mode) &&
              offsetof(MacroFocusSettings, gradualFarDefocus) == offsetof(LensSettings, slow_far));
static_assert(offsetof(MacroFocusPlan, referenceRadiusPixels) == offsetof(LensPlan, blur) && offsetof(MacroFocusPlan, tier) == offsetof(LensPlan, tier));
static_assert(offsetof(MacroBokehGovernor, cooldown) == offsetof(LensGovernor, pause) && offsetof(MacroBokehGovernor, ceiling) == offsetof(LensGovernor, ceiling));
static_assert(offsetof(MacroFocusFrame, valid) == offsetof(LensView, valid));

LensSettings flat(const MacroFocusSettings& s) { return std::bit_cast<LensSettings>(s); }
LensTaps flat(MacroBokehPlan p) { return {p.tapLimit, p.compactSmallRadius}; }

} // namespace

MacroFocusSettings sanitizeMacroFocusSettings(MacroFocusSettings s) noexcept { return std::bit_cast<MacroFocusSettings>(nemi_fdg_lens_settings(flat(s))); }

MacroFocusAtDistance macroFocusAtDistance(const MacroFocusPlan& plan, float focusDistance) noexcept {
    return std::bit_cast<MacroFocusAtDistance>(nemi_fdg_lens_at(std::bit_cast<LensPlan>(plan), focusDistance));
}

MacroFocusPlan planMacroFocus(const MacroFocusFrame& frame, MacroFocusSettings settings, float depthNear, float depthFar) noexcept {
    return std::bit_cast<MacroFocusPlan>(nemi_fdg_lens_plan(std::bit_cast<LensView>(frame), flat(settings), depthNear, depthFar));
}

std::array<float, 2> macroFocusDiskTap(unsigned i) noexcept {
    const vec2 t = nemi_fdg_lens_tap(int32_t(i < 47u ? i : 47u));
    return {t.x, t.y};
}

MacroBokehPlan planMacroBokeh(MacroFocusSettings settings, int width, int height, bool highQuality) noexcept {
    const LensTaps t = nemi_fdg_lens_taps(flat(settings), width, height, highQuality);
    return {t.most, t.compact};
}

bool macroBokehTimingFresh(uint64_t sequence, uint64_t readFence, uint64_t completedFence) noexcept {
    return nemi_fdg_lens_fresh(sequence, readFence, completedFence);
}

void MacroBokehGovernor::reset(uint8_t allowed, float target, uint64_t sequence) noexcept {
    *this = std::bit_cast<MacroBokehGovernor>(nemi_fdg_lens_governed(allowed, target, sequence));
}

bool MacroBokehGovernor::observe(uint64_t sequence, double gpuMs, bool fresh) noexcept {
    const LensWatch w = nemi_fdg_lens_watch(std::bit_cast<LensGovernor>(*this), sequence, gpuMs, fresh);
    *this = std::bit_cast<MacroBokehGovernor>(w.governor);
    return w.used;
}

bool macroBokehTimingAdaptive(const MacroFocusSettings& settings, MacroBokehPlan plan) noexcept { return nemi_fdg_lens_adapts(flat(settings), flat(plan)); }
float macroFocusBokehMiddleWeight(float radius, MacroBokehPlan p) noexcept { return nemi_fdg_lens_middle(radius, flat(p)); }
uint8_t macroFocusBokehPixelTapLimit(float radius, MacroBokehPlan p, MacroBokehMode mode) noexcept {
    return uint8_t(nemi_fdg_lens_pixel_taps(radius, flat(p), int32_t(mode)));
}
float macroFocusBokehExtraWeight(float radius, MacroBokehMode mode) noexcept { return nemi_fdg_lens_extra(radius, int32_t(mode)); }
float macroFocusBokehMix(float radius) noexcept { return nemi_fdg_lens_mixed(radius); }
float macroFocusSpotRadius(MacroFocusSettings settings, int width, int height) noexcept { return nemi_fdg_lens_spot(flat(settings), width, height); }
float macroFocusSpotDepth(const std::array<float, 9>& depth, bool spotEnabled) noexcept { return nemi_fdg_lens_spot_depth(view(depth), spotEnabled); }
float macroFocusResponseAlpha(double elapsed, float responseSeconds) noexcept { return nemi_fdg_lens_follow(elapsed, responseSeconds); }

MacroFocusTemporalSample filterMacroFocusSample(float raw, float cap, MacroFocusTemporalSample previous, float alpha, bool useHistory) noexcept {
    return std::bit_cast<MacroFocusTemporalSample>(nemi_fdg_lens_filtered(raw, cap, std::bit_cast<LensSample>(previous), alpha, useHistory));
}

float macroFarDefocus(float distance, float focusDistance, float sharpRange, float gradualRange) noexcept {
    return nemi_fdg_lens_behind(distance, focusDistance, sharpRange, gradualRange);
}

} // namespace nemi::render::macro
