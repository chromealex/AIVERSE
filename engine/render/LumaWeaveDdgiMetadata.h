#pragma once
#include "LumaWeaveDdgiVolume.h"
#include "LumaWeaveDdgiHistoryResources.h"
#include <cstring>
namespace aiverse::render::hybrid {
class DdgiMetadata {
 gfx::Device* device_{};
 gfx::BufferHandle buffer_{};
 std::vector<DdgiProbe> shadow_;
 gfx::BufferHandle remap_{};
 uint64_t grid_{},volume_{},geometry_{},offset_{},fence_{};
 bool valid_{},unknown_{};
 void mark(){auto f=device_->gpuSubmissionFence();unknown_|=!f;fence_=std::max(fence_,f);}
public:
 DdgiMetadata()=default;
 DdgiMetadata(const DdgiMetadata&)=delete;
 DdgiMetadata& operator=(const DdgiMetadata&)=delete;
 bool initialize(gfx::Device& d,const DdgiVolume& v,uint64_t budget){
  if(device_||!v.size()||v.size()>budget/sizeof(DdgiProbe)||!d.gpuHealthy())return false;
  shadow_.resize(v.size());
  gfx::BufferDesc desc{};desc.type=gfx::BufferType::Storage;desc.usage=gfx::Usage::Dynamic;
  desc.size=v.size()*sizeof(DdgiProbe);desc.label="DDGI probe metadata";
  buffer_=d.createBuffer(desc);if(!buffer_.valid()){shadow_.clear();return false;}
  device_=&d;grid_=v.desc().grid;volume_=v.desc().volume;return true;
 }
 bool sync(const DdgiVolume& v,DdgiHistoryResources& history,uint64_t maxBytes){
  if(!device_||!device_->gpuHealthy()||v.desc().grid!=grid_||v.desc().volume!=volume_||
     v.size()!=shadow_.size()||!v.revision())return false;
  bool reset=!valid_||geometry_!=v.revision()||offset_!=v.offsetRevision();
  if(reset)history.invalidate();
  // Avoid overwriting metadata referenced by outstanding submissions.
  if(unknown_||(fence_&&device_->gpuCompletedFence()<fence_))return false;
  size_t first=v.size(),last=0;
  for(size_t i=0;i<v.size();++i)if(!valid_||std::memcmp(&shadow_[i],v.metadata()+i,sizeof(DdgiProbe))!=0){
   first=std::min(first,i);last=i+1;
  }
  if(first<last){
   size_t bytes=(last-first)*sizeof(DdgiProbe);
   if(bytes>maxBytes)return false;
   mark();
   if(!device_->updateStorageBufferChecked(buffer_,v.metadata()+first,bytes,first*sizeof(DdgiProbe))){valid_=false;return false;}
   std::copy(v.metadata()+first,v.metadata()+last,shadow_.begin()+first);
  }
  geometry_=v.revision();offset_=v.offsetRevision();valid_=true;return true;
 }
 gfx::BufferHandle acquire(const DdgiVolume& v){
  if(!device_||!valid_||v.desc().grid!=grid_||v.desc().volume!=volume_||v.size()!=shadow_.size()||
     geometry_!=v.revision()||offset_!=v.offsetRevision())return {};
  mark();return buffer_;
 }
 // Scroll transaction: validate mapping, upload remapped metadata, then publish paired history.
 bool scroll(DdgiVolume& v,const DdgiVolumeDesc& next,DdgiHistoryResources& history,
 gfx::ComputeHandle pipeline,uint64_t lighting,uint64_t maxBytes,uint64_t maxTexels){
  if(!device_||!valid_||v.desc().grid!=grid_||v.desc().volume!=volume_||
     v.revision()!=geometry_||v.offsetRevision()!=offset_||v.size()!=shadow_.size()||
     unknown_||(fence_&&device_->gpuCompletedFence()<fence_))return false;
  DdgiScrollPlan plan;
  if(!planDdgiScroll(v.desc(),next,maxBytes,plan))return false;
  if(plan.delta[0]==0&&plan.delta[1]==0&&plan.delta[2]==0)return true;
  uint64_t bytes=uint64_t(v.size())*(sizeof(DdgiProbe)+sizeof(uint32_t));
  if(bytes>maxBytes)return false;
  DdgiVolume staged=v;if(!staged.remap(next,plan.previous))return false;
  if(!remap_.valid()){
   gfx::BufferDesc desc{};desc.type=gfx::BufferType::Storage;desc.usage=gfx::Usage::Dynamic;
   desc.size=v.size()*sizeof(uint32_t);desc.label="DDGI scroll remap";
   remap_=device_->createBuffer(desc);if(!remap_.valid())return false;
  }
  mark();
  if(!device_->updateStorageBufferChecked(remap_,plan.previous.data(),plan.previous.size()*sizeof(uint32_t)))return false;
  if(!device_->updateStorageBufferChecked(buffer_,staged.metadata(),staged.size()*sizeof(DdgiProbe))){
   valid_=false;history.invalidate();return false;
  }
  if(!history.scroll(pipeline,remap_,uint32_t(v.size()),geometry_,lighting,maxTexels)){
   valid_=false;history.invalidate();return false;
  }
  v=std::move(staged);std::copy(v.metadata(),v.metadata()+v.size(),shadow_.begin());
  offset_=v.offsetRevision();return true;
 }
 void shutdownAfterGpuIdle(){
  if(!device_)return;
  if(remap_.valid())device_->destroyBuffer(remap_);remap_={};
  device_->destroyBuffer(buffer_);buffer_={};device_=nullptr;shadow_.clear();
  valid_=false;unknown_=false;fence_=0;
 }
 bool shutdown(){
  if(!device_)return true;
  if(unknown_||(fence_&&device_->gpuCompletedFence()<fence_))return false;
  shutdownAfterGpuIdle();return true;
 }
};
}
