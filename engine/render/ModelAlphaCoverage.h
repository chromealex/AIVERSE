#pragma once
#include "ModelAlphaSpatialCoverage.h"
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace aiverse::render {
// Immutable CPU alpha retained from the actual successful texture upload.
// Shared with Image leases; independent of decoded RGBA / native mip storage.
// A single byte represents a constant base image, otherwise one byte/texel.
inline constexpr uint64_t kModelAlphaCoverageBudget=64ull*1024*1024;
inline constexpr uint32_t kModelAlphaMaxPixels=16u*1024u*1024u;
inline std::atomic<uint64_t> modelAlphaCoverageBytes{};
struct ModelAlphaCoverage {
 uint32_t width{},height{};
 bool nearest{},repeat{},hasMips{};
 uint8_t mipLo{},mipHi{255};
 uint8_t baseRedMax{255}; // Conservative ceiling for signed authored relief in this exact upload.
 std::vector<uint8_t> alpha;
 ModelAlphaSpatialCoverage spatial; // optional exact-mip cell intervals
 uint64_t charged{};
 ModelAlphaCoverage()=default;
 ModelAlphaCoverage(const ModelAlphaCoverage&)=delete;
 ModelAlphaCoverage& operator=(const ModelAlphaCoverage&)=delete;
 ~ModelAlphaCoverage(){modelAlphaCoverageBytes.fetch_sub(charged,std::memory_order_relaxed);}
 bool valid()const{
  return width&&height&&width<=4096&&height<=4096&&
   uint64_t(width)*height<=kModelAlphaMaxPixels&&
   (alpha.size()==1||alpha.size()==uint64_t(width)*height)&&mipLo<=mipHi;
 }
};
// Include explicit authored mip values, if any, in the envelope. Ordinary
// RHI-generated UNORM mips are convex filters of base alpha; the caller
// chooses whether to certify this representation for its backend.
inline void extendModelAlphaEnvelope(std::span<const uint8_t> rgba,uint8_t& lo,uint8_t& hi){
 for(size_t i=3;i<rgba.size();i+=4){lo=std::min(lo,rgba[i]);hi=std::max(hi,rgba[i]);}
}
inline std::shared_ptr<const ModelAlphaCoverage> retainModelAlphaCoverage(
 uint32_t width,uint32_t height,std::span<const uint8_t> rgba,bool nearest,bool repeat,
 bool hasMips,uint8_t extraLo=255,uint8_t extraHi=0,
 std::span<const ModelAlphaMipView> exactMips={}) noexcept{
 const uint64_t pixels=uint64_t(width)*height;
 if(!width||!height||width>4096||height>4096||pixels>kModelAlphaMaxPixels||
    rgba.size()!=pixels*4)return {};
 uint8_t lo=255,hi=0,baseRedMax=0;
 for(size_t i=0;i<rgba.size();i+=4){
  baseRedMax=std::max(baseRedMax,rgba[i]);
  lo=std::min(lo,rgba[i+3]);hi=std::max(hi,rgba[i+3]);
 }
 const uint8_t baseLo=lo;
 const size_t count=lo==hi?1:size_t(pixels);
 // Compute the optional bounded spatial envelope only from actual supplied
 // mip payloads. Extra extrema not covered by that chain disable spatial
 // provenance rather than narrowing an unknown driver-generated level.
 ModelAlphaSpatialCoverage spatial;
 if(!exactMips.empty()){
  if(!hasMips||exactMips.size()>12)return {};
  uint32_t mw=width,mh=height;
  for(const auto& level:exactMips){
   if(mw==1&&mh==1)return {};
   mw=std::max(1u,mw/2);mh=std::max(1u,mh/2);
   if(!level.valid()||level.width!=mw||level.height!=mh)return {};
   for(uint32_t y=0;y<level.height;++y)for(uint32_t x=0;x<level.width;++x){
    const auto a=level.at(x,y);lo=std::min(lo,a);hi=std::max(hi,a);
   }
  }
  // Even if spatial allocation fails the exact global extrema survive.
  if(extraLo>=lo&&extraHi<=hi)try{
   buildModelAlphaSpatialCoverage({width,height,rgba},exactMips,repeat,spatial);
  }catch(...){spatial={};}
 }
 uint64_t charge=count+sizeof(ModelAlphaCoverage)+spatial.cells.capacity()*sizeof(uint16_t);
 uint64_t used=modelAlphaCoverageBytes.load(std::memory_order_relaxed);
 for(;;){
  if(used>kModelAlphaCoverageBudget||charge>kModelAlphaCoverageBudget-used){
   // Spatial data is an optimization: retain base/global coverage if that
   // fits. Never charge retained allocations beyond the shared budget.
   if(!spatial.cells.empty()){
    spatial={};charge=count+sizeof(ModelAlphaCoverage);
    used=modelAlphaCoverageBytes.load(std::memory_order_relaxed);continue;
   }
   return {};
  }
  if(modelAlphaCoverageBytes.compare_exchange_weak(used,used+charge,std::memory_order_relaxed))break;
 }
 std::shared_ptr<ModelAlphaCoverage> p;
 try{
  p=std::make_shared<ModelAlphaCoverage>();p->charged=charge;p->baseRedMax=baseRedMax;
  p->width=width;p->height=height;p->nearest=nearest;p->repeat=repeat;p->hasMips=hasMips;
  p->mipLo=std::min(lo,extraLo);p->mipHi=std::max(hi,extraHi);
  p->spatial=std::move(spatial);
  p->alpha.resize(count);
  if(count==1)p->alpha[0]=baseLo;else for(size_t i=0;i<count;++i)p->alpha[i]=rgba[4*i+3];
  return p;
 }catch(...){
  if(!p)modelAlphaCoverageBytes.fetch_sub(charge,std::memory_order_relaxed);
  return {};
 }
}
}
