#include "fake.h"
#include "engine/fx/SpectraFxGpuParticleSlots.h"
#include <random>
namespace nemi { namespace {
using namespace fx;using render::float3;
struct R{std::mt19937 g;float f(float a,float b){return a+(b-a)*float(g()%100001)/100000.f;}int n(int k){return int(g()%unsigned(k));}float3 v(float a){float x=f(-a,a),y=f(-a,a),z=f(-a,a);return {x,y,z};}};
SpectraFxGpuSeed seed(R& r){SpectraFxGpuSeed s;s.position=r.v(4);s.velocity=r.v(9);s.lifetime=r.f(.01f,1.5f);s.age=r.n(3)?0:r.f(0,s.lifetime);switch(r.n(40)){case 0:s.lifetime=0;s.age=0;break;case 1:s.age=2;break;case 2:s.position.y=0.f/0.f;break;case 3:s.lifetime=1.f/0.f;break;case 4:s.age=-1;break;}return s;}
SpectraFxGpuEnvironment env(R& r){SpectraFxGpuEnvironment e;e.acceleration=r.v(20);e.damping=r.f(.5f,1);e.collideGround=r.n(2);e.reportImpacts=r.n(6)==0;e.groundHeight=r.f(-3,1);e.restitution=r.f(0,1);e.tangentRetention=r.f(0,1);switch(r.n(40)){case 0:e.damping=1.1f;break;case 1:e.acceleration.x=1.f/0.f;break;case 2:e.tangentRetention=-1;break;}return e;}
}
void pool_run(unsigned x,std::string& log){R r{std::mt19937(x)};Fake d;d.log=&log;gfx::Backend bs[]={gfx::Backend::Metal,gfx::Backend::Vulkan,gfx::Backend::GLES3};d.description.backend=bs[r.n(3)];d.fuse=r.n(3)?0:1+r.n(40);if(r.n(20)==0)d.images=false;if(r.n(30)==0)d.floats=false;
 SpectraFxGpuEvolution e;SpectraFxGpuParticleSlots s;std::vector<SpectraFxGpuParticleHandle> hs;
 auto say=[&](const char* w,bool k,const SpectraFxGpuEvolution& e){d.add("%s %d %s",w,k,e.lastError().c_str());d.add(" %d n%u d%u t%u b%u,%u,%u,%u id%u %d%d w%u r%llu %d%d%d B%llu",e.ready(),e.count(),e.drawCount(),e.positionTexture().id,e.positionBuffer().id,e.velocityBuffer().id,e.impactBuffer().id,e.renderBuffer().id,e.crystalIdentityTexture().id,e.crystalIdentityAllocated(),e.crystalIdentityReady(),e.pendingWrites(),(unsigned long long)e.uploadRanges(),e.cpuTwin(),e.impactReadbackEligible(),e.impactFeedbackAllocated(),(unsigned long long)e.nominalGpuBytes());
  if(e.cpuTwin()){auto p=e.twinPositionAge();auto v=e.twinVelocityLife();auto t=e.twinImpacts();d.add(" twin %zu %llx %llx hits %zu",p.size(),(unsigned long long)d.h(p.data(),p.size()*16),(unsigned long long)d.h(v.data(),v.size()*16),t.size());for(auto&i:t)d.add("  %u %a %a %a",i.slot,i.position.x,i.position.y,i.position.z);}};
 bool in=false;bool slots=r.n(2);auto& E=slots?s.evolution():e;
 for(int k=0;k<40;++k){int op=k==0?0:r.n(16);switch(op){
 case 0:{if(k&&r.n(4))break;uint32_t n=r.n(12)?1+r.n(r.n(2)?30:700):r.n(2)?0:70000;bool fb=r.n(3)==0,tw=r.n(2),id=r.n(3)==0;gfx::ComputeHandle sh;if(r.n(3)==0)sh.id=999;
   bool ok;if(slots){ok=s.init(d,n,fb,sh,tw,id);hs.clear();}else if(r.n(2)||n>2000)ok=e.initCapacity(d,n,fb,sh,tw,id);else{std::vector<SpectraFxGpuSeed> v;R c=r;bool wild=r.n(4)==0;for(uint32_t i=0;i<n;++i){auto q=seed(r);if(!wild&&!(q.age>=0&&q.lifetime<9&&q.age<=q.lifetime&&q.position.y==q.position.y)){q={};}v.push_back(q);}ok=e.init(d,v,fb,sh,tw,id);}say("init",ok,E);E.setTwinSortView({},{});break;}
 case 1:case 2:case 3:case 4:for(int i=r.n(12);i>=0;--i){auto q=seed(r);if(slots){if(!E.ready())continue;auto a=s.emit(q);d.add("emit %u %u",a.index,a.generation);if(a.valid())hs.push_back(a);}else{uint32_t at=r.n(int(E.count())+2);d.add("write %d",e.writeSlot(at,q));}}say("wrote",true,E);break;
 case 5:if(slots)for(int i=r.n(5);i>=0;--i){SpectraFxGpuParticleHandle a;if(hs.size()&&r.n(5))a=hs[r.n(int(hs.size()))];else a={uint32_t(r.n(900)),uint32_t(r.n(4))};d.add("kill %d%d%d",s.alive(a),s.kill(a),s.alive(a));}break;
 case 6:if(in)d.endFrame();else d.beginFrame(64,32);in=!in;break;
 case 7:d.blocked=r.n(4)==0;break;
 case 8:{float3 a=r.v(9),b=r.n(3)?r.v(2):float3{};E.setTwinSortView(a,b);say("pack",E.repackTwin(),E);break;}
 case 9:say("flush",E.flushWrites(),E);break;
 case 10:if(r.n(4)==0){if(slots)s.shutdown();else e.shutdown();hs.clear();d.add("%d %u",E.ready(),E.count());}break;
 default:{float dt=r.n(30)?r.f(0,.1f):r.n(2)?.2f:-1.f;auto v=env(r);bool ok=slots?s.step(dt,v):e.step(dt,v);if(slots&&!E.ready()){d.add("step %d",ok);break;}say("step",ok,E);if(slots){auto q=s.stats();d.add(" %u/%u %llu %llu %llu %llu",s.activeCount(),s.capacity(),(unsigned long long)q.emitted,(unsigned long long)q.killed,(unsigned long long)q.expired,(unsigned long long)q.refused);for(uint32_t i=0;i<4;++i)d.add(" h%u %u",s.handleAt(i).index,s.handleAt(i).generation);}}}}
 e.shutdown();s.shutdown();}
}
