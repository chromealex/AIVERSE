#pragma once

// MotionWeave: a looping, root-motion walk cycle retargeted from a captured BVH walk (engine/fledge/walk_loop.fdg).
//
// Generic (any humanoid target, any BVH with a rest/T-pose frame): the caller names the bones.
//  * Rest alignment: every mapped target bone is first turned so that its bind direction (towards its
//    "aim" bone, plus an optional left/right side vector) matches the source rest pose (BVH frame 0,
//    the T-pose of MotionBuilder-style conversions such as the CMU set). An A-pose target therefore
//    receives T-pose-relative arm motion correctly instead of raised arms.
//  * Motion: target world rotation = sourceWorld(f) * sourceRest^-1 * alignment * targetBind, turned
//    about the vertical so that the clip travels along the target's forward axis.
//  * Cycle: the most similar pair of frames `cycles` gait cycles apart (legs, arms, hip height) delimits
//    the loop; the remaining joint mismatch is distributed over the loop so the last key equals the first.
//    Several captured cycles per loop keep the natural step-to-step variation (one cycle repeated reads
//    as mechanical).
//  * Root motion: the root node travels in a straight line at the cycle's mean speed (strideLength per
//    cycle), the residual (sway, surge, bob) stays on the pelvis, so a host that moves the character
//    at strideLength / duration keeps the captured stance feet where they were planted.
//  * Ground: per frame the lowest contact joint (ankles / balls) is put back at its bind height.
//  * Stance lock: while a source foot is planted (slow and low), the target ankle is held at one
//    position with two-bone IK (smoothly blended in and out), removing the remaining slide caused by
//    proportion differences between the performer and the target. The per-key stance weights are kept
//    in the result (BvhWalkCycle::stance) so a host that turns or slows the root at run time can hold
//    the planted feet in world space with the same two-bone IK.
//  * Toe pivot: a foot is on the ground longer than its ankle is still. After heel-off the foot rolls
//    over the ball (the source toe joint stays planted while the ankle rises and moves on); the ankle
//    lock alone lets go there and the target toe skates by the proportion difference. The source toe
//    joint gets its own stance weights; while it is planted the target toe point (the rig's ball joint,
//    or the source toe offset carried rigidly by the target ankle) is held where it was when the ankle
//    was locked, and the ankle IK target follows the foot's rotation about it (heel-off, push-off).
#include "Animation.h"
#include "BvhWalkRetarget.h"
#include <array>
#include <string>
#include <vector>

