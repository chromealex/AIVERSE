#pragma once
#include "LumaWeaveHybridSdfGpuPublish.h"
namespace aiverse::render::hybrid {
class SdfPipelineOwner {
 gfx::Device* dev_{};
 gfx::ComputeHandle generation_{},reduction_{},quantize_{},publish_{};
 bool pending_{},used_{};uint64_t fence_{};
 void release(){
  if(dev_)for(auto h:{generation_,reduction_,quantize_,publish_})if(h.valid())dev_->destroyCompute(h);
  generation_={};reduction_={};quantize_={};publish_={};dev_=nullptr;pending_=used_=false;fence_=0;
 }
public:
 SdfPipelineOwner()=default;
 SdfPipelineOwner(const SdfPipelineOwner&)=delete;
 SdfPipelineOwner& operator=(const SdfPipelineOwner&)=delete;
 bool initialize(gfx::Device& dev){
  if(dev_)return dev_==&dev&&generation_.valid()&&reduction_.valid()&&quantize_.valid()&&publish_.valid();
  dev_=&dev;generation_=createSdfGenerationPipeline(dev,true);
  reduction_=createSdfReductionPipeline(dev);quantize_=createSdfAutoQuantizePipeline(dev);
  publish_=createSdfPublishPipeline(dev);
  if(!generation_.valid()||!reduction_.valid()||!quantize_.valid()||!publish_.valid()){release();return false;}
  return true;
 }
 // Host supplies explicit ordering callback between passes. Scratch packed
 // output is copied into inactive arena before publication. No readback.
 template<class Order>
 bool encode(const SdfGenerationBuffers& b,const SdfGpuBvhParams& gen,uint64_t visits,
 gfx::BufferHandle metadata,gfx::BufferHandle packed,uint64_t packedBytes,
 gfx::BufferHandle arena,uint64_t arenaBytes,gfx::BufferHandle pages,uint64_t pageBytes,
 const SdfPublishParams& pub,float error,Order order){
  if(!dev_||!generation_.valid()||!dev_->supportsStorageBufferCopy()||
   !std::isfinite(error)||error<0||pub.count!=gen.counts[1])return false;
  gfx::BufferHandle handles[]={b.triangles,b.nodes,b.output,metadata,packed,arena,pages};
  for(unsigned i=0;i<7;++i){if(!handles[i].valid())return false;
   for(unsigned j=0;j<i;++j)if(handles[i].id==handles[j].id)return false;}
  uint64_t bytes=uint64_t((pub.count+1)/2)*4,offset=uint64_t(pub.wordOffset)*4;
  if(!pub.count||pub.count>42875||packedBytes<bytes||offset>arenaBytes||bytes>arenaBytes-offset)return false;
  pending_=true;
  if(!dispatchSdfBvhGeneration(*dev_,generation_,b,gen,visits)||!order())return false;
  SdfReductionParams r{};r.count=pub.count;r.error=error;
  if(!dispatchSdfReduction(*dev_,reduction_,b.output,b.outputBytes,metadata,16,r)||!order())return false;
  if(!dispatchSdfAutoQuantize(*dev_,quantize_,b.output,b.outputBytes,packed,packedBytes,metadata,16,pub.count)||!order())return false;
  if(!dev_->copyStorageBufferChecked(arena,packed,size_t(bytes),size_t(offset),0)||!order())return false;
  return dispatchSdfPublish(*dev_,publish_,arena,arenaBytes,metadata,16,pages,pageBytes,pub)&&order();
 }
 void markSubmitted(uint64_t fence){if(pending_){pending_=false;used_=true;fence_=fence;}}
 bool shutdown(uint64_t completed){if(pending_||(used_&&(!fence_||fence_>completed)))return false;release();return true;}
 void shutdownAfterGpuIdle(){release();}
};
}
