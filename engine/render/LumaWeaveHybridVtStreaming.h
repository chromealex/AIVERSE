#pragma once
#include "LumaWeaveHybridVtReadback.h"
#include "../gfx/VirtualTextureStreamer.h"
namespace aiverse::render::hybrid {
struct HybridVtStageStats {size_t staged{},bytes{},resident{},deferred{};};
template<class Pending,class Load>
std::optional<HybridVtStageStats> stageHybridVtRequests(gfx::VirtualTextureStreamer& streamer,
 const std::vector<HybridVtRequest>& screen,const std::vector<HybridVtRequest>& hybrid,
 size_t scanBudget,size_t pageBudget,size_t byteBudget,Pending pending,Load load){
 if(!streamer.ready()||screen.size()>scanBudget||hybrid.size()>scanBudget-screen.size())return {};
 const auto& c=streamer.configuration();
 size_t pageBytes=gfx::virtualTexturePhysicalMipChainBytes(c.physicalPageSize,c.physicalMipLevels);
 if(!pageBytes)return {};
 std::map<gfx::VirtualPageKey,float> unique;
 for(const auto* list:{&screen,&hybrid})for(const auto& r:*list){
  const auto& k=r.key;
  if(k.mip<0||k.mip>=c.mipLevels||k.layer<0||k.layer>=c.virtualLayers||k.x<0||k.y<0||!(r.priority>0&&r.priority<=1e20f))continue;
  int scale=1<<k.mip;
  if(k.x>=(c.tilesX+scale-1)/scale||k.y>=(c.tilesY+scale-1)/scale)continue;
  auto& w=unique[k];w=std::max(w,r.priority);
 }
 std::vector<HybridVtRequest> sorted;
 for(const auto& r:unique)sorted.push_back({r.first,r.second});
 std::sort(sorted.begin(),sorted.end(),[](const auto& a,const auto& b){return a.priority!=b.priority?a.priority>b.priority:a.key<b.key;});
 HybridVtStageStats stats{};
 for(const auto& r:sorted){
  if(streamer.resolveExact(r.key).ready){streamer.touch(r.key);++stats.resident;continue;}
  if(pending(r.key)||stats.staged>=pageBudget||pageBytes>byteBudget-stats.bytes){++stats.deferred;continue;}
  auto payload=load(r.key);
  if(!payload||payload->size()!=size_t(c.physicalPageSize)*size_t(c.physicalPageSize)*4){++stats.deferred;continue;}
  auto ticket=streamer.stage(r.key,payload->data(),payload->size());
  if(!ticket.valid()){++stats.deferred;if(!streamer.ready())return {};continue;}
  ++stats.staged;stats.bytes+=pageBytes;
 }
 return stats;
}
// Load must be a nonblocking ready-payload lookup, not disk IO. Caller owns
// pending tracking, resource generation, GPU atlas read leases and drain.
// Invoke only when atlas mutation is safe; priorities share one scale.
}
