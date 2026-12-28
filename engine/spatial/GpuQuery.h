#pragma once
#include "engine/compute/shaders/generated/flat_query.h"
#include "GpuQueryTypes.h"
#include "engine/gfx/Gfx.h"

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
    return createKernel(d,kernel.metal.c_str(),kernel.glsl.c_str(),label,(1u<<kernel.buffers)-1u);
}
} // namespace gpu_query_detail

// Caller-owned RHI buffers: no extra scene authority or GPU-to-CPU readback.
// All handles must be live storage buffers, nonaliasing, retained until the
// last consumer fence. Use distinct outputs/counters per in-flight query.
struct GpuQueryBuffers {
    gfx::BufferHandle bounds{}, indices{}, counters{};
};

class GpuFlatQuery {
public:
    GpuFlatQuery()=default;
    GpuFlatQuery(const GpuFlatQuery&)=delete;
    GpuFlatQuery& operator=(const GpuFlatQuery&)=delete;

    static bool supported(const gfx::Device& d) { return supportedOn(d,false); }
    // resident: compute whose results come back only through readBufferAsync and fences (no blocking
    // readBuffer): WebGPU in the web game (Device::supportsResidentCompute, docs/webgpu.md W6).
    static bool supportedOn(const gfx::Device& d,bool resident) {
        if(!d.gpuHealthy()||!(resident?d.supportsResidentCompute():d.supportsCompute()))return false;
        switch(d.info().backend) {
        case gfx::Backend::Metal: return true;
        case gfx::Backend::Vulkan: return d.supportsStorageUniformCompute(9);
        // Vulkan GLSL translated offline to WGSL (docs/webgpu.md, W4); same StorageUniforms ABI.
        case gfx::Backend::WebGPU: return d.supportsStorageUniformCompute(9);
        case gfx::Backend::GLES3: return d.supportsGlesComputeResources(3,0);
        default: return false;
        }
    }

    // Explicit owner-thread lifecycle. No cross-device pipeline reuse.
    bool initialize(gfx::Device& d) {
        if(owner_ && owner_!=&d)return false;
        if(!supported(d))return false;
        if(reset_.valid()&&query_.valid())return true;
        owner_=&d;
        reset_=gpu_query_detail::createKernel(d,compute::flat_query::reset(),"SPATIUM query reset");
        query_=gpu_query_detail::createKernel(d,compute::flat_query::query(),"SPATIUM flat GPU query");
        if(!reset_.valid()||!query_.valid()){shutdown(d);return false;}
        return true;
    }

    // Record reset then query in the current ordered frame, outside render
    // encoders. True means encoding accepted, NOT GPU completion. False
    // invalidates this submission: use CPU fallback and do not consume output.
    bool dispatch(gfx::Device& d,const GpuQueryBuffers& b,const GpuQueryParams& p) {
        if(owner_!=&d||!reset_.valid()||!query_.valid()||!supported(d)||
           !validGpuQuery(p)||!d.frameSerial())return false;
        const size_t count=p.info[0];
        if(!gpu_query_detail::bufferFits(d,b.counters,sizeof(GpuQueryCounters)))
            return false;
        if(count && (b.counters==b.bounds||b.counters==b.indices||b.bounds==b.indices||
                     !gpu_query_detail::bufferFits(d,b.bounds,count*sizeof(GpuBounds))||
                     !gpu_query_detail::bufferFits(d,b.indices,count*sizeof(uint32_t))))
            return false;

        if(!d.beginCompute(reset_))return false;
        d.setComputeBuffer(0,b.counters);
        const std::array<uint32_t,4> resetInfo{4,0,0,0};
        d.setComputeUniforms(resetInfo.data(),sizeof(resetInfo));
        const bool cleared=d.dispatchChecked(4);
        d.endCompute();
        if(!cleared)return false;
        if(!count)return true;

        if(!d.beginCompute(query_))return false;
        d.setComputeBuffer(0,b.bounds);
        d.setComputeBuffer(1,b.indices);
        d.setComputeBuffer(2,b.counters);
        d.setComputeUniforms(&p,sizeof(p));
        const bool ok=d.dispatchChecked(p.info[0]);
        d.endCompute();
        return ok;
    }

    // Caller settles submitted work before shutdown, as with other RHI owners.
    void shutdown(gfx::Device& d) {
        if(owner_!=&d)return;
        if(query_.valid())d.destroyCompute(query_);
        if(reset_.valid())d.destroyCompute(reset_);
        query_={};reset_={};owner_=nullptr;
    }
private:
    gfx::Device* owner_=nullptr;
    gfx::ComputeHandle reset_{},query_{};
};

} // namespace nemi::spatial
