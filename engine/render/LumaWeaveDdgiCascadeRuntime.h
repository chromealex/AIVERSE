#pragma once
#include "LumaWeaveDdgiVolumeRuntime.h"
#include "LumaWeaveDdgiCascadeCompose.h"
#include <memory>
namespace aiverse::render::hybrid {
class DdgiCascadeRuntime {
 gfx::Device* device_{};
 std::vector<std::unique_ptr<DdgiVolumeRuntime>> volumes_;
 gfx::ComputeHandle sample_{},compose_{},scroll_{};
 gfx::BufferHandle scratch_[3]{};
 uint32_t capacity_{};
 bool closing_{};
public:
 DdgiCascadeRuntime()=default;
 DdgiCascadeRuntime(const DdgiCascadeRuntime&)=delete;
 DdgiCascadeRuntime& operator=(const DdgiCascadeRuntime&)=delete;
 bool initialize(gfx::Device& d,const std::vector<DdgiCascadePlan>& plans,uint32_t capacity,uint64_t cpuBudget,uint64_t gpuBudget){
  if(device_||plans.empty()||plans.size()>16||!capacity)return false;
  uint64_t scratchBytes=uint64_t(capacity)*48;
  if(scratchBytes>gpuBudget)return false;
  gpuBudget-=scratchBytes;
  for(size_t i=0;i<plans.size();++i){
   auto& p=plans[i];uint64_t cpu=uint64_t(p.irradiance.probes)*sizeof(DdgiProbe);
   if(p.volume.grid!=plans[0].volume.grid||p.volume.cascade!=i||p.bytes>gpuBudget||cpu>cpuBudget)return false;
   if(i&&p.volume.spacing<=plans[i-1].volume.spacing)return false;
   gpuBudget-=p.bytes;cpuBudget-=cpu;
  }
  device_=&d;capacity_=capacity;
  sample_=createDdgiSamplePipeline(d);compose_=createDdgiComposePipeline(d);scroll_=createDdgiScrollPipeline(d);
  if(!sample_.valid()||!compose_.valid()||!scroll_.valid()){shutdownAfterGpuIdle();return false;}
  for(auto& h:scratch_){h=allocateDdgiSampleBuffer(d,capacity,false,uint64_t(capacity)*16);if(!h.valid()){shutdownAfterGpuIdle();return false;}}
  for(auto& p:plans){
   auto v=std::make_unique<DdgiVolumeRuntime>();
   if(!v->initialize(d,p,uint64_t(p.irradiance.probes)*sizeof(DdgiProbe),p.bytes)){shutdownAfterGpuIdle();return false;}
   volumes_.push_back(std::move(v));
  }
  return true;
 }
 size_t size()const{return volumes_.size();}
 DdgiVolumeRuntime* volume(size_t i){return !closing_&&i<volumes_.size()?volumes_[i].get():nullptr;}
 bool scroll(size_t i,const DdgiVolumeDesc& next,uint64_t lighting,uint64_t bytes,uint64_t texels){
  auto v=volume(i);return v&&v->scroll(next,scroll_,lighting,bytes,texels);
 }
 // Borrowed result valid for immediate ordered encoding, until next sample call.
 gfx::BufferHandle sample(gfx::BufferHandle queries,uint32_t gridSlot,uint32_t count,uint64_t lighting,
 float range,float bias,float variance,float exponent,float fadeCells,uint64_t maxReads){
  if(!device_||closing_||!count||count>capacity_||volumes_.empty()||uint64_t(count)*8*volumes_.size()>maxReads)return {};
  for(auto h:scratch_)if(h.id==queries.id)return {};
  unsigned current=0,next=1;
  for(size_t i=volumes_.size();i-->0;){
   auto& v=*volumes_[i];auto target=i==volumes_.size()-1?scratch_[current]:scratch_[2];
   if(!v.sample(sample_,queries,target,gridSlot,count,capacity_,lighting,range,bias,variance,exponent,uint64_t(count)*8))return {};
   if(i!=volumes_.size()-1){
    if(!dispatchDdgiCompose(*device_,compose_,queries,scratch_[2],scratch_[current],scratch_[next],v.volume(),gridSlot,count,capacity_,fadeCells))return {};
    std::swap(current,next);
   }
  }
  return scratch_[current];
 }
 void invalidate(){for(auto& v:volumes_)v->invalidate();}
 // Caller must establish device idle before destroying shared pipelines/scratch.
 void shutdownAfterGpuIdle(){
  if(!device_)return;closing_=true;
  for(auto& v:volumes_)v->shutdownAfterGpuIdle();volumes_.clear();
  for(auto& h:scratch_){if(h.valid())device_->destroyBuffer(h);h={};}
  for(auto h:{sample_,compose_,scroll_})if(h.valid())device_->destroyCompute(h);
  sample_={};compose_={};scroll_={};device_=nullptr;capacity_=0;closing_=false;
 }
};
}
