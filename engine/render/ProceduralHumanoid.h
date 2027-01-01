// Procedural humanoid + locomotion clips: shared engine content for MotionWeave
// tests, review renders, CPU benchmarks and any host that needs a rigged
// character without asset files (e.g. the museum animation hall). The skeleton
// (53 bones, humanoid proportions in metres, +Y up, +Z forward) and every clip
// are generated here; addMannequinMeshes() gives it an artist-mannequin body.
// Formerly tests/animation/HumanoidLocomotionFixture.h (kept as a forwarder).
//
// Clips are authored with ROOT MOTION on bone "root" (translation + yaw) and
// planted feet: during stance a foot is fixed in model space while the root
// moves, so playing the in-place variant ("*_IP", root channels removed) on a
// host that moves the character at the clip speed gives zero foot slide.
// Legs are posed with the engine's solveTwoBoneIK at authoring time, then
// baked into 30 Hz linear keys like an imported clip.
//
//   Idle      2.0 s  loop, breathing, feet together
//   Walk      1.0 s  loop, 1.2 m/s, duty 0.60
//   Run       0.7 s  loop, 3.0 m/s, duty 0.38
//   Stop      1.0 s  walk -> idle, root decelerates 0.36 m
//   TurnLeft  1.0 s  in place, root yaw 0 -> +90 deg, two steps
//   Walk_IP, Run_IP, Stop_IP, TurnLeft_IP: root channels stripped.
#pragma once
#include "engine/render/Animation.h"
#include "engine/render/ProceduralMesh.h"
#include <string>
#include <vector>

namespace nemi::render::humanoid {
using render::AnimChannel;
using render::AnimClip;
using render::float3;
using render::mat4;
using render::Model;
using render::Pose;
using render::quat;

inline constexpr float kPi = 3.14159265358979f;
inline constexpr float kAnkleHeight = .08f;
inline constexpr float kWalkSpeed = 1.2f, kWalkCycle = 1.f, kWalkDuty = .6f;
inline constexpr float kRunSpeed = 3.f, kRunCycle = .7f, kRunDuty = .38f;
inline constexpr float kStopDistance = .36f;

struct HumanoidBones {
    int root = -1, hips = -1, spine = -1, chest = -1, upperChest = -1, neck = -1, head = -1;
    int thigh[2]{-1, -1}, shin[2]{-1, -1}, foot[2]{-1, -1}, toe[2]{-1, -1};
    int clavicle[2]{-1, -1}, upperArm[2]{-1, -1}, foreArm[2]{-1, -1}, hand[2]{-1, -1};
    std::vector<int> fingers; // 30 finger joints
};

// The figure, its moves and its body are engine/fledge/mannequin.fdg.
inline quat yawQ(float a) { return quat::axisAngle({0, 1, 0}, a); }
inline float3 posOf(const mat4& m) { return {m.at(0, 3), m.at(1, 3), m.at(2, 3)}; }

// Skeleton only (no clips). Order is parents-before-children by construction.
Model makeHumanoidSkeleton(HumanoidBones* out = nullptr);
AnimClip stripRootMotion(const AnimClip& clip, int root, const std::string& name);
// Skeleton + Idle/Walk/Run/Stop/TurnLeft (+ *_IP in-place variants).
Model makeHumanoid(HumanoidBones* out = nullptr);
// Extra looping gaits for larger motion-matching databases: `count` speeds
// evenly spaced in [0.8, 3.6] m/s named "Gait00".."GaitNN" (root motion kept).
void addGaitVariants(Model& m, const HumanoidBones& b, int count);

// Artist-mannequin body for the procedural skeleton: rigid tapered limbs, ball joints, an egg
// head, mitten hands and wedge feet, one mesh per body bone in that bone's local space (bind
// rotations are identity, so local axes are model axes). The parts follow the animated node
// matrices of any pose; no skinning is involved. Returns the number of meshes added.
struct MannequinStyle {
    float4 body{0.72f, 0.52f, 0.33f, 1};   // linear: light lacquered beech
    float4 joint{0.10f, 0.10f, 0.11f, 1};  // dark steel ball joints
    float bodyRoughness = 0.45f, jointRoughness = 0.3f, jointMetallic = 0.8f;
    int segments = 18;
};
int addMannequinMeshes(Model& m, const HumanoidBones& b, const MannequinStyle& style = {});
} // namespace nemi::render::humanoid
