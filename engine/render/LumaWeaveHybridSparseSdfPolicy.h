#pragma once
#include <cstdint>
#include <cmath>
#include <limits>
#include <optional>
namespace aiverse::render::hybrid {
struct SdfBrickKey {
 uint64_t world{},region{};
 int64_t x{},y{},z{};
 uint32_t level{};
 bool operator==(const SdfBrickKey& b)const{
  return world==b.world&&region==b.region&&x==b.x&&y==b.y&&z==b.z&&level==b.level;
 }
};
struct SdfGrid {
 double origin[3]{};
 double voxelMeters=0.25;
 uint32_t brickCells=8,levels=6;
 // Region coordinates are expressed in an orthonormal metric frame supplied
 // by the world host; planetary regions need not share a global up axis.
 bool valid()const{
  return std::isfinite(voxelMeters)&&voxelMeters>0&&brickCells>=4&&brickCells<=32&&
   levels>0&&levels<=16&&std::isfinite(origin[0])&&std::isfinite(origin[1])&&std::isfinite(origin[2]);
 }
};
inline std::optional<SdfBrickKey> sdfBrickAt(const SdfGrid& g,uint64_t world,uint64_t region,
 const double (&p)[3],uint32_t level){
 if(!g.valid()||level>=g.levels)return std::nullopt;
 double span=std::ldexp(g.voxelMeters,int(level))*g.brickCells;
 if(!std::isfinite(span)||span<=0)return std::nullopt;
 int64_t c[3]{};
 for(unsigned i=0;i<3;++i){
  double q=std::floor((p[i]-g.origin[i])/span);
  if(!std::isfinite(q)||q< -0x1p63||q>=0x1p63)return std::nullopt;
  c[i]=int64_t(q);
 }
 return SdfBrickKey{world,region,c[0],c[1],c[2],level};
}
enum class SdfResidency:uint8_t {Missing,Pending,Resident,Stale};
struct SdfSample {
 float distanceMeters{},errorMeters{};
 SdfResidency residency=SdfResidency::Missing;
 uint64_t revision{};
 // Missing or stale data is unknown, never evidence of empty space.
 bool usable(uint64_t expectedRevision)const{
  return residency==SdfResidency::Resident&&revision==expectedRevision&&
   std::isfinite(distanceMeters)&&std::isfinite(errorMeters)&&errorMeters>=0;
 }
 float conservativeStep(uint64_t expectedRevision)const{
  if(!usable(expectedRevision)||distanceMeters<=errorMeters)return 0;
  return distanceMeters-errorMeters;
 }
};
inline uint64_t sdfBrickBytes(uint32_t cells){
 if(cells<4||cells>32)return 0;
 // Shared boundary samples plus one ghost sample on either side.
 uint64_t n=uint64_t(cells)+3;return n*n*n*2;
}
}
