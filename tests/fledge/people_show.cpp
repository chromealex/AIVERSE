// How a digital person is shown (people_show.fdg) against the C++ before: spoilt settings, ways from face to face, soft edges of hair cards on
// random materials, coarse levels of random models.
#include "engine/character/vivid/HumanHairFringe.h"
#include "engine/character/vivid/HumanLod.h"
#include "engine/character/vivid/HumanPreviewAnimation.h"
#include "engine/character/vivid/VividPresentationSettings.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <random>
#include <string>

using namespace nemi;
using namespace nemi::vivid;
namespace {
struct Digest {
    uint64_t h = 1469598103934665603ull;
    void add(uint64_t v) { h = (h ^ v) * 1099511628211ull; }
    void add(float v) { uint32_t b; std::memcpy(&b, &v, 4), add(uint64_t(b)); }
    void add(const std::string& s) { add(uint64_t(s.size())); for (const char c : s) add(uint64_t(uint8_t(c))); }
};
struct Dice {
    std::mt19937_64 g;
    int in(int low, int high) { return low + int(g() % uint64_t(high - low + 1)); }
    float part() { return float(in(0, 1000)) / 1000.0f; }
    template <class T, size_t N> const T& of(const T (&list)[N]) { return list[size_t(in(0, int(N) - 1))]; }
};
int failures = 0;
void check(const char* name, const Digest& d, uint64_t before) {
    std::printf("%s %s: 0x%016llx\n", d.h == before ? "ok" : "DIFFERS", name, (unsigned long long)d.h);
    failures += d.h != before;
}

void settings(Digest& d, Dice& dice, int& good) {
    static const char* const poses[] = {"\"relaxed\"", "\"a_pose\"", "\"t_pose\"", "\"portrait\"", "\"sit\"", "\"\"", "3"};
    static const char* const some[] = {"true", "false", "1", "0.25", "0.2499", "2", "2.0001", "1.33333", "1e0", "null", "\"talk\"", "\"smile\"", "\"cry\"", "\"\"", "[]", "\"low\"", "\"high\"", "9999999999999999999999"};
    static const char* const keys[] = {"pose", "playing", "faceIdle", "speed", "automaticLod", "expression", "clip", "version", "materialQuality", "groomQuality", "other"};
    static const char* const levels[] = {"\"low\"", "\"medium\"", "\"high\"", "\"High\""};
    const bool person = dice.in(0, 1);
    Json j = Json::object();
    if (person) {
        j.set("pose", Json::parse(poses[size_t(dice.in(0, dice.in(0, 5) ? 3 : 6))])), j.set("playing", Json::fromBool(dice.in(0, 1))), j.set("faceIdle", Json::fromBool(dice.in(0, 1)));
        j.set("speed", Json::number(0.25 + dice.part() * 1.75, dice.in(1, 9)));
        if (dice.in(0, 1)) j.set("automaticLod", Json::fromBool(dice.in(0, 1)));
        if (dice.in(0, 1)) j.set("expression", Json::string(humanPreviewExpressions[size_t(dice.in(0, 7))]));
        if (dice.in(0, 1)) j.set("clip", Json::string(std::string(size_t(dice.in(0, 5) ? dice.in(0, 9) : dice.in(127, 129)), 'c')));
    } else {
        j.set("version", Json::number(int64_t(dice.in(0, 9) ? 1 : 2)));
        j.set("materialQuality", Json::parse(levels[size_t(dice.in(0, dice.in(0, 5) ? 2 : 3))])), j.set("groomQuality", Json::parse(levels[size_t(dice.in(0, dice.in(0, 5) ? 2 : 3))]));
    }
    for (int k = dice.in(0, 5) - 3; k > 0; --k) {
        const char* key = dice.of(keys);
        if (dice.in(0, 3)) j.set(key, Json::parse(dice.of(some)));
        else j.erase(key);
    }
    if (!dice.in(0, 200)) j = Json::parse(dice.of(some));
    try {
        d.add((person ? HumanPreviewAnimation::fromJson(j).toJson() : VividPresentationSettings::fromJson(j).toJson()).dump());
        if (person) d.add(uint64_t(HumanPreviewAnimation::fromJson(j).poseIndex()));
        ++good;
    } catch (const std::exception& e) {
        d.add(std::string(e.what())), d.add(uint64_t(dynamic_cast<const std::invalid_argument*>(&e) != nullptr));
    }
}

void hair(Digest& d, Dice& dice) {
    static const char* const names[] = {"Hair", "Hair", "brows", "lash", "skin", "", "brows#vivid-fringe", "#vivid-fringe", "Hair#vivid-fringe#vivid-fringe", "Hair#vivid-fringe"};
    static const float profiles[] = {0, 0.1f, 0.5f, 1, 1.01f, 5.99f, 6, 6.3f, 7, 7.1f, -1};
    render::Model m;
    const bool twins = !dice.in(0, 6);
    for (int k = dice.in(1, 7); k > 0; --k) {
        render::Material x;
        x.name = names[size_t(dice.in(0, twins ? 9 : 5))];
        x.alpha = render::AlphaMode(dice.in(0, 3) ? int(render::AlphaMode::Mask) : dice.in(0, 2)), x.alphaCutoff = dice.in(0, 5) ? dice.part() : 0;
        x.shading = dice.in(0, 2) ? render::ShadingModel::Hair : render::ShadingModel::Pbr;
        x.baseColor.w = dice.in(0, 5) ? dice.part() : 0, x.humanProfile.x = dice.of(profiles), x.roughness = dice.part();
        m.materials.push_back(x);
    }
    for (int k = dice.in(1, 3); k > 0; --k) {
        render::MeshDef mesh;
        for (int n = dice.in(0, 4); n > 0; --n) {
            render::Primitive p;
            p.material = dice.in(-1, int(m.materials.size())), p.indexCount = uint32_t(dice.in(0, 4) * 3), p.firstIndex = uint32_t(dice.in(0, 99));
            if (!dice.in(0, 4)) p.morphAliasMesh = 0;
            if (!dice.in(0, 2)) p.morphTargets = 2, p.morphDeltas.assign(12, 1.0f);
            p.shadowBatched = dice.in(0, 1);
            mesh.primitives.push_back(p);
        }
        m.meshes.push_back(mesh);
    }
    const auto told = [&] {
        for (const auto& x : m.materials) {
            d.add(x.name), d.add(uint64_t(x.alpha)), d.add(uint64_t(x.coverageFringe) | uint64_t(x.transparent) << 1 | uint64_t(x.castShadow) << 2 | uint64_t(isHumanHairFringe(x)) << 3);
            d.add(uint64_t(x.shading)), d.add(x.alphaCutoff), d.add(x.baseColor.w), d.add(x.humanProfile.x), d.add(x.roughness);
        }
    };
    d.add(uint64_t(addHumanHairFringes(m, [](const render::Material& x) { return x.name != "skin"; })));
    told();
    for (const auto& mesh : m.meshes)
        for (const auto& p : mesh.primitives)
            for (const int64_t v : {int64_t(p.material), int64_t(p.firstIndex), int64_t(p.indexCount), int64_t(p.morphAliasMesh), int64_t(p.morphAliasPrimitive), int64_t(p.morphTargets), int64_t(p.morphDeltas.size()), int64_t(p.shadowBatched)}) d.add(uint64_t(v));
    for (int k = 0; k < 3; ++k) {
        d.add(uint64_t(syncHumanHairFringes(m.materials, HairCardLayout(dice.in(0, 1)))));
        told();
        m.materials[0].alphaCutoff = dice.part(), m.materials[0].alpha = render::AlphaMode(dice.in(0, 2));
    }
}

render::Model figure(Dice& dice, int most) {
    render::Model m;
    for (int k = dice.in(1, 4); k > 0; --k) {
        render::MeshDef mesh;
        mesh.name = "part" + std::to_string(k);
        for (int n = dice.in(0, 3); n > 0; --n) {
            const int w = dice.in(2, most), h = dice.in(2, most);
            render::Primitive p;
            p.firstIndex = uint32_t(m.indices.size());
            const uint32_t from = uint32_t(m.vertices.size());
            const float bend = dice.part();
            for (int y = 0; y <= h; ++y)
                for (int x = 0; x <= w; ++x) {
                    render::ModelVertex v;
                    v.pos = {float(x) * 0.1f, float(y) * 0.1f, bend * float((x * 7 + y * 3) % 5) * 0.05f + 0.01f * float(x * x)};
                    m.vertices.push_back(v);
                }
            for (int y = 0; y < h; ++y)
                for (int x = 0; x < w; ++x) {
                    const uint32_t a = from + uint32_t(y * (w + 1) + x), b = a + uint32_t(w) + 1;
                    for (const uint32_t i : {a, a + 1, b, a + 1, b + 1, b}) m.indices.push_back(i);
                }
            p.indexCount = uint32_t(m.indices.size()) - p.firstIndex;
            if (!dice.in(0, 14)) p.morphTargets = 1;
            if (!dice.in(0, 25)) p.indexCount -= 1;
            if (!dice.in(0, 25)) p.firstIndex += 100000;
            if (!dice.in(0, 25)) m.indices[m.indices.size() - 5] = 10000000;
            p.shadowBatched = true, p.material = n;
            mesh.primitives.push_back(p);
        }
        if (!dice.in(0, 9)) mesh.lods.push_back({});
        m.meshes.push_back(mesh);
        render::Node node;
        node.mesh = dice.in(0, 9) ? int(m.meshes.size()) - 1 : -1;
        m.nodes.push_back(node);
    }
    return m;
}
void levels(Digest& d, render::Model& m) {
    d.add(uint64_t(generateHumanCharacterLods(m)));
    for (const auto& mesh : m.meshes) {
        d.add(mesh.name);
        for (const auto& l : mesh.lods) d.add(uint64_t(l.mesh)), d.add(l.maxPixels);
        for (const auto& p : mesh.primitives) d.add(uint64_t(p.firstIndex)), d.add(uint64_t(p.indexCount)), d.add(uint64_t(p.shadowBatched)), d.add(uint64_t(p.material));
    }
    for (const uint32_t i : m.indices) d.add(uint64_t(i));
}
} // namespace

