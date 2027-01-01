// Borders of the parts of a model (engine/render/StrataSourceSeams.h). The recorded result is that of the C++ that the
// Fledge code took the place of: it must not change with the platform.
#include "by_order.h"
#include "engine/render/StrataSourceSeams.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <limits>
using namespace nemi::render;
using namespace nemi::render::strata;

static uint64_t state = 1;
static uint32_t below(uint32_t most) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % most);
}

static uint32_t hash = 2166136261u;
static void add(uint64_t v) {
    for (int i = 0; i < 8; ++i) hash = (hash ^ uint8_t(v >> (i * 8))) * 16777619u;
}

// A sheet of w by h squares, `step` wide; with a step of 2 its points meet every other one of a neighbour with a step of 1.
static void sheet(Model& m, int x, int y, int w, int h, int step, bool faults) {
    Primitive p{};
    p.firstIndex = uint32_t(m.indices.size());
    const auto first = uint32_t(m.vertices.size());
    for (int j = 0; j <= h; ++j)
        for (int i = 0; i <= w; ++i) {
            ModelVertex v{};
            v.pos = {float(x + i * step) * .37f, float(y + j * step) * .37f, 0};
            if (faults && !below(60)) v.pos.x += float(below(3)) * .0001f;
            if (faults && !below(900)) v.pos.y = std::numeric_limits<float>::infinity();
            m.vertices.push_back(v);
        }
    for (int j = 0; j < h; ++j)
        for (int i = 0; i < w; ++i) {
            const uint32_t a = first + uint32_t(j * (w + 1) + i), b = a + 1, c = a + uint32_t(w) + 1, d = c + 1;
            if (below(40)) m.indices.insert(m.indices.end(), {a, b, c});
            m.indices.insert(m.indices.end(), {b, d, c});
            if (faults && !below(30)) m.indices.insert(m.indices.end(), {b, d, first + below(uint32_t((w + 1) * (h + 1)))});
            if (faults && !below(1500)) m.indices.back() = uint32_t(m.vertices.size()) + below(3) * 0x7fffffffu;
        }
    p.indexCount = uint32_t(m.indices.size()) - p.firstIndex;
    if (m.meshes.empty() || !below(3)) m.meshes.emplace_back();
    m.meshes.back().primitives.push_back(p);
}

int main(int argc, char**) {
    if (std::getenv("NEMI_TIME")) {
        Model m;
        for (int i = 0; i < 4; ++i) sheet(m, i % 2 * 400, i / 2 * 400, 400, 400, 1, false);
        ModelAsset a;
        for (uint32_t k = 0; k < m.meshes.size(); ++k)
            for (uint32_t p = 0; p < m.meshes[k].primitives.size(); ++p) a.primitives.push_back({k, p, 0, {}, {}, {}});
        for (auto& p : a.primitives) p.geometry.seamCertified = true;
        SourceSeamAudit r;
        const auto start = std::chrono::steady_clock::now();
        const bool good = auditModelSourceSeams(m, a, r, nullptr, true);
        std::printf("%zu triangles, %d, %.0f ms\n", m.indices.size() / 3, good,
                    std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count());
        return 0;
    }
    int good = 0, refused = 0;
    for (int n = 0; n < 1500; ++n) {
        const bool faults = below(2);
        Model m;
        const int count = 1 + int(below(5)), size = 2 + 2 * int(below(6));
        for (int i = 0; i < count; ++i) {
            const int step = below(5) ? 1 : 2;
            sheet(m, i % 2 * size, (below(6) ? i / 2 : 0) * size, size / step, size / step, step, faults);
        }
        if (below(3))
            for (uint32_t k = 0, nodes = 1 + below(4); k < nodes; ++k) {
                Node node{};
                node.mesh = int(below(uint32_t(m.meshes.size()) + 1)) - 1;
                m.nodes.push_back(node);
                m.bindWorld.push_back(mat4::translate({float(int(below(3)) - 1) * float(size) * .37f, 0, 0}) *
                                      (below(3) ? mat4::identity() : mat4::rotateY(float(below(7)))));
            }
        ModelAsset a;
        for (uint32_t k = 0; k < m.meshes.size(); ++k)
            for (uint32_t p = 0; p < m.meshes[k].primitives.size(); ++p) a.primitives.push_back({k, p, 0, {}, {}, {}});
        for (auto& p : a.primitives) p.geometry.seamCertified = true;
        if (argc > 1) hash = 2166136261u;
        SourceSeamAudit r;
        std::string error;
        const bool made = auditModelSourceSeams(m, a, r, &error, below(4));
        add(made);
        for (const char c : error) add(uint8_t(c));
        for (const uint64_t v : {uint64_t(r.examinedPartitions), r.boundarySegments, r.matchedSegments, r.rejectedNearJunctions,
                                 r.nonmanifoldEdges, r.crowdedEdges})
            add(v);
        ++(made ? good : refused);
        if (argc > 1)
            std::printf("%d %08x %d %llu %llu %llu %llu %llu %s\n", n, hash, made, (unsigned long long)r.boundarySegments,
                        (unsigned long long)r.matchedSegments, (unsigned long long)r.rejectedNearJunctions,
                        (unsigned long long)r.nonmanifoldEdges, (unsigned long long)r.crowdedEdges, error.c_str());
    }
    std::printf("strata_seams: %d checked, %d refused, %08x\n", good, refused, hash);
    return argc > 1 || hash == BY_ORDER(0xd7950b2cu, 0xb99ec331u) ? 0 : 1;
}
