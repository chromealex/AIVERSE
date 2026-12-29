#define fluid oldfluid
#include "old/fluid/LiquaLattice.h"
#undef fluid
#include "engine/fluid/LiquaLattice.h"
#include <random>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <cstdlib>
using namespace nemi; namespace A=nemi::oldfluid; namespace B=nemi::fluid;
template<class S> int run(unsigned seed){ std::mt19937 r(seed); long steps=0; bool negzero=false;
 for(int round=0;round<60;++round){ A::BasicLiquaLattice<S> a;B::BasicLiquaLattice<S> b; std::array<uint32_t,3> size{1+r()%12,1+r()%9,1+r()%7}; S om=S::fromRatio(1+r()%100,100);
  if(!A::latticeInit(a,size,om)||!B::latticeInit(b,size,om))return puts("init"),1;
  unsigned n=a.cells.size(); for(unsigned i=0;i<n;++i)if(r()%7==0)a.solid[i]=b.solid[i]=1;
  auto v=[&]{return S::fromRatio(int(r()%200)-100,1000);};
  for(int k=0;k<40;++k){unsigned i=r()%n;S d=S::fromRatio(40+r()%120,100);BasicVec3<S> u{v(),v(),v()};if(A::latticeSeed(a,i,d,u)!=B::latticeSeed(b,i,d,u))return puts("seed"),1; if(r()%3==0){S m=S::fromRatio(r()%110,100);if(A::latticeSeedSmoke(a,i,m)!=B::latticeSeedSmoke(b,i,m))return puts("smoke"),1;}}
  std::vector<A::LatticeCell<S>> x;std::vector<B::LatticeCell<S>> y;
  for(int k=0;k<60;++k,++steps){ if(A::latticeStep(a,x)!=B::latticeStep(b,y))return puts("step"),1;
   for(unsigned i=0;i<n;++i)for(int q=0;q<19;++q)if(!(a.cells[i][q]==b.cells[i][q])){printf("DIFF round %d step %d cell %u q %d\n",round,k,i,q);return 1;}
   for(size_t i=0;i<a.smoke.size();++i)if(!(a.smoke[i]==b.smoke[i]))return printf("DIFF smoke\n"),1; if(std::memcmp(a.cells.data(),b.cells.data(),n*152))negzero=true;}}
 printf("same %ld steps%s\n",steps,negzero?" (signs of zero differ)":"");
 A::BasicLiquaLattice<S> a;B::BasicLiquaLattice<S> b;A::latticeInit(a,{48,48,48});B::latticeInit(b,{48,48,48});A::latticeSeed(a,60000,S::fromInt(1),{S::fromRatio(1,20),{},{}});B::latticeSeed(b,60000,S::fromInt(1),{S::fromRatio(1,20),{},{}});A::latticeSeedSmoke(a,60000,S::fromInt(1));B::latticeSeedSmoke(b,60000,S::fromInt(1));
 auto T=[&](const char*w,auto f){auto t=std::chrono::steady_clock::now();for(int i=0;i<12;++i)f();printf("%s %.2f ms\n",w,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count()/12);};
 std::vector<A::LatticeCell<S>> x;std::vector<B::LatticeCell<S>> y;std::vector<S> s1,s2;T("old",[&]{A::latticeStep(a,x,&s1);});T("new",[&]{B::latticeStep(b,y,&s2);});T("old smoke",[&]{A::lattice_detail::latticeSmokeTransport(a,s1);});T("new smoke",[&]{B::lattice_detail::latticeSmokeTransport(b,s2);});
 return 0;}
int main(int c,char**v){unsigned s=c>1?atoi(v[1]):1;return run<Fixed>(s)|run<FloatReal>(s);}
