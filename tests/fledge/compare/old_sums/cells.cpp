#include <vector>
#include <algorithm>
#include <cstdio>
#include "engine/spatial/CenterCellClusters.h"
#include "engine/spatial/SparseCellBuckets.h"
#include "engine/spatial/SortedCellEntries.h"
#include "engine/spatial/BudgetedPointBuckets.h"
using namespace nemi::spatial;using P=std::array<int64_t,3>;using F=std::array<float,3>;
uint64_t s,h;void reset(){s=88172645463325252ull;h=1469598103934665603ull;}
int64_t nx(){s^=s<<13;s^=s>>7;s^=s<<17;return int64_t(s>>1);}
int64_t to(int64_t n){return nx()%(2*n+1)-n;}
void add(int64_t v){h=(h^uint64_t(v))*1099511628211ull;}
template<class L>void all(const L&l){add(l.size());for(auto v:l)add(v);}
P pt(int64_t n){int64_t x=to(n),y=to(n),z=to(n);return{x,y,z};}
F pl(int64_t n){P p=pt(n);return{float(p[0])*.125f,float(p[1])*.125f,float(p[2])*.125f};}
int main(){
 reset();CenterCellClusters<3,float>g(32.);for(int i=0;i<5000;++i){F l=pl(2000),u=l;if(i%5){F d=pl(300);for(int a=0;a<3;++a)u[a]+=std::fabs(d[a]);}g.insert(l,u,i);}
 for(auto&[k,c]:g.clusters()){for(auto v:k)add(v);for(auto&v:{c.lo,c.hi})for(float x:v)add(int64_t(x*16));all(c.members);}
 for(int i=0;i<3000;++i)add(g.visitNeighborhood(pl(2200),[](size_t m){add(m);return m%97==0;}));
 printf("groups %llu\n",(unsigned long long)h);
 reset();SparseCellBuckets<3,int>f;for(int r=0;r<60;++r){int n=nx()%200;f.beginFrame(n);for(int i=0;i<n;++i)f.insert(pt(6),i);
  for(int q=0;q<40;++q){P a=pt(7),b=a;b[0]+=nx()%5;b[1]+=nx()%5;b[2]+=nx()%(r%3==0?9:2);f.visitBox(a,b,[](auto&l){all(l);});}add(f.usedCells());add(f.storedCells());}
 printf("frames %llu\n",(unsigned long long)h);
 reset();SortedCellEntries<3,int64_t,int64_t>e;for(int i=0;i<3000;++i){P c=pt(5);e.push(c,nx()%1000);}e.sort();e.visitRuns([](size_t,size_t b){add(b);return true;});
 for(int i=0;i<2000;++i){e.visitCell(pt(6),[](int64_t v){add(v);return true;});int c=-9999;floatCellCoord(float(to(100000))*.0625f,.75f,6000.f,c);add(c);}
 printf("rows %llu\n",(unsigned long long)h);
 reset();for(int r=0;r<40;++r){int64_t size=nx()%50+1,each=nx()%60+1;BudgetedPointBuckets<3>b({size,size_t(each),size_t(nx()%2000+1)});
  for(int i=0;i<200;++i){P p=pt(300);if(i%23==0)add(b.appendGlobal());else if(i%3==0)add(b.appendCentered(p,nx()%40));else{P q=pt(60),l,u;for(int a=0;a<3;++a){l[a]=std::min(p[a],p[a]+q[a]);u[a]=std::max(p[a],p[a]+q[a]);}add(b.append(l,u));}}
  add(b.bucketReferences());add(b.globalReferences());
  for(int q=0;q<300;++q){P p=pt(320);std::vector<size_t>l;b.forEachCandidate(p,[&](size_t i){l.push_back(i);});all(l);add(b.anyCandidate(p,[&](size_t m){return int(m%7)==r%7;}));}}
 printf("budget %llu\n",(unsigned long long)h);
}
