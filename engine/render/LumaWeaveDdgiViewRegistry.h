#pragma once
#include "LumaWeaveDdgiCascadeRuntime.h"
#include "LumaWeaveDdgiAdaptiveBudget.h"
namespace aiverse::render::hybrid {
struct DdgiViewKey {
 uint64_t world{},camera{},grid{},deviceGeneration{};
 bool operator==(const DdgiViewKey& o)const{
 return world==o.world&&camera==o.camera&&grid==o.grid&&deviceGeneration==o.deviceGeneration;
 }
};
class DdgiViewRegistry {
 struct Entry {DdgiViewKey key;uint64_t cpu{},gpu{};std::unique_ptr<DdgiCascadeRuntime> runtime;};
 gfx::Device* device_{};
 uint64_t cpuLimit_{},gpuLimit_{},cpuUsed_{},gpuUsed_{};
 std::vector<Entry> entries_;
public:
 DdgiViewRegistry()=default;
 DdgiViewRegistry(const DdgiViewRegistry&)=delete;
 DdgiViewRegistry& operator=(const DdgiViewRegistry&)=delete;
 bool initialize(gfx::Device& d,uint64_t cpu,uint64_t gpu){
  if(device_||!cpu||!gpu||!d.gpuHealthy())return false;
  device_=&d;cpuLimit_=cpu;gpuLimit_=gpu;return true;
 }
 DdgiCascadeRuntime* find(const DdgiViewKey& key){
  for(auto& e:entries_)if(e.key==key)return e.runtime.get();return nullptr;
 }
 DdgiCascadeRuntime* create(const DdgiViewKey& key,const std::vector<DdgiCascadePlan>& plans,uint32_t capacity){
  if(!device_||!key.world||!key.camera||!key.grid||!key.deviceGeneration||find(key)||entries_.size()>=32||plans.empty()||!capacity)return nullptr;
  uint64_t cpu=0,gpu=uint64_t(capacity)*48;
  if(gpu>gpuLimit_-gpuUsed_)return nullptr;
  for(auto& p:plans){
   uint64_t c=uint64_t(p.irradiance.probes)*sizeof(DdgiProbe);
   if(p.volume.grid!=key.grid||c>cpuLimit_-cpuUsed_-cpu||p.bytes>gpuLimit_-gpuUsed_-gpu)return nullptr;
   cpu+=c;gpu+=p.bytes;
   for(auto& e:entries_)for(size_t i=0;i<e.runtime->size();++i)
    if(e.runtime->volume(i)->volume().desc().volume==p.volume.volume)return nullptr;
  }
  auto r=std::make_unique<DdgiCascadeRuntime>();
  if(!r->initialize(*device_,plans,capacity,cpu,gpu))return nullptr;
  auto result=r.get();entries_.push_back({key,cpu,gpu,std::move(r)});cpuUsed_+=cpu;gpuUsed_+=gpu;return result;
 }
 // Only after device idle, with no outstanding borrowed handles.
 bool eraseAfterGpuIdle(const DdgiViewKey& key){
  for(auto i=entries_.begin();i!=entries_.end();++i)if(i->key==key){
   i->runtime->shutdownAfterGpuIdle();cpuUsed_-=i->cpu;gpuUsed_-=i->gpu;entries_.erase(i);return true;
  }
  return false;
 }
 std::vector<DdgiBudgetGrant> schedule(uint64_t rays,uint32_t frame,uint32_t raysPerProbe,uint32_t maxProbes){
  std::vector<DdgiBudgetRequest> requests;
  for(auto& e:entries_)for(size_t i=0;i<e.runtime->size();++i){
   const auto& v=e.runtime->volume(i)->volume();
   // Probe metadata is a fixed uint32_t GPU ABI field, not a C++ enum.
   uint32_t fresh=0;
   for(size_t j=0;j<v.size();++j)
    if(v.probe(uint32_t(j))->state==uint32_t(DdgiProbeState::Uninitialized))++fresh;
   requests.push_back({v.desc().volume,v.desc().cascade,uint32_t(v.size()),raysPerProbe,maxProbes,fresh});
  }
  return distributeDdgiBudget(requests,rays,frame);
 }
 void shutdownAfterGpuIdle(){
  for(auto& e:entries_)e.runtime->shutdownAfterGpuIdle();
  entries_.clear();device_=nullptr;cpuUsed_=gpuUsed_=0;
 }
 uint64_t gpuBytes()const{return gpuUsed_;}
 uint64_t cpuBytes()const{return cpuUsed_;}
};
}
