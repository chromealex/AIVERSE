#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/field_words.h"
#include "LumaWeaveHybridSdfQuantize.h"
namespace nemi::render::hybrid {
// One 64-lane group per brick; each lane processes a strided subset.
struct alignas(16) SdfReductionParams {uint32_t count,pad0,pad1,pad2;float error,pad3,pad4,pad5;};
static_assert(sizeof(SdfReductionParams)==32);
inline gfx::ComputeHandle createSdfReductionPipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy())return {};
 if(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)return {};
 return compute::createPipeline(dev,compute::field_words::facts(),"SDF parallel reduction");
}
inline bool dispatchSdfReduction(gfx::Device& dev,gfx::ComputeHandle p,
 gfx::BufferHandle values,uint64_t valueBytes,gfx::BufferHandle metadata,uint64_t metadataBytes,
 const SdfReductionParams& u){
 if(!p.valid()||!values.valid()||!metadata.valid()||values.id==metadata.id||
 !u.count||u.count>42875||valueBytes<uint64_t(u.count)*4||metadataBytes<16||
 !std::isfinite(u.error)||u.error<0||!dev.supportsCompute()||!dev.gpuHealthy())return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,values);dev.setComputeBuffer(1,metadata);dev.setComputeUniforms(&u,sizeof u);
 return dev.dispatchChecked(64);
}
}
