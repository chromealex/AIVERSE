#pragma once
#include "LumaWeaveDdgiSpatialMaterials.h"
namespace aiverse::render::hybrid {
enum class DdgiLightKind {Point,Spot,Sphere,Tube,Directional};
struct DdgiSpatialLight {
 DdgiLightKind kind{};
 std::array<double,3> position{},direction{},color{};
 double intensity{},range{},radius{},halfLength{},cosInner{1},cosOuter{0};
};
inline double ddgiDot(const std::array<double,3>& a,const std::array<double,3>& b){
 return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];
}
// Visibility callback returns [0,1] or negative for unknown. Direction points toward light.
template<class Visibility>
bool evaluateDdgiDirect(const std::array<double,3>& p,const std::array<double,3>& n,
 const std::vector<DdgiSpatialLight>& lights,double directionalRange,uint64_t maxSamples,
 Visibility&& visibility,std::array<float,3>& out){
 if(!std::isfinite(directionalRange)||directionalRange<=0||std::abs(ddgiDot(n,n)-1)>0.01)return false;
 for(int k=0;k<3;++k)if(!std::isfinite(p[k])||!std::isfinite(n[k]))return false;
 std::array<double,3> sum{};uint64_t used=0;
 for(auto& l:lights){
  for(double x:{l.intensity,l.range,l.radius,l.halfLength,l.cosInner,l.cosOuter})if(!std::isfinite(x))return false;
  for(int k=0;k<3;++k)if(!std::isfinite(l.position[k])||!std::isfinite(l.direction[k])||!std::isfinite(l.color[k])||l.color[k]<0)return false;
  if(l.intensity<0||l.radius<0||l.halfLength<0)return false;
  bool directional=l.kind==DdgiLightKind::Directional;
  if(!directional&&l.range<=0)return false;
  if((directional||l.kind==DdgiLightKind::Spot||l.kind==DdgiLightKind::Tube)&&std::abs(ddgiDot(l.direction,l.direction)-1)>0.01)return false;
  if(l.kind==DdgiLightKind::Spot&&(l.cosOuter< -1||l.cosInner>1||l.cosInner<=l.cosOuter))return false;
  unsigned samples=l.kind==DdgiLightKind::Tube?3:1;
  if(samples>maxSamples-used)return false;used+=samples;
  for(unsigned j=0;j<samples;++j){
   std::array<double,3> dir{};
   for(int k=0;k<3;++k)dir[k]=directional?-l.direction[k]:l.position[k]-p[k]+(samples==3?(double(j)-1)*l.halfLength*l.direction[k]:0);
   double distance=std::sqrt(ddgiDot(dir,dir));
   if(!std::isfinite(distance)||distance<1e-8)continue;
   for(auto& x:dir)x/=distance;
   double cosine=std::max(0.0,ddgiDot(n,dir));if(cosine==0)continue;
   double attenuation=1;
   if(directional)distance=directionalRange;
   else{
    if(distance>=l.range)continue;
    double t=distance/l.range,falloff=1-t*t;attenuation=falloff*falloff/std::max(distance*distance,std::max(l.radius*l.radius,1e-4));
    if(l.kind==DdgiLightKind::Spot){
     double a=std::clamp((-ddgiDot(dir,l.direction)-l.cosOuter)/(l.cosInner-l.cosOuter),0.0,1.0);
     attenuation*=a*a*(3-2*a);
    }
   }
   if(attenuation<=0)continue;
   double vis=visibility(p,n,dir,distance);if(!std::isfinite(vis)||vis<0||vis>1)return false;
   for(int k=0;k<3;++k)sum[k]+=l.color[k]*l.intensity*attenuation*cosine*vis/samples;
  }
 }
 std::array<float,3> next{};for(int k=0;k<3;++k){if(!std::isfinite(sum[k])||sum[k]>65504)return false;next[k]=float(sum[k]);}
 out=next;return true;
}
}
