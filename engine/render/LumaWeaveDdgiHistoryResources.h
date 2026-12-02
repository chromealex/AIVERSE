#pragma once
#include "LumaWeaveDdgiTemporalDispatch.h"
#include "LumaWeaveDdgiVisibilityDispatch.h"
#include "LumaWeaveDdgiScrollDispatch.h"
namespace aiverse::render::hybrid {
// One owner per volume, ordered device stream. Explicit shutdown required.
class DdgiHistoryResources {
 gfx::Device* device_{};
 DdgiAtlasLayout irr_{},vis_{};
 gfx::TextureHandle irradiance_[3]{},visibility_[3]{};
 gfx::ComputeHandle temporal_{};
 DdgiHistoryState state_;
 uint64_t fence_{};
 bool unknown_{};
 void mark(){auto f=device_->gpuSubmissionFence();unknown_|=!f;fence_=std::max(fence_,f);}
public:
 DdgiHistoryResources()=default;
 DdgiHistoryResources(const DdgiHistoryResources&)=delete;
 DdgiHistoryResources& operator=(const DdgiHistoryResources&)=delete;
 bool initialize(gfx::Device& d,const DdgiAtlasLayout& irr,const DdgiAtlasLayout& vis,uint64_t budget){
  if(device_||!validDdgiAtlas(irr)||!validDdgiAtlas(vis)||irr.probes!=vis.probes||
     irr.bytes>budget/3||vis.bytes>budget/3-irr.bytes)return false;
  device_=&d;irr_=irr;vis_=vis;
  temporal_=createDdgiTemporalPipeline(d);
  if(!temporal_.valid()){shutdownAfterGpuIdle();return false;}
  for(unsigned i=0;i<3;++i){
   irradiance_[i]=allocateDdgiIrradiance(d,irr,irr.bytes);
   visibility_[i]=allocateDdgiVisibility(d,vis,vis.bytes);
   if(!irradiance_[i].valid()||!visibility_[i].valid()){shutdownAfterGpuIdle();return false;}
  }
  return true;
 }
 gfx::TextureHandle freshIrradiance(){if(!device_)return {};mark();return irradiance_[2];}
 gfx::TextureHandle freshVisibility(){if(!device_)return {};mark();return visibility_[2];}
 bool accumulate(DdgiUpdateBatch b,DdgiTemporalPolicy p,uint64_t geometry,uint64_t lighting,uint64_t maxTexels){
  if(!device_||!geometry||!lighting||!b.probes||uint64_t(b.first)+b.probes>irr_.probes)return false;
  uint64_t ni=uint64_t(irr_.width)*irr_.height,nv=uint64_t(vis_.width)*vis_.height;
  if(ni>maxTexels||nv>maxTexels-ni)return false;
  mark();bool reset=state_.needsReset(geometry,lighting);
  auto c=state_.current(),n=state_.destination();
  bool a=dispatchDdgiTemporal(*device_,temporal_,irradiance_[c],irradiance_[2],irradiance_[n],irr_,b,p,reset,false,ni);
  bool v=a&&dispatchDdgiTemporal(*device_,temporal_,visibility_[c],visibility_[2],visibility_[n],vis_,b,p,reset,true,nv);
  return state_.publish(geometry,lighting,a,v);
 }
 // Borrowed handles for immediate encoding only; mark every sampling submission.
 bool acquire(uint64_t geometry,uint64_t lighting,gfx::TextureHandle& irr,gfx::TextureHandle& vis){
  irr={};vis={};if(!device_||state_.needsReset(geometry,lighting))return false;
  mark();irr=irradiance_[state_.current()];vis=visibility_[state_.current()];return true;
 }
 bool scroll(gfx::ComputeHandle pipeline,gfx::BufferHandle remap,uint32_t capacity,
 uint64_t geometry,uint64_t lighting,uint64_t maxTexels){
  if(!device_||state_.needsReset(geometry,lighting)||capacity<irr_.probes)return false;
  uint64_t ni=uint64_t(irr_.width)*irr_.height,nv=uint64_t(vis_.width)*vis_.height;
  if(ni>maxTexels||nv>maxTexels-ni)return false;
  mark();auto c=state_.current(),n=state_.destination();
  bool a=dispatchDdgiScroll(*device_,pipeline,irradiance_[c],irradiance_[n],remap,irr_,capacity,ni);
  bool v=a&&dispatchDdgiScroll(*device_,pipeline,visibility_[c],visibility_[n],remap,vis_,capacity,nv);
  return state_.publish(geometry,lighting,a,v);
 }
 void invalidate(){state_.invalidate();}
 void shutdownAfterGpuIdle(){
  if(!device_)return;
  for(unsigned i=0;i<3;++i){
   if(irradiance_[i].valid())device_->destroyTexture(irradiance_[i]);
   if(visibility_[i].valid())device_->destroyTexture(visibility_[i]);
   irradiance_[i]={};visibility_[i]={};
  }
  if(temporal_.valid())device_->destroyCompute(temporal_);
  temporal_={};device_=nullptr;state_=DdgiHistoryState{};fence_=0;unknown_=false;
 }
 bool shutdown(){
  if(!device_)return true;
  if(unknown_||(fence_&&device_->gpuCompletedFence()<fence_))return false;
  shutdownAfterGpuIdle();return true;
 }
};
}
