#pragma once
#include "LumaWeaveHybridSdfPipelineOwner.h"
#include "LumaWeaveHybridSdfClipmap.h"
namespace aiverse::render::hybrid {
class SdfGpuArena {
 gfx::Device* dev_{};
 gfx::BufferHandle pages_{},arena_{},values_{},packed_{},metadata_{};
 uint32_t count_{},slots_{},pageCount_{};
 uint64_t bytes_{},fence_{};
 bool pending_{},used_{},valid_{};
 void release(){
  if(dev_)for(auto h:{pages_,arena_,values_,packed_,metadata_})if(h.valid())dev_->destroyBuffer(h);
  pages_={};arena_={};values_={};packed_={};metadata_={};
  dev_=nullptr;count_=slots_=pageCount_=0;bytes_=fence_=0;pending_=used_=valid_=false;
 }
public:
 SdfGpuArena()=default;
 SdfGpuArena(const SdfGpuArena&)=delete;
 SdfGpuArena& operator=(const SdfGpuArena&)=delete;
 bool initialize(gfx::Device& dev,uint32_t cells,uint32_t slots,uint32_t pages,uint64_t budget){
  if(dev_||cells<4||cells>32||!slots||!pages||pages>UINT32_MAX/8||
   !dev.supportsCompute()||!dev.gpuHealthy()||!dev.supportsStorageBufferCopy())return false;
  uint64_t n=cells+3,count=n*n*n,words=(count+1)/2;
  if(uint64_t(slots)*words>UINT32_MAX)return false;
  uint64_t total=uint64_t(pages)*32+uint64_t(slots)*words*4+count*4+words*4+16;
  if(total>budget||total>SIZE_MAX)return false;
  dev_=&dev;count_=uint32_t(count);slots_=slots;pageCount_=pages;bytes_=total;
  std::vector<SdfGpuPage> empty(pages);
  auto make=[&](uint64_t size,const char* label,const void* data=nullptr){
   gfx::BufferDesc d{};d.type=gfx::BufferType::Storage;d.usage=gfx::Usage::Dynamic;
   d.size=size_t(size);d.label=label;d.data=data;return dev.createBuffer(d);
  };
  pending_=true;
  pages_=make(uint64_t(pages)*32,"SDF arena pages",empty.data());
  arena_=make(uint64_t(slots)*words*4,"SDF arena samples");
  values_=make(count*4,"SDF scratch values");packed_=make(words*4,"SDF scratch packed");
  metadata_=make(16,"SDF scratch metadata");
  valid_=pages_.valid()&&arena_.valid()&&values_.valid()&&packed_.valid()&&metadata_.valid();
  return valid_;
 }
 // Exclusive lease covers scratch AND arena access; host must not expose
 // this writable arena to tracing until its submission has completed.
 bool acquire(uint64_t completed){
  if(!valid_||pending_||(used_&&(!fence_||fence_>completed)))return false;
  pending_=true;return true;
 }
 bool reservePage(uint32_t page,uint32_t slot,uint64_t generation,uint64_t revision,bool signedField=false){
  if(!valid_||!pending_||page>=pageCount_||slot>=slots_||!generation||!revision)return false;
  SdfGpuPage p{slot,uint32_t(generation),uint32_t(generation>>32),signedField?4u:2u,0,0,uint32_t(revision),uint32_t(revision>>32)};
  return dev_->updateStorageBufferChecked(pages_,&p,sizeof p,size_t(page)*sizeof p);
 }
 gfx::BufferHandle pages()const{return pages_;}
 gfx::BufferHandle arena()const{return arena_;}
 gfx::BufferHandle values()const{return values_;}
 gfx::BufferHandle packed()const{return packed_;}
 gfx::BufferHandle metadata()const{return metadata_;}
 uint64_t bytes()const{return bytes_;}
 void markSubmitted(uint64_t fence){if(pending_){pending_=false;used_=true;fence_=fence;}}
 bool shutdown(uint64_t completed){if(pending_||(used_&&(!fence_||fence_>completed)))return false;release();return true;}
 void shutdownAfterGpuIdle(){release();}
};
}
