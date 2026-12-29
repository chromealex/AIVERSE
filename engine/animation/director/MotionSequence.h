#pragma once
// Motion Director sequence document (*.motion.json): the constraints a motion provider turns into a skeleton clip.
// Presentation/authoring only, float, usable by any project. Tracks:
//   root      — trajectory (MotionPath), timing keys (time -> distance along the path) and facing;
//   effectors — target points for hands, feet, head/look-at, pelvis or any bone: position, optional rotation, weight,
//               contact flag, in world or root space;
//   keyPoses  — full or partial bone poses at given times;
//   prompts   — text over time ranges (input for a learned provider; the stub ignores it);
//   clips     — reference clips layered under the result (stub provider uses them as the base motion);
//   notifies  — named events copied to the baked clip.
// Parsing never throws for content errors: validate() returns every problem with its JSON path.
#include "MotionPath.h"
#include "../../data/Json.h"
#include <cmath>
#include <optional>
#include <string>
#include <vector>

namespace nemi::animation::director {

using render::quat;

inline constexpr int kMotionSequenceVersion = 1;

struct TimingKey { float time = 0, distance = 0; };

enum class FacingMode : uint8_t { Path, Fixed, LookAt };
struct RootTrack {
    bool enabled = false;
    MotionPath path;
    std::vector<TimingKey> timing;   // empty: constant speed over the whole duration
    FacingMode facing = FacingMode::Path;
    float yawOffset = 0;             // radians, added to the facing yaw
    float3 lookAt{};                 // FacingMode::LookAt
    float fixedYaw = 0;              // FacingMode::Fixed
};

enum class EffectorSpace : uint8_t { World, Root };
struct EffectorKey {
    float time = 0;
    float3 position{};
    std::optional<quat> rotation;
    float weight = 1;
    bool contact = false;            // hold this position (foot plant, hand on a rail) until the next key
};
struct EffectorTrack {
    std::string id;
    std::string bone;                // hierarchy path in the target skeleton (GenericRetarget bonePath) or bone name
    std::string role;                // optional humanoid role (HumanoidProfile), resolved when the bone is empty
    EffectorSpace space = EffectorSpace::World;
    float fade = 0.2f;               // seconds the weight ramps in before the first key and out after the last
    std::vector<EffectorKey> keys;
};

struct KeyPoseBone { std::string bone; quat rotation{}; std::optional<float3> translation; };
struct KeyPose {
    std::string id;
    float time = 0;
    float hold = 0;                  // seconds the pose is held after `time`
    std::vector<KeyPoseBone> bones;  // empty bones + sourceClip: sample the clip at sourceTime
    std::string sourceClip;
    float sourceTime = 0;
};

struct PromptSegment { float start = 0, end = 0; std::string text; };
struct ClipReference { std::string clip; float start = 0, offset = 0, speed = 1, weight = 1; bool loop = true; };
struct SequenceNotify { float time = 0; std::string name; };

struct MotionSequence {
    int version = kMotionSequenceVersion;
    std::string name;
    float duration = 1;
    float fps = 30;
    std::string skeleton;            // project authoring model whose skeleton the result is baked to
    std::string profile;             // optional humanoid profile id for role-based effectors and retarget
    uint64_t seed = 0;
    std::string provider = "director.stub";
    Json providerParams = Json::object();
    RootTrack root;
    std::vector<EffectorTrack> effectors;
    std::vector<KeyPose> keyPoses;
    std::vector<PromptSegment> prompts;
    std::vector<ClipReference> clips;
    std::vector<SequenceNotify> notifies;

