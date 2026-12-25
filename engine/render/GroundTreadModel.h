// A model that gives way to bodies on the ground (GroundTread.h): its materials get treadGraph() and every vertex learns
// where the plant it belongs to is rooted.
//
// A patch holds hundreds of plants. Bent by the ground under each vertex, a flower at the edge of a trail would be drawn
// out between what lies and what stands, so all vertices of one plant are bent by the ground at its root. The root is
// found from the mesh: parts that hang together are one plant, a part that touches no ground (a leaf card, a flower on
// a stalk) belongs to the nearest part that does. It is written into the low bits of the texture coordinates, below
// 1/8192 of the texture: no new vertex stream, vertex colours stay the author's.
#pragma once
#include "engine/render/GroundTread.h"
#include "engine/render/Model.h"
#include <algorithm>
#include <cmath>
#include <numeric>
#include <unordered_map>
#include <vector>

namespace aiverse::render {

namespace tread_detail {
inline constexpr float kUvGrid = 8192.f, kUvLevels = 256.f, kUvMost = 4.f;   // 13 + 8 bits fit a float below 4

inline float packUv(float uv, float share) {          // share -1..1
    const float level = std::clamp(std::floor((share * .5f + .5f) * kUvLevels), 0.f, kUvLevels - 1.f);
    return (std::floor(uv * kUvGrid) + (level + .5f) / kUvLevels) / kUvGrid;
}
inline float unpackUv(float uv) { const float f = uv * kUvGrid; return (f - std::floor(f)) * 2.f - 1.f; }

struct Parts {                                        // vertices that hang together
    std::vector<uint32_t> up;
    explicit Parts(size_t n) : up(n) { std::iota(up.begin(), up.end(), 0u); }
    uint32_t of(uint32_t i) { while (up[i] != i) i = up[i] = up[up[i]]; return i; }
    void join(uint32_t a, uint32_t b) { a = of(a); b = of(b); if (a != b) up[std::max(a, b)] = std::min(a, b); }
};
struct Spot {
    int x, y, z;
    bool operator==(const Spot&) const = default;
};
struct SpotHash { size_t operator()(const Spot& s) const { return size_t(uint32_t(s.x) * 73856093u ^ uint32_t(s.y) * 19349663u ^ uint32_t(s.z) * 83492791u); } };
inline Spot spot(const float3& p, float cell) { return {int(std::floor(p.x / cell)), int(std::floor(p.y / cell)), int(std::floor(p.z / cell))}; }
} // namespace tread_detail

struct TreadModel {
    bool rooted = false;                              // bends in the shader
    float reach = 0;                                  // mesh units at share 1; 0: every vertex is its own root
    int up = 1;                                       // axis of the mesh that points up
    float height = 0;                                 // model units
    float4 parameters(float root, float bend) const { return {root, bend, reach, float(up)}; }   // ModelDraw::vertexParameters
};

// Finds the plants and writes their roots. False: the mesh is left as it was (no texture room, tilted parts).
// SIMD / GPU-TWIN: exempt — once per model at load.
inline bool writeTreadRoots(Model& m, TreadModel& out) {
    using namespace tread_detail;
    const size_t n = m.vertices.size();
    if (!n || m.indices.empty() || m.bindWorld.size() != m.nodes.size()) return false;
    for (const auto& v : m.vertices) if (!(std::fabs(v.uv.x) < kUvMost && std::fabs(v.uv.y) < kUvMost)) return false;
    // Where each mesh stands in the model; a coarse level stands where its fine one does.
    std::vector<int> node(m.meshes.size(), -1);
    for (size_t i = 0; i < m.nodes.size(); ++i) if (const int k = m.nodes[i].mesh; k >= 0 && size_t(k) < node.size() && node[size_t(k)] < 0) node[size_t(k)] = int(i);
    for (size_t k = 0; k < m.meshes.size(); ++k)
        for (const auto& l : m.meshes[k].lods) if (l.mesh >= 0 && size_t(l.mesh) < node.size() && node[size_t(l.mesh)] < 0) node[size_t(l.mesh)] = node[k];
    int up = -1;
    std::vector<float3> at(n);                        // model space
    std::vector<uint8_t> used(n, 0);
    Parts parts(n);
    for (size_t k = 0; k < m.meshes.size(); ++k) {
        if (node[k] < 0) continue;
        const mat4& w = m.bindWorld[size_t(node[k])];
        int axis = 0;
        for (int c = 1; c < 3; ++c) if (std::fabs(w.at(1, c)) > std::fabs(w.at(1, axis))) axis = c;
        const float len = std::sqrt(w.at(0, axis) * w.at(0, axis) + w.at(1, axis) * w.at(1, axis) + w.at(2, axis) * w.at(2, axis));
        if (!(std::fabs(w.at(1, axis)) > .999f * len) || (up >= 0 && up != axis)) return false;
        up = axis;
        for (const auto& p : m.meshes[k].primitives)
            for (uint32_t i = p.firstIndex; i + 2 < p.firstIndex + p.indexCount && i + 2 < m.indices.size(); i += 3) {
                const uint32_t a = m.indices[i], b = m.indices[i + 1], c = m.indices[i + 2];
                if (a >= n || b >= n || c >= n) return false;
                parts.join(a, b); parts.join(a, c);
                for (uint32_t v : {a, b, c}) if (!used[v]) {
                    const float3& q = m.vertices[v].pos;
                    at[v] = {w.at(0, 0) * q.x + w.at(0, 1) * q.y + w.at(0, 2) * q.z + w.at(0, 3),
                             w.at(1, 0) * q.x + w.at(1, 1) * q.y + w.at(1, 2) * q.z + w.at(1, 3),
                             w.at(2, 0) * q.x + w.at(2, 1) * q.y + w.at(2, 2) * q.z + w.at(2, 3)};
                    used[v] = uint8_t(1);
                }
            }
    }
    if (up < 0) return false;
    // Vertices of one place are one vertex (split normals and seams).
    const float size = std::max({m.boundsMax.x - m.boundsMin.x, m.boundsMax.y - m.boundsMin.y, m.boundsMax.z - m.boundsMin.z, 1e-3f});
    {
        std::unordered_map<Spot, uint32_t, SpotHash> same;
        same.reserve(n);
        for (uint32_t v = 0; v < n; ++v) if (used[v]) if (auto [it, fresh] = same.try_emplace(spot(at[v], size * 1e-5f), v); !fresh) parts.join(it->second, v);
    }
    // The root of a part: the middle of its lowest vertices.
    struct Part { float low = 1e30f, x = 0, z = 0; int count = 0; uint32_t foot = 0; };
    std::unordered_map<uint32_t, Part> plants;
    for (uint32_t v = 0; v < n; ++v) if (used[v]) { Part& p = plants[parts.of(v)]; if (at[v].y < p.low) { p.low = at[v].y; p.foot = v; } }
    const float level = .02f * std::max(m.boundsMax.y, 0.f) + 1e-4f, ground = std::max(.06f * m.boundsMax.y, 0.f) + 1e-4f;
    for (uint32_t v = 0; v < n; ++v) if (used[v]) if (Part& p = plants[parts.of(v)]; at[v].y <= p.low + level) { p.x += at[v].x; p.z += at[v].z; ++p.count; }
    std::unordered_map<Spot, std::vector<uint32_t>, SpotHash> near;       // vertices of the parts that stand on the ground
    const float cell = size / 24.f;
    for (auto& [id, p] : plants) { p.x /= float(p.count); p.z /= float(p.count); }
    for (uint32_t v = 0; v < n; ++v) if (used[v] && plants[parts.of(v)].low <= ground) near[spot(at[v], cell)].push_back(v);
    std::unordered_map<uint32_t, float2> roots;
    for (const auto& [id, p] : plants) {
        float2 r{p.x, p.z};
        if (p.low > ground) {
            const float3 q = at[p.foot];
            const Spot c = spot(q, cell);
            float best = 1e30f;
            for (int ring = 0; ring <= 24 && best > float(ring - 1) * cell * float(ring - 1) * cell; ++ring)
                for (int z = -ring; z <= ring; ++z) for (int y = -ring; y <= ring; ++y) for (int x = -ring; x <= ring; ++x) {
                    if (std::max({std::abs(x), std::abs(y), std::abs(z)}) != ring) continue;
                    const auto it = near.find({c.x + x, c.y + y, c.z + z});
                    if (it == near.end()) continue;
                    for (uint32_t v : it->second) {
                        const float3 d{at[v].x - q.x, at[v].y - q.y, at[v].z - q.z};
                        const float e = d.x * d.x + d.y * d.y + d.z * d.z;
                        if (e < best) { best = e; const Part& owner = plants[parts.of(v)]; r = {owner.x, owner.z}; }
                    }
                }
        }
        roots[id] = r;
    }
    // The way from each vertex to its root along the two flat axes of its mesh.
    const int a = up == 0 ? 1 : 0, b = up == 2 ? 1 : 2;
    std::vector<float2> way(n);
    float reach = 1e-4f;
    std::vector<uint8_t> done(n, 0);
    for (size_t k = 0; k < m.meshes.size(); ++k) {
        if (node[k] < 0) continue;
        const mat4& w = m.bindWorld[size_t(node[k])];
        const float ax = w.at(0, a), az = w.at(2, a), bx = w.at(0, b), bz = w.at(2, b), det = ax * bz - az * bx;
        if (!(std::fabs(det) > 1e-12f)) return false;
        for (const auto& p : m.meshes[k].primitives)
            for (uint32_t i = p.firstIndex; i < p.firstIndex + p.indexCount && i < m.indices.size(); ++i) {
                const uint32_t v = m.indices[i];
                if (done[v]) continue;
                done[v] = 1;
                const float2 r = roots[parts.of(v)];
                const float dx = r.x - at[v].x, dz = r.y - at[v].z;
                way[v] = {(dx * bz - dz * bx) / det, (ax * dz - az * dx) / det};
                reach = std::max({reach, std::fabs(way[v].x), std::fabs(way[v].y)});
            }
    }
    for (uint32_t v = 0; v < n; ++v) if (done[v]) {
        auto& uv = m.vertices[v].uv;
        uv = {packUv(uv.x, way[v].x / reach), packUv(uv.y, way[v].y / reach)};
    }
    out.reach = reach; out.up = up;
    return true;
}

// Before the upload. A model with a skin or with shader graphs of its own stays as it is (rooted = false).
inline TreadModel bindTread(Model& m, gfx::TextureHandle map) {
    TreadModel out;
    out.height = std::max(m.boundsMax.y, 0.f);
    if (m.vb.valid() || !map.valid() || m.skinned() || m.materials.empty()) return out;
    for (const auto& mat : m.materials) if (mat.shaderGraph) return out;
    (void)writeTreadRoots(m, out);
    Image img;
    img.name = "ground-tread";
    img.width = kTreadSide; img.height = kTreadSide + 1;
    img.nearest = true; img.repeat = false; img.preserveAlphaCoverage = false;
    img.tex = map; img.borrowedTexture = true;
    const int slot = int(m.images.size());
    m.images.push_back(std::move(img));
    for (auto& mat : m.materials) { mat.shaderGraph = treadGraph(); mat.graphTextures[0] = slot; }
    m.batching.mergeRigid = false;                    // each mesh keeps its own axes
    m.markMaterialChanged();
    out.rooted = true;
    return out;
}

} // namespace aiverse::render
