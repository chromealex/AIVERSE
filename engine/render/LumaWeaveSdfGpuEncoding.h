#pragma once
#include "LumaWeaveSparseSdf.h"
#include <algorithm>
namespace aiverse::render::hybrid {
// Unsigned truncated distance encoding. Two UNORM16 samples per uint32.
// Shared Metal/Vulkan storage-buffer ABI, independent of native half support.
struct SdfGpuBrick {
 std::array<uint32_t,256> words{};
};
static_assert(sizeof(SdfGpuBrick)==1024);
inline bool encodeSdfGpuBrick(const SdfBrick& source,float truncation,SdfGpuBrick& output){
 if(!source.revision||!std::isfinite(truncation)||truncation<=0)return false;
 SdfGpuBrick next;
 for(size_t i=0;i<source.distance.size();++i){
  float d=source.distance[i];
  if(!std::isfinite(d)||d<0)return false;
  double scaled=std::min(double(d)/double(truncation),1.0)*65535.0;
  uint32_t q=uint32_t(std::floor(scaled));
  next.words[i/2]|=q<<((i%2)*16);
 }
 output=next;return true;
}
inline double decodeSdfGpuSample(const SdfGpuBrick& brick,uint32_t index,float truncation){
 if(index>=512||!std::isfinite(truncation)||truncation<=0)return 0;
 return double((brick.words[index/2]>>((index%2)*16))&65535u)*double(truncation)/65535.0;
}
inline uint64_t sdfGpuBrickCapacity(uint64_t payloadBudget){return payloadBudget/sizeof(SdfGpuBrick);}
}
