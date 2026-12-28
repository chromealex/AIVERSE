// Buffers of the VIVID kernels (engine/compute/shaders/vivid.fdg).
#pragma once
#include "engine/gfx/Gfx.h"
#include <cstdint>

namespace nemi::vivid {
inline bool vividComputeBufferFits(const gfx::Device& dev,gfx::BufferHandle h,size_t bytes){
    if(!h.valid()||!bytes)return false;
    if(dev.info().backend!=gfx::Backend::Vulkan)return true;
    gfx::BufferInfo info{};
    return dev.computeGeometryReadable(h)&&dev.bufferInfo(h,info)&&bytes<=info.logicalBytes;
}
inline gfx::BufferHandle allocateVividComputeBuffer(gfx::Device& dev,const gfx::BufferDesc& desc){
    const auto h=dev.createBuffer(desc);
    if(!vividComputeBufferFits(dev,h,desc.size)){
        if(h.valid())dev.destroyBuffer(h);
        return {};
    }
    return h;
}
// Vulkan needs a checked ordered upload to the same immutable weight buffer.
// Keep the existing Metal/GL dynamic path and its allocation semantics.
inline gfx::Usage vividWeightUsage(const gfx::Device& dev){
    return dev.info().backend==gfx::Backend::Vulkan?gfx::Usage::Immutable:gfx::Usage::Dynamic;
}
inline bool uploadVividWeights(gfx::Device& dev,gfx::BufferHandle h,const float* weights,size_t count){
    if(!count)return true;
    if(!h.valid()||!weights||count>SIZE_MAX/sizeof(float))return false;
    if(dev.info().backend==gfx::Backend::Vulkan)
        return dev.frameSerial()&&dev.gpuSubmissionFence()&&
               vividComputeBufferFits(dev,h,count*sizeof(float))&&
               dev.updateStorageBufferChecked(h,weights,count*sizeof(float));
    dev.updateBuffer(h,weights,count*sizeof(float));return dev.gpuHealthy();
}
} // namespace nemi::vivid
