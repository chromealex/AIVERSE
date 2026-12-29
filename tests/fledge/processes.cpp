// The processes of the world (engine/fledge/processes.fdg, imprint, evolve, society, crowd, echo, circuit, granular, morph, aether) against the digests of the
// C++ code they came from: random worlds whose entities come and go, steps that are refused, ticks that are left out, and the loads of PHYSIS.
#include "engine/world/WorldProcesses.h"
#include "nemilib/world/ImprintEcs.h"
#include "nemilib/world/EvolveEcs.h"
#include "nemilib/world/SocietyEcs.h"
#include "nemilib/world/CrowdEcs.h"
#include "nemilib/world/EchoEcs.h"
#include "nemilib/world/CircuitEcs.h"
#include "nemilib/world/GranularEcs.h"
#include "nemilib/world/WorldProcessGravity.h"
#include "nemilib/world/AetherPhysisStratification.h"
#include "engine/world/MorphPhysisGravity.h"
#include <cstdio>
#include <random>
using namespace nemi; using I=int64_t; namespace wp=nemi::lib::worldprocess;
static uint64_t H; static void h(uint64_t v){H^=v+0x9e3779b97f4a7c15ull+(H<<6)+(H>>2);H*=0xff51afd7ed558ccdull;}
struct R{std::mt19937_64 g;int b(int n){return int(g()%uint64_t(n));}I s(I m){return I(g()%uint64_t(2*m+1))-m;}I u(I m){return I(g()%uint64_t(m+1));}bool one(int n){return b(n)==0;}};
static void he(Entity e){h(e.packed());}
struct Set{World w;std::vector<Entity> a,b,c,d;Entity mk(){return w.create();}
  Entity pick(R& r,std::vector<Entity>& v){if(v.empty()||r.one(40))return r.one(2)?kNullEntity:Entity{uint32_t(r.b(60)),uint32_t(r.b(3))};return v[r.b(int(v.size()))];}
  void kill(R& r,std::vector<Entity>& v){if(v.empty())return;int i=r.b(int(v.size()));w.destroy(v[i]);v.erase(v.begin()+i);}
  // slots used again so that the order of rows and of entities differ
  void churn(R& r){std::vector<Entity> t;for(int i=r.b(30);i-->0;)t.push_back(w.create());while(!t.empty()){int i=r.b(int(t.size()));if(r.b(4))w.destroy(t[i]);t.erase(t.begin()+i);}}
};
template<class T,class F> void each(World& w,std::vector<Entity>& v,F f){for(auto e:v){if(auto* x=w.tryGet<T>(e))f(*x);else h(7);}}
static uint32_t next(R& r,uint32_t t){return r.one(12)?t:r.one(20)?t+uint32_t(r.b(12000)):r.one(60)?t-1:t+1;}
static void imp(R& r){Set s;s.churn(r);auto cell=[&]{Entity e=s.mk();imprint::Cell c;c.footprint=r.u(1000000);c.scent=r.u(1000000);c.residue=r.one(3)?0:r.u(1000);c.footprintFade=r.u(100);c.scentFade=r.u(100000);c.enabled=!r.one(8);s.w.add<imprint::Cell>(e,c);s.a.push_back(e);};
  auto link=[&]{Entity e=s.mk();imprint::Link l{s.pick(r,s.a),s.pick(r,s.a),r.u(r.one(2)?100000:50),!r.one(9)};s.w.add<imprint::Link>(e,l);s.b.push_back(e);};
  auto dep=[&]{Entity e=s.mk();imprint::Deposit l{s.pick(r,s.a),r.u(100000),r.u(1000),r.u(100),!r.one(9)};s.w.add<imprint::Deposit>(e,l);s.c.push_back(e);};
  for(int i=r.b(20);i-->0;)cell();for(int i=r.b(40);i-->0;)link();for(int i=r.b(8);i-->0;)dep();uint32_t t=5;
  for(int k=0;k<16;++k){if(r.one(4))s.kill(r,s.a);if(r.one(4))cell();if(r.one(4))s.kill(r,s.b);if(r.one(3))link();if(r.one(5))dep();
    if(r.one(40)&&!s.c.empty())s.w.get<imprint::Deposit>(s.c[0]).scent=-1;if(r.one(60)&&!s.a.empty())s.w.get<imprint::Cell>(s.a[0]).scent=2000000;if(r.one(40)&&!s.b.empty())s.w.get<imprint::Link>(s.b[0]).transfer=100001;
    t=next(r,t);if(r.one(6)){uint32_t q=t;for(auto e:s.a)s.w.get<imprint::Cell>(e).sampledTick=q-1;}
    h(imprint::advance(s.w,t));each<imprint::Cell>(s.w,s.a,[](auto& c){h(c.footprint);h(c.scent);h(c.residue);h(c.sampledTick);h(c.enabled);});}}
