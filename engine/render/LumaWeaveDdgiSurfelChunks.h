#pragma once
#include "LumaWeaveDdgiSurfelProducer.h"
#include <map>
#include <memory>
namespace aiverse::render::hybrid {
class DdgiSurfelChunks {
 struct Entry {
  std::shared_ptr<const StaticShadowGeometry> source;
  std::shared_ptr<const std::vector<DdgiSpatialSurface>> surfels;
 };
 std::map<uint64_t,Entry> chunks_;
 uint64_t grid_{},frameRevision_{},geometry_{},lighting_{},material_{};
 double spacing_{};
 uint64_t count_{};
public:
 struct Stats {uint64_t reused{},rebuilt{},removed{},surfaces{};};
 // frameRevision changes whenever world-to-grid transform changes.
 // material/lighting revisions must cover all callback input changes.
 template<class Transform,class Lighting>
 bool refresh(const GiChunkedGeometrySnapshot& geometry,uint64_t grid,uint64_t frameRevision,
 uint64_t geometryRevision,uint64_t materialRevision,uint64_t lightingRevision,double spacing,
 uint64_t budget,Transform&& transform,Lighting&& lighting,Stats& stats){
  if(!grid||!frameRevision||!geometryRevision||!materialRevision||!lightingRevision||
   !std::isfinite(spacing)||spacing<=0)return false;
  if(grid==grid_&&(geometryRevision<geometry_||materialRevision<material_||lightingRevision<lighting_))return false;
  bool reuse=grid==grid_&&frameRevision==frameRevision_&&materialRevision==material_&&lightingRevision==lighting_&&spacing==spacing_;
  std::map<uint64_t,Entry> next;Stats s{};bool ok=true;
  uint64_t cap=std::min<uint64_t>(budget/sizeof(DdgiSpatialSurface),UINT32_MAX);
  geometry.forEachChunkShared([&](uint64_t id,const GiBounds&,std::shared_ptr<const StaticShadowGeometry> source){
   if(!ok)return;
   auto old=chunks_.find(id);Entry e;
   if(reuse&&old!=chunks_.end()&&old->second.source==source){e=old->second;++s.reused;}
   else{
    auto subset=geometry.filteredChunks([&](uint64_t candidate,const GiBounds&,uint32_t){return candidate==id;});
    auto data=std::make_shared<std::vector<DdgiSpatialSurface>>();
    if(!produceDdgiSurfels(subset,spacing,(cap-s.surfaces)*sizeof(DdgiSpatialSurface),transform,lighting,*data)){ok=false;return;}
    e={source,data};++s.rebuilt;
   }
   if(e.surfels->size()>cap-s.surfaces){ok=false;return;}
   s.surfaces+=e.surfels->size();next.emplace(id,std::move(e));
  });
  if(!ok)return false;
  for(auto& e:chunks_)if(!next.count(e.first))++s.removed;
  chunks_.swap(next);grid_=grid;frameRevision_=frameRevision;geometry_=geometryRevision;
  material_=materialRevision;lighting_=lightingRevision;spacing_=spacing;count_=s.surfaces;stats=s;return true;
 }
 bool flatten(uint64_t budget,std::vector<DdgiSpatialSurface>& out)const{
  if(!grid_||count_>budget/sizeof(DdgiSpatialSurface)||count_>SIZE_MAX/sizeof(DdgiSpatialSurface))return false;
  std::vector<DdgiSpatialSurface> next;next.reserve(size_t(count_));
  for(auto& e:chunks_)next.insert(next.end(),e.second.surfels->begin(),e.second.surfels->end());
  out.swap(next);return true;
 }
 uint64_t size()const{return count_;}
};
}
