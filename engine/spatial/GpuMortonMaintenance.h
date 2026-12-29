#pragma once
#include "GpuMortonBvhBuild.h"
#include "GpuMortonMaintenanceTypes.h"

namespace nemi::spatial {

// Trusted receipt from a built Morton snapshot. Caller retains the original
// permutation and all buffers, and must invalidate receipt on topology
// change, buffer reuse or destruction. Exclusive write lease is mandatory.
struct GpuMortonDirtyBinding {
    GpuMortonPermutation permutation{};
    gfx::BufferHandle inverse{},entries{},nodes{};
    bool valid()const{return permutation.valid()&&inverse.valid()&&entries.valid()&&nodes.valid();}
};
struct GpuMortonDirtyBuffers {
    gfx::BufferHandle source{},dirtyOrdinals{},flags{};
};

class GpuMortonMaintenance {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,4);}
    bool initialize(gfx::Device& d);
    bool prepare(gfx::Device& d,const GpuMortonBuffers& built,
                 const GpuMortonPermutation& perm,gfx::BufferHandle inverse,
                 GpuMortonDirtyBinding& out);
    // Dirty ordinal list is complete for this source revision; duplicates
    // are safe. Invalid ordinals or an inconsistent inverse force a full
    // leaf refresh. All writes are exclusive and ordered in the same RHI
    // queue. On a partial encode failure, invalidate this snapshot.
    bool refit(gfx::Device& d,const GpuMortonDirtyBinding& binding,
               const GpuMortonDirtyBuffers& b,uint32_t dirtyCount,
               uint64_t topologyRevision,uint64_t workBudget);
    // Compress the trusted Morton topology. Only node records change; the
    // original exact entry buffer is reused by GpuQuantizedBvhQuery.
    bool compress(gfx::Device& d,const GpuMortonDirtyBinding& binding,
                  gfx::BufferHandle output,uint64_t topologyRevision,uint64_t workBudget);
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial
