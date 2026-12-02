#pragma once
#include "LumaWeaveHybridProbeClipmap.h"
#include <queue>
namespace aiverse::render::hybrid {
struct HybridProbeTask {uint32_t index,level;double position[3];uint64_t revision;uint32_t age;bool missing;double distance;};
inline bool hybridProbePriority(const HybridProbeTask& a,const HybridProbeTask& b){
 if(a.missing!=b.missing)return a.missing;
 if(a.age!=b.age)return a.age>b.age;
 if(a.level!=b.level)return a.level<b.level;
 if(a.distance!=b.distance)return a.distance<b.distance;
 return a.index<b.index;
}
template<class Revision,class LastFrame>
std::vector<HybridProbeTask> scheduleHybridProbes(const HybridProbeClipmap& grid,const double (&eye)[3],
 uint32_t frame,uint32_t refreshAge,uint32_t limit,uint32_t scanBudget,uint32_t& cursor,Revision revision,LastFrame lastFrame){
 std::vector<HybridProbeTask> out;
 if(!frame||!limit||!scanBudget||!grid.count())return out;
 for(double x:eye)if(!std::isfinite(x))return out;
 std::priority_queue<HybridProbeTask,std::vector<HybridProbeTask>,decltype(&hybridProbePriority)> heap(&hybridProbePriority);
 cursor%=grid.count();
 for(uint32_t n=0;n<std::min(scanBudget,grid.count());++n){
  uint32_t index=cursor;cursor=(cursor+1)%grid.count();
  const auto& levels=grid.levels();uint32_t l=0;
  while(l+1<levels.size()&&levels[l+1].offset<=index)++l;
  const auto& v=levels[l];uint32_t i=index-v.offset,s=v.side;
  int64_t p[]={v.origin[0]+i%s,v.origin[1]+(i/s)%s,v.origin[2]+i/(s*s)};
  HybridProbeTask t{};t.index=index;t.level=l;t.revision=revision(l,p);
  if(!t.revision)continue;
  auto last=lastFrame(index,t.revision);t.missing=!last||last>frame;
  t.age=t.missing?UINT32_MAX:frame-last;
  if(!t.missing&&t.age<refreshAge)continue;
  for(unsigned a=0;a<3;++a)t.position[a]=double(p[a])*v.spacing;
  t.distance=std::hypot(std::hypot(t.position[0]-eye[0],t.position[1]-eye[1]),t.position[2]-eye[2]);
  if(!std::isfinite(t.distance))continue;
  if(heap.size()<limit)heap.push(t);
  else if(hybridProbePriority(t,heap.top())){heap.pop();heap.push(t);}
 }
 while(!heap.empty()){out.push_back(heap.top());heap.pop();}
 std::reverse(out.begin(),out.end());return out;
}
// Host supplies authoritative revision and last confirmed update frame.
// Round-robin scan bounds CPU work; priority applies within scanned subset.
}
