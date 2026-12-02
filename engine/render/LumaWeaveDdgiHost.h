#pragma once
#include "LumaWeaveDdgiViewRegistry.h"
#include "LumaWeaveDdgiPbrResolve.h"
namespace aiverse::render::hybrid {
class DdgiHost {
 DdgiViewRegistry registry_;
 DdgiBudgetGovernor governor_;
 gfx::Device* device_{};
 gfx::ComputeHandle pbr_{};
 bool open_{};
 uint32_t frame_{};
public:
 DdgiHost(uint64_t minRays,uint64_t maxRays):governor_(minRays,maxRays){}
 bool initialize(gfx::Device& d,uint64_t cpu,uint64_t gpu){
  if(device_||!registry_.initialize(d,cpu,gpu))return false;
  pbr_=createDdgiPbrPipeline(d);
  if(!pbr_.valid()){registry_.shutdownAfterGpuIdle();return false;}
  device_=&d;return true;
 }
 bool beginFrame(uint32_t frame,double gpuMs,double targetMs,bool thermal){
  if(!device_||open_||!device_->gpuHealthy())return false;
  frame_=frame;governor_.observe(gpuMs,targetMs,thermal);open_=true;return true;
 }
 DdgiCascadeRuntime* configureView(const DdgiViewKey& key,const std::vector<DdgiCascadePlan>& plans,uint32_t capacity){
  if(!open_)return nullptr;
  if(auto* r=registry_.find(key))return r;
  return registry_.create(key,plans,capacity);
 }
 std::vector<DdgiBudgetGrant> schedule(uint32_t raysPerProbe,uint32_t maxProbes){
  return open_?registry_.schedule(governor_.budget(),frame_,raysPerProbe,maxProbes):std::vector<DdgiBudgetGrant>{};
 }
 // Caller supplies spatial queries and exact existing diffuse indirect lobe.
 bool resolve(const DdgiViewKey& key,gfx::BufferHandle queries,gfx::BufferHandle material,
 gfx::BufferHandle weight,gfx::BufferHandle baseline,gfx::TextureHandle delta,
 uint32_t gridSlot,uint32_t width,uint32_t height,uint32_t capacity,uint64_t lighting,
 float range,float bias,float variance,float exponent,float fade,uint64_t maxReads,bool baselineExact){
  uint64_t n=uint64_t(width)*height;
  if(!open_||!baselineExact||!n||n>capacity||n>UINT32_MAX)return false;
  auto* r=registry_.find(key);if(!r)return false;
  auto irr=r->sample(queries,gridSlot,uint32_t(n),lighting,range,bias,variance,exponent,fade,maxReads);
  return irr.valid()&&dispatchDdgiPbr(*device_,pbr_,irr,material,weight,baseline,delta,width,height,capacity,baselineExact);
 }
 bool endFrame(){if(!open_)return false;open_=false;return true;}
 bool eraseAfterGpuIdle(const DdgiViewKey& key){return !open_&&registry_.eraseAfterGpuIdle(key);}
 void shutdownAfterGpuIdle(){
  if(!device_)return;
  registry_.shutdownAfterGpuIdle();if(pbr_.valid())device_->destroyCompute(pbr_);
  pbr_={};device_=nullptr;open_=false;
 }
};
}