int main() {
    auto last = std::chrono::steady_clock::now();
    const auto time = [&](const char* what) {
        const auto now = std::chrono::steady_clock::now();
        if (std::getenv("TIMES")) std::printf("  %s: %.2f ms\n", what, std::chrono::duration<double, std::milli>(now - last).count());
        last = std::chrono::steady_clock::now();
    };
    {
        Digest d;
        int good = 0;
        for (int seed = 0; seed < 30000; ++seed) {
            Dice dice{std::mt19937_64(uint64_t(seed))};
            settings(d, dice, good);
        }
        std::printf("%d of 30000 settings good\n", good);
        check("settings", d, 0xcd7b5ddedeeae637ull);
        time("settings");
    }
    {
        Digest d;
        Dice dice{std::mt19937_64(7)};
        render::Model m;
        render::MeshDef mesh;
        for (int k = 0; k < 20; ++k) mesh.morphTargetNames.push_back(k % 5 == 4 ? "own" + std::to_string(k) : std::string(channelName(Channel(k * 13 % 52))));
        m.meshes.push_back(mesh);
        for (int k = 0; k < 3; ++k) {
            render::Node node;
            node.mesh = k - 1 > 0 ? 0 : k - 1;
            m.nodes.push_back(node);
        }
        render::Pose pose(3);
        for (int turn = 0; turn < 200; ++turn) {
            HumanExpressionTransition way;
            HumanPreviewAnimation s;
            for (int k = 0; k < 60; ++k) {
                if (!dice.in(0, 9)) s.expression = dice.in(0, 20) ? humanPreviewExpressions[size_t(dice.in(0, 7))] : "none";
                if (!dice.in(0, 9)) s.playing = dice.in(0, 2);
                if (!dice.in(0, 9)) s.speed = dice.in(0, 9) ? 0.25f + dice.part() * 1.75f : -1.0f;
                float dt = dice.part() * 0.05f;
                if (!dice.in(0, 40)) dt = dice.in(0, 1) ? -0.1f : std::numeric_limits<float>::quiet_NaN();
                const FaceFrame& now = way.sample(s, dt);
                for (const float x : now.values) d.add(x);
                for (auto& p : pose) for (auto& w : p.w) w = dice.part() * 0.4f;
                d.add(uint64_t(applyHumanPreviewExpression(m, pose, now)));
                for (const auto& p : pose) for (const float w : p.w) d.add(w);
            }
        }
        check("faces", d, 0x03ada472dfd294dbull);
        time("faces");
    }
    {
        Digest d;
        for (int seed = 0; seed < 8000; ++seed) {
            Dice dice{std::mt19937_64(uint64_t(seed))};
            hair(d, dice);
        }
        check("hair", d, 0x1f1e47f529515a45ull);
        time("hair");
    }
    {
        Digest d;
        for (int seed = 0; seed < 150; ++seed) {
            Dice dice{std::mt19937_64(uint64_t(seed))};
            auto m = figure(dice, 40);
            levels(d, m);
        }
        check("levels", d, 0xc67bda5295e88bdeull);
        time("levels");
    }
    return failures;
}
