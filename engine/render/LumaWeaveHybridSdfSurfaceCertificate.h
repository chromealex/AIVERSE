#pragma once
#include "LumaWeaveHybridSdfBvh.h"
namespace aiverse::render::hybrid {
struct SdfSurfaceCertificate {double upperBound{};uint64_t samples{};};
// For each subtriangle, distance at one vertex plus maximum edge length
// bounds the distance everywhere on that subtriangle by 1-Lipschitz continuity.
// numericError must conservatively bound coordinate and distance arithmetic.
inline std::optional<SdfSurfaceCertificate> certifySdfSurface(
 const std::vector<SdfTriangle>& original,const SdfBvh& originalBvh,
 const std::vector<SdfTriangle>& proxy,const SdfBvh& proxyBvh,
 double tolerance,double numericError,uint64_t sampleBudget,uint32_t visits,uint32_t maxDepth=12){
 if(original.empty()||proxy.empty()||!std::isfinite(tolerance)||tolerance<0||
 !std::isfinite(numericError)||numericError<0||!visits||maxDepth>20)return std::nullopt;
 SdfSurfaceCertificate result{};
 struct Work {SdfTriangle t;uint32_t depth;};
 auto direction=[&](const std::vector<SdfTriangle>& source,const SdfBvh& target){
  for(const auto& t:source){
   std::vector<Work> stack{{t,0}};
   while(!stack.empty()){
    if(result.samples>=sampleBudget)return false;
    auto w=stack.back();stack.pop_back();++result.samples;
    auto a=w.t.a,b=w.t.b,c=w.t.c;
    if(!a.finite()||!b.finite()||!c.finite())return false;
    auto d=target.nearest(a,visits);if(!d)return false;
    auto length=[](SdfVec3 v){return std::sqrt(sdfDot(v,v));};
    double bound=*d+std::max(length(b-a),length(c-a))+numericError;
    if(!std::isfinite(bound))return false;
    if(bound<=tolerance){result.upperBound=std::max(result.upperBound,bound);continue;}
    if(*d-numericError>tolerance||w.depth>=maxDepth)return false;
    auto ab=a+(b-a)*0.5,bc=b+(c-b)*0.5,ca=c+(a-c)*0.5;
    auto depth=w.depth+1;
    stack.push_back({{a,ab,ca},depth});stack.push_back({{ab,b,bc},depth});
    stack.push_back({{ca,bc,c},depth});stack.push_back({{ab,bc,ca},depth});
   }
  }
  return true;
 };
 if(!direction(original,proxyBvh)||!direction(proxy,originalBvh))return std::nullopt;
 return result;
}
}
