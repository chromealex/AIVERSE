#pragma once
// MIMIC (video mocap) — fingers from 21-point hand landmarks (MediaPipe Hands / COCO-WholeBody order:
// 0 wrist; thumb 1-4; index 5-8; middle 9-12; ring 13-16; pinky 17-20; each finger base → tip).
//
// Runs after the body solve (PoseSolver): the rig hand already has its rotation, so finger directions are taken
// relative to the captured hand frame (wrist → middle base, index base → pinky base) and re-expressed in the rig
// hand's frame. Each finger bone is swung onto its captured segment direction (fingers are hinges; twist is kept from
// the bind pose). A distal bone without a child node follows its captured tip direction with its parent's bind axis.
// Finger chains come from the host or from suggestFingerChains (names: thumb/index/middle/ring/pinky|little, or the
// hand's child chains in node order). Per hand and frame the solve is independent: GPU twin GpuCapture.h (fingers kernel, tolerance).
#include "engine/animation/capture/PoseSolver.h"

namespace nemi::animation::capture {

// Rig finger bones: [hand side][finger 0..4 thumb..pinky][bone 0..2], -1 when absent.
struct FingerChains {
    std::array<std::array<std::array<int, 3>, 5>, 2> node{};
    FingerChains() { for (auto& s : node) for (auto& f : s) f = {-1, -1, -1}; }
    bool any(int side) const { for (const auto& f : node[size_t(side)]) if (f[0] >= 0) return true; return false; }
};

inline FingerChains suggestFingerChains(const render::Model& m, int leftHand, int rightHand) {
    FingerChains c;
    std::vector<std::string> names;
    std::vector<int> firsts{0}, children;
    for (const auto& n : m.nodes) {
        names.push_back(n.name);
        children.insert(children.end(), n.children.begin(), n.children.end());
        firsts.push_back(int(children.size()));
    }
    for (int s = 0; s < 2; ++s) fledge::captureFindFingers(names, firsts, children, s ? rightHand : leftHand, {&c.node[size_t(s)][0][0], 15});
    return c;
}

// Fledge reads both hands of a frame in place.
static_assert(sizeof(HandFrame) == 168 * sizeof(float) && offsetof(HandPose, confidence) == 63 * sizeof(float));
inline std::span<const float> numbersOf(const HandFrame& h) { return {&h[0].point[0].x, 168}; }

// Swings the finger bones of `pose` (local pose, body already solved) onto the captured hands.
inline void solveFingers(const render::Model& m, render::Pose& pose, const FingerChains& chains, int leftHand, int rightHand,
                         const std::array<const HandPose*, 2>& hands, float minConfidence, const std::vector<int>& parents, const std::vector<render::mat4>& bindWorld) {
    HandFrame both{};
    std::array<int, 2> seen{};
    for (size_t s = 0; s < 2; ++s) if (hands[s] && hands[s]->present(minConfidence)) { both[s] = *hands[s]; seen[s] = 1; }
    if (!seen[0] && !seen[1]) return;
    fledge::captureFingers(pose, parents, m.order, bindWorld, std::array{leftHand, rightHand}, std::span<const int, 30>(&chains.node[0][0][0], 30), seen, numbersOf(both));
}
inline void solveFingers(const render::Model& m, render::Pose& pose, const FingerChains& chains, int leftHand, int rightHand,
                         const std::array<const HandPose*, 2>& hands, float minConfidence = 0.3f) {
    render::Pose bind; render::bindPose(m, bind);
    std::vector<render::mat4> bindWorld; render::worldMatrices(m, bind, bindWorld);
    std::vector<int> parents;
    for (const auto& n : m.nodes) parents.push_back(n.parent);
    solveFingers(m, pose, chains, leftHand, rightHand, hands, minConfidence, parents, bindWorld);
}

// Keep the existing body-only API. Use the same binding and sample indices
// for both solvers. Direction vectors are relative to the observed palm, so
// image observations stay planar even after the body has been lifted.
// GPU-TWIN: exempt — dispatch to existing pose and finger kernels.
// SIMD: exempt — per-clip routing and validity checks.
inline PoseSolveResult solveTrackWithFingers(
    const CaptureTrack& t, const render::Model& rig, std::map<std::string, std::string> roles,
    const PoseSolveSettings& s = {},
    const std::function<std::map<std::string, std::string>(const render::Model&)>& suggestRoles = {}) {
    if (t.hands.empty()) return solveTrack(t, rig, std::move(roles), s, suggestRoles);
    if (t.hands.size() != t.frames.size()) {
        PoseSolveResult r;
        r.error = "hand frame count differs from body frame count";
        return r;
    }
    auto fingers = [&](const RigBinding& binding, std::vector<render::Pose>& poses) {
        const int left = binding.at(SolveRole::LeftHand), right = binding.at(SolveRole::RightHand);
        const FingerChains chains = suggestFingerChains(rig, left, right);
        if (!chains.any(0) && !chains.any(1)) return;
        // A collapsed segment (common in a 2D projection) has no direction.
        // Never feed it into the antiparallel fallback in the swing solver.
        for (size_t i = 0; i < poses.size(); ++i) {
            const auto& hands = t.hands[i];
            const auto usable = [&](int side) { return fledge::captureUsable(numbersOf(hands), side, s.minConfidence) ? &hands[size_t(side)] : nullptr; };
            const std::array<const HandPose*, 2> valid{usable(0), usable(1)};
            if (valid[0] || valid[1]) solveFingers(rig, poses[i], chains, left, right, valid, s.minConfidence, binding.parents, binding.bindWorld);
        }
    };
    return solve_detail::solveAndBake(t, rig, std::move(roles), s, suggestRoles, fingers);
}

} // namespace nemi::animation::capture
