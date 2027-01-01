// Blends externally simulated bone transforms into an AnimationGraph pose.
// This is a presentation adapter only, not a ragdoll solver or physics world.
#pragma once
#include "engine/animation/fledge/PoseChange.h"
#include <span>
namespace nemi::lib::animation {
// Local poses MUST share the same skeleton/bone indexing. The host may
// convert external world-space rigidbody transforms into bone-local TRS.
// Empty boneWeights means all bones. No writes occur on invalid input.
inline bool blendPhysicalPose(render::Pose& animated,
                              const render::Pose& physics,
                              std::span<const float> boneWeights={},
                              float weight=1.f) {
    return fledge::physicalPose(animated,physics,boneWeights,weight); // engine/fledge/pose_change.fdg
}
} // namespace nemi::lib::animation
