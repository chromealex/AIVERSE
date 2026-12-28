#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/depth_levels.h"
#include "LumaWeaveHybridDepthDispatch.h"
#include "LumaWeaveHybridDepthResources.h"
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createDepthPipeline(gfx::Device& dev) {
    if(!dev.supportsCompute()||!dev.gpuHealthy()) return {};
    if(dev.info().backend!=gfx::Backend::Metal &&
       dev.info().backend!=gfx::Backend::Vulkan) return {};
    return compute::createPipeline(dev,compute::depth_levels::nearestAndFarthest(),"LumaWeave hybrid depth");
}
// Source must be a readable float depth image of key extent.
// Caller owns pipeline and resources, and must establish inter-dispatch
// visibility through the backend's compute encoder ordering.
inline bool buildDepthPyramid(gfx::Device& dev,gfx::ComputeHandle pipeline,
    gfx::TextureHandle source,const ViewResourceKey& key,DepthResources& resources) {
    if(!resources.matches(key)||!source.valid()||!pipeline.valid()) return false;
    uint32_t w=key.width,h=key.height;
    for(uint32_t i=0;i<resources.count();++i) {
        auto dst=resources.level(i);
        if(!dispatchDepthLevel(dev,pipeline,source,dst,w,h,key.reversedZ,i!=0))
            return false;
        source=dst;w=(w+1)/2;h=(h+1)/2;
    }
    return true;
}
}
