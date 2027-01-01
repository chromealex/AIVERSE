// Previews of people, skeletons that follow, scalps and mouths (engine/fledge/people_motion.fdg, mouth_shade.fdg behind HumanMotion.cpp,
// ScalpSkinning.cpp and HumanMouth.cpp of engine/character/vivid). The digests are those of the C++ before. Prints times with an argument.
#include "People.h"
#include "engine/character/vivid/ActorMouth.h"
#include "engine/character/vivid/HumanMouth.h"
#include "engine/character/vivid/HumanWalkPreview.h"
#include "engine/character/vivid/ScalpSkinning.h"
#include <chrono>
#include <cmath>
#include <cstdio>

using namespace nemi;
using namespace nemi::vivid;
using namespace people_tests;
namespace {
int failed = 0;
void check(bool good, const char* what) {
    if (!good) { std::printf("FAILED %s\n", what); ++failed; }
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
