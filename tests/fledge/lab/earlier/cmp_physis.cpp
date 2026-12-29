#include "engine/physis/PhysisTornado.h"
#include "engine/physis/PhysisWeather.h"
#include "engine/physis/PhysisForces.h"
#include "engine/physis/PhysisLightning.h"
#include "engine/physis/PhysisAreaSnowpack.h"
#include "engine/physis/PhysisSnowContactKernel.h"
#include "old/physis/PhysisTornado.h"
#include "old/physis/PhysisWeather.h"
#include "old/physis/PhysisForces.h"
#include "old/physis/PhysisLightning.h"
#include "old/physis/PhysisAreaSnowpack.h"
#include <random>
#include <chrono>
#include <cstdio>
using namespace nemi; namespace N=nemi::physis; namespace O=nemi::oldphy;
extern "C" void nemi_fdg_on_error(void(*)(void*,const char*),void*);
std::mt19937_64 rng;
int64_t R(int64_t a,int64_t b){return a+int64_t(rng()%uint64_t(b-a+1));}
Real F(double a,double b){ return Real::fromRatio(R(int64_t(a*4096),int64_t(b*4096)),4096);}
double tn=0,to=0; long cells=0,calls=0; double tt[2];
template<class A,class B> bool same(const A& a,const B& b){static_assert(sizeof(A)==sizeof(B));return !memcmp(&a,&b,sizeof(A));}
#define EACH(X) X(Atmosphere) X(Surface) X(HazardCell) X(SnowpackLayer) X(WeatherFront) X(ForceOutput)
template<class T> void add(World& w,Entity e,const T& v){w.add<T>(e,v);}
template<class T> void res(World& w,const T& v){w.setResource<T>(v);}
long checks=0;
template<class E> std::string bytesOf(const E& e){std::string b;Archive a(&b);io(a,const_cast<E&>(e));return b;}
template<class B,class A> B through(const A& a){std::string b=bytesOf(a);Archive r(b);B out;io(r,out);if(!r.ok()){puts("io");exit(1);}return out;}
template<class S> std::string stormBytes(const S& c){auto& e=const_cast<S&>(c);std::string b;Archive a(&b);a(e.kind,e.center,e.driftPerTick,e.eyeRadiusMeters,e.outerRadiusMeters,e.heightMeters,e.tangentialWind,e.radialInflow,e.updraft,e.precipitationBoost,e.pressureDrop,e.startTick,e.durationTicks,e.clockwise,e.enabled);return b;}
O::StormEvent oldStorm(const N::StormEvent& x){std::string b=stormBytes(x);Archive a(b);O::StormEvent e;a(e.kind,e.center,e.driftPerTick,e.eyeRadiusMeters,e.outerRadiusMeters,e.heightMeters,e.tangentialWind,e.radialInflow,e.updraft,e.precipitationBoost,e.pressureDrop,e.startTick,e.durationTicks,e.clockwise,e.enabled);return e;}
struct Hit{Entity a,b;Real v;}; std::vector<Hit> hitsN,hitsO;
template<class T> bool resSame(const World&,const World&);
Real wet(void*,Real x,Real z){auto k=(x.floorInt()>>6)*7+(z.floorInt()>>6)*13;return Real::fromRatio(((k%11)+11)%11,20)-Real::fromRatio(1,4);}

