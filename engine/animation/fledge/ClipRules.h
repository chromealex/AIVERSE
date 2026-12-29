#pragma once
// Small rules of what is seen of figures, clip_rules.fdg, and the wishes of a clip to a motor of the simulation, root_motor.fdg.
#include "engine/animation/fledge/PoseChange.h"
#include "engine/core/FixedMath.h"
#include <cstdint>
#include <map>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

float clipPhase(float seconds, float whole); // 0 up to 1, or -1

int animationPreference(std::string_view name); // 0 auto, 1 processor, 2 card; std::invalid_argument for another name
bool animatesOnCard(int preference, bool now, size_t seen, size_t enter, size_t leave, bool possible);

int64_t animationWork(std::span<const int> kinds, std::span<const int64_t> inner, size_t bones); // kinds: AnimationGraph::Kind
int64_t scaledWork(uint32_t cost, float times);

struct MarkChanges {
    std::vector<uint8_t> grown;  // of the counters: 1 for more than before
    std::vector<uint8_t> turned; // of the flags: 2 went up, 3 went down
};
MarkChanges markChanges(const std::map<std::string, uint64_t>& before, const std::map<std::string, uint64_t>& now, const std::map<std::string, bool>& flagsBefore,
                        const std::map<std::string, bool>& flags);

struct RouteStep {
    float seconds = 0, whole = -1; // the step; its clip, or -1 to stand
    bool loop = true;
};
struct RouteNow {
    int64_t done = 0; // steps that are over
    int32_t step = 0;
    float time = 0;
};
struct RoutePiece {
    double from, to; // seconds of the clip
    int32_t step;
};
std::vector<RoutePiece> goRoute(std::span<const RouteStep> steps, RouteNow& now, float seconds);
struct Walker {
    render::float3 place{};
    float yaw = 0;
};
Walker walked(const Walker& walker, const RootSpot& moved);

// A step of a clip is x, y, z and a part of a turn.
bool motorStepsPossible(const Real* steps, size_t count);
Vec3 motorWish(Vec3 step, Real yaw);
bool motorFair(Vec3 moved, Vec3 wished);

} // namespace nemi::fledge
