#pragma once
#include "LumaWeaveSdfGpuPageTable.h"
#include "../gfx/Gfx.h"
namespace aiverse::render::hybrid {
class SdfGpuBuffers {
 struct Version { gfx::BufferHandle handle{}; uint64_t fence{}; bool unknown{},busy{}; };
 gfx::Device* device_{};
 gfx::BufferHandle bricks_{};
 std::array<Version,3> tables_{};
 uint32_t capacity_{},pageCapacity_{};
 uint64_t brickFence_{};
 bool brickUnknown_{};
public:
 SdfGpuBuffers()=default;
 SdfGpuBuffers(const SdfGpuBuffers&)=delete;
 SdfGpuBuffers& operator=(const SdfGpuBuffers&)=delete;
 bool initialize(gfx::Device& d,uint32_t bricks,uint32_t pages,uint64_t budget){
  if(device_||!bricks||pages<2||(pages&(pages-1))||!d.supportsCompute()||!d.gpuHealthy()||
   (d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return false;
  uint64_t b=uint64_t(bricks)*sizeof(SdfGpuBrick),p=uint64_t(pages)*sizeof(SdfGpuPage);
  if(b+3*p>budget||b>SIZE_MAX||p>SIZE_MAX)return false;
  device_=&d;
  gfx::BufferDesc desc{};desc.type=gfx::BufferType::Storage;desc.usage=gfx::Usage::Dynamic;
  desc.size=size_t(b);desc.label="LumaWeave SDF bricks";bricks_=d.createBuffer(desc);
  if(!bricks_.valid()){shutdownAfterGpuIdle();return false;}
  desc.size=size_t(p);desc.label="LumaWeave SDF page version";
  for(auto& t:tables_){t.handle=d.createBuffer(desc);if(!t.handle.valid()){shutdownAfterGpuIdle();return false;}}
  capacity_=bricks;pageCapacity_=pages;return true;
 }
 // Caller must reserve a fence-safe physical slot before uploading.
 bool uploadBrick(uint32_t slot,const SdfGpuBrick& brick){
  if(!device_||slot>=capacity_||!device_->gpuHealthy())return false;
  auto fence=device_->gpuSubmissionFence();brickUnknown_|=!fence;brickFence_=std::max(brickFence_,fence);
  return device_->updateStorageBufferChecked(bricks_,&brick,sizeof brick,size_t(slot)*sizeof brick);
 }
 std::optional<uint32_t> uploadTable(const SdfGpuPageTable& table){
  if(!device_||table.pages().size()!=pageCapacity_||!device_->gpuHealthy())return std::nullopt;
  for(const auto& p:table.pages())if(p.slotPlusOne>capacity_)return std::nullopt;
  auto completed=device_->gpuCompletedFence();
  for(uint32_t i=0;i<tables_.size();++i){
   auto& t=tables_[i];
   if(t.busy&&(t.unknown||!completed||completed<t.fence))continue;
   t.busy=true;t.fence=device_->gpuSubmissionFence();t.unknown=!t.fence;
   if(!device_->updateStorageBufferChecked(t.handle,table.pages().data(),size_t(table.bytes())))return std::nullopt;
   return i;
  }
  return std::nullopt;
 }
 bool markUsed(uint32_t version){
  if(!device_||version>=tables_.size()||!tables_[version].busy)return false;
  auto fence=device_->gpuSubmissionFence();auto& t=tables_[version];
  t.unknown|=!fence;t.fence=std::max(t.fence,fence);
  brickUnknown_|=!fence;brickFence_=std::max(brickFence_,fence);return true;
 }
 gfx::BufferHandle brickBuffer()const{return bricks_;}
 gfx::BufferHandle pageBuffer(uint32_t version)const{return version<tables_.size()?tables_[version].handle:gfx::BufferHandle{};}
 bool shutdown(){
  if(!device_)return true;
  auto c=device_->gpuCompletedFence();
  if(brickUnknown_||(brickFence_&&(!c||c<brickFence_)))return false;
  for(const auto& t:tables_)if(t.busy&&(t.unknown||!c||c<t.fence))return false;
  shutdownAfterGpuIdle();return true;
 }
 // Only after verified idle or allocation failure before any encoded use.
 void shutdownAfterGpuIdle(){
  if(device_){for(auto& t:tables_)if(t.handle.valid())device_->destroyBuffer(t.handle);
   if(bricks_.valid())device_->destroyBuffer(bricks_);}
  tables_={};bricks_={};device_=nullptr;capacity_=pageCapacity_=0;brickFence_=0;brickUnknown_=false;
 }
};
}
