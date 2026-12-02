#pragma once
#include "LumaWeaveSdfGpuDispatch.h"
#include <memory>
#include "LumaWeaveHybridFallbackTraceDispatch.h"
namespace aiverse::render::hybrid {
// One stable grid per runtime. Owner thread; all uploads and dispatches
// occur inside the same ordered device frame.
class SparseSdfRuntime {
 gfx::Device* device_{};
 SdfGpuBuffers buffers_;
 std::unique_ptr<SdfGpuResidency> residency_;
 gfx::ComputeHandle pipeline_{};
 std::map<SdfBrickKey,std::pair<uint32_t,uint64_t>> resident_;
 uint64_t grid_{};
 uint64_t minimumRevision_{};
 uint32_t bricks_{},pages_{};
 float truncation_{};
 uint64_t fence_{};
 bool unknown_{};
 void mark(){auto f=device_->gpuSubmissionFence();unknown_|=!f;fence_=std::max(fence_,f);}
public:
 bool matchesGridRevision(const gfx::Device& d,uint64_t grid,uint64_t revision)const{
  if(device_!=&d||grid_!=grid||!revision||minimumRevision_!=revision)return false;
  for(const auto& item:resident_)if(item.second.second!=revision)return false;
  return true;
 }
 bool initialize(gfx::Device& d,uint64_t grid,uint32_t bricks,uint32_t pages,float truncation,uint64_t budget){
  if(device_||!grid||!std::isfinite(truncation)||truncation<=0||!bricks||bricks>UINT32_MAX/256u||uint64_t(bricks)*2>pages)return false;
  auto residency=std::make_unique<SdfGpuResidency>(bricks);
  if(!buffers_.initialize(d,bricks,pages,budget))return false;
  pipeline_=createSdfTracePipeline(d);
  if(!pipeline_.valid()){buffers_.shutdownAfterGpuIdle();return false;}
  device_=&d;grid_=grid;bricks_=bricks;pages_=pages;truncation_=truncation;residency_=std::move(residency);return true;
 }
 // Global revision barrier: conservative full invalidation, bounded metadata.
 bool advanceRevision(uint64_t revision){
  if(!device_||!revision||revision<minimumRevision_)return false;
  minimumRevision_=revision;
  for(auto it=resident_.begin();it!=resident_.end();){
   if(it->second.second<revision){residency_->retire(it->first);it=resident_.erase(it);}else ++it;
  }
  residency_->collect(device_->gpuCompletedFence());return true;
 }
 bool resident(const SdfBrickKey& key,uint64_t revision)const{
  auto it=resident_.find(key);return it!=resident_.end()&&it->second.second==revision;
 }
 bool retire(const SdfBrickKey& key){
  if(!residency_||!residency_->retire(key))return false;
  resident_.erase(key);return true;
 }
 bool upload(const SdfBrickKey& key,const SdfBrick& brick){
  if(!device_||key.world!=grid_||brick.revision<minimumRevision_)return false;
  SdfGpuBrick encoded;if(!encodeSdfGpuBrick(brick,truncation_,encoded))return false;
  auto old=resident_.find(key);
  if(old!=resident_.end()){
   if(old->second.second>=brick.revision)return old->second.second==brick.revision;
   if(!retire(key))return false;
  }
  residency_->collect(device_->gpuCompletedFence());
  auto r=residency_->reserve(key,brick.revision);
  if(!r){
   auto victim=residency_->evictionCandidate();
   if(victim){retire(*victim);residency_->collect(device_->gpuCompletedFence());r=residency_->reserve(key,brick.revision);}
  }
  if(!r)return false;
  mark();residency_->markUsed(r->slot,device_->gpuSubmissionFence(),0);
  if(!buffers_.uploadBrick(r->slot,encoded)||!residency_->publish(*r)){residency_->retire(key);return false;}
  resident_[key]={r->slot,brick.revision};return true;
 }
 // Initial implementation uses grid-local absolute brick indices.
 // Caller supplies matching level origins and finite ray data.
 bool trace(gfx::BufferHandle rays,gfx::BufferHandle hits,uint32_t rayCapacity,
 SdfGpuTraceUniforms u,uint64_t maxRaySteps,uint64_t frame){
  if(!device_)return false;
  SdfGpuPageTable table;if(!table.reset(pages_,uint64_t(pages_)*sizeof(SdfGpuPage)))return false;
  for(const auto& item:resident_){
   const auto& k=item.first;
   if(k.x<INT32_MIN||k.x>INT32_MAX||k.y<INT32_MIN||k.y>INT32_MAX||k.z<INT32_MIN||k.z>INT32_MAX||
      !table.insert(int32_t(k.x),int32_t(k.y),int32_t(k.z),k.level,item.second.first))return false;
  }
  mark();auto version=buffers_.uploadTable(table);if(!version)return false;
  for(const auto& item:resident_)residency_->markUsed(item.second.first,device_->gpuSubmissionFence(),frame);
  u.params[2]=truncation_;u.counts[2]=pages_-1;u.counts[3]=bricks_;
  return dispatchSdfTrace(*device_,pipeline_,buffers_,*version,rays,hits,rayCapacity,pages_,bricks_,u,maxRaySteps);
 }
 // Requires verified device idle and no unsubmitted references.
 void shutdownAfterGpuIdle(){
  if(!device_)return;
  buffers_.shutdownAfterGpuIdle();device_->destroyCompute(pipeline_);
  pipeline_={};device_=nullptr;residency_.reset();resident_.clear();
  fence_=0;unknown_=false;minimumRevision_=0;
 }
 bool traceFallback(gfx::ComputeHandle pipeline,gfx::BufferHandle queue,gfx::BufferHandle counter,
 gfx::BufferHandle hits,gfx::BufferHandle args,FallbackTraceUniforms u,
 uint32_t queueCapacity,uint32_t hitCapacity,uint64_t maxRaySteps,uint64_t frame){
  if(!device_)return false;
  SdfGpuPageTable table;if(!table.reset(pages_,uint64_t(pages_)*sizeof(SdfGpuPage)))return false;
  for(const auto& item:resident_){
   const auto& k=item.first;
   if(k.x<INT32_MIN||k.x>INT32_MAX||k.y<INT32_MIN||k.y>INT32_MAX||k.z<INT32_MIN||k.z>INT32_MAX||
      !table.insert(int32_t(k.x),int32_t(k.y),int32_t(k.z),k.level,item.second.first))return false;
  }
  mark();auto version=buffers_.uploadTable(table);if(!version)return false;
  for(const auto& item:resident_)residency_->markUsed(item.second.first,device_->gpuSubmissionFence(),frame);
  u.params[2]=truncation_;u.counts[2]=pages_-1;u.counts[3]=bricks_;
  return dispatchFallbackTrace(*device_,pipeline,buffers_,*version,queue,counter,hits,args,u,queueCapacity,hitCapacity,maxRaySteps);
 }
 bool shutdown(){
  if(!device_)return true;
  auto c=device_->gpuCompletedFence();
  if(unknown_||(fence_&&(!c||c<fence_))||!buffers_.shutdown())return false;
  device_->destroyCompute(pipeline_);pipeline_={};device_=nullptr;residency_.reset();resident_.clear();fence_=0;unknown_=false;minimumRevision_=0;return true;
 }
};
}
