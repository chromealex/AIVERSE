
#include "old/cloth/Cloth.h"

#include "engine/cloth/Cloth.h"
#include <random>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
using namespace nemi;namespace A=nemi::oldcloth;namespace B=nemi::cloth;
int main(int c,char**v){std::mt19937 r(c>1?atoi(v[1]):1);auto f=[&](float a,float b){return a+(b-a)*float(r()%10000)/10000;};long steps=0;double worst=0;
 for(int k=0;k<30;++k){A::Settings s;s.cells=2+r()%14;s.substeps=1+r()%3;s.iterations=1+r()%5;s.width=f(.5,4);s.height=f(.5,4);s.mass=f(.05,2);s.stretchCompliance=f(0,1e-5);s.bendCompliance=f(0,.01);s.damping=f(0,3);s.thickness=f(0,.05);B::Settings t;std::memcpy(&t,&s,sizeof s);
  auto g=std::make_shared<const A::Grid>(s);auto h=std::make_shared<const B::Grid>(t);if(g->edges.size()!=h->edges.size()||std::memcmp(g->rest.data(),h->rest.data(),g->rest.size()*12))return puts("DIFF grid"),1;for(size_t i=0;i<g->edges.size();++i){auto a=g->edges[i];auto b=h->edges[i];if(a.a!=b.a||a.b!=b.b||a.rest!=b.rest||a.compliance!=b.compliance||a.bend!=b.bend)return puts("DIFF edge"),1;}
  A::Cloth x(g);B::Cloth y(h);std::vector<A::Capsule> ca;std::vector<B::Capsule> cb;for(int i=r()%5;i--;){A::Capsule q{{f(-1,4),f(-4,1),f(-1,1)},{f(-1,4),f(-4,1),f(-1,1)},f(.05,1)};if(r()%3==0)q.b=q.a;if(r()%10==0)q.radius=NAN;ca.push_back(q);B::Capsule w{q.a,q.b,q.radius};cb.push_back(w);}
  A::Environment ea;B::Environment eb;ea.wind=eb.wind={f(-3,3),f(-3,3),f(-3,3)};ea.floor=eb.floor=f(-4,0);ea.capsules=ca;eb.capsules=cb;
  for(int i=0;i<120;++i,++steps){if(i%30==7){Vec: render::float3 o{f(-.3,.3),f(-.3,.3),f(-.3,.3)};x.movePins(o);y.movePins(o);}if(i%40==9)x.windScale=y.windScale=f(0,2);float dt=r()%4?1/60.f:f(-.001,.1);x.step(dt,ea);y.step(dt,eb);
   if(x.sleeping()!=y.sleeping())return printf("DIFF sleep %d\n",i),1;for(size_t j=0;j<x.positions().size();++j){auto a=x.positions()[j];auto b=y.positions()[j];if(!(a.x==b.x&&a.y==b.y&&a.z==b.z)){printf("DIFF round %d step %d point %zu %g %g dt %g\n",k,i,j,a.x-b.x,a.y-b.y,dt);return 1;}}
   if(x.maxStretch()!=y.maxStretch()||x.healthy()!=y.healthy())return puts("DIFF stretch"),1;}}
 printf("same %ld steps\n",steps);
 A::Cloth x(std::make_shared<const A::Grid>(A::Settings{}));B::Cloth y(std::make_shared<const B::Grid>(B::Settings{}));A::Capsule q{{1,-2,0},{2,-2,0},.4f};B::Capsule w{{1,-2,0},{2,-2,0},.4f};A::Environment ea;B::Environment eb;ea.capsules={&q,1};eb.capsules={&w,1};
 auto T=[&](const char*n,auto F){auto t=std::chrono::steady_clock::now();for(int i=0;i<200;++i)F();printf("%s %.3f ms\n",n,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count()/200);};
 for(int i=0;i<2;++i){T("old",[&]{x.step(1/60.f,ea);x.wake();});T("new",[&]{y.step(1/60.f,eb);y.wake();});}}
