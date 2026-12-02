#pragma once
#include "LumaWeaveHybridSdfTriangle.h"
#include <optional>
namespace aiverse::render::hybrid {
struct SdfPlanetRadiusSample {double radius{},error{};};
struct SdfPlanetDistanceBounds {double lower{},upper{};};
// Sample returns radial surface radius for a unit direction. The caller
// certifies complete spherical coverage and global angular Lipschitz bound
// (metres/radian), plus minimum radius of the actual surface.
template<class Sample>
std::optional<SdfPlanetDistanceBounds> sdfPlanetTerrainDistance(
 SdfVec3 p,SdfVec3 center,double minimumRadius,double angularSlope,
 double numericError,Sample sample){
 if(!p.finite()||!center.finite()||!std::isfinite(minimumRadius)||minimumRadius<=0||
 !std::isfinite(angularSlope)||angularSlope<0||!std::isfinite(numericError)||numericError<0)return std::nullopt;
 auto v=p-center;double r=std::hypot(v.x,v.y,v.z);
 if(!std::isfinite(r)||r<=0)return std::nullopt;
 auto h=sample(v*(1.0/r));
 if(!h||!std::isfinite(h->radius)||h->radius<=0||!std::isfinite(h->error)||h->error<0)return std::nullopt;
 double gap=std::abs(r-h->radius);
 // For any surface point q, angle(p,q) <= pi/2 * chord(unit p,unit q),
 // and chord <= |p-q|/sqrt(r*|q|). Radial difference <= |p-q|.
 double scale=1+1.57079632679489661923*(angularSlope/std::sqrt(r)/std::sqrt(minimumRadius));
 double error=h->error+numericError,upper=gap+error;
 if(!std::isfinite(scale)||!std::isfinite(upper))return std::nullopt;
 return SdfPlanetDistanceBounds{std::max(0.0,gap-error)/scale,upper};
}
}
