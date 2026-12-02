#pragma once
#include "LumaWeaveHybridSdfArena.h"
#include "LumaWeaveHybridSdfPublicationQueue.h"
#include <memory>
#include <cstring>
namespace aiverse::render::hybrid {
class SdfPageReadback {
 struct State {uint64_t snapshot{};uint32_t count{};bool done{},failed{};std::vector<SdfGpuPage> pages;};
 std::shared_ptr<State> state_;
public:
 bool request(gfx::Device& dev,gfx::BufferHandle pages,uint32_t count,uint64_t snapshot,uint64_t budget){
  if(state_||!pages.valid()||!count||!snapshot||!dev.gpuHealthy()||
   uint64_t(count)*sizeof(SdfGpuPage)>budget||uint64_t(count)*sizeof(SdfGpuPage)>SIZE_MAX)return false;
  auto s=std::make_shared<State>();s->snapshot=snapshot;s->count=count;
  size_t bytes=size_t(count)*sizeof(SdfGpuPage);
  if(!dev.readBufferAsync(pages,bytes,[s,bytes](std::vector<uint8_t> data){
   if(data.size()!=bytes){s->failed=true;s->done=true;return;}
   s->pages.resize(s->count);std::memcpy(s->pages.data(),data.data(),bytes);s->done=true;
  }))return false;
  state_=s;return true;
 }
 bool ready()const{return state_&&state_->done&&!state_->failed;}
 bool failed()const{return state_&&state_->done&&state_->failed;}
 std::optional<SdfGpuPage> read(const SdfPendingPublication& p)const{
  if(!ready()||p.snapshot!=state_->snapshot||p.page>=state_->count)return std::nullopt;
  return state_->pages[p.page];
 }
 bool reset(){if(state_&&!state_->done)return false;state_.reset();return true;}
};
// RHI callback executes on owner thread. Request inside frame, outside
// encoders, after generation commands. Host retains GPU buffer until callback
// and submission completion. Shared state avoids callbacks into dead owners.
}
