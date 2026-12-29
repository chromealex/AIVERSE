#include "CaveEcsSteering.h"
#include "engine/world/TerraWeaveCavernsGraphSolvers.h"
#include <cstdio>
using namespace nemi;using namespace nemi::terraweave::caverns;using namespace nemi::nav;
struct H{uint64_t h=1469598103934665603ull;void add(uint64_t v){h=(h^v)*1099511628211ull;h^=h>>29;}};
struct Rng{uint64_t s;explicit Rng(uint64_t seed):s(seed*0x9e3779b97f4a7c15ull+1){}int64_t below(uint32_t n){s^=s<<13;s^=s>>7;s^=s<<17;return int64_t(uint32_t(s>>11)%n);}};
int main(int argc,char**argv){for(uint64_t seed=1;seed<=4;++seed){H h;Rng r(seed);auto below=[&](uint32_t n){return r.below(n);};const bool scoped=seed%2==0;
 auto w=std::make_shared<CaveVolumeSnapshot>();Settings&s=w->settings;s.seed=seed*77;s.cellCm=1500;s.tunnelRadiusCm=400;s.chamberRadiusCm=600;s.tunnelChance=1000;s.chamberChance=600;s.minYcm=-8000;s.maxYcm=-100;
 for(int i=0;i<20;++i){int64_t x=below(4000)-2000,y=below(3000)-3000,z=below(4000)-2000,q=200+below(500);w->stamps.push_back({uint64_t(i+1),{x,y,z},int32_t(q),i%5?CaveStampMode::Carve:CaveStampMode::Fill});}
 canonicalizeCaveSnapshot(*w);uint64_t rev=5,env=2;
 auto make=[&]{auto v=std::make_shared<CaveVolumeSnapshot>(*w);v->sourceRevision=rev;return std::make_shared<const CaveNavigationDataProvider>(std::make_shared<const CaveSnapshotSpatialIndex>(v),CaveNavigationCallbacks{},env,CaveResidencyCheck{[](PointCm a,PointCm b){return a.x>-1900&&b.x<1900;}},scoped?3:0);};
 auto d=make();CavePathRouter router;CaveGraphSolverSettings set;set.maxNodes=5000;set.regionMarginCells=2;registerCaveSharedGraphSolvers(router,set);
 FakeSim sim;World&ecs=sim.w;std::vector<Entity> all;
 const char*names[]={"astar","hpa","flow","none"};
 auto open=[&](PointCm c,int far,const CaveAgentProfile&a){PointCm p{};for(int i=0;i<60;++i){int64_t x=below(2*far)-far,y=below(far)-far/2,z=below(2*far)-far;p={c.x+x,c.y+y,c.z+z};if(d->sample(p,a).traversable)break;}return p;};
 auto body=[&](int i){CaveAgentProfile a;a.traversal=i%3==0?CaveTraversal::Ground:CaveTraversal::Flying;a.radiusCm=10+int(below(20));a.heightCm=60+int(below(80));a.maxStepCm=100;a.groundProbeCm=150;a.sampleCm=25+int(below(30));return a;};
 std::vector<Vec3> pos(40);
 auto cm=[&](Entity e){Transform t;t.pos=pos[e.index];return caveTransformCm(t);};
 auto send=[&](Entity e,int i){auto a=body(i);PointCm at=cm(e);if(!d->sample(at,a).traversable){at=open({0,-1500,0},1500,a);Transform t;setCaveTransformCm(t,at);pos[e.index]=t.pos;if(ecs.has<Transform>(e))ecs.get<Transform>(e).pos=t.pos;}
  PointCm to=open(at,500,a);int name=int(below(9));const char*n=name<3?names[name]:name==8?names[3]:names[0];uint32_t speed=10+uint32_t(below(90));uint32_t most=below(8)?8000:20;
  h.add(scoped?assignScopedCaveMotorGoal(ecs,e,i%7==6?4:3,to,a,n,speed,most):i%4==3?assignCaveMotorGoal(ecs,e,to,a,n,speed,most):assignCaveGoal(ecs,e,to,a,n,speed,most));};
 for(int i=0;i<16;++i){auto e=ecs.create();all.push_back(e);if(i%6!=5)ecs.add<Transform>(e,Transform{});if(i%8!=7)send(e,i);}
 auto positionOf=[&](const World&world,Entity e)->std::optional<PointCm>{if(!world.tryGetConst<Transform>(e))return {};const auto p=cm(e);if(!validCaveRoutePoint(p))return {};return p;};
 CaveSimulationNavigationHooks hooks;hooks.maxRepairsPerTick=4;hooks.position=positionOf;
 if(scoped){hooks.scopedSource=[&](const World&world,Entity e){return caveRouteScope(world,e)==3?d:nullptr;};hooks.scopedSearch=[&](const std::string&n,const CavePathQuery&q,std::shared_ptr<const CaveNavigationDataProvider> p){return router.queryWithProvider(n,q,p);};}
 else{hooks.publishedSource=[&]{return d;};hooks.search=[&](const std::string&n,const CavePathQuery&q){return router.queryWithProvider(n,q,d);};}
 CaveMovementCollision may=[&](Entity e,PointCm a,PointCm b,const CaveAgentProfile&){return (a.x*7+e.index+b.z)%41!=0;};
 int moved=0,given=0,wished=0,arrived=0;
 for(uint32_t tick=0;tick<80;++tick){sim.t=tick;
  if(tick==25||tick==50){auto at=cm(all[1]);w->stamps.push_back({rev+100,{at.x+100,at.y,at.z},150,tick==25?CaveStampMode::Fill:CaveStampMode::Carve});canonicalizeCaveSnapshot(*w);++rev;d=make();}
  if(tick==37){++env;d=make();}
  if(tick%7==3){int i=int(below(16));int what=int(below(4));if(what==0){if(ecs.alive(all[i])){h.add(cancelCaveMotorGoal(ecs,all[i]));}}else if(what==1&&ecs.alive(all[i])){ecs.destroy(all[i]);}else if(ecs.alive(all[i]))send(all[i],i);else{all[i]=ecs.create();pos[all[i].index]={};ecs.add<Transform>(all[i],Transform{});send(all[i],i);}}
  auto st=repathCaveEntities(sim,hooks);given+=st.assigned;h.add(st.attempted);h.add(st.assigned);h.add(st.failed);h.add(st.unavailable);
  if(!scoped){for(auto e:all)if(ecs.alive(e)&&ecs.has<Transform>(e))ecs.get<Transform>(e).pos=pos[e.index];
   auto m=updateCaveRouteFollowers(ecs,*d,may,tick%5==4?9:100);moved+=m.moved;arrived+=m.arrived;h.add(m.moved);h.add(m.arrived);h.add(m.blocked);h.add(m.stale);
   for(auto e:all)if(ecs.alive(e)&&ecs.has<Transform>(e))pos[e.index]=ecs.get<Transform>(e).pos;}
  h.add(prepareScopedCaveSteering(ecs,[&](const World&world,Entity e){return !scoped||caveRouteScope(world,e)==3?d:nullptr;},positionOf,tick%3==2?5:100,tick*5));
  for(auto e:all){if(!ecs.alive(e))continue;const auto*q=caveMotorRequest(ecs,e,*d);h.add(q!=nullptr);if(!q||!scoped)continue;++wished;
   if((tick+e.index)%23==0){h.add(reportCaveMotorBlocked(ecs,e,rev,env));continue;}
   auto now=cm(e);auto lim=[&](int32_t v){return int64_t(std::clamp<int64_t>(v,-int64_t(q->maxSpeedCmPerTick),int64_t(q->maxSpeedCmPerTick)));};Transform t;setCaveTransformCm(t,{now.x+lim(q->dxCm),now.y+lim(q->dyCm),now.z+lim(q->dzCm)});pos[e.index]=t.pos;}
  std::string bytes;Archive a(&bytes);auto put=[&](Entity e){a(e);};
  ecs.eachExisting<CaveRouteIntent>([&](Entity e,CaveRouteIntent&x){put(e);io(a,x);});ecs.eachExisting<CaveRouteFollower>([&](Entity e,CaveRouteFollower&x){put(e);io(a,x);});ecs.eachExisting<CaveRouteScope>([&](Entity e,CaveRouteScope&x){put(e);io(a,x);});ecs.eachExisting<CaveSteeringRequest>([&](Entity e,CaveSteeringRequest&x){put(e);io(a,x);});
  h.add(bytes.size());for(char c:bytes)h.add(uint8_t(c));for(auto&p:pos){h.add(q16(p.x));h.add(q16(p.y));h.add(q16(p.z));}
 }
 std::printf("0x%llx given %d moved %d arrived %d wished %d\n",(unsigned long long)h.h,given,moved,arrived,wished);}}
