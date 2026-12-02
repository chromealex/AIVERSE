#pragma once
#include "LumaWeaveHybridSdfHeightfield.h"
namespace aiverse::render::hybrid {
class SdfHeightPyramid {
 struct Range {double lo,hi;};
 struct Level {uint32_t nx,nz;std::vector<Range> cells;};
 std::vector<Level> levels_;
 double x_{},z_{},step_{};
 uint32_t nx_{},nz_{};
public:
 bool build(uint32_t nx,uint32_t nz,double x,double z,double step,
 const std::vector<double>& heights,uint64_t budget){
  if(nx<2||nz<2||uint64_t(nx)*nz!=heights.size()||!std::isfinite(x)||!std::isfinite(z)||
   !std::isfinite(step)||step<=0||!std::isfinite(x+(nx-1)*step)||!std::isfinite(z+(nz-1)*step))return false;
  for(double h:heights)if(!std::isfinite(h))return false;
  std::vector<Level> next;
  uint32_t w=nx-1,h=nz-1;
  for(;;){
   uint64_t count=uint64_t(w)*h;
   if(count>budget/sizeof(Range)||count>SIZE_MAX/sizeof(Range))return false;
   budget-=count*sizeof(Range);
   Level l{w,h,{}};l.cells.resize(size_t(count));
   for(uint32_t j=0;j<h;++j)for(uint32_t i=0;i<w;++i){
    Range r{INFINITY,-INFINITY};
    auto add=[&](double lo,double hi){r.lo=std::min(r.lo,lo);r.hi=std::max(r.hi,hi);};
    if(next.empty()){
     size_t k=size_t(j)*nx+i;
     for(double v:{heights[k],heights[k+1],heights[k+nx],heights[k+nx+1]})add(v,v);
    }else{
     const auto& p=next.back();
     for(uint32_t dz=0;dz<2;++dz)for(uint32_t dx=0;dx<2;++dx){
      uint64_t a=uint64_t(i)*2+dx,b=uint64_t(j)*2+dz;
      if(a<p.nx&&b<p.nz){auto q=p.cells[size_t(b)*p.nx+size_t(a)];add(q.lo,q.hi);}
     }
    }
    l.cells[size_t(j)*w+i]=r;
   }
   next.push_back(std::move(l));
   if(w==1&&h==1)break;
   w=w/2+w%2;h=h/2+h%2;
  }
  levels_.swap(next);nx_=nx;nz_=nz;x_=x;z_=z;step_=step;return true;
 }
 // Minimum distance to enclosing cell AABBs at selected hierarchy level.
 // Coarse levels remain conservative; budget exhaustion returns unknown.
 std::optional<double> lowerDistance(SdfVec3 p,uint32_t level,uint64_t visits)const{
  if(!p.finite()||level>=levels_.size())return std::nullopt;
  const auto& l=levels_[level];if(l.cells.size()>visits)return std::nullopt;
  double span=std::ldexp(step_,int(level)),best=INFINITY;
  auto axis=[](double v,double lo,double hi){return std::max({lo-v,v-hi,0.0});};
  for(uint32_t j=0;j<l.nz;++j)for(uint32_t i=0;i<l.nx;++i){
   const auto& r=l.cells[size_t(j)*l.nx+i];
   double dx=axis(p.x,x_+i*span,x_+std::min((double(i)+1)*span,(nx_-1)*step_));
   double dz=axis(p.z,z_+j*span,z_+std::min((double(j)+1)*span,(nz_-1)*step_));
   best=std::min(best,std::hypot(dx,axis(p.y,r.lo,r.hi),dz));
  }
  return std::isfinite(best)?std::optional<double>(best):std::nullopt;
 }
 // Refine nearest bounds first; unvisited frontier remains a valid lower bound.
 std::optional<double> adaptiveLowerDistance(SdfVec3 p,uint32_t targetLevel,uint64_t visits)const{
  if(!p.finite()||targetLevel>=levels_.size()||!visits)return std::nullopt;
  struct Item {uint32_t level,i,j;double d;};
  auto distance=[&](uint32_t level,uint32_t i,uint32_t j){
   const auto& l=levels_[level];const auto& r=l.cells[size_t(j)*l.nx+i];
   double span=std::ldexp(step_,int(level));
   auto axis=[](double v,double lo,double hi){return std::max({lo-v,v-hi,0.0});};
   return std::hypot(axis(p.x,x_+i*span,x_+std::min((double(i)+1)*span,(nx_-1)*step_)),
    axis(p.y,r.lo,r.hi),axis(p.z,z_+j*span,z_+std::min((double(j)+1)*span,(nz_-1)*step_)));
  };
  auto cmp=[](const Item& a,const Item& b){return a.d>b.d;};
  uint32_t top=uint32_t(levels_.size()-1);
  std::vector<Item> heap{{top,0,0,distance(top,0,0)}};
  uint64_t used=1;
  while(!heap.empty()){
   auto a=heap.front();
   if(!std::isfinite(a.d))return std::nullopt;
   if(a.level==targetLevel||visits-used<4)return a.d;
   std::pop_heap(heap.begin(),heap.end(),cmp);heap.pop_back();
   const auto& child=levels_[a.level-1];
   for(uint32_t dz=0;dz<2;++dz)for(uint32_t dx=0;dx<2;++dx){
    uint64_t i=uint64_t(a.i)*2+dx,j=uint64_t(a.j)*2+dz;
    if(i>=child.nx||j>=child.nz)continue;
    double d=distance(a.level-1,uint32_t(i),uint32_t(j));if(!std::isfinite(d))return std::nullopt;
    heap.push_back({a.level-1,uint32_t(i),uint32_t(j),d});std::push_heap(heap.begin(),heap.end(),cmp);++used;
   }
  }
  return std::nullopt;
 }
 // Caller supplies the complete updated height snapshot and inclusive
 // changed vertex rectangle. Changes outside that rectangle are forbidden.
 bool update(const std::vector<double>& heights,uint32_t x0,uint32_t z0,uint32_t x1,uint32_t z1,uint64_t budget){
  if(levels_.empty()||heights.size()!=uint64_t(nx_)*nz_||x0>x1||z0>z1||x1>=nx_||z1>=nz_)return false;
  uint32_t a=x0?x0-1:0,b=z0?z0-1:0,c=std::min(x1,nx_-2),d=std::min(z1,nz_-2);
  auto fits=[&](){
   uint32_t i=a,j=b,k=c,m=d;
   for(const auto& l:levels_){
    uint64_t count=uint64_t(k-i+1)*(m-j+1);
    if(k>=l.nx||m>=l.nz||count>budget)return false;
    budget-=count;i/=2;j/=2;k/=2;m/=2;
   }
   return true;
  };
  if(!fits())return false;
  for(uint32_t j=b;j<=d+1;++j)for(uint32_t i=a;i<=c+1;++i)
   if(!std::isfinite(heights[size_t(j)*nx_+i]))return false;
  for(size_t level=0;level<levels_.size();++level){
   auto& l=levels_[level];
   for(uint32_t j=b;j<=d;++j)for(uint32_t i=a;i<=c;++i){
    Range r{INFINITY,-INFINITY};
    auto add=[&](double lo,double hi){r.lo=std::min(r.lo,lo);r.hi=std::max(r.hi,hi);};
    if(!level){
     size_t k=size_t(j)*nx_+i;
     for(double h:{heights[k],heights[k+1],heights[k+nx_],heights[k+nx_+1]})add(h,h);
    }else{
     const auto& p=levels_[level-1];
     for(uint32_t dz=0;dz<2;++dz)for(uint32_t dx=0;dx<2;++dx){
      uint64_t u=uint64_t(i)*2+dx,v=uint64_t(j)*2+dz;
      if(u<p.nx&&v<p.nz){auto q=p.cells[size_t(v)*p.nx+size_t(u)];add(q.lo,q.hi);}
     }
    }
    l.cells[size_t(j)*l.nx+i]=r;
   }
   a/=2;b/=2;c/=2;d/=2;
  }
  return true;
 }
 size_t levels()const{return levels_.size();}
};
}
