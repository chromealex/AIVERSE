// MIMIC (video mocap) — GPU twins of the capture pipeline, Vulkan / GLES 3.1 / Metal from one kernel body each.
//
//   kernel            CPU reference                                   threads
//   loess             TrackCleanup.h loessPoint / smoothJoint (offline) frame x joint
//   boneNormalize     TrackCleanup.h normalizeBoneLengths              frame
//   frameScale        Lifting.h frameScale                             frame
//   poseSolve         PoseSolver.h solveFrame (roles, limbs, FK, hips)  frame
//   fingers           FingerSolver.h solveFingers                      frame x hand
//   faceChannels      FaceCapture.h measureFace68 + channelsFromMeasures frame
//   faceSmooth        FaceCapture.h smoothFace                         frame x 4 channels
//   footLock          FootContacts.h lockFootFrame (target, ground, IK) frame x foot
//
// Check: Tolerance. Everything here is presentation data (animation poses, blendshape weights), float, never
// simulation state. Differences come from float vs the CPU's double sums (LOESS, face smoothing), the GPU math
// library (acos, sin, sqrt) and contraction. The LOESS kernel solves the fit in window-normalised time (tau / h, same
// value at tau = 0) so float keeps the precision the CPU gets from double; near-singular windows (fewer than 4 distinct
// samples) may pick the weighted-mean fallback on one side only. Stated bounds, checked by
// tests/render/video_mocap_gpu_fixture.h: positions <= 1e-4 m (world) / 2e-2 px (image), rotations <= 0.01 deg,
// hips translation <= 1e-4 m, face channels <= 1e-4, frame scale relative <= 1e-5.
// The sequential parts stay on the CPU (see docs/agents/motionweave.md, MIMIC twin table): outlier medians and gap
// runs, the live One Euro recurrence, contact hysteresis and root integration, the lifting near/far search (each frame
// depends on the previous one) and the clip calibrations (percentiles). Rig and hand bind data are packed once per
// solve on the CPU (gpuPackRig, gpuPackFingerRig).
// Large clips are dispatched in chunks of at most kMaxGpuQueryEntries threads (`first`).
#pragma once
#include "FingerSolver.h"
#include "FootContacts.h"
#include "FaceCapture.h"
#include "Lifting.h"
#include "engine/compute/shaders/generated/motion_capture.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <array>
#include <vector>

