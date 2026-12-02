#pragma once
#include "LumaWeaveHybridSdfCubeSphere.h"
namespace aiverse::render::hybrid {
struct alignas(16) SdfPlanetPrecisionParams {
 float radial[4]; // unit radial axis xyz in local frame, anchor radius
 float offset[4]; // anchor radius minus base radius, error allowance
};
static_assert(sizeof(SdfPlanetPrecisionParams)==32);
inline std::optional<SdfPlanetPrecisionParams> makeSdfPlanetPrecision(
 double anchorRadius,double baseRadius,double error){
 if(!std::isfinite(anchorRadius)||anchorRadius<=0||!std::isfinite(baseRadius)||baseRadius<=0||
 !std::isfinite(error)||error<0)return std::nullopt;
 SdfPlanetPrecisionParams p{{0,1,0,float(anchorRadius)},{float(anchorRadius-baseRadius),float(error),0,0}};
 if(!std::isfinite(p.radial[3])||p.radial[3]<=0||!std::isfinite(p.offset[0])||!std::isfinite(p.offset[1]))return std::nullopt;
 return p;
}
// Rationalized radial difference, avoiding subtraction of large radii.
// Frame origin must be center + radialUp * anchorRadius.
inline constexpr char sdfPlanetPrecisionMath[]=R"S(
float regionalRadialOffset(vec3 p,vec4 radial,vec4 offset){
 float R=radial.w;
 vec3 q=p/R;
 float a=dot(radial.xyz,q);
 float b=dot(q,q);
 return offset.x+(2.0*dot(radial.xyz,p)+dot(p,q))/(sqrt(max(0.0,1.0+2.0*a+b))+1.0);
}
)S";
}
