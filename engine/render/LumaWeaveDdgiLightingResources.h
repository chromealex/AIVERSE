#pragma once
#include "LumaWeaveDdgiLightingRuntime.h"
namespace aiverse::render::hybrid {
class DdgiLightingResources {
 gfx::Device* d_{};DdgiLightingPipelines p_{};DdgiLightingBuffers b_{};
 uint64_t fence_{},frame_{},pairsLeft_{},stepsLeft_{};bool unknown_{},frameOpen_{};
 void mark(){auto f=d_->gpuSubmissionFence();unknown_|=!f;fence_=std::max(fence_,f);}
 gfx::BufferHandle allocate(uint64_t bytes){gfx::BufferDesc b{};b.type=gfx::BufferType::Storage;b.usage=gfx::Usage::Dynamic;b.size=size_t(bytes);b.label="DDGI lighting scratch";return d_->createBuffer(b);}
public:
 DdgiLightingResources()=default;
 DdgiLightingResources(const DdgiLightingResources&)=delete;
 DdgiLightingResources& operator=(const DdgiLightingResources&)=delete;
 bool initialize(gfx::Device& d,uint32_t lights,uint32_t pairs,uint32_t surfaces,uint32_t tileSurfaces,uint64_t budget){
  uint64_t bytes=uint64_t(lights)*80+uint64_t(pairs)*148+uint64_t(surfaces)*32+uint64_t(tileSurfaces)*32+16;
  if(d_||!lights||!pairs||!surfaces||!tileSurfaces||tileSurfaces>surfaces||surfaces>UINT32_MAX/2||pairs>UINT32_MAX-63u||bytes>budget||bytes>SIZE_MAX||!d.gpuHealthy())return false;
  d_=&d;p_.candidates=createDdgiLightCandidatesPipeline(d);p_.queue=createDdgiShadowQueuePipeline(d);
  p_.trace=createFallbackTracePipeline(d);p_.visibilityInit=createDdgiShadowResolvePipeline(d,false);p_.visibilityScatter=createDdgiShadowResolvePipeline(d,true);
  p_.reduction=createDdgiLightReductionPipeline(d);p_.accumulate=createDdgiLightAccumulationPipeline(d,false);p_.publish=createDdgiLightAccumulationPipeline(d,true);
  b_.lights=allocate(uint64_t(lights)*80);b_.candidates=allocate(uint64_t(pairs)*48);b_.queue=allocate(uint64_t(pairs)*48);
  b_.hits=allocate(uint64_t(pairs)*48);b_.visibility=allocate(uint64_t(pairs)*4);b_.counter=allocate(4);
  b_.batch=allocate(uint64_t(tileSurfaces)*32);b_.accum=allocate(uint64_t(surfaces)*32);
  for(auto h:{p_.candidates,p_.queue,p_.trace,p_.visibilityInit,p_.visibilityScatter,p_.reduction,p_.accumulate,p_.publish})if(!h.valid()){shutdownAfterGpuIdle();return false;}
  for(auto h:{b_.lights,b_.candidates,b_.queue,b_.hits,b_.visibility,b_.counter,b_.batch,b_.accum})if(!h.valid()){shutdownAfterGpuIdle();return false;}
  b_.lightCapacity=lights;b_.pairCapacity=b_.queueCapacity=b_.hitCapacity=pairs;b_.batchFloat4Capacity=tileSurfaces*2;b_.accumFloat4Capacity=surfaces*2;return true;
 }
 bool uploadLights(const std::vector<DdgiGpuLight>& lights){
  if(!d_||lights.empty()||lights.size()>b_.lightCapacity||unknown_||(fence_&&d_->gpuCompletedFence()<fence_))return false;
  mark();return d_->updateStorageBufferChecked(b_.lights,lights.data(),lights.size()*sizeof(DdgiGpuLight));
 }
 bool beginFrame(uint64_t frame,uint64_t pairs,uint64_t steps){
  if(!d_||!frame||frame<=frame_||!pairs||!steps)return false;
  frame_=frame;pairsLeft_=pairs;stepsLeft_=steps;frameOpen_=true;return true;
 }
 bool step(DdgiLightingRuntime& runtime,SparseSdfRuntime& sdf,DdgiSpatialGpu& cache,FallbackTraceUniforms trace,float bias){
  if(!d_||!frameOpen_||!trace.limits[0])return false;
  // Conservative charge of full scratch capacity, independent of actual tile occupancy.
  uint64_t pairs=b_.pairCapacity,steps=pairs*trace.limits[0];
  if(pairs>pairsLeft_||steps>stepsLeft_)return false;
  pairsLeft_-=pairs;stepsLeft_-=steps;mark();
  return runtime.step(*d_,sdf,cache,p_,b_,trace,bias,pairs,steps,frame_);
 }
 bool publish(DdgiLightingRuntime& runtime,DdgiSpatialGpu& cache){if(!d_)return false;mark();return runtime.publish(cache,p_,b_);}
 void shutdownAfterGpuIdle(){
  if(!d_)return;
  for(auto h:{b_.lights,b_.candidates,b_.queue,b_.counter,b_.hits,b_.args,b_.visibility,b_.batch,b_.accum})if(h.valid())d_->destroyBuffer(h);
  for(auto h:{p_.candidates,p_.queue,p_.args,p_.trace,p_.visibilityInit,p_.visibilityScatter,p_.reduction,p_.accumulate,p_.publish})if(h.valid())d_->destroyCompute(h);
  d_=nullptr;p_={};b_={};fence_=frame_=pairsLeft_=stepsLeft_=0;unknown_=frameOpen_=false;
 }
 bool shutdown(){if(!d_)return true;if(unknown_||(fence_&&d_->gpuCompletedFence()<fence_))return false;shutdownAfterGpuIdle();return true;}
};
}
