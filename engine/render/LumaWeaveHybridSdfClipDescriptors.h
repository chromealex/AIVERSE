#pragma once
#include "LumaWeaveHybridSdfClipLookup.h"
namespace aiverse::render::hybrid {
struct alignas(16) SdfExpectedPage {uint32_t slot,generationLo,generationHi,revisionLo;};
static_assert(sizeof(SdfExpectedPage)==16);
struct SdfClipDescriptors {
 std::vector<SdfGpuClipLookupLevel> levels;
 std::vector<SdfGpuPage> pages;
 std::vector<SdfExpectedPage> identities;
 std::vector<uint32_t> revisions;
 double coordinateError{};
};
// Revision(key) and Owns(key,slot,generation) must consult independent
// authoritative immutable residency state. Stale pages become invalid.
template<class Revision,class Owns>
std::optional<SdfClipDescriptors> packSdfClipDescriptors(
 const SdfClipmap& clip,const SdfGrid& grid,uint64_t world,uint64_t region,
 const double (&anchor)[3],uint32_t slots,uint64_t budget,Revision revision,Owns owns){
 if(!grid.valid()||!slots||clip.pages().size()>budget/52||
 uint64_t(grid.levels)*sizeof(SdfGpuClipLookupLevel)>budget-uint64_t(clip.pages().size())*52)return std::nullopt;
 for(double a:anchor)if(!std::isfinite(a))return std::nullopt;
 SdfClipDescriptors out;out.pages=clip.pages();
 out.identities.resize(out.pages.size());out.revisions.resize(out.pages.size());
 uint64_t offset=0;
 for(uint32_t l=0;l<grid.levels;++l){
  auto level=clip.level(l);
  if(!level||level->origin.world!=world||level->origin.region!=region||level->origin.level!=l||
   level->side<2||level->side>64||level->offset!=offset)return std::nullopt;
  uint64_t side=level->side,count=side*side*side;
  if(offset>out.pages.size()||count>out.pages.size()-offset)return std::nullopt;
  double voxel=std::ldexp(grid.voxelMeters,int(l)),span=voxel*grid.brickCells;
  SdfGpuClipLookupLevel d{};
  d.originVoxel[3]=float(voxel);
  if(!std::isfinite(d.originVoxel[3])||d.originVoxel[3]<=0)return std::nullopt;
  int64_t coords[]={level->origin.x,level->origin.y,level->origin.z};
  double err=0;
  for(unsigned a=0;a<3;++a){
   double origin=(grid.origin[a]-anchor[a])+double(coords[a])*span;
   if(!std::isfinite(origin)||std::abs(origin)>1000000||std::abs(origin+span*side)>1000000)return std::nullopt;
   d.originVoxel[a]=float(origin);err+=std::abs(origin-double(d.originVoxel[a]));
  }
  err+=3*std::abs(voxel-double(d.originVoxel[3]))*grid.brickCells*side;
  out.coordinateError=std::max(out.coordinateError,err);
  d.layout[0]=level->side;d.layout[1]=level->offset;d.layout[2]=grid.brickCells;
  out.levels.push_back(d);
  for(uint64_t i=0;i<count;++i){
   auto& p=out.pages[offset+i];auto key=level->origin;
   key.x+=int64_t(i%side);key.y+=int64_t((i/side)%side);key.z+=int64_t(i/(side*side));
   uint64_t gen=uint64_t(p.generationLo)|(uint64_t(p.generationHi)<<32);
   uint64_t rev=uint64_t(p.revisionLo)|(uint64_t(p.revisionHi)<<32);
   if((p.flags!=1&&p.flags!=5)||p.slot>=slots||!gen||!rev||
    !std::isfinite(p.scale)||p.scale<=0||!std::isfinite(p.error)||p.error<0||
    revision(key)!=rev||!owns(key,p.slot,gen))p={};
   else {out.identities[offset+i]={p.slot,p.generationLo,p.generationHi,p.revisionLo};out.revisions[offset+i]=p.revisionHi;}
  }
  offset+=count;
 }
 if(offset!=out.pages.size()||clip.level(grid.levels))return std::nullopt;
 return out;
}
// Grid must match the configured clipmap. Coordinate error covers descriptor
// conversion only; host certifies FP64 origin arithmetic and shader sampling.
}
