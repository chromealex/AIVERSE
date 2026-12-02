#pragma once
#include "LumaWeaveSdfSampling.h"
#include <set>
#include <vector>
namespace aiverse::render::hybrid {
struct SdfClipmapView { SdfGrid grid; SdfPosition eye; };
struct SdfClipmapDelta { std::vector<SdfBrickKey> load,unload; };
class SdfClipmapPlanner {
 std::set<SdfBrickKey> desired_;
public:
 // Caller supplies all active cameras; union prevents one camera evicting another.
 // Radius and level count are deliberately bounded to limit CPU work.
 bool update(const std::vector<SdfClipmapView>& views,uint32_t levels,uint32_t radius,
             size_t maxBricks,SdfClipmapDelta& out){
  if(!levels||levels>16||radius>8||views.size()>32||!maxBricks)return false;
  std::set<SdfBrickKey> next;
  for(const auto& view:views){
   if(!view.grid.world||!(view.grid.baseVoxel>0)||!std::isfinite(view.grid.baseVoxel))return false;
   for(uint32_t l=0;l<levels;++l){
    double span=std::ldexp(view.grid.baseVoxel,int(l))*8;
    if(!std::isfinite(span)||span<=0)return false;
    double q[3]={(view.eye.x-view.grid.origin.x)/span,(view.eye.y-view.grid.origin.y)/span,(view.eye.z-view.grid.origin.z)/span};
    int64_t c[3];
    for(int i=0;i<3;++i){
     if(!std::isfinite(q[i])||std::abs(q[i])>=4503599627370496.0)return false;
     c[i]=int64_t(std::floor(q[i]));
    }
    int r=int(radius);
    for(int z=-r;z<=r;++z)for(int y=-r;y<=r;++y)for(int x=-r;x<=r;++x){
     next.insert({view.grid.world,l,c[0]+x,c[1]+y,c[2]+z});
     if(next.size()>maxBricks)return false;
    }
   }
  }
  SdfClipmapDelta delta;
  for(const auto& k:next)if(!desired_.count(k))delta.load.push_back(k);
  for(const auto& k:desired_)if(!next.count(k))delta.unload.push_back(k);
  desired_.swap(next);out=std::move(delta);return true;
 }
 bool desired(const SdfBrickKey& key)const{return desired_.count(key)!=0;}
 size_t size()const{return desired_.size();}
};
}
