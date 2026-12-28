#pragma once
#include "engine/compute/shaders/generated/jump_flood.h"
#include "JumpFlood.h"
#include "GpuQuery.h"

namespace nemi::spatial {

// GPU Jump Flooding (SPATIUM stage 44): the passes of jumpFloodReference on
// Metal/Vulkan/GLES 3.1 compute, ping-ponging two id buffers.
//   clear (ids = none) -> seed (one thread per seed, atomicMin of its id in
//   its cell) -> one step pass per jumpFloodSteps(...) -> distance pass.
// Integer distances and the total (dist2, id) order make the GPU ids and
// dist2 bit-identical to jumpFloodReference on every backend.
struct alignas(16) GpuJumpFloodParams {
    std::array<uint32_t,4> dims{}; // nx, ny, nz, cells
    std::array<uint32_t,4> info{}; // seeds, step, 0, 0
};
static_assert(sizeof(GpuJumpFloodParams)==32);
struct GpuJumpFloodBuffers {
    gfx::BufferHandle seeds;      // GpuJumpFloodSeed per seed
    gfx::BufferHandle idsA,idsB;  // uint per cell (ping-pong)
    gfx::BufferHandle dist2;      // uint per cell
};

namespace gpu_jfa_detail {
enum class Pass:uint32_t{Clear,Seed,Step,Dist,Total};
} // namespace gpu_jfa_detail

class GpuJumpFlood {
    using Pass=gpu_jfa_detail::Pass;
    std::array<gfx::ComputeHandle,size_t(Pass::Total)> kernels_{};
    gfx::Device* owner_=nullptr;
    bool encode(gfx::Device& d,Pass pass,std::initializer_list<gfx::BufferHandle> buffers,
                const GpuJumpFloodParams& p,uint32_t threads){
        if(!d.beginCompute(kernels_[size_t(pass)]))return false;
        uint32_t slot=0;for(auto h:buffers)d.setComputeBuffer(slot++,h);
        d.setComputeUniforms(&p,sizeof p);
        const bool ok=d.dispatchChecked(threads);d.endCompute();return ok;
    }
public:
    GpuJumpFlood()=default;
    GpuJumpFlood(const GpuJumpFlood&)=delete;
    GpuJumpFlood& operator=(const GpuJumpFlood&)=delete;
    static bool supported(const gfx::Device& d){
        return GpuFlatQuery::supported(d)&&(d.info().backend!=gfx::Backend::GLES3||d.supportsGlesComputeResources(3,0));
    }
    bool initialize(gfx::Device& d){
        if((owner_&&owner_!=&d)||!supported(d))return false;
        if(owner_==&d&&kernels_.back().valid())return true;
        owner_=&d;
        const compute::Kernel kernels[]={compute::jump_flood::clear(),
            compute::jump_flood::plant(),
            compute::jump_flood::jump(),
            compute::jump_flood::distances()};
        static_assert(std::size(kernels)==size_t(Pass::Total));
        for(size_t i=0;i<kernels_.size();++i){
            kernels_[i]=gpu_query_detail::createKernel(d,kernels[i],"SPATIUM GPU jump flood");
            if(!kernels_[i].valid()){shutdown(d);return false;}
        }
        return true;
    }
    // Encodes clear, seed, every step and the distance pass (no completion).
    // `ids` receives idsA or idsB, whichever holds the final nearest-seed ids;
    // b.dist2 holds the squared distances. seedCount >= 1.
    bool run(gfx::Device& d,const GpuJumpFloodBuffers& b,const JumpFloodGrid& g,uint32_t seedCount,
             JumpFloodVariant variant,gfx::BufferHandle& ids){
        ids={};
        if(owner_!=&d||!validJumpFloodGrid(g)||!seedCount||seedCount>kMaxGpuQueryEntries||!d.frameSerial())return false;
        for(auto k:kernels_)if(!k.valid())return false;
        const gfx::BufferHandle all[]={b.seeds,b.idsA,b.idsB,b.dist2};
        for(size_t i=0;i<4;++i)for(size_t j=0;j<i;++j)if(all[i]==all[j])return false;
        const uint32_t cells=g.cells();
        if(!gpu_query_detail::bufferFits(d,b.seeds,size_t(seedCount)*sizeof(GpuJumpFloodSeed))||
           !gpu_query_detail::bufferFits(d,b.idsA,size_t(cells)*4)||
           !gpu_query_detail::bufferFits(d,b.idsB,size_t(cells)*4)||
           !gpu_query_detail::bufferFits(d,b.dist2,size_t(cells)*4))return false;
        GpuJumpFloodParams p{};
        p.dims={g.nx,g.ny,g.nz,cells};p.info={seedCount,0,0,0};
        if(!encode(d,Pass::Clear,{b.idsA},p,cells))return false;
        if(!encode(d,Pass::Seed,{b.seeds,b.idsA},p,seedCount))return false;
        auto in=b.idsA,out=b.idsB;
        for(uint32_t k:jumpFloodSteps(g,variant)){
            p.info[1]=k;
            if(!encode(d,Pass::Step,{b.seeds,in,out},p,cells))return false;
            std::swap(in,out);
        }
        if(!encode(d,Pass::Dist,{b.seeds,in,b.dist2},p,cells))return false;
        ids=in;return true;
    }
    void shutdown(gfx::Device& d){
        if(owner_!=&d)return;
        for(auto& k:kernels_){if(k.valid())d.destroyCompute(k);k={};}
        owner_=nullptr;
    }
};

} // namespace nemi::spatial
