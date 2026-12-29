#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_screen.h"
#include "../gfx/Gfx.h"
namespace nemi::render::hybrid {
// mode 0: normalize original depth; 1: reduce original depth;
// 2: reduce normalized scratch; 3: copy normalized scratch.
inline gfx::ComputeHandle createStreamingDepthPipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy())return {};
 if(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)return {};
 return compute::createPipeline(dev,compute::mixed_screen::makeLevel(),
  "Hybrid streaming depth");
}
}
