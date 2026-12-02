#pragma once
#include "LumaWeaveHybridSdfBvh.h"
namespace aiverse::render::hybrid {
enum class SdfBvhUpdate {Rejected,Unchanged,Refitted,Rebuilt,DeferredRebuild};
class SdfBvhController {
 SdfBvh bvh_;
 uint64_t topology_{},geometry_{};
 double baseline_{};
 bool rebuildPending_{};
public:
 SdfBvhUpdate update(const std::vector<SdfTriangle>& triangles,uint64_t topology,
 uint64_t geometry,uint64_t buildBudget,bool allowRebuild,double ratio=1.5){
  if(!topology||!geometry||!std::isfinite(ratio)||ratio<=1)return SdfBvhUpdate::Rejected;
  if(topology_&&geometry<geometry_)return SdfBvhUpdate::Rejected;
  if(topology!=topology_){
   if(!allowRebuild)return SdfBvhUpdate::Rejected;
   if(!bvh_.build(triangles,buildBudget))return SdfBvhUpdate::Rejected;
   topology_=topology;geometry_=geometry;baseline_=bvh_.qualityCost();rebuildPending_=false;
   return SdfBvhUpdate::Rebuilt;
  }
  bool changed=geometry!=geometry_;
  if(changed){
   if(!bvh_.refit(triangles))return SdfBvhUpdate::Rejected;
   geometry_=geometry;
   rebuildPending_=bvh_.qualityCost()>std::max(baseline_,1e-12)*ratio;
  }
  if(rebuildPending_){
   if(allowRebuild&&bvh_.build(triangles,buildBudget)){
    baseline_=bvh_.qualityCost();rebuildPending_=false;return SdfBvhUpdate::Rebuilt;
   }
   return SdfBvhUpdate::DeferredRebuild;
  }
  return changed?SdfBvhUpdate::Refitted:SdfBvhUpdate::Unchanged;
 }
 const SdfBvh& bvh()const{return bvh_;}
 uint64_t revision()const{return geometry_;}
};
struct SdfRegionalBvhs {SdfBvhController staticGeometry,dynamicGeometry;};
}
