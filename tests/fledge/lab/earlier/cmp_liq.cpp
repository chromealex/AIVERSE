#include "engine/spatial/GpuNeighborGrid.h"
#define fluid oldfluid
#include "old/fluid/Liqua.h"
#undef fluid
#include "engine/fluid/Liqua.h"
#include <random>
#include <chrono>
#include <cstdio>
#include <cstdlib>
using namespace nemi; namespace A=nemi::oldfluid; namespace B=nemi::fluid;
#define BAD(...) return printf("DIFF " __VA_ARGS__),puts(""),1
template<class S,class X,class Y> bool eq(const X&a,const Y&b){if(a.size()!=b.size())return false;for(size_t i=0;i<a.size();++i)if(!(a[i]==b[i]))return false;return true;}
template<class S> int run(unsigned seed,int rounds){ std::mt19937 r(seed); long steps=0,refused=0; auto q=[&](int lo,int hi,int d){return S::fromRatio(lo+int(r()%(hi-lo+1)),d);};
 for(int round=0;round<rounds;++round){ A::BasicLiquaParams<S> a; 
  a.h=q(5,30,100); if(r()%2)a.spacing=q(35,80,100); a.dt=q(4,20,1000); a.iterations=1+r()%5; a.maxNeighbors=r()%4?64:4+r()%30;
  a.boxLo={q(-200,200,100),q(-200,200,100),q(-200,200,100)}; a.boxHi=a.boxLo+BasicVec3<S>{q(4,20,1)*a.h,q(4,20,1)*a.h,q(4,20,1)*a.h};
  if(r()%2)a.gravity={q(-300,300,100),q(-1500,100,100),q(-300,300,100)};
  a.open=r()%3==0; if(a.open){ a.limitLo=a.boxLo-BasicVec3<S>{q(0,100,50),q(0,100,50),q(0,100,50)};a.limitHi=a.boxHi+BasicVec3<S>{q(0,100,50),q(0,100,50),q(0,100,50)}; if(r()%2){a.zone=true;a.zoneX=(a.boxLo.x+a.boxHi.x)/2;a.zoneZ=(a.boxLo.z+a.boxHi.z)/2;a.zoneRadius=a.h*q(25,80,10);a.zoneBottom=a.boxLo.y;a.zoneTop=a.boxLo.y+a.h*q(2,8,1);}}
  for(int m=0;m<8;++m)a.materials[m]=A::liquaPreset<S>(A::LiquaPreset(r()%5));
  if(r()%15==0)a.tensileDq=q(-1,12,10); if(r()%15==0)a.relaxation=q(-1,3,100); if(r()%20==0)a.materials[r()%8].diffusion=q(-1,12,10); if(r()%20==0)a.spacing=q(0,110,100);if(r()%20==0)a.h={};
  auto b=B::liquaParamsCast<S>(B::BasicLiquaParams<S>{}); static_assert(sizeof a==sizeof b); std::memcpy((void*)&b,(void*)&a,sizeof a);
  A::BasicLiquaSolver<S> x;B::BasicLiquaSolver<S> y; bool ok=x.configure(a); if(ok!=y.configure(b))BAD("configure"); if(!ok){++refused;continue;}
  {auto&c=x.constants();auto&d=y.constants();if(!(c.invD0==d.invD0&&c.kg==d.kg&&c.invWdq==d.invWdq&&c.invDt==d.invDt&&c.gravityDt==d.gravityDt&&c.lo==d.lo&&c.hi==d.hi&&c.size==d.size&&c.boundary==d.boundary&&c.gridDims==d.gridDims&&c.zoneX==d.zoneX&&c.zoneR==d.zoneR&&c.zoneTop==d.zoneTop))BAD("constants round %d",round);}
  auto point=[&]{auto s=a.boxHi-a.boxLo;return a.boxLo+BasicVec3<S>{s.x*q(-5,105,100),s.y*q(-5,105,100),s.z*q(-5,105,100)};};
  if(r()%2){A::BasicLiquaSdf<S> g;B::BasicLiquaSdf<S> h;for(int k=0;k<3;++k)g.dims[k]=2+r()%10;g.origin=a.boxLo;g.cell=(a.boxHi.x-a.boxLo.x)/S::fromInt(8);S f=q(0,100,100);for(unsigned z=0;z<g.dims[2];++z)for(unsigned yy=0;yy<g.dims[1];++yy)for(unsigned xx=0;xx<g.dims[0];++xx)g.values.push_back((S::fromInt(yy)-f*S::fromInt(3)+q(-40,40,100))*g.cell); h.dims=g.dims;h.origin=g.origin;h.cell=g.cell;h.values=g.values; if(x.setSdf(g)!=y.setSdf(h))BAD("sdf");
   for(int k=0;k<40;++k){BasicVec3<S> p{q(-100,2100,100),q(-100,2100,100),q(-100,2100,100)},n1{},n2{};S d1{},d2{};if(x.sampleSdf(p,d1,n1)!=y.sampleSdf(p,d2,n2)||!(d1==d2)||!(n1==n2))BAD("sample round %d",round);}}
  if(r()%2){auto p=point(),s=point();auto lo=BasicVec3<S>{fxMin(p.x,s.x),fxMin(p.y,s.y),fxMin(p.z,s.z)},hi=BasicVec3<S>{fxMax(p.x,s.x),fxMax(p.y,s.y),fxMax(p.z,s.z)}; unsigned m=r()%9;S t=q(0,1300,1);if(x.fillBox(lo,hi,m,t)!=y.fillBox(lo,hi,m,t))BAD("fill");}
  for(int k=0,n=r()%400;k<n;++k){auto p=point();BasicVec3<S> v{q(-200,200,100),q(-200,200,100),q(-200,200,100)};unsigned m=r()%8;S t=q(0,1300,1);if(x.addParticle(p,v,m,t)!=y.addParticle(p,v,m,t))BAD("add");}
  if(x.size()>4000)continue;
  A::BasicLiquaEmitter<S> e;e.position=point();e.velocity={q(-300,300,100),q(-300,300,100),q(-300,300,100)};e.radius=a.h*q(1,30,10);e.material=r()%8;B::BasicLiquaEmitter<S> f;static_assert(sizeof e==sizeof f);std::memcpy((void*)&f,(void*)&e,sizeof e);
  if(r()%4==0){x.setApic(true);y.setApic(true);}
  for(int k=0;k<25;++k,++steps){
   std::vector<A::BasicLiquaBody<S>> ab;std::vector<B::BasicLiquaBody<S>> bb;for(int n=r()%3;n--;){A::BasicLiquaBody<S> o;o.shape=A::LiquaShape(r()%2);o.center=point();o.halfExtents={a.h*q(5,40,10),a.h*q(5,40,10),a.h*q(5,40,10)};if(r()%2){double t=(r()%628)/100.,c=cos(t),s=sin(t);auto R=[](double v){return S::fromRatio(int64_t(v*65536),65536);};o.axes={{{R(c),{},R(-s)},{{},S::fromInt(1),{}},{R(s),{},R(c)}}};}B::BasicLiquaBody<S> w;std::memcpy((void*)&w,(void*)&o,sizeof o);ab.push_back(o);bb.push_back(w);}
   if(x.setBodies(ab)!=y.setBodies(bb))BAD("bodies"); if(x.size()<4000&&x.emit(e)!=y.emit(f)||!(e.travel==f.travel))BAD("emit");
   if(a.open&&a.zone&&r()%3==0){S X=a.zoneX+q(-20,20,100),R=a.zoneRadius*q(80,120,100);if(x.setZone(true,X,a.zoneZ,R,a.zoneTop,a.zoneBottom)!=y.setZone(true,X,a.zoneZ,R,a.zoneTop,a.zoneBottom))BAD("zone");}
   x.step();y.step(); if(x.hash()!=y.hash())BAD("hash round %d step %d n %zu open %d zone %d",round,k,x.size(),a.open,a.zone);
   if(x.size()){if(!eq<S>(x.densityRatio(),y.densityRatio())||!eq<S>(x.lambdas(),y.lambdas())||!eq<S>(x.contacts(),y.contacts())||x.contactBodies()!=y.contactBodies())BAD("extras");for(size_t i=0;i<ab.size();++i)if(!(x.bodyImpulse(i)==y.bodyImpulse(i))||!(x.bodyAngularImpulse(i)==y.bodyAngularImpulse(i)))BAD("impulse");}
   if(k==12){auto X=x.positions();for(auto&p:X)p.x+=q(-30,30,10);if(x.setState(X,x.velocities(),x.materials(),x.temperatures())!=y.setState(X,y.velocities(),y.materials(),y.temperatures()))BAD("state");}
   if(x.drainBox(a.boxLo,a.boxLo+BasicVec3<S>{a.h,a.h,a.h})!=y.drainBox(a.boxLo,a.boxLo+BasicVec3<S>{a.h,a.h,a.h})||x.removeOutsideLimit()!=y.removeOutsideLimit())BAD("drain");
  }}
 printf("same %ld steps, %ld setups refused\n",steps,refused);
 A::BasicLiquaParams<S> a;B::BasicLiquaParams<S> b;A::BasicLiquaSolver<S> x;B::BasicLiquaSolver<S> y;x.configure(a);y.configure(b);x.fillBox({},{S::fromInt(1),S::fromRatio(1,2),S::fromInt(1)});y.fillBox({},{S::fromInt(1),S::fromRatio(1,2),S::fromInt(1)});
 auto T=[&](const char*w,auto f){auto t=std::chrono::steady_clock::now();for(int i=0;i<20;++i)f();printf("%s %.2f ms, %zu particles\n",w,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count()/20,x.size());};
 T("old",[&]{x.step();});T("new",[&]{y.step();});
 return 0;}
int main(int c,char**v){unsigned s=c>1?atoi(v[1]):1;int n=c>2?atoi(v[2]):60;return run<Fixed>(s,n)|run<FloatReal>(s,n);}
