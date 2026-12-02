#pragma once
#include "LumaWeaveHybridSdfClipUpload.h"
namespace aiverse::render::hybrid {
class SdfClipDoubleUpload {
 SdfClipUpload buffers_[2];
 int active_{-1},writing_{-1},reading_{-1},waiting_{-1};
 uint64_t atlas_[2]{},readyFence_{};
public:
 SdfClipDoubleUpload()=default;
 SdfClipDoubleUpload(const SdfClipDoubleUpload&)=delete;
 SdfClipDoubleUpload& operator=(const SdfClipDoubleUpload&)=delete;
 // Atlas identity must refer to an immutable matching atlas snapshot.
 // Even failed upload attempts must be finished with a submission fence.
 bool beginWrite(gfx::Device& dev,const SdfClipDescriptors& packet,uint64_t atlasIdentity,
 uint64_t totalBudget,uint64_t transferBudget,uint64_t completed){
  if(writing_>=0||waiting_>=0||!atlasIdentity)return false;
  int i=active_==0?1:0;
  writing_=i;atlas_[i]=0;
  if(!buffers_[i].upload(dev,packet,totalBudget/2,transferBudget,completed))return false;
  atlas_[i]=atlasIdentity;return true;
 }
 bool finishWrite(uint64_t fence,bool accepted){
  if(writing_<0)return false;
  int i=writing_;writing_=-1;buffers_[i].markSubmitted(fence);
  if(!accepted||!fence||!atlas_[i]){atlas_[i]=0;return false;}
  waiting_=i;readyFence_=fence;return true;
 }
 bool promote(uint64_t completed,uint64_t atlasIdentity){
  if(waiting_<0||reading_>=0||readyFence_>completed||atlas_[waiting_]!=atlasIdentity)return false;
  active_=waiting_;waiting_=-1;readyFence_=0;return true;
 }
 const SdfClipUpload* beginRead(uint64_t atlasIdentity){
  if(active_<0||reading_>=0||atlas_[active_]!=atlasIdentity||!buffers_[active_].markUse())return nullptr;
  reading_=active_;return &buffers_[active_];
 }
 bool finishRead(uint64_t fence){
  if(reading_<0)return false;
  buffers_[reading_].markSubmitted(fence);reading_=-1;return fence!=0;
 }
 bool discardWaiting(uint64_t completed){
  if(waiting_<0||readyFence_>completed)return false;
  atlas_[waiting_]=0;waiting_=-1;readyFence_=0;return true;
 }
 void shutdownAfterGpuIdle(){
  for(auto& b:buffers_)b.shutdownAfterGpuIdle();
  active_=writing_=reading_=waiting_=-1;atlas_[0]=atlas_[1]=readyFence_=0;
 }
};
// Single ordered submission timeline; host owns atlas leases and must
// finish every attempted write/read. No implicit GPU synchronization.
}
