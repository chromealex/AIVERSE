// Which vertex of a skinned mesh an author points at (engine/fledge/skin_pick.fdg, near_surface.fdg behind engine/character/vivid/SculptPick.cpp).
// The digest is that of the C++ before. Prints times with an argument.
#include "engine/character/vivid/SculptGpuPickContract.h"
#include "engine/character/vivid/SculptPickBvh.h"
#include "engine/character/vivid/SculptSkinningPlan.h"
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include <chrono>
#include <cstdio>

using namespace nemi;
using namespace nemi::vivid;
namespace {
int failed = 0;
void check(bool good, const char* what) {
    if (!good) { std::printf("FAILED %s\n", what); ++failed; }
}
struct Digest {
    uint64_t h = kFnv64Offset;
    void add(const void* data, size_t bytes) { h = fnv1a64(static_cast<const uint8_t*>(data), bytes, h); }
    void add(const SculptPick& p) {
        h = fnv1a64Le(h, p.hit ? 1 : 0);
        if (!p.hit) return;
        h = fnv1a64Le(h, p.vertex);
        add(&p.worldPosition, sizeof p.worldPosition);
        add(&p.rayDistance, sizeof p.rayDistance);
    }
};
float number(Random& r, float most) { return (float(r.below(200001)) / 100000.0f - 1.0f) * most; }

// A bumpy sheet in two parts with other palettes, held by six joints; the mesh 1 is stiff.
render::Model sheet(Random& r, uint32_t w, uint32_t h) {
    render::Model m;
    const uint32_t half = h / 2;
    for (uint32_t part = 0; part < 2; ++part)
        for (uint32_t y = 0; y <= half; ++y)
            for (uint32_t x = 0; x < w; ++x) {
                const float u = float(x) / float(w - 1) - 0.5f, v = float(y + part * half) / float(half * 2) - 0.5f;
                render::ModelVertex p;
                p.pos = {u, v, u * u * 0.8f - v * v * 0.5f + 0.02f * float((x * 7 + y * 3) % 5)};
                const uint32_t a = 1 + r.below(200), b = r.below(256 - a);
                p.weights[0] = uint8_t(a), p.weights[1] = uint8_t(b), p.weights[3] = uint8_t(255 - a - b);
                p.joints[0] = uint8_t(r.below(4)), p.joints[1] = uint8_t(r.below(4)), p.joints[3] = uint8_t(r.below(4));
                m.vertices.push_back(p);
            }
    m.meshes.resize(2);
    for (uint32_t part = 0; part < 2; ++part) {
        render::Primitive p;
        p.firstIndex = uint32_t(m.indices.size());
        p.jointPalette = part ? std::vector<uint16_t>{5, 1, 3, 4} : std::vector<uint16_t>{0, 1, 2, 3};
        for (uint32_t y = 0; y < half; ++y)
            for (uint32_t x = 0; x + 1 < w; ++x) {
                const uint32_t a = (part * (half + 1) + y) * w + x, b = a + 1, c = a + w, d = c + 1;
                for (uint32_t i : {a, b, c, b, d, c}) m.indices.push_back(i);
            }
        p.indexCount = uint32_t(m.indices.size()) - p.firstIndex;
        m.meshes[0].primitives.push_back(p);
        p.jointPalette.clear();
        m.meshes[1].primitives.push_back(p);
    }
    m.nodes.resize(8);
    m.nodes[0].mesh = 0, m.nodes[0].skin = 0, m.nodes[7].mesh = 1;
    m.skins.resize(1);
    for (int j = 1; j < 7; ++j) {
        m.skins[0].joints.push_back(j);
        m.skins[0].inverseBind.push_back(render::mat4::translate({number(r, 0.3f), 0.1f, 0}));
    }
    return m;
}
std::vector<render::mat4> pose(Random& r, size_t nodes) {
    std::vector<render::mat4> out;
    for (size_t i = 0; i < nodes; ++i) {
        const float x = number(r, 0.1f), a = number(r, 0.4f);
        out.push_back(render::mat4::translate({x, 0.05f, -0.1f}) * render::mat4::rotateY(a));
    }
    return out;
}
uint64_t digest() {
    Digest d;
    Random r(23);
    const auto model = sheet(r, 41, 36);
    std::vector<uint32_t> authored;
    for (uint32_t i = 0; i < model.vertices.size(); ++i) authored.push_back(i % 97 == 5 ? UINT32_MAX : i / 2);
    SculptSkinningPlan plan;
    SculptPickBvh tree;
    check(plan.build(model, 0) && tree.build(model, 0), "build");
    SkinnedWeightSurface surface, staging, plain, stiff;
    int hits = 0;
    for (int k = 0; k < 5; ++k) {
        const auto world = pose(r, model.nodes.size());
        std::vector<render::float3> bent;
        for (const auto& v : model.vertices) bent.push_back(v.pos * (1.0f + number(r, 0.01f)));
        check(plan.evaluate(model, world, bent, surface, staging) && tree.refit(surface), "pose");
        d.add(surface.world.data(), surface.world.size() * sizeof(render::float3));
        check(prepareSkinnedWeightSurface(model, 0, world, plain, bent) && prepareSkinnedWeightSurface(model, 1, world, stiff), "surface");
        for (size_t i = 0; i < plain.world.size(); ++i) check(render::length(plain.world[i] - surface.world[i]) < 1e-6f, "both ways the same");
        d.add(stiff.world.data(), stiff.world.size() * sizeof(render::float3));
        for (int i = 0; i < 150; ++i) {
            const float x = number(r, 0.6f), y = number(r, 0.6f), dx = number(r, 0.3f), dy = number(r, 0.3f);
            const render::float3 from{x, y, -3}, way{dx, dy, 2};
            const size_t many = i % 3 ? model.vertices.size() : 700;
            const auto ids = i % 2 ? std::span<const uint32_t>(authored) : std::span<const uint32_t>();
            const auto a = tree.pick(surface, from, way, many, ids), b = pickSkinnedWeightVertex(model, surface, from, way, many, ids);
            check(a.hit == b.hit && a.vertex == b.vertex && a.rayDistance == b.rayDistance, "tree and list");
            hits += a.hit;
            d.add(a);
            d.add(pickSculptVertex(model, 1, world, from, way, model.vertices.size()));
            d.add(resolveSculptGpuTriangle(model, surface, uint32_t(i * 13), from, way, many, ids));
        }
    }
    check(hits > 200, "hits");
    return d.h;
}
template <class F> double fastest(F&& f) {
    double best = 1e9;
    for (int i = 0; i < 9; ++i) {
        const auto start = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count());
    }
    return best;
}
void times() {
    Random r(3);
    const auto model = sheet(r, 300, 200);
    const auto world = pose(r, model.nodes.size());
    SculptSkinningPlan plan;
    SculptPickBvh tree;
    SkinnedWeightSurface surface, staging;
    std::printf("plan %.0f us\n", fastest([&] { plan.build(model, 0); }));
    std::printf("tree %.0f us\n", fastest([&] { tree.build(model, 0); }));
    std::printf("pose %.0f us\n", fastest([&] { plan.evaluate(model, world, {}, surface, staging); }));
    std::printf("refit %.0f us\n", fastest([&] { tree.refit(surface); }));
    std::printf("1000 picks %.0f us\n", fastest([&] {
        for (int i = 0; i < 1000; ++i) tree.pick(surface, {float(i % 40) / 50 - 0.4f, float(i / 40) / 32 - 0.4f, -3}, {0.02f, 0.01f, 1}, model.vertices.size());
    }));
    std::printf("list %.0f us\n", fastest([&] { pickSkinnedWeightVertex(model, surface, {0.1f, 0.1f, -3}, {0.02f, 0.01f, 1}); }));
    std::printf("stiff %.0f us\n", fastest([&] { pickSculptVertex(model, 1, world, {0.1f, 0.1f, -3}, {0.02f, 0.01f, 1}, model.vertices.size()); }));
}
} // namespace

int main(int argc, char**) {
    const uint64_t a = digest();
    std::printf("0x%016llx\n", (unsigned long long)a);
    if (argc > 1) times();
    return failed != 0;
}
