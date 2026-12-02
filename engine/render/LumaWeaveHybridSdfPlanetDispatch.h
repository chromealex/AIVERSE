#pragma once
#include "LumaWeaveHybridSdfGpuPlanet.h"
#include "LumaWeaveHybridSdfHeightDispatch.h"
namespace aiverse::render::hybrid {
inline gfx::ComputeHandle createSdfPlanetPipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 auto m=sdfPlanetMetal(),g=sdfPlanetGLSL();gfx::ComputeDesc d{};
 d.msl=m.c_str();d.glsl=g.c_str();d.label="SDF planet intervals";
 d.vulkanLayout=gfx::VulkanComputeLayout::StorageUniforms;d.storageUniformSlots=2;d.localSizeX=64;d.localSizeY=1;
 return dev.createCompute(d);
}
inline bool dispatchSdfPlanet(gfx::Device& dev,gfx::ComputeHandle pipeline,
 const SdfHeightBuffers& b,const SdfGpuPlanetParams& u,uint64_t sampleBudget){
 if(!pipeline.valid()||!dev.supportsCompute()||!dev.gpuHealthy()||
 !b.heights.valid()||!b.output.valid()||b.heights.id==b.output.id)return false;
 if(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)return false;
 uint64_t n=u.counts[0],w=u.counts[2];
 if(n<7||n>35||w<2||w*w>UINT32_MAX/6)return false;
 uint64_t samples=n*n*n;
 if(u.counts[1]!=samples||samples>sampleBudget||6*w*w>b.heightBytes/4||samples>b.outputBytes/8)return false;
 for(float f:u.originVoxel)if(!std::isfinite(f))return false;
 for(float f:u.settings)if(!std::isfinite(f))return false;
 if(u.originVoxel[3]<=0||u.settings[0]<=0||u.settings[1]<=0||u.settings[2]<0||u.settings[3]<0)return false;
 if(!dev.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,b.heights);dev.setComputeBuffer(1,b.output);
 dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(uint32_t(samples));
}
}
