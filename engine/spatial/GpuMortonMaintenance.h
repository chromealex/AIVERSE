#pragma once
#include "GpuMortonMaintenanceTypes.h"
#include "GpuMortonBvhBuild.h"

namespace nemi::spatial {
namespace gpu_morton_maintenance_detail {
enum class Pass : uint32_t { Inverse,Clear,Mark,Leaves,Ancestors,Compress,Count };
} // namespace gpu_morton_maintenance_detail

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
    using Pass=gpu_morton_maintenance_detail::Pass;
    std::array<gfx::ComputeHandle,size_t(Pass::Count)> kernels_{};
    gfx::Device* owner_=nullptr;
    bool ready(gfx::Device& d)const{
        return owner_==&d&&kernels_.back().valid()&&supported(d)&&d.frameSerial();
    }
    static bool distinctFits(gfx::Device& d,std::span<const gfx::BufferHandle> h,
                             std::span<const size_t> bytes){
        for(size_t i=0;i<h.size();++i){
            if(!gpu_query_detail::bufferFits(d,h[i],bytes[i]))return false;
            for(size_t j=0;j<i;++j)if(h[i]==h[j])return false;
        }
        return true;
    }
    bool encode(gfx::Device& d,Pass pass,std::span<const gfx::BufferHandle> h,
                const MortonBvhPlan& plan,uint32_t dirty,uint32_t threads){
        if(!d.beginCompute(kernels_[size_t(pass)]))return false;
        for(size_t i=0;i<h.size();++i)d.setComputeBuffer(int(i),h[i]);
        gpu_morton_detail::BuildParams p{};
        p.info={plan.entries,plan.leaves,plan.roots,dirty};
        d.setComputeUniforms(&p,sizeof p);
        const bool ok=d.dispatchChecked(threads);d.endCompute();return ok;
    }
public:
    GpuMortonMaintenance()=default;
    GpuMortonMaintenance(const GpuMortonMaintenance&)=delete;
    GpuMortonMaintenance& operator=(const GpuMortonMaintenance&)=delete;
    static bool supported(const gfx::Device& d){return GpuGridQuery::supported(d);}
    bool initialize(gfx::Device& d){
        if((owner_&&owner_!=&d)||!supported(d))return false;
        if(owner_==&d&&kernels_.back().valid())return true;
        owner_=&d;
        const compute::Kernel kernels[]={compute::morton_tree::invert(),
            compute::morton_tree::clear(),
            compute::morton_tree::mark(),
            compute::morton_tree::updateLeaves(),
            compute::morton_tree::updateTrees(),
            compute::morton_tree::packNodes()};
        static_assert(std::size(kernels)==size_t(Pass::Count));
        for(size_t i=0;i<kernels_.size();++i){
            kernels_[i]=gpu_query_detail::createKernel(d,kernels[i],"SPATIUM Morton maintenance");
            if(!kernels_[i].valid()){shutdown(d);return false;}
        }
        return true;
    }
    bool prepare(gfx::Device& d,const GpuMortonBuffers& built,
                 const GpuMortonPermutation& perm,gfx::BufferHandle inverse,
                 GpuMortonDirtyBinding& out){
        out={};
        const auto p=planMortonBvh(perm.count);
        if(!ready(d)||!perm.valid()||perm.device!=&d||!p.valid||
           (perm.keys!=built.keysA&&perm.keys!=built.keysB))return false;
        const gfx::BufferHandle h[]={perm.keys,inverse,built.entries,built.nodes};
        const size_t bytes[]={size_t(p.entries)*8,size_t(p.entries)*4,
                              size_t(p.entries)*48,size_t(p.nodes)*48};
        if(!distinctFits(d,h,bytes))return false;
        // The inverse write must not overwrite any live build allocation.
        if(inverse==built.source||inverse==built.keysA||inverse==built.keysB||inverse==built.leaves)return false;
        if(!encode(d,Pass::Inverse,std::span(h).first(2),p,0,p.entries))return false;
        out={perm,inverse,built.entries,built.nodes};return true;
    }
    // Dirty ordinal list is complete for this source revision; duplicates
    // are safe. Invalid ordinals or an inconsistent inverse force a full
    // leaf refresh. All writes are exclusive and ordered in the same RHI
    // queue. On a partial encode failure, invalidate this snapshot.
    bool refit(gfx::Device& d,const GpuMortonDirtyBinding& binding,
               const GpuMortonDirtyBuffers& b,uint32_t dirtyCount,
               uint64_t topologyRevision,uint64_t workBudget){
        const auto p=planMortonBvh(binding.permutation.count);
        if(!ready(d)||!binding.valid()||binding.permutation.device!=&d||!p.valid||
           binding.permutation.topologyRevision!=topologyRevision||dirtyCount>p.entries)return false;
        if(!dirtyCount)return true;
        const auto cost=planMortonMaintenance(p,dirtyCount);
        if(cost.work>workBudget)return false;
        const gfx::BufferHandle h[]={b.source,b.dirtyOrdinals,b.flags,binding.inverse,
            binding.entries,binding.nodes,binding.permutation.keys};
        const size_t bytes[]={size_t(p.entries)*32,size_t(dirtyCount)*4,size_t(cost.flagBytes),
            size_t(cost.inverseBytes),size_t(p.entries)*48,size_t(p.nodes)*48,size_t(p.entries)*8};
        if(!distinctFits(d,h,bytes))return false;
        const gfx::BufferHandle clear[]={b.flags};
        const gfx::BufferHandle mark[]={b.dirtyOrdinals,binding.inverse,binding.entries,b.flags};
        const gfx::BufferHandle leaves[]={b.flags,b.source,binding.entries,binding.nodes};
        const gfx::BufferHandle ancestors[]={b.flags,binding.nodes};
        return encode(d,Pass::Clear,clear,p,dirtyCount,p.leaves+1)&&
               encode(d,Pass::Mark,mark,p,dirtyCount,dirtyCount)&&
               encode(d,Pass::Leaves,leaves,p,dirtyCount,p.leaves)&&
               encode(d,Pass::Ancestors,ancestors,p,dirtyCount,p.roots);
    }
    // Compress the trusted Morton topology. Only node records change; the
    // original exact entry buffer is reused by GpuQuantizedBvhQuery.
    bool compress(gfx::Device& d,const GpuMortonDirtyBinding& binding,
                  gfx::BufferHandle output,uint64_t topologyRevision,uint64_t workBudget){
        const auto p=planMortonBvh(binding.permutation.count);
        if(!ready(d)||!binding.valid()||binding.permutation.device!=&d||!p.valid||
           binding.permutation.topologyRevision!=topologyRevision||p.nodes>workBudget||
           output==binding.entries||output==binding.inverse||output==binding.permutation.keys)return false;
        const gfx::BufferHandle h[]={binding.nodes,output};
        const size_t bytes[]={size_t(p.nodes)*sizeof(GpuWideNode),size_t(p.nodes)*sizeof(GpuQuantizedNode)};
        if(!distinctFits(d,h,bytes))return false;
        return encode(d,Pass::Compress,h,p,0,p.roots);
    }
    void shutdown(gfx::Device& d){
        if(owner_!=&d)return;
        for(auto& kernel:kernels_){if(kernel.valid())d.destroyCompute(kernel);kernel={};}
        owner_=nullptr;
    }
};
} // namespace nemi::spatial