static void evo(R& r){Set s;s.churn(r);auto cell=[&]{Entity e=s.mk();evolve::Region c;c.durability=r.u(1000000000);c.fertility=r.u(1000000000);c.succession=r.u(1000000000);c.pollution=r.u(1000);c.enabled=!r.one(8);s.w.add<evolve::Region>(e,c);s.a.push_back(e);};
  auto pr=[&]{Entity e=s.mk();I m=r.one(2)?1000000:1000;evolve::Pressure p{s.pick(r,s.a),r.u(m),r.u(m),r.u(m),r.u(m),r.u(m),r.u(m),r.u(m),r.u(m),!r.one(9)};s.w.add<evolve::Pressure>(e,p);s.b.push_back(e);};
  for(int i=r.b(20);i-->0;)cell();for(int i=r.b(40);i-->0;)pr();uint32_t t=5;
  for(int k=0;k<16;++k){if(r.one(4))s.kill(r,s.a);if(r.one(4))cell();if(r.one(4))s.kill(r,s.b);if(r.one(3))pr();if(r.one(50)&&!s.b.empty())s.w.get<evolve::Pressure>(s.b[0]).wear=-1;
    t=next(r,t);h(evolve::advance(s.w,t));each<evolve::Region>(s.w,s.a,[](auto& c){h(c.durability);h(c.fertility);h(c.succession);h(c.pollution);h(c.sampledTick);});}}
static void soc(R& r){Set s;s.churn(r);auto cell=[&]{Entity e=s.mk();society::Person p;p.knowledge=r.g()&r.g()&r.g();p.credibility=uint16_t(r.b(1001));p.acceptance=uint32_t(r.b(600000));p.enabled=!r.one(8);s.w.add<society::Person>(e,p);if(r.one(3))s.w.add<society::DisclosureScope>(e,society::DisclosureScope{r.g(),r.g()});s.a.push_back(e);};
  auto con=[&]{Entity e=s.mk();society::Contact c{s.pick(r,s.a),s.pick(r,s.a),uint16_t(r.b(1001)),!r.one(9)};s.w.add<society::Contact>(e,c);s.b.push_back(e);};
  auto msg=[&]{Entity e=s.mk();society::Message m{s.pick(r,s.a),r.g()&r.g(),!r.one(5)};s.w.add<society::Message>(e,m);s.c.push_back(e);};
  for(int i=r.b(20);i-->0;)cell();for(int i=r.b(40);i-->0;)con();for(int i=r.b(5);i-->0;)msg();uint32_t t=5;
  for(int k=0;k<16;++k){if(r.one(4))s.kill(r,s.a);if(r.one(4))con();if(r.one(5))msg();if(r.one(60)&&!s.b.empty())s.w.get<society::Contact>(s.b[0]).trust=1001;if(r.one(60)&&!s.a.empty())s.w.get<society::Person>(s.a[0]).credibility=1001;
    t=next(r,t);h(society::advance(s.w,t));each<society::Person>(s.w,s.a,[](auto& c){h(c.knowledge);h(c.sampledTick);});}}
static void cro(R& r){Set s;s.churn(r);I m=r.one(2)?300:1000000;auto ag=[&]{Entity e=s.mk();crowd::Agent a;a.x=r.s(m);a.z=r.s(m);a.goalX=r.s(m);a.goalZ=r.s(m);a.radius=r.u(40);a.speed=r.u(r.one(2)?30:1000);a.enabled=!r.one(8);s.w.add<crowd::Agent>(e,a);s.a.push_back(e);};
  auto sl=[&]{Entity e=s.mk();crowd::Slot a{r.s(m),r.s(m),!r.one(6)};s.w.add<crowd::Slot>(e,a);s.b.push_back(e);};
  auto pf=[&]{Entity e=s.mk();crowd::Preference p;p.agent=s.pick(r,s.a);for(auto& o:p.options)o=s.pick(r,s.b);p.enabled=!r.one(9);s.w.add<crowd::Preference>(e,p);s.c.push_back(e);};
  for(int i=r.b(25);i-->0;)ag();for(int i=r.b(20);i-->0;)sl();for(int i=r.b(30);i-->0;)pf();uint32_t t=5;
  for(int k=0;k<16;++k){if(r.one(4))s.kill(r,s.a);if(r.one(4))ag();if(r.one(5))s.kill(r,s.b);if(r.one(5))pf();if(r.one(70)&&!s.b.empty())s.w.get<crowd::Slot>(s.b[0]).x=1000001;if(r.one(70)&&!s.a.empty())s.w.get<crowd::Agent>(s.a[0]).speed=1001;
    t=next(r,t);h(crowd::advance(s.w,t));each<crowd::Agent>(s.w,s.a,[](auto& c){h(c.x);h(c.z);he(c.allocated);h(c.sampledTick);});}}
