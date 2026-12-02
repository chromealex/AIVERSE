#pragma once
#include "ModelAlphaCoverage.h"
#include "LumaWeaveHybridAoAlphaAbi.h"
#include <map>
#include <optional>

namespace aiverse::render::hybrid {
enum class HybridAoResourceAlphaMode:uint8_t { AllMipsEnvelope,BaseLevel,SpatialMipEnvelope };
struct HybridAoResourceAlphaPolicy {
 bool enabled{};
 // BaseLevel is an explicitly certified ray-coverage representation, NOT
 // a claim of equality with raster's derivative-selected mip.
 // Spatial mode uses exact uploaded mip cells when available and fitting;
 // otherwise falls back to the existing conservative global mip interval.
 HybridAoResourceAlphaMode mode{HybridAoResourceAlphaMode::AllMipsEnvelope};
 uint32_t maxTexels{2u*1024u*1024u},maxPages{4096};
 uint64_t epoch{1}; // change to reset an exhausted registry at a safe boundary
 float uvError{1e-6f},alphaError{1e-5f};
 bool operator==(const HybridAoResourceAlphaPolicy&)const=default;
 bool valid()const{
  return !enabled||(epoch&&maxTexels&&maxTexels<=kHybridAoAlphaMaxTexels&&maxPages&&maxPages<=4096&&
   (mode==HybridAoResourceAlphaMode::AllMipsEnvelope||mode==HybridAoResourceAlphaMode::BaseLevel||
    mode==HybridAoResourceAlphaMode::SpatialMipEnvelope)&&
   uvError>=0&&uvError<=.25f&&alphaError>=0&&alphaError<=1);
 }
};
// Owner-thread append-only registry. Weak source keys do not pin unloaded
// model texture leases. Offsets are never recycled within one epoch.
// Failed captures discard their draft; unchanged views reuse the exact atlas.
class HybridAoAlphaRegistry {
 using Key=std::weak_ptr<const ModelAlphaCoverage>;
 using Pages=std::map<Key,HybridAoAlphaPage,std::owner_less<Key>>;
 Pages pages_,pending_;
 std::shared_ptr<const HybridAoAlphaAtlas> current_;
 std::shared_ptr<HybridAoAlphaAtlas> draft_;
 HybridAoResourceAlphaPolicy policy_{};
 uint64_t domain_{},serial_{};
 bool active_{};
protected:
 bool active()const{return active_;}
 HybridAoAlphaPage whitePage()const{
  return {0,1,1,kHybridAoAlphaNearest,policy_.uvError,policy_.alphaError,true};
 }
public:
 void cancel()noexcept{draft_.reset();pending_.clear();active_=false;}
 void reset()noexcept{cancel();current_.reset();pages_.clear();domain_=0;}
 bool begin(uint64_t domain,const HybridAoResourceAlphaPolicy& policy){
  cancel();
  if(!domain||!policy.enabled||!policy.valid())return false;
  if(domain!=domain_||!(policy==policy_)){reset();domain_=domain;policy_=policy;}
  if(!current_){
   if(serial_==UINT64_MAX)return false;
   auto a=std::make_shared<HybridAoAlphaAtlas>();a->revision=++serial_;
   a->certified=true;a->appendOnly=true;a->texels={65535u};current_=std::move(a);
  }
  active_=true;return true;
 }
 uint32_t texelCount()const{
  return draft_?uint32_t(draft_->texels.size()):current_?uint32_t(current_->texels.size()):0;
 }
 uint32_t pageCount()const{return uint32_t(pages_.size()+pending_.size());}
 uint32_t spatialPageCount()const{
  uint32_t n=0;
  for(const auto* pages:{&pages_,&pending_}){
   for(const auto& [key,page]:*pages){
    (void)key;if(page.flags&kHybridAoAlphaSpatialCells)++n;
   }
  }
  return n;
 }
 // Also useful to non-model resource adapters with a certified immutable
 // coverage lease. Caller of this lower-level method owns texture validation.
 std::optional<HybridAoAlphaPage> resolveCoverage(const std::shared_ptr<const ModelAlphaCoverage>& src){
  if(!active_||!src||!src->valid())return std::nullopt;
  Key key(src);
  if(auto it=pages_.find(key);it!=pages_.end())return it->second;
  if(auto it=pending_.find(key);it!=pending_.end())return it->second;
  if(pageCount()>=policy_.maxPages)return std::nullopt;
  const bool envelope=src->hasMips&&policy_.mode!=HybridAoResourceAlphaMode::BaseLevel;
  if(texelCount()>policy_.maxTexels||serial_==UINT64_MAX)return std::nullopt;
  const uint32_t remaining=policy_.maxTexels-texelCount();
  const uint16_t globalWord=uint16_t(uint16_t(src->mipLo)|(uint16_t(src->mipHi)<<8));
  const bool spatial=envelope&&policy_.mode==HybridAoResourceAlphaMode::SpatialMipEnvelope&&
   src->spatial.valid()&&src->spatial.cells.size()<=remaining&&src->mipLo!=src->mipHi&&
   std::any_of(src->spatial.cells.begin(),src->spatial.cells.end(),
    [&](uint16_t word){return word!=globalWord;});
  const bool constant=!spatial&&(envelope||src->alpha.size()==1);
  const uint32_t count=spatial?uint32_t(src->spatial.cells.size()):constant?1:uint32_t(src->alpha.size());
  if(count>remaining)return std::nullopt;
  if(!draft_)draft_=std::make_shared<HybridAoAlphaAtlas>(*current_);
  HybridAoAlphaPage page{uint32_t(draft_->texels.size()),spatial?src->spatial.width:constant?1u:src->width,
   spatial?src->spatial.height:constant?1u:src->height,
   (src->nearest||constant||spatial?kHybridAoAlphaNearest:0u)|(src->repeat?kHybridAoAlphaRepeatU|kHybridAoAlphaRepeatV:0u)|
    (spatial?kHybridAoAlphaSpatialCells:0u),
   policy_.uvError,policy_.alphaError,true};
  // Reserve both allocations before mutating the draft; map insertion can
  // throw but cannot leave a published atlas with untracked texel offsets.
  const size_t need=draft_->texels.size()+count;
  if(need>draft_->texels.capacity())
   draft_->texels.reserve(std::min<size_t>(policy_.maxTexels,
    std::max(need,draft_->texels.capacity()+draft_->texels.capacity()/2+1)));
  auto [it,inserted]=pending_.emplace(key,page);
  if(!inserted)return it->second;
  if(spatial)for(uint16_t word:src->spatial.cells)draft_->texels.push_back(word);
  else if(envelope)draft_->texels.push_back(uint32_t(src->mipLo)|(uint32_t(src->mipHi)<<8));
  else for(uint8_t a:src->alpha)draft_->texels.push_back(uint32_t(a)*257u);
  return page;
 }
 std::shared_ptr<const HybridAoAlphaAtlas> seal(){
  if(!active_)return {};
  if(draft_){
   draft_->revision=++serial_;
   pages_.merge(pending_);current_=std::move(draft_);
  }
  active_=false;return current_;
 }
};
}
