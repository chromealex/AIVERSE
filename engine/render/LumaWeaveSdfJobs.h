#pragma once
#include "LumaWeaveSdfClipmap.h"
#include <optional>
#include <limits>
namespace aiverse::render::hybrid {
struct SdfJob { SdfBrickKey key; uint64_t ticket{},geometryRevision{}; };
class SdfJobs {
 struct Entry {uint64_t ticket{},revision{};double priority{};bool running{},ready{};};
 std::map<SdfBrickKey,Entry> entries_;
 uint64_t serial_{};
 size_t capacity_;
public:
 explicit SdfJobs(size_t capacity):capacity_(capacity){}
 // Owner thread only. Workers receive value tickets and return immutable bricks.
 bool request(const SdfBrickKey& key,uint64_t revision,double priority){
  if(!key.world||key.level>=16||!revision||!std::isfinite(priority)||priority<0)return false;
  auto it=entries_.find(key);
  if(it!=entries_.end()){
   if(revision<it->second.revision)return false;
   if(revision==it->second.revision){it->second.priority=priority;return true;}
  }else if(entries_.size()>=capacity_)return false;
  if(serial_==std::numeric_limits<uint64_t>::max())return false;
  entries_[key]={++serial_,revision,priority,false,false};return true;
 }
 std::optional<SdfJob> take(){
  auto best=entries_.end();
  for(auto it=entries_.begin();it!=entries_.end();++it){
   if(it->second.running||it->second.ready)continue;
   if(best==entries_.end()||it->second.priority<best->second.priority)best=it;
  }
  if(best==entries_.end())return std::nullopt;
  best->second.running=true;
  return SdfJob{best->first,best->second.ticket,best->second.revision};
 }
 bool complete(const SdfJob& job,const SdfBrick& brick,SparseSdfWorld& world){
  auto it=entries_.find(job.key);
  if(it==entries_.end()||!it->second.running||it->second.ticket!=job.ticket||
     it->second.revision!=job.geometryRevision)return false;
  it->second.running=false;
  if(brick.revision!=job.geometryRevision||!world.publish(job.key,brick))return false;
  it->second.ready=true;return true;
 }
 bool retry(const SdfJob& job){
  auto it=entries_.find(job.key);
  if(it==entries_.end()||it->second.ticket!=job.ticket||!it->second.running)return false;
  it->second.running=false;return true;
 }
 // Cancellation invalidates outstanding tickets; resident removal is separate.
 void cancel(const SdfBrickKey& key){entries_.erase(key);}
 size_t size()const{return entries_.size();}
};
}
