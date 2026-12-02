#pragma once
#include "LumaWeaveHybridSdfHeightPyramid.h"
#include "LumaWeaveHybridSdfGeometryChanges.h"
namespace aiverse::render::hybrid {
// Both snapshots must describe the same regional grid. Caller guarantees
// all changed vertices are included, and publishes only on the owner thread.
inline bool applySdfTerrainEdit(SdfHeightPyramid& pyramid,SdfGeometryChanges& journal,
 uint64_t world,uint64_t region,uint64_t tile,uint64_t generation,
 uint32_t nx,uint32_t nz,double x,double z,double step,
 const std::vector<double>& before,const std::vector<double>& after,
 uint32_t x0,uint32_t z0,uint32_t x1,uint32_t z1,uint64_t workBudget){
 if(!generation||nx<2||nz<2||before.size()!=uint64_t(nx)*nz||after.size()!=before.size()||
 x0>x1||z0>z1||x1>=nx||z1>=nz||!std::isfinite(step)||step<=0)return false;
 uint32_t a=x0?x0-1:0,b=z0?z0-1:0,c=x1<nx-1?x1+1:x1,d=z1<nz-1?z1+1:z1;
 auto bounds=[&](const std::vector<double>& h){
  SdfDirtyRegion r{world,region,{x+a*step,INFINITY,z+b*step},{x+c*step,-INFINITY,z+d*step}};
  for(uint32_t j=b;j<=d;++j)for(uint32_t i=a;i<=c;++i){
   double v=h[size_t(j)*nx+i];if(!std::isfinite(v))return SdfDirtyRegion{world,region,{NAN,0,0},{}};
   r.lo.y=std::min(r.lo.y,v);r.hi.y=std::max(r.hi.y,v);
  }
  return r;
 };
 auto old=bounds(before),next=bounds(after);
 if(!old.valid()||!next.valid())return false;
 // Invalidate first: even if the update is deferred, stale pages cannot
 // be considered current. Caller must suppress generation until success.
 if(!journal.record({tile,generation,SdfGeometryChangeKind::Deformation,old,next}))return false;
 return pyramid.update(after,x0,z0,x1,z1,workBudget);
}
}
