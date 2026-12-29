#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/render/shaders/generated/hybrid_pages.h"
#include "LumaWeaveHybridTextureSample.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridVirtualParams{uint32_t counts[4];float settings[4];};
inline gfx::ComputeHandle createHybridVirtual(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::hybrid_pages::samplePages(),"Hybrid indexed VT");
}
inline bool dispatchHybridVirtual(gfx::Device& dev,gfx::ComputeHandle p,gfx::TextureHandle atlas,gfx::TextureHandle table,HybridLightingBuffer queries,HybridLightingBuffer output,const HybridVirtualParams& u,uint64_t budget){
 uint32_t n=u.counts[0],layers=u.counts[1],levels=u.counts[2];
 if(!p.valid()||!atlas.valid()||!table.valid()||atlas.id==table.id||!dev.gpuHealthy()||!dev.supportsCompute()||!n||!layers||!levels||levels>32||layers>2147483647u/levels||n>budget/2||!(u.settings[0]>=0&&u.settings[0]<=32768)||!queries.handle.valid()||!output.handle.valid()||queries.handle.id==output.handle.id||n>queries.bytes/64||n>output.bytes/16)return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeTexture(0,atlas);dev.setComputeTexture(1,table);dev.setComputeBuffer(0,queries.handle);dev.setComputeBuffer(1,output.handle);dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(n);
}
// Indexed table only; host certifies matching atlas/table snapshot and extents.
// Clamp addressing, explicit virtual LOD, zero physical gradients (base page
// sampling). Zero fallback is not a residency certificate; feedback pending.
}
