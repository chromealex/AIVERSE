#include "engine/world/TerraWeaveCavernsGraphSolvers.h"
#include "engine/world/TerraWeaveCavernsNavigationRegionCache.h"
#include "engine/world/TerraWeaveCavernsNativeNavMeshCache.h"
#include "engine/world/CavePathQueryCache.h"
#include <cstdio>
#include <chrono>
using namespace nemi; using namespace nemi::terraweave::caverns;
struct H{uint64_t h=1469598103934665603ull;void add(uint64_t v){h=(h^v)*1099511628211ull;h^=h>>29;}};
struct Rng{uint64_t s;explicit Rng(uint64_t seed):s(seed*0x9e3779b97f4a7c15ull+1){}int64_t below(uint32_t n){s^=s<<13;s^=s>>7;s^=s<<17;return int64_t(uint32_t(s>>11)%n);}};
int fails=0;
CaveNavigationCallbacks game(int mask,int turn){CaveNavigationCallbacks c;
 if(mask&1)c.submerged=[](PointCm p){return p.y<-1500;};
 if(mask&2)c.climbable=[](PointCm p,PointCm q){return ((p.x>>8)+q.y)%5!=0;};
 if(mask&4)c.traversalCost=[](PointCm p,CaveTraversal t){return uint32_t(((p.x^p.z)>>7&15)*(1+int(t)));};
 if(mask&8)c.customLink=[](PointCm a,PointCm b,const CaveAgentProfile&){return (a.x+b.z)%5!=0;};
 if(mask&16)c.areaAt=[](PointCm p){return uint16_t(p.x>>9&7);};
 if(mask&32)c.groundSupportAllowed=[](PointCm p){return (p.z>>8)%13!=0;};
 if(mask&64)c.groundUp=[turn](PointCm p)->std::optional<Vec3>{const int64_t k=(p.x/80+turn)%24;const int64_t down=65536+k*k*64,along=65536-k*k*64,side=512*k*8;
  return Vec3{Real::fromRatio(side,down),Real::fromRatio(along,down),Real{}};};
 return c;}
