#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_rays.h"
#include "LumaWeaveHybridAoWeighted.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridContactReceiver {
 float positionRange[4],normalBias[4],light[4],settings[4];
 uint32_t mode[4]; // 0 directional toward light, 1 local position
};
static_assert(sizeof(HybridContactReceiver)==80);
inline gfx::ComputeHandle createHybridContactRays(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_rays::contacts(),
  "Hybrid contact rays");
}
inline bool dispatchHybridContactRays(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer receivers,HybridLightingBuffer rays,uint32_t count,uint64_t budget){
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!count||count>budget||!receivers.handle.valid()||!rays.handle.valid()||receivers.handle.id==rays.handle.id||count>receivers.bytes/80||count>rays.bytes/32)return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,receivers.handle);dev.setComputeBuffer(1,rays.handle);uint32_t u[4]={count,0,0,0};dev.setComputeUniforms(u,sizeof u);return dev.dispatchChecked(count);
}
// Local lights include spots after host cone/range culling. Invalid rays
// are unknown, not visible. Host supplies regional coordinates and bias.
}
