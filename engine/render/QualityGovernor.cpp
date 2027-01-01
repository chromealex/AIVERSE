// Calls engine/fledge/quality_steps.fdg.
#include "QualityGovernor.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace nemi::render {
using namespace fledge::detail;

void QualityGovernor::reset(int shadows, int lights, int materials, int sunVsmPageJobs) {
    const char* off = std::getenv("NEMI_ADAPTIVE");
    const char* fake = std::getenv("NEMI_ADAPTIVE_FAKE_MS");
    const char* minFps = std::getenv("NEMI_ADAPTIVE_MIN_FPS");
    envMinFps_ = minFps && *minFps ? float(std::atof(minFps)) : -1.0f;
    setMinFps(minFps_);
    static_assert(sizeof(State) == sizeof(QualityState) && offsetof(State, slow) == offsetof(QualityState, slow0) &&
                  offsetof(State, frames) == offsetof(QualityState, frames) && offsetof(State, restoring) == offsetof(QualityState, restoring));
    state_ = std::bit_cast<State>(nemi_fdg_quality_start(shadows, lights, materials, sunVsmPageJobs, state_.levels, state_.longest,
                                                         fake ? float(std::atof(fake)) : 0.0f,
                                                         off && (std::strcmp(off, "off") == 0 || std::strcmp(off, "0") == 0)));
    for (float& v : failed_) v = 0;
}

void QualityGovernor::setMinFps(float fps) {
    minFps_ = std::clamp(std::isfinite(fps) ? fps : kDefaultMinFps, 0.0f, 120.0f);
    state_.longest = nemi_fdg_quality_longest(envMinFps_ >= 0 ? std::min(envMinFps_, 120.0f) : minFps_);   // testing override wins
}

void QualityGovernor::setResolutionSteps(int steps) {
    state_.levels = std::clamp(steps, 0, kResolutionLevels - 1);
    state_.level = std::min(state_.level, state_.levels);
}

bool QualityGovernor::update(double dt) {
    if (state_.disabled || state_.locked || dt <= 0) return false;
    const SmallMemory memory;
    return nemi_fdg_quality_frame({reinterpret_cast<QualityState*>(&state_), 1}, {failed_, 9}, dt);
}

static_assert(sizeof(RtReflectionSettings) == sizeof(RayQuality) && offsetof(RtReflectionSettings, maxRoughness) == offsetof(RayQuality, rough) &&
              offsetof(RtReflectionSettings, shadowRays) == offsetof(RayQuality, shadows));
static_assert(int(gfx::RayTracingTier::Off) == 0 && int(gfx::RayTracingTier::Hybrid) == 1 && int(gfx::RayTracingTier::Full) == 2);

void RtQualityGovernor::reset(const RtReflectionSettings& authored, gfx::RayTracingTier ceiling) {
    state_ = {};
    state_.authored = authored;
    state_.ceiling = ceiling;
    state_.applied = settingsAt(0);
}

RtReflectionSettings RtQualityGovernor::settingsAt(int level) const {
    static_assert(sizeof(State) == sizeof(RayState) && offsetof(State, lastUp) == offsetof(RayState, last_up) &&
                  offsetof(State, locked) == offsetof(RayState, locked));
    return std::bit_cast<RtReflectionSettings>(nemi_fdg_quality_rays(std::bit_cast<RayState>(state_), level));
}

gfx::RayTracingTier RtQualityGovernor::tier() const {
    if (offAt(state_.level)) return gfx::RayTracingTier::Off;
    return state_.applied.full ? gfx::RayTracingTier::Full : gfx::RayTracingTier::Hybrid;
}

bool RtQualityGovernor::update(double gpuMs, double budgetMs) {
    const int before = state_.level;
    state_ = std::bit_cast<State>(nemi_fdg_quality_ray_frame(std::bit_cast<RayState>(state_), gpuMs, budgetMs));
    return state_.level != before;
}

} // namespace nemi::render
