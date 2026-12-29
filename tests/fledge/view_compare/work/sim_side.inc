#include "engine/fx/ParticleSystem.h"
#include "engine/data/Json.h"
#include <chrono>
#include <cstring>
#include "sim.h"
using namespace nemi; using namespace nemi::fx; using render::float3; using render::float4;
namespace {
struct G{uint64_t s;double u(){s=s*6364136223846793005ull+1442695040888963407ull;return double(s>>40)/double(1<<24);}
 bool p(double q){return u()<q;} float f(double a,double b){return float(a+(b-a)*u());} int i(int a,int b){return a+int(u()*(b-a+1));}
 float3 v(double a){float x=f(-a,a),y=f(-a,a),z=f(-a,a);return {x,y,z};} float4 c(){float x=f(0,1),y=f(0,1),z=f(0,1),w=f(0,1);return {x,y,z,w};}
 std::vector<FxSizeKey> k(double a,double b){std::vector<FxSizeKey> o;int n=i(1,4);float t=f(0,.3);for(int j=0;j<n;++j){float q=f(a,b);o.push_back({t,q});t+=f(.01,.4);}return o;}
 std::vector<FxColorKey> ck(){std::vector<FxColorKey> o;int n=i(1,4);float t=f(0,.3);for(int j=0;j<n;++j){auto q=c();o.push_back({t,q});t+=f(.01,.4);}return o;}
 FxRange r(double a,double b){FxRange o;float x=f(a,b),y=f(a,b);if(x>y)std::swap(x,y);int m=i(0,5);if(m<2){o.min=o.max=x;return o;}o.min=x;o.max=y;if(m>3){o.curve=k(a,b);if(m==5)o.curveMin=k(a,b);}return o;}};
const char* programs[]={
R"({"version":1,"spawn":[{"target":"attribute0","value":{"var":"birthRandom"}},{"target":"velocity.y","op":"multiply","value":{"op":"add","a":{"var":"param1"},"b":0.5}}],"update":[{"target":"size","op":"addRate","value":{"op":"sin","a":{"op":"multiply","a":{"var":"age"},"b":{"var":"uid"}}}},{"target":"tint.g","value":{"curve":[[0,0],[0.3,1],[1,0.2]]}}]})",
R"({"version":1,"update":[{"target":"velocity.x","op":"add","value":{"op":"clamp","a":{"var":"position.y"},"b":-1,"t":1}},{"target":"rotation","value":{"op":"pow","a":{"var":"ageNormalized"},"b":2.5}},{"target":"attribute3","value":{"op":"divide","a":1,"b":{"var":"param0"}}}],"death":[{"target":"tint.r","value":1}],"collision":[{"target":"size","op":"multiply","value":0.8}],"trigger":[{"target":"velocity.z","value":{"op":"select","a":{"op":"less","a":{"var":"size"},"b":1},"b":3,"t":-3}}]})"};
EffectDef make(G&g,int kind,bool sub){EffectDef e;int n=g.i(1,3);for(int m=0;m<n;++m){EmitterDef d;auto P=[&](double q){return kind!=0&&g.p(q);};
 d.burst=g.i(0,30);d.rate=g.r(0,120);if(P(.3))d.perMeter=g.r(0,20);if(P(.2))d.delay=g.r(0,.3);d.duration=g.f(.1,1.5);d.loop=g.p(.4);
 d.life=g.r(.2,1.5);d.speed=g.r(-2,8);d.size=g.r(.05,1);d.rotation=g.r(-180,180);d.spin=g.r(-90,90);d.direction=g.v(1);d.spread=g.f(0,185);d.shape=FxShape(g.i(0,9));d.radius=g.p(.1)?0:g.f(0,2);
 d.gravity=g.v(5);if(g.p(.5))d.drag=g.r(0,2);d.stretch=g.f(0,1);d.sizeOverLife=g.k(0,2);d.color=g.ck();d.minQuality=FxQuality(g.i(1,2));
 if(P(.3))d.aspect=g.r(.5,2);if(P(.3))d.offset=g.v(1);if(P(.4))for(int j=g.i(1,2);j--;){FxBurst b;b.time=g.f(0,.5);b.count=g.r(0,20);b.cycles=g.i(0,3);b.interval=g.f(.02,.3);b.chance=g.p(.5)?1:g.f(0,1);d.bursts.push_back(b);}
 if(P(.5)){d.startColor=g.ck();if(g.p(.4))d.startColorMin=g.ck();d.startColorOverTime=g.p(.4);} d.localSpace=P(.3);if(P(.3)){d.maxParticles=g.i(1,30);d.ringBuffer=g.p(.5);}
 if(P(.3))d.velocity=g.v(3);if(P(.3))d.speedLimit=g.r(0,4);if(P(.3)){d.sizeBySpeed=g.k(.2,2);d.sizeSpeed=g.r(0,5);}
 if(P(.4)){auto&q=d.noise;q.strength=g.r(.1,2);if(g.p(.4))q.axes=g.v(1);q.frequency=g.f(.1,2);q.scroll=g.f(-1,1);q.octaves=g.i(1,4);q.octaveMultiplier=g.f(.2,.8);q.octaveScale=g.f(1,3);q.damping=g.p(.3);q.position=g.f(0,1);if(g.p(.5))q.rotation=g.f(-90,90);if(g.p(.5))q.size=g.f(-1,1);if(g.p(.3))q.remap=g.k(-1,1);}
 if(P(.2))d.startFrame=g.r(0,7);d.arc=g.p(.5)?360:g.f(10,360);d.thickness=g.p(.5)?1:g.f(0,1);if(P(.3))d.radial=g.f(-1,1);d.box=float3{g.f(.1,2),g.f(.1,2),g.f(.1,2)};
 if(P(.5)){auto&c=d.collision;c.enabled=true;c.height=g.f(-1,0);c.bounce=g.f(0,1);c.dampen=g.f(0,.5);if(g.p(.3))c.lifeLoss=g.f(0,.3);if(g.p(.3))c.minKillSpeed=g.f(0,.5);if(g.p(.2))c.maxKillSpeed=g.f(3,9);c.ground=g.p(.7);for(int j=g.i(0,2);j--;){FxPlane q;q.point=g.v(2);q.normal=render::normalize(g.v(1));c.planes.push_back(q);}if(g.p(.5))c.radius=g.f(0,1);
  c.scene=g.p(.3);if(g.p(.4)){c.staticSphereRadius=g.f(.2,1.5);c.staticSphereCenter=g.v(2);}if(g.p(.4)){auto&s=c.staticSdf;s.dimension=8;s.spacing=.7f;s.origin={-2.4f,-2.4f,-2.4f};float r=g.f(.3,1.2);for(int z=0;z<8;++z)for(int y=0;y<8;++y)for(int x=0;x<8;++x)s.samples.push_back(render::length(s.origin+float3{x*.7f,y*.7f,z*.7f})-r);}}
 if(!sub&&P(.4))for(int j=g.i(1,3);j--;){FxSubEmitter s;s.on=FxSubEvent(g.i(0,4));s.effect=g.p(.9)?"sub":"none";s.chance=g.p(.5)?1:g.f(0,1);s.inheritColor=g.p(.5);s.inheritSize=g.p(.5);s.inheritRotation=g.p(.5);s.inheritLifetime=g.p(.5);s.inheritDuration=g.p(.5);d.subEmitters.push_back(s);}
 if(P(.4)){auto&t=d.trail;t.enabled=true;t.time=g.f(.05,.6);if(g.p(.4))t.lifeFraction=g.f(.1,1);t.sizeAffectsLifetime=g.p(.3);t.ribbon=g.p(.15);t.ratio=g.p(.5)?1:g.f(0,1);if(g.p(.4))t.minDistance=g.f(0,.3);t.dieWithParticles=g.p(.5);t.inheritColor=g.p(.5);}
 if(P(.4)){d.light.enabled=true;d.light.max=g.i(1,20);d.light.ratio=g.f(.3,1);} d.prewarm=g.p(.15);d.donutRadius=g.f(0,.5);d.length=g.p(.5)?0:g.f(0,2);d.emitFrom=FxEmitFrom(g.i(0,4));const char*ms[]={"builtin:cube","builtin:sphere","builtin:capsule"};d.mesh=ms[g.i(0,2)];
 if(P(.4))d.shapeRotation=g.v(180);if(P(.2))d.randomDirection=g.f(0,1);if(P(.2))d.sphericalDirection=g.f(0,1);if(P(.2))d.randomPosition=g.f(0,1);d.alignToDirection=P(.2);if(P(.3))d.flipRotation=g.f(0,1);d.arcMode=FxArcMode(g.i(0,3));d.arcSpeed=g.f(-3,3);if(P(.3))d.arcSpread=g.f(0,.3);
 if(P(.3)){d.size3D=true;d.sizeY=g.r(.1,1);d.sizeZ=g.r(.1,1);}if(P(.3)){d.rotation3D=true;d.rotationX=g.r(-90,90);d.rotationY=g.r(-90,90);}if(P(.3))d.gravityScale=g.r(-1,2);if(P(.3))d.colorMin=g.ck();if(P(.3))d.sizeOverLifeMin=g.k(0,2);
 if(P(.2)){d.spin3D=true;d.spinX=g.r(-90,90);d.spinY=g.r(-90,90);}if(P(.2)){d.spinBySpeed.enabled=true;d.spinBySpeed.speed=g.r(0,5);d.spinBySpeed.keys=g.k(-90,90);}
 if(P(.4)){auto&v=d.velocityOverLife;v.enabled=true;v.x=g.r(-2,2);v.y=g.r(-2,2);v.z=g.r(-2,2);v.world=g.p(.5);if(g.p(.5)){v.orbitalX=g.r(-90,90);v.orbitalY=g.r(-90,90);v.orbitalZ=g.r(-90,90);v.orbitalOffset=g.v(1);}if(g.p(.5))v.radial=g.r(-2,2);if(g.p(.5))v.speedModifier=g.r(0,2);}
 if(P(.3)){auto&v=d.force;v.enabled=true;v.x=g.r(-5,5);v.y=g.r(-5,5);v.z=g.r(-5,5);v.world=g.p(.5);v.randomize=g.p(.5);}if(P(.3)){auto&v=d.speedLimitAxes;v.enabled=true;v.x=g.r(0,3);v.y=g.r(0,3);v.z=g.r(0,3);v.world=g.p(.5);}d.limitDampen=g.p(.5)?1:g.f(0,1);
 d.dragBySize=P(.3);d.dragBySpeed=P(.3);if(P(.3)){d.inheritVelocity.enabled=true;d.inheritVelocity.current=g.p(.5);d.inheritVelocity.amount=g.r(0,1);}if(P(.2)){d.lifeBySpeed.enabled=true;d.lifeBySpeed.speed=g.r(0,5);if(g.p(.8))d.lifeBySpeed.keys=g.k(.3,1.5);}
 if(P(.4))d.externalForces=g.f(0,2);d.frameRows=g.i(1,4);d.row=g.i(-2,5);if(P(.3))d.flip={g.f(0,1),g.f(0,1)};if(P(.2))for(int j=g.i(1,3);j--;)d.meshes.push_back(ms[j]);
 if(P(.4)){auto&t=d.trigger;t.enabled=true;for(int j=g.i(1,2);j--;){FxSphere s;s.center=g.v(1);s.radius=g.f(.2,2);t.volumes.push_back(s);}t.inside=FxTriggerAction(g.p(.8)?g.i(0,2)*2%4%3:1);t.outside=FxTriggerAction(g.i(0,1)*2);t.enter=FxTriggerAction(g.i(0,2));t.exit=FxTriggerAction(g.i(0,2));t.radius=g.f(0,1);}
 if(P(.35))d.particleProgram=Json::parse(programs[g.i(0,1)]);
 e.emitters.push_back(d);}
 if(kind&&g.p(.5))for(int j=g.i(1,2);j--;){FxForceField f;f.position=g.v(1);f.cylinder=g.p(.4);f.radius=g.f(.5,4);f.startRadius=g.f(0,.3);f.length=g.p(.5)?0:g.f(.5,4);if(g.p(.5))f.direction=g.v(4);if(g.p(.5)){f.gravity=g.f(-5,5);f.gravityFocus=g.f(0,1);}if(g.p(.5)){f.rotation=g.f(-360,360);f.rotationAttraction=g.f(0,1);}if(g.p(.4))f.drag=g.f(0,3);e.forceFields.push_back(f);}
 return e;}
}
void SIDE(uint64_t seed,int kind,int steps,Out&o){G g{seed*7919+13};ParticleSystem s;s.init(nullptr);s.setQuality(FxQuality(g.i(1,3)));s.resetDeterministicSeed(uint32_t(seed));
 auto sub=make(g,kind,true);s.define("sub",sub);auto d=make(g,kind,false);int id=s.define("a",d);s.setWind(g.v(3));
 if(g.p(.5)){auto reg=std::make_shared<SceneCollisionRegistry>();reg->bind(5,[](const SceneCollisionQuery&q,SceneCollisionHit&h){float d0=q.from.x-1-q.radius,d1=q.to.x-1-q.radius;if(d0<=0||d1>0)return false;h.fraction=d0/(d0-d1);h.normal={1,0,0};h.penetration=0;return true;});s.setSceneCollisionRegistry(reg,400);}
 bool curved=kind&&g.p(.2);if(curved){s.setUpFunction([](float3 p){return render::normalize(p+float3{0,20,0});});s.setAltitudeFunction([](float3 p){return render::length(p+float3{0,20,0})-20;});}
 if(g.p(.5))s.setGroundHeight([](float x,float z){return .2f*x-.1f*z;});
 FxHandle h[4];auto t0=std::chrono::steady_clock::now();
 float3 pos[4],vel[4];for(int k=0;k<4;++k){pos[k]=g.v(2);vel[k]=g.v(4);std::array<float,8> par;for(auto&x:par)x=g.f(-1,1);h[k]=s.playWithProgramParameters(id,pos[k],g.v(1),g.f(.5,2),g.c(),par);}
 std::vector<FxParticleInfo> info;std::vector<FxPointLight> lights;
 for(int i=0;i<steps;++i){float dt=g.p(.1)?.1f:g.p(.05)?0.f:1/60.f;for(int k=0;k<4;++k){pos[k]=pos[k]+vel[k]*dt;if(k&1)s.move(h[k],pos[k]);else s.move(h[k],pos[k],vel[k]);}
  double ev=g.u();if(ev<.01)s.stop(h[0]);else if(ev<.02)s.kill(h[1]);else if(ev<.04)s.finish(h[2],pos[2]);else if(ev<.08)s.emitManual(h[3]);else if(ev<.09)s.setProgramParameter(h[3],2,g.f(-1,1),true);else if(ev<.095)s.setQuality(FxQuality(g.i(1,3)));else if(ev<.0975)s.define("a",d);else if(ev<.13)h[0]=s.play(id,pos[0],g.v(1),1,{1,1,1,1});
  s.update(dt);
  if(o.keep){s.snapshot(info);lights.clear();s.collectLights(lights,64);std::vector<float> row;for(auto&p:info){float q[]={p.pos.x,p.pos.y,p.pos.z,p.vel.x,p.vel.y,p.vel.z,p.size,p.age,p.life,p.rotation,p.color.x,p.color.y,p.color.z,p.color.w,float(p.effect),float(p.emitter)};row.insert(row.end(),q,q+16);}
   for(auto&l:lights){row.push_back(l.pos.x);row.push_back(float(l.uid));row.push_back(l.radius);row.push_back(l.intensity);}row.push_back(float(s.stats().instances));row.push_back(float(s.stats().dropped));o.rows.push_back(row);}
  o.count+=s.stats().particles;}
 o.seconds+=std::chrono::duration<double>(std::chrono::steady_clock::now()-t0).count();}