namespace nemi::animation::capture {

using GpuVec4 = std::array<float, 4>;
using GpuUVec4 = std::array<uint32_t, 4>;

struct alignas(16) GpuCaptureParams {
    GpuUVec4 info{};   // first thread, thread count, per-kernel count, per-kernel mode
    GpuVec4 vals{};
    GpuVec4 extra{};
};
static_assert(sizeof(GpuCaptureParams) == 48);

// ---- packing (CPU side)

// Track positions as (x, y, z, confidence), frame-major, kCaptureJointCount per frame; times per frame.
inline std::vector<GpuVec4> gpuPackTrack(const CaptureTrack& t) {
    std::vector<GpuVec4> v;
    v.reserve(t.frames.size() * kCaptureJointCount);
    for (const auto& f : t.frames)
        for (size_t j = 0; j < kCaptureJointCount; ++j) v.push_back({f.position[j].x, f.position[j].y, f.position[j].z, f.confidence[j]});
    if (v.empty()) v.push_back({});
    return v;
}
inline std::vector<float> gpuPackTimes(const CaptureTrack& t) {
    std::vector<float> v;
    for (const auto& f : t.frames) v.push_back(f.time);
    if (v.empty()) v.push_back(0.f);
    return v;
}
inline void gpuUnpackTrack(CaptureTrack& t, const std::vector<GpuVec4>& v) {
    for (size_t i = 0; i < t.frames.size(); ++i)
        for (size_t j = 0; j < kCaptureJointCount; ++j) {
            const auto& p = v[i * kCaptureJointCount + j];
            t.frames[i].position[j] = {p[0], p[1], p[2]};
        }
}
// Bone lengths and parents: (length, parent or -1, 0, 0) per canonical joint.
inline std::vector<GpuVec4> gpuPackBones(const std::array<float, kCaptureJointCount>& len) {
    std::vector<GpuVec4> v;
    for (size_t j = 0; j < kCaptureJointCount; ++j) v.push_back({len[j], float(captureJointParent(j)), 0.f, 0.f});
    return v;
}

// Rig binding for poseSolve: role bind positions and frames, limb table, hips parent, nodes in topological order.
inline constexpr uint32_t kGpuCaptureMaxNodes = 256;   // solved-bone bit mask in the kernel
struct GpuCaptureRig {
    std::vector<GpuVec4> rig;        // 36 entries, layout in engine/compute/shaders/motion_capture.fdg, solve
    std::vector<GpuUVec4> nodes;     // (node, parent + 1, 0, 0) in topological order
    std::vector<GpuVec4> nodeRot;    // per node: bind local rotation, bind world rotation
    uint32_t nodeCount = 0;
};
inline GpuCaptureRig gpuPackRig(const RigBinding& b) {
    using R = SolveRole;
    using J = CaptureJoint;
    GpuCaptureRig g;
    const render::Model& m = *b.model;
    g.nodeCount = uint32_t(m.nodes.size());
    g.rig.assign(36, GpuVec4{});
    for (size_t r = 0; r < size_t(R::Count); ++r) {
        const int n = b.node[r];
        const float3 p = n >= 0 ? solve_detail::positionOf(b.bindWorld[size_t(n)]) : float3{};
        g.rig[r] = {p.x, p.y, p.z, float(n)};
    }
    g.rig[22] = {b.pelvisFrame.x, b.pelvisFrame.y, b.pelvisFrame.z, b.pelvisFrame.w};
    g.rig[23] = {b.chestFrame.x, b.chestFrame.y, b.chestFrame.z, b.chestFrame.w};
    const int hips = b.at(R::Hips);
    const int hp = m.nodes[size_t(hips)].parent;
    if (hp >= 0) {
        const render::mat4& pw = b.bindWorld[size_t(hp)];
        const quat pr = b.bindWorldRot[size_t(hp)];
        const float3 pp = solve_detail::positionOf(pw);
        g.rig[24] = {pp.x, pp.y, pp.z, 1.f};
        g.rig[25] = {pr.x, pr.y, pr.z, pr.w};
        g.rig[26] = {std::max(render::length(float3{pw.at(0, 0), pw.at(1, 0), pw.at(2, 0)}), 1e-6f),
                     std::max(render::length(float3{pw.at(0, 1), pw.at(1, 1), pw.at(2, 1)}), 1e-6f),
                     std::max(render::length(float3{pw.at(0, 2), pw.at(1, 2), pw.at(2, 2)}), 1e-6f), 0.f};
    }
    const R lr[4][4] = {{R::LeftUpperArm, R::LeftLowerArm, R::LeftHand, R::Count},
                        {R::RightUpperArm, R::RightLowerArm, R::RightHand, R::Count},
                        {R::LeftUpperLeg, R::LeftLowerLeg, R::LeftFoot, R::LeftToes},
                        {R::RightUpperLeg, R::RightLowerLeg, R::RightFoot, R::RightToes}};
    const J lj[4][4] = {{J::LeftShoulder, J::LeftElbow, J::LeftWrist, J::LeftHand},
                        {J::RightShoulder, J::RightElbow, J::RightWrist, J::RightHand},
                        {J::LeftHip, J::LeftKnee, J::LeftAnkle, J::LeftToe},
                        {J::RightHip, J::RightKnee, J::RightAnkle, J::RightToe}};
    for (int l = 0; l < 4; ++l) {
        auto role = [](R r) { return r == R::Count ? -1.f : float(int(r)); };
        g.rig[size_t(28 + l)] = {role(lr[l][0]), role(lr[l][1]), role(lr[l][2]), role(lr[l][3])};
        g.rig[size_t(32 + l)] = {float(int(lj[l][0])), float(int(lj[l][1])), float(int(lj[l][2])), float(int(lj[l][3]))};
    }
    for (int n : b.order) g.nodes.push_back({uint32_t(n), uint32_t(m.nodes[size_t(n)].parent + 1), 0u, 0u});
    g.nodeRot.resize(size_t(g.nodeCount) * 2);
    for (size_t n = 0; n < m.nodes.size(); ++n) {
        const quat l = b.bind[n].r, w = b.bindWorldRot[n];
        g.nodeRot[n * 2] = {l.x, l.y, l.z, l.w};
        g.nodeRot[n * 2 + 1] = {w.x, w.y, w.z, w.w};
    }
    if (g.nodes.empty()) g.nodes.push_back({});
    if (g.nodeRot.empty()) g.nodeRot.push_back({});
    return g;
}

// poseSolve output: per frame nodeCount local rotations and one hips translation (w = 1 when set).
inline std::vector<render::Pose> gpuUnpackPoses(const RigBinding& b, const std::vector<GpuVec4>& out, size_t frames) {
    const size_t n = b.model->nodes.size(), stride = n + 1;
    const int hips = b.at(SolveRole::Hips);
    std::vector<render::Pose> poses(frames, b.bind);
    for (size_t f = 0; f < frames; ++f) {
        for (size_t k = 0; k < n; ++k) {
            const auto& q = out[f * stride + k];
            poses[f][k].r = {q[0], q[1], q[2], q[3]};
        }
        const auto& t = out[f * stride + n];
        if (t[3] > 0.5f) poses[f][size_t(hips)].t = {t[0], t[1], t[2]};
    }
    return poses;
}

// Finger bind data, 64 entries per hand (layout in motion_capture.fdg, fingers).
inline std::vector<GpuVec4> gpuPackFingerRig(const render::Model& m, const FingerChains& chains, int leftHand, int rightHand) {
    using namespace solve_detail;
    std::vector<GpuVec4> v(128, GpuVec4{});
    render::Pose bind; render::bindPose(m, bind);
    std::vector<render::mat4> bindWorld; render::worldMatrices(m, bind, bindWorld);
    auto P0 = [&](int n) { return positionOf(bindWorld[size_t(n)]); };
    auto q4 = [](quat q) { return GpuVec4{q.x, q.y, q.z, q.w}; };
    for (int s = 0; s < 2; ++s) {
        const int hand = s ? rightHand : leftHand;
        const size_t rb = size_t(s) * 64;
        if (hand < 0 || size_t(hand) >= m.nodes.size() || !chains.any(s)) continue;
        const auto& F = chains.node[size_t(s)];
        if (F[1][0] < 0 || F[2][0] < 0 || F[4][0] < 0) continue;
        auto bindFrame = frameOf(P0(F[2][0]) - P0(hand), P0(F[1][0]) - P0(F[4][0]));
        if (!bindFrame) continue;
        v[rb] = q4(*bindFrame);
        v[rb + 1] = q4(render::rotationOf(bindWorld[size_t(hand)]));
        v[rb + 2] = {float(hand), 1.f, 0.f, 0.f};
        for (int f = 0; f < 5; ++f) {
            const auto& chain = F[size_t(f)];
            for (int k = 0; k < 3; ++k) {
                const int node = chain[size_t(k)];
                if (node < 0) break;
                const int parent = m.nodes[size_t(node)].parent;
                const int next = k < 2 ? chain[size_t(k + 1)] : -1;
                const float3 bindDir = next >= 0 ? P0(next) - P0(node) : (k > 0 ? P0(node) - P0(chain[size_t(k - 1)]) : P0(node) - P0(hand));
                const size_t e = rb + 3 + size_t(f * 3 + k) * 4;
                v[e] = {float(node), float(parent), 1.f, 0.f};
                v[e + 1] = {bindDir.x, bindDir.y, bindDir.z, 0.f};
                v[e + 2] = q4(render::rotationOf(bindWorld[size_t(node)]));
                v[e + 3] = parent >= 0 ? q4(render::rotationOf(bindWorld[size_t(parent)])) : GpuVec4{0, 0, 0, 1};
            }
        }
    }
    return v;
}

// Hands per frame: 2 x 21 points (x, y, z, confidence); absent hands have confidence 0.
inline void gpuPackHands(std::vector<GpuVec4>& v, const std::array<const HandPose*, 2>& hands) {
    for (int s = 0; s < 2; ++s)
        for (size_t k = 0; k < kHandPoints; ++k) {
            const HandPose* h = hands[size_t(s)];
            v.push_back(h ? GpuVec4{h->point[k].x, h->point[k].y, h->point[k].z, h->confidence[k]} : GpuVec4{});
        }
}

// Face: 68 points per frame (x, y, z, 1 when the frame has a face); output 14 vec4 per frame: 52 channels and
// (confidence, 0, 0, 0).
inline constexpr size_t kGpuFaceStride = 14;
inline std::vector<GpuVec4> gpuPackFace68(const std::vector<std::vector<render::float3>>& frames) {
    std::vector<GpuVec4> v;
    v.reserve(frames.size() * 68);
    for (const auto& p : frames) {
        const bool ok = p.size() >= 68;
        for (size_t k = 0; k < 68; ++k) v.push_back(ok ? GpuVec4{p[k].x, p[k].y, p[k].z, 1.f} : GpuVec4{});
    }
    if (v.empty()) v.push_back({});
    return v;
}
inline std::vector<GpuVec4> gpuPackFaceTrack(const FaceTrack& t) {
    std::vector<GpuVec4> v(std::max<size_t>(1, t.frames.size() * kGpuFaceStride), GpuVec4{});
    for (size_t i = 0; i < t.frames.size(); ++i) {
        for (size_t c = 0; c < kFaceChannelCount; ++c) v[i * kGpuFaceStride + c / 4][c % 4] = t.frames[i].value[c];
        v[i * kGpuFaceStride + 13][0] = t.frames[i].confidence;
    }
    return v;
}
inline void gpuUnpackFaceTrack(FaceTrack& t, const std::vector<GpuVec4>& v) {
    for (size_t i = 0; i < t.frames.size(); ++i) {
        for (size_t c = 0; c < kFaceChannelCount; ++c) t.frames[i].value[c] = v[i * kGpuFaceStride + c / 4][c % 4];
        t.frames[i].confidence = v[i * kGpuFaceStride + 13][0];
    }
}

// Foot lock targets: per frame two (x, y, z, weight), from footLockTargets.
inline std::vector<GpuVec4> gpuPackFootTargets(const CaptureTrack& t, const FootContacts& c, const ContactSettings& cs) {
    std::vector<GpuVec4> v(std::max<size_t>(1, t.frames.size() * 2), GpuVec4{});
    std::vector<float3> target;
    std::vector<float> w;
    for (int s = 0; s < 2; ++s) {
        footLockTargets(t, c, s, cs, target, w);
        for (size_t k = 0; k < t.frames.size(); ++k) v[k * 2 + size_t(s)] = {target[k].x, target[k].y, target[k].z, w[k]};
    }
    return v;
}

// ---- kernels

// motion_capture.fdg has these numbers.
static_assert(kCaptureJointCount == 26 && int(CaptureJoint::Neck) == 1 && int(CaptureJoint::LeftHip) == 3 && int(CaptureJoint::LeftToe) == 7 &&
              int(CaptureJoint::RightHip) == 8 && int(CaptureJoint::LeftShoulder) == 13 && int(CaptureJoint::RightShoulder) == 17 &&
              int(CaptureJoint::Nose) == 21 && int(CaptureJoint::LeftEar) == 24 && int(CaptureJoint::RightEar) == 25);
static_assert(int(SolveRole::Hips) == 0 && int(SolveRole::Head) == 5 && int(SolveRole::Count) == 22);

// The compiled kernels. Every call records its dispatches into the current frame (true = encoding accepted, not GPU
// completion; false = use the CPU path). Buffer sizes follow the pack helpers above.
class GpuCapture {
    spatial::GpuKernelSet set_;
    enum Kernel : uint32_t { Loess, Bone, Scale, Pose, Finger, Face, FaceSmooth, Foot };

