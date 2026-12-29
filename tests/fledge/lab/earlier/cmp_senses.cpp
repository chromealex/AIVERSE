#include "old/mechanics/Senses.h"
#include "engine/mechanics/Senses.h"
#include "engine/core/Archive.h"
#include <chrono>
#include <random>
#include <cstdio>
#include <cstdlib>
extern "C" void nemi_fdg_on_error(void(*)(void*,const char*),void*);
#define IO(NS) namespace NS { \
inline void io(Archive& a,AwarenessRecord& r){a(r.meter,r.level,r.lastKnown,r.lastKnownTick,r.lastStimulus,r.lastSense);} \
inline void io(Archive& a,SearchPoint& p){a(p.candidate,p.spot,p.position);} \
inline void io(Archive& a,SearchState& s){a(s.active,s.target,s.lastKnown,s.points,s.next,s.startedAt,s.deadline);} \
inline void io(Archive& a,ObserverState& s){a(s.targets,s.search);} \
inline void io(Archive& a,TrailMarker& m){a(m.id,m.owner,m.team,m.position,m.placedAt,m.strengthMilli);} \
inline void io(Archive& a,PendingAlert& p){a(p.deliverAt,p.sentAt,p.to,p.from,p.target,p.position);} \
inline void io(Archive& a,DisguiseState& d){a(d.disguise,d.since,d.blown);} \
inline void io(Archive& a,HidingState& h){a(h.spot,h.enteredAt,h.revealedTo);} \
inline void io(Archive& a,SensesState& s){a(s.observers,s.markers,s.nextMarker,s.alerts,s.disguises,s.hiding,s.lastTick,s.initialized);} \
inline void io(Archive& a,PerceivedTarget& p){a(p.observer,p.target,p.level,p.suspicion,p.lastKnown,p.lastKnownTick,p.lastSense,p.sensedNow,p.visibleNow,p.strengthNow,p.searching);} \
inline void io(Archive& a,SenseEvent& e){a(e.kind,e.observer,e.target,e.value,e.extra);} \
inline void io(Archive& a,SensesReport& r){a(r.perceived,r.events,r.losQueries,r.losSkipped,r.occlusionQueries,r.occlusionSkipped,r.noisesDropped);} }
IO(nemi::oldmech)
IO(nemi::lib::mechanics)
using namespace nemi; namespace O=oldmech; namespace N=lib::mechanics;
std::mt19937_64 rng;
int64_t P(int64_t a,int64_t b){return a+int64_t(rng()%uint64_t(b-a+1));}
Real M(int64_t a,int64_t b){return Real::fromRatio(P(a,b),1000);}
template<class T>std::string bytes(const T&v){auto c=v;std::string b;Archive a(&b);io(a,c);return b;}
long checks=0,bad=0,ok=0,ev=0;double to=0,tn=0;int kinds[16];
#define SAME(a,b) do{++checks;if(!((a)==(b))){if(bad++<10)printf("differ %s line %d run %d tick %d\n",#a,__LINE__,run,int(tick));}}while(0)
bool wild;bool W(int n){return wild&&P(0,n)==0;}
int64_t scale(){return W(200)?P(-1,4100):P(0,3)?1000:P(0,1)?0:P(0,2500);}
int area=20000;
Vec3 at(){Vec3 v;v.x=M(-area,area);v.y=M(0,1500);v.z=M(-area,area);if(W(300))v.x=Real::fromInt(200000);return v;}
template<class C>C config(){C c;if(P(0,2)){c.sight.range=M(5000,40000);c.sight.nearRange=M(0,5000);c.sight.peripheralRange=M(0,15000);c.sight.halfAngle=M(0,250);c.sight.peripheralHalfAngle=M(250,500);c.sight.maxQueries=uint32_t(P(0,3)?100000:P(0,60));
  c.hearing.maxNoises=uint32_t(P(0,12));c.hearing.maxQueries=uint32_t(P(0,3)?9999:P(0,40));c.trail.lifetime=uint32_t(P(1,60));c.trail.range=M(500,9000);c.trail.maxMarkers=uint32_t(P(1,60));
  c.suspicion.sightGain=P(0,300);c.suspicion.trailGain=P(0,300);c.suspicion.decayPerTick=P(0,60);c.suspicion.decayDelay=uint32_t(P(0,20));c.alert.radius=M(0,30000);c.alert.delay=uint32_t(P(1,12));c.alert.receivedMilli=P(0,1000);c.alert.maxPending=uint32_t(P(0,3)?999:P(0,5));c.alert.relay=P(0,1);
  c.search.giveUpTicks=uint32_t(P(1,60));c.search.pointRadius=M(100,9000);c.search.candidateRadius=M(0,30000);c.search.maxPoints=uint32_t(P(1,12));c.hiding.enterRange=M(0,9000);}
  if(W(6))switch(P(0,11)){case 0:c.sight.nearRange=M(-10,90000);break;case 1:c.sight.halfAngle=M(-10,900);break;case 2:c.sight.farMilli=P(-1,1100);break;case 3:c.sight.minMilli=P(0,1001);break;case 4:c.hearing.maxRadius=M(-1,1);break;case 5:c.trail.lifetime=0;break;case 6:c.suspicion.searchingAt=P(0,1100);break;case 7:c.suspicion.maximum=P(0,1100);break;case 8:c.alert.delay=0;break;case 9:c.search.maxPoints=uint32_t(P(0,70));break;case 10:c.hiding.enterRange=M(-5,1100000);break;default:c.alert.receivedMilli=P(-1,1100);}
  return c;}
