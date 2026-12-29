// Bones of figures by name, figures that fall, the way that a clip moves one, montages as documents and small rules of clips: figure_roles.fdg,
// figure_fall.fdg, root_track.fdg, montage_file.fdg, clip_rules.fdg and root_motor.fdg. The digests come from the C++ that they took the place of. With a file as an argument it writes a digest for each case.
#include "engine/animation/AnimationActionEdges.h"
#include "engine/animation/AnimationWorkPolicy.h"
#include "engine/animation/LocomotionPresentation.h"
#include "engine/animation/director/StubMotionProvider.h"
#include "engine/core/Hash.h"
#include "nemilib/animation/AnimationAssetLoader.h"
#include "nemilib/animation/AnimationBackendPolicy.h"
#include "nemilib/animation/AnimationPhaseTransfer.h"
#include "nemilib/animation/HumanoidProfile.h"
#include "nemilib/animation/RagdollAsset.h"
#include "nemilib/animation/RootMotionBaker.h"
#include <bit>
#include <chrono>
#include <cstdio>
#include <functional>

using namespace nemi;
using namespace nemi::lib::animation;
using render::float3;
using render::quat;

namespace {

uint64_t state, sum;
FILE* list = nullptr;

int64_t pick(int64_t low, int64_t high) {
    state = splitMix64(state);
    return low + int64_t(state % uint64_t(high - low + 1));
}
bool once(int64_t in) { return pick(1, in) == 1; }
float part(float low, float high) { return low + (high - low) * float(pick(0, 1 << 20)) / float(1 << 20); }
float3 three(float low, float high) {
    const float x = part(low, high), y = part(low, high), z = part(low, high);
    return {x, y, z};
}
quat turn() {
    const float3 axis = three(-1, 1);
    return quat::axisAngle(axis, part(-3, 3));
}
void add(uint64_t v) { sum = splitMix64(sum ^ v); }
void add(float v) { add(uint64_t(std::bit_cast<uint32_t>(v + 0.f))); }
void add(const std::string& s) {
    uint64_t h = s.size();
    for (const char c : s) h = (h ^ uint8_t(c)) * 1099511628211ull;
    add(h);
}
void add(float3 v) { add(v.x), add(v.y), add(v.z); }
void add(quat q) { add(q.x), add(q.y), add(q.z), add(q.w); }
void add(const render::Pose& p) { for (const auto& n : p) add(n.t), add(n.r), add(n.s); }
void add(const render::mat4& m) { for (int c = 0; c < 4; ++c) for (int r = 0; r < 4; ++r) add(m.at(r, c)); }
void note(const std::string& what) {
    if (list) std::fprintf(list, "%016llx %s\n", (unsigned long long)sum, what.c_str()), sum = 0;
}
std::map<std::string, int> said;
void attempt(const std::function<void()>& what) {
    try {
        what();
        ++said["good"];
    } catch (const std::exception& e) {
        add(std::string(e.what()));
        ++said[std::string(e.what()).substr(0, 48)];
    }
}

template <size_t N> const char* any(const char* const (&words)[N]) { return words[pick(0, N - 1)]; }

// Children come after their parents in `order`, not always in the list.
render::Model skeleton(bool human) {
    render::Model m;
    const auto node = [&](std::string name, int parent, float3 at) {
        render::Node n;
        n.name = std::move(name), n.parent = parent, n.t = at;
        if (once(4)) n.r = turn();
        if (once(9)) n.s = three(0.5f, 2);
        m.nodes.push_back(n);
        return int(m.nodes.size()) - 1;
    };
    if (human) {
        const char* before = any({"", "mixamorig:", "Bip01 ", "CC_Base_"});
        const auto one = [&](const char* name, int parent, float3 at) { return parent < 0 && m.nodes.size() ? -1 : once(40) ? -1 : node(std::string(before) + name, parent, at + three(-0.05f, 0.05f)); };
        const int root = one(any({"root", "Armature", "Scene"}), -1, {});
        const int hips = one(any({"Hips", "pelvis", "Hip", "hips_01"}), root, {0, 1, 0});
        const int spine = one(any({"Spine", "spine_1"}), hips, {0, 0.2f, 0});
        const int chest = one(any({"Chest", "Spine2", "spine_01"}), spine, {0, 0.2f, 0});
        const int neck = one(any({"Neck", "neck1", "Hals"}), chest, {0, 0.25f, 0});
        one(any({"Head", "HEAD"}), neck < 0 ? chest : neck, {0, 0.15f, 0});
        for (const bool left : {true, false}) {
            const float side = left ? 1.f : -1.f;
            const std::string s = left ? "Left" : "Right", c = left ? "l" : "r";
            const int shoulder = one((s + "Shoulder").c_str(), chest, {0.1f * side, 0.2f, 0});
            const int arm = one((once(2) ? s + "Arm" : "UpperArm_" + c).c_str(), shoulder, {0.1f * side, 0, 0});
            const int fore = one((once(2) ? s + "ForeArm" : "LowerArm_" + c).c_str(), arm, {0.3f * side, 0, 0});
            one((once(2) ? s + "Hand" : "hand." + c).c_str(), fore, {0.3f * side, 0, 0});
            const int leg = one((once(2) ? s + "UpLeg" : "thigh_" + c).c_str(), hips, {0.1f * side, -0.05f, 0});
            const int shin = one((once(2) ? s + "Leg" : "shin_" + c).c_str(), leg, {0, -0.45f, 0});
            const int foot = one((once(2) ? s + "Foot" : "Foot_" + c).c_str(), shin, {0, once(20) ? 0.f : -0.45f, 0});
            one((s + "ToeBase").c_str(), foot, {0, 0, 0.1f});
        }
    }
    for (int64_t k = pick(human ? 0 : 1, 6); k > 0; --k)
        node(any({"root", "a", "b", "c", "Head", "x y", "\xd0\xba"}), int(pick(-1, int64_t(m.nodes.size()) - 1)), three(-1, 1));
    if (once(20)) m.nodes[size_t(pick(0, int64_t(m.nodes.size()) - 1))].name.clear();
    for (size_t i = 0; i < m.nodes.size(); ++i) m.order.push_back(int(i));
    if (once(25)) m.nodes[size_t(pick(0, int64_t(m.nodes.size()) - 1))].parent = int(pick(-1, int64_t(m.nodes.size())));
    if (once(40)) std::swap(m.order.front(), m.order.back());
    if (once(60)) m.order.pop_back();
    if (once(60)) m.order.front() = int(pick(-1, int64_t(m.nodes.size())));
    return m;
}

bool sound(const render::Model& m) {
    if (m.order.size() != m.nodes.size()) return false;
    std::vector<uint8_t> seen(m.nodes.size());
    for (const int i : m.order) {
        if (i < 0 || size_t(i) >= m.nodes.size() || seen[size_t(i)]) return false;
        const int p = m.nodes[size_t(i)].parent;
        if (p >= 0 && (size_t(p) >= m.nodes.size() || !seen[size_t(p)])) return false;
        seen[size_t(i)] = 1;
    }
    return true;
}
render::Pose moved(const render::Model& m) {
    render::Pose p;
    render::bindPose(m, p);
    for (auto& n : p) {
        if (once(2)) n.r = turn();
        if (once(4)) n.t = n.t + three(-0.3f, 0.3f);
    }
    return p;
}

void names() {
    for (int turn = 0; turn < 3000; ++turn) {
        const auto m = skeleton(!once(4));
        for (int i = int(pick(-1, 2)); i <= int(m.nodes.size()); i += int(pick(1, 5))) attempt([&] { add(bonePath(m, i)); });
        attempt([&] {
            add(uint64_t(lib::animation::findNodePath(m, "")));
            add(uint64_t(lib::animation::findNodePath(m, "root/a")));
            add(uint64_t(lib::animation::findNodePath(m, bonePath(m, int(pick(0, int64_t(m.nodes.size()) - 1))))));
        });
        attempt([&] {
            auto roles = suggestHumanoidRoles(m);
            for (const auto& [role, path] : roles) add(roleName(role)), add(path);
            auto doc = humanoidProfileJson(any({"a.glb", "", "x \"y\".fbx"}), roles);
            add(doc.dump(-1));
            if (once(5)) doc.set("format", Json::string("x"));
            if (once(5)) {
                Json bones = doc["bones"];
                bones.set(any({"Hips", "Tail", "Head"}), once(2) ? Json::string(any({"root", ""})) : Json::number(int64_t(3)));
                doc.set("bones", once(9) ? Json() : bones);
            }
            for (const auto& [role, path] : readHumanoidProfile(doc)) add(uint64_t(role)), add(path);
        });
        note("names " + std::to_string(turn));
    }
}

void figures() {
    for (int turn = 0; turn < 3000; ++turn) {
        const auto m = skeleton(true), other = skeleton(!once(6));
        std::map<HumanoidBone, std::string> roles, others;
        attempt([&] { roles = suggestHumanoidRoles(m), others = suggestHumanoidRoles(other); });
        if (once(12)) roles[HumanoidBone(pick(0, 23))] = any({"", "root", "root/Hips", "a"});
        std::map<std::string, std::string> aliases;
        attempt([&] {
            for (const auto& [role, path] : roles) if (others.count(role)) aliases[path] = others[role];
            if (once(5)) aliases["root"] = "a";
            if (once(9)) aliases.clear();
            const auto map = GenericRetargetMap::compile(m, other, aliases);
            for (const auto& p : map.pairs()) add(uint64_t(p.source)), add(uint64_t(p.target)), add(p.scale);
        });
        attempt([&] {
            const auto a = HumanoidAvatar::compile(m, roles);
            for (const int n : a.nodes) add(uint64_t(n));
            for (const auto& q : a.bindWorld) add(q);
            attempt([&] {
                const auto retarget = HumanoidRetargeter::compile(a, HumanoidAvatar::compile(other, others));
                add(retarget.heightScale());
                render::Pose p;
                retarget.evaluate(moved(m), p);
                add(p);
            });
            RagdollBuildOptions o;
            if (once(3)) o = {part(0.04f, 0.52f), part(once(20) ? -1 : 1, 2000), part(-0.05f, 2.1f), part(-0.05f, 3.15f), int(pick(-33000, 33000)), uint32_t(pick(8, 245)), uint32_t(pick(0, 17))};
            const auto at = once(2) ? render::mat4{} : render::mat4::trs(three(-5, 5), ::turn(), once(3) ? three(0.5f, 2) : float3{1, 1, 1});
            const auto fall = RagdollAsset::compile(a, at, o);
            add(fall.scene().dump(-1));
            std::vector<RagdollBodyPose> bodies;
            for (const auto& b : fall.bindings()) {
                add(b.id), add(uint64_t(b.role)), add(uint64_t(b.bone)), add(b.bodyToBone);
                if (!once(6)) bodies.push_back({b.id, three(-3, 3), ::turn()});
                if (once(20)) bodies.push_back({once(2) ? b.id : "bone_77", three(-3, 3), {0, 0, 0, once(9) ? NAN : 0.f}});
            }
            auto pose = moved(m);
            if (once(40)) pose.pop_back();
            fall.applyBodyPoses(bodies, pose);
            add(pose);
        });
        note("figure " + std::to_string(turn));
    }
}

void tracks() {
    for (int turn = 0; turn < 400; ++turn) {
        const auto m = skeleton(false);
        if (!sound(m)) continue;
        render::AnimClip clip;
        clip.name = "go", clip.duration = part(once(30) ? -1 : 0.01f, 2);
        for (const auto path : {render::AnimChannel::Translation, render::AnimChannel::Rotation}) {
            render::AnimChannel c;
            c.node = int(pick(0, int64_t(m.nodes.size()) - 1)), c.path = path;
            c.comps = path == render::AnimChannel::Rotation ? 4 : 3;
            for (int k = 0; k < 4; ++k) {
                c.times.push_back(float(k) * 0.5f);
                const float far = once(60) ? 90000.f : 3.f;
                const auto q = ::turn();
                const auto v = three(-far, far);
                if (c.comps == 4) c.values.insert(c.values.end(), {q.x, q.y, q.z, q.w});
                else c.values.insert(c.values.end(), {v.x, v.y, v.z});
            }
            clip.channels.push_back(c);
        }
        render::packClip(clip);
        RootMotionTracksResource all;
        for (int64_t k = pick(1, 3); k > 0; --k)
            attempt([&] {
                all.clips.push_back(bakeRootMotion(m, clip, int(pick(-1, int64_t(m.nodes.size()))), uint32_t(pick(0, 5)), uint32_t(pick(once(9) ? 5 : 10, 130)), once(2)));
            });
        attempt([&] {
            auto doc = encodeRootMotionTracks(all);
            add(doc.dump(-1));
            if (once(3) && doc["tracks"].size()) {
                auto& one = doc.member("tracks").at(0);
                switch (pick(0, 6)) {
                case 0: one.set("id", Json::number(int64_t(pick(-1, 1)))); break;
                case 1: one.set("rate", Json::number(int64_t(pick(9, 241)))); break;
                case 2: one.set("frames", once(2) ? Json::array() : Json()); break;
                case 3: one.member("frames").push(Json::parse(any({"[1,2,3]", "[1,2,3,\"4\"]", "[1,2,3,32768]", "[1,2,3,-32769]", "[65536000,-65536000,1.75,-1.75]", "[65536001,0,0,0]", "3"}))); break;
                case 4: one.set("loop", Json::number(int64_t(1))); break;
                case 5: doc.set("format", Json::string("x")); break;
                default: doc.member("tracks").push(once(2) ? Json(one) : Json()); break;
                }
            }
            const auto read = decodeRootMotionTracks(doc);
            for (const auto& t : read.clips) {
                add(uint64_t(t.id)), add(uint64_t(t.rate)), add(uint64_t(t.loop));
                for (const auto& f : t.frames) add(uint64_t(q16(f.local.x))), add(uint64_t(q16(f.local.y))), add(uint64_t(q16(f.local.z))), add(uint64_t(q16(f.yawTurns)));
            }
        });
        note("track " + std::to_string(turn));
    }
}

render::AnimClip walk(const render::Model& m, const char* name) {
    render::AnimClip clip;
    clip.name = name, clip.duration = part(0.1f, 2);
    render::AnimChannel go, look;
    go.node = look.node = int(pick(0, int64_t(m.nodes.size()) - 1));
    go.path = render::AnimChannel::Translation, go.comps = 3;
    look.path = render::AnimChannel::Rotation, look.comps = 4;
    for (int k = 0; k < 3; ++k) {
        const auto v = three(-1, 1);
        const auto q = quat::axisAngle({0, 1, 0}, part(-2, 2));
        go.times.push_back(float(k) * clip.duration / 2), look.times.push_back(float(k) * clip.duration / 2);
        go.values.insert(go.values.end(), {v.x, v.y, v.z});
        look.values.insert(look.values.end(), {q.x, q.y, q.z, q.w});
    }
    clip.channels = {go, look};
    render::packClip(clip);
    return clip;
}

Json anyNumber(float low, float high) {
    switch (pick(0, 60)) {
    case 0: return Json();
    case 1: return Json::string("1");
    case 2: return Json::number(2.e6, 1);
    case 3: return Json::number(-1.0, 1);
    default: return Json::number(double(part(low, high)), 6);
    }
}

void montages() {
    for (int turn = 0; turn < 3000; ++turn) {
        auto m = skeleton(false);
        const char* names[] = {"Shoot", "Reload", "walk"};
        for (const char* name : names) m.clips.push_back(walk(m, name));
        Json doc = Json::object(), sections = Json::array();
        if (once(2)) doc.set("slot", Json::string(once(20) ? std::string(size_t(pick(127, 129)), 'x') : any({"UpperBody", "Face", ""})));
        for (const char* name : {"blendIn", "blendOut"}) if (once(2)) doc.set(name, anyNumber(0, 0.5f));
        if (once(4)) doc.set("maskRoot", Json::string(any({"root", "root/a", "a", ""})));
        const int many = int(pick(once(30) ? 0 : 1, 4));
        for (int i = 0; i < many; ++i) {
            Json s = Json::object(), marks = Json::array();
            s.set("name", Json::string("s" + std::to_string(once(40) ? 0 : i)));
            s.set("clip", Json::string(any({"Shoot", "shoot", "Reload", "walk", "Shoot", "Reload", "walk", "Shoot", "Reload", once(4) ? "none" : "walk"})));
            if (once(2)) s.set("begin", anyNumber(0, 0.05f));
            s.set("end", anyNumber(0.05f, once(9) ? 2.f : 0.1f));
            if (once(2)) s.set("next", once(20) ? Json::string("x") : once(20) ? Json::number(1.75, 2) : once(20) ? Json::number(int64_t(3000000000)) : Json::number(int64_t(pick(-1, many - 1 + int(once(9))))));
            for (int64_t k = pick(-2, 2); k > 0; --k) {
                Json mark = Json::object();
                mark.set("time", anyNumber(0.05f, 0.06f)), mark.set("name", Json::string(once(30) ? "" : "hit"));
                marks.push(once(60) ? Json() : mark);
            }
            if (once(2)) s.set("notifies", once(30) ? Json::string("x") : marks);
            sections.push(once(60) ? Json::array() : s);
        }
        if (!once(40)) doc.set("sections", sections);
        attempt([&] {
            const auto made = compileMontageAsset(m, once(60) ? sections : doc);
            add(made->slot), add(uint64_t(made->maskRoot)), add(made->blendIn), add(made->blendOut);
            for (const auto& s : made->sections) {
                add(s.name), add(uint64_t(s.clip)), add(s.begin), add(s.end), add(uint64_t(s.next));
                for (const auto& n : s.notifies) add(n.time), add(n.name);
            }
            for (const uint8_t b : made->mask) add(uint64_t(b));
        });
        note("montage " + std::to_string(turn));
    }
}

void rules() {
    for (int turn = 0; turn < 3000; ++turn) {
        const float odd[] = {NAN, INFINITY, -INFINITY, 0, -1};
        const auto number = [&](float low, float high) { return once(12) ? odd[pick(0, 4)] : part(low, high); };
        const auto phase = normalizedClipPhase(number(-1, 30), number(0, 3));
        add(phase ? *phase : -5.f);
        attempt([&] { add(uint64_t(parseAnimationBackend(any({"auto", "cpu", "graph", "gpu", "baked", "x", ""})))); });
        for (int k = 0; k < 4; ++k) {
            AnimationBackendOptions o{size_t(pick(0, 40)), size_t(pick(0, 30)), size_t(pick(0, 30)), !once(6), once(6)};
            add(uint64_t(selectAnimationBackend(AnimationBackendPreference(pick(0, 2)), AnimationBackend(pick(0, 1)), o)));
        }
        add(uint64_t(scaledAnimationCost(uint32_t(once(4) ? pick(0, UINT32_MAX) : pick(0, 5000)), number(0, 20))));
        AnimationActionEdges edges;
        AnimationActionFrame frame;
        for (int k = 0; k < 4; ++k) {
            frame.revision += uint64_t(pick(0, 2)), frame.generation += uint64_t(once(9));
            if (once(12) && frame.revision) --frame.revision;
            for (const char* name : {"a", "b", "shots", "\xd0\xba"}) {
                if (once(2)) frame.counters[name] += uint64_t(once(9) ? pick(-3, 0) : pick(0, 2)) + (once(20) ? 1ull << 63 : 0);
                if (once(3)) frame.flags[name] = once(2);
                if (once(12)) frame.counters.erase(name), frame.flags.erase(name);
            }
            const auto c = edges.observe(frame);
            add(uint64_t(c.generationChanged));
            for (const auto* list : {&c.increased, &c.activated, &c.deactivated}) {
                add(uint64_t(list->size()));
                for (const auto& s : *list) add(s);
            }
        }

        auto m = skeleton(once(2));
        for (const char* name : {"walk", "turn"}) m.clips.push_back(walk(m, name));
        std::map<std::string, std::string> roles;
        for (const char* role : {"Hips", "Head", "Root", "x"})
            if (once(2)) roles[role] = any({"root", "a", "b", "Head", "root/a", "a/b", "Hips", "none", ""});
        const auto loops = [&] { // two roles that mean each other never ended before
            for (const auto& [role, first] : roles) {
                std::string at = first;
                for (size_t k = 0; k <= roles.size(); ++k) {
                    const auto it = roles.find(at);
                    if (it == roles.end() || it->second == at) break;
                    if (k == roles.size()) return true;
                    at = it->second;
                }
            }
            return false;
        };
        if (!loops()) {
            const animation::director::stub_detail::BoneResolver bones(m, roles);
            for (const char* name : {"root", "a", "Hips", "Head", "root/a", "a/b", "x", "/", "", "x y"}) add(uint64_t(bones.find(name))), add(uint64_t(bones.find("", name)));
            for (int i = -2; i < int(m.nodes.size()); ++i) add(bones.roleOf(i));
        }
        attempt([&] {
            std::vector<RootMotionRouteStep> steps;
            for (int64_t k = pick(once(20) ? 0 : 1, 4); k > 0; --k) steps.push_back({once(60) ? "" : any({"walk", "idle", "turn"}), int(pick(-1, once(30) ? 2 : 1)), once(60) ? 0.f : part(0.05f, 3), once(2)});
            RootMotionRoute route(m, int(pick(once(40) ? -1 : 0, int64_t(m.nodes.size()) - 1)), steps);
            RootMotionHost host{three(-3, 3), part(-3, 3)};
            if (!sound(m)) return;
            for (int k = 0; k < 6; ++k) {
                route.advance(once(4) ? number(0, 9) : part(0, 0.2f), host);
                add(uint64_t(route.step())), add(route.stepTime()), add(route.completedSteps()), add(host.position), add(host.yaw);
            }
        });

        RootMotionTrack track;
        track.id = uint32_t(pick(once(9) ? 0 : 1, 2)), track.rate = once(20) ? 30 : 60, track.loop = once(2);
        const auto real = [&](int64_t most) { return Real::fromRatio(pick(-most, most), 1 << 16); };
        for (int64_t k = pick(once(20) ? 0 : 1, 5); k > 0; --k) {
            const int64_t far = once(40) ? 70000000ll : 200000ll;
            const Real x = real(far), y = real(far), z = real(far);
            track.frames.push_back({{x, y, z}, real(once(40) ? 40000 : 30000)});
        }
        RootMotionIntentComponent intent{1, 1, !once(20)};
        RootMotionStateComponent now;
        Transform at;
        for (uint32_t tick = 0; tick < 8; ++tick) {
            if (once(6)) ++intent.sequence;
            const auto r = consumeRootMotion(track, intent, now, at, 60, tick, [&](Vec3 v) {
                if (once(3)) v = v * Real::fromRatio(pick(0, 70000), 1 << 16);
                return RootMotorResult{v, !once(9)};
            });
            for (const Real v : {r.requested.x, r.requested.y, r.requested.z, r.actual.x, r.yaw, at.pos.x, at.pos.y, at.pos.z, at.yaw}) add(uint64_t(v.bits()));
            add(uint64_t(r.valid)), add(uint64_t(r.blocked)), add(uint64_t(now.frame)), add(uint64_t(now.finished));
        }
        note("rules " + std::to_string(turn));
    }
}

struct Section {
    const char* name;
    void (*run)();
    uint64_t want;
};

} // namespace

int main(int argc, char** argv) {
    if (argc > 1) list = std::fopen(argv[1], "w");
    int wrong = 0;
    for (const Section& s : {Section{"names", names, 0xa36a1b7275a490e6}, Section{"figures", figures, 0x596b7f2bfbeef1b6}, Section{"tracks", tracks, 0x38b6ce31445686f6}, Section{"montages", montages, 0xf818319568168b29}, Section{"rules", rules, 0x71c0c4f4a4d406d4}}) {
        state = 1, sum = 0, said.clear();
        const auto start = std::chrono::steady_clock::now();
        s.run();
        const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
        const bool good = list || sum == s.want;
        wrong += !good;
        std::printf("%s %s 0x%016llx, %.1f ms\n", good ? "ok  " : "FAIL", s.name, (unsigned long long)sum, ms);
        if (list) for (const auto& [what, many] : said) std::printf("     %6d %s\n", many, what.c_str());
    }
    if (list) std::fclose(list);
    return wrong != 0;
}
