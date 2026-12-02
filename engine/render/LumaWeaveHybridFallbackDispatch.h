#pragma once
#include "LumaWeaveHybridFallbackQueue.h"
#include "../gfx/Gfx.h"
#include <cmath>
namespace aiverse::render::hybrid {
inline gfx::ComputeHandle createFallbackQueuePipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||
 (d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 auto m=fallbackQueueSource(true),g=fallbackQueueSource(false);
 gfx::ComputeDesc desc{};desc.msl=m.c_str();desc.glsl=g.c_str();
 desc.label="LumaWeave fallback queue";desc.localSizeX=64;desc.localSizeY=1;
 return d.createCompute(desc);
}
inline gfx::BufferHandle allocateFallbackQueue(gfx::Device& d,uint32_t capacity,uint64_t budget){
 uint64_t bytes=uint64_t(capacity)*48;
 if(!capacity||bytes>budget||bytes>SIZE_MAX||!d.gpuHealthy())return {};
 gfx::BufferDesc desc{};desc.type=gfx::BufferType::Storage;desc.usage=gfx::Usage::Dynamic;
 desc.size=size_t(bytes);desc.label="LumaWeave fallback records";return d.createBuffer(desc);
}
inline gfx::BufferHandle allocateFallbackCounter(gfx::Device& d){
 gfx::BufferDesc desc{};desc.type=gfx::BufferType::Storage;desc.usage=gfx::Usage::Dynamic;
 desc.size=sizeof(uint32_t);desc.label="LumaWeave fallback counter";return d.createBuffer(desc);
}
// Caller owns actual capacities and fences, including failed partial work.
inline bool dispatchFallbackQueue(gfx::Device& d,gfx::ComputeHandle pipeline,
 gfx::TextureHandle screen,gfx::BufferHandle rays,gfx::BufferHandle queue,
 gfx::BufferHandle counter,uint32_t width,uint32_t height,uint32_t capacity,
 uint64_t rayCapacity,uint64_t queueCapacity,float confidence){
 uint64_t count=uint64_t(width)*height;
 if(!pipeline.valid()||!screen.valid()||!rays.valid()||!queue.valid()||!counter.valid()||
 rays.id==queue.id||rays.id==counter.id||queue.id==counter.id||
 !count||count>UINT32_MAX/2u||count>rayCapacity||!capacity||capacity>queueCapacity||
 capacity>count||!std::isfinite(confidence)||confidence<0||confidence>1||!d.gpuHealthy())return false;
 uint32_t zero=0;
 if(!d.updateStorageBufferChecked(counter,&zero,sizeof zero))return false;
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 FallbackQueueUniforms u{};u.extent[0]=width;u.extent[1]=height;u.extent[2]=capacity;u.params[0]=confidence;
 d.setComputeTexture(d.info().backend==gfx::Backend::Metal?4:0,screen);
 d.setComputeBuffer(0,rays);d.setComputeBuffer(1,queue);d.setComputeBuffer(2,counter);
 d.setComputeUniforms(&u,sizeof u);
 return d.dispatchChecked(uint32_t(count),1);
}
}
