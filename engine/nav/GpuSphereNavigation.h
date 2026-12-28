#pragma once
#include "engine/compute/shaders/generated/sphere_lines.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "engine/spatial/GpuCubeSphere.h"
#include "engine/spatial/GpuGeodesicSphere.h"
#include "GpuGraphSearch.h"
#include "GpuCellSearch.h"
#include "SphereNavigation.h"
#include <array>
#include <string>
#include <vector>

namespace nemi::nav {

// GPU twins of planet navigation (SphereNavigation.h), bit-identical:
//  - A*, HPA* and flow fields need no kernel of their own: they are GpuCellSearch's step-table kernels over the
//    tables SphereNavigation bakes. A*: Search over stepTable() with the Table heuristic heuristicTable(goal)
//    (gpuSpherePathQuery). Flow field: seeded Search (no heuristic, no goal) over reverseTable(): g = value
//    (gpuSphereFlowQuery); descent: GpuCellSearch Descent over stepTable() (step index == flowStep). HPA*: the
//    intra-cluster costs fromS / toT are seeded Searches over clusterTable(c, reverse), the abstract route is a
//    Search over SphereHpaPlan::route (Table heuristic route.heur), each refinement stretch an A* query.
//  - Great-circle line of sight, one thread per (a, b) query and one dispatch per batch (kernel LineCube or
//    LineGeodesic): n = floor(chord * kSphereLineSamplesPerStep / minStepChord) + 1 (exact 64-bit isqrt, 0 past
//    maxSamples), sample i = A (n - i) + B i mapped with cell_of of cube_sphere.fdg / geodesic_sphere.fdg
//    (the functions GpuCubeSphere / GpuGeodesicSphere run), each new cell entered by
//    a surface step of surfaceTable() (packed with GpuCellData at word 0). Results uvec4 (clear, stop, cost,
//    entered) == lineWalk (n past maxSamples: not clear, stop a, like lineWalk).
//    Smoothing: one batch with every candidate (i, j) of the string-pulling window gives the visibility the CPU's
//    shortcutVisible uses, so stringPullIndices on GPU results keeps the same vertices (see the fixture).

using spatial::GpuKernelSet;
using spatial::gpuBuffersDistinct;
using spatial::gpuKernelSupported;
using spatial::kMaxGpuQueryEntries;

struct alignas(16) GpuSphereLineParams {
    std::array<uint32_t, 4> info{};    // queries, cube face size or geodesic cell count, minStepChord, samples per step
    std::array<uint32_t, 4> extra{};   // max samples, 0, 0, 0
};
inline GpuSphereLineParams gpuSphereLineParams(const SphereNavigation& nav, uint32_t queries) {
    GpuSphereLineParams p;
    uint32_t topo = uint32_t(nav.cellCount());
    if (const auto* cube = dynamic_cast<const spatial::CubeSphereTopology*>(&nav.topology())) topo = uint32_t(cube->cubeSphere().faceSize());
    p.info = {queries, topo, nav.minStepChord(), kSphereLineSamplesPerStep};
    p.extra = {kSphereLineMaxSamples, 0, 0, 0};
    return p;
}
// Cell centres as uvec4 {x, y, z, 0} (int bits).
inline std::vector<std::array<uint32_t, 4>> packGpuSphereCentres(const SphereNavigation& nav) {
    std::vector<std::array<uint32_t, 4>> c;
    for (int i = 0; i < nav.cellCount(); ++i) { const auto& x = nav.centre(i); c.push_back({uint32_t(x[0]), uint32_t(x[1]), uint32_t(x[2]), 0u}); }
    return c;
}
// A* query over a step table packed at tableAt (the heuristic table is appended to data).
inline GpuCellQuery gpuSpherePathQuery(GpuCellData& data, uint32_t tableAt, uint32_t nodes, const std::vector<uint32_t>& heur, int start, int goal,
                                       uint32_t maxSettled = 0xffffffffu) {
    GpuCellQuery q;
    q.first = tableAt; q.nodes = nodes; q.start = uint32_t(start); q.goal = uint32_t(goal); q.maxSettled = maxSettled;
    q.heuristic = uint32_t(GpuCellHeuristic::Table); q.heurArg = data.add(heur);
    return q;
}
// Multi-source Dijkstra over a (reverse) step table: g of the query == the flow field values / cluster costs.
inline GpuCellQuery gpuSphereSeedQuery(GpuCellData& data, uint32_t tableAt, uint32_t nodes, const std::vector<int>& sources) {
    std::vector<std::array<uint32_t, 2>> seeds;
    for (int s : sources) seeds.push_back({uint32_t(s), 0u});
    GpuCellQuery q;
    q.first = tableAt; q.nodes = nodes; q.start = sources.empty() ? 0u : uint32_t(sources[0]); q.goal = kGpuCellNone;
    q.seedCount = uint32_t(seeds.size()); q.seeds = data.add(seeds);
    q.heuristic = uint32_t(GpuCellHeuristic::None);
    return q;
}

class GpuSphereLines {
    GpuKernelSet set_;
public:
    enum Kernel : uint32_t { LineCube, LineGeodesic };
    static bool supported(const gfx::Device& d) { return gpuKernelSupported(d, 7); }
    bool initialize(gfx::Device& d) { return supported(d) && set_.initialize(d, {compute::sphere_lines::lineCube(), compute::sphere_lines::lineGeodesic()}, "NAV GPU sphere lines"); }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
    // Cube sphere. centres: packGpuSphereCentres; surface: surfaceTable() packed with GpuCellData at word 0;
    // warp: spatial::packGpuCubeSphereWarp; results: queries x 16 bytes.
    bool encodeCube(gfx::Device& d, gfx::BufferHandle centres, gfx::BufferHandle queries, gfx::BufferHandle surface, gfx::BufferHandle warp,
                    gfx::BufferHandle results, const GpuSphereLineParams& p) {
        if (!p.info[0] || !p.info[2] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({centres, queries, surface, warp, results})) return false;
        return set_.encode(d, LineCube, {centres, queries, surface, warp, results}, &p, sizeof p, p.info[0]);
    }
    // Geodesic sphere: faces / first / adj from spatial::packGpuGeodesicSphere (its centres are `centres`).
    bool encodeGeodesic(gfx::Device& d, gfx::BufferHandle centres, gfx::BufferHandle queries, gfx::BufferHandle surface, gfx::BufferHandle faces,
                        gfx::BufferHandle first, gfx::BufferHandle adj, gfx::BufferHandle results, const GpuSphereLineParams& p) {
        if (!p.info[0] || !p.info[2] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({centres, queries, surface, faces, first, adj, results}))
            return false;
        return set_.encode(d, LineGeodesic, {centres, queries, surface, faces, first, adj, results}, &p, sizeof p, p.info[0]);
    }
};

} // namespace nemi::nav
