// MotionWeave runtime backend selection (engine/fledge/clip_rules.fdg). Does not touch the game simulation.
#pragma once
#include "engine/animation/fledge/ClipRules.h"
#include <cstddef>
#include <string_view>
namespace nemi::lib::animation {
enum class AnimationBackend { CpuGraph, GpuBaked };
enum class AnimationBackendPreference { Auto, CpuGraph, GpuBaked };
inline AnimationBackendPreference parseAnimationBackend(std::string_view value) {
    return AnimationBackendPreference(fledge::animationPreference(value));
}
struct AnimationBackendOptions {
    size_t visibleActors=0;
    size_t gpuEnterActors=24;
    size_t gpuExitActors=12;
    bool gpuAvailable=false;
    bool requiresCustomGraph=false;
};
inline AnimationBackend selectAnimationBackend(AnimationBackendPreference pref,
        AnimationBackend old,AnimationBackendOptions options={}) {
    return fledge::animatesOnCard(int(pref),old==AnimationBackend::GpuBaked,options.visibleActors,options.gpuEnterActors,
        options.gpuExitActors,options.gpuAvailable && !options.requiresCustomGraph)?AnimationBackend::GpuBaked:AnimationBackend::CpuGraph;
}
} // namespace nemi::lib::animation
