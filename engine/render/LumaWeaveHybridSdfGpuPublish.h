#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/field_words.h"
#include "LumaWeaveHybridSdfAutoQuantize.h"
namespace nemi::render::hybrid {
// Destination is an inactive snapshot. Host reserves unique page and sample slots.
struct alignas(16) SdfPublishParams {
 uint32_t page,slot,count,pageCount;
 uint32_t generationLo,generationHi,revisionLo,revisionHi;
 uint32_t wordOffset,wordCapacity,pad0,pad1;
};
static_assert(sizeof(SdfPublishParams)==48);
inline gfx::ComputeHandle createSdfPublishPipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy())return {};
 if(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)return {};
 return compute::createPipeline(dev,compute::field_words::publish(),"SDF page publication");
}
inline bool dispatchSdfPublish(gfx::Device& dev,gfx::ComputeHandle p,
 gfx::BufferHandle words,uint64_t wordBytes,gfx::BufferHandle metadata,uint64_t metadataBytes,
 gfx::BufferHandle pages,uint64_t pageBytes,const SdfPublishParams& u){
 if(!p.valid()||!words.valid()||!metadata.valid()||!pages.valid()||
 words.id==metadata.id||words.id==pages.id||metadata.id==pages.id||
 !dev.supportsCompute()||!dev.gpuHealthy())return false;
 if(!u.count||u.count>42875||u.page>=u.pageCount||u.pageCount>UINT32_MAX/8||
 uint64_t(u.pageCount)*32>pageBytes||metadataBytes<16||
 uint64_t(u.wordCapacity)*4>wordBytes||!(u.generationLo||u.generationHi)||
 !(u.revisionLo||u.revisionHi))return false;
 uint64_t n=(u.count+1)/2;
 if(uint64_t(u.slot)*n!=u.wordOffset||uint64_t(u.wordOffset)+n>u.wordCapacity)return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,words);dev.setComputeBuffer(1,metadata);dev.setComputeBuffer(2,pages);
 dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(1);
}
}
