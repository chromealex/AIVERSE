#pragma once
// MIMIC (video mocap) — solving bone rotations of any humanoid rig from a cleaned world capture track.
//
// The solver writes straight onto the target rig, so retargeting is part of the solve: every humanoid role is posed
// by aligning a frame built from the rig's bind pose with the same frame built from the captured joints.
//   * pelvis: hip line + pelvis→neck;  chest: shoulder line + pelvis→neck;  head: ear line + head→nose;
//     spine and neck: halfway between their neighbours.
//   * limbs: bone direction + bend-plane normal (hinge of elbow / knee). A straight limb has no plane; its normal
//     then comes from the parent frame (the bind convention of that limb), blended in by the bend amount.
//   * hands and feet: wrist→hand / ankle→toe direction with the limb normal; kept on the forearm / shin when the
//     format has no such points (COCO 17).
// Roles absent from the rig are skipped; bones without roles follow their bind local rotation. Role names are the
// HumanoidProfile names ("Hips", "LeftUpperArm", ...); the engine does not include libraries/, hosts plug role
// suggestion in through `suggestRoles` (as director::MotionRequest does).
//
// Per frame the solve is independent (frame-parallel), GPU twin: GpuCapture.h poseSolve (tolerance).
#include "engine/animation/capture/TrackCleanup.h"
#include "engine/animation/director/ClipBake.h"
#include "engine/render/Animation.h"
#include <algorithm>
#include <functional>
#include <map>
#include <optional>
#include <utility>
#include <string>

