#pragma once
#include "LumaWeaveHybridSdfTriangle.h"
#include <vector>
#include <cstdint>
namespace aiverse::render::hybrid {
enum class SdfSign {Outside,Inside,Surface,Unknown};
struct SdfSignedDistance {double distance{};SdfSign sign=SdfSign::Unknown;};
inline SdfSignedDistance classifySdf(SdfVec3 p,double unsignedDistance,
 const std::vector<SdfTriangle>& triangles,bool certifiedClosedOriented,
 uint64_t triangleLimit,double surfaceEpsilon=1e-8){
 if(!p.finite()||!std::isfinite(unsignedDistance)||unsignedDistance<0||
 !std::isfinite(surfaceEpsilon)||surfaceEpsilon<0)return {0,SdfSign::Unknown};
 if(unsignedDistance<=surfaceEpsilon)return {0,SdfSign::Surface};
 if(!certifiedClosedOriented||triangles.empty()||triangles.size()>triangleLimit)
  return {unsignedDistance,SdfSign::Unknown};
 double sum=0,correction=0;
 for(const auto& t:triangles){
  auto a=t.a-p,b=t.b-p,c=t.c-p;
  double la=std::sqrt(sdfDot(a,a)),lb=std::sqrt(sdfDot(b,b)),lc=std::sqrt(sdfDot(c,c));
  if(!(la>0&&lb>0&&lc>0)||!std::isfinite(la)||!std::isfinite(lb)||!std::isfinite(lc))
   return {unsignedDistance,SdfSign::Unknown};
  a=a*(1/la);b=b*(1/lb);c=c*(1/lc);
  double numerator=sdfDot(a,sdfCross(b,c));
  double denominator=1+sdfDot(a,b)+sdfDot(b,c)+sdfDot(c,a);
  if(!std::isfinite(numerator)||!std::isfinite(denominator)||(numerator==0&&denominator==0))
   return {unsignedDistance,SdfSign::Unknown};
  double angle=2*std::atan2(numerator,denominator);
  double y=angle-correction,next=sum+y;correction=(next-sum)-y;sum=next;
 }
 constexpr double fourPi=12.56637061435917295385;
 double winding=std::abs(sum/fourPi);
 if(winding<0.1)return {unsignedDistance,SdfSign::Outside};
 if(std::abs(winding-1)<0.1)return {-unsignedDistance,SdfSign::Inside};
 return {unsignedDistance,SdfSign::Unknown};
}
}
