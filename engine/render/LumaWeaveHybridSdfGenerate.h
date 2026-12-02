#pragma once
#include "LumaWeaveHybridSdfBvh.h"
#include "LumaWeaveHybridSdfBrickPool.h"
#include <vector>
namespace aiverse::render::hybrid {
struct SdfGeneratedBrick {
 std::vector<float> samples;
 float scale{},error{};
};
// Unsigned surface distance is deliberately used for mixed/open geometry.
// BVH must contain every relevant surface, not merely triangles inside brick.
inline std::optional<SdfGeneratedBrick> generateSdfBrick(const SdfGrid& grid,
 const SdfBrickKey& key,const SdfBvh& bvh,uint32_t visitLimit,
 uint64_t sampleBudget,double sourceError,double maxDistanceMeters=std::numeric_limits<double>::infinity()){
 if(!(maxDistanceMeters>0)||!grid.valid()||key.level>=grid.levels||!visitLimit||
 !std::isfinite(sourceError)||sourceError<0)return std::nullopt;
 uint32_t n=grid.brickCells+3;uint64_t count=uint64_t(n)*n*n;
 if(count>sampleBudget)return std::nullopt;
 double voxel=std::ldexp(grid.voxelMeters,int(key.level));
 double span=voxel*grid.brickCells;
 SdfVec3 origin{grid.origin[0]+double(key.x)*span,grid.origin[1]+double(key.y)*span,grid.origin[2]+double(key.z)*span};
 if(!origin.finite()||!std::isfinite(voxel)||voxel<=0)return std::nullopt;
 SdfGeneratedBrick out;out.samples.reserve(size_t(count));
 double maxDistance=0,rounding=0;
 for(uint32_t z=0;z<n;++z)for(uint32_t y=0;y<n;++y)for(uint32_t x=0;x<n;++x){
  SdfVec3 p=origin+SdfVec3{(double(x)-1)*voxel,(double(y)-1)*voxel,(double(z)-1)*voxel};
  auto d=bvh.nearest(p,visitLimit);
  if(!d||!std::isfinite(*d)||*d<0||*d>std::numeric_limits<float>::max())return std::nullopt;
  double clipped=std::min(*d,maxDistanceMeters);
  float f=float(clipped);out.samples.push_back(f);
  maxDistance=std::max(maxDistance,double(f));rounding=std::max(rounding,std::abs(double(f)-clipped));
 }
 // Lipschitz bound for trilinear reconstruction, plus caller-supplied
 // geometry and numeric error. Quantization error is added by pool.publish.
 double error=sourceError+rounding+std::sqrt(3.0)*voxel;
 double scale=std::max(maxDistance/32760.0,double(std::numeric_limits<float>::min()));
 if(!std::isfinite(error)||error>std::numeric_limits<float>::max()||scale>std::numeric_limits<float>::max())return std::nullopt;
 out.error=std::nextafter(float(error),std::numeric_limits<float>::infinity());
 out.scale=std::nextafter(float(scale),std::numeric_limits<float>::infinity());
 if(!std::isfinite(out.error)||!std::isfinite(out.scale))return std::nullopt;
 return out;
}
inline bool generateAndPublishSdfBrick(SdfBrickPool& pool,const SdfGrid& grid,
 const SdfBrickKey& key,uint64_t revision,const SdfBvh& bvh,uint32_t visits,
 uint64_t sampleBudget,double sourceError,double maxDistanceMeters=std::numeric_limits<double>::infinity()){
 auto brick=generateSdfBrick(grid,key,bvh,visits,sampleBudget,sourceError,maxDistanceMeters);
 if(!brick||brick->samples.size()!=pool.samplesPerBrick())return false;
 auto h=pool.reserve(key,revision);if(!h)return false;
 if(!pool.publish(*h,brick->samples.data(),brick->samples.size(),brick->scale,brick->error)){
  pool.release(*h);return false;
 }
 return true;
}
}
