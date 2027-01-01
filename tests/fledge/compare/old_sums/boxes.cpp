#include "old/AdaptiveSpatial.h"
#include "old/SortedCellGrid.h"
#include "engine/spatial/BoxIndex.h"
#include <chrono>
#include <cstdio>
#include <random>
using namespace nemi;using namespace nemi::lib::algorithms;
int main(){std::mt19937_64 r(3);auto now=[]{return std::chrono::steady_clock::now();};
 for(int n:{20,256,4000}){std::vector<BvhEntry<3,uint64_t>> a;std::vector<spatial::BoxIndex::Item> b;
 for(int i=0;i<n;++i){std::array<int64_t,3> lo,hi;for(int k=0;k<3;++k){lo[k]=int64_t(r()%(100000))*40;hi[k]=lo[k]+int64_t(r()%200000);}if(1){lo[2]=0;hi[2]=65536;}a.push_back({uint64_t(i),{lo,hi}});b.push_back({uint64_t(i),{lo,hi}});}
 auto t0=now();Bvh<3,uint64_t> old;for(int i=0;i<20;++i)old.build(a,4,BvhBuildPolicy::Sah);auto t1=now();spatial::BoxIndex neu;for(int i=0;i<20;++i)neu=spatial::BoxIndex(b,4,spatial::BoxIndex::Tree::Surface);auto t2=now();
 auto us=[](auto x){return std::chrono::duration<double,std::micro>(x).count();};
 printf("n=%d build us %.1f -> %.1f\n",n,us(t1-t0)/20,us(t2-t1)/20);
 std::vector<std::array<int64_t,3>> p,q;for(int i=0;i<40000;++i){std::array<int64_t,3> x{int64_t(r()%4000000),int64_t(r()%4000000),30000},y{int64_t(r()%4000000),int64_t(r()%4000000),30000};p.push_back(x);q.push_back(y);}
 std::vector<uint64_t> o,w;size_t s0=0,s1=0;t0=now();for(auto&x:p){old.visitPoint(x,[&](uint64_t i){s0+=i+1;});}t1=now();for(auto&x:p)neu.eachAt(x,[&](uint64_t i){s1+=i+1;});t2=now();
 printf(" point ns %.0f -> %.0f same %d\n",us(t1-t0)/40,us(t2-t1)/40,s0==s1);
 size_t k=0;t1=now();for(auto&x:p)k+=neu.any({x,x});t2=now();printf(" any ns %.0f (%zu)\n",us(t2-t1)/40,k);
 bool same=true;double tb=0,ta=0;for(int i=0;i<40000;++i){auto P=p[i],Q=q[i];if(i%7==0)Q[0]=P[0];
  auto cl=[&](const auto&box){using R=spatial::ExactRatio;R lo{false,0,1},hi{false,1,1};for(int a=0;a<3;++a){if(P[a]==Q[a]){if(P[a]<box.min[a]||P[a]>box.max[a])return RegionClass::Outside;continue;}bool neg=Q[a]<P[a];auto d=spatial::exactAbsDiff(Q[a],P[a]);auto x=R::of(box.min[a],P[a],neg,d),y=R::of(box.max[a],P[a],neg,d);if(y<x)std::swap(x,y);if(lo<x)lo=x;if(y<hi)hi=y;if(hi<lo)return RegionClass::Outside;}return RegionClass::Partial;};
  auto z0=now();o.clear();old.visitVisible(cl,[&](uint64_t id){o.push_back(id);});std::sort(o.begin(),o.end());auto z1=now();neu.along(P,Q,w);auto z2=now();ta+=us(z1-z0);tb+=us(z2-z1);same=same&&o==w;}
 printf(" way ns %.0f -> %.0f same %d nodes %zu %zu\n",ta/40,tb/40,same,old.nodeCount(),neu.nodes());
 auto m0=now();for(int i=0;i<20000;++i){auto e=a[i%n];e.bounds.min[0]+=i%50;e.bounds.max[0]+=i%50;old.refitChanged(std::span<const BvhEntry<3,uint64_t>>(&e,1));}auto m1=now();for(int i=0;i<20000;++i){auto e=a[i%n];neu.move(e.id,{{e.bounds.min[0]+i%50,e.bounds.min[1],e.bounds.min[2]},{e.bounds.max[0]+i%50,e.bounds.max[1],e.bounds.max[2]}});}auto m2=now();printf(" move ns %.0f -> %.0f\n",us(m1-m0)/20,us(m2-m1)/20);
 }}
