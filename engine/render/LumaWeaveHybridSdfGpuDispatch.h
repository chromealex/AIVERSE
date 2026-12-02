#pragma once
#include "LumaWeaveHybridSdfGpuBvh.h"
#include "../gfx/Gfx.h"
namespace aiverse::render::hybrid {
inline gfx::ComputeHandle createSdfGenerationPipeline(gfx::Device& dev,bool bvh){
 if(!dev.supportsCompute()||!dev.gpuHealthy())return {};
 if(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)return {};
 auto m=bvh?sdfBvhGenerateMetal():sdfGenerateMetal();
 auto g=bvh?sdfBvhGenerateGLSL():sdfGenerateGLSL();
 gfx::ComputeDesc d{};d.msl=m.c_str();d.glsl=g.c_str();
 d.label=bvh?"SDF BVH generation":"SDF reference generation";
 d.vulkanLayout=gfx::VulkanComputeLayout::StorageUniforms;
 d.storageUniformSlots=9;d.localSizeX=64;d.localSizeY=1;
 return dev.createCompute(d);
}
struct SdfGenerationBuffers {
 gfx::BufferHandle triangles{},nodes{},output{};
 uint64_t triangleBytes{},nodeBytes{},outputBytes{};
};
inline bool dispatchSdfBvhGeneration(gfx::Device& dev,gfx::ComputeHandle pipeline,
 const SdfGenerationBuffers& b,const SdfGpuBvhParams& u,uint64_t visitBudget){
 if(!pipeline.valid()||!dev.supportsCompute()||!dev.gpuHealthy()||
 !b.triangles.valid()||!b.nodes.valid()||!b.output.valid()||
 b.output.id==b.triangles.id||b.output.id==b.nodes.id||b.nodes.id==b.triangles.id)return false;
 if(!validSdfBvhWork(u.counts[0],u.limits[0],visitBudget))return false;
 uint64_t n=u.counts[0],samples=n*n*n;
 if(u.counts[1]!=samples||!u.counts[2]||!u.counts[3]||
 uint64_t(u.counts[2])*sizeof(SdfGpuTriangle)>b.triangleBytes||
 uint64_t(u.counts[3])*sizeof(SdfGpuNode)>b.nodeBytes||samples*4>b.outputBytes)return false;
 for(float f:u.originVoxel)if(!std::isfinite(f))return false;
 if(!(u.originVoxel[3]>0))return false;
 if(!dev.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,b.triangles);dev.setComputeBuffer(1,b.output);dev.setComputeBuffer(2,b.nodes);
 dev.setComputeUniforms(&u,sizeof u);
 return dev.dispatchChecked(uint32_t(samples));
}
}
