#pragma once
#include "LumaWeaveSdfRuntime.h"
#include "LumaWeaveSdfJobs.h"
namespace aiverse::render::hybrid {
class SdfStreaming {
 SparseSdfWorld cpu_;
 SdfJobs jobs_;
 std::map<SdfBrickKey,uint64_t> desired_;
 std::set<SdfBrickKey> pending_;
 size_t capacity_;
 uint64_t revision_{};
public:
 SdfStreaming(uint64_t cpuBudget,size_t capacity):cpu_(cpuBudget),jobs_(capacity),capacity_(capacity){}
 bool advanceRevision(SparseSdfRuntime& gpu,uint64_t revision){
  if(!revision||revision<=revision_||!gpu.advanceRevision(revision))return false;
  for(const auto& item:desired_){
   jobs_.cancel(item.first);
   cpu_.erase(item.first,revision);
  }
  desired_.clear();pending_.clear();revision_=revision;return true;
 }
 bool request(const SdfBrickKey& key,double priority){
  if(!revision_||(!desired_.count(key)&&desired_.size()>=capacity_))return false;
  if(!jobs_.request(key,revision_,priority))return false;
  desired_[key]=revision_;return true;
 }
 std::optional<SdfJob> take(){return jobs_.take();}
 bool complete(const SdfJob& job,const SdfBrick& brick){
  auto it=desired_.find(job.key);
  if(it==desired_.end()||it->second!=job.geometryRevision)return false;
  if(!jobs_.complete(job,brick,cpu_))return false;
  pending_.insert(job.key);return true;
 }
 bool retry(const SdfJob& job){return jobs_.retry(job);}
 void unload(SparseSdfRuntime& gpu,const SdfBrickKey& key){
  jobs_.cancel(key);desired_.erase(key);pending_.erase(key);
  if(revision_!=UINT64_MAX)cpu_.erase(key,revision_+1);
  gpu.retire(key);
 }
 // Bounded attempts, including failed uploads. Call inside ordered GPU frame.
 size_t upload(SparseSdfRuntime& gpu,size_t maxAttempts){
  size_t done=0,attempts=0;
  for(auto it=pending_.begin();it!=pending_.end()&&attempts<maxAttempts;){
   ++attempts;
   const auto* brick=cpu_.find(*it);
   if(!brick){it=pending_.erase(it);continue;}
   if(gpu.upload(*it,*brick)){++done;it=pending_.erase(it);}else ++it;
  }
  return done;
 }
 // Reconcile desired CPU bricks after GPU eviction; bounded by desired capacity.
 size_t reconcile(const SparseSdfRuntime& gpu){
  size_t added=0;
  for(const auto& item:desired_){
   const auto* brick=cpu_.find(item.first);
   if(brick&&brick->revision==item.second&&!gpu.resident(item.first,item.second))
    added+=pending_.insert(item.first).second?1:0;
  }
  return added;
 }
 size_t pending()const{return pending_.size();}
};
}
