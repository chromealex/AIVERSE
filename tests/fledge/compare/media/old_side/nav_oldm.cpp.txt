#include "engine/nav/NavMesh.h"
#include <cstdio>
#include <chrono>
using namespace nemi;
struct H{uint64_t h=1469598103934665603ull;void add(uint64_t v){h=(h^v)*1099511628211ull;h^=h>>29;} void s(Real v){add(q16(v));} void p(Vec3 v){s(v.x);s(v.y);s(v.z);}};
struct Rng{uint64_t s;explicit Rng(uint64_t seed):s(seed*0x9e3779b97f4a7c15ull+1){}uint32_t below(uint32_t n){s^=s<<13;s^=s>>7;s^=s<<17;return uint32_t(s>>11)%n;}};
struct Board{int w,d;std::vector<uint8_t> low,high,area;
 void spans(int32_t x,int32_t z,std::vector<nav::Span>&o)const{size_t i=size_t(z)*w+x;if(low[i])o.push_back({Real::fromRatio(low[i]-1,4),area[i]});if(high[i])o.push_back({Real::fromInt(4),0});}
 bool link(int32_t x,int32_t z,uint32_t i,int32_t u,int32_t v,uint32_t j)const{std::vector<nav::Span>a,b;spans(x,z,a);spans(u,v,b);return i<a.size()&&j<b.size()&&fxAbs(a[i].y-b[j].y)<=Real::fromRatio(1,4);}};
void look(H&h,const nav::Mesh&m){h.add(m.rectCount());h.add(m.revision());for(size_t i=0;i<m.tileCount();++i){auto t=m.tileInfo(i);h.add(t.spans);h.add(t.merged);h.add(t.coarse);}
 for(uint32_t i=0;i<m.rectCount();++i){auto&r=m.rect(i);h.add(r.x0);h.add(r.z0);h.add(r.x1);h.add(r.z1);h.s(r.y);h.add(r.area);for(auto&p:m.portals(i)){h.add(p.tile);h.add(p.rect);h.add(p.side);h.add(p.solid);h.add(int64_t(p.pushLo));h.add(int64_t(p.pushHi));h.s(p.fixed);h.s(p.lo);h.s(p.hi);h.s(p.y);}for(auto n:m.neighbors(i))h.add(n);}}
int main(){H h;auto t0=std::chrono::steady_clock::now();double b=0,f=0;auto ms=[&]{return std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t0).count();};
 for(uint64_t seed=1;seed<=6;++seed){Rng r(seed);Board g{70,50};const size_t n=70*50;g.low.resize(n);g.high.resize(n);g.area.resize(n);
  for(auto&c:g.low)c=1;for(int k=0;k<70+int(seed)*20;++k){int x=r.below(70),z=r.below(50),l=3+r.below(12);for(int t=0;t<l;++t){int u=k%2?x+t:x,v=k%2?z:z+t;if(u<70&&v<50)g.low[v*70+u]=k%7==3?1+r.below(3):0;}}
  for(int z=10;z<20;++z)for(int x=20;x<45;++x)g.high[z*70+x]=1;for(int z=30;z<45;++z)for(int x=5;x<25;++x)g.area[z*70+x]=1;
  nav::Config c;c.width=70;c.depth=50;c.tile=seed%2?16:32;c.flat=seed%3!=0;c.originX=Real::fromInt(-9);c.originZ=Real::fromRatio(int(seed),3);c.cell=Real::fromRatio(2+int(seed)%2,2);if(seed>=4)c.maxRectRatio=Real::fromRatio(1,5);
  nav::Mesh m;double a=ms();if(!m.build(g,c))return 1;b+=ms()-a;
  std::vector<Real> prices{Real::fromInt(1),Real::fromInt(3)};
  auto pt=[&]{Real x=c.originX+c.cell*int64_t(0)+Real::fromRatio(int64_t(r.below(70*6)),4);Real z=c.originZ+Real::fromRatio(int64_t(r.below(50*6)),4);return Vec3{x,r.below(5)?Real{}:Real::fromInt(4),z};};
  for(int round=0;round<3;++round){look(h,m);
   std::vector<nav::MeshLink> ls;for(int k=0;k<5*round;++k){nav::MeshLink l;l.from=pt();l.to=pt();l.cost=k%3?Real::fromInt(int(r.below(9))):Real{};l.bidirectional=k%2;l.enabled=k!=4;l.area=k==3?2:0;ls.push_back(l);}m.setLinks(ls);
   a=ms();
   for(int q=0;q<120;++q){nav::Query w;w.bestCorridor=q%2;w.maxVisits=q%9?8192:12;w.areaCost=q%3?&prices:nullptr;w.areaMask=q%5?~0ull:~2ull;if(q%4==0)w.margin=Real::fromRatio(1,5);
    Vec3 x=pt(),y=pt();auto at=m.locate(x);h.add(at?*at:uint64_t(-1));std::vector<Vec3> o;std::vector<uint32_t> cor,via;bool ok=m.findPath(x,y,w,o,&cor,&via);h.add(ok);if(ok){for(auto p:o)h.p(p);for(auto i:cor)h.add(i);for(auto i:via)h.add(int64_t(int32_t(i)));}
    nav::Route t;ok=m.findRoute(x,y,w,t);h.add(ok);h.add(m.lastVisits());if(ok){h.s(t.cost);for(auto&l:t.legs){h.add(int64_t(int32_t(l.link)));h.add(l.reverse);for(auto p:l.points)h.p(p);}for(auto i:t.corridor)h.add(i);for(auto i:t.via)h.add(int64_t(int32_t(i)));}}
   f+=ms()-a;
   for(int k=0;k<6;++k){int x=r.below(70),z=r.below(50);g.low[z*70+x]=r.below(3);m.markDirty(x-1,z-1,x+1,z+1);}h.add(m.locate(pt()).has_value());m.refresh(g);}
 }
 std::printf("0x%llx build %.1f find %.1f ms\n",(unsigned long long)h.h,b,f);}
