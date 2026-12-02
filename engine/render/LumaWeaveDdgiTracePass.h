#pragma once
#include "LumaWeaveDdgiRayDispatch.h"
#include "LumaWeaveSdfRuntime.h"
namespace aiverse::render::hybrid {
// Both buffers are borrowed, must survive submission and have actual capacities.
// A false result invalidates the batch; no CPU readback is needed.
inline bool runDdgiTrace(gfx::Device& d,SparseSdfRuntime& sdf,
 const DdgiVolume& volume,DdgiUpdateBatch batch,gfx::ComputeHandle rayPipeline,
 gfx::BufferHandle rays,gfx::BufferHandle hits,uint32_t rayCapacity,uint32_t hitCapacity,
 SdfGpuTraceUniforms uniforms,uint64_t maxRaySteps,uint64_t frame,gfx::BufferHandle metadata,uint32_t metadataCapacity){
 uint64_t n=uint64_t(batch.probes)*batch.raysPerProbe;
 if(!n||n>rayCapacity||n>hitCapacity||n>UINT32_MAX/2u||
 !rays.valid()||!hits.valid()||rays.id==hits.id||
 !uniforms.limits[0]||uniforms.limits[0]>256||n*uniforms.limits[0]>maxRaySteps||
 !sdf.matchesGridRevision(d,volume.desc().grid,volume.revision()))return false;
 if(!dispatchDdgiRays(d,rayPipeline,rays,volume,batch,uint32_t(frame),rayCapacity,metadata,metadataCapacity))return false;
 uniforms.counts[0]=uint32_t(n);
 return sdf.trace(rays,hits,std::min(rayCapacity,hitCapacity),uniforms,maxRaySteps,frame);
}
}