namespace nemi::animation::capture {

using render::quat;

enum class RootMotion : uint8_t {
    Full,       // hips follow the captured pelvis (horizontal from the first frame, height scaled)
    InPlace,    // horizontal motion removed; height kept
    None,       // hips stay at the bind position
};

struct PoseSolveSettings {
    RootMotion rootMotion = RootMotion::Full;
    float minConfidence = 0.3f;
    // Captured lengths are scaled to the rig by the ratio of leg lengths (hip→ankle); 0 = automatic.
    float scale = 0;
    float fps = 0;                   // bake rate; 0 = track fps
    std::string clipName = "capture";
};

struct PoseSolveResult {
    bool ok = false;
    std::string error;
    render::AnimClip clip;
    std::vector<render::Pose> poses;   // one local pose per frame
    std::vector<std::string> missingRoles;
    float scale = 1;
};

namespace solve_detail {

inline float3 positionOf(const render::mat4& m) { return {m.at(0, 3), m.at(1, 3), m.at(2, 3)}; }

} // namespace solve_detail

// Role indices used by the solver; names match HumanoidProfile.
enum class SolveRole : uint8_t {
    Hips, Spine, Chest, UpperChest, Neck, Head,
    LeftShoulder, LeftUpperArm, LeftLowerArm, LeftHand,
    RightShoulder, RightUpperArm, RightLowerArm, RightHand,
    LeftUpperLeg, LeftLowerLeg, LeftFoot, LeftToes,
    RightUpperLeg, RightLowerLeg, RightFoot, RightToes,
    Count
};
inline constexpr std::array<const char*, size_t(SolveRole::Count)> kSolveRoleNames = {
    "Hips", "Spine", "Chest", "UpperChest", "Neck", "Head",
    "LeftShoulder", "LeftUpperArm", "LeftLowerArm", "LeftHand",
    "RightShoulder", "RightUpperArm", "RightLowerArm", "RightHand",
    "LeftUpperLeg", "LeftLowerLeg", "LeftFoot", "LeftToes",
    "RightUpperLeg", "RightLowerLeg", "RightFoot", "RightToes",
};

// The rig, its roles and bind-pose frames, prepared once per solve.
struct RigBinding {
    const render::Model* model = nullptr;
    std::array<int, size_t(SolveRole::Count)> node{};
    render::Pose bind;
    std::vector<render::mat4> bindWorld;
    std::vector<quat> bindWorldRot;
    std::vector<int> parents, order;   // order: parents before children
    std::array<quat, 2> body;          // bind frames of pelvis and chest
    float legLength = 0;               // hip→ankle, bind
    int at(SolveRole r) const { return node[size_t(r)]; }
    fledge::CaptureSkeletonRow row() const {
        return {bind, parents, order, node, {const_cast<render::mat4*>(bindWorld.data()), bindWorld.size()}, {const_cast<quat*>(bindWorldRot.data()), bindWorldRot.size()},
                {const_cast<quat*>(body.data()), 2}};
    }
    float3 bindPos(SolveRole r) const { return solve_detail::positionOf(bindWorld[size_t(at(r))]); }
};

// Resolves roles (role name → node name or path) and the bind frames. Needs Hips, both upper legs and both upper arms.
inline std::optional<RigBinding> bindRig(const render::Model& m, const std::map<std::string, std::string>& roles,
                                         std::string* error = nullptr, std::vector<std::string>* missing = nullptr) {
    RigBinding b;
    b.model = &m;
    std::vector<std::string> names, wanted;
    for (const auto& n : m.nodes) { names.push_back(n.name); b.parents.push_back(n.parent); }
    for (const char* r : kSolveRoleNames) { const auto it = roles.find(r); wanted.push_back(it == roles.end() ? "" : it->second); }
    std::string wrong = fledge::captureRoles(names, b.parents, wanted, b.node);
    if (missing) for (size_t r = 0; r < b.node.size(); ++r) if (b.node[r] < 0) missing->push_back(kSolveRoleNames[r]);
    if (wrong.empty()) {
        render::bindPose(m, b.bind);
        b.bindWorld.resize(m.nodes.size()); b.bindWorldRot.resize(m.nodes.size());
        b.order = m.order;
        if (fledge::captureRest(b.row(), b.legLength)) return b;
        wrong = "degenerate bind pose (hips or shoulders coincide)";
    }
    if (error) *error = wrong;
    return std::nullopt;
}

// Local rotations of all nodes and the place of the hips (w = 1 when it moves) for each frame, one after the other, as poses.
inline std::vector<render::Pose> posesOf(const RigBinding& b, const quat* turns, size_t frames) {
    const size_t n = b.parents.size();
    std::vector<render::Pose> poses(frames, b.bind);
    for (auto& pose : poses) {
        for (size_t k = 0; k < n; ++k) pose[k].r = turns[k];
        if (const quat& t = turns[n]; t.w > 0.5f) pose[size_t(b.at(SolveRole::Hips))].t = {t.x, t.y, t.z};
        turns += n + 1;
    }
    return poses;
}
inline std::vector<render::Pose> solveFrames(const RigBinding& b, fledge::CaptureFrames f, float scale, float3 origin, const PoseSolveSettings& s) {
    std::vector<quat> turns(f.count * (b.parents.size() + 1));
    fledge::solveCapture(b.row(), f, scale, s.minConfidence, origin, int(s.rootMotion), turns);
    return posesOf(b, turns.data(), f.count);
}

// Solves one captured frame onto the rig. `origin` is the captured pelvis of the first frame (root motion).
inline render::Pose solveFrame(const RigBinding& b, const CaptureFrame& f, float scale, float3 origin,
                               const PoseSolveSettings& s = {}) {
    return solveFrames(b, {const_cast<CaptureFrame*>(&f), 1}, scale, origin, s).front();
}

// Captured hip→ankle length (median over frames) for automatic scaling.
inline float captureLegLength(const CaptureTrack& t, float minConfidence = 0.3f) {
    return fledge::captureLeg(framesOf(t), minConfidence);
}

// Run optional, rig-dependent work after body solving and before the single clip bake.
namespace solve_detail {
template <class PostSolve>
inline PoseSolveResult solveAndBake(const CaptureTrack& t, const render::Model& rig, std::map<std::string, std::string> roles,
                                   const PoseSolveSettings& s,
                                   const std::function<std::map<std::string, std::string>(const render::Model&)>& suggestRoles,
                                   PostSolve postSolve) {
    PoseSolveResult r;
    if (t.space != CaptureSpace::World) { r.error = "pose solving needs a world-space track (lift image tracks to 3D first)"; return r; }
    if (t.frames.empty()) { r.error = "track has no frames"; return r; }
    if (roles.empty() && suggestRoles) { try { roles = suggestRoles(rig); } catch (const std::exception&) {} }
    std::string err;
    auto b = bindRig(rig, roles, &err, &r.missingRoles);
    if (!b) { r.error = err; return r; }
    const float capLeg = captureLegLength(t, s.minConfidence);
    r.scale = s.scale > 0 ? s.scale : (capLeg > 1e-4f && b->legLength > 1e-4f ? b->legLength / capLeg : 1.f);
    float3 origin{};
    for (const auto& f : t.frames) if (f.confidence[size_t(CaptureJoint::Pelvis)] >= s.minConfidence) { origin = f.position[size_t(CaptureJoint::Pelvis)]; break; }
    r.poses = solveFrames(*b, framesOf(t), r.scale, origin, s);
    postSolve(*b, r.poses);
    const float fps = s.fps > 0 ? s.fps : std::max(t.fps, 1.f);
    const float duration = float(double(t.frames.size() - 1) / fps);
    r.clip = director::posesToClip(s.clipName, duration, fps, rig, b->bind, r.poses);
    r.ok = true;
    return r;
}

} // namespace solve_detail

// Solves a whole track and bakes it into a clip on the rig.
inline PoseSolveResult solveTrack(const CaptureTrack& t, const render::Model& rig, std::map<std::string, std::string> roles,
                                  const PoseSolveSettings& s = {},
                                  const std::function<std::map<std::string, std::string>(const render::Model&)>& suggestRoles = {}) {
    return solve_detail::solveAndBake(t, rig, std::move(roles), s, suggestRoles,
                                     [](const RigBinding&, std::vector<render::Pose>&) {});
}

} // namespace nemi::animation::capture