std::vector<int64_t> ids(int most){std::vector<int64_t> v;int64_t k=0;for(int i=0,n=int(P(0,3));i<n;++i){k+=P(1,3);if(k<=most)v.push_back(k);}if(W(60))v.push_back(1);return v;}
template<class D>D definitions(){D d;for(int64_t i=1;i<=4;++i){auto&x=d.disguises[i];x.id=W(80)?9:i;x.factions=ids(4);x.zones=ids(4);x.blownBy=ids(5);x.scaleMilli=P(0,1000);x.trespassScaleMilli=P(0,2000);}for(int64_t i=1;i<=6;++i){auto&x=d.spots[i];x.id=i;x.position=at();x.capacity=uint32_t(P(W(60)?0:1,3));}return d;}
template<class I>I input(int no,int nt,std::vector<Vec3>&op,std::vector<Vec3>&tp){I in;for(int i=0;i<no;++i){if(!P(0,20))continue;auto&o=in.observers.emplace_back();o.id=W(300)?3:i+1;o.team=P(0,30)?i%4:P(0,3);op[i].x+=M(-600,600);op[i].z+=M(-600,600);o.position=op[i];o.yaw=M(-1000,1000);o.sightMilli=scale();o.hearingMilli=scale();o.trailMilli=scale();}
  for(int i=0;i<nt;++i){if(!P(0,20))continue;auto&t=in.targets.emplace_back();t.id=i+no/2;if(!t.id)t.id=999;t.team=i%3;tp[i].x+=M(-600,600);tp[i].z+=M(-600,600);t.position=tp[i];t.lightMilli=scale();t.coverMilli=scale();t.stanceMilli=scale();t.visibilityMilli=scale();t.zone=P(0,4);t.actions=ids(5);if(!P(0,12))t.equipDisguise=P(0,W(20)?5:4);if(!P(0,8))t.enterHiding=P(1,W(20)?7:6);t.exitHiding=!P(0,12);t.leaveTrail=!P(0,3);t.trailMilli=P(0,1500);}
  int64_t k=0;for(int i=0,n=int(P(0,14));i<n;++i){auto&x=in.noises.emplace_back();k+=P(1,3);x.id=k;x.source=P(0,3)?P(1,no+nt):0;x.team=P(0,3);x.position=at();x.radius=M(100,60000);x.loudnessMilli=P(0,1)?P(0,4000):1000;}
  k=0;for(int i=0,n=int(P(0,1)*P(0,40));i<n;++i){auto&x=in.candidates.emplace_back();k+=P(1,3);x.id=k;x.position=at();x.spot=P(0,2)?0:P(1,6);}
  if(P(0,1)){std::reverse(in.targets.begin(),in.targets.end());std::reverse(in.noises.begin(),in.noises.end());}if(P(0,1))std::rotate(in.observers.begin(),in.observers.begin()+in.observers.size()/2,in.observers.end());return in;}
