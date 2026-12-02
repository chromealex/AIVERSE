#pragma once
#include "LumaWeaveSparseSdf.h"
#include <algorithm>
#include <optional>
namespace aiverse::render::hybrid {
struct SdfPosition { double x{},y{},z{}; };
struct SdfGrid {
 uint64_t world{};
 SdfPosition origin{};
 double baseVoxel=1.0;
};
struct SdfCell { int64_t brick;uint32_t local; };
inline SdfCell splitSdfCell(int64_t i){
 int64_t b=i/8,r=i%8;
 if(r<0){--b;r+=8;}
 return {b,uint32_t(r)};
}
struct SdfSample { double interpolated{},safeStep{};uint32_t level{}; };
 // Conservative only for exact signed-distance samples with bounded error.
inline std::optional<SdfSample> sampleSdf(const SparseSdfWorld& world,const SdfGrid& grid,
 SdfPosition p,uint32_t level,double sampleError){
 if(!grid.world||level>=16||!std::isfinite(grid.baseVoxel)||grid.baseVoxel<=0||
 !std::isfinite(sampleError)||sampleError<0)return std::nullopt;
 const double v=std::ldexp(grid.baseVoxel,int(level));
 if(!std::isfinite(v))return std::nullopt;
 double q[3]={(p.x-grid.origin.x)/v-0.5,(p.y-grid.origin.y)/v-0.5,(p.z-grid.origin.z)/v-0.5};
 int64_t base[3];double f[3];
 for(int i=0;i<3;++i){
  if(!std::isfinite(q[i])||std::abs(q[i])>=4503599627370496.0)return std::nullopt;
  double a=std::floor(q[i]);base[i]=int64_t(a);f[i]=q[i]-a;
 }
 double value=0,lower=0;
 for(int z=0;z<2;++z)for(int y=0;y<2;++y)for(int x=0;x<2;++x){
  auto a=splitSdfCell(base[0]+x),b=splitSdfCell(base[1]+y),c=splitSdfCell(base[2]+z);
  auto* brick=world.find({grid.world,level,a.brick,b.brick,c.brick});
  if(!brick)return std::nullopt;
  double d=brick->distance[a.local+8*(b.local+8*c.local)];
  double w=(x?f[0]:1-f[0])*(y?f[1]:1-f[1])*(z?f[2]:1-f[2]);
  value+=d*w;
  double radius=v*std::hypot(double(x)-f[0],double(y)-f[1],double(z)-f[2]);
  lower=std::max(lower,std::abs(d)-radius-sampleError);
 }
 return SdfSample{value,lower,level};
}
}