double T[8];int hit[8],asked[8];
template<class F>auto timed(int i,F f){auto t=std::chrono::steady_clock::now();auto r=f();T[i]+=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count();return r;}
int main(int argc,char**argv){H h;const uint64_t N=argc>1?atoi(argv[1]):12;
 auto way=[&](int i,const CavePathResult&r){++asked[i];hit[i]+=r.reached;h.add(r.reached);if(!r.reached)return;h.add(r.totalCost);h.add(r.waypoints.size());for(auto&p:r.waypoints){h.add(p.x);h.add(p.y);h.add(p.z);}};
 for(uint64_t seed=N;seed<=N;++seed){h={};Rng r(seed);auto below=[&](uint32_t n){return r.below(n);};
  auto w=std::make_shared<CaveVolumeSnapshot>();Settings&s=w->settings;s.seed=seed*77;s.cellCm=1200+int(below(600));s.tunnelRadiusCm=300+int(below(150));s.chamberRadiusCm=400+int(below(150));s.tunnelChance=1000;s.chamberChance=600;s.minYcm=-8000;s.maxYcm=-100;
  for(int i=0;i<30;++i){int64_t x=below(6000)-3000,y=below(4000)-4000,z=below(6000)-3000,q=100+below(500);w->stamps.push_back({uint64_t(i+1),{x,y,z},int32_t(q),i%3?CaveStampMode::Carve:CaveStampMode::Fill});}
  for(int i=0;i<4;++i){int64_t x=below(6000)-3000,z=below(6000)-3000,f=-1000-below(3000),q=150+below(200);w->entrances.push_back({uint64_t(i+1),x,z,100,f,int32_t(q)});}
  canonicalizeCaveSnapshot(*w);
  int mask=int(seed*37%128)|(seed%4==0?64:0);if(seed%4!=0)mask&=63;if(seed%3==0)mask=0;const int turn=int(below(20));
  CaveResidencyCheck there;if(seed%4==2)there=[](PointCm a,PointCm b){return a.x>-2800&&b.x<2700&&b.y<2000;};
  uint64_t rev=5,env=2;
  auto make=[&](std::shared_ptr<CaveVolumeSnapshot> v){v->sourceRevision=rev;return std::make_shared<const CaveNavigationDataProvider>(std::make_shared<const CaveSnapshotSpatialIndex>(v),game(mask,turn),env,there,seed%5);};
  auto d=make(w);
  for(int b=0;b<3;++b){CaveAgentProfile a;a.traversal=CaveTraversal(b==0?0:seed%2?int(b)*1:3);a.radiusCm=int(below(40));a.heightCm=60+int(below(120));a.maxStepCm=100+int(below(60));a.groundProbeCm=100+int(below(100));a.sampleCm=20+int(below(40));a.areaMask=b==1?0xffffffffu:0xffu^(1u<<below(8));
   auto open=[&]{PointCm p{};for(int i=0;i<80;++i){int64_t x=below(4000)-2000,y=below(3000)-3000,z=below(4000)-2000;p={x,y,z};if(d->sample(p,a).traversable)break;}return p;};
   auto close=[&](PointCm q){PointCm p{};for(int i=0;i<40;++i){int64_t x=below(1200)-600,y=below(500)-250,z=below(1200)-600;p={q.x+x,q.y+y,q.z+z};if(d->sample(p,a).traversable)break;}return p;};
   CavePathRouter router;CaveGraphSolverSettings set;set.cellCm=90+int(below(60));set.maxNodes=6000;set.hpaClusterCells=4+uint32_t(below(5));set.hybridThreshold=1500;set.regionMarginCells=int(below(3));registerCaveSharedGraphSolvers(router,set);
   CaveNavConfig c;c.width=c.depth=14;c.originXcm=-900;c.originZcm=-800;c.columnCm=80+int(below(60));c.minYcm=-4000;c.maxYcm=-100;c.verticalStepCm=20+int(below(60));c.maxStepCm=100;c.maxSpansPerColumn=b==1?8:24;c.tileColumns=8+int(below(9));
   auto meshes=std::make_shared<CaveNativeNavMeshCache>(2);
   router.registerSolver("navmesh",CavePathBackend::NavMesh,[meshes,c](const CavePathQuery&q,std::shared_ptr<const CaveNavigationDataProvider> p){try{return meshes->find(q,p,c);}catch(const std::length_error&){++fails;return CavePathResult{};}});
   const char* names[]={"astar","hpa","flow","hybrid","navmesh","none"};
   nav::CavePathQueryCache cache({12,1500*sizeof(PointCm)});
   CavePathQuery qs[8];
   auto ask=[&]{for(int k=0;k<5;++k){CavePathQuery&q=qs[k];q.agent=a;q.sourceRevision=rev;q.maxVisits=k%4==3?200:9000;q.start=open();q.goal=close(q.start);
     for(int n=0;n<6;++n)way(n,timed(n,[&]{return router.queryWithProvider(names[n],q,d);}));}
     for(int k=0;k<16;++k){CavePathQuery q;q.agent=a;q.sourceRevision=rev;q.maxVisits=k%8==7?3:9000;auto floor=[&]{PointCm p{};for(int i=0;i<60;++i){int64_t x=below(1100)-900,y=below(3000)-3000,z=below(1100)-800;p={x,y,z};if(d->sample(p,a).traversable)break;}return p;};q.start=floor();q.goal=floor();if(k%2)q.goal.y=q.start.y;way(5,timed(5,[&]{return router.queryWithProvider("navmesh",q,d);}));}
     for(int k=0;k<20;++k){auto&q=qs[below(5)];int n=int(below(3));way(7,cache.get(names[n],q,env,[&]{return router.queryWithProvider(names[n],q,d);}));}
     auto st=cache.stats();for(uint64_t v:{st.hits,st.misses,st.evictions,uint64_t(st.entries),uint64_t(st.waypointBytes/sizeof(PointCm))})h.add(v);};
   ask();
   CaveGraphGrid g;g.cellCm=set.cellCm;g.width=12;g.height=8;g.depth=12;const PointCm m=qs[0].start;g.origin={m.x-6*g.cellCm,m.y-4*g.cellCm,m.z-6*g.cellCm};
   CaveNavigationRegionCache region(d,g,a,set.hpaClusterCells,3);
   auto look=[&]{for(int k=0;k<10;++k){CavePathQuery q;q.agent=a;q.sourceRevision=rev;q.maxVisits=k%5==4?150:9000;q.start=k%2?close(m):m;q.goal=close(m);const auto kind=CavePathBackend(k%4==3?4:k%4);way(6,timed(6,[&]{return region.find(q,kind,1000);}));}
     auto st=region.stats();h.add(st.changedNodes);h.add(st.portalRebuilds);h.add(st.flowBuilds);h.add(st.flowHits);};
   look();
   for(int k=0;k<3;++k){CaveNavigationChange ch;if(k==1){++env;ch={rev,rev,{0,0,0,1,1,1},false};}else{auto v=std::make_shared<CaveVolumeSnapshot>(d->sdf().snapshot());int64_t x=m.x+below(600)-300,y=m.y+below(400)-200,z=m.z+below(600)-300,q=80+below(200);v->stamps.push_back({uint64_t(100+rev),{x,y,z},int32_t(q),k?CaveStampMode::Fill:CaveStampMode::Carve});canonicalizeCaveSnapshot(*v);++rev;const int64_t R=q+500;ch={rev-1,rev,{x-R,y-R,z-R,x+R,y+R,z+R},false};w=v;}
     d=make(std::make_shared<CaveVolumeSnapshot>(*w));region.refresh(ch,d);look();}
   cache.invalidate();ask();
   // below land
   const auto idx=d->indexedSource();CaveNavSource src(w->settings,c,w->entrances,[](int64_t x,int64_t z){return (x>>3)-(z>>4)-200;},[idx](PointCm p){return idx->field(p);});nav::Mesh mesh;std::string e;bool ok=false;try{ok=mesh.build(src,caveNavMeshConfig(c),&e);}catch(const std::length_error&){}h.add(ok);if(ok)h.add(mesh.digest());
  }std::fprintf(stderr,"%d %llx\n",int(seed),(unsigned long long)h.h);}
 std::printf("0x%llx\n",(unsigned long long)h.h);for(int i=0;i<8;++i)std::printf("%d/%d %.0f ms; ",hit[i],asked[i],T[i]);std::printf("fails %d\n",fails);}
