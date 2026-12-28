#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_surface.h"
#include "LumaWeaveHybridLightingDispatch.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridTextureQuery {
 float uvWidthSlope[4],distanceStretchGrazingExtent[4],mipBiasRange[4];
 uint32_t validity[4];
};
static_assert(sizeof(HybridTextureQuery)==64);
inline gfx::ComputeHandle createHybridTextureSample(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_surface::texels(),
  "Hybrid texture sample");
}
inline bool dispatchHybridTextureSample(gfx::Device& dev,gfx::ComputeHandle p,gfx::TextureHandle texture,HybridLightingBuffer queries,HybridLightingBuffer output,uint32_t count,uint64_t budget){
 if(!p.valid()||!texture.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!count||count>budget||!queries.handle.valid()||!output.handle.valid()||queries.handle.id==output.handle.id||count>queries.bytes/64||count>output.bytes/16)return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeTexture(0,texture);dev.setComputeBuffer(0,queries.handle);dev.setComputeBuffer(1,output.handle);
 uint32_t u[4]={count,0,0,0};dev.setComputeUniforms(u,sizeof u);return dev.dispatchChecked(count);
}
// One resident 2D texture per batch. Host certifies texture generation,
// mip interval, matching sampler repeat/linear policy and color space.
// Zero output on invalid query is not a valid material sample.
}
