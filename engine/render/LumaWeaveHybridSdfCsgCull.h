#pragma once
#include "LumaWeaveHybridSdfCsgPacking.h"
#include "LumaWeaveHybridSdfExcavation.h"
namespace aiverse::render::hybrid {
// Filter only union/subtraction edits proven neutral after symmetric
// truncation. Clamp commutes with min/max and negation. Intersections
// must remain, as distant intersections can remove the entire solid.
inline std::optional<SdfVolumeSnapshot> filterSdfCsgBrick(
 const SdfVolumeSnapshot& source,SdfVec3 lo,SdfVec3 hi,double radius,
 double numericMargin,size_t visitBudget,size_t outputBudget){
 if(!source.complete||!lo.finite()||!hi.finite()||lo.x>hi.x||lo.y>hi.y||lo.z>hi.z||
 !std::isfinite(radius)||radius<=0||!std::isfinite(numericMargin)||numericMargin<0||
 source.ordered.size()>visitBudget)return std::nullopt;
 double reach=radius+numericMargin;if(!std::isfinite(reach))return std::nullopt;
 SdfVolumeSnapshot result{source.world,source.region,source.tick,true,{}};
 for(const auto& e:source.ordered){
  if(!e.entity||!e.generation||!e.revision||!evaluateSdfVolume(e,e.a))return std::nullopt;
  if(e.operation!=SdfCsgOp::Union&&e.operation!=SdfCsgOp::Subtraction&&e.operation!=SdfCsgOp::Intersection)return std::nullopt;
  bool skip=false;
  if(e.operation!=SdfCsgOp::Intersection){
   auto b=sdfExcavationBounds(source.world,source.region,e);
   if(b){
    // Axis separation is a conservative lower bound on Euclidean distance.
    skip=lo.x-b->hi.x>reach||b->lo.x-hi.x>reach||
         lo.y-b->hi.y>reach||b->lo.y-hi.y>reach||
         lo.z-b->hi.z>reach||b->lo.z-hi.z>reach;
   }
  }
  if(!skip){
   if(result.ordered.size()>=outputBudget)return std::nullopt;
   result.ordered.push_back(e);
  }
 }
 return result;
}
// Brick bounds must include ghost samples and coordinate rounding.
// numericMargin covers bound arithmetic, GPU packing and shader errors.
// This is a linear reference filter, not a spatial index.
}
