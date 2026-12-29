#pragma once
// Motion Director built-in provider "director.stub": produces a clip that satisfies a sequence without a learned model.
//
// Per frame:
//   1. base pose — bind pose, then active reference clips (speed-matched to the root path when a reference speed is
//      known: AnimClip::rootSpeed or providerParams.referenceSpeed[clip]);
//   2. key poses — the two neighbouring key poses (bones or a sampled clip) are applied over the base and blended with
//      an eased weight; holds keep a pose;
//   3. root — the root bone follows the path (horizontal clip root motion is replaced by the path), yaw from facing;
//   4. effectors — pelvis/root targets translate the bone, limb targets use the engine two-bone IK
//      (render::solveTwoBoneIK, keeping the current bend plane), optional end rotation; contact keys hold position.
// Every key time is measured afterwards and reported in MotionResult::constraints.
//
// Prompts are ignored (capabilities.prompts = false). Deterministic for a given request.
// Split for the GPU twin: plan() resolves the request and samples every per-frame control value sequentially (clip
// phases, path distance, key-pose choice, effector targets); evaluateStubFrame() is the per-frame pose evaluation
// (steps 1-4). Both and the measuring are in engine/fledge/motion_director.fdg, the CPU reference of the GPU twin in GpuMotionEval.h (check: Tolerance, presentation data).
#include "ClipBake.h"
#include "MotionProvider.h"
#include <cmath>
#include <optional>
#include <set>

namespace nemi::animation::director {

namespace stub_detail {

// Resolves a bone by hierarchy path ("root/hips/spine"), plain node name, or humanoid role through `roles`.
class BoneResolver {
public:
    BoneResolver(const render::Model& m, std::map<std::string, std::string> roles,
                 const std::function<std::map<std::string, std::string>(const render::Model&)>& suggest = {})
        : model_(m), roles_(std::move(roles)) {
        if (roles_.empty() && suggest) {
            try { roles_ = suggest(m); } catch (const std::exception&) {}   // unnamed or cyclic hierarchies: no suggestions
        }
    }
    int find(const std::string& bone, const std::string& role = {}) const {
        if (!bone.empty()) {
            if (bone.find('/') != std::string::npos) {
                for (size_t i = 0; i < model_.nodes.size(); ++i) if (pathOf(int(i)) == bone) return int(i);
                return -1;
            }
            int hit = -1;
            for (size_t i = 0; i < model_.nodes.size(); ++i)
                if (model_.nodes[i].name == bone) { if (hit >= 0) return -2; hit = int(i); }   // -2: ambiguous
            if (hit == -1) if (auto it = roles_.find(bone); it != roles_.end() && it->second != bone) return find(it->second);
            return hit;
        }
        if (!role.empty()) {
            auto it = roles_.find(role);
            return it == roles_.end() ? -1 : find(it->second);
        }
        return -1;
    }
    std::string roleOf(int node) const {
        for (const auto& [role, path] : roles_) if (find(path) == node) return role;
        return {};
    }
private:
    // "root/hips/spine" for a node; empty for unnamed or cyclic hierarchies (same spelling as GenericRetarget bonePath).
    std::string pathOf(int node) const {
        std::string path;
        for (size_t visited = 0; node >= 0; ++visited) {
            if (size_t(node) >= model_.nodes.size() || visited > model_.nodes.size()) return {};
            const auto& n = model_.nodes[size_t(node)];
            if (n.name.empty()) return {};
            path = path.empty() ? n.name : n.name + "/" + path;
            node = n.parent;
        }
        return path;
    }
    const render::Model& model_;
    std::map<std::string, std::string> roles_;
};

enum class EffectorMode : int32_t { Translate, TwoBone, RotateOnly };   // MotionGoalBone::how

} // namespace stub_detail

// Per-frame evaluation input. Everything sequential lives here; frames are independent once the plan exists.
struct StubOverride { int32_t node = -1, mask = 0; render::NodePose value; };   // mask: 1 translation, 2 rotation, 4 scale
struct StubFrame {
    int32_t keyA = -1, keyB = -1;              // key poses to blend (-1: none)
    float alpha = 0;
    RootSample root;
};
struct StubTarget { float3 position{}; float weight = 0; quat rotation{}; int32_t rotate = 0; };
struct StubPlan {
    const render::Model* model = nullptr;
    render::Pose bind;
    std::vector<int> parents;
    std::vector<const render::AnimClip*> clips;          // reference clips, per sequence clip
    std::vector<std::vector<StubOverride>> keyPoses;     // one entry per node: sampled source clip, then bone values
    fledge::MotionAsked asked;                           // effectors in evaluation order (pelvis / root translation first) and what is measured
    std::vector<std::string> trackIds;                   // of these effectors
    int rootBone = -1;
    bool rootEnabled = false;
    std::vector<StubFrame> frames;
    std::vector<float> plays;                            // per frame and clip: time, weight; weight 0 = inactive this frame
    std::vector<StubTarget> targets;                     // per frame and effector, world space; weight 0 = inactive this frame
};

// Steps 1-4 of one frame: pose (local) and world matrices. CPU reference of GpuMotionEval.
inline void evaluateStubFrame(const StubPlan& plan, size_t f, render::Pose& pose, std::vector<render::mat4>& world) {
    const StubFrame& fr = plan.frames[f];
    pose = plan.bind;
    const size_t clips = plan.clips.size(), effectors = plan.asked.bones.size();
    for (size_t c = 0; c < clips; ++c) {
        const float* play = &plan.plays[(f * clips + c) * 2];
        if (play[1] > 0) render::sampleClip(*plan.clips[c], play[0], pose, play[1]);
    }
    const auto rows = [](const auto& list, size_t first, size_t count) {
        return fledge::MotionRows{const_cast<void*>(static_cast<const void*>(list.data() + first)), count, sizeof(list[0])};
    };
    static const std::vector<StubOverride> none;
    const auto& a = fr.keyA >= 0 ? plan.keyPoses[size_t(fr.keyA)] : none;
    const auto& b = fr.keyB >= 0 ? plan.keyPoses[size_t(fr.keyB)] : none;
    const int root = plan.rootEnabled ? plan.rootBone : -1;
    fledge::motionFrame(pose, world, plan.parents, plan.model->order, &fr, rows(a, 0, a.size()), rows(b, 0, b.size()), root,
                        root >= 0 ? plan.bind[size_t(root)].t : float3{}, plan.asked.bones, rows(plan.targets, f * effectors, effectors));
}

class StubMotionProvider final {
public:
    static constexpr float kEffectorTolerance = 0.01f;   // metres; as in motion_director.fdg
    static constexpr float kKeyPoseTolerance = 0.02f;    // radians
    static ProviderInfo info() {
        ProviderInfo i;
        i.id = "director.stub"; i.name = "Interpolation + IK (built-in)"; i.version = "1";
        i.capabilities.rootPath = i.capabilities.keyPoses = i.capabilities.effectors = true;
        i.capabilities.referenceClips = i.capabilities.deterministic = true;
        return i;
    }

