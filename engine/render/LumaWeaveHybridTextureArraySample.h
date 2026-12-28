#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_surface.h"
#include "LumaWeaveHybridLightingDispatch.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridTextureArrayQuery {
 float uvWidthSlope[4],distanceStretchGrazingExtent[4],mipBiasRange[4];
 uint32_t validity[4];
};
static_assert(sizeof(HybridTextureArrayQuery)==64);
inline gfx::ComputeHandle createHybridTextureArraySample(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_surface::layerTexels(),
  "Hybrid array texture sample");
}
inline bool dispatchHybridTextureArraySample(gfx::Device& dev,gfx::ComputeHandle p,gfx::TextureHandle texture,HybridLightingBuffer queries,HybridLightingBuffer output,uint32_t count,uint32_t layers,uint64_t budget){
 if(!p.valid()||!texture.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!count||!layers||count>budget||!queries.handle.valid()||!output.handle.valid()||queries.handle.id==output.handle.id||count>queries.bytes/64||count>output.bytes/16)return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeTexture(0,texture);dev.setComputeBuffer(0,queries.handle);dev.setComputeBuffer(1,output.handle);
 uint32_t u[4]={count,layers,0,0};dev.setComputeUniforms(u,sizeof u);return dev.dispatchChecked(count);
}
// One resident 2D array per batch; validity.y is layer index. Host certifies texture generation,
// mip interval, matching sampler repeat/linear policy and color space.
// Zero output on invalid query is not a valid material sample.
}
