#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/field_words.h"
#include "LumaWeaveHybridSdfReduction.h"
namespace nemi::render::hybrid {
// Convert intervals to upper endpoints and charge maximum interval width
// to the existing per-brick error. Unknown intervals remain invalid.
inline gfx::ComputeHandle createSdfIntervalReduction(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::field_words::pairFacts(),"SDF interval reduction");
}
inline bool dispatchSdfIntervalReduction(gfx::Device& dev,gfx::ComputeHandle p,
 gfx::BufferHandle intervals,uint64_t intervalBytes,gfx::BufferHandle values,uint64_t valueBytes,
 gfx::BufferHandle metadata,uint64_t metadataBytes,const SdfReductionParams& u){
 if(!p.valid()||!intervals.valid()||!values.valid()||!metadata.valid()||
 intervals.id==values.id||intervals.id==metadata.id||values.id==metadata.id||
 !u.count||u.count>42875||intervalBytes<uint64_t(u.count)*8||
 valueBytes<uint64_t(u.count)*4||metadataBytes<16||!std::isfinite(u.error)||u.error<0||
 !dev.supportsCompute()||!dev.gpuHealthy())return false;
 if(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,intervals);dev.setComputeBuffer(1,values);dev.setComputeBuffer(2,metadata);
 dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(64);
}
}
