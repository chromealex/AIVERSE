#include "BvhWalkCycle.h"
#include "PoseCalls.h"
#include "WalkCycleGenerator.h"
#include "WalkLoopQuality.h"

#include <stdexcept>

// Walks are made in Fledge: engine/fledge/motion_capture.fdg, walk_loop.fdg, walk_maker.fdg and walk_measure.fdg.
namespace nemi::render {
namespace {
static_assert(int(WalkArmRestPose::Unknown) == ArmRest_Unknown && int(WalkArmRestPose::Relaxed) == ArmRest_Relaxed &&
              int(WalkArmRestPose::A) == ArmRest_Half && int(WalkArmRestPose::T) == ArmRest_Level);

void check(int32_t state) {
    if (state) throw std::invalid_argument(nemi_fdg_error());
}

// The model of a call, at rest.
struct Rest {
    Pose bind;
    std::vector<int> parents;
    Rest(const Model& m) {
        bindPose(m, bind);
        parents.reserve(m.nodes.size());
        for (const auto& n : m.nodes) parents.push_back(n.parent);
    }
};

// A capture as Fledge takes it.
struct Given {
    std::vector<int> up, first, count;
    std::vector<vec3> places;
    std::vector<CaptureChannel> channels;
    std::vector<float> numbers;
    int width = 0;
    Given(const BvhMotion& motion) {
        for (const auto& j : motion.joints) {
            up.push_back(j.parent);
            places.push_back(given(j.offset));
            first.push_back(int(j.firstChannel));
            count.push_back(int(j.channels.size()));
            const size_t end = j.firstChannel + j.channels.size();
            if (channels.size() < end) channels.resize(end, CaptureChannel_Other);
            for (size_t c = 0; c < j.channels.size(); ++c) channels[j.firstChannel + c] = nemi_fdg_capture_kind(given(j.channels[c]));
        }
        width = int(channels.size());
        numbers.reserve(motion.frames.size() * channels.size());
        for (const auto& f : motion.frames) {
            if (f.size() < channels.size()) throw std::invalid_argument("BVH: truncated frame");
            numbers.insert(numbers.end(), f.begin(), f.begin() + width);
        }
    }
};

template <class T> Items list(const std::vector<T>& from) { return items(std::span(from)); }

StrideLeg leg(const BvhWalkLeg& l) { return {l.hip, l.knee, l.ankle, l.ball, -1, -1}; }

AnimChannel channel(int node, AnimChannel::Path path, size_t keys) {
    AnimChannel c;
    c.node = node;
    c.path = path;
    c.comps = path == AnimChannel::Rotation ? 4 : 3;
    c.times.reserve(keys);
    c.values.reserve(keys * c.comps);
    return c;
}

// The numbers of one channel out of those of all, which are `width` for each key.
void fill(AnimChannel& c, const float* from, size_t width, size_t keys) {
    for (size_t k = 0; k < keys; ++k) c.values.insert(c.values.end(), from + k * width, from + k * width + c.comps);
}
} // namespace

BvhMotion parseBvhMotion(const std::string& file) {
    const ThreadMemory memory;
    BvhMotion motion;
    std::vector<std::string> channels;
    CaptureHead head{};
    check(nemi_fdg_capture_read(
        given(file),
        {[](void* to, fl_str name, int32_t parent, vec3 place, int32_t first, int32_t count) {
             static_cast<BvhMotion*>(to)->joints.push_back(
                 {text(name), parent, {place.x, place.y, place.z}, std::vector<std::string>(size_t(count)), size_t(first)});
         },
         &motion},
        {[](void* to, fl_str name) { static_cast<std::vector<std::string>*>(to)->push_back(text(name)); }, &channels}, &head));
    for (auto& j : motion.joints)
        for (size_t c = 0; c < j.channels.size(); ++c) j.channels[c] = channels[j.firstChannel + c];
    motion.frameTime = head.step;
    const size_t width = size_t(head.channels);
    std::vector<float> numbers(size_t(head.frames) * width);
    if (!nemi_fdg_capture_frames(given(file), head.at, view(numbers))) throw std::invalid_argument("BVH: truncated frame");
    for (int f = 0; f < head.frames; ++f) motion.frames.emplace_back(numbers.data() + size_t(f) * width, numbers.data() + size_t(f + 1) * width);
    return motion;
}

AnimClip retargetBvhMotion(const BvhMotion& motion, const Model& model, int targetRoot, const std::map<std::string, int>& boneMap) {
    const ThreadMemory memory;
    const Rest rest(model);
    const Given from(motion);
    const auto node = [&](const char* name) {
        const auto found = boneMap.find(name);
        return found == boneMap.end() ? -1 : found->second;
    };
    std::vector<int> ends;
    for (const char* name : {"Hips", "LeftUpLeg", "LeftLeg", "LeftFoot"}) ends.push_back(motion.find(name));
    ends.push_back(targetRoot);
    for (const char* name : {"Hips", "LeftUpLeg", "LeftLeg", "LeftFoot", "RightFoot"}) ends.push_back(node(name));
    std::map<int, int> joints; // by node
    for (const auto& [name, target] : boneMap) {
        const int source = motion.find(name);
        if (source >= 0 && target >= 0 && size_t(target) < model.nodes.size()) joints.emplace(target, source);
    }
    std::vector<int> sources, targets;
    for (const auto& [target, source] : joints) {
        targets.push_back(target);
        sources.push_back(source);
    }
    fl_arr_f32 numbers{};
    check(nemi_fdg_walk_borrow(rows(rest.bind), whole(rest.parents), whole(model.order), whole(ends), whole(sources), whole(targets), whole(from.up),
                               list(from.places), list(from.channels), whole(from.first), whole(from.count), view(from.numbers), from.width,
                               motion.frameTime, &numbers));
    AnimClip clip;
    clip.name = "CMU_02_01_RetargetedWalk";
    clip.duration = motion.duration();
    const size_t keys = motion.frames.size(), width = targets.size() * 4 + 6;
    for (size_t i = 0; i < targets.size(); ++i) fill(clip.channels.emplace_back(channel(targets[i], AnimChannel::Rotation, keys)), numbers.ptr + i * 4, width, keys);
    fill(clip.channels.emplace_back(channel(targetRoot, AnimChannel::Translation, keys)), numbers.ptr + width - 6, width, keys);
    fill(clip.channels.emplace_back(channel(ends[5], AnimChannel::Translation, keys)), numbers.ptr + width - 3, width, keys);
    for (AnimChannel& c : clip.channels)
        for (size_t k = 0; k < keys; ++k) c.times.push_back(float(k) * motion.frameTime);
    return clip;
}

BvhWalkCycle retargetBvhWalkCycle(const BvhMotion& motion, const Model& model, int root, int pelvis, const std::vector<BvhRetargetBone>& bones,
                                  const std::array<BvhWalkLeg, 2>& legs, const BvhWalkCycleOptions& o) {
    const ThreadMemory memory;
    const Rest rest(model);
    const Given from(motion);
    const auto named = [&](const std::string& name) { return name.empty() ? -1 : motion.find(name); };
    std::vector<StrideBone> mapped;
    for (const BvhRetargetBone& b : bones)
        mapped.push_back({motion.find(b.source), b.target, named(b.sourceAim), b.targetAim, named(b.sourceSideL), named(b.sourceSideR), b.targetSideL,
                          b.targetSideR});
    std::vector<StrideLeg> two;
    for (const BvhWalkLeg& l : legs) {
        two.push_back(leg(l));
        two.back().source_ankle = motion.find(l.sourceAnkle);
        two.back().source_ball = named(l.sourceBall);
    }
    StrideWish wish{};
    wish.shortest = o.minCycleSeconds;
    wish.longest = o.maxCycleSeconds;
    wish.cycles = o.cycles;
    wish.holds = o.lockStanceFeet;
    wish.toes = o.lockToes;
    wish.heels = o.groundHeels;
    wish.blend = o.loopBlendSeconds;
    wish.trunk_base = o.trunkBase;
    wish.trunk_top = o.trunkTop;
    wish.neck_base = o.neckBase;
    wish.head = o.head;
    wish.lean = o.trunkLeanDegrees;
    wish.gaze = o.gazePitchDegrees;
    wish.still_speed = o.stanceSpeed;
    wish.window = o.stanceWindowSeconds;
    wish.full_at = o.lockFullAt;
    StrideFound found{};
    std::vector<int> nodes(model.nodes.size());
    fl_arr_f32 numbers{};
    check(nemi_fdg_walk_loop(rows(rest.bind), whole(rest.parents), whole(model.order), given(model.boundsMin), given(model.boundsMax), root, pelvis,
                             list(mapped), list(two), whole(o.meanRelative), wish, whole(from.up), list(from.places), list(from.channels),
                             whole(from.first), whole(from.count), view(from.numbers), from.width, motion.frameTime, items(std::span(&found, 1)),
                             whole(nodes), &numbers));

    BvhWalkCycle out;
    out.clip.name = o.name;
    out.clip.duration = found.length;
    out.strideLength = found.stride;
    out.speed = found.speed;
    out.firstFrame = found.first;
    out.lastFrame = found.last;
    out.loopMismatch = found.mismatch;
    out.maxStanceSlide = found.slide;
    out.trunkLeanCorrection = found.lean;
    out.gazeCorrection = found.gaze;
    out.gazePitchMin = found.gaze_low;
    out.gazePitchMax = found.gaze_high;
    out.mappedBones = found.bones;
    out.cycles = o.cycles;
    out.seamBlendKeys = found.blended;
    out.keyTime = motion.frameTime;
    out.toeNode = {found.left_toe, found.right_toe};
    out.toeLocal = {float3{found.left_toe_at.x, found.left_toe_at.y, found.left_toe_at.z}, float3{found.right_toe_at.x, found.right_toe_at.y, found.right_toe_at.z}};
    const size_t keys = size_t(found.last - found.first) + 1, width = size_t(found.channels) * 4 + 6;
    auto& channels = out.clip.channels;
    for (size_t i = 0; i < size_t(found.channels); ++i) fill(channels.emplace_back(channel(nodes[i], AnimChannel::Rotation, keys)), numbers.ptr + i * 4, width, keys);
    fill(channels.emplace_back(channel(root, AnimChannel::Translation, keys)), numbers.ptr + width - 6, width, keys);
    fill(channels.emplace_back(channel(pelvis, AnimChannel::Translation, keys)), numbers.ptr + width - 3, width, keys);
    for (AnimChannel& c : channels)
        for (size_t k = 0; k < keys; ++k) c.times.push_back(float(k) * motion.frameTime);
    const float* more = numbers.ptr + keys * width;
    for (size_t side = 0; side < 2; ++side) {
        out.stance[side].assign(more + side * keys, more + (side + 1) * keys);
        if (side ? found.right_toe_known : found.left_toe_known) out.toeStance[side].assign(more + (side + 2) * keys, more + (side + 3) * keys);
    }
    return out;
}

float bvhWalkStanceAt(const std::array<std::vector<float>, 2>& stance, float keyTime, float duration, int leg, float t) {
    return nemi_fdg_walk_sure_at(view(stance[size_t(leg & 1)]), keyTime, duration, t);
}

float BvhWalkStanceLock::apply(const Model& model, Pose& pose, const mat4& modelToWorld, const std::array<BvhWalkLeg, 2>& legs,
                               const std::array<float, 2>& weight) {
    if (pose.size() != model.nodes.size()) return 0;
    const SmallMemory memory;
    thread_local std::vector<int> parents;
    thread_local std::vector<mat4> world;
    parents.resize(model.nodes.size());
    for (size_t i = 0; i < parents.size(); ++i) parents[i] = model.nodes[i].parent;
    world.resize(model.nodes.size());
    std::array<StrideLeg, 2> two{leg(legs[0]), leg(legs[1])};
    std::array<FootHold, 2> holds{};
    for (size_t i = 0; i < 2; ++i) holds[i] = {given(anchor[i]), planted[i]};
    const float most = nemi_fdg_walk_keep_feet(rows(pose), items(std::span(world)), whole(parents), whole(model.order), items(std::span(two)),
                                               items(std::span(&modelToWorld, 1)), view(weight), {maxOffset, plantAt, releaseAt}, items(std::span(holds)));
    for (size_t i = 0; i < 2; ++i) {
        anchor[i] = {holds[i].at.x, holds[i].at.y, holds[i].at.z};
        planted[i] = holds[i].on;
    }
    return most;
}

WalkArmRestPose classifyWalkArmRestPose(const Model& model, int shoulder, int elbow) {
    const ThreadMemory memory;
    const Rest rest(model);
    return WalkArmRestPose(nemi_fdg_walk_arm_rest(rows(rest.bind), whole(rest.parents), whole(model.order), shoulder, elbow));
}

AnimClip generateWalkCycle(const Model& model, const WalkRig& r, const WalkCycleSettings& s) {
    const ThreadMemory memory;
    const Rest rest(model);
    std::array<int, 14> nodes{};
    nodes.fill(-1);
    fl_arr_f32 numbers{};
    check(nemi_fdg_walk_make(rows(rest.bind), whole(rest.parents), whole(model.order),
                             {r.root, r.leftHip, r.leftKnee, r.leftAnkle, r.rightHip, r.rightKnee, r.rightAnkle, r.leftShoulder, r.rightShoulder, r.leftElbow,
                              r.rightElbow, r.neck, r.head, r.torso},
                             {s.duration, s.hipSwing, s.kneeLift, s.armSwing, s.rootBob, s.rootSpeed, s.samples}, whole(nodes), &numbers));
    AnimClip clip;
    clip.name = "GeneratedWalk";
    clip.duration = s.duration;
    const size_t keys = size_t(s.samples), width = size_t(numbers.len) / keys, turns = (width - 6) / 4;
    const auto turn = [&](size_t i) { fill(clip.channels.emplace_back(channel(nodes[i], AnimChannel::Rotation, keys)), numbers.ptr + i * 4, width, keys); };
    for (size_t i = 0; i < 8; ++i) turn(i);
    fill(clip.channels.emplace_back(channel(r.root, AnimChannel::Translation, keys)), numbers.ptr + width - 6, width, keys);
    fill(clip.channels.emplace_back(channel(nodes[8], AnimChannel::Translation, keys)), numbers.ptr + width - 3, width, keys);
    for (size_t i = 8; i < turns; ++i) turn(i);
    for (AnimChannel& c : clip.channels)
        for (int k = 0; k < s.samples; ++k) c.times.push_back(s.duration * float(k) / float(s.samples - 1));
    return clip;
}

WalkLoopQuality measureWalkLoop(const Model& model, const AnimClip& clip, const std::array<BvhWalkLeg, 2>& legs,
                                const std::array<std::vector<float>, 2>& stance, float keyTime, const WalkLoopQualityOptions& o) {
    const ThreadMemory memory;
    const Rest rest(model);
    PackedChannels made;
    const PackedChannels& all = channelsOf(clip, made);
    std::array<StrideLeg, 2> two{leg(legs[0]), leg(legs[1])};
    std::array<StrideFoot, 2> feet{};
    const StrideQuality q = nemi_fdg_walk_measure(
        rows(rest.bind), whole(rest.parents), whole(model.order), given(model.boundsMin), given(model.boundsMax), items(std::span(all.tracks)),
        view(all.numbers), threes(all.numbers), fours(all.numbers), clip.duration, items(std::span(two)), view(stance[0]), view(stance[1]), keyTime,
        {o.contactHeight, o.floorY, o.plantedWeight, o.toeNode[0], o.toeNode[1], given(o.toeLocal[0]), given(o.toeLocal[1])}, items(std::span(feet)));
    WalkLoopQuality out;
    out.keys = q.keys;
    out.keyTime = q.step;
    out.stride = {q.stride.x, q.stride.y, q.stride.z};
    out.seamGap = q.gap;
    out.seamJump = q.jump;
    out.seamJumpNode = q.jump_node;
    out.seamRatio = q.ratio;
    out.seamRatioNode = q.ratio_node;
    out.seamAngularJump = q.turn_jump;
    out.seamAngularRatio = q.turn_ratio;
    out.seamAngularNode = q.turn_node;
    for (size_t i = 0; i < 2; ++i) {
        const StrideFoot& f = feet[i];
        out.legs[i] = {f.plants, f.part, f.mean_speed, f.top_speed, f.drift, f.slides, f.heel_slides, f.toe_slides, f.sinks, f.heel_sinks, f.toe_sinks, f.clear, f.slide_speed};
    }
    return out;
}
} // namespace nemi::render
