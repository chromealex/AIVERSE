#pragma once
#include "LumaWeaveHybridSdfCavernProvider.h"
#include "LumaWeaveHybridSdfGeometryChanges.h"
namespace aiverse::render::hybrid {
inline std::optional<SdfDirtyRegion> sdfExcavationBounds(uint64_t world,uint64_t region,const SdfVolumeEdit& e){
 if(e.operation==SdfCsgOp::Intersection||!std::isfinite(e.error)||e.error<0)return std::nullopt;
 SdfVec3 lo=e.a,hi=e.a;
 if(e.kind==SdfVolumeKind::Box){
  if(!(e.b.x>0&&e.b.y>0&&e.b.z>0))return std::nullopt;
  lo=e.a-e.b;hi=e.a+e.b;
 }else if(e.kind==SdfVolumeKind::Sphere||e.kind==SdfVolumeKind::Capsule){
  if(!std::isfinite(e.radius)||e.radius<=0)return std::nullopt;
  if(e.kind==SdfVolumeKind::Capsule){
   lo={std::min(e.a.x,e.b.x),std::min(e.a.y,e.b.y),std::min(e.a.z,e.b.z)};
   hi={std::max(e.a.x,e.b.x),std::max(e.a.y,e.b.y),std::max(e.a.z,e.b.z)};
  }
  SdfVec3 r{e.radius,e.radius,e.radius};lo=lo-r;hi=hi+r;
 }else return std::nullopt;
 SdfVec3 margin{e.error,e.error,e.error};
 SdfDirtyRegion bounds{world,region,lo-margin,hi+margin};
 if(!bounds.valid())return std::nullopt;
 return bounds;
}
// Local bounds are safe for truncated fields with host-supplied influence
// radius and unchanged ordering. Intersection/order changes invalidate globally.
inline bool recordSdfExcavation(SdfGeometryChanges& journal,uint64_t world,uint64_t region,
 const SdfVolumeEdit* before,const SdfVolumeEdit* after,bool stableOrder){
 if(!before&&!after)return false;
 const auto& e=after?*after:*before;
 SdfGeometryChange change{};
 change.entity=e.entity;change.generation=e.generation;
 change.kind=!before?SdfGeometryChangeKind::Spawn:!after?SdfGeometryChangeKind::Despawn:SdfGeometryChangeKind::Deformation;
 if(stableOrder&&(!before||!after||(before->entity==after->entity&&before->generation==after->generation))){
  if(before)change.before=sdfExcavationBounds(world,region,*before);
  if(after)change.after=sdfExcavationBounds(world,region,*after);
 }
 return journal.record(change);
}
}
