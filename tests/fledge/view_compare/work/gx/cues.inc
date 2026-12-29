#include "fake.h"
#include "engine/fx/SpectraCueScheduler.h"
#include <random>
#include <fstream>
namespace nemi { namespace { using namespace spectra;
struct R{std::mt19937 g;float f(float a,float b){return a+(b-a)*float(g()%100001)/100000.f;}int n(int k){return int(g()%unsigned(k));}fx::float3 v(float a){float x=f(-a,a),y=f(-a,a),z=f(-a,a);return {x,y,z};}};
fx::EffectDef effect(R& r,int kind){fx::EffectDef e;fx::EmitterDef m;m.loop=kind%2;m.burst=1+kind;{float q=kind%2?20.f*kind:0;m.rate={q,q};}m.duration=.1f+.1f*kind;m.maxParticles=30;e.emitters.push_back(m);return e;}
const char* names[]={"dust","ember","fire","smoke","none",""};
}
void cues_wear(std::string&){R r{std::mt19937(5)};BatchWorld w;w.init(nullptr);CueScheduler c(w);c.registerEffect("a",effect(r,1));c.registerEffect("b",effect(r,2));c.bindCue(1,"b");auto rss=[]{std::ifstream f("/proc/self/statm");long a,b;f>>a>>b;return b*4;};
 std::vector<AttachedCue> s(200);std::vector<CueEvent> e(8);for(auto&x:e)x.type=1;for(int k=0;k<200;++k){s[k].key=k;s[k].effect="a";s[k].programParamMask=3;}
 double t=0;for(int k=0;k<3001;++k){if(k%2000==1000)printf("%d: %ld KB %.2f us\n",k,rss(),t*1e6/2000),t=0;for(int i=0;i<200;++i){s[i].position.x=float(k%7);s[i].programParams[0]=float(k%5);if(k%50==i%50)s[i].key+=1000;}timespec a,b;clock_gettime(CLOCK_MONOTONIC,&a);c.acceptTick(k+1,e);c.flush();c.syncAttachments(s);clock_gettime(CLOCK_MONOTONIC,&b);t+=double(b.tv_sec-a.tv_sec)+double(b.tv_nsec-a.tv_nsec)*1e-9;w.update(.02f);if(k%1000==999)c.resetForRollback();}}
void cues_run(unsigned x,std::string& log){if(x==999999){cues_wear(log);return;}R r{std::mt19937(x)};Fake d;d.log=&log;BatchWorld w;if(r.n(12))w.init(nullptr,r.n(3)?fx::FxQuality::High:fx::FxQuality(r.n(4)));
 CueBudgets b;if(r.n(3)){b.maxQueued=r.n(12);b.maxPerTick=r.n(6);b.maxPerFrame=r.n(6);b.maxAttachments=r.n(8);b.maxTrackedOneShots=r.n(6);}else if(r.n(3)==0)b={size_t(-1),size_t(-1),size_t(-1),size_t(-1),size_t(-1)};
 CueScheduler c(w,b);auto& l=c.budgets();d.add("limits %zu %zu %zu %zu %zu",l.maxQueued,l.maxPerTick,l.maxPerFrame,l.maxAttachments,l.maxTrackedOneShots);uint64_t tick=r.n(5)?0:uint64_t(-1)/2-20;using U=unsigned long long;
 auto say=[&](const char* q,int v){auto& s=c.stats();d.add("%s %d [%s] %d %zu | %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu %zu %zu %zu",q,v,c.lastError().c_str(),c.haveTick(),c.registeredEffects(),(U)s.lastTick,(U)s.acceptedTicks,(U)s.duplicateTicks,(U)s.acceptedCues,(U)s.emittedCues,(U)s.droppedBudget,(U)s.droppedUnbound,(U)s.failedSpawns,(U)s.evictedOneShots,(U)s.stoppedSources,(U)s.restartedSources,s.queued,s.attached,s.trackedOneShots);
  auto& p=w.stats();d.add(" world %d %d",int(p.particles),int(p.instances));for(uint32_t h=1;h<60;++h)if(w.alive({h}))d.add(" h%u %d",h,w.playing({h}));};
 auto bad=[&](float v){return r.n(60)?v:r.n(2)?0.f/0.f:r.n(2)?2e7f:-1.f;};auto params=[&](auto& e){e.programParamMask=r.n(3)?r.n(4):uint8_t(r.n(256));for(auto& q:e.programParams)q=bad(float(r.n(3)));};
 for(int i=r.n(5);i>=0;--i)say("effect",c.registerEffect(names[r.n(4)],effect(r,r.n(6))));for(uint32_t i=0;i<4;++i)if(r.n(5))say("bind",c.bindCue(i,names[r.n(5)]));
 std::vector<AttachedCue> held;
 for(int k=0;k<60;++k){switch(r.n(12)){
 case 0:if(r.n(4)==0)say("effect",c.registerEffect(names[r.n(6)],effect(r,r.n(6))));else say("bind",c.bindCue(r.n(5),names[r.n(5)]));break;
 case 1:if(r.n(4)==0){c.unbindCue(r.n(6));say("unbind",1);}else if(r.n(3)==0){c.resetForRollback();say("reset",1);}break;
 case 2:case 3:case 4:{std::vector<CueEvent> e(r.n(9));for(auto& q:e){q.type=r.n(6);q.position=r.v(5);q.position.y=bad(q.position.y);q.direction=r.v(1);q.scale=r.n(20)?r.f(.1f,2):float(r.n(3))*600;q.tint={bad(r.f(0,1)),1,1,1};params(q);}tick+=r.n(6)?1:0;if(r.n(20)==0&&tick)tick-=1;say("tick",c.acceptTick(tick,e));break;}
 case 5:case 6:say("flush",int(c.flush()));break;
 case 7:case 8:case 9:{if(r.n(3)==0){held.resize(r.n(10));for(auto& q:held){q.key=r.n(8)?uint64_t(r.n(9)):uint64_t(-1)-r.n(3);q.effect=names[r.n(10)?r.n(4):4+r.n(2)];q.killOnDetach=r.n(2);q.scale=1;params(q);}}for(auto& q:held){q.position=r.v(5);if(r.n(20)==0)params(q);if(r.n(30)==0)q.revision=r.n(3);if(r.n(40)==0)q.scale=bad(2);if(r.n(20)==0)q.effect=names[r.n(6)];if(r.n(30)==0)q.killOnDetach=!q.killOnDetach;q.position.x=bad(q.position.x);}c.syncAttachments(held);say("hold",int(held.size()));break;}
 case 10:if(r.n(40)==0)w.shutdown();else if(r.n(30)==0)w.clear();
 default:w.update(r.n(5)?.05f:.5f);say("step",1);}}
}
}