#define PAIR(o,n,eo,en) auto s_##o=rng();rng.seed(s_##o);auto o=eo;rng.seed(s_##o);auto n=en;
using Clock=std::chrono::steady_clock;
int main(int c,char**v){
  nemi_fdg_on_error([](void*,const char*m){printf("ERR %s\n",m);exit(1);},nullptr);
  int runs=atoi(v[2]);int force=c>3?atoi(v[3]):0;uint32_t tick=0;
  for(int run=0;run<runs;++run){rng.seed(uint64_t(atoi(v[1]))*7919+run);wild=!force&&run%3==2;tick=run%9==8?0xffffff90u:uint32_t(P(1,5));area=force?40000:run%2?20000:8000;
    int no=force?force:int(P(1,run%5?14:60)),nt=force?force:int(P(1,run%5?14:60));std::vector<Vec3> op(no),tp(nt);for(auto&x:op)x=at();for(auto&x:tp)x=at();auto op2=op,tp2=tp;
    PAIR(oc,nc,config<O::SensesConfig>(),config<N::SensesConfig>())PAIR(od,nd,definitions<O::SenseDefinitions>(),definitions<N::SenseDefinitions>())SAME(O::sensesConfigError(oc),N::sensesConfigError(nc));SAME(O::valid(od),N::valid(nd));
    O::SensesState os;N::SensesState ns;
    for(int step=0;step<(force?30:60);++step){tick+=P(0,9)?1:uint32_t(P(0,9));
      PAIR(oi,ni,input<O::SensesInput>(no,nt,op,tp),input<N::SensesInput>(no,nt,op2,tp2))
      auto salt=rng();std::vector<std::pair<int64_t,int64_t>> qo,qn;
      auto t0=Clock::now();auto a=O::stepSenses(oc,od,os,tick,oi,[&](auto&o,auto&t){if(!force)qo.push_back({o.id,t.id});return (uint64_t(o.id*31+t.id*17)^salt)%4!=0;},[&](auto&o,auto&n){if(!force)qo.push_back({-o.id,n.id});return int64_t((uint64_t(o.id*31+n.id*17)^salt)%1200)-50;});
      auto t1=Clock::now();auto b=N::stepSenses(nc,nd,ns,tick,ni,[&](auto&o,auto&t){if(!force)qn.push_back({o.id,t.id});return (uint64_t(o.id*31+t.id*17)^salt)%4!=0;},[&](auto&o,auto&n){if(!force)qn.push_back({-o.id,n.id});return int64_t((uint64_t(o.id*31+n.id*17)^salt)%1200)-50;});
      auto t2=Clock::now();to+=std::chrono::duration<double>(t1-t0).count();tn+=std::chrono::duration<double>(t2-t1).count();
      SAME(a.has_value(),b.has_value());SAME(qo,qn);if(a&&b){++ok;SAME(bytes(*a),bytes(*b));ev+=a->events.size();for(auto&e:a->events)++kinds[int(e.kind)];}
      SAME(bytes(os),bytes(ns));SAME(O::valid(os),N::valid(ns));if(bad>5)return 1;
      if(!oi.observers.empty()&&!oi.targets.empty()){auto x=O::sampleSight(oc.sight,oi.observers[0],oi.targets[0]);auto y=N::sampleSight(nc.sight,ni.observers[0],ni.targets[0]);SAME(x.strength,y.strength);SAME(x.baseMilli,y.baseMilli);SAME(int(x.zone),int(y.zone));SAME(x.distance,y.distance);
        auto p=O::planSearch(oc.search,oi.targets[0].position,oi.candidates);auto q=N::planSearch(nc.search,ni.targets[0].position,ni.candidates);SAME(p.size(),q.size());for(size_t i=0;i<p.size()&&i<q.size();++i)SAME(p[i].position,q[i].position);}
      if(wild&&!P(0,8)){auto k=P(0,9);auto spoil=[&](auto&s){switch(k){case 0:s.lastTick=0;break;case 1:if(!s.markers.empty())s.markers.back().owner=0;break;case 2:if(!s.alerts.empty())s.alerts.back().sentAt=s.alerts.back().deliverAt;break;case 3:if(!s.observers.empty())s.observers.begin()->second.search.next=99;break;case 4:if(!s.disguises.empty())s.disguises.begin()->second.disguise=0;break;case 5:if(!s.hiding.empty())s.hiding.begin()->second.revealedTo={4,4};break;case 6:s.nextMarker=1;break;case 7:if(!s.observers.empty()&&!s.observers.begin()->second.targets.empty())s.observers.begin()->second.targets.begin()->second.lastKnownTick=tick+1;break;case 8:s.initialized=false;break;default:s.nextMarker=INT64_MAX;}};auto x=os;auto y=ns;spoil(x);spoil(y);SAME(O::valid(x),N::valid(y));auto a=O::stepSensesOpen(oc,od,x,tick+1,oi);auto b=N::stepSensesOpen(nc,nd,y,tick+1,ni);SAME(a.has_value(),b.has_value());SAME(bytes(x),bytes(y));}
    }
  }
  printf("checks %ld bad %ld ok %ld events %ld  old %.2f ms new %.2f ms |",checks,bad,ok,ev,to*1e3,tn*1e3);for(int k:kinds)printf(" %d",k);puts("");
}
