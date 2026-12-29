#include "engine/nav/VolumeNavigation.h"
#include <cstdio>
#include <chrono>
using namespace nemi;
struct H{uint64_t h=1469598103934665603ull;void add(uint64_t v){h=(h^v)*1099511628211ull;h^=h>>29;} void p(Vec3 v){add(q16(v.x));add(q16(v.y));add(q16(v.z));}};
struct Rng{uint64_t s;explicit Rng(uint64_t seed):s(seed*0x9e3779b97f4a7c15ull+1){}uint32_t below(uint32_t n){s^=s<<13;s^=s>>7;s^=s<<17;return uint32_t(s>>11)%n;}};
struct Box{Vec3 min,max;};
int main(){H h;auto t0=std::chrono::steady_clock::now();
 for(uint64_t seed=1;seed<=6;++seed){Rng r(seed);
  auto num=[&](int lo,int hi,int d){return Real::fromRatio(int64_t(lo)*d+r.below((hi-lo)*d),d);};
  auto pt=[&](int lo,int hi,int d){Real x=num(lo,hi,d),y=num(lo,hi/2,d),z=num(lo,hi,d);return Vec3{x,y,z};};
  Vec3 low{Real::fromInt(-3),Real::fromRatio(1,3),Real::fromInt(int(seed))};Vec3 size{Real::fromInt(30),Real::fromInt(12+int(seed)),Real::fromInt(25)};
  const Real cell=Real::fromRatio(3+int(seed)%3,3);std::vector<Box> bs;for(int i=0;i<40;++i){Vec3 a=low+pt(-4,34,7);Vec3 d=pt(0,8,5);bs.push_back({a,a+d});}
  auto g=*nav::buildVolumeGrid<Box>(low,low+size,cell,Real::fromRatio(int(seed),9),bs);
  h.add(g.nx);h.add(g.ny);h.add(g.nz);for(auto b:g.blocked)h.add(b);
  const uint32_t n=g.blocked.size();std::vector<nav::GridLink> ls;
  for(int k=0;k<6;++k){nav::GridLink l;l.from=r.below(n);l.to=r.below(n);if(l.from==l.to)l.to=(l.to+1)%n;l.cost=15+r.below(50);l.bidirectional=k%2;l.enabled=k!=4;ls.push_back(l);}
  nav::GridLinks L(n,ls);
  for(int i=0;i<200;++i){uint32_t c=r.below(n);h.p(nav::volumeCenter(g,nav::volumeCellAt(g,c)));Vec3 a=low+pt(-1,31,11),b=low+pt(-1,31,11);h.add(nav::volumeLineClear(g,a,b));auto at=nav::volumeCellOf(g,a);h.add(at?g.index(at->x,at->y,at->z):uint64_t(-1));}
  for(int q=0;q<60;++q){Vec3 a=low+pt(0,30,2),b=low+pt(0,30,2);auto w=nav::findVolumePath(g,a,b,q%5?200000:60,q%3,q%2?&L:nullptr);
   if(!w){h.add(97);continue;}h.add(w->expanded);h.add(w->partial);for(auto&p:w->points)h.p(p);for(auto c:w->cells)h.add(c);for(auto l:w->viaLink)h.add(l);}
 }
 std::printf("0x%llx %.1f ms\n",(unsigned long long)h.h,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t0).count());}
