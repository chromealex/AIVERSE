// Changes to the triangles of a mesh (engine/fledge/MeshEdit.h). The recorded results are those of the C++ that it took
// the place of: a model must not change with the platform.
#include "engine/fledge/MeshEdit.h"
#include <bit>
#include <cstdio>
using namespace nemi::fledge;

static int failures = 0;
static void check(bool ok, const char* what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

struct Mesh {
    std::vector<EditPlace> places, normals;
    std::vector<uint32_t> indices;
    uint32_t add(float x, float y, float z) {
        places.push_back({x, y, z});
        normals.push_back({0, 1, 0});
        return uint32_t(places.size() - 1);
    }
};

// Open ground with steps, where every triangle has vertices of its own. The numbers have few bits, so that no compiler
// rounds them.
static Mesh steps() {
    const int n = 12;
    float height[n + 1][n + 1];
    uint32_t state = 5;
    for (auto& row : height)
        for (float& h : row) {
            state = state * 1664525u + 1013904223u;
            h = float(state >> 30) / 8;
        }
    Mesh m;
    const auto corner = [&](int x, int z) { m.indices.push_back(m.add(float(x) / 8, height[z][x], float(z) / 8)); };
    for (int z = 0; z < n; ++z)
        for (int x = 0; x < n; ++x) {
            corner(x, z), corner(x, z + 1), corner(x + 1, z);
            corner(x + 1, z), corner(x, z + 1), corner(x + 1, z + 1);
        }
    return m;
}

struct Hash {
    uint32_t value = 2166136261u;
    void add(uint32_t v) { value = (value ^ v) * 16777619u; }
    void add(EditPlace p) {
        for (float f : {p.x, p.y, p.z}) add(std::bit_cast<uint32_t>(f));
    }
};

static void recorded(const char* what, const EditedMesh& m, size_t vertices, size_t indices, uint32_t wanted) {
    Hash h;
    for (uint32_t i : m.indices) h.add(i);
    for (const auto& v : m.vertices) h.add(v.position), h.add(v.normal);
    const bool same = m.failure.empty() && m.vertices.size() == vertices && m.indices.size() == indices && h.value == wanted;
    if (!same)
        std::fprintf(stderr, "%s: %zu vertices, %zu indices, 0x%08x %s\n", what, m.vertices.size(), m.indices.size(), h.value, m.failure.c_str());
    check(same, what);
}

static void welds(const Mesh& m) {
    const auto fine = weldMesh(m.places, m.indices, 1e-5f);
    check(fine.kept.size() == 169 && fine.indices.size() == m.indices.size(), "the vertices of a place are joined");
    for (size_t i = 0; i < fine.indices.size(); ++i) {
        const auto a = m.places[fine.kept[fine.indices[i]]], b = m.places[m.indices[i]];
        if (a.x != b.x || a.y != b.y || a.z != b.z) return check(false, "no corner moves");
    }
    const auto coarse = weldMesh(m.places, m.indices, .5f);
    check(coarse.kept.size() < 169 && coarse.indices.size() < m.indices.size() && coarse.indices.size() % 3 == 0, "a wide step removes triangles");
    check(weldMesh(m.places, m.indices, 100).indices.empty(), "all in one cell");
    check(weldMesh({}, {}, 1).kept.empty(), "an empty mesh");
}

static void neighbours() {
    // Two triangles with an edge in common; the fourth vertex is there twice, the last in no triangle.
    Mesh m;
    for (auto [x, z] : {std::pair{0.f, 0.f}, {0.f, 1.f}, {1.f, 0.f}, {1.f, 1.f}, {1.f, 1.f}, {5.f, 5.f}}) m.add(x, 0, z);
    m.indices = {0, 1, 2, 2, 1, 4, 3, 4, 0}; // the third is flat: two corners are one point
    const auto net = connectMesh(m.places, m.indices);
    check(net.first == std::vector<uint32_t>{0, 1, 2, 3, 5} && net.point == std::vector<uint32_t>{0, 1, 2, 3, 3, 4}, "points");
    check(net.offsets == std::vector<uint32_t>{0, 2, 5, 8, 10, 10} && net.neighbors == std::vector<uint32_t>{1, 2, 0, 2, 3, 0, 1, 3, 1, 2}, "neighbours");
    check(net.border == std::vector<uint8_t>{1, 1, 1, 1, 0}, "border");
    for (const auto& n : net.normals) check(n.x == 0 && n.y == 1 && n.z == 0, "normals");
}

static void edits(const Mesh& m) {
    recorded("solidify", solidifyMesh(m.places, m.normals, m.indices, .25f), 2016, 2016, 0x0f4c6189);
    FaceChoice up{{0, 1, 0}, .8f, 1, 0, {}, {}}, part{{}, 0, 0, 1, {.25f, -1, .25f}, {1, 1, 1}};
    const auto steep = chooseFaces(m.places, m.indices, up), middle = chooseFaces(m.places, m.indices, part);
    recorded("each region along its normal", extrudeFaces(m.places, m.normals, m.indices, steep, {{}, .25f, 1, 0}), 1098, 1098, 0xad5e8a82);
    recorded("all in one direction", extrudeFaces(m.places, m.normals, m.indices, steep, {{1, 0, 0}, -.5f, .5f, 1}), 1098, 1098, 0x0a5de2b5);
    recorded("inset of one region", extrudeFaces(m.places, m.normals, m.indices, middle, {{}, 0, .5f, 0}), 1008, 1008, 0xa1a8d1df);
}

static void refuses() {
    Mesh m;
    for (int i = 0; i < 90000; ++i) {
        const float x = float(i);
        for (uint32_t v : {m.add(x, 0, 0), m.add(x, 0, .5f), m.add(x + .5f, 0, 0)}) m.indices.push_back(v);
    }
    check(solidifyMesh(m.places, m.normals, m.indices, .1f).failure == "solidify exceeds the geometry budget", "too much to give back");
}

int main() {
    const Mesh m = steps();
    welds(m);
    neighbours();
    edits(m);
    refuses();
    if (!failures) std::puts("mesh_edit: OK");
    return failures != 0;
}
