#pragma once
#include "LumaWeaveHybridViewRuntime.h"
#include "LumaWeaveHybridComposite.h"
namespace aiverse::render::hybrid {
class HybridPipelineOwner {
 gfx::Device* device_{};
 HybridPipelines pipelines_{};
 gfx::ComputeHandle composite_{};
 bool extendedComposite_{};
 LumaWeaveGraphicsUseGate gate_{};
public:
 HybridPipelineOwner()=default;
 HybridPipelineOwner(const HybridPipelineOwner&)=delete;
 HybridPipelineOwner& operator=(const HybridPipelineOwner&)=delete;
 const HybridPipelines& pipelines() const noexcept{return pipelines_;}
 gfx::ComputeHandle composite() const noexcept{return composite_;}
 bool extendedComposite()const{return extendedComposite_;}
 bool init(gfx::Device& dev){
  if(device_)return device_==&dev&&pipelines_.valid()&&composite_.valid();
  if(!dev.supportsCompute()||!dev.gpuHealthy())return false;
  if(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)return false;
  device_=&dev;
  pipelines_.streaming=createStreamingDepthPipeline(dev);
  pipelines_.depth=createDepthPipeline(dev);
  pipelines_.pack=createPackPipeline(dev);
  pipelines_.trace=createFusedPipeline(dev);
  pipelines_.resolve=createResolvePipeline(dev);
  if(!pipelines_.valid()){release();return false;}
  if(dev.info().backend==gfx::Backend::Vulkan){
   composite_=createCompositePipeline(dev,true);
   extendedComposite_=composite_.valid();
  }
  if(!composite_.valid())composite_=createCompositePipeline(dev);
  if(!composite_.valid()){release();return false;}
  return true;
 }
 // Mark every encoded use after submission, including partial failures.
 void markSubmitted(uint64_t fence){gate_.markUsed(fence);}
 bool shutdown(uint64_t completedFence){
  if(!gate_.canRelease(completedFence))return false;
  release();return true;
 }
 // Caller must prove full graphics queue idle on the owning device.
 void shutdownAfterGpuIdle(){gate_.afterGpuIdle();release();}
private:
 void release(){
  if(device_)for(auto* p:{&pipelines_.depth,&pipelines_.pack,&pipelines_.trace,&pipelines_.resolve,&pipelines_.streaming,&composite_})
   if(p->valid())device_->destroyCompute(*p);
  extendedComposite_=false;composite_={};pipelines_={};device_=nullptr;gate_.afterGpuIdle();
 }
};
}
