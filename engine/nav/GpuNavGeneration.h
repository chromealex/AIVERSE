#pragma once
#include "engine/compute/shaders/generated/flat_query.h"
#include "engine/compute/shaders/generated/nav_layers.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "engine/nav/GpuGridNavigation.h"
#include "engine/nav/NavMeshGeneration.h"

namespace nemi::nav {

// GPU twin of NavMeshGeneration.h (NAV stage 2b). Every stage of GenField runs as a kernel over the same
// word layout (GenLayout) and window (GenWindows), so the buffer equals the CPU vector bit for bit:
//   Raster   one thread per column: every triangle in input order, exact clipped y range (64-bit corner
//            heights by binary search), Recast span merge in local arrays.
//   Filter, Open, Connect   one thread per column, same rules.
//   Erode    init, then Jacobi relaxation src -> dst (2 * radius + 2 passes, even, ends in dist 0; the
//            fixpoint is unique, so it equals the CPU Gauss-Seidel result), then final areas.
//   Regions  min-label propagation over both-way links in a tile, pairs of passes until a pair changes
//            nothing (counter 1).
//   Contours boundary edges with their next edge, vertex and neighbour region; loop leaders (smallest key)
//            by pointer jumping; the leader thread simplifies its loop.
// Buffers: geo (ivec4: vertices, triangles a b c area, boxes as two ivec4), hf (uint, GenLayout::total()
// words, persistent between rebuilds), ctr (4 uint: 0 span overflow, 1 region changes).
struct alignas(16) GpuNavGenParams {
    std::array<uint32_t, 4> info{};   // width, depth, K, T = 2 * radius
    std::array<int32_t, 4> agent{};   // agentHeight, agentClimb, sub, tile
    std::array<uint32_t, 4> win{};    // x0, z0, x1, z1 (inclusive)
    std::array<uint32_t, 4> misc{};   // triangles, boxes, parity, filter flags (1 low hanging, 2 ledges, 4 low height)
    std::array<uint32_t, 4> more{};   // height, contourError, triangle base, box base (ivec4 index in geo)
};
struct GpuNavGenBuffers { gfx::BufferHandle geo, hf, ctr; };

class GpuNavGeneration {
    GpuKernelSet set_;
    enum Kernel : uint32_t { Raster, Filter, Open, Connect, ErodeInit, ErodeStep, ErodeFinal, RegionInit, RegionStep, EdgeInit, EdgeJump, Simplify, Reset };
public:
    static bool supported(const gfx::Device& d) { return gpuKernelSupported(d, 3); }
    bool initialize(gfx::Device& d) { return supported(d) && set_.initialize(d, {compute::nav_layers::solids(), compute::nav_layers::filterFloors(), compute::nav_layers::floors(), compute::nav_layers::connect(), compute::nav_layers::erodeBegin(), compute::nav_layers::erode(), compute::nav_layers::erodeEnd(), compute::nav_layers::regionsBegin(), compute::nav_layers::regions(), compute::nav_layers::sidesBegin(), compute::nav_layers::sidesJump(), compute::nav_layers::simplify(), compute::flat_query::reset()}, "NAV GPU navmesh generation"); }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }

