#pragma once
#include <aiverselib/BehaviorIntelligence.h>
#include <aiverselib/BehaviorBudgetEcs.h>
#include <aiverselib/world/SocietyEcs.h>

namespace aiverse::lib {
struct AiIntelligenceComponent {
    AiIntelState state;
    AiIntelAssessment assessment;
    std::uint64_t claim{},observedRevision{},evidenceRevision{};
    std::uint32_t tick{};
    std::uint8_t topic{};
    bool sampled{};
};
inline bool validAiIntelligence(const AiIntelligenceComponent& c){
    const auto& a=c.assessment;
    if(!validAiIntel(c.state)||static_cast<unsigned>(a.status)>4||a.supports>1000||a.contradicts>1000||
        std::uint32_t(a.supports)+a.contradicts+a.unknown!=1000||
        a.independentRoots>aiIntelLimit||a.work>aiIntelLimit+1||
        c.evidenceRevision>c.state.revision||c.topic>=64)return false;
    if(!c.sampled)return !c.claim&&!c.observedRevision&&!c.evidenceRevision&&!c.tick&&!c.topic&&
        a.status==AiIntelStatus::Invalid&&!a.work&&!a.independentRoots&&!a.supports&&!a.contradicts;
    return c.claim&&a.status!=AiIntelStatus::Invalid;
}
inline void io(Archive& ar,AiIntelligenceComponent& c){
    if(ar.writing()&&!validAiIntelligence(c)){ar.fail();return;}
    auto& s=c.state;auto& cfg=s.config;auto& a=c.assessment;
    ar(cfg.capacity,cfg.decayPerInterval,cfg.unknownWeight,cfg.decayInterval,s.revision,s.lastReceipt,s.lastTick);
    std::uint32_t n=static_cast<std::uint32_t>(s.evidence.size());ar(n);
    if(!ar.ok()||n>aiIntelLimit||n>cfg.capacity){ar.fail();return;}
    if(!ar.writing())s.evidence.resize(n);
    for(auto& e:s.evidence)ar(e.receipt,e.claim,e.root,e.source,e.observedTick,e.receivedTick,e.confidence,e.credibility,e.topic,e.polarity);
    ar(a.status,a.supports,a.contradicts,a.unknown,a.independentRoots,a.work,
        c.claim,c.observedRevision,c.evidenceRevision,c.tick,c.topic,c.sampled);
    if(!ar.ok()||!validAiIntelligence(c))ar.fail();
}
inline void registerAiIntelligenceComponent(Simulation& sim){
    sim.registerPersistentComponent<AiIntelligenceComponent>("ai.intelligence.evidence",1);
}
// Owner authorizes actual fictional observation/report, its original root,
// topic, credibility and permission. Evidence is not a new perception scan.
template<class Verify>
AiIntelIntake recordAiIntelligence(Simulation& sim,Entity observer,std::uint64_t revision,
    AiIntelEvidence evidence,Verify verify){
    auto& w=sim.world();const World& read=w;
    const auto* c=read.tryGetConst<AiIntelligenceComponent>(observer);
    evidence.receivedTick=sim.tick();
    if(!c||!validAiIntelligence(*c)||!verify(read,observer,evidence))return AiIntelIntake::Invalid;
    auto staged=c->state;
    const auto status=recordAiIntel(staged,revision,evidence,sim.tick());
    if(status==AiIntelIntake::Invalid)return status;
    auto* out=w.tryGet<AiIntelligenceComponent>(observer);
    if(!out)return AiIntelIntake::Invalid;
    out->state=std::move(staged);return status;
}
template<class Authorize>
bool evaluateAiIntelligence(Simulation& sim,Entity observer,std::uint64_t revision,
    std::uint64_t claim,std::uint8_t topic,std::uint16_t threshold,std::uint32_t budget,Authorize authorize){
    auto& w=sim.world();const World& read=w;const auto tick=sim.tick();
    const auto* c=read.tryGetConst<AiIntelligenceComponent>(observer);
    const auto* p=read.tryGetConst<AiBudgetParticipant>(observer);
    const auto* person=read.tryGetConst<society::Person>(observer);
    if(!c||!validAiIntelligence(*c)||!p||p->revision!=revision||p->sampleTick!=tick||
        !person||!person->enabled||!society::valid(*person)||person->sampledTick!=tick||
        !claim||topic>=64||threshold<501||threshold>1000||
        !(person->knowledge&(std::uint64_t{1}<<topic))||budget<c->state.evidence.size()+1||budget>131072||
        !read.resourceConst<AiSharedBudget>()||!consumeAiChannel(w,observer,tick,AiChannel::Intelligence,budget))return false;
    if(!authorize(read,observer,claim,topic))return false;
    const auto a=assessAiIntel(c->state,claim,topic,person->knowledge,tick,threshold);
    if(a.status==AiIntelStatus::Invalid)return false;
    const auto evidenceRevision=c->state.revision;
    auto* out=w.tryGet<AiIntelligenceComponent>(observer);
    if(!out)return false;
    out->assessment=a;out->claim=claim;out->topic=topic;out->observedRevision=revision;
    out->evidenceRevision=evidenceRevision;out->tick=tick;out->sampled=true;return true;
}
inline const AiIntelligenceComponent* currentAiIntelligence(const Simulation& sim,Entity observer){
    const auto& w=sim.world();const auto* c=w.tryGetConst<AiIntelligenceComponent>(observer);
    const auto* p=w.tryGetConst<AiBudgetParticipant>(observer);
    const auto* person=w.tryGetConst<society::Person>(observer);
    if(!c||!p||!person||!person->enabled||!society::valid(*person)||person->sampledTick!=sim.tick()||
        !validAiIntelligence(*c)||!c->sampled||c->tick!=sim.tick()||c->observedRevision!=p->revision||
        c->evidenceRevision!=c->state.revision||!(person->knowledge&(std::uint64_t{1}<<c->topic))||
        !evaluatedAiChannel(w,observer,sim.tick(),AiChannel::Intelligence))return nullptr;
    return c;
}
} // namespace aiverse::lib
