#pragma once
#include "LumaWeaveHybridSdfGeometryRegistry.h"
#include <memory>
#include <unordered_map>
namespace aiverse::render::hybrid {
struct SdfEcsGeometrySnapshot {
 uint64_t world{},tick{};
 std::vector<SdfGeometryEntry> entries;
};
class SdfEcsSnapshotAdapter {
 uint64_t world_,tick_{};
 size_t capacity_;
 std::shared_ptr<const SdfEcsGeometrySnapshot> current_;
public:
 SdfEcsSnapshotAdapter(uint64_t world,size_t capacity):world_(world),capacity_(capacity){}
 // Full immutable snapshot from completed authoritative ECS tick.
 bool ingest(std::shared_ptr<const SdfEcsGeometrySnapshot> next,SdfGeometryChanges& changes){
  if(!next||next->world!=world_||!next->tick||next->tick<=tick_||next->entries.size()>capacity_)return false;
  using Index=std::unordered_map<uint64_t,const SdfGeometryEntry*>;
  Index nextIndex,oldIndex;nextIndex.reserve(next->entries.size());
  if(current_){oldIndex.reserve(current_->entries.size());for(const auto& e:current_->entries)oldIndex.emplace(e.entity,&e);}
  for(size_t i=0;i<next->entries.size();++i){
   const auto& e=next->entries[i];
   if(e.bounds.world!=world_||!e.bounds.valid()||!e.generation||!e.meshRevision)return false;
   if(!nextIndex.emplace(e.entity,&e).second)return false;
  }
  auto find=[](const Index& entries,uint64_t id)->const SdfGeometryEntry*{
   auto i=entries.find(id);return i==entries.end()?nullptr:i->second;
  };
  if(current_)for(const auto& e:current_->entries){
   auto n=find(nextIndex,e.entity);
   if(n&&(n->generation<e.generation||(n->generation==e.generation&&n->meshRevision<e.meshRevision)))return false;
  }
  if(current_)for(const auto& e:current_->entries){
   auto n=find(nextIndex,e.entity);
   if(!n||n->generation!=e.generation)
    if(!changes.record({e.entity,e.generation,SdfGeometryChangeKind::Despawn,e.bounds,std::nullopt}))return false;
  }
  for(const auto& e:next->entries){
   auto old=current_?find(oldIndex,e.entity):nullptr;
   if(!old||old->generation!=e.generation){
    if(!changes.record({e.entity,e.generation,SdfGeometryChangeKind::Spawn,std::nullopt,e.bounds}))return false;
   }else{
    const auto& a=old->bounds;const auto& b=e.bounds;
    if(old->meshRevision!=e.meshRevision||old->dynamic!=e.dynamic||a.region!=b.region||
     a.lo.x!=b.lo.x||a.lo.y!=b.lo.y||a.lo.z!=b.lo.z||a.hi.x!=b.hi.x||a.hi.y!=b.hi.y||a.hi.z!=b.hi.z)
     if(!changes.record({e.entity,e.generation,SdfGeometryChangeKind::Mesh,a,b}))return false;
   }
  }
  tick_=next->tick;current_=std::move(next);return true;
 }
 const SdfEcsGeometrySnapshot* current()const{return current_.get();}
};
}
