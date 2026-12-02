#pragma once
#include "LumaWeaveHybridLightingResolver.h"
namespace aiverse::render::hybrid {
inline gfx::ComputeHandle createHybridLightingResolve(gfx::Device& dev,bool evidence){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 auto m=evidence?sdfLightingResolveMetal():hybridLightingResolveMetal();
 auto g=evidence?sdfLightingResolveGLSL():hybridLightingResolveGLSL();
 gfx::ComputeDesc d{};d.msl=m.c_str();d.glsl=g.c_str();d.label=evidence?"SDF evidence":"Hybrid lighting";
 d.vulkanLayout=gfx::VulkanComputeLayout::StorageUniforms;d.storageUniformSlots=9;d.localSizeX=64;d.localSizeY=1;
 return dev.createCompute(d);
}
struct HybridLightingBuffer {gfx::BufferHandle handle{};uint64_t bytes{};};
inline bool dispatchHybridLightingResolve(gfx::Device& dev,gfx::ComputeHandle pipeline,bool evidence,
 HybridLightingBuffer input,HybridLightingBuffer sdf,HybridLightingBuffer output,uint32_t count,uint64_t budget){
 if(!pipeline.valid()||!dev.supportsCompute()||!dev.gpuHealthy()||!count||count>budget||
 !input.handle.valid()||!output.handle.valid()||input.handle.id==output.handle.id||
 count>input.bytes/(evidence?sizeof(SdfVolumeGpuHit):sizeof(HybridLightingInput))||
 count>output.bytes/(evidence?sizeof(SdfLightingEvidence):sizeof(HybridLightingOutput)))return false;
 if(!evidence&&(!sdf.handle.valid()||sdf.handle.id==input.handle.id||sdf.handle.id==output.handle.id||
 count>sdf.bytes/sizeof(SdfLightingEvidence)))return false;
 if(!dev.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,input.handle);
 if(evidence)dev.setComputeBuffer(1,output.handle);
 else{dev.setComputeBuffer(1,sdf.handle);dev.setComputeBuffer(2,output.handle);}
 uint32_t u[4]={count,0,0,0};dev.setComputeUniforms(u,sizeof u);
 return dev.dispatchChecked(count);
}
}
