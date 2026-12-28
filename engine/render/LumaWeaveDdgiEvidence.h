#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/probe_light.h"
#include "LumaWeaveDdgiRays.h"
#include "../gfx/Gfx.h"
namespace nemi::render::hybrid {
struct alignas(16) DdgiGpuEvidence {uint32_t hits{},clear{},unknown{},state{};};
static_assert(sizeof(DdgiGpuEvidence)==16);
inline gfx::ComputeHandle createDdgiEvidencePipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(d,compute::probe_light::evidence(),"DDGI evidence");
}
inline bool dispatchDdgiEvidence(gfx::Device& d,gfx::ComputeHandle pipeline,gfx::BufferHandle hits,
 gfx::BufferHandle evidence,DdgiUpdateBatch b,uint32_t hitCapacity,uint32_t evidenceCapacity,float coverage,uint64_t maxOps){
 uint64_t n=uint64_t(b.probes)*b.raysPerProbe;
 if(!pipeline.valid()||!hits.valid()||!evidence.valid()||hits.id==evidence.id||!n||
 n>hitCapacity||n>UINT32_MAX/2u||n>maxOps||uint64_t(b.first)+b.probes>evidenceCapacity||
 !std::isfinite(coverage)||coverage<=0||coverage>1||!d.gpuHealthy())return false;
 struct alignas(16) U {uint32_t batch[4];float params[4];};
 U u{{b.first,b.probes,b.raysPerProbe,0},{coverage,0,0,0}};
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 d.setComputeBuffer(0,hits);d.setComputeBuffer(1,evidence);d.setComputeUniforms(&u,sizeof u);
 return d.dispatchChecked(b.probes,1);
}
}
