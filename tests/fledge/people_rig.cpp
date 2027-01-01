// The joints of a person (people_rig.fdg): jaw and eyes over a pose, moved bones and skins tied again, to the bit as the C++ did it before.
#include "by_order.h"
#include "engine/character/vivid/BindPoseRebind.h"
#include "engine/character/vivid/HumanRig.h"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <functional>
#include <string>

using namespace nemi;
using namespace nemi::vivid;
namespace {
struct Dice {
    uint64_t s = 9;
    uint32_t next(uint32_t n) {
        s = s * 6364136223846793005ull + 1442695040888963407ull;
        return uint32_t(s >> 33) % n;
    }
    float share() { return float(next(1u << 20)) / float((1u << 20) - 1); }
    float around(float x) { return (share() * 2 - 1) * x; }
};
uint64_t hash = 14695981039346656037ull;
void add(const void* data, size_t n) {
    for (size_t i = 0; i < n; ++i) hash = (hash ^ static_cast<const unsigned char*>(data)[i]) * 1099511628211ull;
}
void add(const std::vector<render::mat4>& list) {
    for (const auto& m : list)
        for (const float x : m.m) {
            const float y = x == 0 ? 0.0f : x;
            add(&y, 4);
        }
}
void add(int x) { add(&x, sizeof x); }

render::Model model(Dice& dice, size_t nodes) {
    render::Model m;
    m.nodes.resize(nodes);
    for (size_t i = 0; i < nodes; ++i) {
        auto& n = m.nodes[i];
        n.name = "n" + std::to_string(i);
        n.parent = i == 0 ? -1 : int(i < 3 ? i - 1 : dice.next(uint32_t(i)));
        const render::float3 axis = render::normalize({dice.around(1), dice.around(1), dice.around(1) + 0.01f});
        n.r = render::quat::axisAngle(axis, dice.around(2)), n.t = {dice.around(1), dice.around(1), dice.around(1)};
        n.s = {0.5f + dice.share(), 0.5f + dice.share(), 0.5f + dice.share()};
    }
    m.skins.resize(2);
    m.meshes.resize(2);
    for (int s = 0; s < 2; ++s) {
        for (int j = 0; j < 9; ++j) {
            m.skins[size_t(s)].joints.push_back(int(dice.next(uint32_t(nodes))));
            m.skins[size_t(s)].inverseBind.push_back(render::mat4::trs({dice.around(1), dice.around(1), 0}, render::quat::axisAngle({0, 1, 0}, dice.around(1)), {1, 1.5f, 1}));
        }
        render::Primitive p;
        p.jointPalette = {4, 2, 0, 8, 7, 6};
        p.firstIndex = uint32_t(m.indices.size());
        for (int i = 0; i < 60; ++i) m.indices.push_back(dice.next(40));
        p.indexCount = 60;
        m.meshes[size_t(s)].primitives.push_back(p);
        m.nodes[size_t(s)].mesh = s, m.nodes[size_t(s)].skin = s;
    }
    m.vertices.resize(40);
    for (auto& v : m.vertices)
        for (int k = 0; k < 4; ++k) v.joints[k] = uint8_t(dice.next(6)), v.weights[k] = uint8_t(k == 0 ? 90 : dice.next(2) * 55);
    return m;
}
} // namespace

