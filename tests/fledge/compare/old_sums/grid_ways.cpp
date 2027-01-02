#include <vector>
#include "engine/core/Fixed.h"
#include "engine/spatial/FixedGridRay.h"
#include "engine/spatial/FloatCellRange.h"
#include "engine/spatial/GridSegment.h"
#include "engine/spatial/OrderedCellMap.h"
#include <cstdio>
using namespace nemi; using namespace nemi::spatial;
using P=std::array<int64_t,3>;
uint64_t s,h; void reset(){s=88172645463325252ull;h=1469598103934665603ull;}
int64_t nx(){s^=s<<13;s^=s>>7;s^=s<<17;return int64_t(s>>1);}
int64_t to(int64_t n){return nx()%(2*n+1)-n;}
void add(int64_t v){h=(h^uint64_t(v))*1099511628211ull;}
template<class A>void addp(const A&p){for(int i=0;i<3;++i)add(p[i]);}
P pt(int64_t n){int64_t x=to(n),y=to(n),z=to(n);return{x,y,z};}
template<class T>void rays(const char*name){reset();for(int i=0;i<20000;++i){std::array<T,3>f{},w{};
 for(int a=0;a<3;++a){if(i%4==0){f[a]=T::fromInt(int(to(10)));w[a]=T::fromInt(int(to(6)));}
  else{f[a]=fromQ16(to(655360));w[a]=fromQ16(nx()%5==0?0:to(1966080));}}
 auto salt=nx();
 bool hit=walkFixedGridRay<T>(f,w,i%7==0?3:1024,[&](auto&c,auto&b,int ax,int st,T t){addp(c);addp(b);add(ax*4+st);add(q16(t));
  return (int64_t(c[0])*73856093+int64_t(c[1])*19349663+int64_t(c[2])*83492791+salt%1000000)%11==0;});add(hit);}
 printf("%s %llu\n",name,(unsigned long long)h);}
int main(){
 reset();for(int i=0;i<20000;++i){int64_t r=i%5==0?4000000000000000000:1000;P p=pt(r);int64_t size=nx()%(i%5==0?4000000000000000000:300)+1;
  P q;if(i%5==0)q=pt(r);else{P d=pt(700);for(int a=0;a<3;++a)q[a]=p[a]+d[a];}
  int64_t cap=nx()%400;P lo{},hi{};size_t n=0;try{n=boundedCellRange(p,q,size,cap,lo,hi);}catch(...){}
  add(n);if(n){visitCellRange(lo,hi,[&](auto&c){addp(c);});visitCellRangeLastAxisFirst(lo,hi,[&](auto&c){addp(c);});}
  int32_t c=-1;boundedOriginCell(p[0],q[0],size,50,c);add(c);}
 printf("boxes %llu\n",(unsigned long long)h);
 reset();for(int i=0;i<20000;++i){std::array<double,3>l,u,f,sp;for(int a=0;a<3;++a){l[a]=double(to(100000))/64;u[a]=l[a]+double(to(3000)+2800)/64;f[a]=double(to(1000));sp[a]=double(nx()%2000+1);}
  if(i%50==0)u[1]=1./0.;double size=double(nx()%1000+1)/16;
  std::array<int32_t,3>a{},b{};auto n=boundedFloatCellRange(l,u,size,-300,300,12,300,a,b);add(n);addp(a);addp(b);
  std::array<unsigned,3>c{},d{};bool ok=clampedNormalizedFloatCellRange(l,u,f,sp,16u,double(i%3)*.5,c,d);int64_t m=ok;for(int k=0;k<3&&ok;++k)m*=int64_t(d[k])-c[k]+1;add(m);addp(c);addp(d);}
 printf("floats %llu\n",(unsigned long long)h);
 reset();for(int i=0;i<20000;++i){int64_t r=i%7==0?4000000000000000000:i%2==0?12:2000,size=i%7==0?300000000000000000:i%2==0?4:nx()%300+1;P f=pt(r),t=pt(r);
  add(visitSegmentCells(f,t,size,i%11==0?5:4000,[&](auto&c){addp(c);}));}
 printf("segment %llu\n",(unsigned long long)h);
 reset();std::map<std::pair<int64_t,int64_t>,int>all;for(int x=-40;x<40;++x)for(int z=-40;z<40;++z)if(nx()%3==0){int k=int(all.size());all[{x,z}]=k;}
 for(int i=0;i<4000;++i){P f=pt(1500);int w=i%2==0?90:2000;int64_t ex=f[0]+nx()%w,ez=f[2]+nx()%w;std::vector<int>g;visitOrderedCellMap(all,{f[0],f[2]},{ex,ez},30,[&](auto,int k){g.push_back(k);});add(g.size());for(int k:g)add(k);}
 printf("stored %llu\n",(unsigned long long)h);
 rays<Real>("rays");
}
