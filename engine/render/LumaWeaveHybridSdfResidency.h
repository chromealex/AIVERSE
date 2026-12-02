#pragma once
#include "LumaWeaveHybridSparseSdfPolicy.h"
#include <vector>
namespace aiverse::render::hybrid {
struct SdfResidencyToken {uint32_t slot=UINT32_MAX;uint64_t generation{};};
struct SdfEviction {SdfResidencyToken token;SdfBrickKey key;uint32_t page;};
class SdfResidencyManager {
 enum class State:uint8_t {Free,Reserved,Resident,Retiring};
 struct Slot {SdfBrickKey key{};uint64_t generation{},revision{},lastFrame{},fence{};uint32_t page{};State state{};bool unknownFence{};};
 std::vector<Slot> slots_;
 Slot* get(SdfResidencyToken t){return t.slot<slots_.size()&&t.generation&&slots_[t.slot].generation==t.generation?&slots_[t.slot]:nullptr;}
 static bool safe(const Slot& s,uint64_t completed){return !s.unknownFence&&s.fence<=completed;}
public:
 bool initialize(uint32_t capacity,uint64_t budget){
  if(!slots_.empty()||!capacity||capacity>budget/sizeof(Slot))return false;
  slots_.resize(capacity);return true;
 }
 std::optional<SdfResidencyToken> reserve(SdfBrickKey key,uint32_t page,uint64_t revision,uint64_t frame){
  if(!revision||!frame)return std::nullopt;
  for(const auto& s:slots_)if(s.state!=State::Free&&(s.key==key||s.page==page))return std::nullopt;
  for(uint32_t i=0;i<slots_.size();++i){auto& s=slots_[i];
   if(s.state!=State::Free||s.generation==UINT64_MAX)continue;
   ++s.generation;s.key=key;s.page=page;s.revision=revision;s.lastFrame=frame;s.state=State::Reserved;
   return SdfResidencyToken{i,s.generation};
  }
  return std::nullopt;
 }
 // Only after verified GPU publication and completion.
 bool confirm(SdfResidencyToken t,uint64_t revision){
  auto* s=get(t);if(!s||s->state!=State::Reserved||s->revision!=revision)return false;
  s->state=State::Resident;return true;
 }
 bool touch(SdfResidencyToken t,uint64_t frame,uint64_t fence){
  auto* s=get(t);if(!s||s->state!=State::Resident)return false;
  if(frame>s->lastFrame)s->lastFrame=frame;
  if(!fence)s->unknownFence=true;else if(fence>s->fence)s->fence=fence;
  return true;
 }
 std::optional<SdfEviction> candidate(uint64_t completed)const{
  uint32_t best=UINT32_MAX;
  for(uint32_t i=0;i<slots_.size();++i){const auto& s=slots_[i];
   if(s.state!=State::Resident||!safe(s,completed))continue;
   if(best==UINT32_MAX||s.lastFrame<slots_[best].lastFrame)best=i;
  }
  if(best==UINT32_MAX)return std::nullopt;
  const auto& s=slots_[best];return SdfEviction{{best,s.generation},s.key,s.page};
 }
 // Host stops new consumers and invalidates page mapping before retirement.
 bool retire(SdfResidencyToken t,uint64_t invalidationFence){
  auto* s=get(t);if(!s||(s->state!=State::Resident&&s->state!=State::Reserved))return false;
  s->state=State::Retiring;
  if(!invalidationFence)s->unknownFence=true;else if(invalidationFence>s->fence)s->fence=invalidationFence;
  return true;
 }
 void collect(uint64_t completed){
  for(auto& s:slots_)if(s.state==State::Retiring&&safe(s,completed)){auto g=s.generation;s={};s.generation=g;}
 }
 void afterGpuIdle(){for(auto& s:slots_){s.unknownFence=false;s.fence=0;}collect(0);}
};
}
