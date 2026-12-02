#pragma once
#include "LumaWeaveHybridSdfClipmap.h"
namespace aiverse::render::hybrid {
struct SdfPendingPublication {
 SdfBrickKey key;
 uint32_t page,slot,format;
 uint64_t generation,revision,fence,snapshot;
};
class SdfPublicationQueue {
 std::vector<SdfPendingPublication> pending_;
 size_t capacity_;
public:
 explicit SdfPublicationQueue(size_t capacity):capacity_(capacity){}
 bool enqueue(const SdfPendingPublication& p){
  if(pending_.size()>=capacity_||!p.snapshot||!p.fence||!p.generation||!p.revision||
   p.page==UINT32_MAX||p.slot==UINT32_MAX||(p.format!=1&&p.format!=5))return false;
  for(const auto& q:pending_)if(q.snapshot==p.snapshot&&(q.page==p.page||q.slot==p.slot||q.key==p.key))return false;
  pending_.push_back(p);return true;
 }
 // Read returns optional GPU metadata from a completed readback.
 // A missing readback remains pending. Stale work is retired only after fence.
 template<class Revision,class Format,class Read,class Publish,class Retire>
 size_t collect(uint64_t completed,size_t budget,Revision revision,Format format,Read read,Publish publish,Retire retire){
  size_t processed=0;
  for(size_t i=0;i<pending_.size()&&processed<budget;){
   const auto p=pending_[i];
   if(p.fence>completed){++i;continue;}
   ++processed;
   bool current=revision(p.key)==p.revision&&format(p.key)==p.format;
   if(current){
    auto m=read(p);if(!m){++i;continue;}
    uint64_t g=uint64_t(m->generationLo)|(uint64_t(m->generationHi)<<32);
    uint64_t r=uint64_t(m->revisionLo)|(uint64_t(m->revisionHi)<<32);
    if(m->slot==p.slot&&m->flags==p.format&&g==p.generation&&r==p.revision&&
     std::isfinite(m->scale)&&m->scale>0&&std::isfinite(m->error)&&m->error>=0){
     if(!publish(p,*m)){++i;continue;}
     pending_[i]=pending_.back();pending_.pop_back();continue;
    }
   }
   if(!retire(p)){++i;continue;}
   pending_[i]=pending_.back();pending_.pop_back();
  }
  return processed;
 }
 size_t size()const{return pending_.size();}
};
// Host retains snapshot and slot leases until publish/retire succeeds.
// Readback callback must independently verify snapshot identity.
// No cancellation of in-flight GPU commands or implicit synchronization.
}
