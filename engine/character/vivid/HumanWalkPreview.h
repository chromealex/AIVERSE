#pragma once

// Presentation adapter for modular human packages with duplicated skin rigs.
// Each complete rig receives the shared MotionWeave walk generator output;
// partial head/groom roots receive matching pose tracks and root travel.
#include "HumanPreviewAnimation.h"
#include "engine/render/BvhWalkCycle.h"
#include "engine/render/BvhWalkRetarget.h"
#include "engine/render/WalkCycleGenerator.h"
#include <array>
#include <iterator>
#include <map>
#include <algorithm>

namespace aiverse::vivid {

struct HumanWalkPreviewStats {
    int completeRigs=0;
    int relaxedArms=0, aPoseArms=0, tPoseArms=0, unknownArms=0;
    int headChannels=0;
};

inline render::AnimClip humanWalkPreviewClip(const render::Model& model,
                                             const render::WalkCycleSettings& settings,
                                             HumanWalkPreviewStats* report=nullptr,
                                             const render::BvhMotion* motion=nullptr) {
    using namespace render;
    AnimClip combined;
    combined.name = "vivid_generated_walk";
    combined.duration = motion ? motion->duration() : settings.duration;
    HumanWalkPreviewStats stats;
    AnimClip referenceRig;
    std::vector<int> partialRoots;
    const auto countArm = [&](WalkArmRestPose pose) {
        switch(pose){
            case WalkArmRestPose::Relaxed: ++stats.relaxedArms; break;
            case WalkArmRestPose::A: ++stats.aPoseArms; break;
            case WalkArmRestPose::T: ++stats.tPoseArms; break;
            case WalkArmRestPose::Unknown: ++stats.unknownArms; break;
        }
    };
    const auto belongs = [&](int node, int root) {
        for (int cursor = node; cursor >= 0; cursor = model.nodes[size_t(cursor)].parent)
            if (cursor == root) return true;
        return false;
    };
    for (size_t r = 0; r < model.nodes.size(); ++r) {
        const auto rootName = humanBoneSemantic(model.nodes[r].name);
        if (rootName != "root" && rootName.rfind("root.", 0) != 0) continue;
        const std::array<const char*, 13> semantic = {
            "thigh_l", "calf_l", "foot_l", "thigh_r", "calf_r", "foot_r",
            "upperarm_l", "upperarm_r", "lowerarm_l", "lowerarm_r",
            "neck_01", "head", "spine_03"
        };
        std::array<int, 13> joints;
        joints.fill(-1);
        for (size_t n = 0; n < model.nodes.size(); ++n) {
            if (!belongs(int(n), int(r))) continue;
            const auto name = humanBoneSemantic(model.nodes[n].name);
            for (size_t k = 0; k < semantic.size(); ++k)
                if (name == semantic[k]) joints[k] = int(n);
        }
        const bool ready = std::all_of(joints.begin(), joints.begin() + 10,
                                       [](int id) { return id >= 0; });
        if (ready) {
            const WalkRig rig{int(r), joints[0], joints[1], joints[2],
                              joints[3], joints[4], joints[5], joints[6], joints[7],
                              joints[8], joints[9], joints[10], joints[11], joints[12]};
            countArm(classifyWalkArmRestPose(model, rig.leftShoulder, rig.leftElbow));
            countArm(classifyWalkArmRestPose(model, rig.rightShoulder, rig.rightElbow));
            stats.headChannels += int(rig.neck >= 0) + int(rig.head >= 0);
            AnimClip part;
            if (motion) {
                const auto findSemantic = [&](const char* semanticName) {
                    for (size_t n = 0; n < model.nodes.size(); ++n)
                        if (belongs(int(n), int(r)) && humanBoneSemantic(model.nodes[n].name) == semanticName)
                            return int(n);
                    return -1;
                };
                std::map<std::string, int> mapping;
                for (const auto& [source, target] : {
                         std::pair{"Hips", "pelvis"}, {"LeftUpLeg", "thigh_l"},
                         {"LeftLeg", "calf_l"}, {"LeftFoot", "foot_l"},
                         {"RightUpLeg", "thigh_r"}, {"RightLeg", "calf_r"},
                         {"RightFoot", "foot_r"}, {"LowerBack", "spine_01"},
                         {"Spine", "spine_02"}, {"Spine1", "spine_03"},
                         {"Neck", "neck_01"}, {"Head", "head"}}) {
                    const int targetNode = findSemantic(target);
                    if (targetNode >= 0) mapping.emplace(source, targetNode);
                }
                part = retargetBvhMotion(*motion, model, int(r), mapping);
                const AnimClip arms = generateWalkCycle(model, rig, settings);
                for (const AnimChannel& source : arms.channels) {
                    if (source.path != AnimChannel::Rotation ||
                        (source.node != rig.leftShoulder && source.node != rig.rightShoulder &&
                         source.node != rig.leftElbow && source.node != rig.rightElbow)) continue;
                    AnimChannel channel;
                    channel.node = source.node;
                    channel.path = AnimChannel::Rotation;
                    channel.comps = 4;
                    AnimClip one;
                    one.duration = arms.duration;
                    one.channels.push_back(source);
                    for (size_t i = 0; i < motion->frames.size(); ++i) {
                        Pose pose;
                        bindPose(model, pose);
                        const float time = float(i) * motion->frameTime;
                        sampleClip(one, std::fmod(time + 0.25f, arms.duration), pose);
                        const quat q = pose[size_t(source.node)].r;
                        channel.times.push_back(time);
                        channel.values.insert(channel.values.end(), {q.x, q.y, q.z, q.w});
                    }
                    part.channels.push_back(std::move(channel));
                }
            } else part = generateWalkCycle(model, rig, settings);
            if (referenceRig.channels.empty()) referenceRig = part;
            combined.channels.insert(combined.channels.end(),
                                     std::make_move_iterator(part.channels.begin()),
                                     std::make_move_iterator(part.channels.end()));
            ++stats.completeRigs;
        } else {
            partialRoots.push_back(int(r));
        }
    }
    for (int partialRoot : partialRoots) {
            AnimChannel root;
            for (const auto& source : referenceRig.channels)
                if (source.path == AnimChannel::Translation &&
                    humanBoneSemantic(model.nodes[size_t(source.node)].name) == "root") {
                    root = source;
                    const float3 sourceBase = model.nodes[size_t(source.node)].t;
                    const float3 base = model.nodes[size_t(partialRoot)].t;
                    for (size_t k = 0; k < root.times.size(); ++k) {
                        root.values[k * 3] += base.x - sourceBase.x;
                        root.values[k * 3 + 1] += base.y - sourceBase.y;
                        root.values[k * 3 + 2] += base.z - sourceBase.z;
                    }
                    break;
                }
            if (root.times.empty()) throw std::invalid_argument("walk preview: complete rig has no root motion");
            root.node = partialRoot;
            combined.channels.push_back(std::move(root));
            for (const auto& source : referenceRig.channels) {
                const std::string semantic = humanBoneSemantic(model.nodes[size_t(source.node)].name);
                if (semantic == "root") continue;
                for (size_t n = 0; n < model.nodes.size(); ++n) {
                    if (!belongs(int(n), partialRoot) ||
                        humanBoneSemantic(model.nodes[n].name) != semantic) continue;
                    AnimChannel channel = source;
                    channel.node = int(n);
                    combined.channels.push_back(std::move(channel));
                    if (semantic == "neck_01" || semantic == "head") ++stats.headChannels;
                    break;
                }
            }
    }
    if (stats.completeRigs == 0) throw std::invalid_argument("walk preview: no complete rig");
    if(report)*report=stats;
    return combined;
}

// Runtime skeleton follow for packages with several skin rigs (MetaHuman body, outfit pieces, face).
// Clips that are authored per rig (the preview idle turns each rig's spine/arms by the same world
// delta about its *own* bind frames) leave rigs with different binds apart: garments skinned to an
// outfit rig then tear against the body (measured on Bruce's jacket: 768 triangles stretched > 1.8x
// by the idle alone). After all layers are sampled, every joint of a non-reference rig with a
// same-name joint in the reference rig (the first rig with two complete legs) is set to follow it in
// world space: world = referenceWorld * referenceBind^-1 * ownBind. Joints without a counterpart
// (facial, cloth helpers) keep their local pose under the followed parents.
struct HumanRigFollow {
    int reference = -1;
    std::vector<int> order;             // nodes of follower rigs, parents first
    std::vector<int> counterpart;       // per node: reference-rig joint, or -1
    std::vector<render::mat4> offset;   // per node: referenceBind^-1 * ownBind
    int followers = 0, joints = 0;
    bool empty() const { return order.empty(); }
    static HumanRigFollow build(const render::Model& model) {
        using namespace render;
        HumanRigFollow f;
        const size_t N = model.nodes.size();
        if (model.bindWorld.size() != N) return f;
        const auto baseName = [](std::string name) { const auto slash = name.rfind('/'); return slash == std::string::npos ? name : name.substr(slash + 1); };
        std::vector<int> rootOf(N, -1), roots;
        for (size_t r = 0; r < N; ++r) {
            const auto rootName = humanBoneSemantic(model.nodes[r].name);
            if (rootName == "root" || rootName.rfind("root.", 0) == 0) roots.push_back(int(r));
        }
        if (roots.size() < 2) return f;
        for (size_t n = 0; n < N; ++n)
            for (int c = int(n); c >= 0; c = model.nodes[size_t(c)].parent)
                if (std::find(roots.begin(), roots.end(), c) != roots.end()) { rootOf[n] = c; break; }
        for (int r : roots) {   // reference: first rig with thigh/calf/foot on both sides
            int legs = 0;
            for (const char* want : {"thigh_l", "calf_l", "foot_l", "thigh_r", "calf_r", "foot_r"})
                for (size_t n = 0; n < N; ++n) if (rootOf[n] == r && baseName(model.nodes[n].name) == want) { ++legs; break; }
            if (legs == 6) { f.reference = r; break; }
        }
        if (f.reference < 0) return f;
        std::map<std::string, int> byName;
        for (size_t n = 0; n < N; ++n) if (rootOf[n] == f.reference) byName.emplace(baseName(model.nodes[n].name), int(n));
        f.counterpart.assign(N, -1); f.offset.assign(N, mat4{});
        std::vector<int> depth(N, 0);
        for (size_t n = 0; n < N; ++n) {
            if (rootOf[n] < 0 || rootOf[n] == f.reference) continue;
            for (int q = model.nodes[n].parent; q >= 0; q = model.nodes[size_t(q)].parent) ++depth[n];
            f.order.push_back(int(n));
            int c = int(n) == rootOf[n] ? f.reference : -1;
            if (c < 0) if (const auto it = byName.find(baseName(model.nodes[n].name)); it != byName.end()) c = it->second;
            if (c >= 0) { f.counterpart[n] = c; f.offset[n] = model.bindWorld[size_t(c)].inverse() * model.bindWorld[n]; ++f.joints; }
        }
        std::stable_sort(f.order.begin(), f.order.end(), [&](int a, int b) { return depth[size_t(a)] < depth[size_t(b)]; });
        for (int r : roots) if (r != f.reference) ++f.followers;
        if (f.joints == 0) f.order.clear();
        return f;
    }
    // `world` receives the model-space matrices of the final pose (all rigs).
    void apply(const render::Model& model, render::Pose& pose, std::vector<render::mat4>& world) const {
        using namespace render;
        worldMatrices(model, pose, world);
        for (int n : order) {
            const auto& node = model.nodes[size_t(n)];
            const mat4 parent = node.parent < 0 ? mat4{} : world[size_t(node.parent)];
            const int c = counterpart[size_t(n)];
            if (c < 0) { auto& p = pose[size_t(n)]; world[size_t(n)] = parent * mat4::trs(p.t, p.r, p.s); continue; }
            const mat4 desired = world[size_t(c)] * offset[size_t(n)];
            const mat4 local = parent.inverse() * desired;
            auto& p = pose[size_t(n)];
            p.r = qnormalize(rotationOf(local)); p.t = {local.at(0, 3), local.at(1, 3), local.at(2, 3)};
            world[size_t(n)] = parent * mat4::trs(p.t, p.r, p.s);
        }
    }
};

// Captured walk (BVH, MotionBuilder joint names such as the CMU conversions) retargeted to every rig of a
// modular human package (UE / MetaHuman or semantic VIVID names): body, outfit and face skeletons.
// The first complete rig is retargeted with render::retargetBvhWalkCycle; every other rig whose joints
// share that rig's names and bind transforms receives the same keys (identical motion, no seams);
// other complete rigs are retargeted on their own; partial rigs (head-only) copy by exact name.
// Loops span two captured gait cycles when the capture is long enough (options.cycles == 1 asks for
// that default; another value is used as given), else one. `stance` / `legs` describe the planted feet
// of the reference rig so a host that turns the character can hold them in world space.
struct HumanMocapWalk {
    render::AnimClip clip;
    float strideLength = 0, speed = 0;     // model units per cycle / per second
    int completeRigs = 0, copiedRigs = 0, partialRigs = 0, mappedBones = 0;
    int firstFrame = 0, lastFrame = 0;
    float maxStanceSlide = 0, loopMismatch = 0;
    float trunkLeanCorrection = 0, gazeCorrection = 0, gazePitchMin = 0, gazePitchMax = 0;   // degrees
    int cycles = 1;                        // gait cycles per loop
    float keyTime = 0;                     // stance key spacing, seconds
    std::array<std::vector<float>, 2> stance;      // planted weight per key, legs[0] (left) / legs[1]
    std::array<render::BvhWalkLeg, 2> legs;        // reference rig: hip / knee / ankle / ball nodes
    std::array<std::vector<float>, 2> toeStance;   // toe-pivot weights per key (render::BvhWalkCycle::toeStance)
    std::array<int, 2> toeNode{-1, -1};            // reference rig toe contact: node and point in its space
    std::array<render::float3, 2> toeLocal{};
};

inline HumanMocapWalk humanMocapWalk(const render::Model& model, const render::BvhMotion& motion,
                                     const render::BvhWalkCycleOptions& options = {}) {
    using namespace render;
    const auto baseName = [](std::string name) { const auto slash = name.rfind('/'); return slash == std::string::npos ? name : name.substr(slash + 1); };
    const auto belongs = [&](int node, int root) {
        for (int cursor = node; cursor >= 0; cursor = model.nodes[size_t(cursor)].parent) if (cursor == root) return true;
        return false;
    };
    std::vector<int> roots;
    for (size_t r = 0; r < model.nodes.size(); ++r) {
        const auto rootName = humanBoneSemantic(model.nodes[r].name);
        if (rootName == "root" || rootName.rfind("root.", 0) == 0) roots.push_back(int(r));
    }
    const auto findIn = [&](int root, std::initializer_list<const char*> names) {
        for (const char* want : names)
            for (size_t n = 0; n < model.nodes.size(); ++n)
                if (belongs(int(n), root) && (baseName(model.nodes[n].name) == want || humanBoneSemantic(model.nodes[n].name) == want)) return int(n);
        return -1;
    };
    struct RigBones { std::vector<BvhRetargetBone> bones; std::array<BvhWalkLeg, 2> legs; int pelvis = -1; bool complete = false; };
    const auto rigBones = [&](int root) {
        RigBones rig;
        const int pelvis = findIn(root, {"pelvis", "Hips"});
        const int chest = findIn(root, {"spine_05", "spine_03"});
        const bool five = chest >= 0 && baseName(model.nodes[size_t(chest)].name) == "spine_05";
        const int spineLow = findIn(root, {"spine_01"});
        const int spineMid = five ? findIn(root, {"spine_03"}) : findIn(root, {"spine_02"});
        const int neck = findIn(root, {"neck_01"}), neck2 = findIn(root, {"neck_02"}), head = findIn(root, {"head"});
        int side[2][8];
        const char* suffix[2] = {"_l", "_r"};
        for (int s = 0; s < 2; ++s) {
            const auto n = [&](const char* stem) { const std::string name = std::string(stem) + suffix[s]; return findIn(root, {name.c_str()}); };
            const int values[8] = {n("clavicle"), n("upperarm"), n("lowerarm"), n("hand"), n("middle_01") >= 0 ? n("middle_01") : n("middle_metacarpal"),
                                   n("thigh"), n("calf"), n("foot")};
            std::copy(values, values + 8, side[s]);
        }
        const int ball[2] = {findIn(root, {"ball_l"}), findIn(root, {"ball_r"})};
        rig.complete = pelvis >= 0 && side[0][5] >= 0 && side[0][6] >= 0 && side[0][7] >= 0 &&
                       side[1][5] >= 0 && side[1][6] >= 0 && side[1][7] >= 0;
        rig.pelvis = pelvis;
        auto add = [&](const char* source, int target, const char* sourceAim, int targetAim) {
            if (target < 0) return;
            BvhRetargetBone b; b.source = source; b.target = target;
            if (sourceAim && targetAim >= 0) { b.sourceAim = sourceAim; b.targetAim = targetAim; }
            rig.bones.push_back(std::move(b));
        };
        if (pelvis >= 0) {
            BvhRetargetBone b; b.source = "Hips"; b.target = pelvis;
            if (chest >= 0) { b.sourceAim = "Spine1"; b.targetAim = chest; }
            b.sourceSideL = "LeftUpLeg"; b.sourceSideR = "RightUpLeg"; b.targetSideL = side[0][5]; b.targetSideR = side[1][5];
            rig.bones.push_back(std::move(b));
        }
        add("LowerBack", spineLow, "Spine", spineMid);
        add("Spine", spineMid, "Spine1", chest);
        if (chest >= 0) {
            BvhRetargetBone b; b.source = "Spine1"; b.target = chest;
            if (neck >= 0) { b.sourceAim = "Neck"; b.targetAim = neck; }
            b.sourceSideL = "LeftArm"; b.sourceSideR = "RightArm"; b.targetSideL = side[0][1]; b.targetSideR = side[1][1];
            rig.bones.push_back(std::move(b));
        }
        add("Neck", neck, "Neck1", neck2 >= 0 ? neck2 : head);
        add("Neck1", neck2, "Head", head);
        add("Head", head, nullptr, -1);
        const char* names[2][8][2] = {
            {{"LeftShoulder", "LeftArm"}, {"LeftArm", "LeftForeArm"}, {"LeftForeArm", "LeftHand"}, {"LeftHand", "LeftFingerBase"},
             {nullptr, nullptr}, {"LeftUpLeg", "LeftLeg"}, {"LeftLeg", "LeftFoot"}, {"LeftFoot", "LeftToeBase"}},
            {{"RightShoulder", "RightArm"}, {"RightArm", "RightForeArm"}, {"RightForeArm", "RightHand"}, {"RightHand", "RightFingerBase"},
             {nullptr, nullptr}, {"RightUpLeg", "RightLeg"}, {"RightLeg", "RightFoot"}, {"RightFoot", "RightToeBase"}}};
        const int aimOf[8] = {1, 2, 3, 4, -1, 6, 7, -2};
        for (int s = 0; s < 2; ++s) {
            for (int k = 0; k < 8; ++k) {
                if (!names[s][k][0]) continue;
                const int aim = aimOf[k] >= 0 ? side[s][aimOf[k]] : aimOf[k] == -2 ? ball[s] : -1;
                add(names[s][k][0], side[s][k], names[s][k][1], aim);
            }
            add(s == 0 ? "LeftToeBase" : "RightToeBase", ball[s], nullptr, -1);
            rig.legs[size_t(s)] = {side[s][5], side[s][6], side[s][7], ball[s], s == 0 ? "LeftFoot" : "RightFoot",
                                   s == 0 ? "LeftToeBase" : "RightToeBase"};
        }
        return rig;
    };
    HumanMocapWalk out;
    out.clip.name = options.name;
    int reference = -1;
    BvhWalkCycle cycle;
    for (int r : roots) {
        const RigBones rig = rigBones(r);
        if (!rig.complete) continue;
        BvhWalkCycleOptions levelled = options;
        // Keep the trunk near upright and the gaze level (CMU rest frames tilt both).
        if (levelled.trunkBase < 0) levelled.trunkBase = findIn(r, {"spine_01"});
        if (levelled.trunkTop < 0) levelled.trunkTop = findIn(r, {"spine_05", "spine_03"});
        if (levelled.neckBase < 0) levelled.neckBase = findIn(r, {"neck_01"});
        if (levelled.head < 0) levelled.head = findIn(r, {"head"});
        if (levelled.meanRelative.empty())
            for (const char* c : {"clavicle_l", "clavicle_r"}) if (const int n = findIn(r, {c}); n >= 0) levelled.meanRelative.push_back(n);
        if (options.cycles == 1) {
            levelled.cycles = 2;
            try { cycle = retargetBvhWalkCycle(motion, model, r, rig.pelvis, rig.bones, rig.legs, levelled); }
            catch (const std::invalid_argument&) { levelled.cycles = 1; cycle = retargetBvhWalkCycle(motion, model, r, rig.pelvis, rig.bones, rig.legs, levelled); }
        } else cycle = retargetBvhWalkCycle(motion, model, r, rig.pelvis, rig.bones, rig.legs, levelled);
        out.legs = rig.legs;
        reference = r;
        break;
    }
    if (reference < 0) throw std::invalid_argument("mocap walk: no complete rig");
    out.strideLength = cycle.strideLength; out.speed = cycle.speed;
    out.firstFrame = cycle.firstFrame; out.lastFrame = cycle.lastFrame;
    out.maxStanceSlide = cycle.maxStanceSlide; out.loopMismatch = cycle.loopMismatch;
    out.trunkLeanCorrection = cycle.trunkLeanCorrection; out.gazeCorrection = cycle.gazeCorrection;
    out.gazePitchMin = cycle.gazePitchMin; out.gazePitchMax = cycle.gazePitchMax;
    out.mappedBones = cycle.mappedBones;
    out.cycles = cycle.cycles; out.keyTime = cycle.keyTime; out.stance = cycle.stance;
    out.toeStance = cycle.toeStance; out.toeNode = cycle.toeNode; out.toeLocal = cycle.toeLocal;
    out.clip.duration = cycle.clip.duration;
    out.clip.channels = cycle.clip.channels;
    out.completeRigs = 1;
    const float3 referenceBase = model.nodes[size_t(reference)].t;
    const auto sameBind = [&](int a, int b) {
        const auto& x = model.nodes[size_t(a)]; const auto& y = model.nodes[size_t(b)];
        return length(x.t - y.t) < 1e-4f * (1.f + length(x.t)) && std::fabs(std::fabs(dot(x.r, y.r)) - 1.f) < 1e-5f;
    };
    for (int r : roots) {
        if (r == reference) continue;
        // Exact-name copy when every channel's joint exists in this rig with the same bind transform.
        std::vector<AnimChannel> copied;
        bool all = true;
        for (const auto& source : cycle.clip.channels) {
            if (source.node == reference) {
                AnimChannel root = source; root.node = r;
                const float3 base = model.nodes[size_t(r)].t;
                for (size_t k = 0; k + 2 < root.values.size(); k += 3) {
                    root.values[k] += base.x - referenceBase.x; root.values[k + 1] += base.y - referenceBase.y; root.values[k + 2] += base.z - referenceBase.z;
                }
                copied.push_back(std::move(root));
                continue;
            }
            const std::string name = baseName(model.nodes[size_t(source.node)].name);
            int target = -1;
            for (size_t n = 0; n < model.nodes.size(); ++n)
                if (belongs(int(n), r) && baseName(model.nodes[n].name) == name) { target = int(n); break; }
            if (target < 0 || !sameBind(target, source.node)) { all = false; continue; }
            AnimChannel channel = source; channel.node = target;
            copied.push_back(std::move(channel));
        }
        if (all) {   // identical skeleton (outfit): the same keys
            out.clip.channels.insert(out.clip.channels.end(), std::make_move_iterator(copied.begin()), std::make_move_iterator(copied.end()));
            ++out.copiedRigs;
            continue;
        }
        // Different bind or partial rig (e.g. a face skeleton whose pelvis sits elsewhere): every joint
        // with a same-name joint in the reference rig follows that joint's world-space motion exactly
        // (world = referenceWorld * referenceBind^-1 * ownBind), so head and body never separate; joints
        // without a counterpart (facial) keep their bind locals.
        std::vector<int> counterpart(model.nodes.size(), -1), members;
        for (size_t n = 0; n < model.nodes.size(); ++n) {
            if (!belongs(int(n), r)) continue;
            const std::string name = baseName(model.nodes[n].name);
            for (size_t c = 0; c < model.nodes.size(); ++c)
                if (belongs(int(c), reference) && baseName(model.nodes[c].name) == name) { counterpart[n] = int(c); break; }
            if (int(n) == r) counterpart[n] = reference;
            if (counterpart[n] >= 0) members.push_back(int(n));
        }
        if (members.size() <= 1) continue;
        std::vector<int> depth(model.nodes.size(), 0);
        for (int n : members) for (int q = model.nodes[size_t(n)].parent; q >= 0; q = model.nodes[size_t(q)].parent) ++depth[size_t(n)];
        std::stable_sort(members.begin(), members.end(), [&](int a, int b) { return depth[size_t(a)] < depth[size_t(b)]; });
        const auto& keys = cycle.clip.channels.front().times;
        std::vector<AnimChannel> rot(members.size()), tra(members.size());
        for (size_t i = 0; i < members.size(); ++i) {
            rot[i].node = tra[i].node = members[i];
            rot[i].path = AnimChannel::Rotation; rot[i].comps = 4;
            tra[i].path = AnimChannel::Translation; tra[i].comps = 3;
        }
        Pose bindPoseAll; bindPose(model, bindPoseAll);
        for (float time : keys) {
            Pose pose = bindPoseAll;
            sampleClip(cycle.clip, std::min(time, cycle.clip.duration), pose);
            std::vector<mat4> refWorld; worldMatrices(model, pose, refWorld);
            std::vector<mat4> own(model.nodes.size());
            std::vector<bool> done(model.nodes.size(), false);
            const auto worldOf = [&](auto&& self, int n) -> mat4 {
                if (n < 0) return mat4{};
                if (done[size_t(n)]) return own[size_t(n)];
                const auto& node = model.nodes[size_t(n)];
                own[size_t(n)] = self(self, node.parent) * mat4::trs(node.t, node.r, node.s);   // no counterpart: bind local
                done[size_t(n)] = true;
                return own[size_t(n)];
            };
            for (size_t i = 0; i < members.size(); ++i) {
                const int n = members[i], c = counterpart[size_t(n)];
                const mat4 desired = refWorld[size_t(c)] * model.bindWorld[size_t(c)].inverse() * model.bindWorld[size_t(n)];
                const mat4 local = worldOf(worldOf, model.nodes[size_t(n)].parent).inverse() * desired;
                own[size_t(n)] = desired; done[size_t(n)] = true;
                const quat q = rotationOf(local);
                rot[i].times.push_back(time); rot[i].values.insert(rot[i].values.end(), {q.x, q.y, q.z, q.w});
                tra[i].times.push_back(time); tra[i].values.insert(tra[i].values.end(), {local.at(0, 3), local.at(1, 3), local.at(2, 3)});
            }
        }
        for (size_t i = 0; i < members.size(); ++i) {
            out.clip.channels.push_back(std::move(rot[i]));
            out.clip.channels.push_back(std::move(tra[i]));
        }
        ++out.partialRigs;
    }
    return out;
}

} // namespace aiverse::vivid
