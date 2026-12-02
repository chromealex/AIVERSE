#pragma once
#include "LumaWeaveDdgiVolume.h"
namespace aiverse::render::hybrid {
struct DdgiScrollPlan {
 std::array<int64_t,3> delta{};
 std::vector<uint32_t> previous; // UINT32_MAX means newly exposed probe
 uint32_t reused{},fresh{};
};
inline bool planDdgiScroll(const DdgiVolumeDesc& old,const DdgiVolumeDesc& next,uint64_t budget,DdgiScrollPlan& out){
 if(!old.grid||old.grid!=next.grid||old.volume!=next.volume||old.cascade!=next.cascade||
 old.dimensions!=next.dimensions||old.spacing!=next.spacing||!std::isfinite(old.spacing)||old.spacing<=0)return false;
 DdgiScrollPlan p;uint64_t count=1;
 for(int a=0;a<3;++a){
  auto n=old.dimensions[a];if(!n||count>UINT32_MAX/n)return false;count*=n;
  double d=(next.origin[a]-old.origin[a])/old.spacing;
  if(!std::isfinite(d)||std::abs(d)>4503599627370496.0)return false;
  double rounded=std::round(d);if(std::abs(d-rounded)>1e-6)return false;
  p.delta[a]=int64_t(rounded);
 }
 if(count>budget/sizeof(uint32_t)||count>SIZE_MAX/sizeof(uint32_t))return false;
 p.previous.resize(size_t(count),UINT32_MAX);
 auto nx=old.dimensions[0],ny=old.dimensions[1],nz=old.dimensions[2];
 for(uint64_t i=0;i<count;++i){
  int64_t x=int64_t(i%nx)+p.delta[0],y=int64_t((i/nx)%ny)+p.delta[1],z=int64_t(i/nx/ny)+p.delta[2];
  if(x<0||y<0||z<0||x>=nx||y>=ny||z>=nz){++p.fresh;continue;}
  p.previous[size_t(i)]=uint32_t(uint64_t(x)+uint64_t(nx)*(uint64_t(y)+uint64_t(ny)*uint64_t(z)));++p.reused;
 }
 out=std::move(p);return true;
}
}
