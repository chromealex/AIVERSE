#pragma once
#include "LumaWeaveHybridSdfRevisions.h"
#include "LumaWeaveHybridSdfBvh.h"
namespace aiverse::render::hybrid {
struct SdfGeometryEntry {
 uint64_t entity{},generation{},meshRevision{};
 SdfDirtyRegion bounds{};
 bool dynamic{};
};
class SdfGeometryRegistry {
 std::vector<SdfGeometryEntry> entries_;
 size_t capacity_;
 SdfGeometryChanges& changes_;
public:
 SdfGeometryRegistry(size_t capacity,SdfGeometryChanges& changes):capacity_(capacity),changes_(changes){}
 bool upsert(const SdfGeometryEntry& e){
  if(!e.generation||!e.meshRevision||!e.bounds.valid())return false;
  for(auto& old:entries_)if(old.entity==e.entity&&old.bounds.world==e.bounds.world){
   if(old.generation>e.generation)return false;
   if(old.generation==e.generation&&old.meshRevision>e.meshRevision)return false;
   if(!changes_.record({e.entity,e.generation,SdfGeometryChangeKind::Mesh,old.bounds,e.bounds}))return false;
   old=e;return true;
  }
  if(entries_.size()>=capacity_)return false;
  if(!changes_.record({e.entity,e.generation,SdfGeometryChangeKind::Spawn,std::nullopt,e.bounds}))return false;
  entries_.push_back(e);return true;
 }
 bool erase(uint64_t world,uint64_t entity,uint64_t generation){
  for(size_t i=0;i<entries_.size();++i){const auto& e=entries_[i];
   if(e.bounds.world!=world||e.entity!=entity||e.generation!=generation)continue;
   if(!changes_.record({entity,generation,SdfGeometryChangeKind::Despawn,e.bounds,std::nullopt}))return false;
   entries_[i]=entries_.back();entries_.pop_back();return true;
  }
  return false;
 }
 template<class Emit>
 void visit(uint64_t world,uint64_t region,bool dynamic,Emit emit)const{
  for(const auto& e:entries_)if(e.bounds.world==world&&e.bounds.region==region&&e.dynamic==dynamic)emit(e);
 }
 size_t size()const{return entries_.size();}
};
}
