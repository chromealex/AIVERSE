// Clusters and levels of detail of STRATA (engine/render/StrataBuilder.h). The recorded result is that of the C++ that the
// Fledge code took the place of: it must not change with the platform.
#include "engine/render/StrataBuilder.h"
#include "engine/render/StrataSeamTopology.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>
using namespace nemi::render::strata;

static uint64_t state = 1;
static uint64_t next() {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return state;
}
static uint32_t upTo(uint32_t most) { return uint32_t(next() % (most + 1u)); }
static float part(float from, float to) { return from + (to - from) * float(next() % 4097) / 4096; }

static uint32_t hash = 2166136261u;
template <class T> static void add(const T& v) {
    const auto* bytes = reinterpret_cast<const uint8_t*>(&v);
    for (size_t i = 0; i < sizeof v; ++i) hash = (hash ^ bytes[i]) * 16777619u;
}
template <class T> static void addAll(const std::vector<T>& list) {
    add(uint32_t(list.size()));
    for (const T& v : list) add(v);
}
static void add(const Asset& a) {
    add(uint32_t(a.nodes.size()));
    for (const auto& n : a.nodes)
        add(n.firstChild), add(n.childCount), add(n.firstIndex), add(n.indexCount), add(n.materialGroup), add(n.geometricError), add(n.resident);
    for (const auto& b : a.bounds)
        for (int k = 0; k < 3; ++k) add(b.min[k]), add(b.max[k]);
    addAll(a.roots), addAll(a.indices), addAll(a.meshletVertices), addAll(a.meshletTriangles);
    for (const auto& m : a.meshlets) add(m.vertexOffset), add(m.vertexCount), add(m.triangleOffset), add(m.triangleCount), add(m.node);
    add(a.seamCertified), add(a.seamRejectedParents);
}

struct Mesh {
    std::vector<float> data; // `width` floats for each vertex, the place first
    std::vector<uint32_t> indices;
    uint32_t width = 3;
    uint32_t count() const { return uint32_t(data.size() / width); }
};

static void vertex(Mesh& m, float x, float y, float z) {
    m.data.insert(m.data.end(), {x, y, z});
    for (uint32_t k = 3; k < m.width; ++k) m.data.push_back(k % 2 ? x * .1f + float(next() % 3) * .01f : part(-1, 1));
}

// A sheet or a bent one, a box with shared corners, and triangles that share nothing or too much.
static void piece(Mesh& m, float bumps) {
    const uint32_t first = m.count(), w = 1 + upTo(28), h = 1 + upTo(28), kind = upTo(9);
    const float ox = part(-40, 40), oy = part(-5, 5), oz = part(-40, 40), s = part(.1f, 2);
    if (kind == 0) {
        const uint32_t n = 3 + upTo(60);
        for (uint32_t i = 0; i < n; ++i) vertex(m, ox + part(-1, 1), oy + part(-1, 1), oz + part(-1, 1));
        for (uint32_t i = 0; i < n * 3; ++i) m.indices.push_back(first + upTo(n - 1));
        return;
    }
    for (uint32_t y = 0; y <= h; ++y)
        for (uint32_t x = 0; x <= w; ++x) {
            const float dx = float(x) - float(w) / 2, dy = float(y) - float(h) / 2;
            vertex(m, ox + float(x) * s, oy + (kind < 4 ? 0 : (dx * dx + dy * dy) * .01f * s) + part(-bumps, bumps), oz + float(y) * s);
        }
    for (uint32_t y = 0; y < h; ++y)
        for (uint32_t x = 0; x < w; ++x) {
            if (kind == 9 && upTo(9) == 0) continue;
            const uint32_t i = first + y * (w + 1) + x;
            for (const uint32_t k : {i, i + w + 1, i + 1, i + 1, i + w + 1, i + w + 2}) m.indices.push_back(k);
        }
}