    size_t frameCount() const { return duration > 0 && fps > 0 ? size_t(std::lround(double(duration) * fps)) + 1 : 0; }
    float frameTime(size_t frame) const { return std::min(duration, float(double(frame) / fps)); }
};

struct SequenceDiagnostic { std::string path, message; };

// ---------------------------------------------------------------------------------------------------------------
// Evaluation

struct RootSample { float3 position{}; float yaw = 0; float distance = 0; float3 tangent{0, 0, 1}; };

inline fledge::MotionRoot rootOf(const RootTrack& root, float duration) {
    static_assert(sizeof(TimingKey) == 2 * sizeof(float) && int(FacingMode::Fixed) == 1 && int(FacingMode::LookAt) == 2);
    return {root.path.way(), {root.timing.empty() ? nullptr : &root.timing[0].time, root.timing.size() * 2},
            {duration, root.yawOffset, root.fixedYaw, root.lookAt, int32_t(root.facing), root.enabled}};
}

// Distance along the root path at time t. Timing keys are piecewise linear; outside them the distance holds.
inline float rootDistanceAt(const RootTrack& root, float duration, float t) { return fledge::motionFar(rootOf(root, duration), t); }

// Yaw convention: 0 faces +Z, positive turns toward +X (atan2(x, z)), matching the engine's character forward.
inline RootSample sampleRoot(const MotionSequence& s, float t) {
    static_assert(sizeof(RootSample) == 8 * sizeof(float));
    RootSample r;
    fledge::motionRoot(rootOf(s.root, s.duration), t, std::span<float, 8>(&r.position.x, 8));
    return r;
}

struct EffectorSample { bool active = false; float3 position{}; std::optional<quat> rotation; float weight = 0; bool contact = false; };

// Adds the keys of a track to a list.
inline fledge::MotionGoalTrack addKeys(const EffectorTrack& e, std::vector<fledge::MotionGoalKey>& to) {
    const auto first = int32_t(to.size());
    to.reserve(to.size() + e.keys.size());
    for (const auto& k : e.keys) to.push_back({k.time, k.weight, k.position, k.rotation.value_or(quat{}), k.rotation.has_value(), k.contact});
    return {first, int32_t(e.keys.size()), e.fade, e.space == EffectorSpace::Root};
}

inline EffectorSample sampleEffector(const EffectorTrack& e, float t) {
    thread_local std::vector<fledge::MotionGoalKey> keys; // keeps its memory
    keys.clear();
    const auto track = addKeys(e, keys);
    const fledge::MotionGoalKey g = fledge::motionGoal(track, keys, t);
    EffectorSample out{g.time > 0, g.place, {}, g.weight, g.planted != 0};
    if (g.turned) out.rotation = g.turn;
    return out;
}

// Neighbouring key poses at t and the eased blend between them. a == b when t is before the first, after the last
// key or inside a hold.
struct KeyPoseBlend { const KeyPose* a = nullptr; const KeyPose* b = nullptr; float alpha = 0; };

// Good until the next call of the thread.
inline const std::vector<float>& keyPoseTimes(const MotionSequence& s) {
    thread_local std::vector<float> out;
    out.clear();
    for (const auto& k : s.keyPoses) { out.push_back(k.time); out.push_back(k.hold); }
    return out;
}

inline KeyPoseBlend keyPoseBlendAt(const MotionSequence& s, float t) {
    const auto m = fledge::motionPoses(keyPoseTimes(s), t);
    if (m.a < 0) return {};
    return {&s.keyPoses[size_t(m.a)], &s.keyPoses[size_t(m.b)], m.part};
}

inline std::vector<const PromptSegment*> promptsAt(const MotionSequence& s, float t) {
    std::vector<const PromptSegment*> out;
    for (const auto& p : s.prompts) if (t >= p.start && t < p.end) out.push_back(&p);
    return out;
}

// ---------------------------------------------------------------------------------------------------------------
// Files (engine/animation/fledge/MotionFiles.cpp, rules in engine/fledge/motion_file.fdg)

std::vector<SequenceDiagnostic> validate(const MotionSequence& s);
// Structural errors (wrong JSON types) are reported in `errors`; value errors come from validate().
MotionSequence parseSequence(const Json& j, std::vector<SequenceDiagnostic>* errors = nullptr);
// Floats are written with 6 decimals, infinite ones as 0.
Json toJson(const MotionSequence& s);

} // namespace nemi::animation::director
