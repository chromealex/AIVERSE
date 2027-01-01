#pragma once
// Motion Director — GPU twin of the built-in provider's per-frame pose evaluation (StubMotionProvider.h
// evaluateStubFrame): reference clips, key-pose overrides and blend, root, then effectors (pelvis translation, two-bone
// IK keeping the bend plane, end rotation) with forward kinematics between steps. Vulkan / GLES 3.1 / Metal from one
// kernel body; one thread per frame. The sequential control values (clip phases, path distance, key-pose choice,
// effector targets) come from StubMotionProvider::plan() on the CPU and are packed per frame.
//
// Check: Tolerance. The output is a presentation clip (float), never simulation state. Differences come from the GPU
// math library (acos, sin, sqrt), fused multiply-add and the full forward-kinematics pass the kernel runs where the CPU
// refreshes a subtree. Stated bounds, checked by tests/render/motion_director_gpu_fixture.h: local translations
// <= 1e-4 m, local rotations <= 0.02 deg, scales <= 1e-5. Morph weights are not evaluated (clips bake TRS only).
// Large clips are dispatched in chunks of at most kMaxGpuQueryEntries frames.
#include "StubMotionProvider.h"
#include "engine/compute/shaders/generated/motion.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <array>
#include <string>
#include <vector>

namespace nemi::animation::director {

using GpuMotionVec4 = std::array<float, 4>;
using GpuMotionUVec4 = std::array<uint32_t, 4>;

struct alignas(16) GpuMotionParams {
    GpuMotionUVec4 info{};     // first frame, frame count in this dispatch, total frames, node count
    GpuMotionUVec4 counts{};   // clips, effectors, plan stride (vec4 per frame), root bone + 1 (0: none)
    GpuMotionUVec4 off{};      // meta offsets: order, clips, channels, key poses
    GpuMotionUVec4 off2{};     // meta offsets: overrides, effectors; root enabled; unused
};
static_assert(sizeof(GpuMotionParams) == 64);

// Packed plan (CPU side). Buffer element counts: meta (uvec4), data (float), plan (vec4); outputs
// pose / world = frames * nodes * 3 vec4 each.
struct GpuMotionPack {
    std::vector<GpuMotionUVec4> meta;
    std::vector<float> data;
    std::vector<GpuMotionVec4> plan;
    GpuMotionParams params;
    uint32_t frames = 0, nodes = 0;
    std::string error;   // empty when the plan fits the kernel
};

inline constexpr uint32_t kGpuMotionMaxNodes = 1024;

inline GpuMotionPack gpuPackMotionPlan(const StubPlan& plan) {
    GpuMotionPack pk;
    const render::Model& m = *plan.model;
    const uint32_t n = uint32_t(m.nodes.size()), clips = uint32_t(plan.clips.size()), effectors = uint32_t(plan.asked.bones.size());
    if (!n || n > kGpuMotionMaxNodes) { pk.error = "skeleton node count outside 1.." + std::to_string(kGpuMotionMaxNodes); return pk; }
    if (plan.frames.empty()) { pk.error = "plan has no frames"; return pk; }
    auto& meta = pk.meta;
    auto& data = pk.data;
    auto pushNode = [&](const render::NodePose& p) {
        data.insert(data.end(), {p.t.x, p.t.y, p.t.z, p.r.x, p.r.y, p.r.z, p.r.w, p.s.x, p.s.y, p.s.z});
    };
    for (uint32_t i = 0; i < n; ++i) { meta.push_back({uint32_t(m.nodes[i].parent + 1), 0, 0, 0}); pushNode(plan.bind[i]); }
    const uint32_t orderBase = uint32_t(meta.size());
    for (int o : m.order) meta.push_back({uint32_t(o), 0, 0, 0});
    // Clips: header per clip, then two entries per channel (translation, rotation and scale channels only).
    const uint32_t clipBase = uint32_t(meta.size());
    meta.resize(meta.size() + clips);
    std::vector<std::pair<const render::AnimChannel*, uint32_t>> channels;   // channel, clip
    for (uint32_t c = 0; c < clips; ++c) {
        uint32_t count = 0;
        const uint32_t first = uint32_t(channels.size());
        for (const auto& ch : plan.clips[c]->channels) {
            if (ch.node < 0 || uint32_t(ch.node) >= n || ch.times.empty() || ch.path == render::AnimChannel::Weights) continue;
            channels.push_back({&ch, c});
            ++count;
        }
        meta[clipBase + c] = {first, count, 0, 0};
    }
    const uint32_t chanBase = uint32_t(meta.size());
    for (const auto& [ch, clip] : channels) {
        const uint32_t comps = ch->path == render::AnimChannel::Rotation ? 4u : 3u;
        const bool cubic = ch->interp == render::AnimChannel::CubicSpline;
        const uint32_t stride = comps * (cubic ? 3u : 1u), keys = uint32_t(ch->times.size());
        if (ch->values.size() < size_t(stride) * keys) { pk.error = "clip channel has fewer values than keys"; return pk; }
        const uint32_t timeOff = uint32_t(data.size());
        data.insert(data.end(), ch->times.begin(), ch->times.end());
        const uint32_t valueOff = uint32_t(data.size());
        data.insert(data.end(), ch->values.begin(), ch->values.begin() + std::ptrdiff_t(size_t(stride) * keys));
        meta.push_back({uint32_t(ch->node), uint32_t(ch->path), uint32_t(ch->interp), keys});
        meta.push_back({timeOff, valueOff, stride, cubic ? comps : 0u});
    }
    const uint32_t kpBase = uint32_t(meta.size());
    meta.resize(meta.size() + plan.keyPoses.size());
    std::vector<GpuMotionUVec4> overrides;
    for (size_t k = 0; k < plan.keyPoses.size(); ++k) {
        meta[kpBase + k] = {uint32_t(overrides.size()), uint32_t(plan.keyPoses[k].size()), 0, 0};
        for (const auto& o : plan.keyPoses[k]) {
            overrides.push_back({uint32_t(o.node), uint32_t(o.mask), uint32_t(data.size()), 0});
            pushNode(o.value);
        }
    }
    const uint32_t ovBase = uint32_t(meta.size());
    meta.insert(meta.end(), overrides.begin(), overrides.end());
    const uint32_t effBase = uint32_t(meta.size());
    for (const auto& e : plan.asked.bones)
        meta.push_back({uint32_t(e.bone), uint32_t(std::max(e.middle, 0)), uint32_t(std::max(e.top, 0)), uint32_t(e.how)});
    meta.push_back({});   // never empty

    const uint32_t stride = 2 + clips + 3 * effectors;
    const float* play = plan.plays.data();
    const StubTarget* target = plan.targets.data();
    for (const auto& fr : plan.frames) {
        pk.plan.push_back({float(fr.keyA), float(fr.keyB), fr.alpha, 0.f});
        pk.plan.push_back({fr.root.position.x, fr.root.position.y, fr.root.position.z, fr.root.yaw});
        for (uint32_t c = 0; c < clips; ++c, play += 2) pk.plan.push_back({play[0], play[1], 0.f, 0.f});
        for (uint32_t e = 0; e < effectors; ++e, ++target) {
            const auto& t = *target;
            pk.plan.push_back({t.position.x, t.position.y, t.position.z, t.weight});
            pk.plan.push_back({t.rotation.x, t.rotation.y, t.rotation.z, t.rotation.w});
            pk.plan.push_back({t.rotate ? 1.f : 0.f, 0.f, 0.f, 0.f});
        }
    }
    if (data.empty()) data.push_back(0.f);
    pk.frames = uint32_t(plan.frames.size());
    pk.nodes = n;
    pk.params.info = {0, 0, pk.frames, n};
    pk.params.counts = {clips, effectors, stride, plan.rootBone >= 0 ? uint32_t(plan.rootBone + 1) : 0u};
    pk.params.off = {orderBase, clipBase, chanBase, kpBase};
    pk.params.off2 = {ovBase, effBase, plan.rootEnabled ? 1u : 0u, 0};
    return pk;
}

// Kernel output (pose buffer, frames * nodes * 3 vec4: translation, rotation, scale) back to poses.
inline void gpuUnpackMotionPoses(const std::vector<GpuMotionVec4>& v, uint32_t frames, uint32_t nodes, std::vector<render::Pose>& out) {
    out.assign(frames, render::Pose(nodes));
    for (uint32_t f = 0; f < frames; ++f)
        for (uint32_t n = 0; n < nodes; ++n) {
            const size_t b = (size_t(f) * nodes + n) * 3;
            auto& p = out[f][n];
            p.t = {v[b][0], v[b][1], v[b][2]};
            p.r = {v[b + 1][0], v[b + 1][1], v[b + 1][2], v[b + 1][3]};
            p.s = {v[b + 2][0], v[b + 2][1], v[b + 2][2]};
        }
}

// The compiled kernel. evaluate() records its dispatches into the current frame (true = encoding accepted, not GPU
// completion; false = use the CPU path). Buffers: meta / data / plan uploaded from gpuPackMotionPlan, pose and world
// frames * nodes * 3 vec4 each (world is scratch).
class GpuMotionEval {
    spatial::GpuKernelSet set_;

public:
    static constexpr uint32_t kBuffers = 5;
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, kBuffers); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::motion::evaluate()}, "Motion Director frame eval");
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
    bool evaluate(gfx::Device& d, const GpuMotionPack& pk, gfx::BufferHandle meta, gfx::BufferHandle data, gfx::BufferHandle plan,
                  gfx::BufferHandle pose, gfx::BufferHandle world) {
        if (!pk.error.empty() || !pk.frames || !set_.ready(d) || !d.frameSerial() || !spatial::gpuBuffersDistinct({meta, data, plan, pose, world}))
            return false;
        GpuMotionParams p = pk.params;
        for (uint32_t first = 0; first < pk.frames; first += spatial::kMaxGpuQueryEntries) {
            const uint32_t count = std::min(spatial::kMaxGpuQueryEntries, pk.frames - first);
            p.info[0] = first; p.info[1] = count;
            if (!set_.encode(d, 0, {meta, data, plan, pose, world}, &p, sizeof(p), count)) return false;
        }
        return true;
    }
};

} // namespace nemi::animation::director
