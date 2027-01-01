// Recipes of what a person wears and a body whose build is worked into it (wardrobe.fdg): the same as the C++ that did it before.
#include "by_order.h"
#include "engine/character/vivid/HumanWardrobe.h"
#include <chrono>
#include <cstdio>
#include <functional>

using namespace nemi;
using namespace nemi::vivid;
using namespace nemi::render;
namespace {
struct Dice {
    uint64_t s = 33;
    uint32_t next(uint32_t n) {
        s = s * 6364136223846793005ull + 1442695040888963407ull;
        return uint32_t(s >> 33) % n;
    }
    float share() { return float(next(1u << 20)) / float((1u << 20) - 1); }
};
uint64_t hash = 14695981039346656037ull;
void add(const void* data, size_t n) {
    for (size_t i = 0; i < n; ++i) hash = (hash ^ static_cast<const unsigned char*>(data)[i]) * 1099511628211ull;
}
void add(const std::string& t) { add(t.c_str(), t.size() + 1); }
template <class T> void add(const std::vector<T>& list) { add(list.data(), list.size() * sizeof(T)); }

const char* const kRecipe = R"({"version":1,"hiddenMeshes":["a","b"],"sockets":[{"name":"s","bone":"hand","translation":[0,1,2]},{"name":"t","bone":"hand","scale":[1,2,1]}],
"items":[{"id":"hat","asset":"hat.glb","slot":"head","enabled":true,"bone":"","socket":"s","translation":[0,0.5,0],"rotation":[0,0,0],"scale":[1,1,1],"hideMeshes":["hair"],
"masks":[{"material":"skin","texture":"m.png"}],"finish":"cloth","independentRig":true,"attachmentRule":"snap","tint":[1,0.5,4]},
{"id":"coat","asset":"coat.glb","slot":"body","enabled":true,"bone":"spine","hideMeshes":[],"masks":[]},{"id":"coat2","asset":"coat.glb","slot":"body","enabled":false,"bone":"","hideMeshes":[],"masks":[]}]})";
const char* const kValues[] = {"0", "1", "2", "-1", "0.0005", "101", "\"\"", "\"a\"", "\"hat\"", "\"t\"", "\"body\"", "\"keep_world\"", "null", "true", "false", "[]", "[1,1,1]", "[1,2]", "{}", "{\"name\":\"q\"}"};
void change(Json& j, Dice& dice) {
    if (j.isArray() && j.size() > 0 && dice.next(5) != 0) return change(j.at(dice.next(uint32_t(j.size()))), dice);
    if (j.isObject() && j.size() > 0) {
        const std::string key = j.members()[dice.next(uint32_t(j.members().size()))].first;
        if (dice.next(4) != 0 && (j[key].isArray() || j[key].isObject())) return change(j.member(key), dice);
        if (dice.next(12) == 0) {
            j.set("else", Json::string("x"));
            return;
        }
        j.set(key, Json::parse(kValues[dice.next(std::size(kValues))]));
        return;
    }
    j = Json::parse(kValues[dice.next(std::size(kValues))]);
}
// A pole of `rings` rings on joints one above another, with a second coarse level, a stiff part and a clip.
Model model(Dice& dice, uint32_t rings, uint32_t around) {
    Model m;
    const uint32_t bones = 6;
    for (uint32_t i = 0; i < bones; ++i) {
        Node n;
        n.name = "bone" + std::to_string(i), n.parent = int(i) - 1, n.t = {dice.share() * 0.1f, i ? 0.3f : 0.0f, 0};
        n.r = quat::axisAngle({0, 1, dice.share()}, dice.share() * 0.3f);
        m.nodes.push_back(n);
    }
    Node body, stone;
    body.name = "body", body.mesh = 0, body.skin = 0;
    stone.name = "stone", stone.parent = 3, stone.mesh = 2, stone.t = {0.2f, 0, 0}, stone.s = {1, 2, 1};
    m.nodes.push_back(body), m.nodes.push_back(stone);
    m.meshes.resize(3), m.materials.resize(1);
    for (int mesh = 0; mesh < 3; ++mesh) {
        Primitive p;
        p.firstVertex = uint32_t(m.vertices.size()), p.vertexCount = rings * around, p.firstIndex = uint32_t(m.indices.size());
        for (uint32_t r = 0; r < rings; ++r)
            for (uint32_t a = 0; a < around; ++a) {
                ModelVertex v;
                const float y = 1.6f * float(r) / float(rings), t = 6.28f * float(a) / float(around);
                v.pos = {0.2f * std::cos(t), y, 0.2f * std::sin(t)}, v.nrm = normalize(float3{std::cos(t), dice.share(), std::sin(t)}), v.tangent = {-std::sin(t), 0, std::cos(t), 1};
                const uint32_t j = std::min(uint32_t(y / 0.3f), bones - 2);
                const uint8_t w = uint8_t(dice.next(255));
                v.joints[0] = uint8_t(j), v.joints[1] = uint8_t(j + 1), v.weights[0] = uint8_t(255 - w), v.weights[1] = w, v.weights[2] = uint8_t(dice.next(2));
                m.vertices.push_back(v);
            }
        for (uint32_t r = 0; r + 1 < rings; ++r)
            for (uint32_t a = 0; a < around; ++a) {
                if (r == 1 && a < 2) continue; // some vertices of small poles stay without a triangle
                const uint32_t b = p.firstVertex + r * around + a, c = p.firstVertex + r * around + (a + 1) % around;
                for (const uint32_t i : {b, c, b + around, c, c + around, b + around}) m.indices.push_back(i);
            }
        p.indexCount = uint32_t(m.indices.size()) - p.firstIndex;
        if (mesh != 2) p.jointPalette = {0, 1, 2, 3, 4, 5};
        if (mesh == 0) {
            p.morphTargets = 2;
            for (uint32_t i = 0; i < p.vertexCount * 12; ++i) p.morphDeltas.push_back(dice.share() - 0.5f);
        }
        m.meshes[size_t(mesh)].primitives.push_back(p);
    }
    m.meshes[0].lods.push_back({});
    m.meshes[0].lods[0].mesh = 1;
    m.skins.resize(1);
    for (uint32_t i = 0; i < bones; ++i) m.skins[0].joints.push_back(int(i));
    m.skins[0].inverseBind.resize(bones);
    m.finalize();
    for (uint32_t i = 0; i < bones; ++i) m.skins[0].inverseBind[i] = m.bindWorld[i].inverse();
    AnimClip clip;
    for (int k = 0; k < 2; ++k) {
        AnimChannel c;
        c.node = 1 + int(dice.next(4)), c.path = AnimChannel::Translation, c.interp = k ? AnimChannel::CubicSpline : AnimChannel::Linear;
        c.times = {0, 1};
        for (int i = 0; i < (k ? 18 : 6); ++i) c.values.push_back(dice.share());
        clip.channels.push_back(c);
    }
    m.clips.push_back(clip);
    m.finalize();
    return m;
}
HumanAppearance look(Dice& dice) {
    HumanAppearance l;
    for (const char* key : {"body.height", "body.kneeLine", "body.shoulders", "body.waist", "body.hips", "body.legs"}) {
        HumanAppearance one = l;
        one.values[key] = 0.93f + 0.14f * dice.share();
        try {
            l = HumanAppearance::fromJson(one.toJson());
        } catch (const std::exception&) {
        }
    }
    return l;
}
} // namespace

