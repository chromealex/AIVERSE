#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/field_make.h"
#include "LumaWeaveHybridSdfHeightDispatch.h"
namespace nemi::render::hybrid {
// Mesh input is unsigned nearest distance, terrain input is interval.
// Missing coverage in either source is unknown, never empty.
struct alignas(16) SdfComposeParams {uint32_t counts[4];float settings[4];};
static_assert(sizeof(SdfComposeParams)==32);
inline gfx::ComputeHandle createSdfComposePipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::field_make::join(),"SDF terrain mesh composition");
}
inline bool dispatchSdfCompose(gfx::Device& dev,gfx::ComputeHandle p,
 gfx::BufferHandle terrain,uint64_t terrainBytes,gfx::BufferHandle mesh,uint64_t meshBytes,
 gfx::BufferHandle output,uint64_t outputBytes,const SdfComposeParams& u){
 uint64_t n=u.counts[0];
 if(!p.valid()||!dev.supportsCompute()||!dev.gpuHealthy()||!terrain.valid()||!mesh.valid()||!output.valid()||
 terrain.id==mesh.id||terrain.id==output.id||mesh.id==output.id||!n||n>42875||
 n>terrainBytes/8||n>meshBytes/4||n>outputBytes/8||
 !std::isfinite(u.settings[0])||u.settings[0]<0||!std::isfinite(u.settings[1])||u.settings[1]<=0)return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,terrain);dev.setComputeBuffer(1,mesh);dev.setComputeBuffer(2,output);
 dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(uint32_t(n));
}
}
