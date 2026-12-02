#pragma once
#include "LumaWeaveHybridSdfClipmap.h"
#include <queue>
#include <algorithm>
namespace aiverse::render::hybrid {
struct SdfRequest {SdfBrickKey key{};double priority{};};
struct SdfRequestLess {
 bool operator()(const SdfRequest& a,const SdfRequest& b)const{
  if(a.priority!=b.priority)return a.priority<b.priority;
  if(a.key.level!=b.key.level)return a.key.level<b.key.level;
  if(a.key.z!=b.key.z)return a.key.z<b.key.z;
  if(a.key.y!=b.key.y)return a.key.y<b.key.y;
  return a.key.x<b.key.x;
 }
};
// pending(key) must cover in-flight generation and upload requests.
// Lower score is more urgent. Limit bounds temporary storage, not scan time.
template<class Pending>
std::vector<SdfRequest> selectSdfRequests(const SdfClipmap& clip,const SdfGrid& grid,
 const double (&eye)[3],uint32_t limit,Pending pending){
 if(!limit||!grid.valid())return {};
 std::priority_queue<SdfRequest,std::vector<SdfRequest>,SdfRequestLess> heap;
 SdfRequestLess less;
 for(uint32_t l=0;l<grid.levels;++l){
  const auto* level=clip.level(l);if(!level)break;
  auto center=sdfBrickAt(grid,level->origin.world,level->origin.region,eye,l);
  if(!center)continue;
  for(uint32_t z=0;z<level->side;++z)for(uint32_t y=0;y<level->side;++y)
   for(uint32_t x=0;x<level->side;++x){
    auto key=level->origin;key.x+=x;key.y+=y;key.z+=z;
    auto i=clip.index(key);
    if(!i||(clip.pages()[*i].flags&1u)||pending(key))continue;
    double dx=double(key.x-center->x),dy=double(key.y-center->y),dz=double(key.z-center->z);
    SdfRequest req{key,dx*dx+dy*dy+dz*dz+double(l)*4.0};
    if(heap.size()<limit)heap.push(req);
    else if(less(req,heap.top())){heap.pop();heap.push(req);}
   }
 }
 std::vector<SdfRequest> result;result.reserve(heap.size());
 while(!heap.empty()){result.push_back(heap.top());heap.pop();}
 std::reverse(result.begin(),result.end());return result;
}
}
