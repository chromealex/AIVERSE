// Weights of the joints of a mesh for authors (engine/fledge/skin_weights.fdg behind engine/character/vivid/SkinWeights.cpp): seams, set and painted
// weights, weights for a coarser mesh. The digest is that of the C++ before. Prints times with an argument.
#include "engine/character/vivid/SkinSeamAnalysis.h"
#include "engine/character/vivid/SkinWeightAuthoring.h"
#include "engine/character/vivid/SkinWeightLodTransfer.h"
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
    void add(uint64_t x) { h = fnv1a64Le(h, x); }
    void add(const render::Model& m) {
        for (const auto& v : m.vertices) h = fnv1a64(v.joints, 4, h), h = fnv1a64(v.weights, 4, h);
    }
    void add(const SkinWeightAuthoring& a) {
        for (const auto& [id, edit] : a.edits()) {
            add(id);
            h = fnv1a64(edit.joint, h);
            uint32_t bits;
            std::memcpy(&bits, &edit.weight, 4);
            add(bits);
        }
    }
    void add(const std::vector<SkinSeamConflict>& all) {
        for (const auto& c : all) add(c.vertex), add(c.firstMesh), add(c.firstPrimitive), add(c.otherMesh), add(c.otherPrimitive);
    }
};
float number(Random& r, float most) { return (float(r.below(200001)) / 100000.0f - 1.0f) * most; }

