#pragma once
#include "LumaWeaveHybridSdfClipDescriptors.h"
#include "LumaWeaveHybridSdfClipTraceDispatch.h"
#include <cstring>
#include <type_traits>
namespace aiverse::render::hybrid {
class SdfClipUpload {
 gfx::Device* dev_{};
 gfx::BufferHandle levels_{},pages_{},identities_{},revisions_{};
 SdfClipDescriptors mirror_;
 bool valid_{},pending_{},used_{};
 uint64_t fence_{};
public:
 SdfClipUpload()=default;
 SdfClipUpload(const SdfClipUpload&)=delete;
 SdfClipUpload& operator=(const SdfClipUpload&)=delete;
 bool upload(gfx::Device& dev,const SdfClipDescriptors& p,uint64_t memoryBudget,uint64_t transferBudget,uint64_t completed){
  if((dev_&&dev_!=&dev)||pending_||(used_&&(!fence_||fence_>completed))||
   !dev.supportsCompute()||!dev.gpuHealthy()||p.levels.empty()||p.levels.size()>16||
   p.identities.size()!=p.pages.size()||p.revisions.size()!=p.pages.size()||p.pages.empty()||p.pages.size()>UINT32_MAX||!std::isfinite(p.coordinateError)||p.coordinateError<0)return false;
  uint64_t lb=uint64_t(p.levels.size())*sizeof(SdfGpuClipLookupLevel),pb=uint64_t(p.pages.size())*sizeof(SdfGpuPage);
  uint64_t ib=uint64_t(p.pages.size())*16,rb=uint64_t(p.pages.size())*4;
  if(lb+pb+ib+rb>memoryBudget||lb>SIZE_MAX||pb>SIZE_MAX||ib>SIZE_MAX||rb>SIZE_MAX)return false;
  if(!dev_){
   if(lb+pb+ib+rb>transferBudget)return false;
   dev_=&dev;pending_=true;
   gfx::BufferDesc d{};d.type=gfx::BufferType::Storage;d.usage=gfx::Usage::Dynamic;
   d.size=size_t(lb);d.data=p.levels.data();d.label="SDF clip levels";levels_=dev.createBuffer(d);
   d.size=size_t(pb);d.data=p.pages.data();d.label="SDF clip pages";pages_=dev.createBuffer(d);
   d.size=size_t(ib);d.data=p.identities.data();d.label="SDF expected identities";identities_=dev.createBuffer(d);
   d.size=size_t(rb);d.data=p.revisions.data();d.label="SDF expected revisions";revisions_=dev.createBuffer(d);
   valid_=levels_.valid()&&pages_.valid()&&identities_.valid()&&revisions_.valid();if(valid_)mirror_=p;return valid_;
  }
  if(!valid_||p.levels.size()!=mirror_.levels.size()||p.pages.size()!=mirror_.pages.size())return false;
  auto changed=[](const auto& a,const auto& b,size_t i){return std::memcmp(&a[i],&b[i],sizeof(a[i]))!=0;};
  uint64_t bytes=0;
  for(size_t i=0;i<p.levels.size();++i)if(changed(mirror_.levels,p.levels,i))bytes+=sizeof(SdfGpuClipLookupLevel);
  for(size_t i=0;i<p.pages.size();++i)if(changed(mirror_.pages,p.pages,i))bytes+=sizeof(SdfGpuPage);
  for(size_t i=0;i<p.pages.size();++i){if(changed(mirror_.identities,p.identities,i))bytes+=16;if(changed(mirror_.revisions,p.revisions,i))bytes+=4;}
  if(bytes>transferBudget)return false;
  if(bytes)pending_=true;
  auto update=[&](const auto& a,const auto& b,gfx::BufferHandle h){
   size_t i=0;
   while(i<b.size()){
    if(!changed(a,b,i)){++i;continue;}
    size_t start=i++;
    while(i<b.size()&&changed(a,b,i))++i;
    if(!dev.updateStorageBufferChecked(h,b.data()+start,(i-start)*sizeof(b[0]),start*sizeof(b[0])))return false;
   }
   return true;
  };
  if(!update(mirror_.levels,p.levels,levels_)||!update(mirror_.pages,p.pages,pages_)||!update(mirror_.identities,p.identities,identities_)||!update(mirror_.revisions,p.revisions,revisions_)){valid_=false;return false;}
  mirror_=p;return true;
 }
 bool markUse(){if(!valid_)return false;pending_=true;return true;}
 void markSubmitted(uint64_t fence){if(pending_){pending_=false;used_=true;fence_=fence;}}
 gfx::BufferHandle levels()const{return valid_?levels_:gfx::BufferHandle{};}
 gfx::BufferHandle pages()const{return valid_?pages_:gfx::BufferHandle{};}
 gfx::BufferHandle identities()const{return valid_?identities_:gfx::BufferHandle{};}
 gfx::BufferHandle revisions()const{return valid_?revisions_:gfx::BufferHandle{};}
 bool shutdown(uint64_t completed){if(pending_||(used_&&(!fence_||fence_>completed)))return false;shutdownAfterGpuIdle();return true;}
 void shutdownAfterGpuIdle(){
  if(dev_){if(levels_.valid())dev_->destroyBuffer(levels_);if(pages_.valid())dev_->destroyBuffer(pages_);if(identities_.valid())dev_->destroyBuffer(identities_);if(revisions_.valid())dev_->destroyBuffer(revisions_);}
  dev_=nullptr;levels_={};pages_={};identities_={};revisions_={};mirror_={};valid_=pending_=used_=false;fence_=0;
 }
};
// Host pairs descriptors with the exact immutable atlas snapshot and
// marks every GPU use. Partial upload failure requires safe recreation.
}
