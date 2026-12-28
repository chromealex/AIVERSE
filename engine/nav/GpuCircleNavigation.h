#pragma once
#include "engine/compute/shaders/generated/circles.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "engine/spatial/GpuFixedPoint.h"
#include "CircleNavigation.h"
#include "GpuGraphSearch.h"
#include <array>
#include <string>
#include <vector>

namespace nemi::nav {

// GPU twin of the circles algorithm (CircleNavigation.h), Q47.16 fixed point (GpuFixedPoint.h), bit-identical
// to buildCircleTables: the tangent visibility graph is built on the GPU, one thread per table slot.
//  - Nodes:  tangent points (pair and point candidates) and free points: position, angle (CORDIC atan2 in
//            turns, the FixedMath.h table), circle, valid (not inside another grown circle).
//  - Segs:   straight candidates (bitangents, point tangents, point-point): cost when no circle cuts them.
//  - Blocks: the two angles on circle i where circle j crosses it, per ordered pair.
//  - Arcs:   per node, the next node counter-clockwise on its circle by (angle, slot) and the arc cost
//            (0 when another circle crosses the arc or covers its middle).
// The search runs on the tables read back (CircleNavigation::route) or on the GPU graph twin
// (GpuGraphSearch.h) over the packed graph with the off-mesh links (withLinks).
// Buffers: inp uvec4 (2 per circle: centre, (r lo, r hi); then one per free point), nodes uvec4 (2 per slot:
// pos, (angle as int, circle, valid, 0)), seg uint, blk uvec4 per ordered pair (valid, angle 0, angle 1, 0),
// arcs uint (2 per slot: next, cost).
struct alignas(16) GpuCircleParams {
    std::array<uint32_t, 4> info{};   // circles, points, node slots, straight candidates
    std::array<uint32_t, 4> more{};   // skin lo, skin hi, 0, 0
};
struct GpuCircleBuffers { gfx::BufferHandle inp, nodes, seg, blk, arcs; };

namespace gpu_circle_detail {
inline std::array<uint32_t, 4> fx2(Real a, Real b) {
    const uint64_t x = uint64_t(q16(a)), y = uint64_t(q16(b));
    return {uint32_t(x), uint32_t(x >> 32), uint32_t(y), uint32_t(y >> 32)};
}
inline Real fxRead(uint32_t lo, uint32_t hi) { return fromQ16(int64_t(uint64_t(lo) | (uint64_t(hi) << 32))); }
} // namespace gpu_circle_detail

class GpuCircleNavigation {
    GpuKernelSet set_;
public:
    enum Kernel : uint32_t { Nodes, Segs, Blocks, Arcs };
    static bool supported(const gfx::Device& d) { return gpuKernelSupported(d, 4); }
    bool initialize(gfx::Device& d) { return supported(d) && set_.initialize(d, {compute::circles::points(), compute::circles::lines(), compute::circles::crossings(), compute::circles::arcs()}, "NAV GPU circles"); }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
    // Input words of T (circles already grown, free points: link ends then path ends) and the parameters.
    static std::vector<std::array<uint32_t, 4>> inputWords(const CircleTables& T) {
        std::vector<std::array<uint32_t, 4>> w;
        for (const auto& c : T.circles) { w.push_back(gpu_circle_detail::fx2(c.c.x, c.c.y)); w.push_back(gpu_circle_detail::fx2(c.r, Real{})); }
        for (const auto& p : T.points) w.push_back(gpu_circle_detail::fx2(p.x, p.y));
        if (w.empty()) w.push_back({0, 0, 0, 0});
        return w;
    }
    static GpuCircleParams params(const CircleTables& T, const CircleNavConfig& cfg) {
        GpuCircleParams p;
        p.info = {T.n, T.m, T.nodeCount(), T.segCount()};
        const uint64_t s = uint64_t(q16(cfg.skin));
        p.more = {uint32_t(s), uint32_t(s >> 32), 0, 0};
        return p;
    }
    // Buffer sizes in bytes: nodes 32 per slot, seg 4 per candidate, blk 16 per ordered pair, arcs 8 per slot.
    static std::array<size_t, 4> bytes(const CircleTables& T) {
        return {size_t(T.nodeCount()) * 32, size_t(T.segCount()) * 4, size_t(T.n) * T.n * 16, size_t(T.nodeCount()) * 8};
    }
    // Nodes, then segments and blocks, then arcs (one submit; dispatches are ordered).
    bool encode(gfx::Device& d, const GpuCircleBuffers& b, const GpuCircleParams& p) {
        const uint32_t n = p.info[0], nodes = p.info[2], segs = p.info[3];
        if (n > kCircleMaxCircles || p.info[1] > kCircleMaxPoints || !nodes || nodes > kMaxGpuQueryEntries || !gpuBuffersDistinct({b.inp, b.nodes, b.seg, b.blk, b.arcs})) return false;
        if (!set_.encode(d, Nodes, {b.inp, b.nodes}, &p, sizeof p, nodes)) return false;
        if (segs && !set_.encode(d, Segs, {b.inp, b.nodes, b.seg}, &p, sizeof p, segs)) return false;
        if (n && !set_.encode(d, Blocks, {b.inp, b.blk}, &p, sizeof p, n * n)) return false;
        return set_.encode(d, Arcs, {b.inp, b.nodes, b.blk, b.arcs}, &p, sizeof p, nodes);
    }
    // Fills the derived tables of T (n, m, circles, points set) from the read-back buffers.
    static void readTables(CircleTables& T, const std::vector<std::array<uint32_t, 4>>& nodes, const std::vector<uint32_t>& seg,
                           const std::vector<std::array<uint32_t, 4>>& blk, const std::vector<uint32_t>& arcs) {
        using gpu_circle_detail::fxRead;
        const uint32_t N = T.nodeCount(), n = T.n;
        T.pos.assign(N, Vec2{}); T.angle.assign(N, Real{}); T.circle.assign(N, kCircleNone); T.valid.assign(N, 0);
        T.arcNext.assign(N, kCircleNone); T.arcCost.assign(N, 0);
        for (uint32_t s = 0; s < N; ++s) {
            const auto& a = nodes[2 * s];
            const auto& h = nodes[2 * s + 1];
            T.pos[s] = {fxRead(a[0], a[1]), fxRead(a[2], a[3])};
            T.angle[s] = fromQ16(int64_t(int32_t(h[0])));
            T.circle[s] = h[1]; T.valid[s] = uint8_t(h[2]);
            T.arcNext[s] = arcs[2 * s]; T.arcCost[s] = arcs[2 * s + 1];
        }
        T.segCost.assign(seg.begin(), seg.begin() + T.segCount());
        T.block.assign(size_t(n) * n * 2, Real{}); T.blockValid.assign(size_t(n) * n, 0);
        for (size_t k = 0; k < size_t(n) * n; ++k) {
            T.blockValid[k] = uint8_t(blk[k][0]);
            T.block[2 * k] = fromQ16(int64_t(int32_t(blk[k][1])));
            T.block[2 * k + 1] = fromQ16(int64_t(int32_t(blk[k][2])));
        }
    }
};

} // namespace nemi::nav