static void ech(R& r){Set s;s.churn(r);auto z=[&]{Entity e=s.mk();s.w.add<echo::AcousticZone>(e,echo::AcousticZone{!r.one(8)});s.a.push_back(e);};
  auto p=[&]{Entity e=s.mk();echo::AcousticPortal q{s.pick(r,s.a),s.pick(r,s.a),r.u(r.one(4)?1000000:200000),r.b(3)!=0,!r.one(9)};if(r.one(30))q.loss=-1;s.w.add<echo::AcousticPortal>(e,q);s.b.push_back(e);};
  auto em=[&]{Entity e=s.mk();echo::AcousticEmitter q{s.pick(r,s.a),r.one(3)?500000:r.u(1000000),!r.one(9)};if(r.one(30))q.intensity=1000001;s.w.add<echo::AcousticEmitter>(e,q);s.c.push_back(e);};
  auto rc=[&]{Entity e=s.mk();if(!r.one(9)){echo::AcousticReceiver q{s.pick(r,s.a),r.u(r.one(2)?1000000:20),!r.one(9)};s.w.add<echo::AcousticReceiver>(e,q);}if(!r.one(9))s.w.add<echo::AcousticHearing>(e);s.d.push_back(e);};
  for(int i=r.b(20);i-->0;)z();for(int i=r.b(40);i-->0;)p();for(int i=r.b(6);i-->0;)em();for(int i=r.b(12);i-->0;)rc();
  for(uint32_t k=0;k<8;++k){if(r.one(3))s.kill(r,s.a);if(r.one(3))z();if(r.one(3))s.kill(r,s.b);if(r.one(3))p();if(r.one(3))s.kill(r,s.c);if(r.one(3))em();
    h(echo::propagate(s.w,k+3));each<echo::AcousticHearing>(s.w,s.d,[](auto& c){he(c.source);h(c.intensity);h(c.sampledTick);h(c.audible+2*c.valid);});}}
static void cir(R& r){Set s;s.churn(r);circuit::PowerCache cache;auto n=[&]{Entity e=s.mk();circuit::Node q;q.supply=r.b(4)?0:r.u(60);q.demand=r.u(20);q.drive=r.one(2);q.signal=r.one(3);q.enabled=!r.one(9);s.w.add<circuit::Node>(e,q);s.a.push_back(e);};
  auto wi=[&]{Entity e=s.mk();circuit::Wire q{s.pick(r,s.a),s.pick(r,s.a),r.b(3)!=0,!r.one(9)};s.w.add<circuit::Wire>(e,q);s.b.push_back(e);};
  auto g=[&]{Entity e=s.mk();circuit::Gate q{s.pick(r,s.a),s.pick(r,s.a),s.pick(r,s.a),circuit::Op(r.b(4)),!r.one(9)};s.w.add<circuit::Gate>(e,q);s.c.push_back(e);};
  for(int i=r.b(25);i-->0;)n();for(int i=r.b(40);i-->0;)wi();for(int i=r.b(4);i-->0;)g();uint32_t t=5;
  for(int k=0;k<20;++k){if(r.one(8))s.kill(r,s.a);if(r.one(8))n();if(r.one(4))s.kill(r,s.b);if(r.one(4))wi();if(r.one(6))g();if(r.one(5))s.kill(r,s.c);if(r.one(3)&&!s.a.empty())s.w.get<circuit::Node>(s.pick(r,s.a)==kNullEntity?s.a[0]:s.a[r.b(int(s.a.size()))]).demand=r.u(30);
    if(r.one(80)&&!s.c.empty())s.w.get<circuit::Gate>(s.c[0]).operation=circuit::Op(9);
    t=next(r,t);lib::PowerAllocationActivity a{};h(r.one(9)?circuit::advance(s.w,t):circuit::advance(s.w,t,cache,&a));h(a.components);h(a.recomputedComponents);h(a.recomputedVertices);h(a.topologyVertices);h(a.generatorTraversals);
    each<circuit::Node>(s.w,s.a,[](auto& c){h(c.powered+2*c.signal);h(c.sampledTick);});}}
