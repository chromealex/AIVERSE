#pragma once
// Units that keep clear of each other, fly as a flock or stand in formation, written in Fledge (crowd_rules.fdg). `S` is Fixed or
// FloatReal. Fledge code with f64 uses the package `navigation/crowd`. GPU twins: engine/nav/GpuOrca.h, engine/compute/shaders/groups.fdg.
#include "engine/core/Fixed.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

template <class S> struct CrowdBody {
    BasicVec2<S> place, velocity, wish;
    S radius, speed; // the highest
};
template <class S> struct CrowdOther {
    BasicVec2<S> place, velocity;
    S radius;
    S share; // of the change that the body makes: 1/2 if the other one gives way too, 1 if not
};
// ORCA: the velocity nearest to the wanted one with which the body does not touch the others for the time 1/ahead, or parts from them
// within 1/step. If there is none, that which comes nearest to it.
template <class S> BasicVec2<S> keepClear(const CrowdBody<S>& body, std::span<const CrowdOther<S>> others, S ahead, S step);

template <class S> struct FlockRules {
    S neighbourRadius = S::fromInt(8), separationRadius = S::fromInt(3), separation = S::fromInt(3), alignment = S::fromInt(1),
      cohesion = S::fromRatio(1, 2), seek = S::fromInt(2), obstacle = S::fromInt(6), maxAccel = S::fromInt(20);
};
template <class S> struct FlockBird {
    int64_t id = 0;
    BasicVec3<S> position{}, velocity{};
};
// The acceleration of each of the first goals.size() birds; all others count as neighbours if they have another id, in any order.
// `pushes` lead away from walls, one for each goal, or none.
template <class S> std::vector<BasicVec3<S>> flock(const FlockRules<S>& rules, std::span<const FlockBird<S>> birds,
                                                   std::span<const BasicVec3<S>> goals, std::span<const BasicVec3<S>> pushes = {});

enum class Formation : int32_t { Line, Box, Wedge, Loose }; // Loose: a box with twice the space
// Where the members stand: x to the right and z to the back of the middle of the front.
template <class S> std::vector<BasicVec3<S>> formation(Formation shape, int32_t members, S space);
// Their places when the middle of the front is at `target` after a march along `way`, which lies on the ground.
template <class S> std::vector<BasicVec3<S>> formationSlots(BasicVec3<S> target, BasicVec3<S> way, std::span<const BasicVec3<S>> offsets);
// The place x to the right of, y above and z ahead of a leader that looks `yaw` turns around +y and `pitch` turns up.
template <class S> BasicVec3<S> formationSlot3D(BasicVec3<S> leader, S yaw, S pitch, BasicVec3<S> offset);

} // namespace nemi::fledge
