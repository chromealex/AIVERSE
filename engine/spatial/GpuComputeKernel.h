#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/compute/Pipeline.h"
#include "engine/gfx/Gfx.h"
#include "GpuQueryTypes.h"
#include <initializer_list>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace nemi::spatial {
namespace gpu_query_detail {

inline bool bufferFits(const gfx::Device& d,gfx::BufferHandle h,size_t bytes) {
    gfx::BufferInfo info{};
    return h.valid() && d.bufferInfo(h,info) &&
           info.computeStorageBindable && info.logicalBytes>=bytes;
}
inline gfx::ComputeHandle createKernel(gfx::Device& d,const char* msl,
                                      const char* glsl,const char* label,
                                      uint32_t mask) {
    gfx::ComputeDesc desc{};
    desc.msl=msl;desc.glsl=glsl;desc.label=label;
    desc.vulkanLayout=gfx::VulkanComputeLayout::StorageUniforms;
    desc.storageUniformSlots=9;
    desc.glesPortable=true;desc.glesBufferMask=mask;
    return d.createCompute(desc);
}
// Its buffers are bound at 0, 1, ... in the order of its parameters.
inline gfx::ComputeHandle createKernel(gfx::Device& d,const compute::Kernel& kernel,const char* label) {
    return compute::createPipeline(d,kernel,label);
}
} // namespace gpu_query_detail


// A set of compiled kernels with the encode/validation pattern every SPATIUM
// GPU twin uses: one owner device, distinct buffers, checked dispatch.
class GpuKernelSet {
    std::vector<gfx::ComputeHandle> kernels_;
    gfx::Device* owner_=nullptr;
public:
    GpuKernelSet()=default;
    GpuKernelSet(const GpuKernelSet&)=delete;
    GpuKernelSet& operator=(const GpuKernelSet&)=delete;
    gfx::Device* owner()const{return owner_;}
    bool ready(const gfx::Device& d)const{
        if(owner_!=&d||kernels_.empty())return false;
        for(auto k:kernels_)if(!k.valid())return false;
        return true;
    }
    // sources: {metal, glsl, buffer count} per kernel.
    struct Source {
        std::string metal,glsl;uint32_t buffers=0;
        Source(std::string metal_,std::string glsl_,uint32_t buffers_=0):metal(std::move(metal_)),glsl(std::move(glsl_)),buffers(buffers_){}
        Source(compute::Kernel k):metal(std::move(k.metal)),glsl(std::move(k.glsl)),buffers(k.buffers){} // from Fledge
    };
    bool initialize(gfx::Device& d,const std::vector<Source>& sources,const char* label){
        if(owner_&&owner_!=&d)return false;
        if(ready(d))return true;
        owner_=&d;kernels_.assign(sources.size(),{});
        for(size_t i=0;i<sources.size();++i){
            const uint32_t mask=sources[i].buffers>=32?0xffffffffu:((1u<<sources[i].buffers)-1u);
            kernels_[i]=gpu_query_detail::createKernel(d,sources[i].metal.c_str(),sources[i].glsl.c_str(),label,mask);
            if(!kernels_[i].valid()){shutdown(d);return false;}
        }
        return true;
    }
    bool create(gfx::Device& d,std::initializer_list<compute::Kernel> kernels,const char* label){
        if(owner_&&owner_!=&d)return false;
        if(ready(d))return true;
        owner_=&d;kernels_.clear();
        for(const auto& k:kernels){
            kernels_.push_back(gpu_query_detail::createKernel(d,k,label));
            if(!kernels_.back().valid()){shutdown(d);return false;}
        }
        return true;
    }
    std::span<const gfx::ComputeHandle> kernels()const{return kernels_;}
    bool encode(gfx::Device& d,size_t kernel,std::initializer_list<gfx::BufferHandle> buffers,const void* params,
                size_t paramBytes,uint32_t threads){
        return encode(d,kernel,buffers.begin(),buffers.size(),params,paramBytes,threads);
    }
    bool encode(gfx::Device& d,size_t kernel,const gfx::BufferHandle* buffers,size_t count,const void* params,
                size_t paramBytes,uint32_t threads,uint32_t rows=1){
        if(!ready(d)||kernel>=kernels_.size()||!threads||!rows||threads>kMaxGpuQueryEntries/rows)return false;
        if(!d.beginCompute(kernels_[kernel]))return false;
        for(uint32_t slot=0;slot<count;++slot)d.setComputeBuffer(slot,buffers[slot]);
        d.setComputeUniforms(params,paramBytes);
        const bool ok=d.dispatchChecked(threads,rows);d.endCompute();return ok;
    }
    // Zeroes the first words of a buffer with the kernel flat_query::reset.
    bool encodeReset(gfx::Device& d,size_t kernel,gfx::BufferHandle words,uint32_t count){
        const uint32_t params[4]={count,0,0,0};
        return encode(d,kernel,{words},params,sizeof params,count);
    }
    void shutdown(gfx::Device& d){
        if(owner_!=&d)return;
        for(auto& k:kernels_){if(k.valid())d.destroyCompute(k);k={};}
        kernels_.clear();owner_=nullptr;
    }
};

// True when no two handles are equal (SPATIUM buffers never alias).
inline bool gpuBuffersDistinct(std::initializer_list<gfx::BufferHandle> list){
    for(auto a=list.begin();a!=list.end();++a)for(auto b=list.begin();b!=a;++b)if(*a==*b)return false;
    return true;
}
// Whether the device can run a kernel with so many storage buffers (engine/fledge/box_gpu.fdg).
// resident: compute whose results come back only through readBufferAsync and fences (no blocking
// readBuffer): WebGPU in the web game (Device::supportsResidentCompute, docs/webgpu.md W6).
bool gpuKernelSupported(const gfx::Device& d,uint32_t storageBuffers,bool resident=false);

// One thread for each of numbers[0] directions; numbers[1]: cells, or the side of a face of a cube.
bool gpuSphereCells(gfx::Device& d,std::span<const gfx::ComputeHandle> kernels,std::initializer_list<gfx::BufferHandle> buffers,
                    const std::array<uint32_t,4>& numbers);

} // namespace nemi::spatial
