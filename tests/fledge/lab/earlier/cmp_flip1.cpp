#define fluid oldfluid
#include "old/fluid/LiquaFlip.h"
#undef fluid
#include "engine/fluid/LiquaFlip.h"
#include <random>
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
using namespace nemi; namespace A=nemi::oldfluid; namespace B=nemi::fluid;
#define BAD(...) return printf("DIFF " __VA_ARGS__),puts(""),1
template<class S> int run(unsigned seed,int rounds){ std::mt19937 r(seed); long steps=0,no=0; auto q=[&](int lo,int hi,int d){return S::fromRatio(lo+int(r()%(hi-lo+1)),d);};
 for(int round=0;round<rounds;++round){ A::BasicLiquaParams<S> a; a.h=S::fromRatio(1,8); a.dt=q(4,20,1000);
  int nx=1+r()%9,ny=1+r()%9,nz=1+r()%7; a.boxLo={q(-200,200,100),q(-200,200,100),q(-200,200,100)}; a.boxHi=a.boxLo+BasicVec3<S>{a.h*S::fromInt(nx),a.h*S::fromInt(ny),a.h*S::fromInt(nz)};
  if(r()%2)a.gravity={q(-300,300,100),q(-1500,100,100),q(-300,300,100)}; if(r()%10==0)a.boxHi.x+=q(-10,10,1000); if(r()%10==0)a.particleRadius=q(0,60,100); if(r()%15==0)a.materials[2]=A::liquaPreset<S>(A::LiquaPreset(r()%5));
  auto b=B::liquaParamsCast<S>(B::BasicLiquaParams<S>{}); std::memcpy((void*)&b,(void*)&a,sizeof a);
  A::BasicLiquaSolver<S> x;B::BasicLiquaSolver<S> y; bool ok=x.configure(a); if(ok!=y.configure(b))BAD("configure"); if(!ok){++no;continue;}
  if(r()%2){x.setApic(true);y.setApic(true);}
  auto point=[&]{auto s=a.boxHi-a.boxLo;return a.boxLo+BasicVec3<S>{s.x*q(-5,105,100),s.y*q(-5,105,100),s.z*q(-5,105,100)};};
  for(int k=0,n=r()%600;k<n;++k){auto p=point();BasicVec3<S> v{q(-200,200,100),q(-200,200,100),q(-200,200,100)};unsigned m=r()%3;x.addParticle(p,v,m);y.addParticle(p,v,m);}
  A::FlipWork<S> u;B::FlipWork<S> w;
  for(int k=0;k<12;++k,++steps){unsigned it=r()%30;if(r()%10)it+=1; bool o1=A::flipStep(x,u,it),o2=B::flipStep(y,w,it); if(o1!=o2)BAD("ok round %d %d %d",round,o1,o2); if(!o1){++no;continue;}
   if(x.hash()!=y.hash())BAD("hash round %d step %d apic %d n %zu",round,k,x.apic(),x.size());
   for(size_t i=0;i<x.affine().size();++i)for(int t=0;t<9;++t)if(!(x.affine()[i][t]==y.affine()[i][t]))BAD("affine %d",round);
   for(size_t i=0;i<u.cells.size();++i){if(u.cells[i].oldfluid!=bool(w.wet[i])||!(u.pressure[i]==w.pressure[i]))BAD("cells");for(int t=0;t<3;++t)if(!(u.cells[i].face[t]==w.faces[i][t]))BAD("face");}}}
 printf("same %ld steps, %ld refused\n",steps,no);
 for(int ap=0;ap<2;++ap){A::BasicLiquaParams<S> a;B::BasicLiquaParams<S> b;a.h=b.h=S::fromRatio(1,8);A::BasicLiquaSolver<S> x;B::BasicLiquaSolver<S> y;x.configure(a);y.configure(b);x.setApic(ap);y.setApic(ap);
 auto H=BasicVec3<S>{S::fromInt(1),S::fromInt(1),S::fromInt(1)};x.fillBox({},H);y.fillBox({},H);A::FlipWork<S> u;B::FlipWork<S> w; bool ok=true;
 auto T=[&](const char*n,auto f){double b=1e9;for(int i=0;i<120;++i){auto t=std::chrono::steady_clock::now();ok&=f();b=std::min(b,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count());}printf("%s apic %d %.3f ms, %zu particles %d\n",n,ap,b,x.size(),ok);};
 T("old",[&]{return A::flipStep(x,u,1);});T("new",[&]{return B::flipStep(y,w,1);});}
 return 0;}
int main(int c,char**v){unsigned s=c>1?atoi(v[1]):1;int n=c>2?atoi(v[2]):60;return run<Fixed>(s,n)|run<FloatReal>(s,n);}
