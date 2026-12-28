#pragma once
#include "engine/compute/shaders/generated/morton_tree.h"
#include "GpuMortonBvhTypes.h"
#include "GpuWideBvhQuery.h"
#include "GpuRadixSort.h"

namespace nemi::spatial {
namespace gpu_morton_detail {
enum class Pass : uint32_t { Keys,Merge,Scatter,Leaves,Roots,Count };
struct alignas(16) BuildParams {
    GpuBounds domain{};
    std::array<uint32_t,4> info{};
};
static_assert(sizeof(BuildParams)==48);
} // namespace gpu_morton_detail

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
    using Pass=gpu_morton_detail::Pass;
    std::array<gfx::ComputeHandle,size_t(Pass::Count)> kernels_{};
    gfx::Device* owner_=nullptr;
    GpuRadixSort radix_;
    bool radixReady_=false;
    bool encode(gfx::Device& d,Pass pass,gfx::BufferHandle a,gfx::BufferHandle b,
                gfx::BufferHandle c,const gpu_morton_detail::BuildParams& p,uint32_t threads){
        if(!d.beginCompute(kernels_[size_t(pass)]))return false;
        d.setComputeBuffer(0,a);d.setComputeBuffer(1,b);
        if(pass==Pass::Scatter)d.setComputeBuffer(2,c);
        d.setComputeUniforms(&p,sizeof p);
        const bool ok=d.dispatchChecked(threads);d.endCompute();return ok;
    }
    bool admit(gfx::Device& d,const GpuMortonBuffers& b,const MortonBvhPlan& p)const{
        if(owner_!=&d||!supported(d)||!d.frameSerial()||!p.valid||!p.entries)return false;
        for(auto kernel:kernels_)if(!kernel.valid())return false;
        const gfx::BufferHandle handles[]={b.source,b.keysA,b.keysB,b.leaves,b.entries,b.nodes};
        const size_t sizes[]={size_t(p.entries)*sizeof(GpuBounds),size_t(p.entries)*sizeof(MortonKey),
            size_t(p.entries)*sizeof(MortonKey),size_t(p.leaves)*sizeof(GpuWideNode),
            size_t(p.entries)*sizeof(GpuGridEntry),size_t(p.nodes)*sizeof(GpuWideNode)};
        for(size_t i=0;i<6;++i){
            if(!gpu_query_detail::bufferFits(d,handles[i],sizes[i]))return false;
            for(size_t j=0;j<i;++j)if(handles[i]==handles[j])return false;
        }
        return true;
    }
    bool materialize(gfx::Device& d,const GpuMortonBuffers& b,const MortonBvhPlan& plan,
                     gfx::BufferHandle keys){
        gpu_morton_detail::BuildParams p{};
        p.info={plan.entries,plan.leaves,plan.roots,plan.nodes};
        return encode(d,Pass::Scatter,b.source,keys,b.entries,p,plan.entries)&&
               encode(d,Pass::Leaves,b.entries,b.leaves,{},p,plan.leaves)&&
               encode(d,Pass::Roots,b.leaves,b.nodes,{},p,plan.roots);
    }
public:
    GpuMortonBvhBuilder()=default;
    GpuMortonBvhBuilder(const GpuMortonBvhBuilder&)=delete;
    GpuMortonBvhBuilder& operator=(const GpuMortonBvhBuilder&)=delete;
    static bool supported(const gfx::Device& d){return GpuFlatQuery::supported(d);}
    bool initialize(gfx::Device& d){
        if((owner_&&owner_!=&d)||!supported(d))return false;
        if(owner_==&d&&kernels_.back().valid())return true;
        owner_=&d;
        const compute::Kernel kernels[]={compute::morton_tree::keys(),
            compute::morton_tree::mergeRuns(),
            compute::morton_tree::place(),
            compute::morton_tree::leaves(),
            compute::morton_tree::trees()};
        static_assert(std::size(kernels)==size_t(Pass::Count));
        for(size_t i=0;i<kernels_.size();++i){
            kernels_[i]=gpu_query_detail::createKernel(d,kernels[i],"SPATIUM Morton BVH build");
            if(!kernels_[i].valid()){shutdown(d);return false;}
        }
        radixReady_=radix_.initialize(d);
        return true;
    }
    bool radixReady()const noexcept{return radixReady_;}
    // Domain affects sorting quality only. Exact leaf bounds determine hits.
    // False means no publication: partial encoding may already have occurred.
    // Budget is logical estimated work, not GPU cycles.
    bool build(gfx::Device& d,const GpuMortonBuffers& b,uint32_t count,
               const GpuBounds& domain,uint64_t topologyRevision,uint64_t workBudget,
               GpuMortonPermutation& out){
        out={};
        const auto plan=planMortonBvh(count);
        if(!validGpuBounds(domain)||!topologyRevision||plan.buildWork>workBudget||!admit(d,b,plan))return false;
        gpu_morton_detail::BuildParams p{};
        p.domain=domain;p.info={count,0,0,0};
        if(!encode(d,Pass::Keys,b.source,b.keysA,{},p,count))return false;
        auto input=b.keysA,output=b.keysB;
        if(b.radixScratch.valid()){
            for(auto h:{b.source,b.keysA,b.keysB,b.leaves,b.entries,b.nodes})if(h==b.radixScratch)return false;
            gfx::BufferHandle sorted{};
            if(!radixReady_||!radix_.sort(d,b.keysA,b.keysB,b.radixScratch,count,32,sorted))return false;
            input=sorted;
        }else for(uint32_t width=1;width<count;width*=2){
            p.info[1]=width;
            if(!encode(d,Pass::Merge,input,output,{},p,count))return false;
            std::swap(input,output);
        }
        if(!materialize(d,b,plan,input))return false;
        out={&d,input,count,topologyRevision};return true;
    }
    // Refit preserves original ordinal permutation, skips key generation
    // and sorting; source count/identity must be certified by the caller.
    bool refit(gfx::Device& d,const GpuMortonBuffers& b,uint32_t count,
               const GpuMortonPermutation& perm,uint64_t topologyRevision,uint64_t workBudget){
        const auto plan=planMortonBvh(count);
        if(!perm.valid()||perm.device!=&d||perm.count!=count||
           perm.topologyRevision!=topologyRevision||
           (perm.keys!=b.keysA&&perm.keys!=b.keysB)||
           plan.refitWork>workBudget||!admit(d,b,plan))return false;
        return materialize(d,b,plan,perm.keys);
    }
    void shutdown(gfx::Device& d){
        if(owner_!=&d)return;
        for(auto& kernel:kernels_){if(kernel.valid())d.destroyCompute(kernel);kernel={};}
        radix_.shutdown(d);radixReady_=false;
        owner_=nullptr;
    }
};
} // namespace nemi::spatial
