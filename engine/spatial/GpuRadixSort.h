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
inline constexpr uint32_t kRadixPairsPerGroup=256,kRadixDigits=16,kRadixMaxLevels=8;
struct GpuRadixPlan {
    uint32_t count=0,blocks=0,levels=0,scratchWords=0;
    std::array<uint32_t,kRadixMaxLevels> offset{},length{};
    bool valid=false;
};
inline GpuRadixPlan planGpuRadixSort(uint32_t count){
    GpuRadixPlan p;
    if(!count||count>kMaxGpuQueryEntries)return p;
    p.count=count;p.blocks=(count+kRadixPairsPerGroup-1)/kRadixPairsPerGroup;
    uint64_t length=uint64_t(p.blocks)*kRadixDigits,offset=0;
    for(;;){
        if(p.levels==kRadixMaxLevels)return GpuRadixPlan{};
        p.offset[p.levels]=uint32_t(offset);p.length[p.levels]=uint32_t(length);++p.levels;
        offset+=length;
        if(length<=kRadixPairsPerGroup)break;
        length=(length+kRadixPairsPerGroup-1)/kRadixPairsPerGroup;
    }
    p.scratchWords=uint32_t(offset);p.valid=true;
    return p;
}
inline size_t gpuRadixScratchBytes(uint32_t count){return size_t(planGpuRadixSort(count).scratchWords)*4;}

namespace gpu_radix_detail {
enum class Pass:uint32_t{Count,Scan,Add,Scatter,Total};
struct alignas(16) Params {std::array<uint32_t,4> a{},b{};};
inline std::string replaceAll(std::string s,const std::string& from,const std::string& to){
    for(size_t at=s.find(from);at!=std::string::npos;at=s.find(from,at+to.size()))s.replace(at,from.size(),to);
    return s;
}
} // namespace gpu_radix_detail

class GpuRadixSort {
    using Pass=gpu_radix_detail::Pass;
    std::array<gfx::ComputeHandle,size_t(Pass::Total)> kernels_{};
    gfx::Device* owner_=nullptr;
    bool encode(gfx::Device& d,Pass pass,std::initializer_list<gfx::BufferHandle> buffers,
                const gpu_radix_detail::Params& p,uint32_t threads){
        if(!d.beginCompute(kernels_[size_t(pass)]))return false;
        uint32_t slot=0;for(auto h:buffers)d.setComputeBuffer(slot++,h);
        d.setComputeUniforms(&p,sizeof p);
        const bool ok=d.dispatchChecked(threads);d.endCompute();return ok;
    }
public:
    GpuRadixSort()=default;
    GpuRadixSort(const GpuRadixSort&)=delete;
    GpuRadixSort& operator=(const GpuRadixSort&)=delete;
    static bool supported(const gfx::Device& d){return GpuFlatQuery::supported(d);}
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
              uint32_t count,uint32_t keyBits,gfx::BufferHandle& sorted){
        sorted={};
        const auto plan=planGpuRadixSort(count);
        if(owner_!=&d||!plan.valid||!keyBits||keyBits>32||!d.frameSerial()||a==b||a==scratch||b==scratch||
           !gpu_query_detail::bufferFits(d,a,size_t(count)*8)||!gpu_query_detail::bufferFits(d,b,size_t(count)*8)||
           !gpu_query_detail::bufferFits(d,scratch,size_t(plan.scratchWords)*4))return false;
        for(auto k:kernels_)if(!k.valid())return false;
        auto in=a,out=b;
        for(uint32_t shift=0;shift<keyBits;shift+=4){
            gpu_radix_detail::Params p{};
            p.a={count,plan.blocks,shift,0};
            if(!encode(d,Pass::Count,{in,scratch},p,plan.blocks*64u))return false;
            for(uint32_t l=0;l<plan.levels;++l){
                p.b={plan.offset[l],plan.length[l],l+1<plan.levels?plan.offset[l+1]:0xffffffffu,0};
                if(!encode(d,Pass::Scan,{scratch},p,(plan.length[l]+255u)/256u*64u))return false;
            }
            for(uint32_t l=plan.levels-1;l-->0;){
                p.b={plan.offset[l],plan.length[l],plan.offset[l+1],0};
                if(!encode(d,Pass::Add,{scratch},p,plan.length[l]))return false;
            }
            if(!encode(d,Pass::Scatter,{in,out,scratch},p,plan.blocks*64u))return false;
            std::swap(in,out);
        }
        sorted=in;return true;
    }
    void shutdown(gfx::Device& d){
        if(owner_!=&d)return;
        for(auto& k:kernels_){if(k.valid())d.destroyCompute(k);k={};}
        owner_=nullptr;
    }
};

} // namespace nemi::spatial
