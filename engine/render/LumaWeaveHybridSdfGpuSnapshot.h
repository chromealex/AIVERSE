#pragma once
#include "LumaWeaveHybridSdfClipmap.h"
#include "../gfx/Gfx.h"
namespace aiverse::render::hybrid {
class SdfGpuSnapshots {
 struct Slot {gfx::BufferHandle pages{},samples{};uint64_t fence{},bytes{};bool pending{},used{};};
 Slot slots_[2]{};
 gfx::Device* device_{};
 int active_=-1;
 static bool safe(const Slot& s,uint64_t completed){
  return !s.pending&&(!s.used||(s.fence&&s.fence<=completed));
 }
 void release(Slot& s){
  if(s.pages.valid())device_->destroyBuffer(s.pages);
  if(s.samples.valid())device_->destroyBuffer(s.samples);
  s={};
 }
public:
 SdfGpuSnapshots()=default;
 SdfGpuSnapshots(const SdfGpuSnapshots&)=delete;
 SdfGpuSnapshots& operator=(const SdfGpuSnapshots&)=delete;
 // Input samples are packed as two signed 16-bit values per uint32 word.
 // Caller validates page references against this exact immutable payload.
 bool publish(gfx::Device& dev,const std::vector<SdfGpuPage>& pages,
 const std::vector<uint32_t>& samples,uint64_t budget,uint64_t completed){
  if(device_&&device_!=&dev)return false;
  if(!dev.gpuHealthy()||!dev.supportsCompute()||pages.empty()||samples.empty())return false;
  if(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)return false;
  int i=active_==0?1:0;auto& s=slots_[i];
  if(!safe(s,completed))return false;
  uint64_t pb=uint64_t(pages.size())*sizeof(SdfGpuPage),sb=uint64_t(samples.size())*4;
  uint64_t retained=active_>=0?slots_[active_].bytes:0;
  if(retained>budget||pb>budget-retained||sb>budget-retained-pb)return false;
  device_=&dev;release(s);
  gfx::BufferDesc d{};d.type=gfx::BufferType::Storage;d.usage=gfx::Usage::Immutable;
  d.size=size_t(pb);d.data=pages.data();d.label="SDF page snapshot";
  s.pages=dev.createBuffer(d);
  d.size=size_t(sb);d.data=samples.data();d.label="SDF sample snapshot";
  s.samples=dev.createBuffer(d);
  // Even partial allocation may have encoded upload work. Quarantine until
  // caller marks submission or proves idle.
  s.bytes=pb+sb;s.pending=true;
  if(!s.pages.valid()||!s.samples.valid())return false;
  active_=i;return true;
 }
 gfx::BufferHandle pages()const{return active_>=0?slots_[active_].pages:gfx::BufferHandle{};}
 gfx::BufferHandle samples()const{return active_>=0?slots_[active_].samples:gfx::BufferHandle{};}
 // Call before encoding any consumer of the active snapshot.
 void markUse(){if(active_>=0)slots_[active_].pending=true;}
 // Fence must cover all pending uploads and consumers, including failures.
 void markSubmitted(uint64_t fence){
  for(auto& s:slots_)if(s.pending){s.pending=false;s.used=true;s.fence=fence;}
 }
 bool shutdown(uint64_t completed){
  for(auto& s:slots_)if(!safe(s,completed))return false;
  shutdownAfterGpuIdle();return true;
 }
 void shutdownAfterGpuIdle(){
  if(device_)for(auto& s:slots_)release(s);
  device_=nullptr;active_=-1;
 }
};
}
