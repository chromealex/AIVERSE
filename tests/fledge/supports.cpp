// What holds a structure (engine/fledge/supports.fdg) and power in a net (support_graph.fdg) against the digests of the C++ code they came from.
#include "engine/world/FractureEcs.h"
#include "engine/core/GraphPowerAllocation.h"
#include <cstdio>
#include <random>
using namespace nemi;
static uint64_t H; static void h(uint64_t v){H^=v+0x9e3779b97f4a7c15ull+(H<<6)+(H>>2);H*=0xff51afd7ed558ccdull;}
using R=std::mt19937_64; static int below(R& r,int n){return int(r()%uint64_t(n));}
static void nets(R& r,int run,int s){ H=1; int n=below(r,30);
  lib::SupportGraphCache c; lib::GraphPowerAllocation p; std::vector<lib::PowerVertex> v(n); lib::Graph g(n); std::vector<std::pair<size_t,size_t>> e;
  for(int t=0;t<20;++t){
    if(below(r,12)==0){n=below(r,30);v.assign(n,{});g.assign(n,{});e.clear();}
    for(int k=below(r,6);k-->0&&n;){int q=below(r,5);size_t a=below(r,n),b=below(r,n);
      if(q==0)e.push_back({a,b}); if(q==1&&!e.empty())e.erase(e.begin()+below(r,int(e.size())));
      if(q==2)g[a].push_back(b); if(q==3&&!g[a].empty())g[a].erase(g[a].begin()+below(r,int(g[a].size())));
      if(q==4)v[a]={below(r,3)?0:below(r,40),below(r,20),below(r,6)!=0};}
    std::vector<bool> roots(n);for(int i=0;i<n;++i)roots[i]=below(r,8)==0;
    lib::SupportGraphActivity a{}; auto o=c.update(n,roots,e,&a); h(o.has_value()); if(o)for(bool b:*o)h(b); h(a.rebuiltVertices);h(a.rebuiltEdges);h(a.components);for(auto l:c.labels())h(l);
    lib::PowerAllocationActivity pa{}; auto vv=v; if(below(r,15)==0&&n)vv[0].supply=-1; auto w=p.update(vv,g,&pa); h(w.has_value()); if(w)for(bool b:*w)h(b);
    h(pa.components);h(pa.recomputedComponents);h(pa.recomputedVertices);h(pa.topologyVertices);h(pa.generatorTraversals);
    if(below(r,20)==0){c.reset();p.reset();}
  } (void)run;(void)s;}
static void world(R& r,int run,int s){ H=2; World w; std::vector<Entity> m,b; fracture::SupportCache c; std::vector<fracture::Event> old;
  auto mk=[&]{Entity e=w.create();fracture::Member q;q.anchored=below(r,6)==0;q.broken=below(r,25)==0;w.add<fracture::Member>(e,q);if(below(r,3))w.add<fracture::Collapse>(e);m.push_back(e);};
  auto bd=[&]{if(m.size()<2)return;Entity e=w.create();fracture::Bond q;q.first=m[below(r,m.size())];q.second=m[below(r,m.size())];q.strength=1+below(r,20);q.damage=below(r,4)?0:below(r,22);q.enabled=below(r,15)!=0;w.add<fracture::Bond>(e,q);b.push_back(e);};
  for(int i=below(r,40);i-->0;)mk(); for(int i=below(r,90);i-->0;)bd();
  for(uint32_t t=1;t<=24;++t){
    for(int k=below(r,5);k-->0;){int q=below(r,7);
      if(q==0)mk(); if(q==1)bd();
      if(q==2&&!b.empty()){int i=below(r,b.size());w.destroy(b[i]);b.erase(b.begin()+i);}
      if(q==3&&!b.empty())w.get<fracture::Bond>(b[below(r,b.size())]).damage+=below(r,9);
      if(q==4&&!m.empty())w.get<fracture::Member>(m[below(r,m.size())]).broken=true;
      if(q==5&&!m.empty()&&below(r,3)==0){int i=below(r,m.size());w.destroy(m[i]);m.erase(m.begin()+i);}
      if(q==6&&!m.empty())w.get<fracture::Member>(m[below(r,m.size())]).anchored^=true;}
    lib::SupportGraphActivity a{}; h(fracture::advance(w,t,c,&a)); h(a.rebuiltVertices);h(a.rebuiltEdges);h(a.components);
    auto ev=fracture::pending(w); for(auto& e:ev){h(e.entity.packed());h(e.key);h(e.tick);if(below(r,3)==0){h(fracture::acknowledge(w,e));old.push_back(e);}}
    if(!old.empty()&&below(r,2)){const auto was=old[below(r,old.size())];h(fracture::rearmAfterRepair(w,was,t+below(r,2)));}
    for(auto e:m){auto& q=w.get<fracture::Member>(e);h(q.anchored+2*q.broken+4*q.detached);if(auto* x=w.tryGet<fracture::Collapse>(e)){h(x->eventKey);h(x->detachedTick);h(uint64_t(x->delivery));}}
  } (void)run;(void)s;}
int main(int argc,char**){int bad=0;
 struct Case{const char* name;void(*run)(R&,int,int);uint64_t was;};
 const Case all[]={
  {"nets",nets,0x9c34527f2730575a},
  {"structures",world,0x4328b819adb31e4d},
 };
 for(const auto& a:all){uint64_t sum=0;for(int i=0;i<800;++i){R r(uint64_t(78)<<32|unsigned(i));a.run(r,i,0);sum=sum*0x100000001b3ull^H;}
  if(argc>1)std::printf("%s %016llx\n",a.name,(unsigned long long)sum);else if(sum!=a.was){std::printf("supports: %s is %016llx\n",a.name,(unsigned long long)sum);++bad;}}
 if(argc<2&&!bad)std::printf("supports ok\n");return bad?1:0;}
