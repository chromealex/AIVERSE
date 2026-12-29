#pragma once
#include "GpuMortonBvhTypes.h"
#include "GpuRadixSort.h"
#include "GpuWideBvhQuery.h"

namespace nemi::spatial {

// Borrowed buffers. Build/refit output uses the existing wide traversal ABI.
// The owner must pin every source/scratch/output handle through completion
// and preserve the sorted key buffer for topology-stable refits.
struct GpuMortonBuffers {
    gfx::BufferHandle source{},keysA{},keysB{},leaves{},entries{},nodes{};
    // Optional: gpuRadixScratchBytes(count) bytes. When set, keys are sorted
    // by the stable GPU radix sort (8 linear passes) instead of the
    // log2(n)-pass merge sort. Same (key, ordinal) order either way.
    gfx::BufferHandle radixScratch{};
};
struct GpuMortonPermutation {
    const gfx::Device* device=nullptr;
    gfx::BufferHandle keys{};
    uint32_t count=0;
    uint64_t topologyRevision=0;
    bool valid()const{return device&&keys.valid()&&count&&topologyRevision;}
};

class GpuMortonBvhBuilder {
    GpuKernelSet set_;
    GpuRadixSort radix_;
    bool radixReady_=false;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,3);}
    bool initialize(gfx::Device& d);
    bool radixReady()const noexcept{return radixReady_;}
    // Domain affects sorting quality only. Exact leaf bounds determine hits.
    // False means no publication: partial encoding may already have occurred.
    // Budget is logical estimated work, not GPU cycles.
    bool build(gfx::Device& d,const GpuMortonBuffers& b,uint32_t count,
               const GpuBounds& domain,uint64_t topologyRevision,uint64_t workBudget,
               GpuMortonPermutation& out);
    // Refit preserves original ordinal permutation, skips key generation
    // and sorting; source count/identity must be certified by the caller.
    bool refit(gfx::Device& d,const GpuMortonBuffers& b,uint32_t count,
               const GpuMortonPermutation& perm,uint64_t topologyRevision,uint64_t workBudget);
    void shutdown(gfx::Device& d){
        if(set_.owner()!=&d)return;
        set_.shutdown(d);radix_.shutdown(d);radixReady_=false;
    }
};

} // namespace nemi::spatial
