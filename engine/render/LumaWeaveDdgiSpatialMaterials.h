#pragma once
#include "LumaWeaveDdgiRadiance.h"
#include <array>
#include <vector>
#include <cmath>
#include <algorithm>
#include <limits>
namespace aiverse::render::hybrid {
struct alignas(16) DdgiSpatialSurface {
 float positionRadius[4]{}; // grid-local position and support radius
 float normal[4]{}; // unit normal, confidence
 DdgiSurfaceLighting lighting{};
};
static_assert(sizeof(DdgiSpatialSurface)==80);
// Immutable snapshot for one grid and geometry/lighting revision.
// Reference nearest oriented surfel provider; no visibility inference.
class DdgiSpatialMaterials {
 uint64_t grid_{},geometry_{},lighting_{};
 std::vector<DdgiSpatialSurface> surfaces_;
public:
 bool publish(uint64_t grid,uint64_t geometry,uint64_t lighting,const std::vector<DdgiSpatialSurface>& source,uint64_t budget){
  if(!grid||!geometry||!lighting||source.size()>budget/sizeof(DdgiSpatialSurface)||source.size()>UINT32_MAX)return false;
  if(grid==grid_&&(geometry<geometry_||(geometry==geometry_&&lighting<lighting_)))return false;
  for(auto& s:source){
   for(auto p:{s.positionRadius,s.normal,s.lighting.albedo,s.lighting.direct,s.lighting.emissive})
    for(int i=0;i<4;++i)if(!std::isfinite(p[i]))return false;
   double len=0;for(int i=0;i<3;++i)len+=double(s.normal[i])*s.normal[i];
   if(s.positionRadius[3]<=0||std::abs(len-1)>0.01||s.normal[3]<0||s.normal[3]>1||s.lighting.albedo[3]<0||s.lighting.albedo[3]>1)return false;
   for(int i=0;i<3;++i)if(s.lighting.albedo[i]<0||s.lighting.albedo[i]>1||s.lighting.direct[i]<0||s.lighting.emissive[i]<0)return false;
  }
  auto next=source;surfaces_.swap(next);grid_=grid;geometry_=geometry;lighting_=lighting;return true;
 }
 DdgiSurfaceLighting sample(uint64_t grid,uint64_t geometry,uint64_t lighting,
 const std::array<double,3>& p,const std::array<double,3>& n,double minFacing,uint64_t maxCandidates)const{
  DdgiSurfaceLighting result{};
  if(grid!=grid_||geometry!=geometry_||lighting!=lighting_||!grid||surfaces_.size()>maxCandidates||
     !std::isfinite(minFacing)||minFacing<0||minFacing>=1)return result;
  double len=0;for(int i=0;i<3;++i){if(!std::isfinite(p[i])||!std::isfinite(n[i]))return result;len+=n[i]*n[i];}
  if(std::abs(len-1)>0.01)return result;
  double best=0;
  for(auto& s:surfaces_){
   double d2=0,facing=0;for(int i=0;i<3;++i){double d=p[i]-s.positionRadius[i];d2+=d*d;facing+=n[i]*s.normal[i];}
   double r=s.positionRadius[3];if(d2>=r*r||facing<=minFacing)continue;
   double score=(1-std::sqrt(d2)/r)*std::clamp((facing-minFacing)/(1-minFacing),0.0,1.0)*s.normal[3]*s.lighting.albedo[3];
   if(score>best){best=score;result=s.lighting;result.albedo[3]=float(score);}
  }
  return result;
 }
 const std::vector<DdgiSpatialSurface>& surfaces()const{return surfaces_;}
};
}
