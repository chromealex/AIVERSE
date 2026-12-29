#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_screen.h"
#include "../gfx/Gfx.h"
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createResolvePipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy())return {};
 if(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)return {};
 return compute::createPipeline(dev,compute::mixed_screen::colours(),
  "LumaWeave hybrid resolve");
}
}