namespace nemi::render {

struct BvhRetargetBone {
    std::string source;              // BVH joint name
    int target = -1;                 // target node
    std::string sourceAim;           // BVH joint the bone points at (empty: inherit parent's alignment)
    int targetAim = -1;
    std::string sourceSideL, sourceSideR;   // optional lateral pair (pelvis, chest): twist alignment
    int targetSideL = -1, targetSideR = -1;
};

struct BvhWalkLeg { int hip = -1, knee = -1, ankle = -1, ball = -1; std::string sourceAnkle, sourceBall; };

struct BvhWalkCycleOptions {
    float minCycleSeconds = 0.8f, maxCycleSeconds = 1.6f;   // one gait cycle (two steps)
    int cycles = 1;                  // gait cycles per loop (1..4); throws if the capture is too short
    bool lockStanceFeet = true;
    bool lockToes = true;            // toe pivot after heel-off (needs BvhWalkLeg::sourceBall); false = ankle only
    // Heel on the floor: a heel point on the sole (model bounds minimum) just behind each ankle joins the ground
    // pass, so a toe-up foot at heel strike does not sink into the floor (rigs have no heel joint).
    bool groundHeels = true;
    // Seam: the loop end cross-fades over this time into the capture frames before the loop start, so
    // velocities match at the loop point (needs that much capture before the start; 0 = linear closure only).
    float loopBlendSeconds = 0.25f;
    // Posture levelling (optional, -1 = off). A capture's rest/T-pose frame rarely matches the
    // performer's neutral head and trunk carriage: deltas from it can leave the target leaning or
    // looking up. The cycle-mean forward lean of `trunkTop` (measured on its up axis, relative to the
    // target bind) is set to `trunkLeanDegrees` by a constant world-space tilt at `trunkBase`; then the
    // cycle-mean pitch of `head` (its bind forward) is set to `gazePitchDegrees` at `neckBase`.
    // Per-frame motion (bob, nod, sway) is kept.
    int trunkBase = -1, trunkTop = -1, neckBase = -1, head = -1;
    // Bones whose cycle-mean rotation (relative to the target bind) is removed, keeping only their
    // motion: shoulders (clavicles) of a T-pose capture are raised in the rest frame and would sit
    // depressed on an A-pose target. Mapped children keep their world rotation (arms hang as captured).
    std::vector<int> meanRelative;
    float trunkLeanDegrees = 3.f, gazePitchDegrees = 0.f;
    float stanceSpeed = 0.35f;       // source ankle speed below this (target leg lengths / s) = planted
    float stanceWindowSeconds = 0.025f;   // velocity / smoothing window of the stance detection
    // Baked lock strength = min(1, stance weight / lockFullAt): a key that counts as planted (weight >= 0.5)
    // is held fully; only the ramps below it blend (1 = lock strength equals the weight, the old behaviour).
    float lockFullAt = 0.5f;
    std::string name = "mocap_walk";
};

struct BvhWalkCycle {
    AnimClip clip;                   // looping, root travel along the target forward axis
    float strideLength = 0;          // root travel per cycle, model units
    float speed = 0;                 // strideLength / clip.duration
    int firstFrame = 0, lastFrame = 0;
    float loopMismatch = 0;          // pose distance closed by the loop correction (radians, summed)
    float maxStanceSlide = 0;        // largest planted-ankle drift left after locking, model units
    float trunkLeanCorrection = 0, gazeCorrection = 0;   // degrees applied by posture levelling
    float gazePitchMin = 0, gazePitchMax = 0;            // head pitch over the cycle after levelling, degrees
    int mappedBones = 0;
    int cycles = 1;                  // gait cycles in the loop
    int seamBlendKeys = 0;           // keys cross-faded into the pre-loop capture at the seam (0: none)
    float keyTime = 0;               // key spacing (seconds): key k is at k * keyTime
    // Planted weight per key (0..1) of legs[0] / legs[1], keys 0..N (the last equals the first).
    std::array<std::vector<float>, 2> stance;
    // Toe contact per leg: planted weight per key (empty without a source toe joint) and the toe point,
    // `toeLocal` in the space of node `toeNode` (the rig's ball joint, or the ankle carrying the source
    // toe offset). The same point the toe pivot holds; hosts and measurements use it as the toe contact.
    std::array<std::vector<float>, 2> toeStance;
    std::array<int, 2> toeNode{-1, -1};
    std::array<float3, 2> toeLocal{};
};

// Stance weight of one leg at clip time t (cyclic, linear between keys k * keyTime); 0 without data.
float bvhWalkStanceAt(const std::array<std::vector<float>, 2>& stance, float keyTime, float duration, int leg, float t);
inline float bvhWalkStanceAt(const BvhWalkCycle& cycle, int leg, float t) {
    return bvhWalkStanceAt(cycle.stance, cycle.keyTime, cycle.clip.duration, leg, t);
}

// `root`: the target node carrying root travel; `pelvis`: the bone that receives the hip translation
// (must be mapped, as the source root). legs[0] = left, legs[1] = right.
// Throws std::invalid_argument when the capture or the rig does not allow it.
BvhWalkCycle retargetBvhWalkCycle(const BvhMotion& motion, const Model& model, int root, int pelvis,
                                  const std::vector<BvhRetargetBone>& bones, const std::array<BvhWalkLeg, 2>& legs,
                                  const BvhWalkCycleOptions& options = {});

// Run-time stance lock for a walk cycle played along a path that turns (or a root that moves differently
// from the captured straight line): while a leg's stance weight is up, its ankle keeps the world position
// it had when the foot was planted, held with the same two-bone IK the cycle uses (solveTwoBoneIK), so
// planted feet stop skating sideways on curves. The correction is capped (maxOffset, world units): past it
// the anchor follows the foot, so a large turn reads as a small pivot instead of a stretched leg.
// Presentation only: no simulation state; call reset() after a teleport or when the clip changes.
struct BvhWalkStanceLock {
    float maxOffset = 0.06f;         // world units
    float plantAt = 0.5f, releaseAt = 0.05f;
    std::array<bool, 2> planted{};
    std::array<float3, 2> anchor{};
    void reset() { planted = {}; anchor = {}; }
    // `pose`: model-space pose of `model` (already sampled); `modelToWorld`: its placement this frame;
    // `weight[leg]`: stance weight (bvhWalkStanceAt x walk blend weight). Returns the largest horizontal
    // correction applied this frame (world units).
    float apply(const Model& model, Pose& pose, const mat4& modelToWorld, const std::array<BvhWalkLeg, 2>& legs, const std::array<float, 2>& weight);
};

} // namespace nemi::render
