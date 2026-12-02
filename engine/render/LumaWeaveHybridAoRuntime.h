#pragma once
#include "LumaWeaveHybridAoReceivers.h"
namespace aiverse::render::hybrid {
class HybridAoRuntime {
 gfx::Device* dev_{};
 HybridNativeRuntime native_;
 gfx::ComputeHandle extract_{},generate_{},convert_{},resolve_{};
 HybridLightingBuffer receivers_{},ranges_{},evidence_{},output_{};
 uint32_t pixels_{},samples_{};
 uint64_t fence_{};
 uint32_t textureCapacity_{};
 bool leased_{},encoded_{},quarantined_{},nativeAcquired_{};
public:
 HybridAoRuntime()=default;
 HybridAoRuntime(const HybridAoRuntime&)=delete;
 HybridAoRuntime& operator=(const HybridAoRuntime&)=delete;
 bool initialize(gfx::Device& dev,uint32_t pixels,uint32_t samples,uint32_t textures,uint64_t budget){
  uint64_t rays=uint64_t(pixels)*samples;
  if(dev_||!pixels||!samples||samples>1024||rays>UINT32_MAX/4||rays>SIZE_MAX/128||uint64_t(pixels)*96+rays*256>budget)return false;
  dev_=&dev;pixels_=pixels;samples_=samples;textureCapacity_=textures;
  if(!native_.initialize(dev,uint32_t(rays),textures,rays*224)){quarantined_=true;return false;}
  extract_=createHybridAoReceivers(dev);generate_=createHybridAoRays(dev);convert_=createHybridEvidenceConvert(dev);resolve_=createHybridAoWeighted(dev);
  if(!extract_.valid()||!generate_.valid()||!convert_.valid()||!resolve_.valid()){quarantined_=true;return false;}
  HybridLightingBuffer* slots[]={&receivers_,&ranges_,&evidence_,&output_};
  uint64_t sizes[]={uint64_t(pixels)*48,uint64_t(pixels)*16,rays*32,uint64_t(pixels)*32};
  for(unsigned i=0;i<4;++i){
   if(sizes[i]>SIZE_MAX){quarantined_=true;return false;}
   gfx::BufferDesc d{};d.type=gfx::BufferType::Storage;d.usage=gfx::Usage::Dynamic;d.size=size_t(sizes[i]);d.label="Hybrid AO runtime";
   *slots[i]={dev.createBuffer(d),sizes[i]};
   if(!slots[i]->handle.valid()){quarantined_=true;return false;}
  }
  return true;
 }
 template<class Order>
 bool encode(const RtFrameResources& scene,gfx::TextureHandle depth,gfx::TextureHandle surface,const HybridAoReceiverParams& receiver,
 HybridNativePackParams pack,uint32_t samples,uint32_t frame,uint64_t completed,float tolerance,uint64_t budget,Order order){
  uint64_t n=uint64_t(receiver.dimensions[0])*receiver.dimensions[1];
  if(!dev_||quarantined_||leased_||fence_>completed||!n||n>pixels_||!samples||samples>samples_||!(tolerance>=0&&tolerance<=1e6)||n>budget/(1+12*uint64_t(samples)))return false;
  HybridLightingBuffer rays;
  if(!native_.acquire(completed,rays))return false;
  leased_=nativeAcquired_=true;encoded_=false;
  uint32_t count=uint32_t(n),rayCount=count*samples;
  pack.counts[0]=rayCount;
  uint32_t counts[]={count,rayCount,samples,0};
  encoded_=dispatchHybridAoReceivers(*dev_,extract_,depth,surface,receivers_,receiver,n)&&order()&&
   dispatchHybridAoRays(*dev_,generate_,receivers_,rays,ranges_,count,samples,frame,rayCount)&&order()&&
   native_.encode(scene,pack,uint64_t(rayCount)*9,order)&&
   dispatchHybridEvidenceConvert(*dev_,convert_,native_.result(),evidence_,rayCount,tolerance,rayCount)&&order()&&
   dispatchHybridAoWeighted(*dev_,resolve_,evidence_,rays,ranges_,output_,counts,rayCount)&&order();
  return encoded_;
 }
 bool pending()const{return leased_;}
 bool compatible(uint32_t pixels,uint32_t samples,uint32_t textures)const{return dev_&&!quarantined_&&pixels<=pixels_&&samples<=samples_&&textures==textureCapacity_;}
 bool canRetire(uint64_t completed)const{return !leased_&&!quarantined_&&fence_<=completed;}
 uint64_t bytes()const{return uint64_t(pixels_)*(96+256*uint64_t(samples_));}
 HybridLightingBuffer result()const{return leased_&&encoded_?output_:HybridLightingBuffer{};}
 HybridLightingBuffer receiverResult()const{return leased_&&encoded_?receivers_:HybridLightingBuffer{};}
 bool finish(uint64_t fence){
  if(!leased_)return false;
  bool ok=nativeAcquired_&&native_.finish(fence);
  leased_=encoded_=nativeAcquired_=false;
  if(!ok||!fence||fence<fence_){quarantined_=true;return false;}
  fence_=fence;return true;
 }
 void shutdownAfterGpuIdle(){
  native_.shutdownAfterGpuIdle();
  if(dev_){for(auto b:{receivers_,ranges_,evidence_,output_})if(b.handle.valid())dev_->destroyBuffer(b.handle);
   for(auto p:{extract_,generate_,convert_,resolve_})if(p.valid())dev_->destroyCompute(p);}
  dev_=nullptr;receivers_=ranges_=evidence_=output_={};extract_=generate_=convert_=resolve_={};pixels_=samples_=textureCapacity_=0;fence_=0;leased_=encoded_=quarantined_=nativeAcquired_=false;
 }
};
// Explicit owner-thread lifetime. Finish every pending lease even on failed
// encoding. Output must be consumed before fence submission. No HDR hook.
}
