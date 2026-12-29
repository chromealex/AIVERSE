#define EMITTERS
#include "fake.h"
#include "engine/fx/SpectraFxHybridPlayback.h"
#include <random>
#include <fstream>
#include <memory>
#ifndef nemi
#include "engine/fx/fledge/HybridPlayback.cpp"
#endif
namespace nemi { namespace { using namespace fx;using render::float3;using U=unsigned long long;
struct R{std::mt19937 g;float f(float a,float b){return a+(b-a)*float(g()%100001)/100000.f;}int n(int k){return int(g()%unsigned(k));}float3 v(float a){float x=f(-a,a),y=f(-a,a),z=f(-a,a);return {x,y,z};}};
using C=SpectraFxHybridEmitter::Config;
static bool hard2=false;
C config(R& r,int calm){C c;auto& b=c.backend;b.preference=SpectraFxExecutionPreference(r.n(8)?1+r.n(2):0);c.appearance.additive=r.n(3)!=0;b.required=SpectraFxFeature(1|(c.appearance.additive?2:4)|(r.n(4)?0:8192)|(r.n(30)?0:16));b.particles=r.n(20)?1+r.n(60):r.n(3)==0?0:r.n(2)?5000:70000;b.allowCpuFallback=r.n(6)!=0;
 c.cpuEffect=r.n(4)?"spark":r.n(3)?"":"gone";c.impactEffect=r.n(6)?"":"spark";auto& a=c.appearance;a.color={r.f(0,2),r.f(0,2),r.f(0,2)};a.radius=r.n(25)?r.f(.01f,2):0;if(r.n(9)==0){a.shape=r.n(2)?SpectraFxGpuBillboardRenderer::Shape::HexCrystal:SpectraFxGpuBillboardRenderer::Shape::Snowflake;a.crystalVariation=r.n(2)?.5f:0;a.crystalSeed=r.n(9)?7:0x2000000;}
 auto& e=c.environment;e.acceleration=r.v(5);e.damping=r.f(.5f,1);e.collideGround=r.n(3)==0;e.reportImpacts=r.n(4)==0;if(e.reportImpacts)b.required=b.required|SpectraFxFeature::GpuImpactFeedback;e.groundHeight=r.f(-1,1);
 auto& s=c.spawning;s.particlesPerSecond=r.n(3)?r.f(0,200):0;s.particlesPerMeter=r.n(3)?0:r.f(0,9);s.startupBurst=r.n(12);s.lifetime=r.n(40)?r.f(.03f,.8f):0;s.speed=r.f(0,6);s.spread=r.f(0,1);s.seed=r.n(5);s.maxSpawnsPerFrame=r.n(30)?1+r.n(30):0;if(r.n(3)==0){s.shape=FxShape(1+r.n(3));s.radius=1;}
 if(r.n(3)==0){c.lod.nearDistance=2;c.lod.farDistance=r.n(9)?6:1;c.lod.cullBeyondFar=r.n(2);}c.quality=FxQuality(r.n(5)?3:r.n(4));c.autoSpawnGpu=r.n(8)!=0;c.gpuIndirectCompaction=r.n(3)==0;c.allowUnsortedAlpha=r.n(3)==0;c.gpuSortAlpha=!a.additive&&r.n(3)!=0;if(c.gpuSortAlpha&&r.n(9))c.gpuIndirectCompaction=false;c.cpuFallback=C::CpuFallback(r.n(3)==0);
 if(hard2&&r.n(2))b.particles=9000*(1+r.n(5)),s.lifetime=.05f;if(calm&&r.n(4)){b.preference=SpectraFxExecutionPreference::Gpu;a.additive=true;e.reportImpacts=false;c.impactEffect="";c.autoSpawnGpu=true;b.required=SpectraFxFeature(3);}return c;}
}
#ifdef nemi
template<class A,class B> static void each(SpectraFxHybridPlayback& p,A&& a,B&& b){for(auto e:p.active_)a(*p.dedicated_[e.second.slot]);for(auto& e:p.oneShots_)a(*e.emitter);for(auto& [n,g]:p.pools_)if(g.drawReady&&!g.failurePending)b(*g.arena,true);}
static auto& shared(SpectraFxHybridPlayback& p){return p.sharedRenderer_;}
#else
template<class A,class B> static void each(SpectraFxHybridPlayback& p,A&& a,B&& b){for(int64_t i=0;;++i){auto o=p.call(PlaybackDo_LIVE,i);if(o<0)return;if(o>>32)b(*p.state_->arenas[uint32_t(o)],true);else a(*p.state_->emitters[o]);}}
static auto& shared(SpectraFxHybridPlayback& p){return p.state_->renderer;}
#endif
static void emit_wear(std::string& log){R r{std::mt19937(5)};Fake d;d.log=&log;d.description.backend=gfx::Backend::Metal;d.give=[&](const std::string&,size_t,void* to,size_t n){memset(to,0,n);return true;};auto rss=[]{std::ifstream f("/proc/self/statm");long a,b;f>>a>>b;return b*4;};
 ParticleSystem cpu;cpu.init(&d);SpectraFxGpuEmitterLibrary lib({});C c;c.backend.particles=500;c.appearance.additive=true;c.backend.required=SpectraFxFeature(3);c.spawning.particlesPerSecond=300;lib.cache_["a"]={c,1,0};c.appearance.additive=false;c.gpuSortAlpha=true;c.backend.required=SpectraFxFeature(5);lib.cache_["b"]={c,1,0};c.gpuSortAlpha=false;c.allowUnsortedAlpha=true;c.backend.preference=SpectraFxExecutionPreference::Cpu;lib.cache_["c"]={c,1,0};
 SpectraFxHybridPlayback p(d,cpu,lib);for(uint32_t i=0;i<4;++i){SpectraFxHybridPlayback::Route q;q.asset=std::string(1,"abca"[i]);if(i==3){q.sharedPool="pool";q.sharedPoolCapacity=2000;}p.route(i,q);}
 double t=0;for(int k=0;k<9001;++k){d.beginFrame(64,32);d.answer();if(k%3000==1000){printf("%d: %ld KB %.2f us\n",k,rss(),t*1e6/std::min(k,3000));t=0;}timespec a,b;clock_gettime(CLOCK_MONOTONIC,&a);if(k==0)for(uint64_t i=0;i<12;++i)p.dispatch({uint32_t(i%4),SpectraFxCue::Action::Play,i+1,{float(i),0,0}});if(k%50==7)p.dispatch({uint32_t(k/50%4),SpectraFxCue::Action::Play,0,{0,0,0}});for(uint64_t i=0;i<12;++i)p.dispatch({0,SpectraFxCue::Action::Move,i+1,{float(i),float(k%9),0}});p.updateGpu(.02f,{0,0,-5},{0,0,1});p.prepareRenderView({0,1,-5},{0,0,1});p.renderGpu({}, {1,0,0},{0,1,0});clock_gettime(CLOCK_MONOTONIC,&b);t+=double(b.tv_sec-a.tv_sec)+double(b.tv_nsec-a.tv_nsec)*1e-9;d.endFrame();d.done=d.fence>2?d.fence-2:0;log.clear();}}
static bool hard=false;
void emit_run(unsigned x,std::string& log){hard=hard2=x>=100000&&x<900000;if(x==999999){emit_wear(log);return;}R r{std::mt19937(x)};Fake d;d.log=&log;d.whole=true;auto& bk=d.description.backend;bk=r.n(3)?gfx::Backend::Metal:r.n(2)?gfx::Backend::Vulkan:gfx::Backend::GLES3;d.fuse=r.n(3)?0:1+r.n(r.n(2)?60:500);if(r.n(15)==0)d.indirect=false;if(r.n(20)==0)d.images=false;if(r.n(25)==0)d.floats=false;
 d.give=[&](const std::string& l,size_t o,void* to,size_t n){auto* w=(float*)to;for(size_t j=0;j<n/4;++j){size_t i=j+o/4;w[j]=i%4==3?float((i/4+d.fence)%3==0):i%4==1&&(i+d.fence)%50==0?0.f/0.f:float(i%7)*.5f;}return true;};
 ParticleSystem cpu;cpu.init(&d);EffectDef spark;EmitterDef m;m.burst=3;m.loop=r.n(2);spark.emitters.push_back(m);cpu.define("spark",spark);
 SpectraFxGpuEmitterLibrary lib({});int calm=r.n(2);const char* names[]={"a","b","c","d"};for(auto n:names)if(r.n(12))lib.cache_[n]={config(r,calm),1,0};else lib.cache_[n]={C{},1,0};if(calm)lib.cache_["b"]=lib.cache_["a"],lib.cache_["b"].config.spawning.seed=9;
 auto P=std::make_unique<SpectraFxHybridPlayback>(d,cpu,lib);SpectraFxEmitterEventRouter router;std::vector<uint64_t> pubs;
 auto route=[&](uint32_t i){SpectraFxHybridPlayback::Route q;q.asset=r.n(30)?names[calm?r.n(2):r.n(4)]:"no/";q.enabled=r.n(25)!=0;q.oneShotSeconds=r.n(20)?r.f(.05f,1):0;if(r.n(calm?5:3)){q.sharedPool=r.n(9)?(r.n(3)?"pool":"other"):"b d";q.sharedPoolCapacity=r.n(12)?(calm?80:40+40*r.n(2)):r.n(2)*70000;}P->route(i,q);};for(uint32_t i=0;i<5;++i)route(i);
 if(r.n(4)==0)P->setAccelerationSampler([&](float3 q,float3& o){if(q.x>2)return false;o=q.x<-3?float3{2000,0,0}:float3{q.y,1,0};return true;});if(r.n(9)==0)P->setForceCpuTwin(true);
 auto look=[&](const LiveFxTarget& t){d.add("  look %llu %llu %s %g %g %u",(U)t.publication,(U)t.version,t.name.c_str(),t.appearance.tint[0],t.appearance.size,t.particles);pubs.push_back(t.publication);};
 auto flow=[&](const LiveSpawnEmissionTarget& t){d.add("  flow %llu %llu %s %g %g",(U)t.publication,(U)t.version,t.name.c_str(),t.value.particlesPerSecond,t.value.spread);pubs.push_back(t.publication);};
 auto one=[&](const SpectraFxHybridEmitter& e){auto s=e.spawnStats();auto i=e.impactStats();d.add("  e [%s] %d%d%d%d%d %d %s | %d%d %llu | %llu %llu %llu | %llu %llu %llu %llu | %llu %llu %llu %llu %llu %u %llu",e.status().c_str(),e.slotsActive(),e.gpuActive(),e.cpuTwinActive(),e.cpuActive(),e.suspended(),e.decision().accepted,e.decision().reason,e.gpuResourcesHeld(),e.hasDeferredGpuRelease(),(U)e.deferredGpuSince(),(U)s.requested,(U)s.accepted,(U)s.dropped,(U)i.requested,(U)i.delivered,(U)i.discarded,(U)i.unsupported,(U)e.deferredGpuReleases(),(U)e.gpuRuntimeFallbacks(),(U)e.gpuSortedFrames(),(U)e.gpuCompactedFrames(),(U)e.gpuCompactionFallbacks(),e.gpuActiveParticles(),(U)e.nominalGpuBytes());};
 auto say=[&](const char* w,int k){auto& s=P->stats();d.add("%s %d | %llu %llu %llu %llu %llu %llu %llu %llu %llu | %llu %llu %llu | %llu %llu %llu %llu | %llu %llu %llu",w,k,(U)s.played,(U)s.moved,(U)s.stopped,(U)s.killed,(U)s.missing,(U)s.refused,(U)s.failed,(U)s.oneShots,(U)s.retired,(U)s.gpuImpacts,(U)s.impactDropped,(U)s.impactEffects,(U)s.pooledPlays,(U)s.pooledFallbacks,(U)s.pooledRetired,(U)s.pooledFailures,(U)s.gpuBudgetCpuFallbacks,(U)s.gpuBudgetRefusals,(U)s.unusedPoolsReleased);
  d.add("  %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu",(U)s.sharedComputePrograms,(U)s.sharedComputeFailures,(U)s.sharedAlphaPrograms,(U)s.sharedCompactPrograms,(U)s.sharedMetalProgramFailures,(U)s.gpuRuntimeCpuFallbacks,(U)s.gpuDeferredReleaseCompleted,(U)s.pooledCpuRecoveries,(U)s.pooledRecoveryDropped,(U)s.pooledRenderFaults,(U)s.pooledResourceRetired,(U)s.pooledResourceReleased,(U)s.dedicatedGpuRetired,(U)s.dedicatedGpuReleased);};
 auto all=[&]{auto b=P->backendSnapshot();d.add(" all %zu %zu %zu %zu %zu %zu %llu %llu %llu | %zu %zu %zu %u %llu %zu %llu %d %g",b.dedicatedGpu,b.dedicatedCpu,b.suspendedGpu,b.dedicatedCpuTwin,b.pooledSources,b.pooledGroups,(U)b.activeGpuSlots,(U)b.retiredGpuSlots,(U)b.nominalGpuBytes,P->attached(),P->oneShotCount(),P->sharedPoolCount(),P->sharedPoolCapacity(),(U)P->retiringGpuSlots(),P->retiringGpuResourceCount(),(U)P->usedGpuSlots(),P->liveAppearanceFrameReady(),P->gpuBudgetStats().spawnScale);
  each(*P,one,[&](auto& a,bool ready){auto s=a.stats();d.add("  arena %d %zu %u %u %llu [%s] %d | %llu %llu %llu %llu %llu %llu %llu %llu %llu",a.ready(),a.emitterCount(),a.aliveParticles(),a.capacity(),(U)a.nominalGpuBytes(),a.lastError().c_str(),ready,(U)s.created,(U)s.removed,(U)s.submitted,(U)s.rejected,(U)s.gpuSteps,(U)s.gpuCompacted,(U)s.indirectUnavailable,(U)s.appearanceUploads,(U)s.appearanceUploadFailures);});
  size_t lim=r.n(4)?24:r.n(3);for(auto& t:P->liveAppearanceTargets(lim)){look(t);auto o=P->liveAppearanceTarget(t.publication);d.add("  one %d",o&&o->version==t.version);}for(auto& t:P->liveSpawnEmissionTargets(lim)){flow(t);auto o=P->liveSpawnEmissionTarget(t.publication);d.add("  one %d",o&&o->version==t.version);}while(pubs.size()>12)pubs.erase(pubs.begin());};
 auto pub=[&]{return pubs.empty()||r.n(20)==0?uint64_t(r.n(3)):pubs[r.n(int(pubs.size()))];};auto version=[&](uint64_t q){auto t=P->liveAppearanceTarget(q);auto u=P->liveSpawnEmissionTarget(q);return r.n(12)==0?uint64_t(r.n(4)):t?t->version:u?u->version:1;};
 // An emitter of its own, for what the playback does not use.
 SpectraFxHybridEmitter lone;SpectraFxGpuParticleHandle held{};
 for(int k=0;k<70;++k){int op=r.n(20);if(hard&&r.n(5)==0)d.fuse=d.at+1+r.n(r.n(2)?12:80);switch(op){
 case 0:if(r.n(4)==0)route(r.n(6));else if(r.n(20)==0)P->clearRoutes();else if(r.n(9)==0)P->unroute(r.n(5));break;
 case 1:case 2:case 3:case 4:{SpectraFxCue c;c.id=r.n(5);c.key=r.n(3)?1+r.n(7):0;c.position=r.v(4);if(r.n(60)==0)c.position.x=0.f/0.f;c.direction=r.v(1);say("play",P->dispatch(c));break;}
 case 5:case 6:{SpectraFxCue c;c.action=SpectraFxCue::Action(1+r.n(r.n(3)?1:3));c.key=r.n(20)?1+r.n(7):0;c.position=r.v(4);if(r.n(40)==0)c.position.y=0.f/0.f;say("cue",P->dispatch(c));break;}
 case 7:if(r.n(4)==0)P->setGlobalQuality(FxQuality(r.n(4)));else if(r.n(5)==0)d.add("budget %d",P->configureGpuBudget({r.f(-1,20),.25f,1,.2f,.5f}));break;
 case 8:{auto q=pub();LiveFxAppearance a;if(r.n(4))a.tint={r.f(0,1),r.f(0,1),1,r.f(0,1)};if(r.n(3)==0)a.size=r.f(.2f,4.2f);say("tint",P->publishLiveAppearance(q,version(q),a));break;}
 case 9:{auto q=pub();LiveSpawnEmission e{r.f(0,200),r.f(0,3),r.f(0,1),r.f(0,5),r.f(0,1.1f)};say("birth",P->publishLiveSpawnEmission(q,version(q),e));break;}
 case 10:all();break;
 case 11:if(r.n(12)==0)d.healthy=!d.healthy;else if(r.n(12)==0)say("reset",P->resetPresentation());else if(r.n(20)==0){P->reset();say("gone",1);}break;
 case 12:say("ready",P->prepareLiveAppearanceFrame());break;
 case 13:{C c=config(r,0);bool lend=r.n(3)==0&&shared(*P).ready();bool ok=lone.begin(d,cpu,c,r.v(2),r.v(1),lend?&shared(*P):nullptr);d.add("lone %d",ok);one(lone);break;}
 case 14:{SpectraFxGpuSeed s;s.position=r.v(1);s.velocity=r.v(2);s.lifetime=r.n(20)?r.f(0.01f,1):0;auto h=lone.emitGpu(s);d.add("seed %u %u",h.index,h.generation);if(h.valid()&&r.n(2))held=h;if(r.n(3)==0)d.add("dead %d",lone.killGpu(held));if(r.n(9)==0)lone.invalidateGpuImpacts();if(r.n(20)==0)lone.stopCpuOnly(r.n(2));if(r.n(20)==0)lone.stop(r.n(2));if(r.n(5)==0){lone.moveOrigin(r.v(3),r.v(1));lone.updateLod(r.v(5));lone.setExternalSpawnScale(r.f(-.5f,1.5f));d.add("pull %d",lone.setExternalAcceleration(r.v(1100)));}one(lone);break;}
 default:{int m=1+r.n(3);if(r.n(40)==0)m=60;for(int i=0;i<m;++i){auto eye=r.v(6),way=r.v(1);if(r.n(20)==0)way={0,0,0};float dt=r.n(25)?r.f(0,.05f):r.n(2)?0:r.f(-.1f,.3f);if(m>9)dt=.1f;if(r.n(20)==0)d.blocked=true;if(r.n(4))P->updateGpu(dt,eye,way);else P->updateGpu(dt);say("step",0);if(lone.gpuResourcesHeld()){lone.setSortView(eye,way);d.add("lone %d",lone.updateGpu(dt));if(r.n(3)==0)d.add("back %d",lone.collectDeferredGpuRelease());}
   if(r.n(3)==0)if(hard&&r.n(9)==0)for(int q=0;q<2100;++q)(void)router.publish({});P->publishGpuImpacts(router,r.n(4)?128:r.n(4));if(r.n(3)==0)P->playGpuImpactEffects(r.n(4)?32:r.n(4));if(r.n(3)==0){lone.drainGpuImpacts([&](const SpectraFxGpuImpact& h){d.add("hit %u %u %g %g",h.particle.index,h.particle.generation,h.position.x,h.position.y);},r.n(9));}
   if(r.n(2))d.add("view %d %d",P->prepareRenderView(eye,way),lone.prepareRenderView(eye,way));d.blocked=false;if(hard&&r.n(3)==0)d.fuse=d.at+1+r.n(5);render::mat4 vp;P->renderGpu(vp,{hard&&r.n(25)==0?0.f/0.f:1,0,0},{0,1,0});d.add("drawn %d",lone.renderGpu(vp,{1,0,0},{0,1,0}));say("draw",0);cpu.update(.02f);
   d.endFrame();d.done=d.fence>2?d.fence-1-(r.g()%3):0;d.beginFrame(64,32);d.answer();}break;}}}
 all();one(lone);lone.stop();P.reset();d.add("end");}
}
