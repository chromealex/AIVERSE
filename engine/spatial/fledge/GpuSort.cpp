#include "engine/spatial/GpuRadixSort.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"

namespace nemi::spatial {
using namespace fledge::detail;

GpuRadixPlan planGpuRadixSort(uint32_t count) {
    GpuRadixPlan p;
    int32_t starts[kRadixMaxLevels] = {}, sizes[kRadixMaxLevels] = {};
    const SmallMemory memory;
    const ::SortPlan got = nemi_fdg_gpu_sort_plan(count, kMaxGpuQueryEntries, {starts, kRadixMaxLevels}, {sizes, kRadixMaxLevels});
    if (!got.words) return p;
    p.count = count;
    p.blocks = uint32_t(got.groups);
    p.levels = uint32_t(got.levels);
    p.scratchWords = uint32_t(got.words);
    p.valid = true;
    for (size_t i = 0; i < p.levels; ++i) {
        p.offset[i] = uint32_t(starts[i]);
        p.length[i] = uint32_t(sizes[i]);
    }
    return p;
}

bool GpuRadixSort::sort(gfx::Device& d, gfx::BufferHandle a, gfx::BufferHandle b, gfx::BufferHandle scratch, uint32_t count, uint32_t keyBits,
                        gfx::BufferHandle& sorted) {
    sorted = {};
    if (owner_ != &d || keyBits > 32) return false;
    gfx::DeviceDoor door(d);
    static_assert(sizeof(kernels_[0]) == 4);
    const SmallMemory memory;
    sorted.id = uint32_t(nemi_fdg_gpu_sort(door.door(), {reinterpret_cast<uint32_t*>(kernels_.data()), int64_t(kernels_.size())}, int32_t(a.id), int32_t(b.id),
                                           int32_t(scratch.id), count, int32_t(keyBits), kMaxGpuQueryEntries));
    return sorted.valid();
}

} // namespace nemi::spatial