    // geo buffer contents for a snapped input.
    static std::vector<std::array<int32_t, 4>> geoWords(const GenInput& in) {
        std::vector<std::array<int32_t, 4>> g;
        for (const auto& v : in.verts) g.push_back({v.x, v.y, v.z, 0});
        for (const auto& t : in.tris) g.push_back({t.a, t.b, t.c, t.area});
        for (const auto& b : in.boxes) { g.push_back({b.x0, b.y0, b.z0, b.area}); g.push_back({b.x1, b.y1, b.z1, 0}); }
        if (g.empty()) g.push_back({0, 0, 0, 0});
        return g;
    }
    static GpuNavGenParams params(const GenConfig& c, const GenInput& in, const GenWindow& w) {
        GpuNavGenParams p;
        p.info = {uint32_t(c.width), uint32_t(c.depth), c.maxSpans, uint32_t(2 * c.agentRadius)};
        p.agent = {c.agentHeight, c.agentClimb, c.sub, c.tile};
        p.win = {uint32_t(w.x0), uint32_t(w.z0), uint32_t(w.x1), uint32_t(w.z1)};
        p.misc = {uint32_t(in.tris.size()), uint32_t(in.boxes.size()), 0,
                  (c.filterLowHanging ? 1u : 0u) | (c.filterLedges ? 2u : 0u) | (c.filterLowHeight ? 4u : 0u)};
        p.more = {uint32_t(c.height), uint32_t(c.contourError), uint32_t(in.verts.size()), uint32_t(in.verts.size() + in.tris.size())};
        return p;
    }
    static uint32_t threads(const GenWindow& w, uint32_t per) { return w.empty() ? 0u : uint32_t((w.x1 - w.x0 + 1) * (w.z1 - w.z0 + 1)) * per; }
    bool encode(gfx::Device& d, Kernel k, const GpuNavGenBuffers& b, const GpuNavGenParams& p, uint32_t threads) {
        if (!threads) return true;
        if (!gpuBuffersDistinct({b.geo, b.hf, b.ctr})) return false;
        switch (k) {
            case Reset: return set_.encodeReset(d, k, b.ctr, threads);
            case Raster: return set_.encode(d, k, {b.geo, b.hf, b.ctr}, &p, sizeof p, threads);
            case Open: return set_.encode(d, k, {b.geo, b.hf}, &p, sizeof p, threads);
            case RegionStep: return set_.encode(d, k, {b.hf, b.ctr}, &p, sizeof p, threads);
            default: return set_.encode(d, k, {b.hf}, &p, sizeof p, threads);
        }
    }
    // Raster .. erosion of GenWindows (counter 0 > 0 afterwards: span overflow).
    bool encodeField(gfx::Device& d, const GpuNavGenBuffers& b, const GenConfig& c, const GenInput& in, const GenWindows& ws) {
        const uint32_t K = c.maxSpans;
        auto P = [&](const GenWindow& w, uint32_t parity = 0) { auto p = params(c, in, w); p.misc[2] = parity; return p; };
        bool ok = encode(d, Reset, b, P(ws.erode), 4) &&
                  encode(d, Raster, b, P(ws.raster), threads(ws.raster, 1)) && encode(d, Filter, b, P(ws.filter), threads(ws.filter, 1)) &&
                  encode(d, Open, b, P(ws.open), threads(ws.open, 1)) && encode(d, Connect, b, P(ws.connect), threads(ws.connect, 1)) &&
                  encode(d, ErodeInit, b, P(ws.erode), threads(ws.erode, K));
        if (c.agentRadius > 0)
            for (uint32_t s = 0; ok && s < uint32_t(2 * c.agentRadius + 2); ++s) ok = encode(d, ErodeStep, b, P(ws.erode, s & 1u), threads(ws.erode, K));
        return ok && encode(d, ErodeFinal, b, P(ws.erode), threads(ws.erode, K));
    }
    bool encodeRegionInit(gfx::Device& d, const GpuNavGenBuffers& b, const GenConfig& c, const GenInput& in, const GenWindow& tiles) {
        return encode(d, RegionInit, b, params(c, in, tiles), threads(tiles, c.maxSpans));
    }
    // `pairs` pairs of region passes after resetting counter 1 (0 changes over a batch: converged).
    bool encodeRegionPairs(gfx::Device& d, const GpuNavGenBuffers& b, const GenConfig& c, const GenInput& in, const GenWindow& tiles, uint32_t pairs) {
        auto p = params(c, in, tiles);
        if (!encode(d, Reset, b, p, 4)) return false;
        for (uint32_t i = 0; i < 2 * pairs; ++i) { p.misc[2] = i & 1u; if (!encode(d, RegionStep, b, p, threads(tiles, c.maxSpans))) return false; }
        return true;
    }
    bool encodeContours(gfx::Device& d, const GpuNavGenBuffers& b, const GenConfig& c, const GenInput& in, const GenWindow& tiles) {
        auto p = params(c, in, tiles);
        const uint32_t n = threads(tiles, 4 * c.maxSpans);
        if (!encode(d, EdgeInit, b, p, n)) return false;
        // loops stay inside a tile: 2^rounds >= edges of a tile
        uint32_t rounds = 1;
        while ((uint64_t(1) << rounds) < uint64_t(c.tile) * uint64_t(c.tile) * 4u * c.maxSpans) ++rounds;
        rounds += rounds & 1u;
        for (uint32_t r = 0; r < rounds; ++r) { p.misc[2] = r & 1u; if (!encode(d, EdgeJump, b, p, n)) return false; }
        p.misc[2] = 0;
        return encode(d, Simplify, b, p, n);
    }
};

// Whole pipeline for GenWindows. submit(encode) runs `encode` (bool()) in a frame and waits for the GPU;
// readCounters(out) reads the four counters. Returns false on encode failure or span overflow.
template <class Submit, class ReadCounters>
inline bool gpuNavGenerate(gfx::Device& d, GpuNavGeneration& g, const GpuNavGenBuffers& b, const GenConfig& c, const GenInput& in,
                           const GenWindows& ws, Submit&& submit, ReadCounters&& readCounters, uint32_t* regionBatches = nullptr) {
    std::array<uint32_t, 4> ctr{};
    if (!submit([&] { return g.encodeField(d, b, c, in, ws) && g.encodeRegionInit(d, b, c, in, ws.tiles); })) return false;
    readCounters(ctr);
    if (ctr[0]) return false;
    uint32_t batches = 0;
    for (;;) {
        ++batches;
        if (!submit([&] { return g.encodeRegionPairs(d, b, c, in, ws.tiles, 8); })) return false;
        readCounters(ctr);
        if (!ctr[1] || batches > 1u + uint32_t(c.tile) * uint32_t(c.tile) * c.maxSpans) break;
    }
    if (regionBatches) *regionBatches = batches;
    return submit([&] { return g.encodeContours(d, b, c, in, ws.tiles); });
}

} // namespace nemi::nav
