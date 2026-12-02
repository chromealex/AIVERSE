#pragma once
#include "LumaWeaveSdfGpuEncoding.h"
#include <vector>
#include <optional>
namespace aiverse::render::hybrid {
// CPU residency metadata. Owner thread only. Upload and page-table publication
// must be ordered before GPU use; callers must mark every referenced slot.
class SdfGpuResidency {
 enum class State { Free, Pending, Resident, Retired };
 struct Slot { State state=State::Free; SdfBrickKey key{}; uint64_t revision{},ticket{},fence{},lastUse{}; bool unknownFence{}; };
 std::vector<Slot> slots_;
 std::map<SdfBrickKey,uint32_t> pages_;
 uint64_t serial_{};
public:
 struct Reservation { uint32_t slot; uint64_t ticket; };
 explicit SdfGpuResidency(uint32_t capacity):slots_(capacity){}
 std::optional<Reservation> reserve(const SdfBrickKey& key,uint64_t revision){
  if(!key.world||key.level>=16||!revision||pages_.count(key)||serial_==UINT64_MAX)return std::nullopt;
  for(uint32_t i=0;i<slots_.size();++i)if(slots_[i].state==State::Free){
   pages_.emplace(key,i);slots_[i]={State::Pending,key,revision,++serial_,0,0,false};
   return Reservation{i,serial_};
  }
  return std::nullopt;
 }
 bool publish(Reservation r){
  if(r.slot>=slots_.size())return false;
  auto& s=slots_[r.slot];if(s.state!=State::Pending||s.ticket!=r.ticket)return false;
  s.state=State::Resident;return true;
 }
 std::optional<uint32_t> lookup(const SdfBrickKey& key,uint64_t revision)const{
  auto it=pages_.find(key);if(it==pages_.end())return std::nullopt;
  const auto& s=slots_[it->second];
  if(s.state!=State::Resident||s.revision!=revision)return std::nullopt;
  return it->second;
 }
 bool markUsed(uint32_t slot,uint64_t fence,uint64_t frame){
  if(slot>=slots_.size())return false;
  auto& s=slots_[slot];if(s.state!=State::Resident&&s.state!=State::Pending)return false;
  s.unknownFence|=!fence;s.fence=std::max(s.fence,fence);s.lastUse=std::max(s.lastUse,frame);return true;
 }
 bool retire(const SdfBrickKey& key){
  auto it=pages_.find(key);if(it==pages_.end())return false;
  slots_[it->second].state=State::Retired;pages_.erase(it);return true;
 }
 void collect(uint64_t completed){
  for(auto& s:slots_)if(s.state==State::Retired&&!s.unknownFence&&(!s.fence||(completed&&completed>=s.fence)))s=Slot{};
 }
 void collectAfterGpuIdle(){for(auto& s:slots_)if(s.state==State::Retired)s=Slot{};}
 std::optional<SdfBrickKey> evictionCandidate()const{
  const Slot* best=nullptr;
  for(const auto& s:slots_)if(s.state==State::Resident&&(!best||s.lastUse<best->lastUse))best=&s;
  if(!best)return std::nullopt;return best->key;
 }
 uint64_t payloadBytes()const{return uint64_t(slots_.size())*sizeof(SdfGpuBrick);}
};
}
