#pragma once
#include "LumaWeaveHybridSdfCsgPacking.h"
#include <cstring>
namespace aiverse::render::hybrid {
class SdfCsgUpload {
 gfx::Device* dev_{};
 gfx::BufferHandle buffer_{};
 std::vector<SdfGpuVolume> mirror_;
 size_t capacity_{};
 uint64_t fence_{};
 bool pending_{},used_{},valid_{};
public:
 SdfCsgUpload()=default;
 SdfCsgUpload(const SdfCsgUpload&)=delete;
 SdfCsgUpload& operator=(const SdfCsgUpload&)=delete;
 bool upload(gfx::Device& dev,const SdfGpuVolumePacket& p,size_t capacity,
 uint64_t memoryBudget,uint64_t transferBudget,uint64_t completed){
  if((dev_&&dev_!=&dev)||pending_||(used_&&(!fence_||fence_>completed))||
   !dev.gpuHealthy()||!dev.supportsCompute()||!capacity||capacity>UINT32_MAX||
   capacity>SIZE_MAX/sizeof(SdfGpuVolume)||capacity>memoryBudget/sizeof(SdfGpuVolume)||
   p.volumes.size()>capacity)return false;
  if(!dev_){
   size_t bytes=capacity*sizeof(SdfGpuVolume);
   if(bytes>transferBudget)return false;
   std::vector<SdfGpuVolume> initial(capacity);
   std::copy(p.volumes.begin(),p.volumes.end(),initial.begin());
   dev_=&dev;capacity_=capacity;pending_=true;
   gfx::BufferDesc d{};d.type=gfx::BufferType::Storage;d.usage=gfx::Usage::Dynamic;
   d.size=bytes;d.data=initial.data();d.label="SDF CSG volumes";buffer_=dev.createBuffer(d);
   valid_=buffer_.valid();if(valid_)mirror_=p.volumes;return valid_;
  }
  if(!valid_||capacity!=capacity_)return false;
  auto changed=[&](size_t i){return i>=mirror_.size()||std::memcmp(&mirror_[i],&p.volumes[i],sizeof(SdfGpuVolume))!=0;};
  uint64_t bytes=0;
  for(size_t i=0;i<p.volumes.size();++i)if(changed(i))bytes+=sizeof(SdfGpuVolume);
  if(bytes>transferBudget)return false;
  if(bytes)pending_=true;
  for(size_t i=0;i<p.volumes.size();){
   if(!changed(i)){++i;continue;}
   size_t start=i++;
   while(i<p.volumes.size()&&changed(i))++i;
   if(!dev.updateStorageBufferChecked(buffer_,p.volumes.data()+start,(i-start)*sizeof(SdfGpuVolume),start*sizeof(SdfGpuVolume))){
    valid_=false;return false;
   }
  }
  mirror_=p.volumes;return true;
 }
 bool markUse(){if(!valid_)return false;pending_=true;return true;}
 void markSubmitted(uint64_t fence){if(pending_){pending_=false;used_=true;fence_=fence;}}
 gfx::BufferHandle buffer()const{return valid_?buffer_:gfx::BufferHandle{};}
 size_t count()const{return valid_?mirror_.size():0;}
 size_t bytes()const{return valid_?capacity_*sizeof(SdfGpuVolume):0;}
 bool shutdown(uint64_t completed){if(pending_||(used_&&(!fence_||fence_>completed)))return false;shutdownAfterGpuIdle();return true;}
 void shutdownAfterGpuIdle(){
  if(dev_&&buffer_.valid())dev_->destroyBuffer(buffer_);
  dev_=nullptr;buffer_={};mirror_.clear();capacity_=0;fence_=0;pending_=used_=valid_=false;
 }
};
// Host uses count(), not capacity, for dispatch and marks every GPU use.
// Failed partial upload invalidates the buffer until safe shutdown.
}
