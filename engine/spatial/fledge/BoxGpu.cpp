// The searches of engine/spatial on a device: box_gpu.fdg, jump_flood.fdg, near_points.fdg.
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/candidate_mask.h"
#include "engine/compute/shaders/generated/flat_query.h"
#include "engine/compute/shaders/generated/grid_query.h"
#include "engine/compute/shaders/generated/jump_flood.h"
#include "engine/compute/shaders/generated/morton_tree.h"
#include "engine/compute/shaders/generated/neighbour_grid.h"
#include "engine/compute/shaders/generated/ray_boxes.h"
#include "engine/compute/shaders/generated/wide_query.h"
#include "engine/fledge/Call.h"
#include "engine/spatial/GpuCandidateMask.h"
#include "engine/spatial/GpuJumpFlood.h"
#include "engine/spatial/GpuMortonMaintenance.h"
#include "engine/spatial/GpuNeighborGrid.h"
#include "engine/spatial/GpuRayQuery.h"

namespace nemi::spatial {
using namespace fledge::detail;

namespace {
static_assert(sizeof(gfx::ComputeHandle) == 4 && sizeof(gfx::BufferHandle) == 4);
fl_arr_u32 kernels(std::span<const gfx::ComputeHandle> k) { return {const_cast<uint32_t*>(reinterpret_cast<const uint32_t*>(k.data())), int64_t(k.size())}; }
struct Buffers {
    int32_t ids[8];
    int64_t count = 0;
    Buffers(std::initializer_list<gfx::BufferHandle> list) { for (auto h : list) ids[count++] = int32_t(h.id); }
    operator fl_arr_int() { return {ids, count}; }
};
template<class T> fl_arr_u32 words(const T& x) { return {const_cast<uint32_t*>(reinterpret_cast<const uint32_t*>(&x)), int64_t(sizeof x / 4)}; }
template<class T> fl_arr_f32 floats(const T& x) { return {const_cast<float*>(reinterpret_cast<const float*>(&x)), int64_t(sizeof x / 4)}; }

template<class Params> bool search(gfx::Device& d, const GpuKernelSet& set, BoxSearch what, std::initializer_list<gfx::BufferHandle> buffers, const Params& p) {
    if (!set.ready(d)) return false;
    gfx::DeviceDoor door(d);
    const SmallMemory memory;
    return nemi_fdg_box_gpu_search(door.door(), what, kernels(set.kernels()), Buffers(buffers), floats(p), words(p));
}
// The kernels of a set and after them those that sort.
std::vector<gfx::ComputeHandle> withSort(const GpuKernelSet& set, const GpuRadixSort& radix) {
    std::vector<gfx::ComputeHandle> all(set.kernels().begin(), set.kernels().end());
    all.insert(all.end(), radix.kernels().begin(), radix.kernels().end());
    return all;
}
} // namespace

bool gpuKernelSupported(const gfx::Device& d, uint32_t storageBuffers, bool resident) {
    gfx::DeviceDoor door(const_cast<gfx::Device&>(d)); // only asks
    return nemi_fdg_box_gpu_supported(door.door(), int32_t(storageBuffers), resident);
}
bool gpuSphereCells(gfx::Device& d, std::span<const gfx::ComputeHandle> k, std::initializer_list<gfx::BufferHandle> buffers, const std::array<uint32_t, 4>& numbers) {
    gfx::DeviceDoor door(d);
    const SmallMemory memory;
    return nemi_fdg_box_gpu_sphere(door.door(), kernels(k), Buffers(buffers), words(numbers));
}

bool GpuFlatQuery::initialize(gfx::Device& d) {
    return supported(d) && set_.create(d, {compute::flat_query::reset(), compute::flat_query::query()}, "SPATIUM flat GPU query");
}
bool GpuFlatQuery::dispatch(gfx::Device& d, const GpuQueryBuffers& b, const GpuQueryParams& p) {
    return search(d, set_, BoxSearch_Flat, {b.bounds, b.indices, b.counters}, p);
}
bool GpuGridQuery::initialize(gfx::Device& d) {
    return supported(d) && set_.create(d, {compute::flat_query::reset(), compute::grid_query::query()}, "SPATIUM grid query");
}
bool GpuGridQuery::dispatch(gfx::Device& d, const GpuGridBuffers& b, const GpuGridParams& p) {
    return search(d, set_, BoxSearch_Grid, {b.blocks, b.entries, b.indices, b.counters}, p);
}
template<bool Quantized> bool BasicGpuWideBvhQuery<Quantized>::initialize(gfx::Device& d) {
    return supported(d) && set_.create(d, {compute::flat_query::reset(), compute::wide_query::query()},
                                       Quantized ? "SPATIUM quantized wide BVH traversal" : "SPATIUM wide BVH traversal");
}
template<bool Quantized> bool BasicGpuWideBvhQuery<Quantized>::dispatch(gfx::Device& d, const GpuWideBuffers& b, const GpuWideParams& p) {
    return search(d, set_, Quantized ? BoxSearch_Small : BoxSearch_Wide, {b.nodes, b.entries, b.indices, b.counters}, p);
}
template class BasicGpuWideBvhQuery<false>;
template class BasicGpuWideBvhQuery<true>;

bool GpuCandidateMask::initialize(gfx::Device& d) {
    return supported(d) && set_.create(d, {compute::flat_query::reset(), compute::candidate_mask::mark()}, "SPATIUM candidate mask");
}
bool GpuCandidateMask::dispatch(gfx::Device& d, gfx::BufferHandle indices, gfx::BufferHandle counters, gfx::BufferHandle mask, uint32_t count) {
    if (!set_.ready(d)) return false;
    gfx::DeviceDoor door(d);
    const SmallMemory memory;
    return nemi_fdg_box_gpu_mark(door.door(), kernels(set_.kernels()), int32_t(indices.id), int32_t(counters.id), int32_t(mask.id), count);
}

bool GpuMortonBvhBuilder::initialize(gfx::Device& d) {
    if (!supported(d)) return false;
    if (set_.ready(d)) return true;
    if (!set_.create(d, {compute::morton_tree::keys(), compute::morton_tree::mergeRuns(), compute::morton_tree::place(), compute::morton_tree::leaves(), compute::morton_tree::trees()},
                     "SPATIUM Morton BVH build"))
        return false;
    radixReady_ = radix_.initialize(d);
    return true;
}
bool GpuMortonBvhBuilder::build(gfx::Device& d, const GpuMortonBuffers& b, uint32_t count, const GpuBounds& domain, uint64_t topologyRevision, uint64_t workBudget,
                                GpuMortonPermutation& out) {
    out = {};
    if (!set_.ready(d) || !topologyRevision) return false;
    const auto all = withSort(set_, radix_);
    gfx::DeviceDoor door(d);
    const SmallMemory memory;
    const gfx::BufferHandle keys{uint32_t(nemi_fdg_box_gpu_build(door.door(), kernels(all), Buffers{b.source, b.keysA, b.keysB, b.leaves, b.entries, b.nodes, b.radixScratch}, count,
                                                               floats(domain), workBudget))};
    if (!keys.valid()) return false;
    out = {&d, keys, count, topologyRevision};
    return true;
}
bool GpuMortonBvhBuilder::refit(gfx::Device& d, const GpuMortonBuffers& b, uint32_t count, const GpuMortonPermutation& perm, uint64_t topologyRevision, uint64_t workBudget) {
    if (!set_.ready(d) || !perm.valid() || perm.device != &d || perm.count != count || perm.topologyRevision != topologyRevision) return false;
    const auto all = withSort(set_, radix_);
    gfx::DeviceDoor door(d);
    const SmallMemory memory;
    return nemi_fdg_box_gpu_refit(door.door(), kernels(all), Buffers{b.source, b.keysA, b.keysB, b.leaves, b.entries, b.nodes}, count, int32_t(perm.keys.id), workBudget);
}

bool GpuMortonMaintenance::initialize(gfx::Device& d) {
    return supported(d) && set_.create(d, {compute::morton_tree::invert(), compute::morton_tree::clear(), compute::morton_tree::mark(), compute::morton_tree::updateLeaves(),
                                           compute::morton_tree::updateTrees(), compute::morton_tree::packNodes()},
                                       "SPATIUM Morton maintenance");
}
bool GpuMortonMaintenance::prepare(gfx::Device& d, const GpuMortonBuffers& built, const GpuMortonPermutation& perm, gfx::BufferHandle inverse, GpuMortonDirtyBinding& out) {
    out = {};
    if (!set_.ready(d) || !perm.valid() || perm.device != &d || (perm.keys != built.keysA && perm.keys != built.keysB)) return false;
    // The inverse write must not overwrite any live build allocation.
    if (inverse == built.source || inverse == built.keysA || inverse == built.keysB || inverse == built.leaves) return false;
    gfx::DeviceDoor door(d);
    const SmallMemory memory;
    if (!nemi_fdg_box_gpu_invert(door.door(), kernels(set_.kernels()), Buffers{perm.keys, inverse, built.entries, built.nodes}, perm.count)) return false;
    out = {perm, inverse, built.entries, built.nodes};
    return true;
}
bool GpuMortonMaintenance::refit(gfx::Device& d, const GpuMortonDirtyBinding& binding, const GpuMortonDirtyBuffers& b, uint32_t dirtyCount, uint64_t topologyRevision,
                                 uint64_t workBudget) {
    if (!set_.ready(d) || !binding.valid() || binding.permutation.device != &d || binding.permutation.topologyRevision != topologyRevision) return false;
    gfx::DeviceDoor door(d);
    const SmallMemory memory;
    return nemi_fdg_box_gpu_mend(door.door(), kernels(set_.kernels()), Buffers{b.source, b.dirtyOrdinals, b.flags, binding.inverse, binding.entries, binding.nodes, binding.permutation.keys},
                                 binding.permutation.count, dirtyCount, workBudget);
}
bool GpuMortonMaintenance::compress(gfx::Device& d, const GpuMortonDirtyBinding& binding, gfx::BufferHandle output, uint64_t topologyRevision, uint64_t workBudget) {
    if (!set_.ready(d) || !binding.valid() || binding.permutation.device != &d || binding.permutation.topologyRevision != topologyRevision || output == binding.entries ||
        output == binding.inverse || output == binding.permutation.keys)
        return false;
    gfx::DeviceDoor door(d);
    const SmallMemory memory;
    return nemi_fdg_box_gpu_pack(door.door(), kernels(set_.kernels()), int32_t(binding.nodes.id), int32_t(output.id), binding.permutation.count, workBudget);
}

bool GpuRayQuery::initialize(gfx::Device& d) { return supported(d) && set_.create(d, {compute::ray_boxes::firstHits()}, "SPATIUM GPU ray BVH"); }
bool GpuRayQuery::dispatch(gfx::Device& d, gfx::BufferHandle nodes, gfx::BufferHandle entries, gfx::BufferHandle rays, gfx::BufferHandle hits, const GpuRayParams& p) {
    if (!set_.ready(d)) return false;
    gfx::DeviceDoor door(d);
    const SmallMemory memory;
    return nemi_fdg_box_gpu_rays(door.door(), kernels(set_.kernels()), Buffers{nodes, entries, rays, hits}, words(p));
}

bool GpuJumpFlood::initialize(gfx::Device& d) {
    return supported(d) &&
           set_.create(d, {compute::jump_flood::clear(), compute::jump_flood::plant(), compute::jump_flood::jump(), compute::jump_flood::distances()}, "SPATIUM GPU jump flood");
}
bool GpuJumpFlood::run(gfx::Device& d, const GpuJumpFloodBuffers& b, const JumpFloodGrid& g, uint32_t seedCount, JumpFloodVariant variant, gfx::BufferHandle& ids) {
    ids = {};
    if (!set_.ready(d)) return false;
    gfx::DeviceDoor door(d);
    const SmallMemory memory;
    ids.id = uint32_t(nemi_fdg_flood_run(door.door(), kernels(set_.kernels()), Buffers{b.seeds, b.idsA, b.idsB, b.dist2}, g.nx, g.ny, g.nz, seedCount, FloodExtra(variant)));
    return ids.valid();
}

bool GpuNeighborGrid::initialize(gfx::Device& d) {
    if (!supported(d) || !radix_.initialize(d)) return false;
    return set_.create(d, {compute::neighbour_grid::keys(), compute::neighbour_grid::clear(), compute::neighbour_grid::findRanges(), compute::neighbour_grid::neighbours(),
                           compute::neighbour_grid::nearest()},
                       "SPATIUM GPU neighbour grid");
}
bool GpuNeighborGrid::build(gfx::Device& d, const GpuNeighborBuffers& b, const GpuNeighborParams& p, bool nearest) {
    if (!set_.ready(d)) return false;
    const auto all = withSort(set_, radix_);
    gfx::DeviceDoor door(d);
    const SmallMemory memory;
    return nemi_fdg_near_run(door.door(), kernels(all), Buffers{b.points, b.pairsA, b.pairsB, b.radixScratch, b.ranges, b.neighbors}, words(p), nearest);
}

} // namespace nemi::spatial
