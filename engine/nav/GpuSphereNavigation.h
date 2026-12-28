#pragma once
#include "engine/compute/shaders/generated/sphere_levels.h"
#include "engine/compute/shaders/generated/sphere_lines.h"
#include "engine/compute/shaders/generated/sphere_route.h"
#include "engine/fledge/SphereWays.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "engine/spatial/GpuGeodesicSphere.h"
#include "GpuGraphSearch.h"
#include "GpuCellSearch.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

namespace nemi::nav {

// GPU twins of the ways over a sphere (engine/fledge/SphereWays.h, spatial::GeodesicSphere), the same bit for bit except where said:
//  - Ways and fields need no kernel of their own: GpuCellSearch's Search over sphereSteps with sphereBounds as the heuristic
//    (gpuSphereWayQuery), or over the steps back from the goals (gpuSphereFieldQuery) and its Descent.
//  - GpuSphereLines: sphereWalks, one thread for each walk: {clear, stop, cost, entered}.
//  - GpuSphereLevels: costs of a coarser sphere; the marked coarse cells and those next to them; steps that stay in marked coarse
//    cells. With the searches above this is sphereWays with `coarseFirst`. The cell above a cell: spatial::GpuGeodesicSphere.
//  - GpuSphereRoutes: places on a route, and whether its pieces can be walked. The kernels calculate with 1/65536 and sphereRoute with
//    doubles, so places are the same to 0.001 and a walk may cut a corner between two cells differently.

using spatial::GpuKernelSet;
using spatial::gpuBuffersDistinct;
using spatial::gpuKernelSupported;
using spatial::kMaxGpuQueryEntries;

struct alignas(16) GpuSphereParams {
    std::array<uint32_t, 4> info{};
    std::array<uint32_t, 4> extra{};
};

// The distance between the nearest two cells.
inline uint32_t gpuSphereShortest(const spatial::GeodesicSphere& sphere) {
    const auto lengths = spatial::bakeSphereSteps(sphere).cost;
    return *std::min_element(lengths.begin(), lengths.end());
}

// `data` has the steps at word 0; the bounds go behind them.
inline GpuCellQuery gpuSphereWayQuery(GpuCellData& data, uint32_t cells, const std::vector<uint32_t>& bounds, int32_t start, int32_t goal,
                                      uint32_t most = UINT32_MAX) {
    GpuCellQuery q;
    q.nodes = cells; q.start = uint32_t(start); q.goal = uint32_t(goal); q.maxSettled = most;
    q.heuristic = uint32_t(GpuCellHeuristic::Table); q.heurArg = data.add(bounds);
    return q;
}
// Over SphereSteps::Back; goals without doubles.
inline GpuCellQuery gpuSphereFieldQuery(GpuCellData& data, uint32_t cells, std::span<const int32_t> goals) {
    std::vector<std::array<uint32_t, 2>> seeds;
    for (int32_t g : goals) seeds.push_back({uint32_t(g), 0u});
    GpuCellQuery q;
    q.nodes = cells; q.start = goals.empty() ? 0u : uint32_t(goals[0]); q.goal = kGpuCellNone;
    q.seedCount = uint32_t(seeds.size()); q.seeds = data.add(seeds);
    q.heuristic = uint32_t(GpuCellHeuristic::None);
    return q;
}

// Buffers of a sphere: the parts of spatial::packGpuGeodesicSphere and sphereSteps with SphereSteps::Ground.
struct GpuSphereBuffers {
    gfx::BufferHandle centres, faces, first, adj, steps;
};

class GpuSphereLines {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d) { return gpuKernelSupported(d, 7); }
    bool initialize(gfx::Device& d) { return supported(d) && set_.initialize(d, {compute::sphere_lines::lineGeodesic()}, "NAV GPU sphere lines"); }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
    static GpuSphereParams params(const spatial::GeodesicSphere& sphere, uint32_t lines) {
        return {{lines, uint32_t(sphere.cellCount()), gpuSphereShortest(sphere), 4}, {16383, 0, 0, 0}};
    }
    // lines: {first cell, last cell, 0, 0}; results: 16 bytes for each.
    bool encode(gfx::Device& d, const GpuSphereBuffers& s, gfx::BufferHandle lines, gfx::BufferHandle results, const GpuSphereParams& p) {
        if (!p.info[0] || !p.info[2] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({s.centres, lines, s.steps, s.faces, s.first, s.adj, results}))
            return false;
        return set_.encode(d, 0, {s.centres, lines, s.steps, s.faces, s.first, s.adj, results}, &p, sizeof p, p.info[0]);
    }
};

// A list for each cell as one buffer: where each list starts, then the lists.
inline std::vector<uint32_t> packGpuSphereLists(std::span<const uint32_t> first, std::span<const uint32_t> list) {
    std::vector<uint32_t> w;
    for (uint32_t f : first) w.push_back(uint32_t(first.size()) + f);
    w.insert(w.end(), list.begin(), list.end());
    return w;
}
inline std::vector<uint32_t> packGpuSphereMembers(const fledge::SphereLevel& level) {
    std::vector<uint32_t> first(level.costs.cost.size() + 1), list(level.above.size());
    for (uint32_t a : level.above) ++first[a + 1];
    for (size_t i = 1; i < first.size(); ++i) first[i] += first[i - 1];
    auto next = first;
    for (size_t c = 0; c < level.above.size(); ++c) list[next[level.above[c]]++] = uint32_t(c);
    return packGpuSphereLists(first, list);
}

