#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_screen.h"
#include "engine/gfx/Gfx.h"
namespace nemi::render::hybrid {
// Inputs must be disjoint lighting lobes in linear HDR.
// specularWeight is the existing material BRDF weight, environment is the
// already weighted environment contribution, direct is the selected light only.
inline gfx::ComputeHandle createCompositePipeline(gfx::Device& dev,bool extended=false){
 if(!dev.supportsCompute()||!dev.gpuHealthy())return {};
 if(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)return {};
 return compute::createPipeline(dev,extended||dev.info().backend==gfx::Backend::Metal?compute::mixed_screen::composeGuided():compute::mixed_screen::compose(),
  "Hybrid PBR composite");
}
}