static granular::Field field(R& r){granular::Field f;f.width=uint16_t(1+r.b(r.one(5)?128:12));f.height=uint16_t(1+r.b(12));f.capacity=1+r.u(1000);f.mass.assign(size_t(f.width)*f.height,0);f.solid.assign(f.mass.size(),0);f.enabled=!r.one(9);int d=1+r.b(6);
  for(size_t i=0;i<f.mass.size();++i){if(r.one(8))f.solid[i]=1;else if(r.one(d))f.mass[i]=r.one(3)?f.capacity:r.u(f.capacity);}if(r.one(40))f.mass[0]=-1;if(r.one(60))f.solid.pop_back();return f;}
static void hf(const granular::Field& f){for(I m:f.mass)h(m);h(f.sampledTick);h(f.width);}
static void gra(R& r){Set s;s.churn(r);auto fi=[&]{Entity e=s.mk();s.w.add<granular::Field>(e,field(r));s.a.push_back(e);};
  auto so=[&]{Entity e=s.mk();granular::Source q{s.pick(r,s.a),uint16_t(r.b(8)),uint16_t(r.b(5)),r.s(30),!r.one(9)};s.w.add<granular::Source>(e,q);s.b.push_back(e);};
  for(int i=r.b(4);i-->0;)fi();for(int i=r.b(3);i-->0;)so();uint32_t t=5;bool grav=r.one(2);
  for(int k=0;k<16;++k){if(r.one(9))s.kill(r,s.a);if(r.one(9))fi();if(r.one(2))s.kill(r,s.b);if(r.one(3))so();t=next(r,t);
    if(grav){const int part=r.one(50)?1:100;Vec3 g{Real::fromRatio(r.s(900),part),Real::fromRatio(r.s(900),100),Real{}};if(r.one(9))g={};bool no=r.one(30);h(wp::advanceGranularWithGravity(s.w,t,[&](const World&,Entity e)->std::optional<Vec3>{if(no)return {};return e.index%2?g:Vec3{-g.y,g.x,g.z};}));}
    else h(granular::advance(s.w,t));
    each<granular::Field>(s.w,s.a,hf);}
  for(int k=0;k<4;++k){auto f=field(r);h(granular::valid(f));for(uint32_t q=0;q<5;++q){granular::SettlementActivity a{};if(r.one(3))h(wp::settleWithGravity(f,q,{Real::fromInt(int(r.s(9))),Real::fromInt(int(r.s(9))),Real{}}));else h(granular::settle(f,q,&a));hf(f);h(a.sourceRows);h(a.activeRows);h(a.skippedRows);h(a.candidateCells);h(a.transfers);h(a.movedMass);}}}
