#pragma once
#include "LumaWeaveHybridAoGpuMorton.h"
#include "LumaWeaveHybridAoGeometryRing.h"
#include <array>

namespace aiverse::render::hybrid {
// Persistent permutation is 4 bytes per reserved triangle. The raw triangles
// and 2 key arrays are build-only scratch, shared by ordered dispatches within
// one submission. Independent slots for overlapping submissions; no waits.
struct HybridAoRegionalMortonMemory {
 uint64_t persistent{},scratch{};
 bool valid{};
};
inline HybridAoRegionalMortonMemory hybridAoRegionalMortonMemory(
 uint32_t arenaTriangles,uint32_t dirtyTriangles,bool sorting){
 if(!arenaTriangles||arenaTriangles>4000000||dirtyTriangles>arenaTriangles)return {};
 return {uint64_t(arenaTriangles)*4,uint64_t(dirtyTriangles)*(sorting?64:48),true};
}
class HybridAoMortonScratch {
public:
 struct Slot {
  HybridLightingBuffer raw{},keys[2]{};
  uint32_t capacity{};
  uint64_t bytes{},fence{};
  bool sorting{},ready{};
 };
private:
 std::array<Slot,3> slots_{};
 gfx::Device* device_{};
 HybridAoPublicationStatus status_{HybridAoPublicationStatus::Idle};
 bool quarantined_{};
 void release(Slot& s){
  if(device_)for(auto b:{s.raw,s.keys[0],s.keys[1]})if(b.handle.valid())device_->destroyBuffer(b.handle);
  s={};
 }
 uint64_t pinned(uint64_t completed,const Slot* except=nullptr)const{
  uint64_t n=0;for(auto& s:slots_)if(&s!=except&&s.fence>completed)n+=s.bytes;return n;
 }
 bool allocate(gfx::Device& d,Slot& s,uint32_t n,bool sorting,uint64_t fence){
  s.capacity=n;s.sorting=sorting;s.bytes=uint64_t(n)*(sorting?64:48);s.fence=fence;
  gfx::BufferDesc b{};b.type=gfx::BufferType::Storage;b.usage=gfx::Usage::Immutable;
  b.size=size_t(uint64_t(n)*48);b.label="Hybrid AO pooled Morton raw";
  s.raw={d.createBuffer(b),b.size};if(!s.raw.handle.valid())return false;
  if(sorting){
   b.size=size_t(uint64_t(n)*8);b.label="Hybrid AO pooled Morton keys A";
   s.keys[0]={d.createBuffer(b),b.size};if(!s.keys[0].handle.valid())return false;
   b.label="Hybrid AO pooled Morton keys B";
   s.keys[1]={d.createBuffer(b),b.size};if(!s.keys[1].handle.valid())return false;
   if(s.raw.handle.id==s.keys[0].handle.id||s.raw.handle.id==s.keys[1].handle.id||
      s.keys[0].handle.id==s.keys[1].handle.id)return false;
  }
  s.ready=true;return true;
 }
public:
 HybridAoMortonScratch()=default;
 HybridAoMortonScratch(const HybridAoMortonScratch&)=delete;
 HybridAoMortonScratch& operator=(const HybridAoMortonScratch&)=delete;
 uint64_t bytes()const{uint64_t n=0;for(auto& s:slots_)n+=s.bytes;return n;}
 uint32_t slots()const{uint32_t n=0;for(auto& s:slots_)if(s.bytes)++n;return n;}
 HybridAoPublicationStatus status()const{return status_;}
 bool aliases(gfx::BufferHandle h)const{
  if(!h.valid())return false;
  for(auto& s:slots_)for(auto b:{s.raw,s.keys[0],s.keys[1]})if(b.handle.id==h.id)return true;
  return false;
 }
 // Release only proven completed slots, not the current submission even
 // when its last build pass has already been encoded.
 void trimCompleted(uint64_t target,uint64_t completed){
  if(quarantined_)return;
  if(device_)completed=std::min(completed,device_->gpuCompletedFence());
  for(auto& s:slots_)if(bytes()>target&&s.bytes&&s.fence<=completed)release(s);
 }
 bool canShutdown(uint64_t completed)const{
  if(quarantined_)return false;
  if(device_)completed=std::min(completed,device_->gpuCompletedFence());
  for(auto& s:slots_)if(s.fence>completed)return false;
  return true;
 }
 // Non-mutating admission check, used to decide whether an advisory
 // quality rebuild fits without sacrificing the mandatory refit path.
 bool canPrepare(gfx::Device& d,uint32_t n,bool sorting,uint64_t budget)const{
  const auto fence=d.gpuSubmissionFence(),completed=d.gpuCompletedFence();
  if(quarantined_||(device_&&device_!=&d)||!fence||fence<=completed||
     !d.gpuHealthy()||!d.supportsCompute()||n>4000000)return false;
  const uint64_t live=pinned(completed);
  if(!n)return live<=budget;
  const uint64_t need=uint64_t(n)*(sorting?64:48);
  if(need>budget||need>SIZE_MAX)return false;
  for(const auto& s:slots_){
   if(!s.ready||s.capacity<n||(sorting&&!s.sorting)||(s.fence>completed&&s.fence!=fence))continue;
   const uint64_t other=pinned(completed,&s);
   if(other<=budget&&s.bytes<=budget-other)return true;
  }
  if(live>budget||need>budget-live)return false;
  for(const auto& s:slots_)if(!s.bytes||s.fence<=completed)return true;
  return false;
 }
 // Called before BLAS mutation. A null result with Ready means no dirty
 // geometry and thus no scratch needed. Other null results refuse admission.
 Slot* prepare(gfx::Device& d,uint32_t n,bool sorting,uint64_t budget){
  status_=HybridAoPublicationStatus::InvalidSnapshot;
  if(quarantined_){status_=HybridAoPublicationStatus::Quarantined;return nullptr;}
  const uint64_t fence=d.gpuSubmissionFence(),completed=d.gpuCompletedFence();
  if((device_&&device_!=&d)||!fence||fence<=completed||!d.gpuHealthy()||
     !d.supportsCompute()||n>4000000)return nullptr;
  device_=&d;
  if(!n){
   trimCompleted(budget,completed);
   status_=bytes()<=budget?HybridAoPublicationStatus::Ready:HybridAoPublicationStatus::BudgetExceeded;
   return nullptr;
  }
  const uint64_t need=uint64_t(n)*(sorting?64:48);
  if(need>budget||need>SIZE_MAX){status_=HybridAoPublicationStatus::BudgetExceeded;return nullptr;}
  Slot* chosen=nullptr;
  for(auto& s:slots_){
   if(!s.ready||s.capacity<n||(sorting&&!s.sorting)||(s.fence>completed&&s.fence!=fence))continue;
   const uint64_t other=pinned(completed,&s);
   if(other>budget||s.bytes>budget-other)continue;
   if(!chosen||s.bytes<chosen->bytes)chosen=&s;
  }
  if(chosen){
   for(auto& s:slots_)if(&s!=chosen&&bytes()>budget&&s.bytes&&s.fence<=completed)release(s);
   if(bytes()>budget){status_=HybridAoPublicationStatus::BudgetExceeded;return nullptr;}
   chosen->fence=fence;status_=HybridAoPublicationStatus::Ready;return chosen;
  }
  const uint64_t live=pinned(completed);
  if(live>budget||need>budget-live){status_=HybridAoPublicationStatus::BudgetExceeded;return nullptr;}
  // Keep the new allocation minimal: discard completed scratch if no
  // compatible existing capacity fits this view's budget.
  for(auto& s:slots_)if(s.bytes&&s.fence<=completed)release(s);
  for(auto& s:slots_)if(!s.bytes){chosen=&s;break;}
  if(!chosen){status_=HybridAoPublicationStatus::InFlight;return nullptr;}
  bool ok=false;
  try{ok=allocate(d,*chosen,n,sorting,fence);}catch(...){quarantined_=true;}
  if(quarantined_||!d.gpuHealthy()||d.gpuSubmissionFence()!=fence){
   quarantined_=true;status_=HybridAoPublicationStatus::Quarantined;return nullptr;
  }
  if(!ok){status_=HybridAoPublicationStatus::UploadFailed;return nullptr;}
  status_=HybridAoPublicationStatus::Ready;return chosen;
 }
 void quarantine(){quarantined_=true;status_=HybridAoPublicationStatus::Quarantined;}
 void shutdownAfterGpuIdle(){
  for(auto& s:slots_)release(s);device_=nullptr;quarantined_=false;status_=HybridAoPublicationStatus::Idle;
 }
};
}
