#pragma once
#include "LumaWeaveHybridDirectionalRadiance.h"
#include <array>
namespace aiverse::render::hybrid {
struct HybridProbeLevel {std::array<int64_t,3> origin{};double spacing{};uint32_t side{},offset{};};
struct HybridProbeRemap {uint32_t source,destination;};
class HybridProbeClipmap {
 std::vector<HybridProbeLevel> levels_;
 uint64_t world_{},region_{};
 uint32_t count_{};
public:
 bool configure(uint64_t world,uint64_t region,const double (&eye)[3],double spacing,uint32_t side,uint32_t levels,uint64_t budget){
  if(!std::isfinite(spacing)||spacing<=0||side<2||side>128||!levels||levels>16)return false;
  uint64_t volume=uint64_t(side)*side*side,total=volume*levels;
  if(total>UINT32_MAX||total>budget/sizeof(HybridDirectionalProbe))return false;
  std::vector<HybridProbeLevel> next;
  for(uint32_t l=0;l<levels;++l){
   HybridProbeLevel v{};v.spacing=std::ldexp(spacing,int(l));v.side=side;v.offset=uint32_t(volume*l);
   if(!std::isfinite(v.spacing))return false;
   for(unsigned a=0;a<3;++a){
    double q=std::floor(eye[a]/v.spacing);
    if(!std::isfinite(q)||q< -0x1p62||q>=0x1p62)return false;
    v.origin[a]=int64_t(q)-int64_t(side/2);
   }
   next.push_back(v);
  }
  levels_.swap(next);world_=world;region_=region;count_=uint32_t(total);return true;
 }
 std::optional<uint32_t> index(uint32_t l,const std::array<int64_t,3>& p)const{
  if(l>=levels_.size())return std::nullopt;
  const auto& v=levels_[l];uint64_t d[3];
  for(unsigned a=0;a<3;++a){if(p[a]<v.origin[a])return std::nullopt;
   d[a]=uint64_t(p[a])-uint64_t(v.origin[a]);if(d[a]>=v.side)return std::nullopt;}
  return v.offset+uint32_t((d[2]*v.side+d[1])*v.side+d[0]);
 }
 std::optional<std::vector<HybridProbeRemap>> overlap(const HybridProbeClipmap& old,uint64_t budget)const{
  std::vector<HybridProbeRemap> result;
  if(world_!=old.world_||region_!=old.region_)return result;
  for(uint32_t l=0;l<levels_.size()&&l<old.levels_.size();++l){
   const auto& v=levels_[l];if(v.spacing!=old.levels_[l].spacing)continue;
   for(uint32_t z=0;z<v.side;++z)for(uint32_t y=0;y<v.side;++y)for(uint32_t x=0;x<v.side;++x){
    auto p=v.origin;p[0]+=x;p[1]+=y;p[2]+=z;auto src=old.index(l,p);
    if(!src)continue;
    if(result.size()>=budget/sizeof(HybridProbeRemap))return std::nullopt;
    result.push_back({*src,v.offset+(z*v.side+y)*v.side+x});
   }
  }
  return result;
 }
 const std::vector<HybridProbeLevel>& levels()const{return levels_;}
 uint32_t count()const{return count_;}
};
// Coordinates are regional metric coordinates. Host certifies frame identity,
// invalidates lighting revisions and copies only between distinct snapshots.
}
