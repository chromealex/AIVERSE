#pragma once
#include "LumaWeaveHybridSdfVolumetricTrace.h"
namespace aiverse::render::hybrid {
struct SdfSurfaceBracket {double lo,hi;bool converged;};
// Callback returns signed interval of the same continuous field throughout
// the bracket. Opposite certified signs establish a zero by continuity.
template<class Sample>
std::optional<SdfSurfaceBracket> refineSdfSurface(double lo,double hi,double tolerance,uint32_t budget,Sample sample){
 if(!std::isfinite(lo)||!std::isfinite(hi)||lo>=hi||!std::isfinite(hi-lo)||
 !std::isfinite(tolerance)||tolerance<=0)return std::nullopt;
 auto sign=[](const std::optional<SdfSignedInterval>& v){
  return !v||!v->valid()?0:v->lo>0?1:v->hi<0?-1:0;
 };
 int a=sign(sample(lo)),b=sign(sample(hi));
 if(!a||!b||a==b)return std::nullopt;
 for(uint32_t i=0;i<budget&&hi-lo>tolerance;++i){
  double mid=lo+(hi-lo)*0.5;
  if(!(mid>lo&&mid<hi))break;
  int m=sign(sample(mid));
  if(!m)break;
  if(m==a)lo=mid;else hi=mid;
 }
 return SdfSurfaceBracket{lo,hi,hi-lo<=tolerance};
}
struct SdfSurfaceNormal {SdfVec3 direction;double relativeError;};
// Central difference of interval midpoints. Error bounds the uncertainty
// of the sampled finite difference, not the analytic derivative.
template<class Sample>
std::optional<SdfSurfaceNormal> estimateSdfSurfaceNormal(SdfVec3 p,double h,double maxRelativeError,Sample sample){
 if(!p.finite()||!std::isfinite(h)||h<=0||!std::isfinite(maxRelativeError)||maxRelativeError<0||maxRelativeError>=1)return std::nullopt;
 double g[3]{},e[3]{};
 SdfVec3 axes[]={{h,0,0},{0,h,0},{0,0,h}};
 for(unsigned i=0;i<3;++i){
  auto a=sample(p+axes[i]),b=sample(p-axes[i]);
  if(!a||!b||!a->valid()||!b->valid())return std::nullopt;
  double lo=a->lo-b->hi,hi=a->hi-b->lo;
  g[i]=lo*0.5+hi*0.5;e[i]=hi*0.5-lo*0.5;
 }
 double len=std::hypot(g[0],g[1],g[2]),err=std::hypot(e[0],e[1],e[2]);
 if(!std::isfinite(len)||len<=0||!std::isfinite(err)||err/len>maxRelativeError)return std::nullopt;
 return SdfSurfaceNormal{{g[0]/len,g[1]/len,g[2]/len},err/len};
}
}
