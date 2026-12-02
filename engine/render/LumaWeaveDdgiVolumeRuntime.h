#pragma once
#include "LumaWeaveDdgiMetadata.h"
#include "LumaWeaveDdgiCascades.h"
#include "LumaWeaveDdgiSampleDispatch.h"
namespace aiverse::render::hybrid {
class DdgiVolumeRuntime {
 gfx::Device* device_{};
 DdgiVolume volume_;
 DdgiMetadata metadata_;
 DdgiHistoryResources history_;
 DdgiAtlasLayout irr_{},vis_{};
public:
 DdgiVolumeRuntime()=default;
 DdgiVolumeRuntime(const DdgiVolumeRuntime&)=delete;
 DdgiVolumeRuntime& operator=(const DdgiVolumeRuntime&)=delete;
 bool initialize(gfx::Device& d,const DdgiCascadePlan& p,uint64_t cpuBudget,uint64_t gpuBudget){
  if(device_||!validDdgiAtlas(p.irradiance)||!validDdgiAtlas(p.visibility))return false;
  uint64_t n=p.irradiance.probes;
  if(n!=p.visibility.probes||n>gpuBudget/36)return false;
  uint64_t meta=n*36,remaining=gpuBudget-meta;
  if(p.irradiance.bytes>remaining/3||p.visibility.bytes>remaining/3-p.irradiance.bytes)return false;
  if(!volume_.initialize(p.volume,cpuBudget)||volume_.size()!=n)return false;
  if(!metadata_.initialize(d,volume_,meta))return false;
  if(!history_.initialize(d,p.irradiance,p.visibility,remaining)){
   metadata_.shutdownAfterGpuIdle();return false;
  }
  device_=&d;irr_=p.irradiance;vis_=p.visibility;return true;
 }
 const DdgiVolume& volume()const{return volume_;}
 bool synchronize(uint64_t revision,uint64_t maxBytes){
  if(!device_||!revision||revision<volume_.revision())return false;
  volume_.advanceRevision(revision);return metadata_.sync(volume_,history_,maxBytes);
 }
 bool scroll(const DdgiVolumeDesc& next,gfx::ComputeHandle pipeline,uint64_t lighting,uint64_t maxBytes,uint64_t maxTexels){
  return device_&&metadata_.scroll(volume_,next,history_,pipeline,lighting,maxBytes,maxTexels);
 }
 gfx::BufferHandle metadata(){return device_?metadata_.acquire(volume_):gfx::BufferHandle{};}
 gfx::TextureHandle freshIrradiance(){return history_.freshIrradiance();}
 gfx::TextureHandle freshVisibility(){return history_.freshVisibility();}
 // Caller must encode both fresh atlas updates for this exact batch before publication.
 bool publish(DdgiUpdateBatch b,DdgiTemporalPolicy p,uint64_t lighting,uint64_t maxTexels){
  return device_&&history_.accumulate(b,p,volume_.revision(),lighting,maxTexels);
 }
 bool sample(gfx::ComputeHandle pipeline,gfx::BufferHandle queries,gfx::BufferHandle output,
 uint32_t gridSlot,uint32_t count,uint32_t capacity,uint64_t lighting,float range,float bias,float variance,float exponent,uint64_t maxReads){
  if(!device_)return false;
  gfx::TextureHandle irr,vis;
  if(!history_.acquire(volume_.revision(),lighting,irr,vis))return false;
  auto m=metadata();if(!m.valid())return false;
  return dispatchDdgiSample(*device_,pipeline,irr,vis,m,queries,output,volume_,irr_,vis_,gridSlot,count,uint32_t(volume_.size()),capacity,capacity,range,bias,variance,exponent,maxReads);
 }
 void invalidate(){history_.invalidate();}
 // Retry if either owner has outstanding GPU work; no further use after shutdown begins.
 bool shutdown(){
  if(!device_)return true;
  if(!history_.shutdown())return false;
  if(!metadata_.shutdown())return false;
  device_=nullptr;return true;
 }
 void shutdownAfterGpuIdle(){history_.shutdownAfterGpuIdle();metadata_.shutdownAfterGpuIdle();device_=nullptr;}
};
}
