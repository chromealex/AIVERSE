#pragma once
#include "LumaWeaveHybridSdfExcavation.h"
#include <unordered_map>
namespace aiverse::render::hybrid {
inline bool sameSdfVolume(const SdfVolumeEdit& a,const SdfVolumeEdit& b){
 auto eq=[](SdfVec3 x,SdfVec3 y){return x.x==y.x&&x.y==y.y&&x.z==y.z;};
 return a.entity==b.entity&&a.generation==b.generation&&a.revision==b.revision&&
 a.kind==b.kind&&a.operation==b.operation&&eq(a.a,b.a)&&eq(a.b,b.b)&&a.radius==b.radius&&a.error==b.error;
}
class SdfVolumeChanges {
 std::optional<SdfVolumeSnapshot> current_;
public:
 const SdfVolumeSnapshot* snapshot()const{return current_?&*current_:nullptr;}
 bool apply(SdfVolumeSnapshot next,SdfGeometryChanges& journal,size_t budget){
  if(!next.complete||next.ordered.size()>budget)return false;
  if(current_&&(next.world!=current_->world||next.region!=current_->region||next.tick<=current_->tick))return false;
  std::unordered_map<uint64_t,size_t> old,index;
  for(size_t i=0;i<next.ordered.size();++i){
   const auto& e=next.ordered[i];
   if(!e.entity||!e.generation||!e.revision||!e.a.finite()||!e.b.finite()||
    !std::isfinite(e.radius)||!evaluateSdfVolume(e,e.a)||!index.emplace(e.entity,i).second)return false;
   if(e.operation!=SdfCsgOp::Union&&e.operation!=SdfCsgOp::Subtraction&&e.operation!=SdfCsgOp::Intersection)return false;
  }
  if(current_)for(size_t i=0;i<current_->ordered.size();++i)old.emplace(current_->ordered[i].entity,i);
  bool stable=bool(current_);size_t last=0;bool seen=false;
  for(const auto& e:next.ordered){
   auto it=old.find(e.entity);if(it==old.end())continue;
   const auto& prev=current_->ordered[it->second];
   if(e.generation<prev.generation||(e.generation==prev.generation&&
    (e.revision<prev.revision||(e.revision==prev.revision&&!sameSdfVolume(e,prev)))))return false;
   if(seen&&it->second<last)stable=false;
   last=it->second;seen=true;
  }
  // Any intersection in the program makes local edit influence uncertain.
  for(const auto& e:next.ordered)if(e.operation==SdfCsgOp::Intersection)stable=false;
  if(current_)for(const auto& e:current_->ordered)if(e.operation==SdfCsgOp::Intersection)stable=false;
  if(!stable){
   SdfGeometryChange all{};all.kind=SdfGeometryChangeKind::Deformation;
   if(!journal.record(all))return false;
  }else{
   for(const auto& e:current_->ordered)if(!index.count(e.entity))
    if(!recordSdfExcavation(journal,next.world,next.region,&e,nullptr,true))return false;
   for(const auto& e:next.ordered){
    auto it=old.find(e.entity);
    const auto* prev=it==old.end()?nullptr:&current_->ordered[it->second];
    if(!prev||!sameSdfVolume(*prev,e))
     if(!recordSdfExcavation(journal,next.world,next.region,prev,&e,true))return false;
   }
  }
  current_=std::move(next);return true;
 }
};
}
