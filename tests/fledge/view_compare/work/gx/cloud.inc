#include "fake.h"
#include "engine/fx/SpectraGpuParticles.h"
#include "engine/fx/SpectraGpuVolumeGrid.h"
#include <random>
#include <memory>
namespace nemi { namespace {
using namespace spectra;using render::float3;
struct R{std::mt19937 g;float f(float a,float b){return a+(b-a)*float(g()%100001)/100000.f;}int n(int k){return int(g()%unsigned(k));}float3 v(float a){float x=f(-a,a),y=f(-a,a),z=f(-a,a);return {x,y,z};}};
using U=unsigned long long;
fx::SpectraFxView seen(R& r){fx::SpectraFxView v;v.eye=r.v(9);float a=r.f(-3,3);v.right={std::cos(a),0,std::sin(a)};v.up={0,1,0};v.forward={-std::sin(a),0,std::cos(a)};auto m=render::mat4{};for(int i=0;i<16;++i)m.m[i]=(i%5==0?2.f:0.f)+r.f(-.4f,.4f);v.viewProj=m;v.width=64+r.n(3)*16;v.height=32;switch(r.n(20)){case 0:v.width=0;break;case 1:v.viewProj.m[3]=1.f/0.f;break;}return v;}
}
void cloud_run(unsigned x,std::string& log){R r{std::mt19937(x)};Fake d;d.log=&log;d.description.backend=r.n(3)?gfx::Backend::Metal:gfx::Backend::Vulkan;if(r.n(30)==0)d.description.backend=gfx::Backend::GLES3;d.description.clipDepthZeroToOne=r.n(2);d.description.renderTargetFlipY=r.n(2);d.fuse=r.n(3)?0:1+r.n(r.n(2)?60:300);if(r.n(20)==0)d.images=false;if(r.n(12)==0)d.indirect=false;if(r.n(6)==0)d.grows=false;
 ComputeParticles p;bool quads=true;
 auto alive=[&]{uint32_t cap=p.allocatedCapacity();uint32_t h=uint32_t(d.fence*2654435761u);return h%5==0?0u:h%5==1?h/8%(cap/4+1):h/8%(cap+1);};
 d.give=[&](const std::string& l,size_t o,void* to,size_t n){uint32_t cap=p.allocatedCapacity(),k=alive(),vis=k/2;uint32_t* w=(uint32_t*)to;auto has=[&](const char* s){return l.find(s)!=std::string::npos;};bool bad=d.fence%37==0;
  for(size_t j=0;j<n/4;++j){size_t i=j+o/4;uint32_t v=0;auto F=[](float f){uint32_t u;memcpy(&u,&f,4);return u;};
   if(has("atomic alive")||has("allocator counters")){uint32_t c[8]={k,cap-k+(bad?1:0),0,0,k,k,vis,(k-vis)/2};v=c[i%8];}
   else if(has("free stack"))v=i<cap-k?uint32_t(k+i):bad?0:9999;else if(has("alive"))v=i<k?uint32_t(bad&&i?0:k-1-i):7;
   else if(has("owners"))v=i%2?0:(d.fence%3?0:uint32_t(1+i/2%3));else if(has("draw args")){uint32_t c[5]={quads?vis*6:6,quads?1:vis,0,0,0};v=i<5?c[i]:0;}
   else if(has("diagnostics"))v=i<2?uint32_t(d.fence%5):F(float(i%9));
   else if(has("states"))v=F(i%16==3?.1f:i%16==7?.5f+float(i%5):float(i%31)*.25f);else v=F(float(i%17)*.5f);w[j]=v;}
  return true;};
 std::shared_ptr<gfx::GpuAllocationBudget> budget=r.n(3)?std::make_shared<gfx::GpuAllocationBudget>():nullptr;if(budget&&r.n(3)==0)budget->setLimit(65536*2+size_t(r.n(9))*200000);
 auto reads=r.n(2)?std::make_shared<CheckpointReadbackBudget>():nullptr;auto share=std::make_shared<SharedSdfGpuCache>(d,r.n(2));
 volume::GpuGasGrid gas;std::vector<uint8_t> saved;std::vector<uint64_t> ids;
 auto say=[&](const char* w,bool k){const auto s=p.stats();d.add("%s %d [%s]",w,k,p.reason().c_str());if(!p.ready()&&!k)return;auto c=p.checkpointStatus();
  d.add(" %d%d%d %u/%u grow%d drained%d%d rec%d ind%d prog%d live%d%d%d%d%d%d",int(p.backend()),p.ready(),p.gpuActive(),p.allocatedCapacity(),p.capacityLimit(),p.demandGrowthActive(),p.hostAllocationDrained(),p.programAllocationDrained(),p.proceduralBillboardsActive(),p.gpuIndirectActive(),p.gpuProgramActive(),p.liveVolumeAppearanceEligible(),p.liveDedicatedBillboardAppearanceEligible(),p.liveCoupledAppearanceEligible(true),p.liveGraphAppearancePublished(),p.liveGraphAppearanceEligible(),p.liveGraphAppearanceEmpty());
  d.add(" s %u %u %u %u %d %u %u %u %u %u %u %u %u %u",s.alive,s.dropped,s.gpuDispatches,s.drawCalls,s.gpuOwnedAllocation,s.gpuAllocationRequests,s.gpuFreeReservationDispatches,s.gpuAliveIndirectDispatches,s.hostActiveSlotVisits,s.hostOccupiedPages,s.submittedSlots,s.gpuFallbacks,s.lostOnFallback,s.recoveredOnFallback);
  d.add(" c %u %u %u %u %u %u | %u %u %u %u %u %u %u %u %u %zu %u %zu",s.checkpointRequests,s.checkpointCompleted,s.checkpointFailed,s.checkpointBudgetDenied,s.checkpointAdaptiveBackoffs,s.checkpointAdaptiveRecoveries,s.selectivelyKilled,s.killedSlotsReclaimed,s.gpuDeviceUnhealthy,s.gpuKillUploadFailures,s.gpuStagingUploadFailures,s.gpuComputeBeginFailures,s.gpuPassOrderRejections,s.gpuResetFailures,s.gpuKillScatterDispatches,s.gpuKillIndexBytes,s.gpuKillFencesPending,s.checkpointBytesReturned);
  d.add(" g %u %u %u %d %zu %zu %u %d %zu | %u %u %u %u %u %u %u %u %zu %zu",s.gpuCompactDispatches,s.gpuIndirectDraws,s.gpuVmErrorsLastRead,s.gpuVmErrorsKnown,s.gpuBytes,s.uploadedBytes,s.sharedSdfOffsetWords,s.sharedSdfPacked,s.sharedSdfBytes,s.gpuPhysicalGrowths,s.gpuPhysicalGrowthFailures,s.gpuPhysicalShrinks,s.gpuPhysicalShrinkFailures,s.gpuIdleProofRequests,s.gpuLiveCompactions,s.gpuAllocationBudgetDenied,s.gpuBudgetLimitedBirths,s.gpuReclaimedBytes,s.gpuGrowthCopiedBytes);
  d.add(" k %d%d%d%d%d%d%d %llu %llu %llu %llu %u %u %u %llu",c.gpuActive,c.pending,c.complete,c.fresh,c.restoreEligible,c.unsentBirths,c.stagingRecoveryPending,(U)c.currentRevision,(U)c.capturedRevision,(U)c.frameSerial,(U)c.framesBehind,c.physicalSlots,c.killsAwaitingGpuFence,c.checkpointIntervalFrames,(U)c.nextCheckpointRevision);
  if(budget){auto b=budget->stats();d.add(" b %zu %zu %zu",b.active,b.retiring,b.charged());}};
 auto hash=[&](const GpuCheckpoint& c){d.add(" copy %zu %llx left %llx free %llx tokens %llx alive %llx birth %llx %d %u %u %d %d",c.slots.size(),(U)d.h(c.slots.data(),c.slots.size()*128),(U)d.h(c.remainingLifetime.data(),c.remainingLifetime.size()*4),(U)d.h(c.freeSlotOrder.data(),c.freeSlotOrder.size()*4),(U)d.h(c.sourceTokens.data(),c.sourceTokens.size()*8),(U)d.h(c.aliveSlotOrder.data(),c.aliveSlotOrder.size()*4),(U)d.h(c.birthParameters.data(),32),c.complete,c.shaderBirthSeed,c.shaderBirthOrdinal,c.shaderBirthSeedEnabled,c.gpuOwnedAllocation);};
 ComputeEmitterDesc c;bool in=false;
 auto set=[&]{c={};c.capacity=r.n(3)?64+r.n(900):r.n(2)?1+r.n(9):3000+r.n(3000);if(r.n(60)==0)c.capacity=20000;c.burst=1+r.n(r.n(3)?8:64);if(c.burst>c.capacity&&r.n(9))c.burst=c.capacity;c.lifetime=r.f(.02f,1.2f);c.speed=r.f(0,9);c.size=r.f(.01f,2);c.gravityY=r.f(-20,3);c.drag=r.n(2)?r.f(0,3):0;
  c.quality=r.n(3)==0?fx::FxQuality::Medium:r.n(25)?fx::FxQuality::High:fx::FxQuality::Low;c.backend=r.n(3)?ComputePreference::RequireGpu:r.n(20)?ComputePreference::Automatic:ComputePreference::CpuOnly;c.gpuIndirect=r.n(3);c.gpuOwnedAllocation=c.gpuIndirect&&r.n(3);c.proceduralBillboards=r.n(2);c.hostGraphSourceTokens=r.n(3)==0;c.gpuBirthRandom=r.n(3)==0;c.gpuBirthSeed=r.g();
  if(r.n(3)==0){c.checkpointEveryFrames=1+r.n(6);if(r.n(2)){c.adaptiveCheckpoint.enabled=true;c.adaptiveCheckpoint.maxIntervalFrames=20;c.adaptiveCheckpoint.recoverAfterCompletions=1;}}c.checkpointBudget=reads;c.allocationBudget=budget;
  int kind=r.n(9);
  if(kind==0){c.staticSphereRadius=r.f(.1f,3);c.staticSphereCenter=r.v(5);}
  if(kind==1){auto& s=c.staticSdf;s.dimension=3+r.n(3);s.spacing=r.f(.1f,1);s.origin=r.v(3);for(uint32_t i=0;i<s.dimension*s.dimension*s.dimension;++i)s.samples.push_back(r.f(-2,2));if(r.n(2))c.sharedSdfCache=share;}
  if(kind<3)c.reportCollisionEvents=r.n(2);if(kind<3){c.collisionBounce=r.f(0,1);c.collisionDampen=r.f(0,1);c.collisionRadiusScale=r.f(0,1);}
  if(kind==2){c.depthCollision=true;c.backend=ComputePreference::RequireGpu;}
  if(kind==3){if(r.n(2))c.legacySizeOverLife={{0,1},{1,r.f(0,2)}};if(r.n(2)){c.legacyColorEnabled=true;c.legacyColor={{0,{1,1,1,1}},{1,{r.f(0,1),0,0,0}}};}if(r.n(2))c.legacyDragCurve={{0,1},{1,r.f(0,4)}};}
  if(kind==4||kind==5){auto& m=c.volumeMaterial;m.enabled=true;c.backend=ComputePreference::RequireGpu;m.density=r.f(.1f,5);m.emission=r.f(0,2);m.steps=8+r.n(20);m.shape=VolumetricParticleShape(r.n(4));m.axes={r.f(.2f,1),r.f(.2f,1),r.f(.2f,1)};m.noiseStrength=r.f(0,1);m.sortBackToFront=r.n(3)!=0;m.depthAware=r.n(2);m.adaptiveLod=r.n(2);m.sparseTexture=r.n(2);if(r.n(2)){auto t=std::make_shared<ParticleVolumeTexture>();t->dimension=r.n(2)?8:16;t->frames=1+r.n(3);t->density.resize(t->dimension*t->dimension*t->dimension*t->frames);bool full=r.n(2);for(size_t i=0;i<t->density.size();++i)t->density[i]=full||i%512<9?uint8_t(r.g()):0;m.texture=t;}if(c.capacity>5000)c.capacity=700;}
  if(kind==6){c.gpuMaterial=r.n(5)!=0;c.shaderGraph=Json::parse(R"({"version":1,"domain":"particle","nodes":[{"id":"uv","op":"uv"},{"id":"picture","op":"texture","inputs":["uv"]},{"id":"color","op":"vertexColor"},{"id":"out","op":"multiply","inputs":["picture","color"]}],"outputs":{"color":"out"}})");}
  quads=!((c.proceduralBillboards||c.volumeMaterial.enabled)&&!(c.gpuMaterial&&!c.shaderGraph.isNull()));
  bool k=p.init(r.n(40)?&d:nullptr,c);p.setView(fx::SpectraFxView{});say("init",k);d.add(" same %d",p.sameStaticSdf(c.staticSdf));ids.clear();};
 d.beginFrame(64,32);in=true;if(r.n(2)){volume::Config g;g.dimension=8;g.cellSize=.5f;d.add("gas %d",gas.init(d,g,{},budget));}
 bool quick=r.n(3)==0;set();
 for(int k=0;k<60;++k){int op=r.n(26);switch(op){
 case 0:if(r.n(12)==0)set();break;
 case 1:case 2:case 3:case 4:{int m=r.n(r.n(4)?4:40);for(;m>=0;--m){fx::LiveGraphEmission e;e.particleLifetime=r.f(.01f,1);e.particleSpeed=r.f(0,5);bool o=r.n(5)==0;auto pos=r.v(5);auto dir=r.n(9)?r.v(1):float3{};if(r.n(60)==0)pos.x=0.f/0.f;fx::float4 t{r.f(0,1),r.f(0,1),1,1};uint64_t token=r.n(3)?uint64_t(1+r.n(3))|(r.n(2)?uint64_t(5)<<32:0):0;d.add("burst %d",p.burstAt(pos,dir,t,token,o?&e:nullptr));}say("births",true);break;}
 case 5:{uint64_t t=uint64_t(r.n(4))|(r.n(2)?uint64_t(5)<<32:0);if(r.n(40)==0){for(int i=0;i<260;++i)p.killSourceParticles(100+i);}say("kill",p.killSourceParticles(t));break;}
 case 6:if(r.n(3)==0)say("clear",p.tryClear());else if(r.n(3)==0)say("order",p.resetGpuAllocationSeed(r.n(3)));else if(r.n(3)==0)say("seed",p.resetGpuShaderSeed(r.g()));break;
 case 7:{int slot=r.n(9);float v=r.f(-2,2);bool all=r.n(2);say("param",p.setProgramParameter(slot,v,all));break;}
 case 8:case 9:p.setView(seen(r));say("view",true);break;
 case 10:if(r.n(6)==0){d.blocked=!d.blocked;}else if(d.blocked)d.blocked=false;if(r.n(60)==0)d.healthy=false;break;
 case 11:{DepthCollisionSnapshot s;s.device=&d;gfx::BufferDesc b;b.type=gfx::BufferType::Storage;b.size=r.n(9)?kDepthCollisionBytes:64;s.depth=d.createBuffer(b);s.viewProj=render::mat4{};s.inverseViewProj=s.viewProj.inverse();s.eye=r.v(3);s.fence=d.fence>2?d.fence-1-r.n(2)*r.n(3):r.n(3);s.zeroToOne=r.n(2);s.directControl=r.n(2);if(r.n(8)==0)p.clearDepthCollisionSnapshot();else say("depth",p.setDepthCollisionSnapshot(s));break;}
 case 12:{float dr=r.n(6)?r.f(0,20):r.n(2)?0.f:-1.f;say("gas step",p.stepWithVolume(r.n(9)?r.f(0,.12f):0,gas,dr));break;}
 case 13:say("gas give",p.depositIntoVolume(gas,r.v(2),r.n(5)?.05f:0));break;
 case 14:say("light",p.setVolumeLight(r.v(1),{r.f(0,2),1,r.f(-.1f,2)}));say("sort",p.prepareVolumeSort());break;
 case 15:case 16:{fx::FxFog f;f.color=r.v(1);f.density=r.f(0,1);fx::LiveFxAppearance a;if(r.n(3)==0)a.tint={r.f(0,1.02f),1,.5f,1};GraphLiveAppearanceTable t;if(r.n(3)==0)for(int i=r.n(4);i>=0;--i){fx::LiveFxAppearance q;q.tint={r.f(0,1),r.f(0,1),0,1};t.add(1+r.n(4),q);}
   if(c.volumeMaterial.enabled&&r.n(4)){gfx::TextureDesc td;td.width=64+r.n(3)*16;td.height=32;td.format=r.n(8)?gfx::PixelFormat::Depth:gfx::PixelFormat::RGBA8;auto z=d.createTexture(td);say("draw deep",p.drawWithVolumeDepth(z,f,a));}else{p.draw(f,a,t);say("draw",true);}break;}
 case 17:{uint32_t n=9;bool k=p.readGpuVmErrors(n);d.add("errors %u",n);say("errors",k);say("ask errors",p.requestGpuVmErrors([&](bool ok,uint32_t e){d.add("errors came %d %u",ok,e);}));break;}
 case 18:say("counters",p.requestAllocationCounters([&](bool ok,ComputeParticles::AllocationCounters a){d.add("counters came %d %u %u %u %u %llu %u %u",ok,a.alive,a.free,a.reservedBase,a.admitted,(U)a.revision,a.visible,a.lodRejected);}));if(r.n(2))say("proof",p.requestProgramDrainProof());break;
 case 19:{ComputeParticles::AllocationAudit a;bool k=p.auditGpuAllocation(a);d.add("audit %d %u %u %u %u %zu %llx",k,a.capacity,a.vmErrors,a.counters.alive,a.draw.indexCount,a.liveOwners.size(),(U)d.h(a.liveOwners.data(),a.liveOwners.size()*8));break;}
 case 20:say("hits",p.requestGpuCollisionEvents([&](bool ok,GpuCollisionBatch b){d.add("hits came %d %zu %llu %llu",ok,b.events.size(),(U)b.frameSerial,(U)b.revision);}));break;
 case 21:say("ask copy",p.requestGpuCheckpoint([&](bool ok){d.add("copy came %d",ok);}));break;
 case 22:{GpuCheckpoint g;bool k=p.captureGpuCheckpoint(g);say("copy",k);if(k){hash(g);if(r.n(2))say("restored",p.restoreFreshGpuCheckpoint());std::vector<uint8_t> b;std::string w;k=p.exportFreshCheckpoint(b,kGpuCheckpointExportMaxBytes,&w);d.add("export %d %zu %llx %s",k,b.size(),(U)d.h(b.data(),b.size()),w.c_str());if(p.exportRestoreCheckpoint("me",b)){saved=b;d.add("saved %zu %llx",b.size(),(U)d.h(b.data(),b.size()));}}break;}
 case 23:if(saved.size())say("import",p.importRestoreCheckpoint("me",saved));if(r.n(2))say("retain",p.retainFreshGpuCheckpoint());ids=p.historicalGpuCheckpointIds();if(ids.size()||r.n(6)==0)say("back",p.restoreHistoricalGpuCheckpoint(ids.size()?ids[r.n(int(ids.size()))]:77));break;
 default:{int m=quick?130:r.n(4);for(int i=0;i<=m;++i){float dt=quick?.004f:r.n(12)?r.f(0,.11f):r.n(3)?0:r.n(2)?-1.f:0.f/0.f;bool k=p.step(dt);if(!quick||i>m-2||!k)say("step",k);d.endFrame();d.done=d.fence>2?d.fence-1-(r.g()%3):0;d.beginFrame(64,32);d.answer();if(r.n(3)==0){int b=r.n(3);while(b-->0)p.burstAt(r.v(3),{0,1,0},{1,1,1,1},uint64_t(r.n(3)));}}break;}
 }}
 p.shutdown();d.answer();say("gone",true);gas.shutdown();share.reset();}
}
