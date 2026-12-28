#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/field_words.h"
#include "LumaWeaveHybridSdfReduction.h"
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createSdfAutoQuantizePipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy())return {};
 if(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)return {};
 return compute::createPipeline(dev,compute::field_words::packWithFacts(),"SDF automatic quantization");
}
// Caller orders reduction writes before this pass and preserves buffers until fence.
inline bool dispatchSdfAutoQuantize(gfx::Device& dev,gfx::ComputeHandle p,
 gfx::BufferHandle values,uint64_t valueBytes,gfx::BufferHandle words,uint64_t wordBytes,
 gfx::BufferHandle metadata,uint64_t metadataBytes,uint32_t count){
 if(!p.valid()||!values.valid()||!words.valid()||!metadata.valid()||
 values.id==words.id||values.id==metadata.id||words.id==metadata.id||
 !count||count>42875||valueBytes<uint64_t(count)*4||
 wordBytes<uint64_t((count+1)/2)*4||metadataBytes<16||
 !dev.supportsCompute()||!dev.gpuHealthy())return false;
 SdfReductionParams u{};u.count=count;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,values);dev.setComputeBuffer(1,words);dev.setComputeBuffer(2,metadata);
 dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked((count+1)/2);
}
}
