// Portable VIVID compute owner helpers. The Vulkan specialization reuses
// the exact morph/packing bodies, with the existing buffer-push RHI ABI.
#pragma once
#include "engine/gfx/Gfx.h"
#include <string>
#include <string_view>

namespace aiverse::vivid {
inline std::string vividVulkanPushSource(std::string_view glsl){
    constexpr std::string_view prefix="#version 430\n";
    if(!glsl.starts_with(prefix)||glsl.find("VIVID_VULKAN_PUSH")==std::string_view::npos)return {};
    return std::string("#version 450\n#define VIVID_VULKAN_PUSH 1\n")+std::string(glsl.substr(prefix.size()));
}
inline gfx::ComputeHandle createVividCompute(gfx::Device& dev,const char* msl,const char* glsl,
                                             const char* label,uint32_t slots,bool writesVertexInput=false){
    gfx::ComputeDesc desc{msl,glsl,label};
    desc.writesVertexInput=writesVertexInput;
    if(dev.info().backend!=gfx::Backend::Vulkan)return dev.createCompute(desc);
    if(!glsl||!dev.supportsBufferPushConstantCompute(slots))return {};
    const auto source=vividVulkanPushSource(glsl);
    if(source.empty())return {};
    desc.glsl=source.c_str();desc.vulkanLayout=gfx::VulkanComputeLayout::BufferPushConstants;
    return dev.createCompute(desc);
}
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
} // namespace aiverse::vivid
