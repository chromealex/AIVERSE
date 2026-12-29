#pragma once

// Presentation adapter for modular human packages with duplicated skin rigs.
// Each complete rig receives the shared MotionWeave walk generator output;
// partial head/groom roots receive matching pose tracks and root travel.
#include "HumanPreviewAnimation.h"
#include "engine/render/BvhWalkCycle.h"
#include "engine/render/BvhWalkRetarget.h"
#include "engine/render/WalkCycleGenerator.h"
#include <array>
#include <algorithm>
#include <iterator>
#include <map>

namespace nemi::vivid {

struct HumanWalkPreviewStats {
    int completeRigs=0;
    int relaxedArms=0, aPoseArms=0, tPoseArms=0, unknownArms=0;
    int headChannels=0;
};

render::AnimClip humanWalkPreviewClip(const render::Model& model, const render::WalkCycleSettings& settings, HumanWalkPreviewStats* report=nullptr,
                                      const render::BvhMotion* motion=nullptr);

// Captured walk (BVH, MotionBuilder joint names such as the CMU conversions) retargeted to every rig of a
// modular human package (UE / MetaHuman or semantic VIVID names): body, outfit and face skeletons.
// The first complete rig is retargeted with render::retargetBvhWalkCycle; every other rig whose joints
// share that rig's names and bind transforms receives the same keys (identical motion, no seams);
// other complete rigs are retargeted on their own; partial rigs (head-only) copy by exact name.
// Loops span two captured gait cycles when the capture is long enough (options.cycles == 1 asks for
// that default; another value is used as given), else one. `stance` / `legs` describe the planted feet
// of the reference rig so a host that turns the character can hold them in world space.
struct HumanMocapWalk {
    render::AnimClip clip;
    float strideLength = 0, speed = 0;     // model units per cycle / per second
    int completeRigs = 0, copiedRigs = 0, partialRigs = 0, mappedBones = 0;
    int firstFrame = 0, lastFrame = 0;
    float maxStanceSlide = 0, loopMismatch = 0;
    float trunkLeanCorrection = 0, gazeCorrection = 0, gazePitchMin = 0, gazePitchMax = 0;   // degrees
    int cycles = 1;                        // gait cycles per loop
    float keyTime = 0;                     // stance key spacing, seconds
    std::array<std::vector<float>, 2> stance;      // planted weight per key, legs[0] (left) / legs[1]
    std::array<render::BvhWalkLeg, 2> legs;        // reference rig: hip / knee / ankle / ball nodes
    std::array<std::vector<float>, 2> toeStance;   // toe-pivot weights per key (render::BvhWalkCycle::toeStance)
    std::array<int, 2> toeNode{-1, -1};            // reference rig toe contact: node and point in its space
    std::array<render::float3, 2> toeLocal{};
};

HumanMocapWalk humanMocapWalk(const render::Model& model, const render::BvhMotion& motion, const render::BvhWalkCycleOptions& options = {});

} // namespace nemi::vivid
