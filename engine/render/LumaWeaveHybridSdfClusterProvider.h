#pragma once
#include "LumaWeaveHybridSdfBvh.h"
#include "LumaWeaveHybridSdfDirty.h"
namespace aiverse::render::hybrid {
struct SdfClusterProxy {
 uint64_t id{},revision{};
 SdfDirtyRegion bounds{};
 double surfaceError{};
 bool resident{},completeCoverage{};
 std::vector<SdfTriangle> triangles;
};
struct SdfClusterGeometry {
 std::vector<SdfTriangle> triangles;
 double sourceError{};
};
 // Input must be a complete, nonoverlapping hierarchy cut covering all
 // relevant geometry. Missing clusters cannot be treated as empty.
inline std::optional<SdfClusterGeometry> collectSdfClusterGeometry(
 const std::vector<SdfClusterProxy>& cut,uint64_t world,uint64_t region,
 uint64_t triangleBudget,double maxError){
 if(!std::isfinite(maxError)||maxError<0)return std::nullopt;
 SdfClusterGeometry out;
 for(const auto& c:cut){
  if(c.bounds.world!=world||c.bounds.region!=region)continue;
  if(!c.id||!c.revision||!c.bounds.valid()||!c.resident||!c.completeCoverage||
   !std::isfinite(c.surfaceError)||c.surfaceError<0||c.surfaceError>maxError||
   c.triangles.empty()||c.triangles.size()>triangleBudget-out.triangles.size())return std::nullopt;
  for(const auto& t:c.triangles)if(!t.a.finite()||!t.b.finite()||!t.c.finite())return std::nullopt;
  out.triangles.insert(out.triangles.end(),c.triangles.begin(),c.triangles.end());
  out.sourceError=std::max(out.sourceError,c.surfaceError);
 }
 return out;
}
}
