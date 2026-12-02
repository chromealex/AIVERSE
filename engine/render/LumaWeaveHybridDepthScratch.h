#pragma once
#include "LumaWeaveHybridCompactAtlas.h"
#include <optional>
namespace aiverse::render::hybrid {
struct DepthScratchPlan {
 uint32_t width[2]{},height[2]{};
 uint64_t bytes{};
};
// Level zero can be packed directly from the original depth source.
// Remaining levels alternate between two non-aliasing scratch images.
inline std::optional<DepthScratchPlan> planDepthScratch(const CompactAtlas& atlas,uint64_t budget){
 if(!atlas.count||atlas.count>atlas.levels.size())return std::nullopt;
 DepthScratchPlan p{};
 for(uint32_t i=1;i<atlas.count;++i){
  const auto& prev=atlas.levels[i-1];const auto& r=atlas.levels[i];
  if(!prev.width||!prev.height||r.width!=(prev.width+1)/2||r.height!=(prev.height+1)/2)return std::nullopt;
  const uint32_t slot=(i-1)%2;
  if(r.width>p.width[slot])p.width[slot]=r.width;
  if(r.height>p.height[slot])p.height[slot]=r.height;
 }
 for(unsigned i=0;i<2;++i){
  if(p.width[i]>16384||p.height[i]>16384)return std::nullopt;
  p.bytes+=uint64_t(p.width[i])*p.height[i]*8;
 }
 if(p.bytes>budget)return std::nullopt;
 return p;
}
}
