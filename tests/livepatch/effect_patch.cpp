#include "engine/livepatch/EffectPatch.h"
#include "engine/fx/ParticleSystem.h"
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