    static MotionResult generate(const MotionRequest& request, MotionProgress* progress = nullptr) {
        MotionResult r;
        StubPlan plan;
        if (!makePlan(request, plan, r)) return r;
        const MotionSequence& s = *request.sequence;
        render::Pose pose;
        std::vector<render::mat4> world;
        std::vector<render::Pose> out(plan.frames.size());
        std::vector<fledge::MotionMiss> room;
        for (size_t f = 0; f < plan.frames.size(); ++f) {
            if (progress && progress->cancelled()) { r.cancelled = true; r.error = "cancelled"; return r; }
            evaluateStubFrame(plan, f, pose, world);
            measure(s, plan, world, pose, f, room, r);
            out[f] = pose;
            if (progress) progress->set(float(f + 1) / float(plan.frames.size()));
        }
        r.clip = posesToClip(s.name, s.duration, s.fps, *request.skeleton, plan.bind, out);
        r.notifies = s.notifies;
        r.ok = true;
        return r;
    }

    // Resolves the request and samples every per-frame control value (sequential), without evaluating poses.
    // False with r.error / r.diagnostics set when something does not resolve.
    bool plan(const MotionRequest& request, StubPlan& out, MotionResult& r) const { return makePlan(request, out, r); }

    // Measures any provider's clip against the request's constraints (effector keys, key poses, root path) with the
    // same tolerances as the stub: hosts call it for providers that report no constraints (neural, external), so a
    // missed target is never hidden. Replaces r.constraints and the max errors; false if the request does not resolve.
    bool audit(const MotionRequest& request, MotionResult& r) const {
        MotionResult scratch;
        StubPlan plan;
        if (!makePlan(request, plan, scratch)) { r.diagnostics = scratch.diagnostics; return false; }
        const MotionSequence& s = *request.sequence;
        const render::Model& m = *request.skeleton;
        r.constraints.clear();
        r.maxEffectorError = r.maxKeyPoseError = r.maxRootError = 0;
        render::packClip(r.clip);
        render::Pose pose;
        std::vector<render::mat4> world;
        std::vector<fledge::MotionMiss> room;
        for (size_t f = 0; f < plan.frames.size(); ++f) {
            pose = plan.bind;
            render::sampleClip(r.clip, s.frameTime(f), pose);
            render::worldMatrices(m, pose, world);
            measure(s, plan, world, pose, f, room, r);
        }
        return true;
    }

private:
    static bool makePlan(const MotionRequest& request, StubPlan& plan, MotionResult& r) {
        using namespace stub_detail;
        if (!request.sequence || !request.skeleton) { r.error = "request needs a sequence and a skeleton"; return false; }
        const MotionSequence& s = *request.sequence;
        const render::Model& m = *request.skeleton;
        if (m.nodes.empty() || m.order.size() != m.nodes.size()) { r.error = "skeleton has no nodes or no evaluation order"; return false; }
        const size_t frames = s.frameCount();
        if (frames < 2) { r.error = "sequence needs a positive duration and fps"; return false; }
        auto clipNamed = [&](const std::string& name) -> const render::AnimClip* {
            if (request.clip) return request.clip(name);
            for (const auto& c : m.clips) if (c.name == name) return &c;
            return nullptr;
        };
        BoneResolver bones(m, request.roles, request.suggestRoles);

        // Resolve everything up front; unresolved names are errors, never silent skips.
        auto fail = [&](std::string path, std::string message) {
            r.diagnostics.push_back({path, message});
            if (r.error.empty()) r.error = path + ": " + message;
        };
        std::vector<const render::AnimClip*> refClips;
        for (size_t i = 0; i < s.clips.size(); ++i) {
            refClips.push_back(clipNamed(s.clips[i].clip));
            if (!refClips.back()) fail("clips[" + std::to_string(i) + "].clip", "clip '" + s.clips[i].clip + "' not found");
        }
        plan = {};
        fledge::MotionAsked& asked = plan.asked;
        std::vector<const render::AnimClip*> poseClips(s.keyPoses.size());
        for (size_t k = 0; k < s.keyPoses.size(); ++k) {
            const KeyPose& kp = s.keyPoses[k];
            if (!kp.sourceClip.empty()) {
                poseClips[k] = clipNamed(kp.sourceClip);
                if (!poseClips[k]) fail("keyPoses[" + std::to_string(k) + "].sourceClip", "clip '" + kp.sourceClip + "' not found");
            }
            const auto first = int32_t(asked.turns.size());
            for (size_t b = 0; b < kp.bones.size(); ++b) {
                const int node = bones.find(kp.bones[b].bone);
                if (node < 0) fail("keyPoses[" + std::to_string(k) + "].bones[" + std::to_string(b) + "].bone",
                                   node == -2 ? "bone name is ambiguous, use the hierarchy path" : "bone '" + kp.bones[b].bone + "' not found");
                asked.turns.push_back({node, kp.bones[b].rotation});
            }
            asked.poses.push_back({first, int32_t(kp.bones.size()), kp.time});
        }
        int rootBone = -1;
        if (const std::string name = s.providerParams.getStr("rootBone"); !name.empty()) {
            rootBone = bones.find(name);
            if (rootBone < 0) fail("providerParams.rootBone", "bone '" + name + "' not found");
        } else {
            rootBone = bones.find({}, "Root");
            if (rootBone < 0) for (size_t i = 0; i < m.nodes.size(); ++i) if (m.nodes[i].parent < 0) { rootBone = int(i); break; }
        }
        struct Effector { const EffectorTrack* track; fledge::MotionGoalBone bone; };
        std::vector<Effector> effectors;
        for (size_t e = 0; e < s.effectors.size(); ++e) {
            const EffectorTrack& tr = s.effectors[e];
            fledge::MotionGoalBone b;
            b.bone = bones.find(tr.bone, tr.role);
            if (b.bone < 0) { fail("effectors[" + std::to_string(e) + "]", b.bone == -2 ? "bone name is ambiguous" : "bone or role not found"); continue; }
            const std::string role = tr.role.empty() ? bones.roleOf(b.bone) : tr.role;
            b.middle = m.nodes[size_t(b.bone)].parent;
            b.top = b.middle >= 0 ? m.nodes[size_t(b.middle)].parent : -1;
            const bool moves = b.bone == rootBone || role == "Hips" || role == "Root";
            b.how = int32_t(moves ? EffectorMode::Translate : b.top >= 0 ? EffectorMode::TwoBone : EffectorMode::RotateOnly);
            effectors.push_back({&tr, b});
        }
        if (!r.error.empty()) return false;
        // Pelvis first so limbs reach from where the pelvis ends up.
        std::stable_partition(effectors.begin(), effectors.end(), [](const Effector& e) { return e.bone.how == int32_t(EffectorMode::Translate); });

        plan.model = &m;
        for (const auto& n : m.nodes) plan.parents.push_back(n.parent);
        render::bindPose(m, plan.bind);
        plan.clips = refClips;
        for (const auto& e : effectors) {
            asked.bones.push_back(e.bone);
            asked.tracks.push_back(addKeys(*e.track, asked.keys));
            plan.trackIds.push_back(e.track->id);
        }
        plan.rootBone = rootBone;
        plan.rootEnabled = s.root.enabled;
        asked.root = rootBone;
        asked.rootFree = s.root.enabled && rootBone >= 0 && m.nodes[size_t(rootBone)].parent < 0;
        if (rootBone >= 0) asked.still = m.nodes[size_t(rootBone)].t;
        // Key poses as per-node overrides: the source clip sampled over the bind pose (its channels), then bone values.
        plan.keyPoses.resize(s.keyPoses.size());
        for (size_t k = 0; k < s.keyPoses.size(); ++k) {
            std::vector<uint8_t> mask(m.nodes.size(), 0);
            render::Pose p = plan.bind;
            if (poseClips[k]) {
                render::sampleClip(*poseClips[k], s.keyPoses[k].sourceTime, p, 1.f);
                for (const auto& c : poseClips[k]->channels) {
                    if (c.node < 0 || size_t(c.node) >= m.nodes.size() || c.times.empty()) continue;
                    if (c.path == render::AnimChannel::Translation) mask[size_t(c.node)] |= 1;
                    else if (c.path == render::AnimChannel::Rotation) mask[size_t(c.node)] |= 2;
                    else if (c.path == render::AnimChannel::Scale) mask[size_t(c.node)] |= 4;
                }
            }
            for (size_t b = 0; b < s.keyPoses[k].bones.size(); ++b) {
                const KeyPoseBone& kb = s.keyPoses[k].bones[b];
                const size_t node = size_t(asked.turns[size_t(asked.poses[k].first) + b].node);
                p[node].r = render::qnormalize(kb.rotation);
                mask[node] |= 2;
                if (kb.translation) { p[node].t = *kb.translation; mask[node] |= 1; }
            }
            for (size_t n = 0; n < m.nodes.size(); ++n)
                if (mask[n]) plan.keyPoses[k].push_back({int(n), mask[n], p[n]});
        }

        // Sequential control values per frame.
        std::vector<fledge::MotionUnderClip> clips;
        for (size_t c = 0; c < s.clips.size(); ++c) {
            const ClipReference& ref = s.clips[c];
            const render::AnimClip& clip = *refClips[c];
            const float known = clip.rootSpeed > 0 ? clip.rootSpeed : float(s.providerParams["referenceSpeed"][ref.clip].toDouble(0));
            clips.push_back({ref.start, ref.offset, ref.speed, ref.weight, clip.duration, known, ref.loop});
        }
        plan.frames.resize(frames);
        plan.plays.resize(frames * clips.size() * 2);
        plan.targets.resize(frames * effectors.size());
        fledge::motionPlan(rootOf(s.root, s.duration), s.fps, clips, keyPoseTimes(s), asked.tracks, asked.keys, fledge::motionRows(plan.frames), plan.plays,
                           fledge::motionRows(plan.targets));
        return true;
    }

    static void measure(const MotionSequence& s, const StubPlan& plan, const std::vector<render::mat4>& world, const render::Pose& pose, size_t frame,
                        std::vector<fledge::MotionMiss>& room, MotionResult& r) {
        for (const auto& miss : fledge::motionMisses(plan.asked, pose, world, &plan.frames[frame].root, int(frame), s.frameTime(frame), s.fps, room)) {
            float& most = miss.kind == 0 ? r.maxEffectorError : miss.kind == 1 ? r.maxKeyPoseError : r.maxRootError;
            most = std::max(most, miss.far);
            if (miss.kind == 2) continue;
            const size_t i = size_t(miss.which);
            r.constraints.push_back({miss.kind ? "keyPose" : "effector", miss.kind ? s.keyPoses[i].id : plan.trackIds[i], miss.time, miss.far, miss.met != 0});
        }
    }
};

inline void registerBuiltinMotionProviders(MotionProviderRegistry& registry = MotionProviderRegistry::global()) {
    registry.add(StubMotionProvider::info(), StubMotionProvider::generate);
}

} // namespace nemi::animation::director
