#pragma once
#include <type_traits>
#include "LumaWeaveHybridSdfHeightDispatch.h"
#include "LumaWeaveHybridSdfRegionalPlanet.h"
#include "LumaWeaveHybridSdfIntervalReduce.h"
#include "LumaWeaveHybridSdfGpuPublish.h"
#include "LumaWeaveHybridSdfComposeIntervals.h"
#include "LumaWeaveHybridSdfGpuDispatch.h"
namespace aiverse::render::hybrid {
struct SdfHybridMeshInput {
 SdfGenerationBuffers buffers;
 SdfGpuBvhParams params;
 uint64_t visitBudget{};
 gfx::BufferHandle composed{};
 uint64_t composedBytes{};
 SdfComposeParams composition{};
};
class SdfTerrainPipeline {
 gfx::Device* dev_{};
 gfx::ComputeHandle generation_{},planet_{},mesh_{},compose_{},reduction_{},quantize_{},publish_{};
 bool pending_{},used_{};uint64_t fence_{};
 void release(){
  if(dev_)for(auto h:{generation_,planet_,mesh_,compose_,reduction_,quantize_,publish_})if(h.valid())dev_->destroyCompute(h);
  generation_={};planet_={};mesh_={};compose_={};reduction_={};quantize_={};publish_={};dev_=nullptr;pending_=used_=false;fence_=0;
 }
public:
 SdfTerrainPipeline()=default;
 SdfTerrainPipeline(const SdfTerrainPipeline&)=delete;
 SdfTerrainPipeline& operator=(const SdfTerrainPipeline&)=delete;
 bool initialize(gfx::Device& dev,bool planetary=false,bool hybrid=false){
  if(dev_)return dev_==&dev&&(!planetary||planet_.valid())&&(!hybrid||(mesh_.valid()&&compose_.valid()));
  dev_=&dev;generation_=createSdfHeightPipeline(dev);reduction_=createSdfIntervalReduction(dev);
  if(planetary)planet_=createSdfRegionalPlanetPipeline(dev);
  if(hybrid){mesh_=createSdfGenerationPipeline(dev,true);compose_=createSdfComposePipeline(dev);}
  quantize_=createSdfAutoQuantizePipeline(dev);publish_=createSdfPublishPipeline(dev);
  if((hybrid&&(!mesh_.valid()||!compose_.valid()))||(planetary&&!planet_.valid())||!generation_.valid()||!reduction_.valid()||!quantize_.valid()||!publish_.valid()){release();return false;}
  return true;
 }
 // Host owns scratch buffers, ordering, inactive arena reservation and
 // publication verification. Error includes interpolation and rounding.
 template<class Order,class Params>
 bool encode(const SdfHeightBuffers& b,const Params& gen,uint64_t sampleBudget,
 gfx::BufferHandle values,uint64_t valueBytes,gfx::BufferHandle metadata,uint64_t metadataBytes,
 gfx::BufferHandle packed,uint64_t packedBytes,gfx::BufferHandle arena,uint64_t arenaBytes,
 gfx::BufferHandle pages,uint64_t pageBytes,const SdfPublishParams& pub,float error,Order order,const SdfHybridMeshInput* hybrid=nullptr){
  if(!dev_||!dev_->supportsStorageBufferCopy()||!std::isfinite(error)||error<0||
   !pub.count||pub.count>42875||pub.count!=gen.counts[1]||valueBytes<uint64_t(pub.count)*4||metadataBytes<16)return false;
  gfx::BufferHandle handles[]={b.heights,b.output,values,metadata,packed,arena,pages};
  for(unsigned i=0;i<7;++i){if(!handles[i].valid())return false;
   for(unsigned j=0;j<i;++j)if(handles[i].id==handles[j].id)return false;}
  uint64_t bytes=uint64_t((pub.count+1)/2)*4,offset=uint64_t(pub.wordOffset)*4;
  if(packedBytes<bytes||offset>arenaBytes||bytes>arenaBytes-offset||offset>SIZE_MAX||bytes>SIZE_MAX)return false;
  if(hybrid){
   if(!mesh_.valid()||!compose_.valid()||hybrid->params.counts[1]!=pub.count||
    hybrid->composition.counts[0]!=pub.count||hybrid->composedBytes<uint64_t(pub.count)*8)return false;
   for(unsigned i=0;i<4;++i)if(hybrid->params.originVoxel[i]!=gen.originVoxel[i])return false;
   if(hybrid->params.counts[0]!=gen.counts[0])return false;
   gfx::BufferHandle extra[]={hybrid->buffers.triangles,hybrid->buffers.nodes,hybrid->buffers.output,hybrid->composed};
   for(unsigned i=0;i<4;++i){
    if(!extra[i].valid())return false;
    for(auto h:handles)if(h.id==extra[i].id)return false;
    for(unsigned j=0;j<i;++j)if(extra[j].id==extra[i].id)return false;
   }
  }
  pending_=true;
  if constexpr(std::is_same_v<Params,SdfRegionalPlanetParams>){
   if(!dispatchSdfRegionalPlanet(*dev_,planet_,b,gen,sampleBudget)||!order())return false;
  }else{
   static_assert(std::is_same_v<Params,SdfGpuHeightParams>);
   if(!dispatchSdfHeight(*dev_,generation_,b,gen,sampleBudget)||!order())return false;
  }
  auto intervals=b.output;auto intervalBytes=b.outputBytes;
  if(hybrid){
   if(!dispatchSdfBvhGeneration(*dev_,mesh_,hybrid->buffers,hybrid->params,hybrid->visitBudget)||!order())return false;
   if(!dispatchSdfCompose(*dev_,compose_,b.output,b.outputBytes,hybrid->buffers.output,hybrid->buffers.outputBytes,
    hybrid->composed,hybrid->composedBytes,hybrid->composition)||!order())return false;
   intervals=hybrid->composed;intervalBytes=hybrid->composedBytes;
  }
  SdfReductionParams r{};r.count=pub.count;r.error=error;
  if(!dispatchSdfIntervalReduction(*dev_,reduction_,intervals,intervalBytes,values,valueBytes,metadata,metadataBytes,r)||!order())return false;
  if(!dispatchSdfAutoQuantize(*dev_,quantize_,values,valueBytes,packed,packedBytes,metadata,metadataBytes,pub.count)||!order())return false;
  if(!dev_->copyStorageBufferChecked(arena,packed,size_t(bytes),size_t(offset),0)||!order())return false;
  return dispatchSdfPublish(*dev_,publish_,arena,arenaBytes,metadata,metadataBytes,pages,pageBytes,pub)&&order();
 }
 void markSubmitted(uint64_t fence){if(pending_){pending_=false;used_=true;fence_=fence;}}
 bool shutdown(uint64_t completed){if(pending_||(used_&&(!fence_||fence_>completed)))return false;release();return true;}
 void shutdownAfterGpuIdle(){release();}
};
}
