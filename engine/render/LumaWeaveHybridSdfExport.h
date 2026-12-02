#pragma once
#include "LumaWeaveHybridSdfGpuSnapshot.h"
namespace aiverse::render::hybrid {
struct SdfExport {std::vector<SdfGpuPage> pages;std::vector<uint32_t> samples;uint32_t wordsPerBrick{};};
inline std::optional<SdfExport> exportSdf(const SdfClipmap& clip,const SdfBrickPool& pool,uint64_t budget){
 if(clip.bytes()>budget||!pool.samplesPerBrick())return std::nullopt;
 SdfExport out;out.pages.resize(clip.pages().size());
 out.wordsPerBrick=uint32_t((pool.samplesPerBrick()+1)/2);
 uint64_t remaining=budget-clip.bytes();
 for(uint32_t l=0;const auto* level=clip.level(l);++l){
  for(uint32_t z=0;z<level->side;++z)for(uint32_t y=0;y<level->side;++y)for(uint32_t x=0;x<level->side;++x){
   auto key=level->origin;key.x+=x;key.y+=y;key.z+=z;
   auto index=clip.index(key);if(!index)return std::nullopt;
   auto p=clip.pages()[*index];if(!(p.flags&1u))continue;
   uint64_t gen=uint64_t(p.generationLo)|(uint64_t(p.generationHi)<<32);
   uint64_t rev=uint64_t(p.revisionLo)|(uint64_t(p.revisionHi)<<32);
   uint64_t cost=uint64_t(out.wordsPerBrick)*4;
   if(cost>remaining)return std::nullopt;
   auto slot=out.samples.size()/out.wordsPerBrick;
   if(slot>=UINT32_MAX)return std::nullopt;
   if(!pool.exportBrick(key,{p.slot,gen},rev,p.scale,p.error,out.samples))continue;
   remaining-=cost;p.slot=uint32_t(slot);out.pages[*index]=p;
  }
 }
 if(out.samples.empty()){if(remaining<4)return std::nullopt;out.samples.push_back(0);}
 return out;
}
}
