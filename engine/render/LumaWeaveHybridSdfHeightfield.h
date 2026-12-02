#pragma once
#include "LumaWeaveHybridSdfTriangle.h"
#include <optional>
#include <vector>
namespace aiverse::render::hybrid {
// Bilinear heightfield in region-local metres, Y up. Bounds apply to
// this patch only, not missing neighbouring terrain or caves.
class SdfHeightfield {
 uint32_t nx_{},nz_{};
 double x_{},z_{},step_{},slope_{};
 std::vector<double> heights_;
public:
 bool configure(uint32_t nx,uint32_t nz,double x,double z,double step,
 const std::vector<double>& heights,uint64_t budget){
  uint64_t count=uint64_t(nx)*nz;
  if(nx<2||nz<2||count!=heights.size()||count>budget/sizeof(double)||
   !std::isfinite(x)||!std::isfinite(z)||!std::isfinite(step)||step<=0||
   !std::isfinite(x+(nx-1)*step)||!std::isfinite(z+(nz-1)*step))return false;
  double sx=0,sz=0;
  for(uint32_t j=0;j<nz;++j)for(uint32_t i=0;i<nx;++i){
   size_t k=size_t(j)*nx+i;double h=heights[k];if(!std::isfinite(h))return false;
   if(i)sx=std::max(sx,std::abs(h-heights[k-1])/step);
   if(j)sz=std::max(sz,std::abs(h-heights[k-nx])/step);
  }
  double slope=std::hypot(sx,sz);if(!std::isfinite(slope))return false;
  heights_=heights;nx_=nx;nz_=nz;x_=x;z_=z;step_=step;slope_=slope;return true;
 }
 // Returns lower/upper unsigned distance bounds for the bilinear surface.
 // Caller subtracts conservative arithmetic/source error from lower bound.
 struct Bounds {double lower,upper;};
 std::optional<Bounds> distance(SdfVec3 p)const{
  if(heights_.empty()||!p.finite())return std::nullopt;
  double u=(p.x-x_)/step_,v=(p.z-z_)/step_;
  if(!std::isfinite(u)||!std::isfinite(v)||u<0||v<0||u>nx_-1||v>nz_-1)return std::nullopt;
  auto i=std::min(uint32_t(u),nx_-2),j=std::min(uint32_t(v),nz_-2);
  double a=u-i,b=v-j;size_t k=size_t(j)*nx_+i;
  double h=(1-b)*((1-a)*heights_[k]+a*heights_[k+1])+b*((1-a)*heights_[k+nx_]+a*heights_[k+nx_+1]);
  double d=std::abs(p.y-h);if(!std::isfinite(d))return std::nullopt;
  return Bounds{d/std::hypot(1.0,slope_),d};
 }
};
}
