#pragma once
#include "LumaWeaveHybridSdfGpuHeightfield.h"
#include "../gfx/Gfx.h"
namespace aiverse::render::hybrid {
inline gfx::ComputeHandle createSdfHeightPipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy())return {};
 if(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)return {};
 auto m=sdfHeightMetal(),g=sdfHeightGLSL();
 gfx::ComputeDesc d{};d.msl=m.c_str();d.glsl=g.c_str();d.label="SDF heightfield intervals";
 d.vulkanLayout=gfx::VulkanComputeLayout::StorageUniforms;
 d.storageUniformSlots=2;d.localSizeX=64;d.localSizeY=1;
 return dev.createCompute(d);
}
struct SdfHeightBuffers {gfx::BufferHandle heights{},output{};uint64_t heightBytes{},outputBytes{};};
inline bool dispatchSdfHeight(gfx::Device& dev,gfx::ComputeHandle pipeline,
 const SdfHeightBuffers& b,const SdfGpuHeightParams& u,uint64_t sampleBudget){
 if(!pipeline.valid()||!dev.supportsCompute()||!dev.gpuHealthy()||
 !b.heights.valid()||!b.output.valid()||b.heights.id==b.output.id)return false;
 if(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)return false;
 uint64_t n=u.counts[0];if(n<7||n>35)return false;
 uint64_t samples=n*n*n,vertices=uint64_t(u.counts[2])*u.counts[3];
 if(u.counts[1]!=samples||samples>sampleBudget||u.counts[2]<2||u.counts[3]<2||
 vertices>UINT32_MAX||vertices>b.heightBytes/4||samples>b.outputBytes/8)return false;
 for(float f:u.originVoxel)if(!std::isfinite(f))return false;
 for(float f:u.grid)if(!std::isfinite(f))return false;
 for(float f:u.error)if(!std::isfinite(f))return false;
 if(u.originVoxel[3]<=0||u.grid[2]<=0||u.grid[3]<0||u.error[0]<0)return false;
 if(!dev.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,b.heights);dev.setComputeBuffer(1,b.output);
 dev.setComputeUniforms(&u,sizeof u);
 return dev.dispatchChecked(uint32_t(samples));
}
}