class GpuSphereLevels {
    GpuKernelSet set_;
    enum Kernel : uint32_t { Aggregate, Dilate, Mask };
    bool encode(gfx::Device& d, Kernel k, std::initializer_list<gfx::BufferHandle> buffers, uint32_t cells) {
        const std::array<uint32_t, 4> info{cells, 0, 0, 0};
        return cells && cells <= kMaxGpuQueryEntries && gpuBuffersDistinct(buffers) && set_.encode(d, k, buffers, &info, sizeof info, cells);
    }
public:
    static bool supported(const gfx::Device& d) { return gpuKernelSupported(d, 4); }
    bool initialize(gfx::Device& d) {
        return supported(d) && set_.initialize(d, {compute::sphere_levels::aggregate(), compute::sphere_levels::dilate(), compute::sphere_levels::mask()},
                                               "NAV GPU sphere levels");
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
    // members: packGpuSphereMembers; fine: the cost of each fine cell; out: the cost of each of `cells` coarse cells.
    bool encodeCosts(gfx::Device& d, gfx::BufferHandle members, gfx::BufferHandle fine, gfx::BufferHandle out, uint32_t cells) {
        return encode(d, Aggregate, {members, fine, out}, cells);
    }
    // neighbours: packGpuSphereLists of the coarse sphere; marked and out: 0 or 1 for each cell.
    bool encodeWider(gfx::Device& d, gfx::BufferHandle neighbours, gfx::BufferHandle marked, gfx::BufferHandle out, uint32_t cells) {
        return encode(d, Dilate, {neighbours, marked, out}, cells);
    }
    // steps: sphereSteps of the fine sphere; above: SphereLevel::above; out: as many words as `steps`.
    bool encodeInside(gfx::Device& d, gfx::BufferHandle steps, gfx::BufferHandle above, gfx::BufferHandle marked, gfx::BufferHandle out, uint32_t cells) {
        return encode(d, Mask, {steps, above, marked, out}, cells);
    }
};

inline std::array<uint32_t, 2> packGpuSphereNumber(double v) {
    const uint64_t b = uint64_t(int64_t(std::floor(v * 65536.0 + 0.5)));
    return {uint32_t(b), uint32_t(b >> 32)};
}
inline std::vector<uint32_t> packGpuSphereRoute(const fledge::SphereRoute& route) {
    std::vector<uint32_t> w;
    const auto add = [&](double v) { const auto b = packGpuSphereNumber(v); w.insert(w.end(), b.begin(), b.end()); };
    for (const auto& p : route.pieces) {
        for (const auto* v : {&p.a, &p.b, &p.c, &p.axis}) for (double x : *v) add(x);
        for (double x : {p.weight, p.from, p.to, p.start, p.length}) add(x);
        w.push_back(uint32_t(p.kind)); w.push_back(0);
    }
    return w;
}
// Pieces of a route that are walked one after the other, from cell to cell.
struct GpuSpherePieces {
    uint32_t first = 0, count = 0, start = 0, end = 0;
};

class GpuSphereRoutes {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d) { return gpuKernelSupported(d, 7); }
    bool initialize(gfx::Device& d) {
        return supported(d) && set_.initialize(d, {compute::sphere_route::places(), compute::sphere_route::walkGeodesic()}, "NAV GPU sphere routes");
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
    static GpuSphereParams placesParams(const fledge::SphereRoute& route, uint32_t places) {
        const auto length = packGpuSphereNumber(route.length);
        return {{places, uint32_t(route.pieces.size()), 0, 0}, {length[0], length[1], 0, 0}};
    }
    // route: packGpuSphereRoute, at least one piece; distances: {packGpuSphereNumber, 0, 0}; results: 64 bytes for each: place, heading,
    // piece, 1 at the end and twice the kind of the piece.
    bool encodePlaces(gfx::Device& d, gfx::BufferHandle route, gfx::BufferHandle distances, gfx::BufferHandle results, const GpuSphereParams& p) {
        if (!p.info[0] || !p.info[1] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({route, distances, results})) return false;
        return set_.encode(d, 0, {route, distances, results}, &p, sizeof p, p.info[0]);
    }
    // Adds the walks to the words of the route.
    static GpuSphereParams walksParams(const spatial::GeodesicSphere& sphere, std::vector<uint32_t>& route, std::span<const GpuSpherePieces> walks) {
        const uint32_t at = uint32_t(route.size());
        for (const auto& x : walks) route.insert(route.end(), {x.first, x.count, x.start, x.end});
        return {{uint32_t(walks.size()), at, gpuSphereShortest(sphere), 4}, {uint32_t(sphere.cellCount()), 0, 0, 0}};
    }
    bool encodeWalks(gfx::Device& d, const GpuSphereBuffers& s, gfx::BufferHandle route, gfx::BufferHandle results, const GpuSphereParams& p) {
        if (!p.info[0] || !p.info[2] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({s.centres, route, s.steps, s.faces, s.first, s.adj, results}))
            return false;
        return set_.encode(d, 1, {s.centres, route, s.steps, s.faces, s.first, s.adj, results}, &p, sizeof p, p.info[0]);
    }
};

} // namespace nemi::nav
