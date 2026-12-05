#include "engine/livepatch/EffectPatch.h"
#include "engine/fx/ParticleSystem.h"
#include "engine/fx/SpectraFxGpuBillboardRenderer.h"
#include "engine/fx/SpectraFxGpuSharedArena.h"
#include "engine/fx/SpectraGpuVolumeRenderer.h"
#include "engine/fx/SpectraSceneVolumeWorld.h"
#include "engine/fx/SpectraGpuParticles.h"
#include "engine/fx/SpectraGpuPoolWorld.h"
#include "engine/fx/SpectraFxGpuSpawnScheduler.h"
#include <cstdlib>
#include <iostream>

using namespace aiverse;
using namespace aiverse::livepatch;
using namespace aiverse::fx;
static void check(bool b){if(!b)std::abort();}
static bool sameParticle(const FxParticleInfo& a,const FxParticleInfo& b) {
    return a.pos.x==b.pos.x&&a.pos.y==b.pos.y&&a.pos.z==b.pos.z&&
           a.vel.x==b.vel.x&&a.vel.y==b.vel.y&&a.vel.z==b.vel.z&&
           a.age==b.age&&a.life==b.life&&a.size==b.size&&a.rotation==b.rotation&&
           a.color.x==b.color.x&&a.color.y==b.color.y&&a.color.z==b.color.z&&
           a.color.w==b.color.w&&a.effect==b.effect&&a.emitter==b.emitter;
}
int main() {
    check(parseEffectAddress("effect:0")==0);
    check(!parseEffectAddress("effect:01"));
    check(!parseEffectAddress("effect:65536"));
    check(!parseEffectAddress("effect:0:1"));
    check(parseGpuEffectAddress("gpu-effect:12")==12);
    check(!parseGpuEffectAddress("gpu-effect:0"));
    check(!parseGpuEffectAddress("gpu-effect:01"));
    check(!parseGpuEffectAddress("gpu-effect:18446744073709551616"));
    check(!parseGpuEffectAddress("gpu-effect:12:1"));
    check(parseVolumeEffectAddress("volume-effect:123")==123);
    check(!parseVolumeEffectAddress("volume-effect:0"));
    check(!parseVolumeEffectAddress("volume-effect:01"));
    check(!parseVolumeEffectAddress("gpu-effect:123"));
    check(parseVolumeParticleEffectAddress("volume-particle-effect:123")==123);
    check(!parseVolumeParticleEffectAddress("volume-particle-effect:0"));
    check(!parseVolumeParticleEffectAddress("volume-particle-effect:01"));
    check(!parseVolumeParticleEffectAddress("volume-effect:123"));
    check(aiverse::spectra::graphDrawVertexStride(false)==40&&aiverse::spectra::graphDrawVertexStride(true)==56);
    check(aiverse::spectra::graphExpandedSourceBytes(65536,true)==4194304&&aiverse::spectra::graphExpandedSourceBytes(65536,false)==0);
    const auto packedOwners=aiverse::spectra::packHostGraphSourceTokens({0,0xfedcba9876543210ull,0x100000001ull});
    check(packedOwners.size()==6&&packedOwners[0]==0&&packedOwners[1]==0&&
          packedOwners[2]==0x76543210u&&packedOwners[3]==0xfedcba98u&&
          packedOwners[4]==1&&packedOwners[5]==1);
    check(aiverse::spectra::hostGraphTokenWordOffset(65536)==65536&&
          aiverse::spectra::hostGraphSlotWordCount(65536)==196608);
    // Last token word is inside the tail, first capacity words remain spawn indices.
    check(aiverse::spectra::hostGraphTokenWordOffset(3)+packedOwners.size()==
          aiverse::spectra::hostGraphSlotWordCount(3));
    const auto key=aiverse::spectra::graphLiveSourceKey(0xfedcba9876543210ull);
    check(key.x==0x3210&&key.y==0x7654&&key.z==0xba98&&key.w==0xfedc);
    aiverse::spectra::GraphLiveAppearanceTable table;
    check(!table.add(0,{}));
    check(!table.add(1,{{1,1,1,1},2.f}));
    check(table.add(0x100000001ull,{{.5f,.2f,1.f,.4f},1.f}));
    check(!table.add(0x100000001ull,{}));
    check(table.add(1,{}));
    check(table.keys[0].z==1&&table.keys[1].z==0&&table.tints[0].w==.4f);
    for(uint64_t i=2;i<=15;++i)check(table.add(i,{}));
    check(table.count==aiverse::spectra::kGraphLiveAppearanceLimit&&!table.add(16,{}));
    // The pair is one revision: an omitted or rejected HDR pass may not
    // certify a preview even if the inline particles were drawn.
    aiverse::spectra::volume::LiveVolumeAppearanceDrawGate gate;
    check(gate.ready());gate.begin(true);check(!gate.ready());
    gate.particlesDrawn(true);check(!gate.ready());
    gate.gasDrawn(false);check(!gate.ready());
    gate.gasDrawn(true);check(gate.ready());
    gate.begin(true);gate.gasDrawn(true);check(!gate.ready());
    gate.particlesDrawn(false);check(!gate.ready());
    gate.particlesDrawn(true);check(gate.ready());
    gate.begin(false);check(!gate.ready());
    gate.gasDrawn(true);check(gate.ready());
    check(parseEmissionEffectAddress("emission-effect:123")==123);
    check(!parseEmissionEffectAddress("emission-effect:0"));
    check(!parseEmissionEffectAddress("emission-effect:01"));
    check(!parseEmissionEffectAddress("gpu-effect:123"));
    // One source spans original, current and prior group slots. Require
    // all successes in the same frame; neither duplicates nor omissions
    // can certify a partial preview.
    aiverse::spectra::LiveProgramGroupSet generations;
    check(!generations.all([](size_t){return true;}));
    check(generations.add(2)&&generations.add(9)&&generations.add(4));
    check(!generations.add(9)&&!generations.contains(3));
    check(generations.add(12)&&generations.add(1)&&!generations.add(8));
    check(generations.count==5&&generations.contains(1));
    std::array<uint8_t,13> accepted{};
    accepted[2]=accepted[9]=accepted[4]=accepted[12]=1;
    check(!generations.all([&](size_t i){return i<accepted.size()&&accepted[i]!=0;}));
    accepted[1]=1;
    check(generations.all([&](size_t i){return i<accepted.size()&&accepted[i]!=0;}));
    // A new draw invocation must not inherit previous-frame success.
    accepted.fill(0);accepted[1]=1;
    check(!generations.all([&](size_t i){return i<accepted.size()&&accepted[i]!=0;}));
    check(aiverse::spectra::kLivePrivateProgramLimit==4);
    check(aiverse::spectra::canAddLiveProgramGeneration(0,false));
    check(aiverse::spectra::canAddLiveProgramGeneration(2,true));
    check(!aiverse::spectra::canAddLiveProgramGeneration(3,true));
    check(!aiverse::spectra::canAddLiveProgramGeneration(4,false));
    check(!aiverse::spectra::canAddLiveProgramGeneration(SIZE_MAX,true));
    aiverse::spectra::InstanceParameterTable oldSchema,newSchema;
    oldSchema["rate"]={0,1,0,10};newSchema=oldSchema;
    newSchema["rate"].maximum=20;newSchema["wind"]={3,4,-10,10};
    std::array<float,8> priorValues{7,0,0,0,0,0,0,0},migrated{};
    check(aiverse::spectra::migrateLiveInstanceParameters(oldSchema,newSchema,priorValues,migrated));
    check(migrated[0]==7&&migrated[3]==4&&priorValues[3]==0);
    auto badSchema=newSchema;badSchema["rate"].slot=2;
    check(!aiverse::spectra::migrateLiveInstanceParameters(oldSchema,badSchema,priorValues,migrated));
    badSchema=newSchema;badSchema["rate"].maximum=8;
    check(!aiverse::spectra::migrateLiveInstanceParameters(oldSchema,badSchema,priorValues,migrated));
    badSchema=newSchema;badSchema.erase("rate");
    check(!aiverse::spectra::migrateLiveInstanceParameters(oldSchema,badSchema,priorValues,migrated));
    check(migrated[0]==7&&migrated[3]==4);
    check(parseGraphEffectAddress("graph-effect:19")==19&&!parseGraphEffectAddress("graph-effect:019"));
    const std::string graphEnvelope=R"({"publication":"19","version":"2","graph":{"version":2,"nodes":[],"links":[],"outputs":[]},"overrides":{}})";
    auto graphCandidate=parseGraphEffectCandidate(std::span<const uint8_t>(reinterpret_cast<const uint8_t*>(graphEnvelope.data()),graphEnvelope.size()));
    check(graphCandidate&&graphCandidate->publication==19&&graphCandidate->version==2);
    // Legacy GPU curve payload preserves material selectors and CPU LUT samples.
    std::vector<uint32_t> legacyWords{1,2,3,4};
    check(aiverse::spectra::appendLegacyCurvePayload(legacyWords,{{0,1},{1,2}},
        {{0,{1,0,0,1}},{1,{0,1,0,0}}},{{0,0},{1,5}}));
    check(legacyWords.size()==169&&legacyWords[0]==1&&legacyWords[3]==4&&legacyWords[164]==2);
    check(legacyWords[4]==aiverse::spectra::legacyCurveWord(1)&&legacyWords[159]==aiverse::spectra::legacyCurveWord(2));
    check(legacyWords[160]==aiverse::spectra::legacyCurveWord(0)&&legacyWords[161]==aiverse::spectra::legacyCurveWord(1));
    check(legacyWords[168]==aiverse::spectra::legacyCurveWord(5));
    check(aiverse::spectra::legacyCurveTailBytes(true,2)==660);
    std::vector<uint32_t> badLegacy{0,0,0,0};
    check(!aiverse::spectra::appendLegacyCurvePayload(badLegacy,{{0,1},{0,2}},{},{}));
    check(badLegacy.size()==4);
    // Curves compile to the same fixed-size VM instructions on CPU and GPU.
    namespace pp=aiverse::spectra::program;
    namespace gp=aiverse::spectra::gpu_program;
    const auto curveProgram=Json::parse(R"({"version":1,"update":[{"target":"size","value":{"curve":[[0,2],[0.25,4],[0.5,1],[1,3]]}},{"target":"velocity.y","value":{"curve":[[0,0],[1,10]],"t":{"var":"ageNormalized"}}},{"target":"tint.a","value":{"curve":[[0,1],[1,0]]}}]})");
    pp::Program cpuCurve;std::vector<std::string> curveErrors;
    check(pp::compile(curveProgram,cpuCurve,curveErrors));
    gp::Payload gpuCurve{};std::string curveReason;
    check(gp::prepareForMetal(curveProgram,gpuCurve,curveReason));
    check(gpuCurve.statementCount==3);
    render::float3 curvePos{},curveVel{};render::float4 curveTint{1,1,1,1};
    float curveSize=0,curveRotation=0;std::array<float,8> curveAttrs{};
    pp::Context curveContext{curvePos,curveVel,curveTint,curveSize,curveRotation,curveAttrs};
    const std::array<float,7> curveTimes{-1,0,.125f,.25f,.375f,.75f,2};
    const std::array<float,7> curveExpected{2,2,3,4,2.5f,2,3};
    for(size_t i=0;i<curveTimes.size();++i){
        curveContext.ageNormalized=curveTimes[i];
        check(pp::execute(cpuCurve,pp::Stage::Update,curveContext));
        check(std::abs(curveSize-curveExpected[i])<1e-5f);
        const float t=std::clamp(curveTimes[i],0.f,1.f);
        check(std::abs(curveVel.y-10*t)<1e-5f&&std::abs(curveTint.w-(1-t))<1e-5f);
    }
    const auto eight=Json::parse(R"({"version":1,"update":[{"target":"size","value":{"curve":[[0,1],[0.1,2],[0.2,3],[0.3,4],[0.4,5],[0.5,6],[0.6,7],[1,8]]}}]})");
    check(gp::prepareForMetal(eight,gpuCurve,curveReason)&&gpuCurve.instructionCount==36);
    const auto duplicate=Json::parse(R"({"version":1,"update":[{"target":"size","value":{"curve":[[0,1],[0,2]]}}]})");
    check(!gp::prepareForMetal(duplicate,gpuCurve,curveReason));
    const auto outOfRange=Json::parse(R"({"version":1,"update":[{"target":"size","value":{"curve":[[-0.1,1],[1,2]]}}]})");
    check(!gp::prepareForMetal(outOfRange,gpuCurve,curveReason));
    const auto wrongKey=Json::parse(R"({"version":1,"update":[{"target":"size","value":{"curve":[[0,1],[1,2]],"unexpected":1}}]})");
    check(!gp::prepareForMetal(wrongKey,gpuCurve,curveReason));
    check(parseProgramEffectAddress("program-effect:19")==19);
    check(!parseProgramEffectAddress("program-effect:0")&&!parseProgramEffectAddress("program-effect:019"));
    const auto oldProgram=Json::parse(R"({"version":1,"spawn":[{"target":"velocity.y","value":{"var":"param0"}}]})");
    const auto nextProgram=Json::parse(R"({"version":1,"update":[{"target":"velocity.y","op":"addRate","value":{"var":"param0"}}]})");
    const auto newLane=Json::parse(R"({"version":1,"spawn":[{"target":"velocity.y","value":{"var":"param1"}}]})");
    const auto unsupported=Json::parse(R"({"version":1,"death":[{"target":"size","value":2}]})");
    std::string migrationReason;
    check(aiverse::spectra::gpu_program::compatibleLiveProgram(oldProgram,nextProgram,migrationReason));
    check(!aiverse::spectra::gpu_program::compatibleLiveProgram(oldProgram,newLane,migrationReason));
    check(!aiverse::spectra::gpu_program::compatibleLiveProgram(oldProgram,unsupported,migrationReason));
    const std::string programJson=R"({"publication":"19","version":"2","program":{"version":1,"spawn":[{"target":"velocity.y","value":2}]}})";
    auto programCandidate=parseProgramCandidate(std::span<const uint8_t>(reinterpret_cast<const uint8_t*>(programJson.data()),programJson.size()));
    check(programCandidate&&programCandidate->publication==19&&programCandidate->version==2);
    check(parseSpawnEffectAddress("spawn-effect:19")==19);
    check(!parseSpawnEffectAddress("spawn-effect:0")&&!parseSpawnEffectAddress("spawn-effect:019"));
    const std::string spawnJson=R"({"publication":"19","version":"2","particlesPerSecond":6,"particlesPerMeter":2,"particleLifetime":4,"particleSpeed":3,"spread":0.5})";
    auto spawn=parseSpawnCandidate(std::span<const uint8_t>(reinterpret_cast<const uint8_t*>(spawnJson.data()),spawnJson.size()));
    check(spawn&&spawn->publication==19&&spawn->value==LiveSpawnEmission{6,2,4,3,.5f});
    SpectraFxGpuSpawnScheduler scheduler,reference;
    SpectraFxGpuSpawnSettings settings;
    settings.particlesPerSecond=6;settings.particlesPerMeter=2;settings.startupBurst=1;
    settings.lifetime=2;settings.speed=3;settings.spread=.5f;settings.seed=123;
    check(scheduler.configure(settings)&&reference.configure(settings));
    auto initial=scheduler.liveEmissionTarget("test");
    check(bool(initial));
    const auto capture=[](auto,auto,float){return true;};
    check(scheduler.tick(.1f,{0,0,0},{0,1,0},1,capture)&&reference.tick(.1f,{0,0,0},{0,1,0},1,capture));
    const auto acceptedSpawns=scheduler.stats().accepted;
    check(acceptedSpawns==1);
    auto changed=initial->value;changed.particleLifetime=4;changed.particleSpeed=5;changed.particlesPerSecond=10;
    check(scheduler.publishLiveEmission(initial->publication,initial->version,changed));
    check(!scheduler.publishLiveEmission(initial->publication,initial->version,initial->value));
    check(scheduler.stats().accepted==acceptedSpawns&&scheduler.settings().startupBurst==1&&scheduler.settings().seed==123);
    check(scheduler.publishLiveEmission(initial->publication,initial->version+1,initial->value));
    std::vector<render::float3> actual,expected;
    check(scheduler.tick(.1f,{.4f,0,0},{0,1,0},1,[&](auto,auto vel,float life){check(life==2);actual.push_back(vel);return true;}));
    check(reference.tick(.1f,{.4f,0,0},{0,1,0},1,[&](auto,auto vel,float life){check(life==2);expected.push_back(vel);return true;}));
    check(actual.size()==expected.size()&&actual.size()==1);
    for(size_t i=0;i<actual.size();++i)check(actual[i].x==expected[i].x&&actual[i].y==expected[i].y&&actual[i].z==expected[i].z);
    auto restored=scheduler.liveEmissionTarget("test");check(restored&&restored->version==initial->version+2);
    changed=restored->value;changed.particlesPerSecond=20;changed.particleLifetime=4;changed.particleSpeed=5;changed.spread=0;
    check(scheduler.publishLiveEmission(restored->publication,restored->version,changed));
    unsigned births=0;
    check(scheduler.tick(.1f,{.4f,0,0},{0,1,0},1,[&](auto,auto vel,float life){check(life==4&&vel.y==5&&vel.x==0&&vel.z==0);++births;return true;}));
    check(births==2);
    scheduler.reset();check(!scheduler.liveEmissionTarget("test"));
    check(!scheduler.publishLiveEmission(restored->publication,restored->version+1,changed));
    check(scheduler.configure(settings)&&scheduler.liveEmissionTarget("test")->publication!=restored->publication);
    const std::string emissionJson=R"({"publication":"123","version":"2","burstsPerSecond":30,"particleLifetime":2.5,"particleSpeed":12})";
    auto emission=parseEmissionCandidate(std::span<const uint8_t>(reinterpret_cast<const uint8_t*>(emissionJson.data()),emissionJson.size()));
    check(emission&&emission->publication==123&&emission->version==2&&emission->value==LiveGraphEmission{30,2.5f,12});
    check((LiveGraphEmission{0,.01f,0}).valid());
    check(!(LiveGraphEmission{121,1,1}).valid());
    check(!(LiveGraphEmission{10,0,1}).valid());
    check(!(LiveGraphEmission{10,1,501}).valid());
    check(aiverse::spectra::ComputeParticles::validLiveVolumeAppearance({}));
    check(aiverse::spectra::ComputeParticles::validLiveVolumeAppearance({{.5f,.2f,1.f,0.f},1.f}));
    check(!aiverse::spectra::ComputeParticles::validLiveVolumeAppearance({{1,1,1,1},2.f}));
    check(!aiverse::spectra::ComputeParticles::validLiveVolumeAppearance({{1,1,1,2.f},1.f}));
    using namespace aiverse::spectra::volume;
    Material authored,composed;
    authored.emberIntensity=2.f;
    LiveFxAppearance optical{{.5f,.25f,1.f,.5f},1.f};
    check(composeLiveVolumeMaterial(authored,optical,composed));
    check(composed.smokeColor.x==authored.smokeColor.x*.5f&&composed.fireColor.y==authored.fireColor.y*.25f);
    check(composed.extinction==authored.extinction*.5f&&composed.emission==authored.emission*.5f&&composed.emberIntensity==1.f);
    check(composed.emissionThreshold==authored.emissionThreshold&&authored.emberIntensity==2.f);
    optical.size=2.f;
    check(!composeLiveVolumeMaterial(authored,optical,composed));
    optical.size=1.f;optical.tint[3]=0.f;
    check(composeLiveVolumeMaterial(authored,optical,composed)&&composed.extinction==0.f&&composed.emission==0.f&&composed.emberIntensity==0.f);
    check(composeLiveVolumeMaterial(authored,{},composed)&&composed.extinction==authored.extinction&&composed.fireColor.x==authored.fireColor.x);
    // Simulate two sources and a recycled physical slot. The stale handle
    // must not tint its new occupant; texels are addressed by physical slot.
    std::vector<render::float4> texels(8,{1,1,1,1});
    const std::vector<SpectraFxGpuParticleHandle> sourceA{{0,1},{1,1},{3,2}};
    const std::vector<SpectraFxGpuParticleHandle> sourceB{{1,2},{2,1}};
    const auto alive=[](auto h){return h.index==1?h.generation==2:h.generation==1;};
    LiveFxAppearance aTint{{.5f,.25f,1.f,.4f},2.f};
    LiveFxAppearance bTint{{1.f,.75f,.5f,.8f},.5f};
    writeSharedLiveSlotAppearance(texels,sourceA,aTint,alive);
    check(texels[0].x==.5f&&texels[1].x==2.f&&texels[2].x==1.f&&texels[6].x==1.f);
    writeSharedLiveSlotAppearance(texels,sourceB,bTint,alive);
    check(texels[0].x==.5f&&texels[2].y==.75f&&texels[3].x==.5f&&texels[4].z==.5f&&texels[6].x==1.f);
    LiveGpuFxAppearanceState gpuA,gpuB;
    gpuA.activate();gpuB.activate();
    const auto pub=gpuA.publication();
    check(pub&&gpuB.publication()!=pub);
    LiveFxAppearance overrideValue{{.5f,.25f,1.f,.4f},2.f};
    check(gpuA.publish(pub,1,overrideValue));
    check(!gpuA.publish(pub,1,{}));
    check(!gpuB.publish(pub,1,overrideValue));
    check(gpuB.value()==LiveFxAppearance{});
    using Renderer=SpectraFxGpuBillboardRenderer;
    Renderer::Appearance base,draw;
    base.radius=3.f;base.color={2,4,8};
    check(Renderer::composeLiveBillboard(base,gpuA.value(),draw));
    check(draw.radius==6.f&&draw.color.x==1.f&&draw.color.y==1.f&&draw.color.z==8.f);
    check(base.radius==3.f&&base.color.x==2.f);
    base.radius=800.f;
    check(!Renderer::composeLiveBillboard(base,overrideValue,draw));
    base.radius=3.f;base.shape=Renderer::Shape::HexCrystal;
    check(!Renderer::composeLiveBillboard(base,overrideValue,draw));
    check(gpuA.publish(pub,2,{}));
    check(gpuA.value()==LiveFxAppearance{}&&gpuA.version()==3);
    gpuA.reset();check(!gpuA.publish(pub,3,overrideValue));
    gpuA.activate();check(gpuA.publication()!=pub&&gpuA.version()==1);
    const std::string raw=R"({"publication":"12","version":"4","tint":[1,0.5,0.2,0.4],"size":2})";
    auto candidate=parseEffectCandidate(std::span<const uint8_t>(reinterpret_cast<const uint8_t*>(raw.data()),raw.size()));
    check(candidate&&candidate->publication==12&&candidate->version==4&&candidate->appearance.size==2);
    const std::string bad=R"({"publication":"12","version":"4","tint":[1,2,0,1],"size":2})";
    check(!parseEffectCandidate(std::span<const uint8_t>(reinterpret_cast<const uint8_t*>(bad.data()),bad.size())));

    ParticleSystem ps;
    check(ps.init(nullptr));
    EffectDef def;EmitterDef emitter;
    emitter.burst=8;emitter.life={2,2};emitter.blend=FxBlend::Alpha;
    def.emitters.push_back(emitter);
    const auto id=ps.define("livepatch_test",def);
    check(id>=0);
    const auto handle=ps.play(id,{0,0,0});
    check(handle.valid());ps.update(0.016f);
    const auto old=ps.liveAppearanceTarget(id);
    check(old&&old->particles>0&&old->appearance==LiveFxAppearance{});
    const auto list=ps.liveAppearanceTargets();
    check(list.size()==1&&list[0].effect==id&&list[0].particles==old->particles);
    std::vector<FxParticleInfo> before,after;
    ps.snapshot(before);
    const auto serial=ps.telemetryUpdateSerial();
    check(ps.publishLiveAppearance(id,old->publication,old->version,candidate->appearance));
    auto current=ps.liveAppearanceTarget(id);
    check(current&&current->version==old->version+1&&current->appearance==candidate->appearance);
    check(!ps.publishLiveAppearance(id,old->publication,old->version,old->appearance));
    ps.snapshot(after);
    check(before.size()==after.size()&&ps.alive(handle)&&ps.telemetryUpdateSerial()==serial);
    for(size_t i=0;i<before.size();++i)check(sameParticle(before[i],after[i]));
    check(ps.publishLiveAppearance(id,old->publication,current->version,old->appearance));
    current=ps.liveAppearanceTarget(id);
    check(current&&current->appearance==old->appearance&&current->version==old->version+2);
    ps.clear();
    current=ps.liveAppearanceTarget(id);
    check(current&&current->publication!=old->publication&&current->appearance==LiveFxAppearance{});
    check(!ps.publishLiveAppearance(id,old->publication,old->version+2,candidate->appearance));
    def.emitters[0].trail.enabled=true;
    check(ps.define("livepatch_test",def)==id&&!ps.liveAppearanceTarget(id));
    std::cout<<"LivePatch effect owner checks passed\n";
}
