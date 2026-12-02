#pragma once
#include "StrataBuilder.h"
#include "LumaWeaveHybridSdfClusterProvider.h"
#include <cstring>
namespace aiverse::render::hybrid {
// Transform maps source vertices to region-local metres. Certificate callback
// returns a conservative two-sided error in metres, not raster geometricError.
// CPU index payload must be retained or restored by the archive owner.
template<class Transform,class Certificate,class ReadIndices>
std::optional<SdfClusterGeometry> collectNativeStrataSdf(
 const strata::Asset& asset,const strata::BuildInput& source,
 uint64_t triangleBudget,uint32_t visitBudget,double maxError,
 Transform transform,Certificate certificate,ReadIndices readIndices){
 if(!source.positions||source.positionStride<12||source.positionStride%4||
 !source.vertexCount||source.vertexCount>SIZE_MAX/source.positionStride||
 asset.nodes.size()>visitBudget||
 !strata::validate(asset.nodes,asset.roots)||!std::isfinite(maxError)||maxError<0)return std::nullopt;
 SdfClusterGeometry out;
 std::vector<uint32_t> stack(asset.roots.rbegin(),asset.roots.rend());
 while(!stack.empty()){
  auto id=stack.back();stack.pop_back();const auto& n=asset.nodes[id];
  auto error=certificate(id);
  bool usable=error&&std::isfinite(*error)&&*error>=0&&*error<=maxError&&n.resident&&
   n.firstIndex<=asset.logicalIndexCount()&&n.indexCount<=asset.logicalIndexCount()-n.firstIndex&&
   n.indexCount/3<=triangleBudget-out.triangles.size();
  if(!usable){
   if(!n.childCount)return std::nullopt;
   for(uint32_t k=n.childCount;k>0;--k)stack.push_back(n.firstChild+k-1);
   continue;
  }
  std::vector<uint32_t> indices;
  if(!readIndices(id,n,indices)||indices.size()!=n.indexCount)return std::nullopt;
  for(uint32_t j=0;j<n.indexCount;j+=3){
   SdfVec3 p[3];
   for(unsigned k=0;k<3;++k){
    auto v=indices[j+k];if(v>=source.vertexCount)return std::nullopt;
    float xyz[3];std::memcpy(xyz,reinterpret_cast<const char*>(source.positions)+size_t(v)*source.positionStride,12);
    p[k]=transform(SdfVec3{xyz[0],xyz[1],xyz[2]});if(!p[k].finite())return std::nullopt;
   }
   out.triangles.push_back({p[0],p[1],p[2]});
  }
  out.sourceError=std::max(out.sourceError,*error);
 }
 return out;
}
template<class Transform,class Certificate>
std::optional<SdfClusterGeometry> collectNativeStrataSdf(
 const strata::Asset& asset,const strata::BuildInput& source,
 uint64_t triangleBudget,uint32_t visitBudget,double maxError,
 Transform transform,Certificate certificate){
 return collectNativeStrataSdf(asset,source,triangleBudget,visitBudget,maxError,transform,certificate,
 [&](uint32_t,const strata::ClusterNode& n,std::vector<uint32_t>& out){
  if(n.firstIndex>asset.indices.size()||n.indexCount>asset.indices.size()-n.firstIndex)return false;
  out.assign(asset.indices.begin()+n.firstIndex,asset.indices.begin()+n.firstIndex+n.indexCount);return true;
 });
}
}
