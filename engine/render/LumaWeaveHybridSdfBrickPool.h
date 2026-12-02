#pragma once
#include "LumaWeaveHybridSparseSdfPolicy.h"
#include <vector>
#include <algorithm>
namespace aiverse::render::hybrid {
struct SdfBrickHandle {uint32_t slot=UINT32_MAX;uint64_t generation{};};
class SdfBrickPool {
 struct Slot {
  SdfBrickKey key{};uint64_t generation{},revision{};
  float scale{},error{};
  SdfResidency state=SdfResidency::Missing;
 };
 std::vector<Slot> slots_;
 std::vector<int16_t> samples_;
 size_t stride_{};
 bool matches(SdfBrickHandle h)const{
  return h.slot<slots_.size()&&h.generation&&slots_[h.slot].generation==h.generation&&slots_[h.slot].state!=SdfResidency::Missing;
 }
public:
 bool initialize(uint32_t cells,uint32_t capacity,uint64_t budget){
  if(!slots_.empty()||!capacity)return false;
  auto bytes=sdfBrickBytes(cells);
  if(!bytes||capacity>budget/(bytes+sizeof(Slot)))return false;
  if(uint64_t(capacity)*bytes/2>samples_.max_size()||capacity>slots_.max_size())return false;
  std::vector<Slot> slots(capacity);
  std::vector<int16_t> samples(size_t(uint64_t(capacity)*bytes/2));
  slots_.swap(slots);samples_.swap(samples);stride_=size_t(bytes/2);return true;
 }
 std::optional<SdfBrickHandle> find(const SdfBrickKey& key)const{
  for(uint32_t i=0;i<slots_.size();++i)if(slots_[i].state!=SdfResidency::Missing&&slots_[i].key==key)
   return SdfBrickHandle{i,slots_[i].generation};
  return std::nullopt;
 }
 std::optional<SdfBrickHandle> reserve(const SdfBrickKey& key,uint64_t revision){
  if(!revision||find(key))return std::nullopt;
  for(uint32_t i=0;i<slots_.size();++i){
   auto& s=slots_[i];if(s.state!=SdfResidency::Missing||s.generation==UINT64_MAX)continue;
   ++s.generation;s.key=key;s.revision=revision;s.state=SdfResidency::Pending;
   return SdfBrickHandle{i,s.generation};
  }
  return std::nullopt;
 }
 bool publish(SdfBrickHandle h,const float* values,size_t count,float scale,float generationError){
  if(!matches(h)||!values||count!=stride_||!(scale>0)||!std::isfinite(scale)||
   !std::isfinite(generationError)||generationError<0)return false;
  auto& s=slots_[h.slot];if(s.state!=SdfResidency::Pending)return false;
  float error=generationError+scale;
  if(!std::isfinite(error))return false;
  for(size_t i=0;i<count;++i)if(!std::isfinite(values[i])||std::abs(double(values[i])/scale)>32767.0)return false;
  auto* dst=samples_.data()+size_t(h.slot)*stride_;
  for(size_t i=0;i<count;++i)dst[i]=int16_t(std::round(double(values[i])/scale));
  s.scale=scale;s.error=error;s.state=SdfResidency::Resident;return true;
 }
 SdfSample sample(SdfBrickHandle h,size_t index)const{
  if(!matches(h)||index>=stride_)return {};
  const auto& s=slots_[h.slot];if(s.state!=SdfResidency::Resident)return {0,0,s.state,s.revision};
  return {float(samples_[size_t(h.slot)*stride_+index])*s.scale,s.error,s.state,s.revision};
 }
 bool invalidate(SdfBrickHandle h){if(!matches(h))return false;slots_[h.slot].state=SdfResidency::Stale;return true;}
 // CPU pool only: GPU snapshots must own copies or retire before reuse.
 bool release(SdfBrickHandle h){if(!matches(h))return false;slots_[h.slot].state=SdfResidency::Missing;return true;}
 bool exportBrick(const SdfBrickKey& key,SdfBrickHandle h,uint64_t revision,float scale,float error,std::vector<uint32_t>& out)const{
  if(!matches(h))return false;
  const auto& s=slots_[h.slot];
  if(!(s.key==key)||s.state!=SdfResidency::Resident||s.revision!=revision||s.scale!=scale||s.error!=error)return false;
  const auto* src=samples_.data()+size_t(h.slot)*stride_;
  for(size_t i=0;i<stride_;i+=2){
   uint32_t lo=uint16_t(src[i]),hi=i+1<stride_?uint16_t(src[i+1]):0;
   out.push_back(lo|(hi<<16));
  }
  return true;
 }
 size_t samplesPerBrick()const{return stride_;}
 uint64_t bytes()const{return uint64_t(slots_.size())*sizeof(Slot)+uint64_t(samples_.size())*sizeof(int16_t);}
};
}