    bool run(gfx::Device& d, Kernel k, std::initializer_list<gfx::BufferHandle> buffers, uint32_t threads,
             GpuCaptureParams p) {
        if (!set_.ready(d) || !d.frameSerial() || !spatial::gpuBuffersDistinct(buffers)) return false;
        for (uint32_t first = 0; first < threads; first += spatial::kMaxGpuQueryEntries) {
            const uint32_t count = std::min(spatial::kMaxGpuQueryEntries, threads - first);
            p.info[0] = first; p.info[1] = count;
            if (!set_.encode(d, size_t(k), buffers, &p, sizeof(p), count)) return false;
        }
        return true;
    }

public:
    static constexpr uint32_t kMaxBuffers = 6;
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, kMaxBuffers); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::motion_capture::smoothPoints(), compute::motion_capture::evenBones(), compute::motion_capture::pictureScale(),
             compute::motion_capture::solve(), compute::motion_capture::fingers(), compute::motion_capture::face(),
             compute::motion_capture::smoothFace(), compute::motion_capture::keepFeet()}, "MIMIC capture twins");
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }

    // LOESS smoothing of present points (pos, times from gpuPackTrack / gpuPackTimes) into out (same size).
    bool loess(gfx::Device& d, gfx::BufferHandle pos, gfx::BufferHandle times, gfx::BufferHandle out, uint32_t frames,
               float halfWindowSeconds, float minConfidence) {
        if (!frames || halfWindowSeconds <= 0) return false;
        GpuCaptureParams p; p.info[2] = frames; p.vals = {halfWindowSeconds, minConfidence, 0, 0};
        return run(d, Loess, {pos, times, out}, frames * uint32_t(kCaptureJointCount), p);
    }
    bool normalizeBones(gfx::Device& d, gfx::BufferHandle pos, gfx::BufferHandle bones, gfx::BufferHandle out, uint32_t frames, float minConfidence) {
        if (!frames) return false;
        GpuCaptureParams p; p.info[2] = frames; p.vals = {0, minConfidence, 0, 0};
        return run(d, Bone, {pos, bones, out}, frames, p);
    }
    // Pixels per metre per frame (out: one float per frame).
    bool frameScale(gfx::Device& d, gfx::BufferHandle pos, gfx::BufferHandle bones, gfx::BufferHandle out, uint32_t frames,
                    float minConfidence, float slack = 1.08f) {
        if (!frames) return false;
        GpuCaptureParams p; p.info[2] = frames; p.vals = {0, minConfidence, slack, 0};
        return run(d, Scale, {pos, bones, out}, frames, p);
    }
    // world: frames * nodeCount vec4 scratch (kept for fingers); out: frames * (nodeCount + 1) vec4.
    bool solvePoses(gfx::Device& d, gfx::BufferHandle frames, gfx::BufferHandle rig, gfx::BufferHandle nodes, gfx::BufferHandle nodeRot,
                    gfx::BufferHandle world, gfx::BufferHandle out, uint32_t frameCount, uint32_t nodeCount, float scale, float3 origin,
                    const PoseSolveSettings& s) {
        if (!frameCount || !nodeCount || nodeCount > kGpuCaptureMaxNodes) return false;
        GpuCaptureParams p; p.info[2] = nodeCount; p.info[3] = uint32_t(s.rootMotion);
        p.vals = {scale, s.minConfidence, 0, 0}; p.extra = {origin.x, origin.y, origin.z, 0};
        return run(d, Pose, {frames, rig, nodes, nodeRot, world, out}, frameCount, p);
    }
    // After solvePoses on the same world / out buffers. hands: frames * 42 vec4 (gpuPackHands per frame).
    bool solveFingers(gfx::Device& d, gfx::BufferHandle hands, gfx::BufferHandle fingerRig, gfx::BufferHandle world, gfx::BufferHandle out,
                      uint32_t frameCount, uint32_t nodeCount, float minConfidence) {
        if (!frameCount || !nodeCount || nodeCount > kGpuCaptureMaxNodes) return false;
        GpuCaptureParams p; p.info[2] = nodeCount; p.vals = {0, minConfidence, 0, 0};
        return run(d, Finger, {hands, fingerRig, world, out}, frameCount * 2, p);
    }
    // 68-point landmarks (gpuPackFace68) to channels (kGpuFaceStride vec4 per frame).
    bool faceChannels(gfx::Device& d, gfx::BufferHandle points, gfx::BufferHandle out, uint32_t frames, const FaceNeutral& n) {
        if (!frames) return false;
        GpuCaptureParams p; p.info[2] = frames; p.vals = {n.earOpen, n.lipGap, n.mouthWidth, n.browLeft}; p.extra = {n.browRight, 0, 0, 0};
        return run(d, Face, {points, out}, frames, p);
    }
    bool smoothFace(gfx::Device& d, gfx::BufferHandle face, gfx::BufferHandle times, gfx::BufferHandle out, uint32_t frames, float halfWindowSeconds = 0.05f) {
        if (!frames || halfWindowSeconds <= 0) return false;
        GpuCaptureParams p; p.info[2] = frames; p.vals = {halfWindowSeconds, 0, 0, 0};
        return run(d, FaceSmooth, {face, times, out}, frames * 13, p);
    }
    // In place on pos (gpuPackTrack), targets from gpuPackFootTargets.
    bool lockFeet(gfx::Device& d, gfx::BufferHandle pos, gfx::BufferHandle targets, uint32_t frames, const ContactSettings& cs) {
        if (!frames) return false;
        GpuCaptureParams p; p.info[2] = frames; p.vals = {0, cs.minConfidence, cs.ankleHeight, 0};
        return run(d, Foot, {pos, targets}, frames * 2, p);
    }
};

} // namespace nemi::animation::capture
