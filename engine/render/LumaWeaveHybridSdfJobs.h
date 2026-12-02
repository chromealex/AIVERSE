#pragma once
#include "LumaWeaveHybridSdfQuantize.h"
#include "LumaWeaveHybridSparseSdfPolicy.h"
#include <vector>
namespace aiverse::render::hybrid {
enum class SdfJobState:uint8_t {Free,Encoding,Submitted,Ready,Quarantined};
struct SdfJobToken {uint32_t slot=UINT32_MAX;uint64_t generation{};};
class SdfGpuJobs {
 struct Job {SdfBrickKey key{};uint64_t generation{},revision{},bytes{},fence{};SdfJobState state{};bool accepted{};};
 std::vector<Job> jobs_;
 uint64_t bytes_{},budget_{},remaining_{},frame_{};
 Job* get(SdfJobToken t){return t.slot<jobs_.size()&&t.generation&&jobs_[t.slot].generation==t.generation?&jobs_[t.slot]:nullptr;}
 void clear(Job& j){bytes_-=j.bytes;auto g=j.generation;j={};j.generation=g;}
public:
 bool initialize(uint32_t capacity,uint64_t budget){
  if(!jobs_.empty()||!capacity||capacity>4096||!budget)return false;
  jobs_.resize(capacity);budget_=budget;return true;
 }
 bool beginFrame(uint64_t serial,uint64_t work){
  if(!serial||serial<=frame_)return false;frame_=serial;remaining_=work;return true;
 }
 std::optional<SdfJobToken> admit(SdfBrickKey key,uint64_t revision,uint64_t bytes,uint64_t work){
  if(!frame_||!revision||!bytes||!work||work>remaining_||bytes>budget_-bytes_)return std::nullopt;
  for(const auto& j:jobs_)if(j.state!=SdfJobState::Free&&j.key==key)return std::nullopt;
  for(uint32_t i=0;i<jobs_.size();++i){auto& j=jobs_[i];
   if(j.state!=SdfJobState::Free||j.generation==UINT64_MAX)continue;
   ++j.generation;j.key=key;j.revision=revision;j.bytes=bytes;j.state=SdfJobState::Encoding;
   bytes_+=bytes;remaining_-=work;return SdfJobToken{i,j.generation};
  }
  return std::nullopt;
 }
 // Submission must cover every encoded operation, even partial failures.
 bool submitted(SdfJobToken t,uint64_t fence,bool accepted){
  auto* j=get(t);if(!j||j->state!=SdfJobState::Encoding)return false;
  j->fence=fence;j->accepted=accepted;j->state=fence?SdfJobState::Submitted:SdfJobState::Quarantined;return true;
 }
 void poll(uint64_t completed){
  for(auto& j:jobs_)if(j.state==SdfJobState::Submitted&&j.fence<=completed)j.state=SdfJobState::Ready;
 }
 bool publishable(SdfJobToken t,uint64_t revision){
  auto* j=get(t);return j&&j->state==SdfJobState::Ready&&j->accepted&&j->revision==revision;
 }
 // Host releases actual buffers before retiring the completed accounting slot.
 bool retire(SdfJobToken t){auto* j=get(t);if(!j||j->state!=SdfJobState::Ready)return false;clear(*j);return true;}
 void afterGpuIdle(){for(auto& j:jobs_)if(j.state!=SdfJobState::Free){j.accepted=false;j.state=SdfJobState::Ready;}}
 uint64_t reservedBytes()const{return bytes_;}
};
}
