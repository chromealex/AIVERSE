#pragma once
#include "LumaWeaveSdfJobs.h"
namespace aiverse::render::hybrid {
struct SdfBounds { SdfPosition min,max; };
inline bool validSdfBounds(const SdfBounds& b){
 return std::isfinite(b.min.x)&&std::isfinite(b.min.y)&&std::isfinite(b.min.z)&&
 std::isfinite(b.max.x)&&std::isfinite(b.max.y)&&std::isfinite(b.max.z)&&
 b.min.x<=b.max.x&&b.min.y<=b.max.y&&b.min.z<=b.max.z;
}
// For truncated distance fields only: influence must cover the full truncation
// radius plus generation error. Untruncated fields require global invalidation.
inline bool sdfBrickAffected(const SdfBrickKey& key,const SdfGrid& grid,
 const SdfBounds& b,double influence){
 if(key.world!=grid.world)return false;
 if(!validSdfBounds(b)||!std::isfinite(influence)||influence<0||
 key.level>=16||!std::isfinite(grid.baseVoxel)||grid.baseVoxel<=0)return true;
 double span=std::ldexp(grid.baseVoxel,int(key.level))*8;
 double lo[3]={grid.origin.x+double(key.x)*span,grid.origin.y+double(key.y)*span,grid.origin.z+double(key.z)*span};
 double mn[3]={b.min.x,b.min.y,b.min.z},mx[3]={b.max.x,b.max.y,b.max.z};
 for(int i=0;i<3;++i)if(!std::isfinite(lo[i])||!std::isfinite(lo[i]+span))return true;
 for(int i=0;i<3;++i)if(lo[i]>mx[i]+influence||lo[i]+span<mn[i]-influence)return false;
 return true;
}
inline std::vector<SdfBrickKey> sdfDirtyBricks(const std::vector<SdfBrickKey>& tracked,
 const SdfGrid& grid,const SdfBounds& before,const SdfBounds& after,double influence){
 std::set<SdfBrickKey> dirty;
 for(const auto& key:tracked)
  if(sdfBrickAffected(key,grid,before,influence)||sdfBrickAffected(key,grid,after,influence))dirty.insert(key);
 return {dirty.begin(),dirty.end()};
}
// Caller must supply all desired and resident keys, and a monotonic revision.
// Remove stale data before issuing new jobs; missing data is unknown.
inline bool invalidateSdfBrick(const SdfBrickKey& key,uint64_t revision,double priority,
 SparseSdfWorld& world,SdfJobs& jobs){
 if(!revision)return false;
 const auto* old=world.find(key);
 if(old&&old->revision>=revision)return false;
 if(!jobs.request(key,revision,priority))return false;
 if(old&&!world.erase(key,revision))return false;
 return true;
}
}
