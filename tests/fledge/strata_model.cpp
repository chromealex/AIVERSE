// STRATA clusters of whole models (engine/render/StrataModelAdapter.h). The recorded result is that of the C++ that gathered the vertices of
// each part before.
#include "by_order.h"
#include "engine/render/StrataModelAdapter.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <limits>
using namespace nemi;
using namespace nemi::render;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % n);
}
static float unit() { return float(below(2001)) / 1000 - 1; }

static uint32_t hash = 2166136261u;
static void add(const void* data, size_t size) {
    const auto* bytes = static_cast<const uint8_t*>(data);
    for (size_t i = 0; i < size; ++i) hash = (hash ^ bytes[i]) * 16777619u;
}
static void add(uint64_t v) { add(&v, sizeof v); }
static void add(const std::string& s) { add(s.size()), add(s.data(), s.size()); }
template <class T> static void addAll(const std::vector<T>& list) { add(list.size()), add(list.data(), list.size() * sizeof(T)); }

// A few sheets with bumps; they share the vertex list, and some parts use vertices of others.
static Model sheets(uint32_t parts, uint32_t most) {
    Model m;
    m.materials.resize(3);
    m.meshes.resize(1 + below(2));
    for (uint32_t p = 0; p < parts; ++p) {
        const uint32_t w = 1 + below(most), h = 1 + below(most), first = uint32_t(m.vertices.size());
        const float bumps = float(below(3)) * .02f, x0 = unit() * 50, z0 = unit() * 50;
        const bool plain = below(2);
        for (uint32_t y = 0; y <= h; ++y)
            for (uint32_t x = 0; x <= w; ++x) {
                ModelVertex v{};
                v.pos = {x0 + float(x), unit() * bumps, z0 + float(y)};
                v.nrm = plain ? float3{0, 1, 0} : float3{unit() * .1f, 1, unit() * .1f};
                v.uv = {float(x) / float(w), float(y) / float(h)};
                if (!plain) {
                    v.tangent = {unit(), 0, unit(), below(2) ? 1.f : -1.f};
                    v.color = below(0xffffffffu);
                    for (auto& j : v.joints) j = uint8_t(below(256));
                }
                m.vertices.push_back(v);
            }
        Primitive part{};
        part.firstIndex = uint32_t(m.indices.size());
        part.material = int(below(3));
        for (uint32_t y = 0; y < h; ++y)
            for (uint32_t x = 0; x < w; ++x) {
                const uint32_t i = first + y * (w + 1) + x;
                for (const uint32_t k : {i, i + w + 1, i + 1, i + 1, i + w + 1, i + w + 2}) m.indices.push_back(k);
            }
        if (!below(6)) for (int k = 0; k < 3; ++k) m.indices.push_back(below(uint32_t(m.vertices.size())));
        part.indexCount = uint32_t(m.indices.size()) - part.firstIndex;
        m.meshes[below(uint32_t(m.meshes.size()))].primitives.push_back(part);
    }
    return m;
}

static void add(const strata::ModelAsset& a) {
    for (const auto& s : a.skipped) add(s.mesh), add(s.primitive), add(s.reason);
    add(a.sourceSeamsCertified), add(a.sharedGeometricBoundarySegments);
    for (const auto& p : a.primitives) {
        add(p.mesh), add(p.primitive), add(p.material);
        for (const auto& n : p.geometry.nodes)
            add(n.firstChild), add(n.childCount), add(n.firstIndex), add(n.indexCount), add(n.materialGroup), add(&n.geometricError, 4);
        addAll(p.geometry.bounds), addAll(p.geometry.roots), addAll(p.geometry.indices);
        addAll(p.geometry.meshletVertices), addAll(p.geometry.meshletTriangles);
        add(p.geometry.seamRejectedParents);
    }
}

int main() {
    if (std::getenv("NEMI_TIME")) {
        const auto m = sheets(12, 60);
        double best = 1e9;
        for (int round = 0; round < 5; ++round) {
            strata::ModelAsset a;
            const auto start = std::chrono::steady_clock::now();
            strata::buildModelAsset(m, {}, a, nullptr, false, true);
            best = std::min(best, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count());
        }
        return std::printf("%zu triangles %.1f ms\n", m.indices.size() / 3, best), 0;
    }
    for (int round = 0; round < 120; ++round) {
        auto m = sheets(1 + below(4), 1 + below(24));
        switch (below(12)) {
            case 0: m.indices[below(uint32_t(m.indices.size()))] = UINT32_MAX; break;
            case 1: m.vertices[below(uint32_t(m.vertices.size()))].uv.x = std::numeric_limits<float>::infinity(); break;
            case 2: m.meshes[0].primitives.resize(1), m.meshes[0].primitives[0].indexCount = below(200); break;
            case 3: for (auto& i : m.indices) i = 0x7fffffffu; break;
            case 4: m.materials[0].alpha = AlphaMode::Blend; break;
            default: break;
        }
        strata::BuildOptions options;
        if (below(2)) options.maxVertices = 3 + below(255), options.maxTriangles = 1 + below(300), options.childrenPerNode = 1 + below(8);
        strata::ModelAsset a;
        std::string error;
        add(strata::buildModelAsset(m, options, a, &error, false, below(2))), add(error), add(a);
    }
    std::printf("%08x\n", hash);
    if (hash != BY_ORDER(0xc223ab4au, 0x0fa512deu)) return std::printf("not what the C++ gave\n"), 1;
}
