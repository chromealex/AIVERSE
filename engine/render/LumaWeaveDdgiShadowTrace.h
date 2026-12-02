#pragma once
#include "LumaWeaveDdgiShadowQueue.h"
#include "LumaWeaveHybridFallbackArgs.h"
#include "LumaWeaveSdfRuntime.h"
namespace aiverse::render::hybrid {
// Shadow queue and fallback queue share the 48-byte record ABI.
// Identity transform: candidate rays are already in the SDF grid.
inline bool runDdgiShadowTrace(gfx::Device& d,SparseSdfRuntime& sdf,
 gfx::ComputeHandle queuePipeline,gfx::ComputeHandle argsPipeline,gfx::ComputeHandle tracePipeline,
 gfx::BufferHandle candidates,gfx::BufferHandle queue,gfx::BufferHandle counter,gfx::BufferHandle hits,gfx::BufferHandle args,
 uint32_t count,uint32_t candidateCapacity,uint32_t queueCapacity,uint32_t hitCapacity,
 uint64_t grid,uint64_t revision,FallbackTraceUniforms u,uint64_t maxRaySteps,uint64_t frame){
 if(!sdf.matchesGridRevision(d,grid,revision)||!count||!queueCapacity||queueCapacity>hitCapacity||
 !u.limits[0]||u.limits[0]>256||uint64_t(queueCapacity)*u.limits[0]>maxRaySteps||
 !std::isfinite(u.params[0])||u.params[0]<=0)return false;
 gfx::BufferHandle h[]={candidates,queue,counter,hits};
 for(int i=0;i<4;++i){if(!h[i].valid())return false;for(int j=0;j<i;++j)if(h[i].id==h[j].id)return false;}
 if(args.valid())for(auto x:h)if(x.id==args.id)return false;
 if(!dispatchDdgiShadowQueue(d,queuePipeline,candidates,queue,counter,count,candidateCapacity,queueCapacity,count))return false;
 if(args.valid()&&(!d.supportsGpuComputeIndirect()||!dispatchFallbackArgs(d,argsPipeline,counter,args,queueCapacity)))return false;
 for(int i=0;i<3;++i)for(int j=0;j<4;++j)u.rows[i][j]=i==j?1.0f:0.0f;
 u.counts[0]=queueCapacity;
 return sdf.traceFallback(tracePipeline,queue,counter,hits,args,u,queueCapacity,hitCapacity,maxRaySteps,frame);
}
// A clear trace is usable only if it covers the complete shadow segment.
inline std::string ddgiShadowVisibilitySource(bool metal){
 return std::string(metal?"static float ddgiShadowVisibility(float4 trace,float range,float tracedLimit){":"float ddgiShadowVisibility(vec4 trace,float range,float tracedLimit){")+R"S(
 if(!(range>0.0)||!(tracedLimit>0.0))return -1.0;
 if(trace.y==1.0)return 0.0;
 if(trace.y==2.0&&range<=tracedLimit)return 1.0;
 return -1.0;
}
)S";
}
}
