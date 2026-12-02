#pragma once
#include "LumaWeaveHybridSdfClusterProvider.h"
namespace aiverse::render::hybrid {
struct SdfClusterNode {SdfClusterProxy proxy;std::vector<uint32_t> children;};
struct SdfClusterCut {std::vector<uint32_t> indices;uint64_t triangles{};double error{};};
// Trusted hierarchy: roots cover the region, children partition parent
// coverage. Reject repeated nodes/cycles rather than silently dropping them.
inline std::optional<SdfClusterCut> selectSdfClusterCut(
 const std::vector<SdfClusterNode>& nodes,const std::vector<uint32_t>& roots,
 uint64_t world,uint64_t region,double voxel,double errorFraction,
 uint64_t triangleBudget,uint32_t visitBudget){
 double maxError=voxel*errorFraction;
 if(!(voxel>0)||!(errorFraction>0)||!std::isfinite(maxError)||!visitBudget||
 nodes.size()>UINT32_MAX||roots.size()>visitBudget)return std::nullopt;
 SdfClusterCut out;std::vector<uint8_t> seen(nodes.size());
 std::vector<uint32_t> stack(roots.rbegin(),roots.rend());uint32_t visits=0;
 while(!stack.empty()){
  if(visits++>=visitBudget)return std::nullopt;
  auto i=stack.back();stack.pop_back();
  if(i>=nodes.size()||seen[i])return std::nullopt;seen[i]=1;
  const auto& n=nodes[i];const auto& p=n.proxy;
  if(p.bounds.world!=world||p.bounds.region!=region||!p.bounds.valid()||!p.id||!p.revision)return std::nullopt;
  bool usable=p.resident&&p.completeCoverage&&std::isfinite(p.surfaceError)&&
   p.surfaceError>=0&&p.surfaceError<=maxError&&!p.triangles.empty();
  if(usable&&p.triangles.size()<=triangleBudget-out.triangles){
   out.indices.push_back(i);out.triangles+=p.triangles.size();out.error=std::max(out.error,p.surfaceError);continue;
  }
  if(n.children.empty()||stack.size()+n.children.size()>visitBudget-visits)return std::nullopt;
  stack.insert(stack.end(),n.children.rbegin(),n.children.rend());
 }
 return out;
}
}
