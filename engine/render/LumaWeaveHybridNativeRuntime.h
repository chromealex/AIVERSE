#pragma once
#include "LumaWeaveHybridNativeBatch.h"
namespace aiverse::render::hybrid {
class HybridNativeRuntime {
 gfx::Device* dev_{};
 gfx::ComputeHandle query_{},pack_{},fuse_{};
 HybridTraceFrameBuffers buffers_{};
 uint32_t capacity_{},textureCapacity_{};
 uint64_t fence_{};
 bool leased_{},quarantined_{},encoded_{};
public:
 HybridNativeRuntime()=default;
 HybridNativeRuntime(const HybridNativeRuntime&)=delete;
 HybridNativeRuntime& operator=(const HybridNativeRuntime&)=delete;
 bool initialize(gfx::Device& dev,uint32_t capacity,uint32_t textures,uint64_t budget){
  if(dev_||!capacity||capacity>UINT32_MAX/4||uint64_t(capacity)>budget/224||uint64_t(capacity)>SIZE_MAX/128||!dev.gpuHealthy())return false;
  dev_=&dev;capacity_=capacity;textureCapacity_=textures;
  query_=createHybridMaterialQuery(dev,textures);pack_=createHybridNativePack(dev);fuse_=createHybridEvidenceFusion(dev);
  if(!query_.valid()||!pack_.valid()||!fuse_.valid()){quarantined_=true;return false;}
  HybridLightingBuffer* slots[]={&buffers_.rays,&buffers_.nativeHits,&buffers_.evidence,&buffers_.fused};
  uint64_t stride[]={32,32,128,32};
  for(unsigned i=0;i<4;++i){
   gfx::BufferDesc d{};d.type=gfx::BufferType::Storage;d.usage=gfx::Usage::Dynamic;d.size=size_t(uint64_t(capacity)*stride[i]);d.label="Hybrid native batch";
   *slots[i]={dev.createBuffer(d),uint64_t(d.size)};
   if(!slots[i]->handle.valid()){quarantined_=true;return false;}
  }
  return true;
 }
 bool acquire(uint64_t completed,HybridLightingBuffer& rays){
  rays={};if(!dev_||leased_||quarantined_||fence_>completed||!dev_->gpuHealthy())return false;
  leased_=true;encoded_=false;rays=buffers_.rays;return true;
 }
 template<class Order>
 bool encode(const RtFrameResources& scene,const HybridNativePackParams& params,uint64_t budget,Order order){
  if(!leased_||encoded_||scene.textureCapacity!=textureCapacity_||params.counts[0]>capacity_)return false;
  encoded_=encodeHybridNativeBatch(*dev_,scene,query_,pack_,fuse_,buffers_,params,budget,order);
  return encoded_;
 }
 HybridLightingBuffer result()const{return leased_&&encoded_?buffers_.fused:HybridLightingBuffer{};}
 bool finish(uint64_t fence){
  if(!leased_)return false;
  leased_=false;encoded_=false;
  if(!fence||fence<fence_){quarantined_=true;return false;}
  fence_=fence;return true;
 }
 uint64_t bytes()const{return uint64_t(capacity_)*224;}
 void shutdownAfterGpuIdle(){
  if(dev_){
   for(auto b:{buffers_.rays,buffers_.nativeHits,buffers_.evidence,buffers_.fused})if(b.handle.valid())dev_->destroyBuffer(b.handle);
   for(auto p:{query_,pack_,fuse_})if(p.valid())dev_->destroyCompute(p);
  }
  dev_=nullptr;buffers_={};query_={};pack_={};fuse_={};capacity_=textureCapacity_=0;fence_=0;leased_=quarantined_=encoded_=false;
 }
};
// Owner thread, explicit idle shutdown. Caller fills leased rays and consumes
// result before finish; fence covers all accesses. No implicit CPU wait.
}
