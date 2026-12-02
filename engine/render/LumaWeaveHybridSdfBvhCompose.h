#pragma once
#include "LumaWeaveHybridSdfBvhController.h"
namespace aiverse::render::hybrid {
// Null means certified empty geometry, not an unavailable source.
inline std::optional<double> nearestComposedSdf(const SdfBvh* a,const SdfBvh* b,
 SdfVec3 p,uint32_t visits,double radius){
 if(!p.finite()||!visits||!std::isfinite(radius)||radius<=0)return std::nullopt;
 double best=radius;
 for(auto* tree:{a,b})if(tree){auto d=tree->nearest(p,visits);if(!d)return std::nullopt;best=std::min(best,*d);}
 return best;
}
// Pack both trees under a synthetic root, preserving leaf ordering.
// Both exports must use the same origin and coordinate frame.
inline std::optional<SdfGpuBvhPacket> composeSdfGpuBvhs(const SdfGpuBvhPacket& a,
 const SdfGpuBvhPacket& b,uint64_t budget){
 if(!std::isfinite(a.coordinateError)||!std::isfinite(b.coordinateError)||
  a.coordinateError<0||b.coordinateError<0)return std::nullopt;
 const bool knownOrigin=a.originKnown&&b.originKnown;
 if(knownOrigin&&(!a.origin.finite()||!b.origin.finite()||
  a.origin.x!=b.origin.x||a.origin.y!=b.origin.y||a.origin.z!=b.origin.z))return std::nullopt;
 uint64_t nodes=uint64_t(a.nodes.size())+b.nodes.size()+1;
 uint64_t tris=uint64_t(a.triangles.size())+b.triangles.size();
 if(a.nodes.empty()||b.nodes.empty()||a.triangles.empty()||b.triangles.empty()||
 nodes>UINT32_MAX||tris>UINT32_MAX||nodes*sizeof(SdfGpuNode)>budget||
 tris*sizeof(SdfGpuTriangle)>budget-nodes*sizeof(SdfGpuNode))return std::nullopt;
 SdfGpuBvhPacket out;if(knownOrigin){out.origin=a.origin;out.originKnown=true;}out.nodes.reserve(size_t(nodes));out.triangles.reserve(size_t(tris));
 SdfGpuNode root{};
 for(int i=0;i<3;++i){root.lo[i]=std::min(a.nodes[0].lo[i],b.nodes[0].lo[i]);root.hi[i]=std::max(a.nodes[0].hi[i],b.nodes[0].hi[i]);}
 root.links[2]=1;root.links[3]=uint32_t(a.nodes.size()+1);out.nodes.push_back(root);
 for(const auto* p:{&a,&b}){
  uint32_t no=uint32_t(out.nodes.size()),to=uint32_t(out.triangles.size());
  for(auto n:p->nodes){
   if(n.links[1]){
    if(n.links[0]>=p->triangles.size()||n.links[1]>p->triangles.size()-n.links[0]||n.links[1]>8)return std::nullopt;
    n.links[0]+=to;
   }else{
    if(n.links[2]>=p->nodes.size()||n.links[3]>=p->nodes.size())return std::nullopt;
    n.links[2]+=no;n.links[3]+=no;
   }
   out.nodes.push_back(n);
  }
  out.triangles.insert(out.triangles.end(),p->triangles.begin(),p->triangles.end());
 }
 out.coordinateError=std::max(a.coordinateError,b.coordinateError);return out;
}
}
