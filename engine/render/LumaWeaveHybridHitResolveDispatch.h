#pragma once
#include "LumaWeaveHybridHitResolve.h"
#include "../gfx/Gfx.h"
namespace aiverse::render::hybrid {
inline gfx::ComputeHandle createHybridHitResolvePipeline(gfx::Device& d,bool clear){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 auto m=clear?hybridHitClearSource(true):hybridHitScatterSource(true);
 auto g=clear?hybridHitClearSource(false):hybridHitScatterSource(false);
 gfx::ComputeDesc desc{};desc.msl=m.c_str();desc.glsl=g.c_str();
 desc.label=clear?"Hybrid hit clear":"Hybrid hit scatter";
 return d.createCompute(desc);
}
inline gfx::BufferHandle allocateHybridDenseHits(gfx::Device& d,uint32_t pixels,uint64_t budget){
 uint64_t bytes=uint64_t(pixels)*32;
 if(!pixels||pixels>UINT32_MAX/2u||bytes>budget||bytes>SIZE_MAX||!d.gpuHealthy())return {};
 gfx::BufferDesc desc{};desc.type=gfx::BufferType::Storage;desc.usage=gfx::Usage::Dynamic;
 desc.size=size_t(bytes);desc.label="Hybrid dense hits";return d.createBuffer(desc);
}
// Caller owns all actual capacities and GPU lifetime. Failure invalidates dense.
inline bool dispatchHybridHitResolve(gfx::Device& d,gfx::ComputeHandle clear,gfx::ComputeHandle scatter,
 gfx::BufferHandle hits,gfx::BufferHandle count,gfx::BufferHandle dense,
 uint32_t pixels,uint32_t capacity,uint32_t denseCapacity,uint32_t hitCapacity){
 if(!clear.valid()||!scatter.valid()||!hits.valid()||!count.valid()||!dense.valid()||
 hits.id==count.id||hits.id==dense.id||count.id==dense.id||
 !pixels||pixels>UINT32_MAX/2u||pixels>denseCapacity||!capacity||capacity>pixels||
 capacity>hitCapacity||!d.gpuHealthy())return false;
 uint32_t u[4]={pixels,0,0,0};
 if(!d.beginCompute(clear))return false;
 d.setComputeBuffer(0,dense);d.setComputeUniforms(u,sizeof u);
 bool ok=d.dispatchChecked(pixels,1);d.endCompute();if(!ok)return false;
 if(!d.beginCompute(scatter))return false;
 u[0]=capacity;u[1]=pixels;
 d.setComputeBuffer(0,hits);d.setComputeBuffer(1,count);d.setComputeBuffer(2,dense);
 d.setComputeUniforms(u,sizeof u);ok=d.dispatchChecked(capacity,1);d.endCompute();return ok;
}
}
