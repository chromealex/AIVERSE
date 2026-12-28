#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/field_make.h"
#include "LumaWeaveHybridSdfCavernProvider.h"
#include "LumaWeaveHybridSdfHeightDispatch.h"
namespace nemi::render::hybrid {
struct alignas(16) SdfGpuVolume {float a[4],b[4];uint32_t mode[4];};
struct alignas(16) SdfGpuCsgParams {float originVoxel[4];uint32_t counts[4];float settings[4];};
static_assert(sizeof(SdfGpuVolume)==48);
static_assert(sizeof(SdfGpuCsgParams)==48);
// a.w radius, b.w certified error; mode.x primitive, mode.y operation.
// Base and output intervals use lo>hi as unknown sentinel.
inline gfx::ComputeHandle createSdfGpuCsgPipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::field_make::carve(),"Signed volumetric CSG");
}
inline bool dispatchSdfGpuCsg(gfx::Device& dev,gfx::ComputeHandle p,
 gfx::BufferHandle base,uint64_t baseBytes,gfx::BufferHandle volumes,uint64_t volumeBytes,
 gfx::BufferHandle output,uint64_t outputBytes,const SdfGpuCsgParams& u,uint64_t budget){
 uint64_t n=u.counts[0],count=u.counts[1],edits=u.counts[2];
 if(!p.valid()||!dev.supportsCompute()||!dev.gpuHealthy()||
 !base.valid()||!volumes.valid()||!output.valid()||base.id==volumes.id||base.id==output.id||volumes.id==output.id||
 n<7||n>35||n*n*n!=count||count>baseBytes/8||count>outputBytes/8||
 edits>volumeBytes/sizeof(SdfGpuVolume)||count>budget||edits>budget/count)return false;
 for(float f:u.originVoxel)if(!std::isfinite(f))return false;
 for(float f:u.settings)if(!std::isfinite(f))return false;
 if(u.originVoxel[3]<=0||u.settings[0]<0||u.settings[1]<=0)return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,base);dev.setComputeBuffer(1,volumes);dev.setComputeBuffer(2,output);
 dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(uint32_t(count));
}
}
