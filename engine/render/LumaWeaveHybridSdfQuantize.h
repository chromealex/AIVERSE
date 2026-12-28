#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/field_words.h"
#include "LumaWeaveHybridSdfGpuDispatch.h"
namespace nemi::render::hybrid {
// Fixed host-selected scale; reduction reports maximum and invalid count.
// One word per pair avoids concurrent writes to packed INT16 samples.
struct alignas(16) SdfQuantizeParams {uint32_t count,mode,pad0,pad1;float scale,error,pad2,pad3;};
static_assert(sizeof(SdfQuantizeParams)==32);
inline gfx::ComputeHandle createSdfQuantizePipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy())return {};
 if(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)return {};
 return compute::createPipeline(dev,compute::field_words::packValues(),"SDF packed quantization");
}
inline bool dispatchSdfQuantize(gfx::Device& dev,gfx::ComputeHandle p,
 gfx::BufferHandle values,uint64_t valueBytes,gfx::BufferHandle words,uint64_t wordBytes,
 const SdfQuantizeParams& u){
 if(!p.valid()||!values.valid()||!words.valid()||values.id==words.id||
 !u.count||u.count>42875||u.mode>1||valueBytes<uint64_t(u.count)*4||
 !dev.supportsCompute()||!dev.gpuHealthy())return false;
 uint32_t n=u.mode==0?1:(u.count+1)/2;
 if(wordBytes<uint64_t(u.mode==0?2:n)*4)return false;
 if(u.mode==1&&(!(u.scale>0)||!std::isfinite(u.scale)||!std::isfinite(u.error)||u.error<0))return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,values);dev.setComputeBuffer(1,words);
 dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(n);
}
}
