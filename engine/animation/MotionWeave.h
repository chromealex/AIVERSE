// MotionWeave — Nemi's modular animation system.
// Public, stable entry point for native game modules. Core animation types
// remain in nemi::lib::animation for backwards compatibility.
// MotionWeave's presentation World is separate from the authoritative
// Simulation::world(), which must remain deterministic.
#pragma once
#include "EcsAnimationSystems.h"
#include "MotionWeaveScheduler.h"
#include "engine/render/WalkCycleGenerator.h"

namespace nemi::lib::animation {

// Canonical branded entry for the shared ECS animation scheduler.
// Further capabilities (Retarget, Montage, IK, Ragdoll, Motion Warping,
// GPU Crowd) are optional modules under <nemilib/animation/...>.
struct MotionWeave {
    static void update(World& presentation,float dt) {
        stepAnimationPresentation(presentation,dt);
    }
    // Host-owned scheduler enables persistent multithreading. The original
    // two-argument overload remains sequential and backwards-compatible.
    static MotionWeaveScheduleStats update(
            World& presentation,float dt,MotionWeaveScheduler& scheduler) {
        return scheduler.update(presentation,dt);
    }
};

} // namespace nemi::lib::animation

namespace nemi {
// New preferred namespace. Existing lib::animation code remains source-compatible.
namespace motionweave = ::nemi::lib::animation;
}
namespace nemi::lib {
namespace motionweave = animation;
}