int main(int argc, char**) {
    Dice dice;
    int good = 0, baked = 0;
    const Json recipe = Json::parse(kRecipe);
    for (int round = 0; round < 6000; ++round) {
        Json j = recipe;
        for (uint32_t n = dice.next(4); n > 0; --n) change(j, dice);
        try {
            validateHumanWardrobe(j);
            ++good;
        } catch (const std::exception& e) {
            add(e.what());
        }
    }
    for (int round = 0; round < 300; ++round) {
        Model m = model(dice, 4 + dice.next(6), 5 + dice.next(8));
        const auto l = look(dice);
        if (dice.next(20) == 0) m.vertices[0].weights[0] = m.vertices[0].weights[1] = m.vertices[0].weights[2] = 0;
        if (dice.next(20) == 0) m.meshes[1].primitives[0].firstVertex += 3;
        if (dice.next(20) == 0) m.skins[0].inverseBind[2].m[13] += 0.1f;
        try {
            bakeHumanBody(m, l);
            ++baked;
        } catch (const std::exception& e) {
            add(e.what());
            continue;
        }
        add(m.vertices), add(m.meshes[0].primitives[0].morphDeltas);
        for (const auto& n : m.nodes) add(&n.t, 12);
        for (const auto& b : m.skins[0].inverseBind) add(b.m, 64);
        for (const auto& c : m.clips[0].channels) add(c.values);
    }
    std::printf("wardrobe: %d of 6000 good, %d of 300 baked, %016llx\n", good, baked, (unsigned long long)hash);
    if (argc > 1) {
        const auto time = [](const char* name, int n, const std::function<void()>& f) {
            const auto from = std::chrono::steady_clock::now();
            for (int i = 0; i < n; ++i) f();
            std::printf("  %s %.1f us\n", name, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count() / n);
        };
        time("check of a recipe", 20000, [&] { validateHumanWardrobe(recipe); });
        const Model m = model(dice, 100, 200);
        const auto l = look(dice);
        time("copy of a body of 60000 vertices", 20, [&] { Model copy = m; });
        time("copy and its build", 20, [&] {
            Model copy = m;
            bakeHumanBody(copy, l);
        });
    }
    return hash == BY_ORDER(0x6050fdfb64622cb1ull, 0x411c3162d64ddef5ull) || argc > 1 ? 0 : 1;
}
