#pragma once
#include "engine/compute/shaders/generated/sphere_levels.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "GpuCellSearch.h"
#include "SphereNavigationLod.h"
#include <array>
#include <string>
#include <vector>

namespace nemi::nav {

// GPU twins of the level-of-detail planet search (SphereNavigationLod.h), bit-identical, one shader body for
// Vulkan / GLES / Metal:
//  - Parent maps: SPATIUM's GpuCubeSphere / GpuGeodesicSphere cellFromDir over the lower level's cell centres
//    (packGpuCubeSphereDir of cellDir), no kernel of its own.
//  - Aggregate, one thread per coarse cell: the coarse cost class from its fine members (members(l) CSR packed by
//    packGpuSphereMembers) and the fine classes (one uint per fine cell) == SphereNavigationLod::aggregateClass.
//  - Dilate, one thread per level cell and one dispatch per ring: out = in | any topology neighbour's in, over the
//    level's SphereSteps CSR (packGpuSphereNeighbours) == SphereNavigationLod::dilate.
//  - Mask, one thread per fine cell: the masked step table (a step whose ends are not both inside becomes u -> u,
//    same layout and costs) from a fine table packed with GpuCellData at word 0, fineToLevel and the level mask
//    == SphereNavigationLod::maskedTable (stepTable() for paths and descent, reverseTable() for flow fields).
//  - Searches: GpuCellSearch's Search kernel. Coarse route: gpuSpherePathQuery over the level's stepTable() with its
//    heuristicTable; corridor A*: gpuSpherePathQuery over the masked step table with the fine heuristicTable(goal)
//    (== findPathInCorridor); corridor flow field: gpuSphereSeedQuery over the masked reverse table
//    (== flowFieldInCorridor); descent: GpuCellSearch Descent over the masked step table (== flowStepInCorridor).
struct alignas(16) GpuSphereLodParams {
    std::array<uint32_t, 4> info{};    // threads (cells), 0, 0, 0
};
// CSR as one word buffer: first (n + 1 absolute word offsets), then the list.
inline std::vector<uint32_t> packGpuSphereCsr(const std::vector<uint32_t>& first, const std::vector<uint32_t>& list) {
    std::vector<uint32_t> w;
    const uint32_t base = uint32_t(first.size());
    for (uint32_t f : first) w.push_back(base + f);
    w.insert(w.end(), list.begin(), list.end());
    return w;
}
inline std::vector<uint32_t> packGpuSphereMembers(const SphereNavigationLod& lod, int level) {
    std::vector<uint32_t> first, cells;
    lod.members(level, first, cells);
    return packGpuSphereCsr(first, cells);
}
inline std::vector<uint32_t> packGpuSphereNeighbours(const SphereNavigation& nav) {
    const spatial::SphereSteps& s = nav.sphereSteps();
    std::vector<uint32_t> to(s.to.begin(), s.to.end());
    return packGpuSphereCsr(std::vector<uint32_t>(s.first.begin(), s.first.end()), to);
}

class GpuSphereLod {
    GpuKernelSet set_;
public:
    enum Kernel : uint32_t { Aggregate, Dilate, Mask };
    static bool supported(const gfx::Device& d) { return gpuKernelSupported(d, 4); }
    bool initialize(gfx::Device& d) { return supported(d) && set_.initialize(d, {compute::sphere_levels::aggregate(), compute::sphere_levels::dilate(), compute::sphere_levels::mask()}, "NAV GPU sphere LOD"); }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
    // p.info[0]: coarse cells. members: packGpuSphereMembers; fine: one uint class per fine cell; out: coarse cells x 4.
    bool encodeAggregate(gfx::Device& d, gfx::BufferHandle members, gfx::BufferHandle fine, gfx::BufferHandle out, const GpuSphereLodParams& p) {
        if (!p.info[0] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({members, fine, out})) return false;
        return set_.encode(d, Aggregate, {members, fine, out}, &p, sizeof p, p.info[0]);
    }
    // One ring. p.info[0]: level cells. neighbours: packGpuSphereNeighbours of the level.
    bool encodeDilate(gfx::Device& d, gfx::BufferHandle neighbours, gfx::BufferHandle in, gfx::BufferHandle out, const GpuSphereLodParams& p) {
        if (!p.info[0] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({neighbours, in, out})) return false;
        return set_.encode(d, Dilate, {neighbours, in, out}, &p, sizeof p, p.info[0]);
    }
    // p.info[0]: fine cells. table: GpuCellData with the fine table at word 0 (only); ancestors: fineToLevel(level);
    // mask: one uint per level cell; out: as many words as table.
    bool encodeMask(gfx::Device& d, gfx::BufferHandle table, gfx::BufferHandle ancestors, gfx::BufferHandle mask, gfx::BufferHandle out,
                    const GpuSphereLodParams& p) {
        if (!p.info[0] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({table, ancestors, mask, out})) return false;
        return set_.encode(d, Mask, {table, ancestors, mask, out}, &p, sizeof p, p.info[0]);
    }
};

} // namespace nemi::nav
