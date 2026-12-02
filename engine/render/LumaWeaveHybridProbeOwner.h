#pragma once
#include "LumaWeaveHybridProbeRetention.h"
namespace aiverse::render::hybrid {
class HybridProbeOwner {
 gfx::Device* dev_{};
 gfx::BufferHandle buffers_[2]{};
 uint64_t fences_[2]{};
 bool used_[2]{},quarantined_[2]{};
 uint32_t count_{};
 int active_{-1},writer_{-1},reader_{-1},ready_{-1};
 bool initializing_{};
 bool available(int i,uint64_t completed)const{
  return !quarantined_[i]&&(!used_[i]||fences_[i]<=completed);
 }
 void record(int i,uint64_t f){used_[i]=true;if(!f)quarantined_[i]=true;else fences_[i]=std::max(fences_[i],f);}
public:
 HybridProbeOwner()=default;
 HybridProbeOwner(const HybridProbeOwner&)=delete;
 HybridProbeOwner& operator=(const HybridProbeOwner&)=delete;
 bool initialize(gfx::Device& dev,uint32_t count,uint64_t budget){
  if(dev_||!count||!dev.gpuHealthy()||!dev.supportsCompute()||!dev.supportsStorageBufferCopy()||
   uint64_t(count)>budget/(2*sizeof(HybridDirectionalProbe))||uint64_t(count)>SIZE_MAX/sizeof(HybridDirectionalProbe))return false;
  dev_=&dev;count_=count;initializing_=true;
  std::vector<HybridDirectionalProbe> zero(count);
  gfx::BufferDesc d{};d.type=gfx::BufferType::Storage;d.usage=gfx::Usage::Dynamic;
  d.size=zero.size()*sizeof(HybridDirectionalProbe);d.data=zero.data();d.label="GI directional probes";
  buffers_[0]=dev.createBuffer(d);buffers_[1]=dev.createBuffer(d);
  return buffers_[0].valid()&&buffers_[1].valid();
 }
 bool finishInitialization(uint64_t f){
  if(!initializing_)return false;
  initializing_=false;record(0,f);record(1,f);return f&&buffers_[0].valid()&&buffers_[1].valid();
 }
 gfx::BufferHandle beginWrite(uint64_t completed){
  if(initializing_||writer_>=0||ready_>=0||!buffers_[0].valid()||!buffers_[1].valid())return {};
  int i=active_==0?1:0;if(!available(i,completed))return {};
  writer_=i;return buffers_[i];
 }
 bool finishWrite(uint64_t f,bool accepted){
  if(writer_<0)return false;
  int i=writer_;writer_=-1;record(i,f);
  if(!f||!accepted)return false;
  ready_=i;return true;
 }
 bool promote(uint64_t completed){
  if(ready_<0||reader_>=0||!available(ready_,completed))return false;
  active_=ready_;ready_=-1;return true;
 }
 gfx::BufferHandle beginRead(uint64_t completed){
  if(active_<0||reader_>=0||!available(active_,completed))return {};
  reader_=active_;return buffers_[reader_];
 }
 bool finishRead(uint64_t f){
  if(reader_<0)return false;
  record(reader_,f);reader_=-1;return f!=0;
 }
 uint32_t count()const{return count_;}
 void shutdownAfterGpuIdle(){
  if(dev_)for(auto h:buffers_)if(h.valid())dev_->destroyBuffer(h);
  dev_=nullptr;count_=0;initializing_=false;active_=writer_=reader_=ready_=-1;
  for(int i=0;i<2;++i){buffers_[i]={};fences_[i]=0;used_[i]=quarantined_[i]=false;}
 }
};
// Host clears inactive storage before retention, owns layout/revision pairing,
// orders commands and submits every lease on one monotonic GPU timeline.
}
