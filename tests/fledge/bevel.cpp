// Strips for sharp edges (engine/fledge/Bevel.h) and half of a body (cutHalf of engine/fledge/Solids.h). The recorded
// results are those of the C++ that they took the place of: a model must not change with the platform.
#include "engine/fledge/Bevel.h"
#include "engine/fledge/Solids.h"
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

struct Mesh {
    std::vector<BevelPlace> places;
    std::vector<float> uv;
    std::vector<uint32_t> indices;
    uint32_t add(float x, float y, float z) {
        places.push_back({x, y, z});
        uv.insert(uv.end(), {x + y, z - y});
        return uint32_t(places.size() - 1);
    }
};

// The numbers of both meshes have few bits, so that no compiler rounds them.
static Mesh box() {
    Mesh m;
    for (int i = 0; i < 8; ++i) m.add(i & 1 ? .5f : -.5f, i & 2 ? .5f : -.5f, i & 4 ? .5f : -.5f);
    for (uint32_t i : {0, 2, 1, 1, 2, 3, 4, 5, 6, 5, 7, 6, 0, 1, 4, 1, 5, 4, 2, 6, 3, 3, 6, 7, 0, 4, 2, 2, 4, 6, 1, 3, 5, 3, 7, 5}) m.indices.push_back(i);
    return m;
}

// Open ground with steps: edges that end in it, edges to both sides and corners of many edges.
static Mesh steps() {
    Mesh m;
    const int n = 12;
    uint32_t state = 5;
    for (int z = 0; z <= n; ++z)
        for (int x = 0; x <= n; ++x) {
            state = state * 1664525u + 1013904223u;
            m.add(float(x) / 8, float(state >> 30) / 8, float(z) / 8);
        }
    for (uint32_t z = 0; z < n; ++z)
        for (uint32_t x = 0; x < n; ++x) {
            const uint32_t a = z * (n + 1) + x, b = a + 1, c = a + n + 1, d = c + 1;
            m.indices.insert(m.indices.end(), {a, c, b, b, c, d});
        }
    return m;
}

struct Hash {
    uint32_t value = 2166136261u;
    void add(uint32_t v) { value = (value ^ v) * 16777619u; }
    void add(float v) { add(std::bit_cast<uint32_t>(v)); }
};

static BevelStyle style(float amount, int segments) { return {amount, .5f, segments, 1, 1, {-9, -9, -9}, {9, 9, 9}}; }

static BevelResult bevel(const Mesh& m, const BevelStyle& s) { return bevelMesh(m.places, m.uv, m.indices, s); }

static void strips() {
    const Mesh a = box(), b = steps();
    BevelStyle hollow = style(.0625f, 3);
    hollow.convex = 0;
    BevelStyle part = style(.125f, 2);
    part.low = {-9, .25f, -9};
    const struct {
        const Mesh* mesh;
        BevelStyle style;
        size_t vertices, indices;
        uint32_t hash;
    } cases[] = {{&a, style(.125f, 1), 72, 132, 0x0c3f3b31u}, {&a, style(.125f, 4), 152, 612, 0x98c328b1u}, {&a, part, 40, 132, 0x1caa9a6du},
                 {&b, style(.0625f, 1), 979, 1959, 0x11cd73d4u}, {&b, style(.0625f, 3), 1670, 5673, 0x24d0ef66u}, {&b, hollow, 858, 2820, 0x0a76baa4u}};
    for (const auto& c : cases) {
        const BevelResult r = bevel(*c.mesh, c.style);
        check(r.failure.empty(), "a bevel");
        Hash h;
        for (const auto& v : r.vertices)
            for (float x : {v.position.x, v.position.y, v.position.z, v.normal.x, v.normal.y, v.normal.z, v.u, v.v}) h.add(x);
        for (uint32_t i : r.indices) h.add(i);
        if (r.vertices.size() != c.vertices || r.indices.size() != c.indices || h.value != c.hash) {
            std::fprintf(stderr, "got %zu, %zu, 0x%08xu\n", r.vertices.size(), r.indices.size(), h.value);
            check(false, "the recorded bevel");
        }
    }
    // Six faces, a strip for each of the 12 edges, a triangle at each of the 8 corners.
    check(bevel(a, style(.125f, 1)).indices.size() == (12 + 24 + 8) * 3, "the triangles of a box with flat strips");
}

static void limits() {
    Mesh m = box();
    BevelStyle blunt = style(.125f, 1);
    blunt.sharp = -.5f;
    const BevelResult none = bevel(m, blunt);
    check(none.failure.empty() && none.indices.empty(), "no edge is sharp enough");
    m.indices.insert(m.indices.end(), {0, 2, 1});
    check(bevel(m, style(.125f, 1)).failure.find("manifold") != std::string::npos, "an edge used twice in one direction");
    check(bevelMesh({}, {}, {}, style(.125f, 1)).indices.empty(), "an empty mesh");
}

static void halves() {
    const Mesh m = steps();
    std::vector<SolidCorner> corners;
    for (uint32_t i : m.indices) {
        const BevelPlace& p = m.places[i];
        corners.push_back({{p.x, p.y, p.z}, {p.y, 1, p.x}, {m.uv[i * 2], m.uv[i * 2 + 1]}, int32_t(i)});
    }
    const struct {
        int axis;
        float at, side;
        size_t corners;
        uint32_t hash;
    } cases[] = {{0, .8125f, 1, 468, 0xe0326c84u}, {1, .1875f, -1, 1158, 0x6efa68cfu}, {2, .5f, 1, 576, 0x05255197u}};
    for (const auto& c : cases) {
        const auto half = cutHalf(corners, c.axis, c.at, c.side, 1e-6f);
        Hash h;
        for (const auto& v : half) {
            check(c.side * (v.position[c.axis] - c.at) >= 0, "a corner behind the plane");
            for (float x : {v.position[0], v.position[1], v.position[2], v.normal[0], v.normal[1], v.normal[2], v.uv[0], v.uv[1]}) h.add(x);
            h.add(uint32_t(v.source));
        }
        if (half.size() != c.corners || h.value != c.hash) {
            std::fprintf(stderr, "got %zu, 0x%08xu\n", half.size(), h.value);
            check(false, "the recorded half");
        }
    }
    check(cutHalf(corners, 0, 9, 1, 1e-6f).empty(), "nothing in front of the plane");
}

int main() {
    strips();
    limits();
    halves();
    if (!failures) std::puts("bevel: OK");
    return failures != 0;
}