void grid(render::Model& m, Random& r, uint32_t w, uint32_t h, size_t mesh, bool torn) {
    const uint32_t base = uint32_t(m.vertices.size());
    for (uint32_t y = 0; y < h; ++y)
        for (uint32_t x = 0; x < w; ++x) {
            const float u = float(x) / float(w - 1) - 0.5f, v = float(y) / float(h - 1) - 0.5f;
            render::ModelVertex p;
            p.pos = {u, v, u * u * 0.8f - v * v * 0.5f};
            const uint32_t a = 1 + r.below(200), b = r.below(256 - a), c = r.below(256 - a - b);
            const uint32_t all[4] = {a, b, c, 255 - a - b - c};
            for (int i = 0; i < 4; ++i) p.weights[i] = uint8_t(all[i]), p.joints[i] = uint8_t((r.below(2) + uint32_t(i) * 2) % 6);
            m.vertices.push_back(p);
        }
    for (uint32_t part = 0; part < 2; ++part) {
        render::Primitive p;
        p.firstIndex = uint32_t(m.indices.size());
        p.jointPalette = part && torn ? std::vector<uint16_t>{0, 1, 2, 3, 5, 4, 6} : std::vector<uint16_t>{0, 1, 2, 3, 4, 5, 6};
        for (uint32_t y = part * (h / 2); y + 1 < (part ? h : h / 2 + 1); ++y)
            for (uint32_t x = 0; x + 1 < w; ++x) {
                const uint32_t a = base + y * w + x, b = a + 1, c = a + w, d = c + 1;
                for (uint32_t i : {a, b, c, b, d, c}) m.indices.push_back(i);
            }
        p.indexCount = uint32_t(m.indices.size()) - p.firstIndex;
        m.meshes[mesh].primitives.push_back(p);
    }
}
render::Model model(Random& r, uint32_t w, uint32_t h) {
    render::Model m;
    m.meshes.resize(3);
    grid(m, r, w, h, 0, false);
    grid(m, r, w / 2, h / 2, 1, false);
    grid(m, r, 9, 9, 2, true);
    m.nodes.resize(12);
    m.skins.resize(2);
    for (int i = 0; i < 3; ++i) m.nodes[size_t(i)].mesh = i, m.nodes[size_t(i)].skin = i == 1;
    for (int j = 0; j < 7; ++j) {
        m.nodes[size_t(4 + j)].name = "bone" + std::to_string(j);
        m.skins[0].joints.push_back(4 + j), m.skins[1].joints.push_back(10 - j);
    }
    return m;
}
MorphLodMapping mapping(const render::Model& m, Random& r, std::vector<uint32_t>& indices) {
    MorphLodMapping out;
    const auto& last = m.meshes[0].primitives[1];
    indices.assign(m.indices.begin(), m.indices.begin() + last.firstIndex + last.indexCount);
    std::vector<render::float3> places;
    const auto& target = m.meshes[1].primitives;
    const uint32_t first = m.indices[target[0].firstIndex], end = m.indices[target[1].firstIndex + target[1].indexCount - 2] + 1;
    for (uint32_t i = 0; i < first; ++i) places.push_back(m.vertices[i].pos);
    out.sourceVertices = uint32_t(places.size());
    out.sourceTriangles = uint32_t(indices.size() / 3);
    out.sourceFingerprint = MorphLodMapping::fingerprint(places, indices);
    for (uint32_t i = first; i < end; ++i) {
        const float a = float(r.below(101)) / 100, b = (1 - a) * float(r.below(101)) / 100;
        out.samples.push_back({r.below(out.sourceTriangles), {a, b, 1 - a - b}, 0});
        out.targetVertexIds.push_back(i);
    }
    return out;
}
uint64_t digest() {
    Digest d;
    Random r(31);
    auto m = model(r, 30, 24);
    d.add(SkinSeamAnalysis::detect(m));
    check(SkinSeamAnalysis::detect(m).size() == 9, "seams");
    SkinWeightAuthoring edits;
    for (int i = 0; i < 60; ++i) {
        const auto centre = r.below(30 * 24);
        const std::string joint = "bone" + std::to_string(r.below(7));
        const float target = float(r.below(101)) / 100, radius = 0.03f + float(r.below(100)) / 500, strength = float(1 + r.below(100)) / 100;
        check(edits.brush(m, 0, centre, joint, target, radius, strength, i % 2 == 0), "brush");
        check(edits.set(r.below(30 * 24), joint, 0.3f), "set");
        const float at = SkinWeightAuthoring::weightAt(m, 0, centre, joint);
        d.add(uint64_t(at * 1000));
        d.add(edits);
        if (i % 9 == 0) check(edits.undo(), "undo");
    }
    check(!edits.brush(m, 0, 30 * 24 + 1, "bone1", 1, 0.1f, 1) && !edits.brush(m, 0, 5, "nobody", 1, 0.1f, 1) && !edits.brush(m, 2, 30 * 24 + 15 * 12 + 40, "bone1", 1, 0.4f, 1), "refused");
    const auto done = edits.apply(m);
    d.add(done.verticesChanged), d.add(done.primitivesValidated);
    d.add(m);
    std::vector<uint32_t> indices;
    const auto map = mapping(m, r, indices);
    check(SkinWeightLodTransfer::apply(m, 0, 1, map, indices).transferred == map.samples.size(), "transfer");
    d.add(m);
    SkinWeightAuthoring wrong;
    wrong.set(30 * 24 + 15 * 12 + 40, "bone1", 1); // on the seam
    bool thrown = false;
    try { (void)wrong.apply(m); }
    catch (const std::invalid_argument&) { thrown = true; }
    check(thrown, "a torn vertex");
    return d.h;
}
template <class F> double fastest(F&& f) {
    double best = 1e9;
    for (int i = 0; i < 5; ++i) {
        const auto start = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count());
    }
    return best;
}
void times() {
    Random r(3);
    auto m = model(r, 160, 120);
    std::printf("seams %.0f us\n", fastest([&] { (void)SkinSeamAnalysis::detect(m); }));
    SkinWeightAuthoring edits;
    std::printf("brush %.0f us\n", fastest([&] { edits.brush(m, 0, 160 * 60 + 80, "bone1", 0.7f, 0.1f, 0.5f); }));
    std::printf("apply %.0f us\n", fastest([&] { edits.apply(m); }));
    std::vector<uint32_t> indices;
    const auto map = mapping(m, r, indices);
    std::printf("transfer %.0f us\n", fastest([&] { SkinWeightLodTransfer::apply(m, 0, 1, map, indices); }));
}
} // namespace

int main(int argc, char**) {
    const uint64_t a = digest();
    std::printf("0x%016llx\n", (unsigned long long)a);
    if (argc > 1) times();
    return failed != 0;
}
