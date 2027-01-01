#pragma once

#include "Animation.h"

namespace nemi::render {

// Named by the caller after rig inspection. The generator never guesses bone names.
struct WalkRig {
    int root = -1;
    int leftHip = -1, leftKnee = -1, leftAnkle = -1;
    int rightHip = -1, rightKnee = -1, rightAnkle = -1;
    int leftShoulder = -1, rightShoulder = -1;
    int leftElbow = -1, rightElbow = -1;
    int neck = -1, head = -1;
    int torso = -1;
};

enum class WalkArmRestPose { Unknown, Relaxed, A, T };

// A/T/relaxed recognition uses the bind shoulder-to-elbow direction in model
// space, so it does not depend on authored bone names or local joint axes.
WalkArmRestPose classifyWalkArmRestPose(const Model& model, int shoulder, int elbow);

struct WalkCycleSettings {
    float duration = 1.0f;
    float hipSwing = 0.35f;       // radians
    float kneeLift = 0.55f;       // radians during swing
    float armSwing = 0.30f;       // radians, opposite the legs
    float rootBob = 0.018f;      // fraction of leg length; applied at pelvis
    float rootSpeed = 0.0f;      // model units/s along local +Z; 0 = in-place
    int samples = 33;            // includes duplicate closing pose
};

// Generates a looping AnimClip with optional forward root motion (engine/fledge/walk_maker.fdg). The rig must
// face model +Z; each joint's local pitch axis is derived from its bind rotation.
AnimClip generateWalkCycle(const Model& model, const WalkRig& rig, const WalkCycleSettings& settings = {});

} // namespace nemi::render
