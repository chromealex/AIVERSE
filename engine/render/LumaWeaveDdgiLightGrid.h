#pragma once
#include "LumaWeaveDdgiGpuLights.h"
#include <map>
#include <array>
#include <algorithm>
namespace aiverse::render::hybrid {
class DdgiLightGrid {
 using Key=std::array<int32_t,3>;
 std::map<Key,std::vector<uint32_t>> cells_;
 std::vector<uint32_t> global_;
 double spacing_{};
 uint64_t revision_{};
 uint32_t count_{};
 static bool cell(double p,double spacing,int32_t& out){
  double v=std::floor(p/spacing);
  if(!std::isfinite(v)||v< -1048576||v>1048576)return false;
  out=int32_t(v);return true;
 }
public:
 // Logical budget includes cell keys and index entries, not allocator overhead.
 bool build(const std::vector<DdgiGpuLight>& lights,double spacing,uint64_t revision,
 uint64_t budget,uint32_t maxCellsPerLight,uint32_t maxGlobal){
  if(!revision||revision<revision_||!std::isfinite(spacing)||spacing<=0||!maxCellsPerLight||lights.size()>UINT32_MAX)return false;
  std::map<Key,std::vector<uint32_t>> next;std::vector<uint32_t> global;uint64_t used=0;
  auto charge=[&](uint64_t n){if(n>budget-used)return false;used+=n;return true;};
  for(uint32_t i=0;i<lights.size();++i){
   const auto& l=lights[i];Key lo{},hi{};uint64_t volume=1;bool wide=false;
   if(l.flags[0]>3||!std::isfinite(l.positionRange[3])||l.positionRange[3]<=0)return false;
   for(int k=0;k<3;++k){
    double p=l.positionRange[k],extent=l.positionRange[3];
    if(l.flags[0]==3)extent+=std::abs(double(l.directionHalfLength[k]))*l.directionHalfLength[3];
    if(!std::isfinite(p)||!std::isfinite(extent)||extent<0)return false;
    if(!cell(p-extent,spacing,lo[k])||!cell(p+extent,spacing,hi[k])){wide=true;continue;}
    uint64_t span=uint64_t(int64_t(hi[k])-lo[k]+1);
    if(span>maxCellsPerLight/volume)wide=true;else volume*=span;
   }
   if(wide){if(global.size()>=maxGlobal||!charge(4))return false;global.push_back(i);continue;}
   for(int32_t z=lo[2];z<=hi[2];++z)for(int32_t y=lo[1];y<=hi[1];++y)for(int32_t x=lo[0];x<=hi[0];++x){
    Key key{x,y,z};auto it=next.find(key);
    if(it==next.end()){if(!charge(sizeof(Key)))return false;it=next.emplace(key,std::vector<uint32_t>{}).first;}
    if(!charge(4))return false;it->second.push_back(i);
   }
  }
  cells_.swap(next);global_.swap(global);spacing_=spacing;revision_=revision;count_=uint32_t(lights.size());return true;
 }
 // Conservative candidates for a point. Failure requires caller fallback, never silent truncation.
 bool query(const std::array<double,3>& p,uint64_t revision,uint32_t maxCandidates,std::vector<uint32_t>& out)const{
  if(!revision_||revision!=revision_)return false;
  Key k{};for(int a=0;a<3;++a)if(!cell(p[a],spacing_,k[a]))return false;
  auto it=cells_.find(k);size_t local=it==cells_.end()?0:it->second.size();
  if(uint64_t(local)+global_.size()>maxCandidates)return false;
  std::vector<uint32_t> next=global_;
  if(it!=cells_.end())next.insert(next.end(),it->second.begin(),it->second.end());
  std::sort(next.begin(),next.end());out.swap(next);return true;
 }
 struct alignas(16) GpuCell {int32_t x{},y{},z{};uint32_t first{},count{},reserved[3]{};};
 static_assert(sizeof(GpuCell)==32);
 // Sorted lexicographic cells permit bounded binary search without hash collisions.
 bool exportGpu(uint64_t revision,uint64_t budget,std::vector<GpuCell>& cells,std::vector<uint32_t>& indices,uint32_t& globalCount,float& spacing)const{
  if(!revision_||revision!=revision_||cells_.size()>UINT32_MAX||global_.size()>UINT32_MAX)return false;
  float step=float(spacing_);if(!std::isfinite(step)||step<=0||double(step)!=spacing_)return false;
  uint64_t n=global_.size();for(auto& e:cells_){if(e.second.size()>UINT32_MAX-n)return false;n+=e.second.size();}
  if(uint64_t(cells_.size())*32+n*4>budget)return false;
  std::vector<GpuCell> c;std::vector<uint32_t> ids=global_;
  c.reserve(cells_.size());ids.reserve(size_t(n));
  for(auto& e:cells_){GpuCell g{};g.x=e.first[0];g.y=e.first[1];g.z=e.first[2];g.first=uint32_t(ids.size());g.count=uint32_t(e.second.size());c.push_back(g);ids.insert(ids.end(),e.second.begin(),e.second.end());}
  cells.swap(c);indices.swap(ids);globalCount=uint32_t(global_.size());spacing=step;return true;
 }
 uint32_t lightCount()const{return count_;}
};
}
