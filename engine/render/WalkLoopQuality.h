#pragma once

// MotionWeave: objective quality of a looping, root-motion walk clip (any rig, any source).
//
// Measures what a viewer sees when a host plays the clip in a loop and carries the root travel itself
// (constant pace along a straight line, stride per loop):
//  * Seam: the pose gap (C0) and the velocity jump (C1) of every animated node at the loop point, the
//    velocity jump compared with the same node's step-to-step variation inside the loop (a jump within
//    that natural variation is invisible; a jump several times larger reads as a hitch every loop).
//  * Stance slip per leg: horizontal ankle speed while the leg's stance weight says "planted", the drift
//    of the ankle within one plant, and ground skating of the foot's contact points (heel and toe, or the
//    ball joint when the rig has one): any contact point within `contactHeight` of the floor that moves.
// Pure function of the clip: no state, no allocation outside the call. Units are model units (and
// model units per second); the caller converts.
#include "Animation.h"
#include "BvhWalkCycle.h"
#include <array>
#include <vector>

namespace nemi::render {

struct WalkLoopQualityOptions {
    float contactHeight = -1;        // model units above a contact's ground level that count as touching (<0: 0.5 % of the leg)
    float floorY = 1e30f;            // bind height of the virtual heel / toe points (1e30: the model's lowest bound
                                     // when it lies below the ankles, else the lowest bind ankle)
    float plantedWeight = 0.5f;      // stance weight at or above which the leg counts as planted
    // Toe contact per leg (point `toeLocal` in node `toeNode`'s space, e.g. BvhWalkCycle::toeNode/toeLocal);
    // -1: the leg's ball joint, else a virtual toe a quarter leg length ahead of the ankle on the floor.
    std::array<int, 2> toeNode{-1, -1};
    std::array<float3, 2> toeLocal{};
};

struct WalkLegQuality {
    int plants = 0;                  // planted intervals per loop
    float plantedFraction = 0;       // share of keys planted
    float plantedSpeedMean = 0, plantedSpeedMax = 0;   // horizontal ankle speed while planted (units / s)
    float plantedDrift = 0;          // largest horizontal ankle distance from its plant-onset position (units)
    float skateDistance = 0;         // horizontal travel of contact points while on the ground, per loop (units)
    float skateHeel = 0, skateToe = 0;   // the same split by contact point
    float penetration = 0;           // deepest contact point below its ground level (units): a foot sinking into the floor
    float penetrationHeel = 0, penetrationToe = 0;
    float swingClearance = 0;        // lowest contact point height above ground while the leg is not planted (units)
    float skateSpeedMax = 0;         // fastest grounded contact point (units / s)
};

struct WalkLoopQuality {
    int keys = 0;                    // keys per loop (N); key spacing = keyTime
    float keyTime = 0;
    float3 stride{};                 // root travel per loop (model space)
    float seamGap = 0;               // max |P(duration) - P(0) - stride| over nodes (units)
    float seamJump = 0;              // largest velocity jump at the seam (units / s)
    int seamJumpNode = -1;
    float seamRatio = 0;             // largest (seam jump / p99 of the node's interior jumps)
    int seamRatioNode = -1;
    float seamAngularJump = 0;       // largest local angular-velocity jump of a rotation channel at the seam (rad / s)
    float seamAngularRatio = 0;      // and the largest ratio to the channel's interior p99
    int seamAngularNode = -1;
    std::array<WalkLegQuality, 2> legs;
};

// `stance`/`keyTime`: per-key planted weights as produced by retargetBvhWalkCycle (BvhWalkCycle::stance);
// empty stance arrays skip the planted metrics (skating is still measured). In engine/fledge/walk_measure.fdg.
WalkLoopQuality measureWalkLoop(const Model& model, const AnimClip& clip, const std::array<BvhWalkLeg, 2>& legs,
                                const std::array<std::vector<float>, 2>& stance, float keyTime, const WalkLoopQualityOptions& options = {});

} // namespace nemi::render
