// Volumes of distances to a mesh (engine/bake/fledge/MeshField.h). The recorded results are those of the C++ that it took the place of; the
// meshes have only corners that are the same on every system.
#include "engine/bake/fledge/MeshField.h"
#include <bit>
#include <cstdio>
using namespace nemi::fledge;
using nemi::render::float3;
using nemi::render::mat4;

static int failures = 0;
static void check(bool ok, const char* what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

struct Mesh {
    std::vector<float3> points;
    std::vector<uint32_t> corners;
    // A box with bumps: `n` squares along each side, every corner of the grid moved a little.
    void bumpy(float3 at, float half, uint32_t n, float bump, bool inward = false) {
        uint32_t state = 1234567u + n;
        for (int side = 0; side < 6; ++side) {
            const uint32_t base = uint32_t(points.size());
            for (uint32_t i = 0; i <= n; ++i)
                for (uint32_t j = 0; j <= n; ++j) {
                    const float u = float(i) / float(n) * 2 - 1, v = float(j) / float(n) * 2 - 1, w = side % 2 ? 1.0f : -1.0f;
                    float3 p = side / 2 == 0 ? float3{w, u, v} : side / 2 == 1 ? float3{v, w, u} : float3{u, v, w};
                    if (i % n && j % n) {
                        state = state * 1664525u + 1013904223u;
                        p = p * (1 + bump * (float(state >> 24) / 128.0f - 1));
                    }
                    points.push_back(at + p * half);
                }
            for (uint32_t i = 0; i < n; ++i)
                for (uint32_t j = 0; j < n; ++j) {
                    const uint32_t a = base + i * (n + 1) + j, b = a + n + 1;
                    const bool turned = (side % 2 != 0) == inward;
                    for (uint32_t c : {a, turned ? b + 1 : b, turned ? b : b + 1, a, turned ? a + 1 : b + 1, turned ? b + 1 : a + 1}) corners.push_back(c);
                }
        }
    }
};

static void recorded(const char* what, const Mesh& m, uint32_t size, const mat4& turn, uint32_t wanted) {
    MeshField f;
    std::string error;
    uint64_t work = 0;
    const bool ok = bakeMeshField(m.points, m.corners, size, turn, f, error, &work);
    uint32_t hash = 2166136261u;
    const auto add = [&](float v) { hash = (hash ^ std::bit_cast<uint32_t>(v)) * 16777619u; };
    for (float v : {f.origin.x, f.origin.y, f.origin.z, f.spacing}) add(v);
    size_t within = 0;
    for (float v : f.samples) add(v), within += v < 0;
    if (!ok || hash != wanted) std::fprintf(stderr, "%s: 0x%08x %s within %zu work %llu\n", what, hash, error.c_str(), within, (unsigned long long)work);
    check(ok && f.samples.size() == size_t(size) * size * size && within && hash == wanted, what);
}

int main() {
    Mesh box, bumps, many;
    box.bumpy({0, 0, 0}, 1, 1, 0);
    recorded("a box", box, 7, {}, 0x1030ac67u);
    recorded("a box, finer", box, 33, {}, 0x88c160c3u);
    box.bumpy({0, 0, 0}, 0.5f, 1, 0, true);
    recorded("a box in a box", box, 24, {}, 0x99928d1fu);
    bumps.bumpy({0.25f, -1, 2}, 1.5f, 12, 0.125f);
    recorded("bumps", bumps, 40, {}, 0xc15c4f3fu);
    mat4 turn;
    turn.at(0, 0) = 0.75f; turn.at(0, 1) = -0.5f; turn.at(1, 0) = 0.5f; turn.at(1, 1) = 1.25f; turn.at(2, 2) = 0.5f;
    turn.at(0, 3) = 10; turn.at(1, 3) = -4; turn.at(2, 3) = 2.5f;
    recorded("bumps, turned", bumps, 31, turn, 0x5cb57a8du);
    for (int i = 0; i < 27; ++i) many.bumpy({float(i % 3) * 2, float(i / 3 % 3) * 2, float(i / 9) * 2}, 0.75f, 3, 0.25f);
    recorded("many bodies", many, 32, {}, 0xb9952835u);

    MeshField f;
    std::string error;
    check(bakeMeshField(box.points, box.corners, 8, {}, f, error) && error.empty(), "a good mesh");
    auto open = box.corners;
    open.resize(open.size() - 3);
    check(!bakeMeshField(box.points, open, 9, {}, f, error) && error.find("open mesh") == 0 && f.dimension == 8 && f.samples.size() == 512,
          "an open mesh leaves the volume as it was");
    check(!bakeMeshField(box.points, box.corners, 129, {}, f, error) && !bakeMeshField(box.points, box.corners, ~0u, {}, f, error), "too large");
    check(!bakeMeshField({}, {}, 8, {}, f, error), "no mesh");
    check(!bakeMeshField(box.points, box.corners, 32, {}, f, error, nullptr, 10) && error.find("work budget") != std::string::npos, "too much work");

    MeshFieldRows rows;
    check(meshFieldRows(bumps.points, bumps.corners, 16, {}, f, rows, error) && rows.order.size() == bumps.corners.size() / 3 &&
              rows.triangles.size() == 40 * rows.order.size() && !rows.nodes.empty() && rows.nodes[0].count == rows.order.size() && rows.nodes[0].left == 1,
          "the rows of the kernel");
    std::vector<uint32_t> order;
    const std::vector<float3> low{{0, 0, 0}, {5, 0, 0}, {1, 0, 0}, {6, 0, 0}, {2, 0, 0}}, high{{1, 1, 1}, {6, 1, 1}, {2, 1, 1}, {7, 1, 1}, {3, 1, 1}};
    const auto nodes = boxNodes(low, high, order);
    check(nodes.size() == 3 && order.size() == 5 && nodes[0].high[0] == 7 && nodes[nodes[0].left].left == ~0u, "a tree over boxes");
    check(boxNodes({}, {}, order).empty() && order.empty(), "no boxes");
    if (!failures) std::puts("mesh field: all checks passed");
    return failures != 0;
}
