#pragma once
#include <array>
#include <cstdint>
#include <cmath>
#include <map>
#include <tuple>
#include <limits>
namespace aiverse::render::hybrid {
struct SdfBrickKey {
 uint64_t world{};
 uint32_t level{};
 int64_t x{},y{},z{};
 bool operator<(const SdfBrickKey& b)const{
  return std::tie(world,level,x,y,z)<std::tie(b.world,b.level,b.x,b.y,b.z);
 }
};
// Samples are cell-centered, distances in world metres. Unknown space is
// explicitly absent, never interpreted as empty space by a tracer.
struct SdfBrick {
 static constexpr uint32_t side=8;
 std::array<float,side*side*side> distance{};
 uint64_t revision{};
};
class SparseSdfWorld {
 std::map<SdfBrickKey,SdfBrick> bricks_;
 uint64_t budget_{};
public:
 explicit SparseSdfWorld(uint64_t budget):budget_(budget){}
 uint64_t payloadBytes()const{return uint64_t(bricks_.size())*sizeof(SdfBrick);}
 bool publish(const SdfBrickKey& key,const SdfBrick& brick){
  if(!key.world||key.level>=16||!brick.revision)return false;
  for(float d:brick.distance)if(!std::isfinite(d))return false;
  auto it=bricks_.find(key);
  if(it!=bricks_.end()){
   if(brick.revision<=it->second.revision)return false;
   it->second=brick;return true;
  }
  if(bricks_.size()>=budget_/sizeof(SdfBrick))return false;
  bricks_.emplace(key,brick);return true;
 }
 const SdfBrick* find(const SdfBrickKey& key)const{
  auto it=bricks_.find(key);return it==bricks_.end()?nullptr:&it->second;
 }
 bool erase(const SdfBrickKey& key,uint64_t revision){
  auto it=bricks_.find(key);
  if(it==bricks_.end()||revision<=it->second.revision)return false;
  bricks_.erase(it);return true;
 }
 void clearWorld(uint64_t world){
  for(auto it=bricks_.begin();it!=bricks_.end();)
   if(it->first.world==world)it=bricks_.erase(it);else ++it;
 }
};
}
