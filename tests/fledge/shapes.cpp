// Plain shapes, changes to all vertices and fits (engine/fledge/Shapes.h). The recorded results are those of the C++ that
// it took the place of: a model must not change with the platform. What needs a sine is compared by its size.
#include "engine/fledge/Shapes.h"
#include <bit>
#include <cmath>
#include <cstdio>
using namespace nemi::fledge;

static int failures = 0;
static void check(bool ok, const char* what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

struct Hash {
    uint32_t value = 2166136261u;
    void add(uint32_t v) {
        value = (value ^ v) * 16777619u;
        value ^= value >> 15; // else two other signs cancel out
    }
    void add(float f) { add(std::bit_cast<uint32_t>(f)); }
    void add(EditPlace p) { add(p.x), add(p.y), add(p.z); }
};

static void recorded(const char* what, uint32_t value, uint32_t wanted) {
    if (value != wanted) std::fprintf(stderr, "%s: 0x%08x\n", what, value);
    check(value == wanted, what);
}

static uint32_t hashOf(const SurfaceMesh& m) {
    Hash h;
    for (uint32_t i : m.indices) h.add(i);
    for (const auto& v : m.vertices) h.add(v.position), h.add(v.normal), h.add(v.u), h.add(v.v);
    return h.value;
}

static uint32_t hashOf(const std::vector<FullVertex>& vertices, const std::vector<uint32_t>& indices) {
    Hash h;
    for (uint32_t i : indices) h.add(i);
    for (const auto& v : vertices) {
        h.add(v.position), h.add(v.normal), h.add(v.u), h.add(v.v);
        for (float f : v.tangent) h.add(f);
        h.add(v.color), h.add(v.joints), h.add(v.weights);
    }
    return h.value;
}

static std::vector<EditPlace> corners(const SurfaceMesh& m) {
    std::vector<EditPlace> out;
    for (uint32_t i : m.indices) out.push_back(m.vertices[i].position);
    return out;
}

static std::vector<EditPlace> places(const SurfaceMesh& m) {
    std::vector<EditPlace> out;
    for (const auto& v : m.vertices) out.push_back(v.position);
    return out;
}

static std::vector<FullVertex> full(const SurfaceMesh& m) {
    std::vector<FullVertex> out;
    for (const auto& v : m.vertices) out.push_back({v.position, v.normal, v.u, v.v, {1, 0, 0, 1}, uint32_t(out.size()), 7, 9});
    return out;
}

static bool near(double a, double b, double by) {
    return std::abs(a - b) <= by;
}

static void shapes() {
    const auto box = makeBox({1, 2, 3}, 0, 1);
    check(box.vertices.size() == 36 && box.failure.empty() && near(volumeOf(corners(box)), 6, 1e-5), "a box");
    recorded("a box", hashOf(box), 0x1e9f0c7a);
    recorded("a box with round edges", hashOf(makeBox({1, 2, 3}, .25f, 4)), 0xca8ffde2);
    check(near(volumeOf(corners(makeBall(1, 64, 128))), 4.18879, .02), "a ball");
    check(near(volumeOf(corners(makeDrum(1, 1, 2, 128))), 6.28319, .01), "a cylinder");
    check(near(volumeOf(corners(makeDrum(1, 0, 3, 128))), 3.14159, .01), "a cone");
    const auto fine = divideMesh(places(box), box.indices, 2);
    check(fine.indices.size() == 36 * 16 && near(volumeOf(corners(fine)), 6, 1e-4), "a box in small triangles");
    recorded("a box in small triangles", hashOf(fine), 0xb602fa1a);
    const auto large = makeBall(1, 100, 128);
    check(divideMesh(places(large), large.indices, 2).failure == "geometry budget exceeded", "too many vertices");
    std::vector<uint32_t> many(375003);
    for (size_t i = 0; i < many.size(); ++i) many[i] = uint32_t(i % 3);
    check(divideMesh(places(box), many, 1).failure == "subdivision budget exceeded", "too many triangles");
}

static void rounded() {
    const auto box = makeBox({1, 2, 3}, 0, 1);
    const auto cut = chamferMesh(places(box), box.indices, .125f);
    check(cut.failure.empty() && volumeOf(corners(cut)) < 6 && volumeOf(corners(cut)) > 5, "a box without its edges");
    recorded("a box without its edges", hashOf(cut), 0x4c5dc13d);
    check(chamferMesh(places(box), box.indices, 9).failure == "bevel amount removes the entire mesh", "too deep");
    check(chamferMesh(places(box), std::span(box.indices).first(33), .1f).failure == "bevel requires closed manifold topology", "an open box");

    const auto soft = subdivideMesh(places(box), box.indices, 2);
    check(soft.failure.empty() && soft.indices.size() == 36 * 16 && soft.vertices.size() == 98, "a soft box");
    Hash h;
    for (uint32_t i : soft.indices) h.add(i);
    for (const auto& v : soft.vertices) h.add(v.position), h.add(uint32_t(v.source));
    recorded("a soft box", h.value, 0x15840d04);
    std::vector<uint32_t> thrice(box.indices);
    thrice.insert(thrice.end(), box.indices.begin(), box.indices.begin() + 3);
    check(subdivideMesh(places(box), thrice, 1).failure == "subdivision requires manifold edges", "a triangle too many");
}

static void changes() {
    const auto box = makeBox({1, 2, 3}, .25f, 2);
    const size_t vertices = box.vertices.size(), indices = box.indices.size();
    for (int32_t mirror = 0; mirror < 4; ++mirror) {
        const size_t times = mirror ? 2 : 4;
        auto v = full(box);
        auto i = box.indices;
        v.resize(vertices * times), i.resize(indices * times);
        repeatMesh(v, i, vertices, indices, {{1.5f, 0, -.5f}, mirror});
        const uint32_t wanted[4] = {0x63c62e0d, 0xabec8954, 0xe4f23891, 0x357d0d9d};
        recorded(mirror ? "a mirrored box" : "four boxes", hashOf(v, i), wanted[mirror]);
    }
    auto v = full(box);
    moveMesh(v, {.5f, 1, 2}, {0, 0, 0}, {2, 1, .5f});
    recorded("a box with another size", hashOf(v, box.indices), 0x586dd347);
    moveMesh(v, {0, 0, 0}, {0, 0, 1.5707963f}, {1, 1, 1});
    check(near(v[0].position.y, box.vertices[0].position.x * 2 + .5, 1e-5), "a turn from x to y");
    shadeMesh(v, box.indices);
    check(near(v[0].normal.x * v[0].normal.x + v[0].normal.y * v[0].normal.y + v[0].normal.z * v[0].normal.z, 1, 1e-5), "normals of length 1");

    v = full(box);
    projectMesh(v, Projection::Box, 2);
    recorded("texture places from the sides", hashOf(v, box.indices), 0x35c9f415);
    projectMesh(v, Projection::Plane, .5f);
    check(v[5].u == v[5].position.x * .5f && v[5].v == v[5].position.z * .5f, "texture places from above");
    projectMesh(v, Projection::Round, 1);
    check(v[5].u >= 0 && v[5].u <= 1 && v[5].v == v[5].position.y, "texture places around");
    std::vector<FullVertex> sheet(indices);
    atlasMesh(v, box.indices, .125f, sheet);
    recorded("a square for every triangle", hashOf(sheet, {}), 0x621d5395);

    const auto few = coarsenMesh(places(box), box.indices, .5f);
    Hash h;
    for (uint32_t i : few.indices) h.add(i);
    for (uint32_t i : few.kept) h.add(i);
    recorded("fewer triangles", h.value, 0xbc4db183);
}

static void fits() {
    const EditPlace axes[3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    const auto fit = [&](const SurfaceMesh& m) { return fitShape(corners(m), axes); };
    const auto box = fit(makeBox({1, 2, 3}, 0, 1));
    check(box.kind == FitShape::Box && near(box.volume, 6, 1e-5) && box.w == 1, "a box fits a box");
    check(fit(makeBall(1, 32, 32)).kind == FitShape::Ball, "a ball fits a ball");
    const auto stick = fit(makeDrum(.1f, .1f, 4, 64));
    check(stick.kind == FitShape::Capsule && near(stick.radius, .1, 1e-4), "a capsule fits a stick");
    const auto one = fitShape(std::vector<EditPlace>{{1, 2, 3}}, axes);
    check(one.kind == FitShape::Ball && one.radius == .01f && one.at.y == 2, "one point gets a small ball");
}

int main() {
    shapes();
    rounded();
    changes();
    fits();
    if (!failures) std::puts("shapes: OK");
    return failures != 0;
}
