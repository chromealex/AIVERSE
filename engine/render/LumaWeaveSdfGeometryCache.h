#pragma once
#include "GiChunkedGeometry.h"
#include "LumaWeaveSdfBvh.h"
namespace aiverse::render::hybrid {
class SdfGeometryCache {
 struct Entry {
  std::shared_ptr<const StaticShadowGeometry> source;
  std::shared_ptr<const SdfBvh> index;
 };
 std::map<uint64_t,Entry> chunks_;
 uint64_t revision_{};
public:
 bool refresh(const GiChunkedGeometrySnapshot& snapshot,uint64_t revision,size_t maxTriangles){
  if(!revision||revision<=revision_||snapshot.triangleCount()>maxTriangles)return false;
  std::map<uint64_t,Entry> next;
  bool ok=true;
  snapshot.forEachChunkShared([&](uint64_t id,const GiBounds&,const std::shared_ptr<const StaticShadowGeometry>& source){
   if(!ok||!source){ok=false;return;}
   auto old=chunks_.find(id);
   if(old!=chunks_.end()&&old->second.source==source){next.emplace(id,old->second);return;}
   std::vector<SdfTriangle> triangles;triangles.reserve(source->triangles.size());
   for(const auto& t:source->triangles)triangles.push_back({{t.a.x,t.a.y,t.a.z},{t.b.x,t.b.y,t.b.z},{t.c.x,t.c.y,t.c.z}});
   auto index=std::make_shared<SdfBvh>();
   if(!index->build(triangles,maxTriangles)){ok=false;return;}
   next.emplace(id,Entry{source,index});
  });
  if(!ok)return false;
  chunks_.swap(next);revision_=revision;return true;
 }
 uint64_t revision()const{return revision_;}
 size_t chunkCount()const{return chunks_.size();}
 std::optional<double> nearest(SdfPosition p,double truncation)const{
  if(!revision_||!std::isfinite(p.x)||!std::isfinite(p.y)||!std::isfinite(p.z)||!std::isfinite(truncation)||truncation<=0)return std::nullopt;
  double best=truncation;
  for(const auto& pair:chunks_){
   if(best==0)break;
   auto d=pair.second.index->nearest(p,best);if(!d)return std::nullopt;best=*d;
  }
  return best;
 }
};
inline bool generateSdfBrick(const SdfGrid& grid,const SdfJob& job,
 const SdfGeometryCache& cache,double truncation,SdfBrick& output){
 if(grid.world!=job.key.world||job.geometryRevision!=cache.revision()||!cache.revision()||
 job.key.level>=16||!std::isfinite(grid.baseVoxel)||grid.baseVoxel<=0||
 !std::isfinite(truncation)||truncation<=0||truncation>std::numeric_limits<float>::max())return false;
 double v=std::ldexp(grid.baseVoxel,int(job.key.level));
 if(!std::isfinite(v))return false;
 SdfBrick next;next.revision=job.geometryRevision;
 for(int z=0;z<8;++z)for(int y=0;y<8;++y)for(int x=0;x<8;++x){
  auto d=cache.nearest({grid.origin.x+(double(job.key.x)*8+x+.5)*v,
   grid.origin.y+(double(job.key.y)*8+y+.5)*v,
   grid.origin.z+(double(job.key.z)*8+z+.5)*v},truncation);
  if(!d)return false;
  next.distance[x+8*(y+8*z)]=float(*d);
 }
 output=next;return true;
}
}
