#pragma once
#include "LumaWeaveDdgiSpatialGpu.h"
#include "LumaWeaveDdgiLightGridGpu.h"
namespace aiverse::render::hybrid {
struct DdgiLightingPipelines {
 gfx::ComputeHandle candidates,queue,args,trace,visibilityInit,visibilityScatter,reduction,accumulate,publish;
};
struct DdgiLightingBuffers {
 gfx::BufferHandle lights,candidates,queue,counter,hits,args,visibility,batch,accum;
 uint32_t lightCapacity{},pairCapacity{},queueCapacity{},hitCapacity{},batchFloat4Capacity{},accumFloat4Capacity{};
};
class DdgiLightingRuntime {
 uint64_t grid_{},geometry_{},lighting_{};
 uint32_t surfaces_{},lights_{},firstSurface_{},firstLight_{},tileSurfaces_{},tileLights_{};
 bool active_{},failed_{};
 DdgiLightGridGpu* gridIndex_{};uint32_t listWidth_{};bool certified_{};
public:
 bool begin(uint64_t grid,uint64_t geometry,uint64_t lighting,uint32_t surfaces,uint32_t lights,uint32_t tileSurfaces,uint32_t tileLights,DdgiLightGridGpu* index=nullptr,bool certified=false){
  if(active_||!grid||!geometry||!lighting||!surfaces||!lights||!tileSurfaces||!tileLights)return false;
  gridIndex_=index;certified_=certified;listWidth_=index?index->listWidth(lighting,lights,certified):lights;
  if(!listWidth_)return false;
  grid_=grid;geometry_=geometry;lighting_=lighting;surfaces_=surfaces;lights_=lights;
  tileSurfaces_=tileSurfaces;tileLights_=tileLights;firstSurface_=firstLight_=0;active_=true;failed_=false;return true;
 }
 bool ready()const{return active_&&!failed_&&firstSurface_==surfaces_;}
 // One bounded tile per call. Caller owns stable input snapshots and ordered GPU resources.
 bool step(gfx::Device& d,SparseSdfRuntime& sdf,DdgiSpatialGpu& cache,const DdgiLightingPipelines& p,
 const DdgiLightingBuffers& b,FallbackTraceUniforms trace,float bias,uint64_t maxPairs,uint64_t maxSteps,uint64_t frame){
  if(!active_||failed_||ready())return false;
  uint32_t ns=std::min(tileSurfaces_,surfaces_-firstSurface_),nl=std::min(tileLights_,listWidth_-firstLight_);
  uint64_t pairs=uint64_t(ns)*nl;
  if(pairs>maxPairs||pairs>b.pairCapacity||pairs>b.queueCapacity||lights_>b.lightCapacity||
   uint64_t(surfaces_)*2>b.accumFloat4Capacity||uint64_t(ns)*2>b.batchFloat4Capacity)return false;
  auto source=cache.acquireMaterialSource();if(!source.valid())return false;
  DdgiLightCandidateUniforms u{};u.counts[0]=firstSurface_;u.counts[1]=ns;u.counts[2]=firstLight_;u.counts[3]=nl;u.params[0]=bias;
  if(gridIndex_&&gridIndex_->listWidth(lighting_,lights_,certified_)!=listWidth_){failed_=true;return false;}
  bool candidatesOk=gridIndex_?gridIndex_->dispatch(p.candidates,source,b.lights,b.candidates,lighting_,lights_,certified_,u,surfaces_,b.lightCapacity,b.pairCapacity,maxPairs):
   dispatchDdgiLightCandidates(d,p.candidates,source,b.lights,b.candidates,u,surfaces_,b.lightCapacity,b.pairCapacity,maxPairs);
  bool ok=candidatesOk&&
   runDdgiShadowTrace(d,sdf,p.queue,p.args,p.trace,b.candidates,b.queue,b.counter,b.hits,b.args,uint32_t(pairs),b.pairCapacity,uint32_t(pairs),b.hitCapacity,grid_,geometry_,trace,maxSteps,frame)&&
   dispatchDdgiShadowResolve(d,p.visibilityInit,p.visibilityScatter,b.candidates,b.hits,b.counter,b.visibility,uint32_t(pairs),b.pairCapacity,uint32_t(pairs),b.hitCapacity,trace.params[0])&&
   dispatchDdgiLightReduction(d,p.reduction,b.candidates,b.visibility,b.batch,ns,nl,b.pairCapacity,b.pairCapacity,b.batchFloat4Capacity,maxPairs)&&
   dispatchDdgiLightAccumulation(d,p.accumulate,b.batch,b.accum,firstSurface_,ns,b.batchFloat4Capacity,b.accumFloat4Capacity,firstLight_==0);
  if(!ok){failed_=true;return false;}
  firstLight_+=nl;if(firstLight_==listWidth_){firstLight_=0;firstSurface_+=ns;}return true;
 }
 bool publish(DdgiSpatialGpu& cache,const DdgiLightingPipelines& p,const DdgiLightingBuffers& b){
  if(!ready()||!cache.publishLighting(p.publish,b.accum,b.accumFloat4Capacity,grid_,geometry_,lighting_))return false;
  active_=false;return true;
 }
 void cancel(){active_=failed_=false;}
};
}
