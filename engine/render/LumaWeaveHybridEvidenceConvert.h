#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_rays.h"
#include "LumaWeaveHybridNativeAoFrame.h"
inline constexpr char unusedHybridEvidenceConvertMarker[]="";
namespace nemi::render::hybrid {
struct alignas(16) HybridEvidenceConvertParams{uint32_t counts[4];float settings[4];};
inline gfx::ComputeHandle createHybridEvidenceConvert(gfx::Device& dev){
 if(!dev.gpuHealthy()||!dev.supportsCompute()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::mixed_rays::oneDistance(),
  "Hybrid AO evidence conversion");
}
inline bool dispatchHybridEvidenceConvert(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer in,HybridLightingBuffer out,uint32_t count,float maxWidth,uint64_t budget){
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!count||count>budget||!(maxWidth>=0&&maxWidth<=1e6)||!in.handle.valid()||!out.handle.valid()||in.handle.id==out.handle.id||count>in.bytes/32||count>out.bytes/32)return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,in.handle);dev.setComputeBuffer(1,out.handle);
 HybridEvidenceConvertParams u{};u.counts[0]=count;u.settings[0]=maxWidth;dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(count);
}
template<class Order>
bool encodeHybridNativeAoGpu(gfx::Device& dev,HybridNativeRuntime& runtime,const RtFrameResources& scene,
 gfx::ComputeHandle generate,gfx::ComputeHandle convert,gfx::ComputeHandle resolve,
 HybridLightingBuffer receivers,HybridLightingBuffer ranges,HybridLightingBuffer evidence,HybridLightingBuffer output,
 uint32_t count,uint32_t samples,uint32_t frame,uint64_t completed,HybridNativePackParams params,float maxWidth,uint64_t budget,Order order){
 if(!convert.valid()||!(maxWidth>=0&&maxWidth<=1e6))return false;
 return encodeHybridNativeAoFrame(dev,runtime,scene,generate,resolve,receivers,ranges,evidence,output,count,samples,frame,completed,params,budget,
 [&](HybridLightingBuffer in,HybridLightingBuffer out,uint32_t n){return dispatchHybridEvidenceConvert(dev,convert,in,out,n,maxWidth,n);},order);
}
// Midpoint is a bounded approximation (error <= maxWidth/2), not exact distance.
// Caller chooses tolerance and retains runtime lease through submission.
}
