#pragma once
#include "../gfx/VirtualTexturePages.h"
#include <cmath>
#include <optional>
namespace aiverse::render::hybrid {
struct HybridVtRequest {gfx::VirtualPageKey key;float priority;};
struct HybridVtRayFeedback {double u,v,mip;float contribution;uint32_t layer;};
inline std::optional<std::vector<HybridVtRequest>> collectHybridVtFeedback(
 const std::vector<HybridVtRayFeedback>& samples,int tilesX,int tilesY,int levels,int layers,
 size_t scanBudget,size_t requestBudget){
 if(tilesX<1||tilesY<1||tilesX>(1<<20)||tilesY>(1<<20)||levels<1||levels>30||layers<1||layers>(1<<16)||samples.size()>scanBudget)return {};
 std::map<gfx::VirtualPageKey,float> unique;
 for(const auto& s:samples){
  if(!std::isfinite(s.u)||!std::isfinite(s.v)||!std::isfinite(s.mip)||!(s.contribution>0&&s.contribution<=1e20f)||s.layer>=uint32_t(layers))continue;
  int x=int(std::min(double(tilesX-1),std::floor(std::clamp(s.u,0.0,1.0)*tilesX)));
  int y=int(std::min(double(tilesY-1),std::floor(std::clamp(s.v,0.0,1.0)*tilesY)));
  double lod=std::clamp(s.mip,0.0,double(levels-1));
  int lo=int(std::floor(lod)),hi=int(std::ceil(lod));
  for(int m=lo;m<=hi;++m){
   gfx::VirtualPageKey key{m,x>>m,y>>m,int(s.layer)};
   auto it=unique.find(key);
   if(it==unique.end())unique.emplace(key,s.contribution);
   else it->second=std::max(it->second,s.contribution);
  }
 }
 std::vector<HybridVtRequest> out;out.reserve(unique.size());
 for(const auto& p:unique)out.push_back({p.first,p.second});
 std::sort(out.begin(),out.end(),[](const auto& a,const auto& b){
  if(a.priority!=b.priority)return a.priority>b.priority;
  return a.key<b.key;
 });
 if(out.size()>requestBudget)out.resize(requestBudget);
 return out;
}
// One VT resource/snapshot per batch. Host filters resident/pending pages,
// merges screen feedback, loads payloads and stages via VirtualTextureStreamer.
// Clamp addressing matches hybrid VT sampler. CPU memory O(scanBudget).
}
