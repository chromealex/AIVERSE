#pragma once
#include "LumaWeaveHybridTemporal.h"
#include <map>
#include <tuple>
#include <limits>
namespace aiverse::render::hybrid {
struct HybridHistoryKey {
 uint64_t world,camera,effect;
 bool operator<(const HybridHistoryKey& b)const{return std::tie(world,camera,effect)<std::tie(b.world,b.camera,b.effect);}
};
class HybridHistoryRegistry {
 struct Entry {
  gfx::BufferHandle buffers[2]{};
  uint64_t fence{},epoch{},bytes{};
  uint32_t width{},height{};
  unsigned active{};
  bool valid{},leased{},quarantined{};
 };
 gfx::Device& dev_;
 std::map<HybridHistoryKey,Entry> entries_;
 uint64_t budget_,used_{};
 size_t limit_;
public:
 struct Lease {HybridLightingBuffer previous{},output{};bool historyValid{};};
 HybridHistoryRegistry(gfx::Device& dev,uint64_t budget,size_t limit):dev_(dev),budget_(budget),limit_(limit){}
 HybridHistoryRegistry(const HybridHistoryRegistry&)=delete;
 HybridHistoryRegistry& operator=(const HybridHistoryRegistry&)=delete;
 bool acquire(HybridHistoryKey key,uint32_t w,uint32_t h,uint64_t epoch,uint64_t completed,Lease& out){
  out={};uint64_t n=uint64_t(w)*h;
  if(!n||n>UINT32_MAX||n>SIZE_MAX/64||!dev_.gpuHealthy()||!dev_.supportsCompute())return false;
  auto it=entries_.find(key);
  if(it!=entries_.end()){
   auto& e=it->second;
   if(e.leased||e.quarantined||e.fence>completed)return false;
   if(e.width!=w||e.height!=h){if(!erase(key,completed))return false;it=entries_.end();}
  }
  if(it==entries_.end()){
   uint64_t bytes=n*64;
   if(entries_.size()>=limit_||bytes>(budget_-used_)/2)return false;
   auto& e=entries_[key];e.width=w;e.height=h;e.bytes=bytes;used_+=2*bytes;
   gfx::BufferDesc d{};d.type=gfx::BufferType::Storage;d.usage=gfx::Usage::Dynamic;d.size=size_t(bytes);d.label="Hybrid temporal history";
   e.buffers[0]=dev_.createBuffer(d);e.buffers[1]=dev_.createBuffer(d);
   if(!e.buffers[0].valid()||!e.buffers[1].valid()){e.quarantined=true;return false;}
   it=entries_.find(key);
  }
  auto& e=it->second;
  if(e.epoch!=epoch){e.valid=false;e.epoch=epoch;}
  e.leased=true;out={{e.buffers[e.active],e.bytes},{e.buffers[1-e.active],e.bytes},e.valid};return true;
 }
 bool finish(HybridHistoryKey key,uint64_t fence,bool accepted){
  auto it=entries_.find(key);if(it==entries_.end()||!it->second.leased)return false;
  auto& e=it->second;e.leased=false;
  if(!fence||fence<e.fence){e.quarantined=true;e.valid=false;return false;}
  e.fence=fence;if(accepted){e.active=1-e.active;e.valid=true;}else e.valid=false;
  return accepted;
 }
 bool erase(HybridHistoryKey key,uint64_t completed){
  auto it=entries_.find(key);if(it==entries_.end())return true;
  auto& e=it->second;if(e.leased||e.quarantined||e.fence>completed)return false;
  for(auto b:e.buffers)if(b.valid())dev_.destroyBuffer(b);
  used_-=2*e.bytes;entries_.erase(it);return true;
 }
 uint64_t bytes()const{return used_;}
 void shutdownAfterGpuIdle(){for(auto& kv:entries_)for(auto b:kv.second.buffers)if(b.valid())dev_.destroyBuffer(b);entries_.clear();used_=0;}
};
// Owner thread only. One monotonic GPU timeline; finish fence covers all
// reads/writes. Epoch changes on cuts, exposure incompatibility, ID reuse.
// Caller sets temporal counts.z from historyValid. Explicit idle shutdown.
}
