#pragma once
#include "engine/compute/shaders/generated/brick_paths.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "SparseVolumeHierarchy.h"
#include <algorithm>
#include <array>
#include <string>
#include <vector>

namespace nemi::nav {
using spatial::GpuKernelSet;
using spatial::gpuBuffersDistinct;
using spatial::gpuKernelSupported;
using spatial::kMaxGpuQueryEntries;

// GPU twins of SparseVolumeHierarchy.h, bit-identical with the CPU (Vulkan, OpenGL ES and Metal from one body):
//  - Costs, caps.z threads per cached cluster (dispatched in chunks, info.w = first cluster): the k x k intra-cluster cost
//    table (octile in a FreeBox, an integer Dijkstra over the 512 voxels of a Mixed brick from a node). Thread slot s of a
//    cluster computes rows s, s + caps.z, ... (caps.z = 0 or 1: one thread does every row; caps.z >= largest cluster: one
//    row per thread, the short submissions mobile GPUs need). Written to the dist buffer in the layout of
//    gpuSparseHierarchyDist (cluster order, row-major per cluster).
//  - Query, one thread per query: SparseVolumeHierarchy::findPath - start / goal rows, the abstract A* over voxel-keyed
//    nodes (node table + open-addressing hash; node ids in insertion order like the CPU, keys (f, h, id)), closed-form
//    clusters of absent bricks, off-mesh links with the LinkHeuristic bound, then refinement to the voxel path
//    (FreeBox walk, A* inside Mixed bricks). Reads the dist buffer written by Costs (or uploaded from the CPU).
// Entrance selection (which crossings each cached cluster has) stays on the CPU: the hierarchy's cluster data are
// packed once into the data buffer (gpuSparseHierarchyData), like the step tables of GpuCellSearch.h.
// Data buffer (uint): SparseNavVolume::gpuWords at 0; at hierBase: C, NN (nodes), X (crossings), then C keys (x, y, z),
// C + 1 node firsts, C kinds (1 FreeBox, 2 Mixed), C dist firsts, NN node words (local | (anchor + 1) << 9),
// NN + 1 cross firsts, X crossings (x, y, z, cost); at anchorBase: anchors (x, y, z); at linkBase: GridLinks::gpuSection.
// Queries: 2 uvec4 (sx, sy, sz, max expansions), (gx, gy, gz, inflate shift). Results: 2 uvec4 (found, expanded, voxel count,
// status), (cost, abstract node count, touched nodes, 0); status: 2 heap overflow, 4 path overflow, 8 solid end,
// 16 node table full, 32 row overflow. Path: uvec4 (x, y, z, link + 1) per voxel.
// Portability note (lavapipe / llvmpipe): both kernels touch every buffer before their first branch, and Costs keeps
// one code path for both brick kinds. Without that, llvmpipe treated buffer bindings first used inside divergent loops
// as per-lane values and dereferenced a null binding when such a block ran with no lane active (Vulkan only).
inline constexpr uint32_t kGpuSparseBrickHeap = 512u * 26u + 16u;   // pushes of one brick Dijkstra / A*

struct alignas(16) GpuSparseHierarchyParams {
    std::array<uint32_t, 4> info{};   // threads (clusters or queries), scratch stride, heap capacity, path capacity (Costs: first cluster)
    std::array<uint32_t, 4> sec{};    // hier base, anchor base, link base, links on
    std::array<uint32_t, 4> hier{};   // clusters, nodes, crossings, 0
    std::array<uint32_t, 4> caps{};   // node table capacity, hash capacity, row capacity, 0
};

struct GpuSparseHierarchyData {
    std::vector<uint32_t> words;
    uint32_t hierBase = 0, anchorBase = 0, linkBase = 0, linksOn = 0;
    uint32_t clusters = 0, nodes = 0, cross = 0, distWords = 0, maxClusterNodes = 0, edges = 0;
};

inline GpuSparseHierarchyData gpuSparseHierarchyData(const SparseVolumeHierarchy& h, const GridLinks* links) {
    GpuSparseHierarchyData d;
    d.words = h.volume().gpuWords();
    const auto& cl = h.clusters();
    d.hierBase = uint32_t(d.words.size());
    d.clusters = uint32_t(cl.size());
    for (const auto& c : cl) {
        d.nodes += uint32_t(c.nodes.size()); d.cross += uint32_t(c.cross.size()); d.distWords += uint32_t(c.dist.size());
        d.maxClusterNodes = std::max(d.maxClusterNodes, uint32_t(c.nodes.size()));
    }
    auto& w = d.words;
    w.push_back(d.clusters); w.push_back(d.nodes); w.push_back(d.cross);
    for (const auto& c : cl) for (int a = 0; a < 3; ++a) w.push_back(uint32_t(c.key[size_t(a)]));
    uint32_t nf = 0, df = 0, cf = 0;
    for (const auto& c : cl) { w.push_back(nf); nf += uint32_t(c.nodes.size()); }
    w.push_back(nf);
    for (const auto& c : cl) w.push_back(uint32_t(c.kind));
    for (const auto& c : cl) { w.push_back(df); df += uint32_t(c.dist.size()); }
    for (const auto& c : cl)
        for (size_t i = 0; i < c.nodes.size(); ++i) w.push_back(uint32_t(c.nodes[i]) | ((c.anchor[i] == kSparseNoAnchor ? 0u : c.anchor[i] + 1u) << 9));
    for (const auto& c : cl) {
        for (size_t i = 0; i < c.nodes.size(); ++i) w.push_back(cf + c.crossFirst[i]);
        cf += uint32_t(c.cross.size());
    }
    w.push_back(cf);
    for (const auto& c : cl) for (const auto& x : c.cross) { for (int a = 0; a < 3; ++a) w.push_back(uint32_t(x.to[size_t(a)])); w.push_back(x.cost); }
    d.anchorBase = uint32_t(w.size());
    for (const auto& a : h.anchors()) for (int k = 0; k < 3; ++k) w.push_back(uint32_t(a[size_t(k)]));
    d.linkBase = uint32_t(w.size());
    if (links && !links->empty()) { const auto s = links->gpuSection(); w.insert(w.end(), s.begin(), s.end()); d.linksOn = 1; d.edges = uint32_t(links->edgeCount()); }
    else w.push_back(0);
    return d;
}
// The CPU intra-cluster tables in the dist buffer layout.
inline std::vector<uint32_t> gpuSparseHierarchyDist(const SparseVolumeHierarchy& h) {
    std::vector<uint32_t> w;
    for (const auto& c : h.clusters()) w.insert(w.end(), c.dist.begin(), c.dist.end());
    if (w.empty()) w.push_back(0);
    return w;
}
inline uint32_t gpuSparseCostStride() { return 512u; }
inline uint32_t gpuSparseQueryStride(uint32_t nodeCap, uint32_t hashCap, uint32_t rowCap, uint32_t edges) {
    return 7u * nodeCap + hashCap + 2u * rowCap + 1u + 1024u + 192u + 2u * edges + nodeCap;
}
inline GpuSparseHierarchyParams gpuSparseHierarchyParams(const GpuSparseHierarchyData& d, uint32_t threads, uint32_t stride, uint32_t heapCap,
                                                         uint32_t pathCap = 0, uint32_t nodeCap = 0, uint32_t hashCap = 0, uint32_t rowCap = 0) {
    GpuSparseHierarchyParams p;
    p.info = {threads, stride, heapCap, pathCap};
    p.sec = {d.hierBase, d.anchorBase, d.linkBase, d.linksOn};
    p.hier = {d.clusters, d.nodes, d.cross, 0};
    p.caps = {nodeCap, hashCap, rowCap, 0};
    return p;
}

class GpuSparseVolumeHierarchy {
    GpuKernelSet set_;
public:
    enum Kernel : uint32_t { Costs, Query };
    static bool supported(const gfx::Device& d) { return gpuKernelSupported(d, 7); }
    bool initialize(gfx::Device& d) { return supported(d) && set_.initialize(d, {compute::brick_paths::costsWithin(), compute::brick_paths::search()}, "NAV GPU sparse hierarchy"); }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
    // p.info: clusters in this dispatch, scratch stride (>= gpuSparseCostStride), heap capacity (>= kGpuSparseBrickHeap),
    // first cluster; p.caps.z: row slots per cluster (0 = 1). Thread t computes cluster first + t / slots, rows t % slots
    // + n * slots; scratch and heap are per thread. Dispatch large hierarchies in chunks to bound the scratch and keep
    // each submission short on mobile GPUs (one row per thread: slots = gpuSparseHierarchyData::maxClusterNodes).
    bool encodeCosts(gfx::Device& d, gfx::BufferHandle data, gfx::BufferHandle dist, gfx::BufferHandle scratch, gfx::BufferHandle heap,
                     const GpuSparseHierarchyParams& p) {
        const uint64_t threads = uint64_t(p.info[0]) * std::max(p.caps[2], 1u);
        if (!p.info[0] || threads > kMaxGpuQueryEntries || p.info[1] < gpuSparseCostStride() || p.info[2] < kGpuSparseBrickHeap ||
            !gpuBuffersDistinct({data, dist, scratch, heap}))
            return false;
        return set_.encode(d, Costs, {data, dist, scratch, heap}, &p, sizeof p, uint32_t(threads));
    }
    // p.info: queries, scratch stride (gpuSparseQueryStride), heap capacity (>= kGpuSparseBrickHeap), path capacity (>= 1);
    // p.caps: node table capacity, hash capacity (> node capacity), row capacity (largest cached cluster).
    bool encodeQueries(gfx::Device& d, gfx::BufferHandle data, gfx::BufferHandle dist, gfx::BufferHandle queries, gfx::BufferHandle scratch,
                       gfx::BufferHandle heap, gfx::BufferHandle results, gfx::BufferHandle path, const GpuSparseHierarchyParams& p) {
        if (!p.info[0] || p.info[0] > kMaxGpuQueryEntries || p.info[2] < kGpuSparseBrickHeap || !p.info[3] || !p.caps[0] || p.caps[1] <= p.caps[0] ||
            !gpuBuffersDistinct({data, dist, queries, scratch, heap, results, path}))
            return false;
        return set_.encode(d, Query, {data, dist, queries, scratch, heap, results, path}, &p, sizeof p, p.info[0]);
    }
};

} // namespace nemi::nav
