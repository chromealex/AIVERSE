#pragma once
#include "LumaWeaveHybridSdfClusterCut.h"
#include "LumaWeaveHybridSdfGeometryChanges.h"
#include <unordered_map>
namespace aiverse::render::hybrid {
class SdfClusterChanges {
 struct Entry {uint64_t revision;SdfDirtyRegion bounds;double error;};
 std::unordered_map<uint64_t,Entry> current_;
 uint64_t world_,region_,serial_{};
 size_t capacity_;
public:
 SdfClusterChanges(uint64_t world,uint64_t region,size_t capacity):world_(world),region_(region),capacity_(capacity){}
 bool ingest(const std::vector<SdfClusterNode>& nodes,const SdfClusterCut& cut,
 uint64_t serial,SdfGeometryChanges& journal){
  if(!serial||serial<=serial_||cut.indices.size()>capacity_)return false;
  std::unordered_map<uint64_t,Entry> next;next.reserve(cut.indices.size());
  for(auto i:cut.indices){
   if(i>=nodes.size())return false;
   const auto& p=nodes[i].proxy;
   if(!p.id||!p.revision||!p.resident||!p.completeCoverage||!p.bounds.valid()||
    p.bounds.world!=world_||p.bounds.region!=region_||!std::isfinite(p.surfaceError)||p.surfaceError<0)return false;
   auto old=current_.find(p.id);
   if(old!=current_.end()&&p.revision<old->second.revision)return false;
   if(!next.emplace(p.id,Entry{p.revision,p.bounds,p.surfaceError}).second)return false;
  }
  for(const auto& [id,e]:current_)if(next.find(id)==next.end())
   if(!journal.record({id,1,SdfGeometryChangeKind::Despawn,e.bounds,std::nullopt}))return false;
  for(auto i:cut.indices){
   const auto& p=nodes[i].proxy;auto old=current_.find(p.id);
   if(old==current_.end()){
    if(!journal.record({p.id,1,SdfGeometryChangeKind::Spawn,std::nullopt,p.bounds}))return false;
   }else{
    const auto& a=old->second.bounds;const auto& b=p.bounds;
    if(old->second.revision!=p.revision||old->second.error!=p.surfaceError||
     a.lo.x!=b.lo.x||a.lo.y!=b.lo.y||a.lo.z!=b.lo.z||a.hi.x!=b.hi.x||a.hi.y!=b.hi.y||a.hi.z!=b.hi.z)
     if(!journal.record({p.id,1,SdfGeometryChangeKind::Mesh,a,b}))return false;
   }
  }
  current_.swap(next);serial_=serial;return true;
 }
};
}
