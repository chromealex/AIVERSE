#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_rays.h"
#include "LumaWeaveHybridAoWeighted.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridSoftContactReceiver {
 float positionRange[4],normalBias[4],light[4],settings[4];
 uint32_t mode[4]; // 0 directional toward light, 1 local position
};
static_assert(sizeof(HybridSoftContactReceiver)==80);
inline gfx::ComputeHandle createHybridSoftContactRays(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_rays::softContacts(),
  "Hybrid soft contact rays");
}
inline bool dispatchHybridSoftContactRays(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer receivers,HybridLightingBuffer rays,uint32_t receiversCount,uint32_t perReceiver,uint32_t frame,uint64_t budget){
 uint64_t total=uint64_t(receiversCount)*perReceiver;if(!perReceiver||perReceiver>256||total>UINT32_MAX)return false;uint32_t count=uint32_t(total);
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!count||count>budget||!receivers.handle.valid()||!rays.handle.valid()||receivers.handle.id==rays.handle.id||receiversCount>receivers.bytes/80||count>rays.bytes/32)return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,receivers.handle);dev.setComputeBuffer(1,rays.handle);uint32_t u[4]={count,perReceiver,frame,0};dev.setComputeUniforms(u,sizeof u);return dev.dispatchChecked(count);
}
// Local lights include spots after host cone/range culling. Invalid rays
// are unknown, not visible. Host supplies regional coordinates and bias.
}
