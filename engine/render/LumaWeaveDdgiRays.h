#pragma once
#include "LumaWeaveDdgiVolume.h"
namespace nemi::render::hybrid {
struct DdgiUpdateBatch {uint32_t first{},probes{},raysPerProbe{};};
class DdgiUpdateCursor {
 uint32_t cursor_{};
public:
 DdgiUpdateBatch next(uint32_t count,uint32_t rays,uint64_t budget,uint32_t maxProbes){
  if(!count||!rays||!maxProbes)return {};
  cursor_%=count;
  uint32_t n=uint32_t(std::min<uint64_t>({budget/rays,maxProbes,count-cursor_,UINT32_MAX/rays}));
  DdgiUpdateBatch b{cursor_,n,rays};cursor_=(cursor_+n)%count;return b;
 }
 void reset(){cursor_=0;}
};
}
