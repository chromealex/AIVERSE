#pragma once
#include "LumaWeaveHybridSdfRetain.h"
#include "LumaWeaveHybridSdfRequests.h"
namespace aiverse::render::hybrid {
struct SdfStreamingPlan {
 std::vector<SdfRetainCopy> retained;
 std::vector<SdfRequest> missing;
 std::vector<uint32_t> freeSlots;
};
// Source CPU mirror must contain only confirmed GPU resident pages.
// Both clipmaps must use identical grid metric and brick layout.
template<class Revision,class Format>
std::optional<SdfStreamingPlan> planSdfStreaming(const SdfClipmap& source,
 const SdfClipmap& dest,const SdfGrid& grid,const double (&eye)[3],
 uint32_t slots,uint64_t copyBudget,uint32_t requestLimit,Revision revision,Format format){
 if(!grid.valid()||!slots||slots>16777216)return std::nullopt;
 uint64_t n=grid.brickCells+3,cost=((n*n*n+1)/2)*4+32;
 SdfStreamingPlan out;
 std::vector<uint8_t> used(slots),retained(dest.pages().size());
 for(uint32_t l=0;const auto* level=dest.level(l);++l){
  for(uint32_t z=0;z<level->side;++z)for(uint32_t y=0;y<level->side;++y)for(uint32_t x=0;x<level->side;++x){
   auto key=level->origin;key.x+=x;key.y+=y;key.z+=z;
   auto a=source.index(key),b=dest.index(key);if(!a||!b)continue;
   const auto& p=source.pages()[*a];
   uint64_t rev=uint64_t(p.revisionLo)|(uint64_t(p.revisionHi)<<32);
   uint64_t gen=uint64_t(p.generationLo)|(uint64_t(p.generationHi)<<32);
   if((p.flags!=1u&&p.flags!=5u)||!gen||!rev||rev!=revision(key)||p.flags!=format(key)||p.slot>=slots||used[p.slot])continue;
   if(out.retained.size()>=copyBudget/cost)continue;
   used[p.slot]=1;retained[*b]=1;
   out.retained.push_back({*a,*b,p.slot,p.slot,rev,gen});
  }
 }
 for(uint32_t i=0;i<slots;++i)if(!used[i])out.freeSlots.push_back(i);
 // Destination must be a fresh empty clipmap; retained mask suppresses copies.
 for(const auto& p:dest.pages())if(p.flags!=0u)return std::nullopt;
 out.missing=selectSdfRequests(dest,grid,eye,
  std::min(requestLimit,uint32_t(out.freeSlots.size())),[&](const SdfBrickKey& key){
   auto i=dest.index(key);return !i||retained[*i]||!revision(key)||(format(key)!=1u&&format(key)!=5u);
  });
 return out;
}
// Legacy unsigned callers must opt in explicitly to signed retention.
template<class Revision>
std::optional<SdfStreamingPlan> planSdfStreaming(const SdfClipmap& source,const SdfClipmap& dest,const SdfGrid& grid,const double (&eye)[3],uint32_t slots,uint64_t copyBudget,uint32_t requestLimit,Revision revision){
 return planSdfStreaming(source,dest,grid,eye,slots,copyBudget,requestLimit,revision,[](const SdfBrickKey&){return 1u;});
}
}
