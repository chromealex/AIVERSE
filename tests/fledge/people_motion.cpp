// Previews of people, skeletons that follow, scalps and mouths (engine/fledge/people_motion.fdg, mouth_shade.fdg behind HumanMotion.cpp,
// ScalpSkinning.cpp and HumanMouth.cpp of engine/character/vivid). The digests are those of the C++ before. Prints times with an argument.
#include "engine/character/vivid/ActorMouth.h"
#include "engine/character/vivid/HumanMouth.h"
#include "engine/character/vivid/HumanWalkPreview.h"
#include "engine/character/vivid/ScalpSkinning.h"
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include <chrono>
#include <cmath>
#include <cstdio>

using namespace nemi;
using namespace nemi::vivid;
using render::float3;
namespace {
int failed = 0;
void check(bool good, const char* what) {
    if (!good) { std::printf("FAILED %s\n", what); ++failed; }
}
struct Digest {
    uint64_t h = kFnv64Offset;
    void add(float x) {
        x += 0.0f;
        h = fnv1a64(reinterpret_cast<const uint8_t*>(&x), sizeof x, h);
    }
    void add(int x) { h = fnv1a64(reinterpret_cast<const uint8_t*>(&x), sizeof x, h); }
    void add(const std::string& s) { h = fnv1a64(reinterpret_cast<const uint8_t*>(s.data()), s.size(), h), add(int(s.size())); }
    void add(float3 v) { add(v.x), add(v.y), add(v.z); }
    void add(const render::mat4& m) { for (float x : m.m) add(x); }
    void add(const render::AnimClip& c) {
        add(c.name), add(c.duration);
        for (const auto& t : c.channels) {
            add(t.node), add(int(t.path)), add(int(t.comps));
            for (float x : t.times) add(x);
            for (float x : t.values) add(x);
        }
    }
};
float number(Random& r, float most) { return (float(r.below(200001)) / 100000.0f - 1.0f) * most; }

struct Bone {
    const char* name;
    const char* parent;
    float3 place; // in the model
};
constexpr const char* no = nullptr;
const std::vector<Bone> bones = {
    {"root", no, {0, 0, 0}}, {"pelvis", "root", {0, 1, 0}}, {"spine_01", "pelvis", {0, 1.1f, 0}}, {"spine_02", "spine_01", {0, 1.2f, 0.01f}},
    {"spine_03", "spine_02", {0, 1.35f, 0}}, {"neck_01", "spine_03", {0, 1.5f, 0}}, {"head", "neck_01", {0, 1.6f, 0.02f}},
    {"clavicle_l", "spine_03", {0.05f, 1.45f, 0}}, {"upperarm_l", "clavicle_l", {0.18f, 1.45f, 0}}, {"lowerarm_l", "upperarm_l", {0.4f, 1.25f, 0.02f}},
    {"hand_l", "lowerarm_l", {0.6f, 1.05f, 0.05f}}, {"clavicle_r", "spine_03", {-0.05f, 1.45f, 0}}, {"upperarm_r", "clavicle_r", {-0.18f, 1.45f, 0}},
    {"lowerarm_r", "upperarm_r", {-0.4f, 1.25f, 0.02f}}, {"hand_r", "lowerarm_r", {-0.6f, 1.05f, 0.05f}}, {"thigh_l", "pelvis", {0.1f, 0.95f, 0}},
    {"calf_l", "thigh_l", {0.11f, 0.5f, 0.02f}}, {"foot_l", "calf_l", {0.11f, 0.08f, -0.02f}}, {"thigh_r", "pelvis", {-0.1f, 0.95f, 0}},
    {"calf_r", "thigh_r", {-0.11f, 0.5f, 0.02f}}, {"foot_r", "calf_r", {-0.11f, 0.08f, -0.02f}}, {"VividEye_l", "head", {0.03f, 1.65f, 0.08f}},
    {"VividEye_r", "head", {-0.03f, 1.65f, 0.08f}}};

// Adds a skeleton with the bones that `take` wants; its names get what `call` makes of them.
template <class Take, class Call> void skeleton(render::Model& m, Random& r, float loose, Take&& take, Call&& call) {
    using namespace render;
    std::vector<std::pair<std::string, int>> made;
    std::vector<mat4> world(m.nodes.size());
    for (const Bone& b : bones) {
        if (!take(std::string(b.name))) continue;
        int parent = -1;
        for (const auto& [name, id] : made) if (b.parent && name == b.parent) parent = id;
        Node n;
        n.name = call(std::string(b.name)), n.parent = parent;
        n.r = quat::axisAngle({number(r, 1), number(r, 1), 1.1f}, number(r, 0.8f));
        const mat4 up = parent < 0 ? mat4{} : world[size_t(parent)];
        const float3 p = up.inverse().transformPoint(b.place + float3{number(r, loose), number(r, loose), number(r, loose)});
        n.t = p;
        if (std::string(b.name) == "head") n.s = {1.02f, 1, 0.99f};
        world.push_back(up * mat4::trs(n.t, n.r, n.s));
        made.push_back({b.name, int(m.nodes.size())});
        if (parent >= 0) m.nodes[size_t(parent)].children.push_back(int(m.nodes.size()));
        m.nodes.push_back(n);
    }
}
render::Model people(uint32_t seed) {
    using namespace render;
    Random r(seed);
    Model m;
    const auto same = [](std::string s) { return "body/" + s; };
    skeleton(m, r, 0.0f, [](const std::string&) { return true; }, seed & 1 ? same : +[](std::string s) { return s; });
    Random again(seed); // clothes on the same bones, then a face with other turns and without arms or legs
    skeleton(m, again, 0.0f, [](const std::string& s) { return s.find("Eye") == s.npos && s != "head"; }, [](std::string s) { return "coat/" + s; });
    skeleton(m, r, 0.02f, [](const std::string& s) { return s.find("thigh") == s.npos && s.find("calf") == s.npos && s.find("foot") == s.npos && s.find("lowerarm") == s.npos && s.find("hand") == s.npos; },
             [](std::string s) { return "face/" + s; });
    Random third(seed);
    skeleton(m, third, 0.0f, [](const std::string& s) { return s.find("arm") == s.npos || s.find("upper") != s.npos; }, [](std::string s) { return "hood/" + s; });
    Node own;
    own.name = "face/jaw", own.parent = int(m.nodes.size()) - 1, own.t = {0, 0.01f, 0.03f};
    m.nodes.push_back(own);
    MeshDef mesh;
    mesh.name = "Head";
    mesh.morphTargetNames = {"other", "eyeBlinkLeft", "eyeBlinkRight", "mouthSmileLeft", "browInnerUp", "eyeLookInLeft", "eyeLookOutRight", "eyeLookOutLeft", "eyeLookUpLeft", "jawOpen"};
    m.meshes.push_back(mesh);
    Node head;
    head.name = "Head", head.mesh = 0, head.weights[0] = 0.3f, head.weights[9] = 0.05f;
    m.nodes.push_back(head);
    m.finalize();
    m.boundsMin = {-0.5f, 0, -0.2f}, m.boundsMax = {0.5f, 1.8f, 0.2f};
    return m;
}
// Skin on the joints of the first skeleton in two parts that share some vertices.
render::Model skin(uint32_t seed, int many) {
    using namespace render;
    Random r(seed);
    Model m = people(seed);
    m.skins.resize(1);
    for (int j = 0; j < 12; ++j) {
        m.skins[0].joints.push_back(j);
        m.skins[0].inverseBind.push_back(m.bindWorld[size_t(j)].inverse());
    }
    m.nodes.back().skin = 0;
    for (int i = 0; i < many; ++i) {
        ModelVertex v;
        v.pos = {number(r, 0.1f), 1.7f + number(r, 0.1f), number(r, 0.1f)};
        for (int k = 0; k < 4; ++k) v.joints[k] = uint8_t(r.below(12)), v.weights[k] = uint8_t(r.below(3) ? r.below(256) : 0);
        v.weights[1] = 40;
        m.vertices.push_back(v);
    }
    for (int part = 0; part < 2; ++part) {
        Primitive p;
        p.firstIndex = uint32_t(m.indices.size());
        for (int j = 0; j < 12; ++j) p.jointPalette.push_back(j);
        for (int i = part * many / 2; i < std::min(many, (part + 1) * many / 2 + 5); ++i) m.indices.push_back(uint32_t(i));
        while ((m.indices.size() - p.firstIndex) % 3) m.indices.push_back(m.indices.back());
        p.indexCount = uint32_t(m.indices.size()) - p.firstIndex;
        p.vertexCount = uint32_t(many);
        m.meshes[0].primitives.push_back(p);
    }
    return m;
}
// Lips at the places in the picture that VIVID's own heads have, among other vertices.
render::Model lips(uint32_t seed, int shapes) {
    using namespace render;
    Random r(seed);
    Model m;
    m.nodes.resize(2);
    m.nodes[1].mesh = 0, m.nodes[1].t = {0, 1.6f, 0.1f}, m.nodes[1].r = quat::axisAngle({1, 0.3f, 0}, 0.2f);
    m.meshes.resize(1), m.meshes[0].name = "VividHead";
    for (const char* n : {"Skin", "Teeth", "Tongue"}) m.materials.emplace_back(), m.materials.back().name = n;
    m.materials[1].baseColor = {0.9f, 0.8f, 0.7f, 1};
    for (int part = 0; part < 2; ++part) {
        Primitive p;
        p.material = part;
        p.firstVertex = uint32_t(m.vertices.size()), p.vertexCount = 400, p.morphTargets = part ? 0 : shapes;
        for (int i = 0; i < 400; ++i) {
            ModelVertex v;
            v.pos = {number(r, 0.03f), number(r, 0.01f), number(r, 0.03f)};
            v.uv = {float(r.below(1000)) / 1000, float(r.below(500)) / 1000};
            m.vertices.push_back(v);
        }
        for (int k = 0; k < shapes * 400 * 6 && !part; ++k) p.morphDeltas.push_back(number(r, 0.01f));
        m.meshes[0].primitives.push_back(p);
    }
    const float2 seam[] = {{.90502f, .51683f}, {.91372f, .51685f}, {.90530f, .52300f}, {.91322f, .52347f}, {.905237f, .510648f}, {.913127f, .510219f}};
    for (int k = 0; k < 6; ++k) {
        for (int near = 0; near < 3; ++near) m.vertices[size_t(50 * k + 7 * near + 3)].uv = {seam[k].x + number(r, 4e-5f), seam[k].y + number(r, 4e-5f)};
    }
    for (int k = 0; k < 40; ++k) m.indices.push_back(uint32_t(k));
    m.finalize();
    return m;
}
template <class F> void time(const char* name, int times, F&& f) {
    double best = 1e18;
    for (int k = 0; k < 9; ++k) {
        const auto a = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - a).count() / times);
    }
    std::printf("%-34s %10.3f us\n", name, best);
}
HumanAppearance mouth_look() {
    HumanAppearance look;
    look.materials = {{"Teeth", "teeth"}, {"Tongue", "oral"}};
    return look;
}
}
int main(int argc, char**) {
    if (argc > 1) {
        const auto m = people(3), s = skin(3, 6000);
        const auto follow = HumanRigFollow::build(m);
        render::Pose pose;
        std::vector<render::mat4> world;
        render::bindPose(m, pose);
        time("clip of a preview", 3, [&] { humanPreviewClip(m, 0, true); });
        time("skeletons that follow, found", 20, [&] { HumanRigFollow::build(m); });
        time("skeletons that follow, moved", 200, [&] { follow.apply(m, pose, world); });
        time("name of a joint", 2000, [&] { humanBoneSemantic("wardrobe/LeftForeArm_12"); });
        std::vector<uint32_t> ids;
        for (uint32_t i = 0; i < 6000; ++i) ids.push_back(i);
        const auto scalp = ScalpSkinning::compile(s, 0, s.nodes.size() - 1, ids);
        std::vector<float3> out(ids.size());
        time("a scalp of 6000", 10, [&] { scalp.evaluate(s.bindWorld, s.bindWorld[6], out); });
        time("a scalp of 6000, made", 10, [&] { ScalpSkinning::compile(s, 0, s.nodes.size() - 1, ids); });
        auto l = lips(5, 20);
        ActorMouth mouth;
        mouth.bind(l);
        std::vector<render::NodePose> at(2);
        const auto look = mouth_look();
        volatile float keep = 0;
        time("lips, 800 vertices", 100, [&] { mouth.bind(l); });
        time("how far lips are open", 20000, [&] { keep = mouth.opening(at); });
        time("teeth behind lips", 20000, [&] { keep = mouth.overrideFor(l, at, look)->at(1).baseColor.x; });
        time("light in a mouth", 100, [&] { occludeHumanMouth(l, [](const render::Material& x) { return x.name == "Teeth"; }); });
        return 0;
    }
    Digest clips, follows, scalps, mouths;
    for (uint32_t seed = 1; seed <= 6; ++seed) {
        const auto m = people(seed);
        for (int pose = 0; pose < 4; ++pose) clips.add(humanPreviewClip(m, pose, seed & 1));
        const auto f = HumanRigFollow::build(m);
        check(f.followers == 3 && f.joints > 30 && !f.empty(), "skeletons follow");
        for (int x : f.order) follows.add(x);
        for (int x : f.counterpart) follows.add(x);
        for (const auto& x : f.offset) follows.add(x);
        render::Pose pose;
        std::vector<render::mat4> world;
        render::bindPose(m, pose);
        render::sampleClip(humanPreviewClip(m, int(seed % 4), true), 0.7f * float(seed), pose);
        f.apply(m, pose, world);
        for (const auto& x : world) follows.add(x);
        for (const auto& x : pose) follows.add(x.t), follows.add(x.r.x), follows.add(x.r.w);

        const auto s = skin(seed, 300);
        std::vector<uint32_t> ids;
        for (uint32_t i = 0; i < 300; i += 1 + seed % 3) ids.push_back((i * 7) % 300);
        const auto scalp = ScalpSkinning::compile(s, 0, s.nodes.size() - 1, ids);
        render::worldMatrices(s, pose, world);
        std::vector<float3> out(ids.size());
        check(scalp.evaluate(world, world[6], out), "a scalp moves");
        for (float3 x : out) scalps.add(x);
        world[1].m[3] = NAN;
        const float3 before = out[0];
        check(!scalp.evaluate(world, world[6], out) && out[0].x == before.x, "a broken matrix moves nothing");
        ids.push_back(ids[0]);
        bool thrown = false;
        try { ScalpSkinning::compile(s, 0, s.nodes.size() - 1, ids); } catch (const std::invalid_argument&) { thrown = true; }
        check(thrown, "a vertex given twice");

        auto l = lips(seed, int(seed) * 3);
        ActorMouth mouth;
        mouth.bind(l);
        std::vector<render::NodePose> at(2);
        const auto look = mouth_look();
        Random r(seed);
        for (int k = 0; k < 10; ++k) {
            for (float& w : at[1].w) w = float(r.below(100)) / 100;
            mouths.add(mouth.opening(at));
            const auto* list = mouth.overrideFor(l, at, look);
            check(list != nullptr, "lips are found");
            if (list) for (const auto& x : *list) mouths.add(x.baseColor.x), mouths.add(x.baseColor.y), mouths.add(x.baseColor.z);
        }
        mouths.add(occludeHumanMouth(l, [](const render::Material& x) { return x.name == "Teeth"; }, {0.5f, 0.1f, 0.02f}));
        for (const auto& v : l.vertices) mouths.add(int(v.color));
    }
    for (const char* n : {"root.001", "a/b/Root_1", "LeftForeArm_12", "spine_01", "spine_01_3", "neck_01", "x12", "_12", "", "Neck", "a/", "clavicle_l"}) clips.add(humanBoneSemantic(n));
    std::printf("clips %016llx\nfollows %016llx\nscalps %016llx\nmouths %016llx\n", (unsigned long long)clips.h, (unsigned long long)follows.h,
                (unsigned long long)scalps.h, (unsigned long long)mouths.h);
    std::puts(failed ? "FAILED" : "ok");
    return failed != 0;
}
