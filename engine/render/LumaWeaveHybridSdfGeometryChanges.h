#pragma once
#include "LumaWeaveHybridSdfDirty.h"
namespace aiverse::render::hybrid {
enum class SdfGeometryChangeKind:uint8_t {Spawn,Despawn,Transform,Mesh,Deformation,Residency};
struct SdfGeometryChange {
 uint64_t entity{},generation{};
 SdfGeometryChangeKind kind{};
 std::optional<SdfDirtyRegion> before,after;
};
class SdfGeometryChanges {
 SdfDirtyTracker dirty_;
 uint64_t revision_{1};
 bool exhausted_{};
public:
 explicit SdfGeometryChanges(size_t limit):dirty_(limit){}
 bool record(const SdfGeometryChange& e){
  if(exhausted_)return false;
  if(revision_==UINT64_MAX){exhausted_=true;dirty_.markAll();return false;}
  ++revision_;
  bool needBefore=e.kind!=SdfGeometryChangeKind::Spawn;
  bool needAfter=e.kind!=SdfGeometryChangeKind::Despawn;
  if(!e.generation||(needBefore&&!e.before)||(needAfter&&!e.after)){
   dirty_.markAll();return true;
  }
  if(e.before)dirty_.mark(*e.before);
  if(e.after)dirty_.mark(*e.after);
  return true;
 }
 uint64_t revision()const{return exhausted_?0:revision_;}
 bool affects(const SdfGrid& grid,const SdfBrickKey& key,double radius)const{
  return exhausted_||dirty_.affects(grid,key,radius);
 }
 uint32_t invalidate(SdfClipmap& clip,const SdfGrid& grid,double radius)const{
  return dirty_.invalidate(clip,grid,radius);
 }
 // Acknowledge only after every consumer has processed this revision.
 bool acknowledge(uint64_t revision){
  if(exhausted_||revision!=revision_)return false;
  dirty_.clear();return true;
 }
};
}
