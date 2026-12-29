#include "engine/nav/GraphHierarchy.h"
#include "engine/nav/GraphRegionCache.h"
#include <cstdio>
#include <cstring>
#include <chrono>
using namespace nemi;
struct H{uint64_t h=1469598103934665603ull;void add(uint64_t v){h=(h^v)*1099511628211ull;h^=h>>29;}};
struct Rng{uint64_t s;explicit Rng(uint64_t seed):s(seed*0x9e3779b97f4a7c15ull+1){}uint32_t below(uint32_t n){s^=s<<13;s^=s>>7;s^=s<<17;return uint32_t(s>>11)%n;}};
struct G{uint32_t w,h;std::vector<uint8_t> cost;std::vector<uint32_t> jump;
 size_t size()const{return cost.size();} bool passable(uint32_t n)const{return n<cost.size()&&cost[n];}
 void neighbors(uint32_t n,std::vector<nav::GraphEdge>&o)const{o.clear();int x=n%w,y=n/w;const int dx[8]={1,-1,0,0,1,1,-1,-1},dy[8]={0,0,1,-1,1,-1,1,-1};
  for(int k=0;k<8;++k){int a=x+dx[k],b=y+dy[k];if(a<0||b<0||a>=int(w)||b>=int(h))continue;uint32_t m=uint32_t(b)*w+a;if(cost[m])o.push_back({m,cost[m]*(k>=4?14u:10u)});}
  if(jump[n]&&cost[jump[n]])o.push_back({jump[n],25});}};
void route(H&h,const nav::GraphRoute&r){h.add(r.reached);if(!r.reached)return;h.add(r.cost);for(auto n:r.nodes)h.add(n);}
int main(int c,char**){H h;auto t0=std::chrono::steady_clock::now();
 for(uint64_t seed=1;seed<=8;++seed){Rng r(seed);G g;g.w=30+uint32_t(seed)*7;g.h=30;g.cost.resize(g.w*g.h);g.jump.resize(g.w*g.h);
  auto draw=[&](uint32_t i){g.cost[i]=r.below(4)==0?0:1+r.below(seed%2?1:4);g.jump[i]=r.below(40)==0?r.below(g.w*g.h):0;if(g.jump[i]==i)g.jump[i]=0;};
  for(uint32_t i=0;i<g.w*g.h;++i)draw(i);
  const uint32_t w=g.w,n=w*g.h;auto any=[&]{return r.below(n);};
  for(int q=0;q<60;++q){uint32_t a=any(),b=any();route(h,nav::findGraphDijkstra(g,a,b,q%5?100000:200));
   route(h,nav::findGraphAStar(g,a,b,q%7?100000:150,[w](uint32_t u,uint32_t v){uint32_t x=std::abs(int(u%w)-int(v%w)),y=std::abs(int(u/w)-int(v/w));return 10*(x+y)-6*std::min(x,y);}));
   nav::GraphHierarchyStats st;route(h,nav::findGraphHierarchical(g,a,b,q%9?100000:120,[w](uint32_t u){return uint64_t((u%w)/8)*1000+(u/w)/8;},&st,q%11?65536:7));h.add(st.clusters);h.add(st.portalEdges);h.add(st.usedHierarchy);}
  uint32_t g1=any(),g2=any();auto f=nav::buildGraphFlow(g,{g1,g2},seed%3?65536:500);for(size_t i=0;i<n;++i){h.add(f.values[i]);h.add(uint64_t(int64_t(int32_t(f.next[i]))));}
  nav::GraphRegionCache k(65536,4);k.build(g,[w](uint32_t u){return uint64_t((u%w)/6)*1000+(u/w)/6;});
  uint32_t goals[6];for(auto&x:goals)x=any();
  for(int round=0;round<4;++round){
   for(int q=0;q<30;++q){uint32_t a=any(),b=goals[r.below(6)];const uint32_t most=q%6?100000:25;route(h,k.astar(a,b,most));route(h,k.hpa(a,b,most));route(h,k.flow(a,b,most));}
   std::vector<uint32_t> dirty;for(int q=0;q<20;++q){uint32_t i=any();draw(i);for(int dy=-1;dy<=1;++dy)for(int dx=-1;dx<=1;++dx){int x=int(i%w)+dx,y=int(i/w)+dy;if(x>=0&&y>=0&&x<int(w)&&y<30)dirty.push_back(y*w+x);}for(uint32_t j=0;j<n;++j)if(g.jump[j]==i)dirty.push_back(j);}
   k.refresh(g,dirty);auto s=k.stats();h.add(s.changedNodes);h.add(s.portalRebuilds);h.add(s.flowBuilds);h.add(s.flowHits);h.add(s.regions);}
 }
 std::printf("0x%llx %.1f ms\n",(unsigned long long)h.h,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t0).count());}
