#include "engine/physics/PolarisBox3D.h"
#include "engine/physics/PhysisBox3D.h"
#include "engine/physics/NexusImpulse.h"
#include "engine/physics/StaticBoxScene.h"
#include "engine/physics/StaticBoxEcs.h"
#include "engine/physics/StaticBoxPersistence.h"
#include "engine/destruction/DestructionDebris.h"
#include <random>
#include <cstring>
#include <cstdio>
using namespace nemi;using namespace nemi::physics;
static FILE*S,*O;static std::mt19937 R;
static int pick(int n){return int(R()%unsigned(n));}
static float fl(float a,float b){return a+(b-a)*float(pick(100001))/100000.f;}
static uint32_t bits(float f){uint32_t u;memcpy(&u,&f,4);return u;}
static void sf(float f){fprintf(S," %u",bits(f));}static void sv(b3Vec3 v){sf(v.x);sf(v.y);sf(v.z);}
static void of(float f){if(f!=f)fprintf(O," nan");else fprintf(O," %u",bits(f));}static void ov(b3Vec3 v){of(v.x);of(v.y);of(v.z);}
static void si(long long v){fprintf(S," %lld",v);}static void oi(long long v){fprintf(O," %lld",v);}
static b3Vec3 vec(float r){float x=fl(-r,r),y=fl(-r,r),z=fl(-r,r);return{x,y,z};}
static Real rl(int a,int b){auto v=fromQ16(a+int64_t(R())%(int64_t(b)-a+1));si(v.raw);return v;}
static Vec3 rv(int r){Real x=rl(-r,r),y=rl(-r,r),z=rl(-r,r);return{x,y,z};}
int main(int c,char**a){int cases=atoi(a[1]);unsigned seed=c>3?atoi(a[3]):1;std::string b=a[2];S=fopen((b+".script").c_str(),"w");O=fopen((b+".old").c_str(),"w");
 namespace pol=lib::mechanics::polaris;namespace ph=physis;constexpr int Q=65536;
 for(int n=0;n<cases;++n){R.seed(seed*7919u+n);SceneConfig cfg;cfg.gravity=pick(2)?b3Vec3{0,0,0}:vec(12);cfg.tickRate=30+pick(90);cfg.maxBodies=pick(4)?500:12;
  fprintf(S,"new %d",n);sv(cfg.gravity);si(cfg.tickRate);si(cfg.maxBodies);fprintf(S,"\n");fprintf(O,"new %d\n",n);
  Scene s(cfg);World w;std::vector<Entity>e;std::vector<BodyHandle>h;int m=2+pick(9);float r=fl(1,6);
  auto state=[&]{for(auto x:h){ov(s.position(x));ov(s.linearVelocity(x));}fprintf(O,"\n");};
  std::vector<int> has;w.setResource<PolarisPass>();w.setResource<NexusImpulseCursor>();
  for(int i=0;i<m;++i){BodyDesc d;d.motion=Motion(pick(4)?1:pick(3));d.shape=ShapeKind::Sphere;d.radius=fl(.1f,.5f);d.density=fl(1,300);d.position=vec(r);d.linearVelocity=pick(2)?vec(9):b3Vec3{0,0,0};d.gravityScale=pick(3)?1:fl(-1,2);d.sensor=!pick(10);
   fprintf(S,"body %d",int(d.motion));sf(d.radius);sf(d.density);sv(d.position);sv(d.linearVelocity);sf(d.gravityScale);si(d.sensor);
   auto x=w.create();e.push_back(x);h.push_back(s.create(d));
   pol::Magnet g;int po=pick(3)-1;si(po);g.pole=pol::Pole(po);{int lo=pick(30)?1:-9;g.susceptibility=fromQ16(lo+int64_t(R())%(int64_t(Q)-lo+1));}if(!pick(7))g.susceptibility=fromQ16(0);si(g.susceptibility.raw);g.radiusM=rl(Q/2,9*Q);g.maxForceN=rl(Q/50,900*Q);
   bool on=pick(12);si(on);if(on)w.add<pol::Magnet>(x,g);
   NexusImpulseLink l;int peer=pick(m+2);l.shareBps=pick(4)?pick(10001):(pick(2)?10000:0);if(!pick(30))l.shareBps=20000;bool li=pick(4);
   si(li);si(peer);si(l.shareBps);fprintf(S,"\n");has.push_back(li?peer:-9);if(li)w.add<NexusImpulseLink>(x,l);}
  for(int i=0;i<m;++i)if(has[i]>=0&&has[i]<m)w.get<NexusImpulseLink>(e[i]).peer=e[has[i]];
  ph::Settings ps;ps.width=ps.height=4;ps.cellSizeMeters=4;ps.originX=ps.originZ=-2;ps.seed=R();fprintf(S,"sky");si(ps.seed);fprintf(S,"\n");World nature;ph::initialize(nature,ps);
  for(int i=pick(4);i>0;--i){fprintf(S,"gust");ph::WindZone z;z.center=rv(5*Q);z.radiusMeters=rl(Q,12*Q);z.velocity=rv(30*Q);z.gustAmplitude=rl(0,9*Q);z.seed=R();si(z.seed);fprintf(S,"\n");nature.add<ph::WindZone>(nature.create(),z);}
  for(int i=pick(4);i>0;--i){fprintf(S,"field");ph::GravityField z;int k=pick(3);si(k);z.mode=ph::GravityMode(k);z.center=rv(5*Q);z.radiusMeters=rl(Q,12*Q);z.acceleration=rv(20*Q);z.radialMagnitude=rl(0,30*Q);z.priority=pick(3);si(z.priority);z.overrideBaseline=pick(2);si(z.overrideBaseline);fprintf(S,"\n");nature.add<ph::GravityField>(nature.create(),z);}
  uint64_t event=1;std::map<uint64_t,int>dummy;DestructionDebrisBridge bridge;
  std::array<std::vector<StaticBoxInput>,3> assets;
  for(int k=0;k<3;++k){int q=pick(5);fprintf(S,"asset %d %d",k,q);for(int i=0;i<q;++i){StaticBoxInput x;for(auto&v:x.centerM){float f=fl(-9,9);sf(f);v=f;}for(auto&v:x.halfExtentsM){float f=fl(pick(30)?.1f:-.1f,3);sf(f);v=f;}
     if(pick(2)){float t=fl(-3,3);double co=std::cos(double(t)),si_=std::sin(double(t));x.axes={{{co,0,-si_},{0,1,0},{si_,0,co}}};}for(auto&u:x.axes)for(double v:u){uint64_t z;memcpy(&z,&v,8);fprintf(S," %llu",(unsigned long long)z);}assets[k].push_back(x);}fprintf(S,"\n");}
  World level;std::vector<Entity> le;StaticBoxEcsBindings<StaticBoxSceneBackend> boxes(level,StaticBoxSceneBackend{s});
  int ops=6+pick(14);for(int i=0;i<ops;++i){int k=pick(8);
   if(k<2){std::vector<PolarisBinding>q;fprintf(S,"magnets");uint64_t t=pick(9)?s.tick():s.tick()+1;si(t);int cnt=0;std::vector<std::array<int,4>>l;for(int j=0;j<m;++j)if(pick(9)){auto*g=w.tryGetConst<pol::Magnet>(e[j]);if(!g&&pick(4))continue;l.push_back({j,pick(40)?j:pick(m),pick(3)==0,pick(2)?pick(300*Q):0});++cnt;}
     si(cnt);std::shuffle(l.begin(),l.end(),R);for(auto x:l){for(int v:x)si(v);q.push_back({e[x[0]],h[x[1]],bool(x[2]),fromQ16(x[3])});}fprintf(S,"\n");
     auto rep=applyPolaris(w,s,t,q);fprintf(O,"magnets %d",rep.has_value());if(rep){oi(rep->candidates);oi(rep->activePairs);oi(rep->impulses);}state();}
   else if(k==2){int j=pick(m);PhysisBodyMaterial u;fprintf(S,"blow %d",j);u.dragCoefficient=rl(0,3*Q);u.areaSqMeters=rl(0,9*Q);u.airDensity=rl(0,3*Q);auto o=rv(6*Q);if(!pick(20)){o.x=Real::fromInt(999999);}si(o.x.raw);fprintf(S,"\n");fprintf(O,"blow %d",applyPhysisToBody(s,nature,h[j],u,o));s.step();state();fprintf(O,"");}
   else if(k==3){int j=pick(m);auto v=vec(900);uint64_t id=pick(5)?event++:event-(event>1);int missing=pick(m);fprintf(S,"share %d",j);sv(v);si(id);si(missing);fprintf(S,"\n");auto z=applyNexusImpulse(w,s,e[j],v,id,[&](Entity x){for(int g=0;g<m;++g)if(e[g]==x)return g==missing?kNoBody:h[g];return kNoBody;});fprintf(O,"share %d",int(z));state();}
   else if(k==4){std::vector<DebrisBodyDesc>l;fprintf(S,"wrecks");int q=pick(6);si(q);std::map<uint64_t,int>ids;while(int(ids.size())<q)ids[(uint64_t(pick(3))<<32)|unsigned(pick(9))]=1;for(auto&[id,z]:ids){DebrisBodyDesc d;d.id=id;d.centre=vec(5);d.half={fl(.01f,1),fl(.01f,1),fl(.01f,1)};d.mass=fl(0,9);si(id);sv(d.centre);sv(d.half);sf(d.mass);l.push_back(d);}fprintf(S,"\n");
     bridge.syncBodies(s,l);s.step();fprintf(O,"wrecks %zu",s.bodyCount());for(auto&p:bridge.poses(s)){oi(p.id);ov(p.centre);ov(p.rotation.v);of(p.rotation.s);oi(p.resting);}fprintf(O,"\n");}
   else if(k==5){fprintf(S,"step\n");s.step();fprintf(O,"step");state();}
   else if(k==6){int what=pick(3);if(what==0||le.empty()){StaticBoxAssetRef x;x.assetId=pick(5);x.revision=1+pick(2);float p=fl(-9,9);x.translationM={p,0,-p};fprintf(S,"place %lld %lld",(long long)x.assetId,(long long)x.revision);sf(p);fprintf(S,"\n");auto z=level.create();level.add<StaticBoxAssetRef>(z,x);le.push_back(z);
       std::string by;Archive ar(&by);io(ar,x);fprintf(O,"place %d",ar.ok());for(unsigned char q:by)fprintf(O," %d",q);fprintf(O,"\n");}
     else if(what==1){int j=pick(int(le.size()));fprintf(S,"take %d\n",j);level.destroy(le[j]);le.erase(le.begin()+j);}
     else{int j=pick(int(le.size()));int q=1+pick(3);fprintf(S,"other %d %d\n",j,q);auto*x=level.tryGet<StaticBoxAssetRef>(le[j]);x->assetId=q;}}
   else{int bad=pick(25)?0:1;fprintf(S,"level %d\n",bad);auto z=boxes.sync([&](Entity x){return bad?7u:uint32_t(100+x.index);},[&](const StaticBoxAssetRef&x)->const std::vector<StaticBoxInput>*{return x.assetId>=1&&x.assetId<=3?&assets[x.assetId-1]:nullptr;});
     fprintf(O,"level %zu %zu %zu %d %zu %zu",z.attached,z.removed,z.failed,z.inputValid,boxes.size(),s.bodyCount());for(auto x:s.overlapSphere({0,0,0},60)){auto o=boxes.owner(x);oi(x);oi(o.valid()?int(o.index):-1);ov(s.position(x));oi(s.userData(x));}fprintf(O,"\n");}
  }}
 fclose(S);fclose(O);}
