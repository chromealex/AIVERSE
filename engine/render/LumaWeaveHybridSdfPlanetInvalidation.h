#pragma once
#include "LumaWeaveHybridSdfPlanetRegions.h"
#include "LumaWeaveHybridSdfGeometryChanges.h"
namespace aiverse::render::hybrid {
struct SdfPlanetResidentRegion {
 SdfPlanetRegion address;
 uint64_t world{};
 SdfPlanetFrame frame;
 SdfVec3 worldLo,worldHi; // certified coverage including ghost samples
};
inline bool invalidateSdfPlanetEdit(uint64_t planet,uint64_t tile,uint64_t generation,
 SdfVec3 lo,SdfVec3 hi,double influence,
 const std::vector<SdfPlanetResidentRegion>& regions,SdfGeometryChanges& journal){
 SdfDirtyRegion edit{0,0,lo,hi};
 if(!planet||!generation||!edit.valid()||!std::isfinite(influence)||influence<0)
  return journal.record({tile,generation,SdfGeometryChangeKind::Deformation,std::nullopt,std::nullopt});
 auto margin=SdfVec3{influence,influence,influence};
 lo=lo-margin;hi=hi+margin;
 if(!lo.finite()||!hi.finite())return journal.record({tile,generation,SdfGeometryChangeKind::Deformation,std::nullopt,std::nullopt});
 for(const auto& r:regions){
  if(r.address.planet!=planet)continue;
  SdfDirtyRegion coverage{r.world,r.address.regionId(),r.worldLo,r.worldHi};
  if(!r.address.valid()||!coverage.valid())return journal.record({tile,generation,SdfGeometryChangeKind::Deformation,std::nullopt,std::nullopt});
  if(lo.x>r.worldHi.x||hi.x<r.worldLo.x||lo.y>r.worldHi.y||hi.y<r.worldLo.y||lo.z>r.worldHi.z||hi.z<r.worldLo.z)continue;
  SdfDirtyRegion local{r.world,r.address.regionId(),{INFINITY,INFINITY,INFINITY},{-INFINITY,-INFINITY,-INFINITY}};
  for(unsigned i=0;i<8;++i){
   auto p=r.frame.local({i&1?hi.x:lo.x,i&2?hi.y:lo.y,i&4?hi.z:lo.z});
   if(!p.finite())return journal.record({tile,generation,SdfGeometryChangeKind::Deformation,std::nullopt,std::nullopt});
   local.lo={std::min(local.lo.x,p.x),std::min(local.lo.y,p.y),std::min(local.lo.z,p.z)};
   local.hi={std::max(local.hi.x,p.x),std::max(local.hi.y,p.y),std::max(local.hi.z,p.z)};
  }
  if(!journal.record({tile,generation,SdfGeometryChangeKind::Deformation,local,local}))return false;
 }
 return true;
}
}

