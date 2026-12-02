#pragma once
#include "LumaWeaveHybridSdfClipmap.h"
#include "LumaWeaveHybridSdfTriangle.h"
namespace aiverse::render::hybrid {
struct SdfDirtyRegion {
 uint64_t world{},region{};SdfVec3 lo{},hi{};
 bool valid()const{return lo.finite()&&hi.finite()&&lo.x<=hi.x&&lo.y<=hi.y&&lo.z<=hi.z;}
};
class SdfDirtyTracker {
 std::vector<SdfDirtyRegion> regions_;
 size_t limit_{};bool all_{};
public:
 explicit SdfDirtyTracker(size_t limit):limit_(limit){}
 void mark(SdfDirtyRegion r){
  if(all_)return;
  if(!r.valid()||regions_.size()>=limit_){all_=true;regions_.clear();return;}
  regions_.push_back(r);
 }
 void markAll(){all_=true;regions_.clear();}
 bool affects(const SdfGrid& g,const SdfBrickKey& k,double influence)const{
  if(all_||!g.valid()||k.level>=g.levels||!std::isfinite(influence)||influence<0)return true;
  double voxel=std::ldexp(g.voxelMeters,int(k.level)),span=voxel*g.brickCells;
  double margin=voxel+influence;
  double lo[3]={g.origin[0]+double(k.x)*span-margin,g.origin[1]+double(k.y)*span-margin,g.origin[2]+double(k.z)*span-margin};
  double hi[3]={lo[0]+span+2*margin,lo[1]+span+2*margin,lo[2]+span+2*margin};
  for(unsigned i=0;i<3;++i)if(!std::isfinite(lo[i])||!std::isfinite(hi[i]))return true;
  for(const auto& r:regions_)if(r.world==k.world&&r.region==k.region&&
   r.lo.x<=hi[0]&&r.hi.x>=lo[0]&&r.lo.y<=hi[1]&&r.hi.y>=lo[1]&&r.lo.z<=hi[2]&&r.hi.z>=lo[2])return true;
  return false;
 }
 // Finite influence is valid ONLY for a distance field clamped to that
 // radius. Unbounded nearest-surface fields require global invalidation.
 uint32_t invalidate(SdfClipmap& clip,const SdfGrid& grid,double influence)const{
  uint32_t count=0;
  for(uint32_t l=0;const auto* level=clip.level(l);++l)
   for(uint32_t z=0;z<level->side;++z)for(uint32_t y=0;y<level->side;++y)for(uint32_t x=0;x<level->side;++x){
    auto key=level->origin;key.x+=x;key.y+=y;key.z+=z;
    auto i=clip.index(key);
    if(i&&(clip.pages()[*i].flags&1u)&&affects(grid,key,influence)){clip.invalidate(key);++count;}
   }
  return count;
 }
 void clear(){regions_.clear();all_=false;}
};
}
