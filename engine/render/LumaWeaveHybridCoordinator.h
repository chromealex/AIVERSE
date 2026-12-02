#pragma once
#include "LumaWeaveHybridPipelineOwner.h"
#include "LumaWeaveHybridResolution.h"
#include "LumaWeaveHybridResolutionGovernor.h"
#include <memory>
#include <vector>
namespace aiverse::render::hybrid {
class HybridCoordinator {
 struct View {
  ViewResourceKey key;
  uint32_t w,h,modes;
  std::unique_ptr<HybridViewRuntime> runtime;
 };
 gfx::Device* device_{};
 HybridPipelineOwner owner_;
 std::vector<View> views_;
 uint64_t budget_{};
 TraceResolutionGovernor resolution_;
 ResolutionGovernor mobileResolution_;
 uint64_t lastSample_{};
 bool mobilePolicy_{};
 LumaWeaveGraphicsUseGate gate_;
public:
 HybridCoordinator()=default;
 HybridCoordinator(const HybridCoordinator&)=delete;
 HybridCoordinator& operator=(const HybridCoordinator&)=delete;
 bool init(gfx::Device& dev,uint64_t budget){
  if(!budget)return false;
  if(device_)return device_==&dev&&budget==budget_;
  if(!owner_.init(dev))return false;
  device_=&dev;budget_=budget;return true;
 }
 uint64_t bytes() const {
  uint64_t total=0;for(const auto& v:views_)total+=v.runtime->bytes();return total;
 }
 // Observe once per completed frame, not once per camera.
 bool observeFrame(float gpuMs,float targetMs,bool thermalPressure){
  return resolution_.observe(gpuMs,targetMs,thermalPressure);
 }
 // One completed sample per device frame, never per camera.
 bool observeMobileFrame(uint64_t serial,float gpuMs,float targetMs,ThermalPressure thermal,bool memoryPressure){
  if(!serial||serial<=lastSample_)return false;
  lastSample_=serial;mobilePolicy_=true;
  return mobileResolution_.observe(gpuMs,targetMs,thermal,memoryPressure);
 }
 void setMobileQualityCeiling(ResolutionTier tier){mobileResolution_.setQualityCeiling(tier);mobilePolicy_=true;}
 TraceExtent traceExtent(uint32_t w,uint32_t h)const{
  if(!mobilePolicy_)return resolution_.extent(w,h);
  auto e=resolutionExtent(w,h,mobileResolution_.tier());return {e.width,e.height};
 }
 // Auxiliary cameras may use a lower quality ceiling without changing global telemetry.
 HybridViewRuntime* acquireMobileView(const ViewResourceKey& key,uint32_t limit,
   uint64_t completedFence,ResolutionTier ceiling,uint32_t modes=7){
  auto tier=ResolutionTier(std::max(unsigned(ceiling),unsigned(mobileResolution_.tier())));
  auto e=resolutionExtent(key.width,key.height,tier);
  return acquire(key,e.width,e.height,limit,completedFence,modes);
 }
 HybridViewRuntime* acquireAdaptive(const ViewResourceKey& key,uint32_t limit,
                                    uint64_t completedFence,uint32_t modes=7){
  const auto e=traceExtent(key.width,key.height);
  return acquire(key,e.width,e.height,limit,completedFence,modes);
 }
 const HybridPipelines& pipelines() const{return owner_.pipelines();}
 bool extendedComposite()const{return owner_.extendedComposite();}
 gfx::ComputeHandle compositePipeline() const{return owner_.composite();}
 // Resize is admitted only after the previous GPU uses are complete.
 // Host must not call during unsubmitted work involving the old view.
 HybridViewRuntime* acquire(const ViewResourceKey& key,uint32_t w,uint32_t h,
                            uint32_t limit,uint64_t completedFence,uint32_t modes=7){
  if(!modes||modes>7)return nullptr;
  if(!device_||!device_->gpuHealthy())return nullptr;
  for(auto it=views_.begin();it!=views_.end();++it){
   if(it->key.world!=key.world||it->key.camera!=key.camera)continue;
   if(it->key==key&&it->w==w&&it->h==h&&it->modes==modes)return it->runtime.get();
   if(!gate_.canRelease(completedFence))return nullptr;
   it->runtime->releaseAfterCompletion(*device_);
   views_.erase(it);break;
  }
  if(views_.size()>=32||bytes()>=budget_)return nullptr;
  // Reserve before allocating GPU resources to avoid losing ownership on growth.
  views_.reserve(views_.size()+1);
  auto runtime=std::make_unique<HybridViewRuntime>();
  if(!runtime->ensure(*device_,key,w,h,limit,budget_-bytes(),modes,owner_.pipelines().streaming.valid()))return nullptr;
  auto* result=runtime.get();
  views_.push_back({key,w,h,modes,std::move(runtime)});
  return result;
 }
 void markSubmitted(uint64_t fence){gate_.markUsed(fence);owner_.markSubmitted(fence);}
 bool remove(uint64_t world,uint64_t camera,uint64_t completedFence){
  if(!device_||!gate_.canRelease(completedFence))return false;
  for(auto it=views_.begin();it!=views_.end();++it)
   if(it->key.world==world&&it->key.camera==camera){
    it->runtime->releaseAfterCompletion(*device_);views_.erase(it);return true;
   }
  return false;
 }
 bool shutdown(uint64_t completedFence){
  if(!gate_.canRelease(completedFence))return false;
  if(!owner_.shutdown(completedFence))return false;
  clearViews();return true;
 }
 // Only after full queue idle; never substitute frame count.
 void shutdownAfterGpuIdle(){owner_.shutdownAfterGpuIdle();clearViews();}
private:
 void clearViews(){
  if(device_)for(auto& v:views_)v.runtime->releaseAfterCompletion(*device_);
  views_.clear();device_=nullptr;budget_=0;resolution_=TraceResolutionGovernor{};mobileResolution_=ResolutionGovernor{};lastSample_=0;mobilePolicy_=false;gate_.afterGpuIdle();
 }
};
}
