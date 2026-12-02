#pragma once
#include "LumaWeaveHybridDepthPass.h"
#include "LumaWeaveHybridAtlasPack.h"
#include "LumaWeaveHybridFusedDispatch.h"
#include "LumaWeaveHybridResolve.h"
#include "LumaWeaveHybridStreamingDepth.h"
namespace aiverse::render::hybrid {
struct HybridPipelines {
 gfx::ComputeHandle depth{},pack{},trace{},resolve{},streaming{};
 bool valid() const {return (streaming.valid()||(depth.valid()&&pack.valid()))&&trace.valid()&&resolve.valid();}
};
class HybridViewRuntime {
 DepthResources depth_;
 gfx::TextureHandle scratch_[2]{};
 bool streaming_{};
 CompactAtlas layout_{};
 ViewResourceKey key_{};
 gfx::TextureHandle atlas_{},hits_{};
 std::array<gfx::TextureHandle,3> resolved_{};
 uint32_t w_{},h_{};
 uint64_t bytes_{};
 uint32_t published_{},allocatedModes_{};
public:
 HybridViewRuntime()=default;
 HybridViewRuntime(const HybridViewRuntime&)=delete;
 HybridViewRuntime& operator=(const HybridViewRuntime&)=delete;
 uint64_t bytes() const {return bytes_;}
 gfx::TextureHandle result(uint32_t mode) const {return mode<3&&(published_&(1u<<mode))?resolved_[mode]:gfx::TextureHandle{};}
 // Host owns device lifetime and must retire before changing view dimensions.
 bool ensure(gfx::Device& dev,const ViewResourceKey& key,uint32_t w,uint32_t h,
             uint32_t textureLimit,uint64_t budget,uint32_t modes=7,bool streaming=false){
  if(!modes||modes>7)return false;
  if(atlas_.valid())return key_==key&&w_==w&&h_==h&&allocatedModes_==modes&&streaming_==streaming&&bytes_<=budget;
  if(!w||!h||w>key.width||h>key.height||w>textureLimit||h>textureLimit)return false;
  auto layout=planCompactAtlas(key.width,key.height,textureLimit,budget);
  if(!layout)return false;
  uint32_t count=0;for(uint32_t i=0;i<3;++i)if(modes&(1u<<i))++count;
  uint64_t outputBytes=uint64_t(w)*h*(8+8*count);
  if(outputBytes>budget-layout->bytes)return false;
  const auto remaining=budget-layout->bytes-outputBytes;
  auto scratchPlan=planDepthScratch(*layout,remaining);
  if(streaming&&!scratchPlan)return false;
  if(!streaming&&!depth_.allocate(dev,key,remaining))return false;
  auto make=[&](uint32_t x,uint32_t y,gfx::PixelFormat f,const char* label){
   gfx::TextureDesc d{};d.width=x;d.height=y;d.format=f;d.storage=true;
   d.filter=gfx::Filter::Nearest;d.label=label;return dev.createTexture(d);
  };
  atlas_=make(layout->width,layout->height,gfx::PixelFormat::RG32F,"Hybrid atlas");
  hits_=make(w,h,gfx::PixelFormat::RGBA16F,"Hybrid hits");
  bool ok=atlas_.valid()&&hits_.valid();
  if(streaming)for(unsigned i=0;i<2&&ok;++i)if(scratchPlan->width[i]){
   scratch_[i]=make(scratchPlan->width[i],scratchPlan->height[i],gfx::PixelFormat::RG32F,"Hybrid depth scratch");ok=scratch_[i].valid();
  }
  for(uint32_t i=0;i<3&&ok;++i)if(modes&(1u<<i)){
   resolved_[i]=make(w,h,gfx::PixelFormat::RGBA16F,"Hybrid resolved");ok=resolved_[i].valid();
  }
  if(!ok){
   releaseAfterCompletion(dev);return false;
  }
  streaming_=streaming;allocatedModes_=modes;key_=key;layout_=*layout;w_=w;h_=h;bytes_=(streaming?scratchPlan->bytes:depth_.bytes())+layout_.bytes+outputBytes;
  return true;
 }
 bool run(gfx::Device& dev,const HybridPipelines& p,gfx::TextureHandle depth,
          gfx::TextureHandle surface,gfx::TextureHandle scene,FusedUniforms u,uint32_t budget,uint32_t modes=7){
  published_=false;
  if(!p.valid()||!atlas_.valid()||!hits_.valid()||!modes||(modes&~allocatedModes_)!=0)return false;
  u.flags[3]=key_.reversedZ?1u:0u;
  if(streaming_){
   if(!buildStreamingDepth(dev,p.streaming,depth,atlas_,layout_,scratch_,key_.reversedZ))return false;
  }else{
   if(!buildDepthPyramid(dev,p.depth,depth,key_,depth_))return false;
   if(!packDepthAtlas(dev,p.pack,depth_,atlas_,layout_))return false;
  }
  uint32_t done=0;
  for(uint32_t mode=0;mode<3;++mode){
   if(!(modes&(1u<<mode)))continue;
   u.flags[0]=mode;
   if(!dispatchFused(dev,p.trace,atlas_,depth,surface,hits_,layout_,u,w_,h_,budget))return false;
   if(!dispatchResolve(dev,p.resolve,hits_,scene,resolved_[mode],w_,h_,mode))return false;
   done|=1u<<mode;
  }
  published_=done;return done!=0;
 }
 // Fence must cover final consumer submission, not just trace dispatch.
 bool retire(LumaWeaveTextureRetirement& q,uint64_t fence){
  size_t count=depth_.count()+size_t(atlas_.valid())+size_t(hits_.valid());
  for(auto t:resolved_)if(t.valid())++count;
  for(auto t:scratch_)if(t.valid())++count;
  if(!q.prepare(count))return false;
  if(!depth_.retire(q,fence))return false;
  q.retire(atlas_,fence);q.retire(hits_,fence);for(auto& t:resolved_)q.retire(t,fence);
  for(auto& t:scratch_)q.retire(t,fence);
  reset();return true;
 }
 // Only for unsubmitted allocations or host-proven GPU completion.
 void releaseAfterCompletion(gfx::Device& dev){
  depth_.releaseAfterCompletion(dev);
  for(auto* t:{&atlas_,&hits_,&resolved_[0],&resolved_[1],&resolved_[2],&scratch_[0],&scratch_[1]})if(t->valid()){dev.destroyTexture(*t);*t={};}
  reset();
 }
private:
 void reset(){streaming_=false;published_=false;allocatedModes_=0;bytes_=0;w_=h_=0;key_={};layout_={};}
};
}
