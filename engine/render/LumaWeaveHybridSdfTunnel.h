#pragma once
#include "LumaWeaveHybridSdfCavernProvider.h"
namespace aiverse::render::hybrid {
// Polyline tunnel: exact union of capsule volumes, subtracted in order.
// Caller supplies stable unique entity IDs and a certified approximation
// error if the polyline represents a curved spline.
inline bool appendSdfTunnel(SdfVolumeSnapshot& snapshot,const std::vector<SdfVec3>& points,
 double radius,double error,uint64_t firstEntity,uint64_t generation,uint64_t revision,size_t budget){
 if(points.size()<2||!firstEntity||!generation||!revision||
 !std::isfinite(radius)||radius<=0||!std::isfinite(error)||error<0||
 snapshot.ordered.size()>budget)return false;
 size_t count=points.size()-1;
 if(count>budget-snapshot.ordered.size()||count-1>UINT64_MAX-firstEntity)return false;
 for(auto p:points)if(!std::isfinite(p.x)||!std::isfinite(p.y)||!std::isfinite(p.z))return false;
 for(const auto& e:snapshot.ordered)if(e.entity>=firstEntity&&e.entity-firstEntity<count)return false;
 snapshot.ordered.reserve(snapshot.ordered.size()+count);
 for(size_t i=0;i<count;++i){
  SdfVolumeEdit e{};e.entity=firstEntity+i;e.generation=generation;e.revision=revision;
  e.kind=SdfVolumeKind::Capsule;e.operation=SdfCsgOp::Subtraction;
  e.a=points[i];e.b=points[i+1];e.radius=radius;e.error=error;
  snapshot.ordered.push_back(e);
 }
 return true;
}
inline bool appendSdfUndergroundRoom(SdfVolumeSnapshot& snapshot,SdfVec3 center,SdfVec3 half,
 double error,uint64_t entity,uint64_t generation,uint64_t revision,size_t budget){
 if(!entity||!generation||!revision||snapshot.ordered.size()>=budget||
 !sdfBoxVolume(center,center,half,error))return false;
 for(const auto& e:snapshot.ordered)if(e.entity==entity)return false;
 SdfVolumeEdit e{};e.entity=entity;e.generation=generation;e.revision=revision;
 e.kind=SdfVolumeKind::Box;e.operation=SdfCsgOp::Subtraction;e.a=center;e.b=half;e.error=error;
 snapshot.ordered.push_back(e);return true;
}
}
