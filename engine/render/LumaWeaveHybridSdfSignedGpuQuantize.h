#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/field_words.h"
#include "LumaWeaveHybridSdfReduction.h"
namespace nemi::render::hybrid {
// One workgroup per brick. Each lane owns complete packed words.
// Metadata: scale, conservative error, invalid count, sample count.
inline gfx::ComputeHandle createSdfSignedGpuQuantize(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::field_words::packSigned(),"Signed SDF quantization");
}
inline bool dispatchSdfSignedGpuQuantize(gfx::Device& dev,gfx::ComputeHandle p,
 gfx::BufferHandle intervals,uint64_t intervalBytes,gfx::BufferHandle packed,uint64_t packedBytes,
 gfx::BufferHandle metadata,uint64_t metadataBytes,const SdfReductionParams& u){
 uint64_t n=u.count;
 if(!p.valid()||!dev.supportsCompute()||!dev.gpuHealthy()||!intervals.valid()||!packed.valid()||!metadata.valid()||
 intervals.id==packed.id||intervals.id==metadata.id||packed.id==metadata.id||
 !n||n>42875||n>intervalBytes/8||(n+1)/2>packedBytes/4||metadataBytes<16||
 !std::isfinite(u.error)||u.error<0)return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,intervals);dev.setComputeBuffer(1,packed);dev.setComputeBuffer(2,metadata);
 dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(64);
}
// Caller certifies extraError for FP32 arithmetic, interval reduction,
// interpolation and decoding. Signed metadata must not enter unsigned pages.
}