static void mor(R& r){Set s;s.churn(r);I m=r.one(3)?1000000:2000;auto n=[&]{Entity e=s.mk();morph::Node q;q.x=r.s(m);q.y=r.s(m);q.z=r.s(m);q.vx=r.s(m);q.vy=r.s(m);q.vz=r.s(m);q.restX=r.s(m);q.restY=r.s(m);q.restZ=r.s(m);q.drag=r.u(1000);q.anchored=r.one(6);q.enabled=!r.one(9);s.w.add<morph::Node>(e,q);
    if(r.one(3)){Transform t;t.pos={Real::fromInt(int(r.s(50))),Real::fromInt(int(r.s(50))),Real::fromInt(int(r.s(50)))};t.yaw=Real::fromRatio(r.b(100),100);s.w.add<Transform>(e,t);}if(r.one(3)){morph::GravityBinding b{};b.frameOwner=s.pick(r,s.a);b.impulseMilli=r.b(1000);b.unitsPerMetre=1+r.b(100);b.relative=r.one(3);s.w.add<morph::GravityBinding>(e,b);}s.a.push_back(e);};
  auto sp=[&]{Entity e=s.mk();morph::Spring q{s.pick(r,s.a),s.pick(r,s.a),r.s(m),r.s(m),r.s(m),r.u(1000),!r.one(9)};s.w.add<morph::Spring>(e,q);s.b.push_back(e);};
  auto fo=[&]{Entity e=s.mk();morph::Force q{s.pick(r,s.a),r.s(m),r.s(m),r.s(m),!r.one(9)};s.w.add<morph::Force>(e,q);s.c.push_back(e);};
  for(int i=r.b(20);i-->0;)n();for(int i=r.b(50);i-->0;)sp();for(int i=r.b(10);i-->0;)fo();uint32_t t=5;int kind=r.b(3);
  for(int k=0;k<16;++k){if(r.one(5))s.kill(r,s.a);if(r.one(5))n();if(r.one(4))s.kill(r,s.b);if(r.one(4))sp();if(r.one(90)&&!s.b.empty())s.w.get<morph::Spring>(s.b[0]).stiffness=1001;t=next(r,t);
    for(int q=r.b(3);q-->0&&!s.a.empty();){Entity to=s.a[r.b(int(s.a.size()))];uint32_t at=r.one(20)?t+1:t;morph::Impact p{r.s(m),r.s(m),r.s(m),at,true};h(morph::enqueueImpact(s.w,to,at,p.x,p.y,p.z));}
    if(kind==0)h(morph::advance(s.w,t));else if(kind==1)h(morph::advanceWithPhysisGravity(s.w,nullptr,t));else{I bad=r.one(20)?1000001:0;bool no=r.one(30);h(morph::advanceWithLoad(s.w,t,[&](const World&,Entity e,const morph::Node& q)->std::optional<std::array<I,3>>{if(no&&e.index%5==0)return {};return std::array<I,3>{q.x/10+bad,I(e.index),-q.y/7};}));}
    each<morph::Node>(s.w,s.a,[](auto& c){h(c.x);h(c.y);h(c.z);h(c.vx);h(c.vy);h(c.vz);h(c.sampledTick);});each<morph::Impact>(s.w,s.a,[](auto& c){h(c.x);h(c.applyTick);h(c.pending);});}}
static void aet(R& r){Set s;s.churn(r);bool full=r.one(4),lean=r.one(2);auto c=[&]{Entity e=s.mk();aether::GasCell q;q.smoke=r.u(full?1000000000:100000);q.toxin=r.one(3)?0:r.u(1000);q.oxygen=r.u(100000000);q.enabled=!r.one(9);s.w.add<aether::GasCell>(e,q);
    if(lean){Transform t;t.pos={Real::fromInt(int(r.s(50))),Real::fromInt(int(r.s(50))),Real::fromInt(int(r.s(50)))};if(!r.one(60))s.w.add<Transform>(e,t);if(r.one(2)){physis::Atmosphere a{};a.temperature=Real::fromInt(int(r.s(60)));s.w.add<physis::Atmosphere>(e,a);}}s.a.push_back(e);};
  auto d=[&]{Entity e=s.mk();aether::GasDuct q{s.pick(r,s.a),s.pick(r,s.a),r.one(6)?0:r.u(r.one(2)?10000000:300),r.one(3),!r.one(9)};s.w.add<aether::GasDuct>(e,q);s.b.push_back(e);};
  auto f=[&]{Entity e=s.mk();aether::GasFlux q{s.pick(r,s.a),r.s(100),r.u(50),r.s(100000),!r.one(9)};s.w.add<aether::GasFlux>(e,q);s.c.push_back(e);};
  if(lean){Entity g=s.mk();physis::GravityField q{};q.mode=r.one(2)?physis::GravityMode::Uniform:physis::GravityMode(1);q.acceleration={Real::fromInt(1),Real::fromInt(-9),Real::fromInt(int(r.s(4)))};q.radiusMeters=Real::fromInt(100);q.overrideBaseline=r.one(2);q.enabled=true;s.w.add<physis::GravityField>(g,q);}
  for(int i=r.b(20);i-->0;)c();for(int i=r.b(50);i-->0;)d();for(int i=r.b(5);i-->0;)f();uint32_t t=5;
  for(int k=0;k<16;++k){if(r.one(5))s.kill(r,s.a);if(r.one(5))c();if(r.one(4))s.kill(r,s.b);if(r.one(4))d();if(r.one(90)&&!s.b.empty())s.w.get<aether::GasDuct>(s.b[0]).maximumPerTick=-1;if(r.one(4))s.kill(r,s.c);if(r.one(5))f();t=next(r,t);
    h(lean?aether::advanceWithStratification(s.w,nullptr,t):aether::advance(s.w,t));each<aether::GasCell>(s.w,s.a,[](auto& c){h(c.smoke);h(c.toxin);h(c.oxygen);h(c.sampledTick);});}}
