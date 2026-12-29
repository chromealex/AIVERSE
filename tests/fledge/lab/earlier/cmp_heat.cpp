#include "engine/world/heat/HeatField.h"
#include "old/heat/HeatField.h"
#include "engine/core/Archive.h"
#include <chrono>
#include <cstdio>
#include <random>
#include <cstring>
using namespace nemi;
template<class F> std::string bytes(F& f){ std::string b; Archive a(&b); io(a,f); return b; }
int main(int argc,char**argv){
  std::mt19937 r(argc>1?atoi(argv[1]):1); auto u=[&](float a,float b){return a+(b-a)*float(r()%100000)/100000;};
  int bad=0; long steps=0; heat::HeatReport all{};
  for(int round=0;round<400&&!bad;++round){
    heat::HeatConfig c; c.size={1+int(r()%30),1+int(r()%14),1+int(r()%30)}; c.cell=u(.01f,.6f); c.seconds=u(.005f,.2f); c.speed=std::pow(10.f,u(0,4)); c.ambient=u(0,2500); c.airExchange=u(0,60); c.warmGround=r()&1; c.drains=r()&1;
    oldheat::HeatConfig o; static_assert(sizeof o==sizeof c); std::memcpy((void*)&o,&c,sizeof c);
    heat::HeatField a(c); oldheat::HeatField b(o);
    for(int i=0;i<12;++i){ std::array<int,3> at{int(r()%34)-3,int(r()%18)-3,int(r()%34)-3},s{int(r()%14),int(r()%9),int(r()%14)}; const char*m=r()%8?heat::materials()[r()%13].name:r()%2?"air":"water"; float k=u(-10,4100); if(a.box(at,s,m,k)!=b.box(at,s,m,k))bad=1; }
    for(int i=0;i<40&&!bad;++i){
      if(r()%3==0){a.calm();b.calm(); heat::HeatAir h{{u(-3,30),u(-3,14),u(-3,30)},u(0,9),u(-50,4200),u(0,300)}; oldheat::HeatAir g; std::memcpy(&g,&h,sizeof h); a.air(h);b.air(g);}
      if(r()%9==0){float k=u(-9,4100);a.setAmbient(k);b.setAmbient(k);}
      if(r()%5==0){int x=r()%32,y=r()%15,z=r()%32,m=r()%15;float k=u(0,4000);a.set(x,y,z,m,k);b.set(x,y,z,m,k);}
      auto p=a.step(); auto q=b.step(); ++steps; if(std::memcmp(&p,&q,sizeof p))bad=2;
      all.melted+=p.melted;all.frozen+=p.frozen;all.boiled+=p.boiled;all.moved+=p.moved;all.fell+=p.fell;all.drained+=p.drained;
      if(bytes(a)!=bytes(b)||a.checksum()!=b.checksum()||a.version()!=b.version()||a.passes()!=b.passes())bad=3;
      for(size_t k=0;k<a.cells();++k)if(a.airTemperature()[k]!=b.airTemperature()[k]||a.airFlow()[k]!=b.airFlow()[k])bad=4;
      for(int k=0;k<20;++k){int x=r()%31,y=r()%15,z=r()%31; if(a.kelvin(x,y,z)!=b.kelvin(x,y,z)||a.solid(x,y,z)!=b.solid(x,y,z))bad=5;}
    }
    if(bad)printf("round %d bad %d\n",round,bad);
  }
  printf("%s: %ld steps, melted %d frozen %d boiled %d moved %d fell %d drained %d\n",bad?"DIFFERENT":"same",steps,all.melted,all.frozen,all.boiled,all.moved,all.fell,all.drained);
  auto bench=[&](auto f,const char*n){ f.box({10,0,10},{70,20,70},"ice",263); f.box({10,0,30},{70,20,10},"iron",1500); auto t=[]{return std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count();};
    double x=t(); for(int i=0;i<40;++i)f.conduct(); double y=t(); for(int i=0;i<40;++i)f.settle(); double z=t(); float s=0; for(int k=0;k<96*96*32;++k)s+=f.kelvin(k%96,k/96%32,k/3072); double w=t();
    printf("%s: conduct %.2f ms, settle %.2f ms, kelvin %.0f ns (%g)\n",n,(y-x)/40,(z-y)/40,(w-z)*1e6/(96*96*32),s); };
  heat::HeatConfig c;c.size={96,32,96}; oldheat::HeatConfig o; std::memcpy((void*)&o,&c,sizeof c);
  for(int i=0;i<2;++i){bench(oldheat::HeatField(o),"old");bench(heat::HeatField(c),"new");}
  return bad;
}
