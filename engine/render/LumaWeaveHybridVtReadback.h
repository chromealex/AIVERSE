#pragma once
#include "LumaWeaveHybridVtGpuFeedback.h"
#include <memory>
#include <cstring>
namespace aiverse::render::hybrid {
class HybridVtReadback {
 struct State {uint64_t resource{},snapshot{};HybridVtFeedbackParams params{};bool done{},failed{};std::vector<uint8_t> data;};
 std::shared_ptr<State> state_;
public:
 bool request(gfx::Device& dev,HybridLightingBuffer buffer,const HybridVtFeedbackParams& p,uint64_t resource,uint64_t snapshot,uint64_t budget){
  uint64_t bytes=uint64_t(p.counts[0])*64;
  if(state_||!resource||!snapshot||!bytes||bytes>budget||bytes>SIZE_MAX||bytes>buffer.bytes||!buffer.handle.valid()||!dev.gpuHealthy()||
   !p.counts[1]||p.counts[1]>(1u<<20)||!p.counts[2]||p.counts[2]>(1u<<20)||!p.counts[3]||p.counts[3]>30||!p.extra[0]||p.extra[0]>(1u<<16))return false;
  auto s=std::make_shared<State>();s->resource=resource;s->snapshot=snapshot;s->params=p;
  if(!dev.readBufferAsync(buffer.handle,size_t(bytes),[s,bytes](std::vector<uint8_t> data){
   s->failed=data.size()!=bytes;if(!s->failed)s->data=std::move(data);s->done=true;
  }))return false;
  state_=s;return true;
 }
 bool ready()const{return state_&&state_->done&&!state_->failed;}
 bool failed()const{return state_&&state_->done&&state_->failed;}
 template<class Needed>
 std::optional<std::vector<HybridVtRequest>> collect(uint64_t resource,uint64_t snapshot,size_t scanBudget,size_t requestBudget,Needed needed)const{
  if(!ready()||state_->resource!=resource||state_->snapshot!=snapshot||state_->data.size()/32>scanBudget)return {};
  const auto& p=state_->params;std::map<gfx::VirtualPageKey,float> unique;
  for(size_t offset=0;offset<state_->data.size();offset+=32){
   HybridVtGpuRequest r{};std::memcpy(&r,state_->data.data()+offset,32);
   uint32_t m=r.key[0];float w=r.priority[0];
   if(m>=p.counts[3]||r.key[3]>=p.extra[0]||!(w>0&&w<=1e20f))continue;
   uint32_t scale=1u<<m;
   if(r.key[1]>=(p.counts[1]+scale-1)/scale||r.key[2]>=(p.counts[2]+scale-1)/scale)continue;
   gfx::VirtualPageKey key{int(m),int(r.key[1]),int(r.key[2]),int(r.key[3])};
   if(!needed(key))continue;
   auto& priority=unique[key];priority=std::max(priority,w);
  }
  std::vector<HybridVtRequest> out;out.reserve(unique.size());
  for(const auto& item:unique)out.push_back({item.first,item.second});
  std::sort(out.begin(),out.end(),[](const auto& a,const auto& b){return a.priority!=b.priority?a.priority>b.priority:a.key<b.key;});
  if(out.size()>requestBudget)out.resize(requestBudget);return out;
 }
 bool reset(){if(state_&&!state_->done)return false;state_.reset();return true;}
};
// Owner-thread callback; request inside frame outside encoders. Host holds
// buffer lease through callback and GPU completion, and stages page payloads.
}