int main(int argc, char**) {
    Dice dice;
    int good = 0;
    for (int round = 0; round < 1500; ++round) {
        const size_t nodes = 5 + dice.next(40);
        render::Model m = model(dice, nodes);
        std::vector<render::mat4> world(nodes), out(nodes);
        for (size_t i = 0; i < nodes; ++i) {
            const auto& n = m.nodes[i];
            world[i] = render::mat4::trs(n.t, n.r, n.s);
            if (n.parent >= 0) world[i] = world[size_t(n.parent)] * world[i];
        }
        if (dice.next(20) == 0) world[dice.next(uint32_t(nodes))].m[dice.next(16)] = std::numeric_limits<float>::infinity();
        HumanRigDNA dna;
        const auto name = [&] { return "n" + std::to_string(dice.next(uint32_t(nodes + 3))); };
        dna.rootBone = "n0", dna.headBone = dice.next(9) ? "n1" : name(), dna.jawBone = name(), dna.leftEyeBone = name(), dna.rightEyeBone = name();
        try {
            const auto rig = HumanRigBinding::compile(m, dna);
            FaceFrame face;
            for (float& x : face.values) x = dice.next(3) ? dice.share() : 0;
            if (dice.next(30) == 0) face.values[dice.next(52)] = 1.5f;
            const bool ok = rig.compose(world, out, face, dice.next(5) ? dice.share() : 1);
            add(ok), good += ok;
            if (ok) add(out);
        } catch (const std::invalid_argument&) {
            add(-1);
        }
        RigAuthoring edits;
        for (uint32_t n = dice.next(5); n > 0; --n) add(edits.setTranslation(dice.next(30) ? "n" + std::to_string(dice.next(uint32_t(nodes))) : "other", {dice.around(1), dice.around(1), dice.around(1)}));
        const bool moved = edits.apply(m, world, out);
        add(moved);
        if (moved) add(out);
        switch (dice.next(12)) {
            case 0: m.nodes[2].parent = int(dice.next(uint32_t(nodes + 2))); break;
            case 1: m.nodes[dice.next(uint32_t(nodes))].s.y = 0; break;
            case 2: m.skins[1].joints[3] = -1; break;
            case 3: std::memset(m.vertices[dice.next(40)].weights, 0, 4); break;
            case 4: m.indices[dice.next(120)] = 40; break;
            case 5: m.vertices[dice.next(40)].joints[0] = 7; break;
            default: break;
        }
        try {
            const auto stats = BindPoseRebind::apply(m, edits);
            add(int(stats.editedNodes)), add(int(stats.reboundSkins)), add(int(stats.influencedVertices));
            add(m.bindWorld);
            for (const auto& skin : m.skins) add(skin.inverseBind);
            ++good;
        } catch (const std::invalid_argument&) {
            add(-2);
        }
        for (const auto& n : m.nodes) add(&n.t, sizeof n.t);
    }
    std::printf("people_rig: %d good, %016llx\n", good, (unsigned long long)hash);
    if (argc > 1) {
        const auto time = [](const char* name, int n, const std::function<void()>& f) {
            const auto from = std::chrono::steady_clock::now();
            for (int i = 0; i < n; ++i) f();
            std::printf("  %s %.2f us\n", name, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count() / n);
        };
        const render::Model m = model(dice, 300);
        std::vector<render::mat4> world(300), out(300);
        for (size_t i = 0; i < 300; ++i) world[i] = render::mat4::trs(m.nodes[i].t, m.nodes[i].r, {1, 1, 1});
        HumanRigDNA dna;
        dna.rootBone = "n0", dna.headBone = "n1", dna.jawBone = "n2", dna.leftEyeBone = "a", dna.rightEyeBone = "b";
        const auto rig = HumanRigBinding::compile(m, dna);
        FaceFrame face;
        face.values.fill(0.25f);
        RigAuthoring edits;
        edits.setTranslation("n1", {0.1f, 0, 0}), edits.setTranslation("n40", {0.1f, 0, 0});
        time("a face over 300 nodes", 20000, [&] { (void)rig.compose(world, out, face); });
        time("two moved bones", 20000, [&] { (void)edits.apply(m, world, out); });
        time("a skeleton with 300 nodes tied again", 2000, [&] { auto n = m; (void)BindPoseRebind::apply(n, edits); });
    }
    return hash == BY_ORDER(0xc82d172ea65494deull, 0x35779bf010db1688ull) || argc > 1 ? 0 : 1;
}
