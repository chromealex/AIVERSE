#pragma once
#include "LumaWeaveSdfGpuResidency.h"
namespace aiverse::render::hybrid {
// One table per stable grid. Coordinates are relative to per-level brick origins.
// Empty entries use slotPlusOne=0. Immutable table per submitted GPU version.
struct alignas(16) SdfGpuPage {
 int32_t x{},y{},z{};
 uint32_t level{};
 uint32_t slotPlusOne{},reserved0{},reserved1{},reserved2{};
};
static_assert(sizeof(SdfGpuPage)==32);
inline uint32_t sdfPageHash(int32_t x,int32_t y,int32_t z,uint32_t level){
 uint32_t h=uint32_t(x)*73856093u ^ uint32_t(y)*19349663u ^ uint32_t(z)*83492791u ^ level*2654435761u;
 h^=h>>16;h*=0x7feb352du;h^=h>>15;return h;
}
class SdfGpuPageTable {
 std::vector<SdfGpuPage> pages_;
 uint32_t count_{};
public:
 static constexpr uint32_t maxProbes=32;
 bool reset(uint32_t capacity,uint64_t budget){
  if(capacity<2||(capacity&(capacity-1))||uint64_t(capacity)*sizeof(SdfGpuPage)>budget)return false;
  pages_.assign(capacity,{});count_=0;return true;
 }
 bool insert(int32_t x,int32_t y,int32_t z,uint32_t level,uint32_t slot){
  if(pages_.empty()||level>=16||slot==UINT32_MAX)return false;
  uint32_t mask=uint32_t(pages_.size()-1),h=sdfPageHash(x,y,z,level);
  for(uint32_t i=0;i<maxProbes&&i<pages_.size();++i){
   auto& p=pages_[(h+i)&mask];
   if(!p.slotPlusOne){
    if(count_>=pages_.size()/2)return false;
    p={x,y,z,level,slot+1,0,0,0};++count_;return true;
   }
   if(p.x==x&&p.y==y&&p.z==z&&p.level==level)return p.slotPlusOne==slot+1;
  }
  return false;
 }
 std::optional<uint32_t> lookup(int32_t x,int32_t y,int32_t z,uint32_t level)const{
  if(pages_.empty()||level>=16)return std::nullopt;
  uint32_t mask=uint32_t(pages_.size()-1),h=sdfPageHash(x,y,z,level);
  for(uint32_t i=0;i<maxProbes&&i<pages_.size();++i){
   const auto& p=pages_[(h+i)&mask];
   if(!p.slotPlusOne)return std::nullopt;
   if(p.x==x&&p.y==y&&p.z==z&&p.level==level)return p.slotPlusOne-1;
  }
  return std::nullopt;
 }
 const std::vector<SdfGpuPage>& pages()const{return pages_;}
 uint64_t bytes()const{return uint64_t(pages_.size())*sizeof(SdfGpuPage);}
};
}
