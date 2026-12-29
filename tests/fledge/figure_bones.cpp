// Bones of figures by name, figures that fall and the way that a clip moves one: figure_roles.fdg, figure_fall.fdg and root_track.fdg. The digests come
// from the C++ that they took the place of. With a file as an argument it writes a digest for each case.
#include "engine/core/Hash.h"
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

struct Section {
    const char* name;
    void (*run)();
    uint64_t want;
};

} // namespace

int main(int argc, char** argv) {
    if (argc > 1) list = std::fopen(argv[1], "w");
    int wrong = 0;
    for (const Section& s : {Section{"names", names, 0xa36a1b7275a490e6}, Section{"figures", figures, 0x596b7f2bfbeef1b6}, Section{"tracks", tracks, 0x38b6ce31445686f6}}) {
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