template<class A,class B,class Eq> void pools(const World& n,const World& o,const char* name,Eq eq){
  std::vector<A> x; std::vector<B> y; n.eachExistingConst<A>([&](Entity,const A& a){x.push_back(a);}); o.eachExistingConst<B>([&](Entity,const B& b){y.push_back(b);});
  if(x.size()!=y.size()){printf("DIFF count %s\n",name);exit(1);}
  for(size_t i=0;i<x.size();++i){++checks;if(!eq(x[i],y[i])){printf("DIFF %s %zu\n",name,i);exit(1);}}
}
template<class T> uint64_t H(const T& v){ uint64_t h=7; auto* p=(const unsigned char*)&v; for(size_t i=0;i<sizeof v;++i)h=h*1099511628211ull^p[i]; return h;}
int main(int c,char** v){
  rng.seed(atoi(v[1])); int rounds=c>2?atoi(v[2]):30;
  nemi_fdg_on_error([](void*,const char* e){printf("ERR %s\n",e);exit(2);},nullptr);
  WorkerPool pool(3);
  for(int r=0;r<rounds;++r){
    World n,o; bool big=r%10==9; int w=big?90:R(1,24),h=big?60:R(1,24);
    N::Settings s; s.originX=R(-40,40);s.originZ=R(-40,40);s.width=w;s.height=h;s.cellSizeMeters=R(1,200);s.seed=rng();s.baseTemperature=F(-30,35);s.baseHumidity=F(0,1);
    N::initialize(n,s); O::initialize(o,std::bit_cast<O::Settings>(s));
    auto cellsN=n.resourceConst<N::State>()->cells; auto cellsO=o.resourceConst<O::State>()->cells;
    for(size_t i=0;i<cellsN.size();++i){
      Real e=F(-20,60); n.get<N::Cell>(cellsN[i]).elevation=e;o.get<O::Cell>(cellsO[i]).elevation=e;
      if(R(0,2)==0){N::ClimateZone z;z.temperatureOffset=F(-20,20);z.humidityOffset=F(-.5,.5);z.pressureOffset=F(-50,50);z.prevailingWind={F(-20,20),F(-20,20)};z.yearTicks=R(0,300);z.phaseTicks=R(0,500);add(n,cellsN[i],z);add(o,cellsO[i],std::bit_cast<O::ClimateZone>(z));}
      if(R(0,2)==0){N::SurfaceMaterial m;m.simulation={F(0,1),F(0,.1),F(0,.5),F(0,.1),F(0,1),F(0,1),F(-5,5)};add(n,cellsN[i],m);add(o,cellsO[i],std::bit_cast<O::SurfaceMaterial>(m));}
    }
    const int side=s.cellSizeMeters; const double x0=s.originX*side,z0=s.originZ*side,x1=x0+w*side,z1=z0+h*side;
    auto P=[&](double g){return Vec3{F(x0-g,x1+g),F(-30,200),F(z0-g,z1+g)};};
    bool snow=R(0,1)&&true; if(snow){N::SnowpackConfig k;k.tickRate=R(1,60);k.snowfallMmPerHour=R(0,100000);k.meltMmPerHourPerC=R(0,3000);k.compactMmPerHour=R(0,5000);k.driftMmPerHour=R(0,100000);k.freshDensityPermille=R(50,300);k.packedDensityPermille=R(301,900);k.windStartMps=R(0,8);k.windFullMps=R(9,30);
      N::initializeSnowpack(n,k);O::initializeSnowpack(o,std::bit_cast<O::SnowpackConfig>(k));}
    else if(R(0,3)==0){res(n,N::SurfaceAuthority{true});res(o,O::SurfaceAuthority{true});}
    N::DisasterConfig d; if(R(0,1))d={F(0,1),F(0,.3),F(0,.1),F(0,.3),F(0,.3),F(0,.3),F(0,1),F(0,.05)};
    N::initializeDisasters(n,d);O::initializeDisasters(o,std::bit_cast<O::DisasterConfig>(d));
    for(size_t i=0;i<cellsN.size();++i)if(R(0,3)==0){N::HazardCell q{F(0,1),F(0,1),F(0,5),F(0,1)};n.get<N::HazardCell>(cellsN[i])=q;o.get<O::HazardCell>(cellsO[i])=std::bit_cast<O::HazardCell>(q);}
    if(R(0,2)==0){N::ActiveChunks a;a.chunkCells=R(2,9);a.chunksX=(w+a.chunkCells-1)/a.chunkCells;a.chunksZ=(h+a.chunkCells-1)/a.chunkCells;a.all=false;for(int i=0;i<a.chunksX*a.chunksZ;++i)a.active.push_back(R(0,1));
      O::ActiveChunks b;b.chunkCells=a.chunkCells;b.chunksX=a.chunksX;b.chunksZ=a.chunksZ;b.all=false;b.active=a.active;res(n,a);res(o,b);}
#define PUT(T,val) {auto V=val;Entity e=n.create();Entity f=o.create();if(e.packed()!=f.packed()){puts("ids");exit(1);}add(n,e,V);add(o,f,*(const O::T*)(const void*)&V);}
    for(int i=R(0,4);i--;){N::WeatherFront f;f.center={F(s.originX-5,s.originX+w+5),F(s.originZ-5,s.originZ+h+5)};f.velocity={F(-1,1),F(-1,1)};f.radiusCells=F(-1,20);f.temperatureDelta=F(-20,20);f.humidityDelta=F(-1,1);f.pressureDelta=F(-50,50);f.windDelta={F(-20,20),F(-20,20)};f.precipitationBoost=F(-1,1);PUT(WeatherFront,f)}
    for(int i=R(0,4);i--;){N::WindZone z;z.center=P(50);z.radiusMeters=F(-5,2000);z.velocity={F(-60,60),F(-60,60),F(-60,60)};z.gustAmplitude=F(-5,150);z.seed=rng();z.startTick=R(0,20);z.durationTicks=R(0,60);z.gustPeriodTicks=R(0,9);PUT(WindZone,z)}
    for(int i=R(0,3);i--;){N::WindShelter z;z.center=P(50);z.radiusMeters=F(-5,2000);z.attenuation=F(-.2,1.3);PUT(WindShelter,z)}
    for(int i=R(0,3);i--;){N::StormEvent e;e.kind=N::StormKind(R(0,2));e.center=P(100);e.driftPerTick={F(-3,3),F(0,0),F(-3,3)};e.eyeRadiusMeters=F(-1,400);e.outerRadiusMeters=F(100,5000);e.heightMeters=F(-1,3000);e.tangentialWind=F(-10,220);e.radialInflow=F(-5,120);e.updraft=F(-5,160);e.precipitationBoost=F(-.1,1.2);e.pressureDrop=F(-5,170);e.startTick=R(0,10);e.durationTicks=R(0,80);e.clockwise=R(0,1);e.enabled=R(0,5);Entity E=n.create();Entity G=o.create();add(n,E,e);add(o,G,oldStorm(e));}
    for(int i=R(0,3);i--;){N::GravityField g;g.mode=N::GravityMode(R(0,3));g.center=P(50);g.radiusMeters=R(0,2)?F(-3,2000):Real{};g.acceleration={F(-20,20),F(-20,20),F(-20,20)};g.radialMagnitude=F(-10,250);g.priority=R(-2,2);g.overrideBaseline=R(0,1);g.enabled=R(0,4);PUT(GravityField,g)}
    if(R(0,1)){N::GravitySettings g;g.baseline={F(-2,2),F(-20,2),F(-2,2)};g.maxAcceleration=F(-1,250);res(n,g);res(o,std::bit_cast<O::GravitySettings>(g));}
    for(int i=R(0,3);i--;){N::QuakeEvent q;q.centerX=R(s.originX-5,s.originX+w);q.centerZ=R(s.originZ-5,s.originZ+h);q.radiusCells=F(-1,30);q.magnitude=F(-.2,2);q.startTick=R(0,20);q.durationTicks=R(0,40);PUT(QuakeEvent,q)}
    for(int i=R(0,3);i--;){N::WeatherBank b;b.kind=N::WeatherBankKind(R(0,3));b.center=P(20);b.driftPerTick={F(-3,3),Real{},F(1,3)};b.radiusMeters=F(300,3000);b.heightMeters=F(10,60);b.strength=F(0,1);b.startTick=R(0,10);b.durationTicks=R(0,90);b.rampTicks=R(0,30);b.cloudBaseMeters=F(5,9);b.strikesPerMinute=F(0,600);b.igniteChance=F(0,1);b.enabled=R(0,5);PUT(WeatherBank,b)}
    auto kind=N::WeatherAirKind(R(0,4)); res(n,N::weatherAirPreset(kind)); res(o,O::weatherAirPreset(O::WeatherAirKind(kind)));
    if(!same(*n.resourceConst<N::WeatherAir>(),*o.resourceConst<O::WeatherAir>())&&(n.resourceConst<N::WeatherAir>()->dropSpeed!=o.resourceConst<O::WeatherAir>()->dropSpeed||n.resourceConst<N::WeatherAir>()->flakeSpeed!=o.resourceConst<O::WeatherAir>()->flakeSpeed)){puts("DIFF air");return 1;}
    res(n,N::LightningField{});res(o,O::LightningField{});
    for(int i=R(0,big?600:30);i--;){N::ForceReceiver f;f.position=P(50);f.velocity={F(-300,300),F(-300,300),F(-300,300)};f.massKg=F(-1,200000);f.dragCoefficient=F(-1,12);f.areaSqMeters=F(-1,1100);f.airDensity=F(-1,11);f.gravityScale=F(-110,110);f.enabled=R(0,6);
      Entity e=n.create(),g=o.create();add(n,e,f);add(o,g,std::bit_cast<O::ForceReceiver>(f));add(n,e,N::ForceOutput{});add(o,g,O::ForceOutput{});}
    for(int i=R(0,3);i--;){N::StormEvent e;e.center=P(10);e.center.y=Real{};e.eyeRadiusMeters=F(5,60);e.outerRadiusMeters=F(70,500);e.heightMeters=F(200,900);e.tangentialWind=F(10,120);e.radialInflow=F(0,30);e.updraft=F(0,80);e.startTick=R(0,8);e.durationTicks=R(0,1)?R(20,100):0;
      N::TornadoTrack t;t.mode=N::TornadoPathMode(R(0,2));t.speedPerTick=F(0,10);t.heading=F(0,1);t.turnPerTick=F(0,.1);t.rng=rng();if(R(0,1)){t.boundsMin={Real::fromInt(int64_t(x0)),Real{},Real::fromInt(int64_t(z0))};t.boundsMax={Real::fromInt(int64_t(x1)),Real{},Real::fromInt(int64_t(z1))};}for(int k=R(0,4);k--;)t.waypoints.push_back(P(0));t.loop=R(0,1);t.rampTicks=R(0,20);t.fireSuppression=F(0,1);t.fireFanning=F(0,1);t.maxDebris=R(0,60);t.debrisPerTick=F(0,6);t.debrisLifeTicks=R(5,60);
      t.damagePerTick=R(0,1)?F(0,5):Real{};t.damageRadiusMeters=R(0,1)?F(0,300):Real{};
      O::TornadoTrack u=through<O::TornadoTrack>(t); O::StormEvent f=oldStorm(e);
      if(R(0,3)){N::TornadoNature k;k.kind=N::TornadoSurfaceKind(R(0,2));k.rng=rng();k.emberPerTick=F(0,4);k.maxEmbers=R(0,60);k.emberLifeTicks=R(1,200);k.ignitePerTick=F(0,1);k.igniteStrength=F(0,1);k.scourPerTick=F(0,.1);k.emberIgnite=F(0,1);k.maxScourMeters=F(.01,1);k.depositPerTick=F(0,.3);k.soilCapacity=F(1,400);
        k.waterThresholdMeters=F(0,.4);k.waterDecayPerTick=F(0,.1);k.recoverPerTick=F(0,.1);k.spoutLandDecayPerTick=F(0,.1);k.spoutStrength=F(0,1);k.intakePerTick=F(0,.5);k.heatDecayPerTick=F(0,.2);k.quenchPerTick=F(0,.5);k.halfHeat=F(0,100);k.fire=R(0,5);k.heatDamagePerTick=R(0,1)?F(0,9):Real{};
        N::spawnTornado(n,e,t,k);O::spawnTornado(o,f,u,through<O::TornadoNature>(k));}
      else{N::spawnTornado(n,e,t);O::spawnTornado(o,f,u);}}
    if(n.resourceConst<N::GroundScourField>()){int m=R(1,20);n.resource<N::GroundScourField>()->cellMeters=m;o.resource<O::GroundScourField>()->cellMeters=m;}
    for(int i=R(0,40);i--;){Transform t;t.pos=P(0);Entity e=n.create(),g=o.create();add(n,e,t);add(o,g,t);}
    for(int i=R(0,20);i--;){Transform t;t.pos=P(0);t.pos.y=F(0,5);N::NatureCarriable k;k.massKg=F(0,20);k.areaSqMeters=F(0,3);k.dragCoefficient=F(0,2);k.liftWindSpeed=F(0,40);Entity e=n.create(),g=o.create();add(n,e,t);add(o,g,t);add(n,e,k);add(o,g,through<O::NatureCarriable>(k));}
    auto mode=R(0,3)?0:1;
    N::TornadoHooks hn;O::TornadoHooks ho;hitsN.clear();hitsO.clear();
    if(R(0,1)){hn.damage=[](void*,Entity a,Real v,Entity b){hitsN.push_back({a,b,v});};ho.damage=[](void*,Entity a,Real v,Entity b){hitsO.push_back({a,b,v});};}
    if(R(0,2)==0){hn.waterDepth=wet;ho.waterDepth=wet;}
    std::unique_ptr<N::ScopedCellExecutor> lane; if(big)lane=std::make_unique<N::ScopedCellExecutor>(&pool);
    for(int t=0;t<(big?12:60);++t){
      auto a=std::chrono::steady_clock::now();
      N::advanceEnvironmentWithWeather(n);N::advanceDisasters(n,N::FloodMode(mode));N::advanceForces(n);auto a1=std::chrono::steady_clock::now();auto sn=N::advanceTornadoes(n,hn);tt[0]+=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-a1).count();calls+=sn.active;N::advanceLightning(n,20);
      auto b=std::chrono::steady_clock::now();
      O::advanceEnvironmentWithWeather(o);O::advanceDisasters(o,O::FloodMode(mode));O::advanceForces(o);auto b1=std::chrono::steady_clock::now();auto so=O::advanceTornadoes(o,ho);tt[1]+=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-b1).count();O::advanceLightning(o,20);
      auto e=std::chrono::steady_clock::now();
      tn+=std::chrono::duration<double,std::milli>(b-a).count();to+=std::chrono::duration<double,std::milli>(e-b).count();
      auto eq=[](const auto& x,const auto& y){return same(x,y);};
#define CMP(T) pools<N::T,O::T>(n,o,#T,eq);
      CMP(Atmosphere) CMP(Surface) CMP(HazardCell) CMP(SnowpackLayer) CMP(WeatherFront)
      pools<N::ForceOutput,O::ForceOutput>(n,o,"force",[](auto& x,auto& y){return same(x.result,y.result)&&x.sampledTick==y.sampledTick&&x.valid==y.valid;});
      pools<N::StormEvent,O::StormEvent>(n,o,"storm",[](auto& x,auto& y){return stormBytes(x)==stormBytes(y);});
      auto io2=[](const auto& x,const auto& y){return bytesOf(x)==bytesOf(y);};
      pools<N::TornadoNature,O::TornadoNature>(n,o,"nature",io2);pools<N::TornadoTrack,O::TornadoTrack>(n,o,"track",io2);pools<N::NatureCarriable,O::NatureCarriable>(n,o,"things",io2);
#define RES(T) {auto* x=n.resourceConst<N::T>();auto* y=o.resourceConst<O::T>();++checks;if(!x!=!y||(x&&bytesOf(*x)!=bytesOf(*y))){printf("DIFF res %s round %d tick %d\n",#T,r,t);return 1;}}
      RES(TornadoEmberField) RES(TornadoDebrisField) RES(GroundScourField)
      if(hitsN.size()!=hitsO.size()){puts("DIFF hits");return 1;}for(size_t i=0;i<hitsN.size();++i)if(!(hitsN[i].a==hitsO[i].a&&hitsN[i].b==hitsO[i].b&&hitsN[i].v==hitsO[i].v)){puts("DIFF hit");return 1;}checks+=hitsN.size();hitsN.clear();hitsO.clear();
      if(auto* x=n.resourceConst<N::GroundScourField>()){auto* y=o.resourceConst<O::GroundScourField>();cells+=x->cells.size();(void)y;for(int k=0;k<4;++k){Vec3 p=P(5);if(N::groundScourAt(n,p.x,p.z)!=O::groundScourAt(o,p.x,p.z)){puts("DIFF at");return 1;}}}
      pools<Transform,Transform>(n,o,"tr",[](auto& x,auto& y){return x.pos==y.pos;});
      if(!same(sn,so)){printf("DIFF stats\n");return 1;}
      auto* dn=n.resourceConst<N::TornadoDebrisField>();auto* dop=o.resourceConst<O::TornadoDebrisField>();
      if(dn){for(size_t i=0;i<dn->pieces.size();++i){++checks;if(dn->pieces[i].position!=dop->pieces[i].position||dn->pieces[i].velocity!=dop->pieces[i].velocity){puts("DIFF debris");return 1;}}}
      auto& ln=n.resourceConst<N::LightningField>()->strikes;auto& lo=o.resourceConst<O::LightningField>()->strikes;
      if(ln.size()!=lo.size()){puts("DIFF strikes");return 1;}
      for(size_t i=0;i<ln.size();++i)if(ln[i].seed!=lo[i].seed||ln[i].to!=lo[i].to||ln[i].from!=lo[i].from||ln[i].ignited!=lo[i].ignited||ln[i].power!=lo[i].power){puts("DIFF strike");return 1;}
      for(int k=0;k<6;++k){Vec3 p=P(30);auto x=N::weatherAt(n,p);auto y=O::weatherAt(o,p);++checks;
        if(x.valid!=y.valid||x.rain!=y.rain||x.fog!=y.fog||x.dust!=y.dust||x.thunder!=y.thunder||x.extinctionPerKm!=y.extinctionPerKm||x.visibilityMeters!=y.visibilityMeters||x.wind!=y.wind||x.fallSpeed!=y.fallSpeed||x.millimetresPerHour!=y.millimetresPerHour){puts("DIFF sample");return 1;}
        if(N::gravityAt(n,p)!=O::gravityAt(o,p)||N::localWindAt(n,p,t)!=O::localWindAt(o,p,t)){puts("DIFF point");return 1;}
        if(!ln.empty()){auto& a=ln.back();auto& b=lo.back();auto f=N::thunderAt(a,p,F(1,900),20);if(!same(N::lightningBolt(a),O::lightningBolt(b))){puts("DIFF bolt");return 1;}(void)f;}}
    }
  }
  // unequal areas
  for(int i=0;i<20000;++i){N::SnowpackConfig k;k.tickRate=R(1,60);k.snowfallMmPerHour=R(0,100000);k.driftMmPerHour=R(0,100000);k.meltMmPerHourPerC=R(0,3000);auto ok=std::bit_cast<O::SnowpackConfig>(k);
    N::AreaSnowColumn a;N::SnowColumn q{F(0,10),{}};q.depth=N::snowDepthFor(q.swe,k.freshDensityPermille);uint64_t area=R(0,3)?R(1,100000):R(1,100000000000);N::makeAreaSnowColumn(area,q,k,a);auto b=std::bit_cast<O::AreaSnowColumn>(a);
    for(int t=0;t<8;++t){N::SnowpackInput in{F(0,1),F(-10,20),F(0,30)};auto x=N::advanceAreaSnowColumn(a,in,k);auto y=O::advanceAreaSnowColumn(b,std::bit_cast<O::SnowpackInput>(in),ok);++checks;if(x!=y||!same(a,b)||!N::validAreaSnowColumn(a,k)){puts("DIFF area");return 1;}}
    uint64_t A=rng()>>R(0,60),B=rng()>>R(0,60),D=rng()>>R(0,60);if(N::snowVolumeProportion(A,B,D)!=O::snowVolumeProportion(A,B,D)){puts("DIFF share");return 1;}}
  printf("tornado new %.1f old %.1f ms, %ld\n",tt[0],tt[1],calls);
  printf("same: %ld checks, scour %ld, new %.1f ms, old %.1f ms\n",checks,cells,tn,to);
}
