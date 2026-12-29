#pragma once
#include "engine/compute/shaders/generated/radix_sort.h"
#include "GpuQuery.h"
#include <array>
#include <string>

namespace nemi::spatial {

// Stable GPU LSD radix sort of uint2 (key, value) pairs by key (4 bits per
// pass, 256 pairs per workgroup). Stability plus value-ordered input gives a
// (key, value) total order, so the result is unique and identical across
// backends. Per pass: digit counts per workgroup (digit-major), a multi-level
// exclusive scan, then a stable scatter. O(n) work per pass, no global
// atomics, no subgroup operations (portable to GLES 3.1 and Metal).
// The plan and the passes are in engine/fledge/gpu_sort.fdg.
inline constexpr uint32_t kRadixPairsPerGroup=256,kRadixDigits=16,kRadixMaxLevels=8;
struct GpuRadixPlan {
    uint32_t count=0,blocks=0,levels=0,scratchWords=0;
    std::array<uint32_t,kRadixMaxLevels> offset{},length{};
    bool valid=false;
};
GpuRadixPlan planGpuRadixSort(uint32_t count);
inline size_t gpuRadixScratchBytes(uint32_t count){return size_t(planGpuRadixSort(count).scratchWords)*4;}

namespace gpu_radix_detail {
enum class Pass:uint32_t{Count,Scan,Add,Scatter,Total};
struct alignas(16) Params {std::array<uint32_t,4> a{},b{};}; // of the scan and add kernels, for those that run them alone
} // namespace gpu_radix_detail

class GpuRadixSort {
    using Pass=gpu_radix_detail::Pass;
    std::array<gfx::ComputeHandle,size_t(Pass::Total)> kernels_{};
    gfx::Device* owner_=nullptr;
public:
    GpuRadixSort()=default;
    GpuRadixSort(const GpuRadixSort&)=delete;
    GpuRadixSort& operator=(const GpuRadixSort&)=delete;
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,3);}
    std::span<const gfx::ComputeHandle> kernels()const{return kernels_;}
    bool initialize(gfx::Device& d){
        if((owner_&&owner_!=&d)||!supported(d))return false;
        if(owner_==&d&&kernels_.back().valid())return true;
        owner_=&d;
        const compute::Kernel kernels[]={compute::radix_sort::count(),
            compute::radix_sort::scan(),
            compute::radix_sort::add(),
            compute::radix_sort::scatter()};
        static_assert(std::size(kernels)==size_t(Pass::Total));
        for(size_t i=0;i<kernels_.size();++i){
            kernels_[i]=gpu_query_detail::createKernel(d,kernels[i],"SPATIUM GPU radix sort");
            if(!kernels_[i].valid()){shutdown(d);return false;}
        }
        return true;
    }
    // Sorts `count` pairs by the low `keyBits` key bits, ping-ponging between
    // a and b; `sorted` receives the buffer that holds the result. Encoding
    // only (no completion). False: unusable result, caller falls back.
    bool sort(gfx::Device& d,gfx::BufferHandle a,gfx::BufferHandle b,gfx::BufferHandle scratch,
              uint32_t count,uint32_t keyBits,gfx::BufferHandle& sorted);
    void shutdown(gfx::Device& d){
        if(owner_!=&d)return;
        for(auto& k:kernels_){if(k.valid())d.destroyCompute(k);k={};}
        owner_=nullptr;
    }
};

} // namespace nemi::spatial