static void ker(R& r){size_t n=r.b(10);auto pl=[&]{return size_t(r.b(int(n)+(r.one(60)?2:0)+(n?0:1)));};std::vector<std::pair<size_t,size_t>> w;std::vector<wp::Edge> e;std::vector<wp::Flow> f;std::vector<wp::AcousticEdge> a;
  if(n)for(int i=r.b(20);i-->0;){size_t x=pl(),y=pl();w.push_back({x,y});e.push_back({x,y,r.s(5)});f.push_back({x,y,r.one(50)?-1:r.u(r.one(9)?INT64_MAX/2:50)});a.push_back({x,y,r.one(90)?-1:r.u(60)});}
  std::vector<bool> b(n);for(size_t i=0;i<n;++i)b[i]=r.one(4);auto hb=[](const std::vector<bool>& v){h(v.size());for(bool x:v)h(x);};
  hb(wp::supported(n,b,e));hb(wp::energize(n,b,w));hb(wp::shareKnowledge(b,w));std::vector<I> m(n);for(auto& x:m)x=r.one(12)?r.u(INT64_MAX-1):r.u(300);if(r.one(40)&&n)m[0]=-1;h(wp::diffuse(m,f));for(I x:m)h(x);
  const size_t from=pl();const I power=r.one(30)?-1:r.u(200);auto l=wp::audibility(n,from,power,a);h(l.size());for(I x:l)h(x);std::vector<std::vector<size_t>> p(r.b(8));for(auto& x:p)for(int i=r.b(4);i-->0;)x.push_back(size_t(r.b(8)));for(I x:wp::assignSlots(p,6))h(x);
  I x=r.s(r.one(3)?INT64_MAX/2-1:5000);{const I rest=r.s(r.one(3)?INT64_MAX/2-1:5000),stiff=r.b(1005);h(wp::relax(x,rest,stiff));}h(x);x=r.s(500);h(wp::erode(x,r.s(400)));h(x);x=r.s(50000);{const I loss=r.s(400)+300,ticks=r.s(300)+200;h(wp::age(x,loss,ticks));}h(x);
  int W=1+r.b(6),q=1+r.b(6);std::vector<I> g(size_t(W*q+(r.one(30))));for(auto& v:g)v=r.u(20);for(int i=0;i<4;++i){h(wp::settle(g,W,q,20));for(I v:g)h(v);}
  std::array<std::vector<I>,3> sp;for(auto& v:sp){v.resize(n);for(auto& y:v)y=r.u(100);}wp::DiffusionActivity ac{};h(wp::diffuseSpecies(sp,f,&ac));h(ac.directedFlows);h(ac.activeFlows);h(ac.transfers);h(ac.activeSpecies);for(auto& v:sp)for(I y:v)h(y);}
int main(int argc,char** argv){
 const bool print=argc>1;(void)argv;int bad=0;
#if NEMI_NUMERIC_FLOAT
 const int kind=1;
#else
 const int kind=0;
#endif
 struct Case{const char* name;void(*run)(R&);uint64_t was[2];};
 const Case all[]={
  {"imprint",imp,{0x0a33659d4519e2c5,0x0a33659d4519e2c5}},
  {"evolve",evo,{0x471bc15fd4b0715b,0x471bc15fd4b0715b}},
  {"society",soc,{0xa1040a94254dfc66,0xa1040a94254dfc66}},
  {"crowd",cro,{0xf2ac6c4a1ec68178,0xf2ac6c4a1ec68178}},
  {"echo",ech,{0xd20aa10add55ceec,0xd20aa10add55ceec}},
  {"circuit",cir,{0x990ed4d97bf46c69,0x990ed4d97bf46c69}},
  {"granular",gra,{0xb5ac2f210f034dbf,0xb5ac2f210f034dbf}},
  {"morph",mor,{0x1612426fec2b807b,0x1612426fec2b807b}},
  {"aether",aet,{0x6847fffc2c9f22f4,0xbf30601b2d031b91}},
  {"kernels",ker,{0xa1a837113eb90edb,0xa1a837113eb90edb}},
 };
 for(const auto& a:all){uint64_t sum=0;for(int i=0;i<120;++i){H=1;R r{std::mt19937_64(uint64_t(77)<<32|unsigned(i))};a.run(r);sum=sum*0x100000001b3ull^H;}
  if(print)std::printf("%s %016llx\n",a.name,(unsigned long long)sum);else if(sum!=a.was[kind]){std::printf("processes: %s is %016llx\n",a.name,(unsigned long long)sum);++bad;}}
 if(!print&&!bad)std::printf("processes ok\n");return bad?1:0;}
