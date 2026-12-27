// Modeling library: mesh operations on welded topology (docs/modeling.md, "Mesh operations", stage M2).
// CPU references shared with their GPU twins (GpuMeshOps.h): Taubin smoothing and displacement / offset
// along normals. A mesh is first welded by position (10 µm keys, like smoothSubdivision), so split UV / normal seams
// move together and stay closed; results are scattered back to every original vertex.
#pragma once
#include "engine/fledge/MeshEdit.h"
#include "engine/render/Math3D.h"
#include "../algorithms/Noise.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <optional>
#include <vector>

namespace nemi::modeling {

struct MeshTopology {
    std::vector<render::float3> positions;   // unique welded positions
    std::vector<uint32_t> remap;             // original vertex -> unique position
    std::vector<uint32_t> offsets;           // CSR: neighbours of u are neighbors[offsets[u] .. offsets[u + 1])
    std::vector<uint32_t> neighbors;         // ascending unique ids
    std::vector<uint8_t> boundary;           // 1 when u touches an edge used by exactly one triangle
    std::vector<render::float3> normals;     // area-weighted welded normals (unit, +Y when degenerate)
};

// MeshT: any mesh with vertices[i].pos (render::float3) and uint32 indices (modeling::Mesh).
template<class MeshT> MeshTopology meshTopology(const MeshT& m) {
    std::vector<fledge::EditPlace> places;
    places.reserve(m.vertices.size());
    for (const auto& v : m.vertices) places.push_back({v.pos.x, v.pos.y, v.pos.z});
    auto net = fledge::connectMesh(places, m.indices);
    MeshTopology t;
    t.positions.reserve(net.first.size());
    for (uint32_t i : net.first) t.positions.push_back(m.vertices[i].pos);
    t.normals.reserve(net.normals.size());
    for (const auto& n : net.normals) t.normals.push_back({n.x, n.y, n.z});
    t.remap = std::move(net.point);
    t.offsets = std::move(net.offsets);
    t.neighbors = std::move(net.neighbors);
    t.boundary = std::move(net.border);
    return t;
}

// One Jacobi step p' = p + factor * (mean(neighbours) - p); fixed vertices (boundary when pinned, or isolated) keep p.
inline std::vector<render::float3> smoothStep(const MeshTopology& t, const std::vector<render::float3>& p, float factor, bool pinBoundary) {
    std::vector<render::float3> out(p.size());
    for (size_t u = 0; u < p.size(); ++u) {
        const uint32_t b = t.offsets[u], e = t.offsets[u + 1];
        if (b == e || (pinBoundary && t.boundary[u])) { out[u] = p[u]; continue; }
        render::float3 s{0, 0, 0};
        for (uint32_t k = b; k < e; ++k) s = s + p[t.neighbors[k]];
        const float inv = 1.f / float(e - b);
        out[u] = {p[u].x + factor * (s.x * inv - p[u].x), p[u].y + factor * (s.y * inv - p[u].y), p[u].z + factor * (s.z * inv - p[u].z)};
    }
    return out;
}
// Taubin lambda/mu smoothing (shrink-free): each iteration is a lambda step then a mu step.
inline std::vector<render::float3> taubinSmooth(const MeshTopology& t, std::vector<render::float3> p, int iterations, float lambda,
                                                float mu, bool pinBoundary) {
    for (int i = 0; i < iterations; ++i) {
        p = smoothStep(t, p, lambda, pinBoundary);
        p = smoothStep(t, p, mu, pinBoundary);
    }
    return p;
}

// Displacement along the welded normal. Noise: sum of octaves of integer value noise (Noise.h periodicValueNoise),
// octave k at frequency * 2^k with seed + k and weight 0.5^k, scaled by amplitude. Constant: amplitude everywhere
// (offset / solidify). Coordinates are rounded like volume noise fields: llround(double(p * frequency) * 65536); the
// noise range is |p * frequency * 2^k| < 32768 (GPU 32-bit rounding), otherwise nullopt.
struct DisplaceOptions {
    bool noise = true;
    float amplitude = .05f, frequency = 4;
    int seed = 0, octaves = 1;
};
inline std::optional<float> displacement(const DisplaceOptions& o, render::float3 p) {
    if (!o.noise) return o.amplitude;
    using namespace lib::algorithms;
    float sum = 0, weight = 1, freq = o.frequency;
    for (int k = 0; k < o.octaves; ++k) {
        const render::float3 q{p.x * freq, p.y * freq, p.z * freq};
        if (!(std::abs(q.x) < 32768.f && std::abs(q.y) < 32768.f && std::abs(q.z) < 32768.f)) return std::nullopt;
        auto coord = [](float c) { return int64_t(std::llround(double(c) * noiseOne)); };
        const auto n = periodicValueNoise<3>({coord(q.x), coord(q.y), coord(q.z)}, uint64_t(int64_t(o.seed) + k));
        if (!n) return std::nullopt;
        sum += weight * float(*n) / float(noiseOne);
        weight *= .5f; freq *= 2;
    }
    return o.amplitude * sum;
}
inline std::optional<std::vector<render::float3>> displaceAlongNormals(const MeshTopology& t, const std::vector<render::float3>& p,
                                                                       const DisplaceOptions& o) {
    std::vector<render::float3> out(p.size());
    for (size_t u = 0; u < p.size(); ++u) {
        const auto d = displacement(o, p[u]);
        if (!d) return std::nullopt;
        out[u] = {p[u].x + *d * t.normals[u].x, p[u].y + *d * t.normals[u].y, p[u].z + *d * t.normals[u].z};
    }
    return out;
}

// Writes welded positions back to every original vertex.
template<class MeshT> void scatterPositions(MeshT& m, const MeshTopology& t, const std::vector<render::float3>& p) {
    for (size_t i = 0; i < m.vertices.size(); ++i) m.vertices[i].pos = p[t.remap[i]];
}

} // namespace nemi::modeling
