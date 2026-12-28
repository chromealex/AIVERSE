#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_screen.h"
#include "../gfx/Gfx.h"
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createFallbackArgsPipeline(gfx::Device& d){
 if(!d.supportsGpuComputeIndirect()||!d.gpuHealthy())return {};
 return compute::createPipeline(d,compute::mixed_screen::groupsOf(),
  "LumaWeave fallback indirect args");
}
inline gfx::BufferHandle allocateFallbackArgs(gfx::Device& d){
 if(!d.supportsGpuComputeIndirect())return {};
 gfx::BufferDesc desc{};desc.type=gfx::BufferType::Indirect;desc.usage=gfx::Usage::Dynamic;
 desc.size=12;desc.label="LumaWeave fallback indirect args";return d.createBuffer(desc);
}
inline bool dispatchFallbackArgs(gfx::Device& d,gfx::ComputeHandle pipeline,gfx::BufferHandle count,gfx::BufferHandle args,uint32_t capacity){
 if(!pipeline.valid()||!count.valid()||!args.valid()||count.id==args.id||!capacity||capacity>UINT32_MAX-63u||!d.gpuHealthy()||!d.supportsGpuComputeIndirect())return false;
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 uint32_t u[4]={capacity,0,0,0};
 d.setComputeBuffer(0,count);d.setComputeBuffer(1,args);d.setComputeUniforms(u,sizeof u);
 return d.dispatchChecked(1,1);
}
}
