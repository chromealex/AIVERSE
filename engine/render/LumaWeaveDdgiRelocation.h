#pragma once
#include <array>
#include <cmath>
#include <algorithm>
namespace aiverse::render::hybrid {
struct DdgiRelocationResult {
 std::array<double,3> offset{};
 bool moved{},known{};
};
// Sample callback returns optional unsigned clearance in grid-local units.
// This policy improves clearance, but cannot classify inside/outside.
template<class Sample>
DdgiRelocationResult relocateDdgiProbe(const std::array<double,3>& base,
 const std::array<double,3>& previous,double spacing,double clearance,Sample sample){
 DdgiRelocationResult result{previous,false,false};
 if(!std::isfinite(spacing)||spacing<=0||!std::isfinite(clearance)||clearance<=0)return result;
 double limit=spacing*.45,step=spacing*.15;
 auto norm=[](const auto& a){return std::hypot(a[0],a[1],a[2]);};
 for(int i=0;i<3;++i)if(!std::isfinite(base[i])||!std::isfinite(previous[i]))return result;
 if(norm(previous)>limit)return result;
 auto evaluate=[&](const std::array<double,3>& off){
  return sample(std::array<double,3>{base[0]+off[0],base[1]+off[1],base[2]+off[2]});
 };
 auto initial=evaluate(previous);
 if(!initial||!std::isfinite(*initial)||*initial<0)return result;
 result.known=true;double best=*initial;
 for(int iteration=0;iteration<3&&best<clearance;++iteration){
  auto center=result.offset,next=center;double score=best;
  for(int axis=0;axis<3;++axis)for(int sign:{-1,1}){
   auto candidate=center;candidate[axis]+=sign*step;
   if(norm(candidate)>limit)continue;
   auto d=evaluate(candidate);
   if(d&&std::isfinite(*d)&&*d>score+spacing*.0001){score=*d;next=candidate;}
  }
  if(score<=best)break;
  best=score;result.offset=next;result.moved=true;
 }
 return result;
}
}