static BuildInput inputOf(const Mesh& m, const std::vector<float>& weights) {
    BuildInput in;
    in.indices = m.indices.data();
    in.indexCount = m.indices.size();
    in.positions = m.data.data();
    in.vertexCount = m.count();
    in.positionStride = m.width * sizeof(float);
    if (m.width > 3) {
        in.attributes = m.data.data() + 3;
        in.attributeStride = m.width * sizeof(float);
        in.attributeWeights = weights.data();
        in.attributeComponents = m.width - 3;
    }
    return in;
}

int main(int argc, char**) {
    int built = 0, refused = 0;
    for (int i = 0; i < 500; ++i) {
        if (argc > 1) hash = 2166136261u;
        Mesh m;
        if (next() % 2) m.width = 3 + upTo(6);
        const float bumps = next() % 2 ? 0 : part(0, .2f);
        for (uint32_t k = upTo(4) + 1; k > 0; --k) piece(m, bumps);
        std::vector<float> weights;
        for (uint32_t k = 3; k < m.width; ++k) weights.push_back(part(.01f, 1));
        if (next() % 40 == 0) m.indices.push_back(0);
        if (next() % 40 == 0 && !m.indices.empty()) m.indices[next() % m.indices.size()] = m.count();
        if (next() % 40 == 0) m.data[next() % m.data.size()] = std::numeric_limits<float>::infinity();
        if (next() % 40 == 0 && !weights.empty()) weights[0] = -1;
        BuildInput in = inputOf(m, weights);
        in.materialGroup = upTo(5);
        BuildOptions o;
        if (next() % 2) o.maxVertices = 3 + upTo(next() % 9 ? 80 : 260);
        if (next() % 2) o.maxTriangles = upTo(next() % 9 ? 130 : 600);
        if (next() % 2) o.childrenPerNode = 2 + upTo(next() % 20 ? 6 : 8);
        if (next() % 4 == 0) o.maxLevels = 1 + upTo(16);
        if (next() % 2) o.targetRatio = part(.1f, .95f);
        if (next() % 2) o.relativeError = part(0, next() % 20 ? .2f : 1.1f);
        Asset a;
        std::string error;
        if (build(in, o, a, &error)) {
            ++built;
            add(a);
            SeamAudit audit;
            add(auditSeamHierarchy(a, audit, &error));
            add(audit.verifiedParents), add(audit.checkedNodes), add(audit.contourEdges);
        } else {
            ++refused;
            // A mesh with both faults may name either.
            if (error.starts_with("degenerate") || error.starts_with("duplicate")) error = "edges";
            for (const char c : error) add(c);
        }
        if (argc > 1) std::printf("%d %08x %zu indices, %zu nodes, %zu roots, %u rejected %s\n", i, hash, m.indices.size(), a.nodes.size(), a.roots.size(), a.seamRejectedParents, error.c_str());
    }
    std::printf("%d built, %d refused, hash %08x\n", built, refused, hash);
    if (std::getenv("NEMI_TIME")) {
        Mesh m;
        m.width = 6;
        const uint32_t n = 500;
        for (uint32_t y = 0; y <= n; ++y)
            for (uint32_t x = 0; x <= n; ++x) vertex(m, float(x), float((x * x / 16 + y * y / 9) % 64) * .02f, float(y));
        for (uint32_t y = 0; y < n; ++y)
            for (uint32_t x = 0; x < n; ++x) {
                const uint32_t i = y * (n + 1) + x;
                for (const uint32_t k : {i, i + n + 1, i + 1, i + 1, i + n + 1, i + n + 2}) m.indices.push_back(k);
            }
        const auto start = std::chrono::steady_clock::now();
        Asset a;
        const bool done = build(inputOf(m, {.5f, .5f, .5f}), {}, a);
        std::printf("%zu triangles: %d, %zu nodes, %.0f ms\n", m.indices.size() / 3, done, a.nodes.size(),
                    std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count());
    }
    return argc > 1 || hash == 0x92412abcu ? 0 : 1;
}
