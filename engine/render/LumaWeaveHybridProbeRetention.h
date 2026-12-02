#pragma once
#include "LumaWeaveHybridProbeClipmap.h"
namespace aiverse::render::hybrid {
inline bool retainHybridProbes(gfx::Device& dev,gfx::BufferHandle source,gfx::BufferHandle dest,
 uint32_t sourceCount,uint32_t destCount,const std::vector<HybridProbeRemap>& map,uint64_t budget){
 if(!dev.gpuHealthy()||!dev.supportsStorageBufferCopy()||!source.valid()||!dest.valid()||
 source.id==dest.id||!sourceCount||!destCount||map.size()>budget/sizeof(HybridDirectionalProbe)||
 uint64_t(sourceCount)*sizeof(HybridDirectionalProbe)>SIZE_MAX||
 uint64_t(destCount)*sizeof(HybridDirectionalProbe)>SIZE_MAX)return false;
 // Remap emitted by clipmap is strictly ordered by destination.
 for(size_t i=0;i<map.size();++i){
  if(map[i].source>=sourceCount||map[i].destination>=destCount||
   (i&&map[i-1].destination>=map[i].destination))return false;
 }
 constexpr size_t stride=sizeof(HybridDirectionalProbe);
 for(size_t i=0;i<map.size();){
  size_t start=i++;
  while(i<map.size()&&uint64_t(map[i].source)==uint64_t(map[start].source)+i-start&&
   uint64_t(map[i].destination)==uint64_t(map[start].destination)+i-start)++i;
  if(!dev.copyStorageBufferChecked(dest,source,(i-start)*stride,
   size_t(map[start].destination)*stride,size_t(map[start].source)*stride))return false;
 }
 return true;
}
// Destination must be zero-initialized before copying. Host validates
// actual buffer capacities, region/frame identity and revision compatibility,
// holds both leases, orders copies and discards destination on partial failure.
}
