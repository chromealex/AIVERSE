#include "HumanWalkPreview.h"

#include "engine/render/PoseCalls.h"
#include <span>
#include <stdexcept>

namespace nemi::vivid {
using namespace fledge::detail;
namespace {
using render::AnimChannel;
using render::AnimClip;

// A model as the functions of engine/fledge/people_walk.fdg take it.
struct Joints {
    std::vector<fl_str> names;
    std::vector<int> parents;
    render::Pose bind;

    explicit Joints(const render::Model& model) {
        for (const auto& node : model.nodes) names.push_back(given(node.name)), parents.push_back(node.parent);
        render::bindPose(model, bind);
    }
    fl_arr_str called() const { return {const_cast<fl_str*>(names.data()), std::int64_t(names.size())}; }
    fl_arr_int up() const { return render::whole(parents); }
    std::vector<int> roots() const {
        const ThreadMemory memory;
        return copiedAs<int>(nemi_fdg_people_walk_roots(called()));
    }
};

// The channel with its places as far from `to` as they were from `from`.
AnimChannel moved(const AnimChannel& source, render::float3 from, render::float3 to, int node) {
    AnimChannel out = source;
    out.node = node;
    for (std::size_t k = 0; k + 2 < out.values.size(); k += 3) {
        out.values[k] += to.x - from.x, out.values[k + 1] += to.y - from.y, out.values[k + 2] += to.z - from.z;
    }
    return out;
}

// Arms of the generated walk at the frames of a captured one, whose own arms do not fit.
void addArms(AnimClip& part, const render::Model& model, const Joints& joints, const render::WalkRig& rig, const render::WalkCycleSettings& settings,
             const render::BvhMotion& motion) {
    AnimClip arms = render::generateWalkCycle(model, rig, settings);
    std::erase_if(arms.channels, [&](const AnimChannel& c) {
        return c.path != AnimChannel::Rotation ||
               (c.node != rig.leftShoulder && c.node != rig.rightShoulder && c.node != rig.leftElbow && c.node != rig.rightElbow);
    });
    const auto clip = render::packed(arms);
    const std::size_t frames = motion.frames.size();
    const ThreadMemory memory;
    const auto turns = nemi_fdg_people_walk_arms(render::rows(joints.bind), items(std::span(clip.tracks)), view(clip.numbers), render::threes(clip.numbers),
                                                 render::fours(clip.numbers), arms.duration, motion.frameTime, int(frames));
    for (std::size_t i = 0; i < arms.channels.size(); ++i) {
        AnimChannel channel;
        channel.node = arms.channels[i].node, channel.path = AnimChannel::Rotation, channel.comps = 4;
        for (std::size_t k = 0; k < frames; ++k) channel.times.push_back(float(k) * motion.frameTime);
        channel.values.assign(turns.ptr + i * frames * 4, turns.ptr + (i + 1) * frames * 4);
        part.channels.push_back(std::move(channel));
    }
}

void append(AnimClip& clip, std::vector<AnimChannel>&& channels) {
    clip.channels.insert(clip.channels.end(), std::make_move_iterator(channels.begin()), std::make_move_iterator(channels.end()));
}
} // namespace

AnimClip humanWalkPreviewClip(const render::Model& model, const render::WalkCycleSettings& settings, HumanWalkPreviewStats* report,
                              const render::BvhMotion* motion) {
    AnimClip combined, reference;
    combined.name = "vivid_generated_walk";
    combined.duration = motion ? motion->duration() : settings.duration;
    HumanWalkPreviewStats stats;
    const Joints joints(model);
    std::vector<int> partial;
    const auto countArm = [&](render::WalkArmRestPose pose) {
        switch (pose) {
            case render::WalkArmRestPose::Relaxed: ++stats.relaxedArms; break;
            case render::WalkArmRestPose::A: ++stats.aPoseArms; break;
            case render::WalkArmRestPose::T: ++stats.tPoseArms; break;
            case render::WalkArmRestPose::Unknown: ++stats.unknownArms; break;
        }
    };
    const ThreadMemory memory;
    for (const int root : joints.roots()) {
        std::array<int, 13> j;
        if (!nemi_fdg_people_walkers(joints.called(), joints.up(), root, render::whole(j))) {
            partial.push_back(root);
            continue;
        }
        const render::WalkRig rig{root, j[0], j[1], j[2], j[3], j[4], j[5], j[6], j[7], j[8], j[9], j[10], j[11], j[12]};
        countArm(render::classifyWalkArmRestPose(model, rig.leftShoulder, rig.leftElbow));
        countArm(render::classifyWalkArmRestPose(model, rig.rightShoulder, rig.rightElbow));
        stats.headChannels += int(rig.neck >= 0) + int(rig.head >= 0);
        AnimClip part;
        if (motion) {
            std::map<std::string, int> mapping;
            nemi_fdg_people_captured(joints.called(), joints.up(), root, {[](void* to, fl_str source, int32_t node) {
                static_cast<std::map<std::string, int>*>(to)->emplace(text(source), node);
            }, &mapping});
            part = render::retargetBvhMotion(*motion, model, root, mapping);
            addArms(part, model, joints, rig, settings, *motion);
        } else part = render::generateWalkCycle(model, rig, settings);
        if (reference.channels.empty()) reference = part;
        append(combined, std::move(part.channels));
        ++stats.completeRigs;
    }
    std::vector<int> nodes, paths;
    for (const AnimChannel& c : reference.channels) nodes.push_back(c.node), paths.push_back(int(c.path));
    for (const int root : partial) {
        const auto loans = nemi_fdg_people_walk_partial(joints.called(), joints.up(), root, render::whole(nodes), render::whole(paths));
        if (loans.len == 0) throw std::invalid_argument("walk preview: complete rig has no root motion");
        for (std::int64_t i = 0; i < loans.len; ++i) {
            const AnimChannel& source = reference.channels[std::size_t(loans.ptr[i].channel)];
            const int node = loans.ptr[i].node;
            if (i == 0) {
                combined.channels.push_back(moved(source, model.nodes[std::size_t(source.node)].t, model.nodes[std::size_t(root)].t, root));
                continue;
            }
            combined.channels.push_back(source);
            combined.channels.back().node = node;
            stats.headChannels += int(nemi_fdg_people_holds_head(joints.names[std::size_t(node)]));
        }
    }
    if (stats.completeRigs == 0) throw std::invalid_argument("walk preview: no complete rig");
    if (report) *report = stats;
    return combined;
}

HumanMocapWalk humanMocapWalk(const render::Model& model, const render::BvhMotion& motion, const render::BvhWalkCycleOptions& options) {
    enum { Pelvis, Left, Right = 5, TrunkBase = 9, TrunkTop, NeckBase, Head, LeftClavicle, RightClavicle, Spots };
    HumanMocapWalk out;
    out.clip.name = options.name;
    const Joints joints(model);
    const std::vector<int> roots = joints.roots();
    int reference = -1;
    render::BvhWalkCycle cycle;
    for (const int root : roots) {
        std::array<int, Spots> spots;
        std::vector<render::BvhRetargetBone> bones;
        {
            const ThreadMemory memory;
            const auto add = [](void* to, fl_str source, int32_t target, fl_str aim, int32_t targetAim, fl_str left, int32_t targetLeft, fl_str right,
                                int32_t targetRight) {
                static_cast<std::vector<render::BvhRetargetBone>*>(to)->push_back(
                    {text(source), target, text(aim), targetAim, text(left), text(right), targetLeft, targetRight});
            };
            if (!nemi_fdg_people_walk_parts(joints.called(), joints.up(), root, render::whole(spots), {add, &bones})) continue;
        }
        render::BvhWalkCycleOptions levelled = options;
        // Keep the trunk near upright and the gaze level (CMU rest frames tilt both).
        if (levelled.trunkBase < 0) levelled.trunkBase = spots[TrunkBase];
        if (levelled.trunkTop < 0) levelled.trunkTop = spots[TrunkTop];
        if (levelled.neckBase < 0) levelled.neckBase = spots[NeckBase];
        if (levelled.head < 0) levelled.head = spots[Head];
        if (levelled.meanRelative.empty()) {
            for (const int spot : {LeftClavicle, RightClavicle}) if (spots[std::size_t(spot)] >= 0) levelled.meanRelative.push_back(spots[std::size_t(spot)]);
        }
        out.legs = {{{spots[Left], spots[Left + 1], spots[Left + 2], spots[Left + 3], "LeftFoot", "LeftToeBase"},
                     {spots[Right], spots[Right + 1], spots[Right + 2], spots[Right + 3], "RightFoot", "RightToeBase"}}};
        const auto walk = [&] { cycle = render::retargetBvhWalkCycle(motion, model, root, spots[Pelvis], bones, out.legs, levelled); };
        if (options.cycles == 1) {
            levelled.cycles = 2;
            try { walk(); }
            catch (const std::invalid_argument&) { levelled.cycles = 1, walk(); }
        } else walk();
        reference = root;
        break;
    }
    if (reference < 0) throw std::invalid_argument("mocap walk: no complete rig");
    out.strideLength = cycle.strideLength, out.speed = cycle.speed;
    out.firstFrame = cycle.firstFrame, out.lastFrame = cycle.lastFrame;
    out.maxStanceSlide = cycle.maxStanceSlide, out.loopMismatch = cycle.loopMismatch;
    out.trunkLeanCorrection = cycle.trunkLeanCorrection, out.gazeCorrection = cycle.gazeCorrection;
    out.gazePitchMin = cycle.gazePitchMin, out.gazePitchMax = cycle.gazePitchMax;
    out.mappedBones = cycle.mappedBones;
    out.cycles = cycle.cycles, out.keyTime = cycle.keyTime, out.stance = cycle.stance;
    out.toeStance = cycle.toeStance, out.toeNode = cycle.toeNode, out.toeLocal = cycle.toeLocal;
    out.clip.duration = cycle.clip.duration;
    out.clip.channels = cycle.clip.channels;
    out.completeRigs = 1;

    const auto clip = render::packed(cycle.clip);
    std::vector<int> nodes, twins(cycle.clip.channels.size()), members(model.nodes.size());
    for (const AnimChannel& c : cycle.clip.channels) nodes.push_back(c.node);
    for (const int root : roots) {
        if (root == reference) continue;
        const ThreadMemory memory;
        const auto bind = render::rows(joints.bind);
        if (nemi_fdg_people_walk_twins(joints.called(), joints.up(), bind, root, reference, render::whole(nodes), render::whole(twins))) {
            // The same skeleton (clothes): the same keys.
            for (std::size_t i = 0; i < nodes.size(); ++i) {
                const AnimChannel& source = cycle.clip.channels[i];
                if (nodes[i] == reference) {
                    out.clip.channels.push_back(moved(source, model.nodes[std::size_t(reference)].t, model.nodes[std::size_t(root)].t, root));
                    continue;
                }
                out.clip.channels.push_back(source);
                out.clip.channels.back().node = twins[i];
            }
            ++out.copiedRigs;
            continue;
        }
        const auto& keys = cycle.clip.channels.front().times;
        const auto made = nemi_fdg_people_walk_beside(joints.called(), bind, joints.up(), render::whole(model.order), items(std::span(model.bindWorld)), root,
                                                      reference, items(std::span(clip.tracks)), view(clip.numbers), render::threes(clip.numbers),
                                                      render::fours(clip.numbers), cycle.clip.duration, view(keys), render::whole(members));
        if (made.len == 0) continue;
        const std::size_t many = std::size_t(made.len) / 7 / keys.size();
        for (std::size_t i = 0; i < many; ++i) {
            AnimChannel turn, place;
            turn.node = place.node = members[i];
            turn.path = AnimChannel::Rotation, turn.comps = 4;
            place.path = AnimChannel::Translation, place.comps = 3;
            turn.times = place.times = keys;
            for (std::size_t k = 0; k < keys.size(); ++k) {
                const float* at = made.ptr + (i * keys.size() + k) * 7;
                turn.values.insert(turn.values.end(), at, at + 4);
                place.values.insert(place.values.end(), at + 4, at + 7);
            }
            out.clip.channels.push_back(std::move(turn));
            out.clip.channels.push_back(std::move(place));
        }
        ++out.partialRigs;
    }
    return out;
}

} // namespace nemi::vivid
