#pragma once
#include "engine/compute/shaders/generated/corridor.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "PathCorridor.h"
#include "Steering.h"
#include <array>
#include <string>
#include <vector>

namespace nemi::nav {

// GPU twins of NAV stage 2c (PathCorridor.h, Steering.h), Q47.16 fixed point (GpuFixedPoint.h), bit-identical:
//  - Ray:    Mesh::raycast / Mesh::moveAlongSurface, one thread per query; visited rectangles and the portal used
//            to enter each are written as (rect, via) pairs (what PathCorridor merges).
//  - Smooth: smoothPath, one thread per path (Chaikin cuts checked by the same raycast).
//  - Steer:  steerAgents, one thread per agent (corner direction, arrival, separation over CSR neighbours,
//            acceleration limit, integration), reading the previous state of all agents.
// Mesh buffer (gpuCorridorMesh): 3 uvec4 per rectangle (min x z, max x z, first portal, portal count), then
// 2 uvec4 per portal (side, target rectangle; lo, hi) from portal base.
// Vec2 = uvec4 (x lo, x hi, z lo, z hi).
inline std::array<uint32_t, 4> gpuVec2(Vec2 v) {
    const uint64_t x = uint64_t(q16(v.x)), y = uint64_t(q16(v.y));
    return {uint32_t(x), uint32_t(x >> 32), uint32_t(y), uint32_t(y >> 32)};
}
inline Vec2 gpuVec2Read(const std::array<uint32_t, 4>& w) {
    return {fromQ16(int64_t(uint64_t(w[0]) | (uint64_t(w[1]) << 32))), fromQ16(int64_t(uint64_t(w[2]) | (uint64_t(w[3]) << 32)))};
}
inline std::array<uint32_t, 4> gpuFx2(Real a, Real b) { return gpuVec2({a, b}); }
// Packs the mesh; portalBase receives the uvec4 index of the first portal.
inline std::vector<std::array<uint32_t, 4>> gpuCorridorMesh(const Mesh& m, uint32_t& portalBase) {
    std::vector<std::array<uint32_t, 4>> rects, ports;
    uint32_t first = 0;
    for (uint32_t id = 0; id < m.rectCount(); ++id) {
        const auto b = m.rectBounds(id);
        const auto& ps = m.portals(id);
        rects.push_back(gpuFx2(b[0], b[1]));
        rects.push_back(gpuFx2(b[2], b[3]));
        rects.push_back({first, uint32_t(ps.size()), 0, 0});
        for (const Portal& p : ps) {
            ports.push_back({p.side, m.idOf(p.tile, p.rect), 0, 0});
            ports.push_back(gpuFx2(p.lo, p.hi));
        }
        first += uint32_t(ps.size());
    }
    portalBase = uint32_t(rects.size());
    rects.insert(rects.end(), ports.begin(), ports.end());
    if (rects.empty()) rects.push_back({0, 0, 0, 0});
    return rects;
}
// Ray queries: 3 uvec4 each: (start rect, mode 0 ray / 1 move, visited capacity, visited base), from, to.
// Results: 3 uvec4: (reached, end rect, visited count, side | overflow << 8), (t lo, t hi, 0, 0), moved point.
struct alignas(16) GpuCorridorParams {
    std::array<uint32_t, 4> info{};   // queries | paths | agents, portal base, max ray steps, iterations
    std::array<uint32_t, 4> more{};   // point base (smooth), path capacity, dt lo, dt hi (steer)
    std::array<uint32_t, 4> eps{};    // steer: 1/1000 lo, hi, neighbour list base, 0
};

inline void gpuSteerAgent(const SteerAgent& a, std::vector<std::array<uint32_t, 4>>& out) {
    out.push_back(gpuVec2(a.pos)); out.push_back(gpuVec2(a.vel));
    out.push_back(gpuVec2(a.corner[0])); out.push_back(gpuVec2(a.corner[1]));
    out.push_back({a.corners, a.lastIsEnd ? 1u : 0u, 0, 0});
    out.push_back(gpuFx2(a.p.maxSpeed, a.p.maxAccel));
    out.push_back(gpuFx2(a.p.slowRadius, a.p.separationDist));
    out.push_back(gpuFx2(a.p.separationWeight, Real{}));
}

class GpuNavCorridor {
    GpuKernelSet set_;
public:
    enum Kernel : uint32_t { Ray, Smooth, Steer };
    static bool supported(const gfx::Device& d) { return gpuKernelSupported(d, 4); }
    bool initialize(gfx::Device& d) { return supported(d) && set_.initialize(d, {compute::corridor::rays(), compute::corridor::cutCorners(), compute::corridor::steer()}, "NAV GPU corridor"); }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
    // mesh, queries (3 uvec4 each), results (3 uvec4 each), visited (uint pairs). p.info = (queries, portal base, max steps, 0).
    bool encodeRays(gfx::Device& d, gfx::BufferHandle mesh, gfx::BufferHandle queries, gfx::BufferHandle results, gfx::BufferHandle visited, const GpuCorridorParams& p) {
        if (!p.info[0] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({mesh, queries, results, visited})) return false;
        return set_.encode(d, Ray, {mesh, queries, results, visited}, &p, sizeof p, p.info[0]);
    }
    // p.info = (paths, portal base, max steps, iterations), p.more = (point base, capacity, 0, 0).
    bool encodeSmooth(gfx::Device& d, gfx::BufferHandle mesh, gfx::BufferHandle paths, gfx::BufferHandle points, gfx::BufferHandle results, const GpuCorridorParams& p) {
        if (!p.info[0] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({mesh, paths, points, results})) return false;
        return set_.encode(d, Smooth, {mesh, paths, points, results}, &p, sizeof p, p.info[0]);
    }
    // p.info.x agents, p.more.zw dt, p.eps = (1/1000 lo, hi, neighbour list base, 0).
    bool encodeSteer(gfx::Device& d, gfx::BufferHandle agents, gfx::BufferHandle nb, gfx::BufferHandle out, const GpuCorridorParams& p) {
        if (!p.info[0] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({agents, nb, out})) return false;
        return set_.encode(d, Steer, {agents, nb, out}, &p, sizeof p, p.info[0]);
    }
    static GpuCorridorParams steerParams(uint32_t agents, uint32_t nbBase, Real dt) {
        GpuCorridorParams p;
        p.info = {agents, 0, 0, 0};
        const uint64_t r = uint64_t(q16(dt)), e = uint64_t(q16(Real::fromRatio(1, 1000)));
        p.more = {0, 0, uint32_t(r), uint32_t(r >> 32)};
        p.eps = {uint32_t(e), uint32_t(e >> 32), nbBase, 0};
        return p;
    }
};

} // namespace nemi::nav
