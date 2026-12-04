#pragma once
#include <aiverselib/BehaviorDialogue.h>
#include <aiverselib/BehaviorPersonalityEcs.h>
#include <aiverselib/BehaviorEcs.h>
#include <aiverselib/world/SocietyEcs.h>

namespace aiverse::lib {
// The narrative owner owns conversation/turn identity, conditions and effects.
// Stored output is a proposal only, not a second dialogue session.
struct AiDialogueComponent {
    Entity listener{kNullEntity};
    std::uint32_t tick{};
    std::uint64_t revision{},conversation{},turn{};
    AiDialogueChoice result;
    bool sampled{};
};
inline bool validAiDialogue(const AiDialogueComponent& c){
    const auto& d=c.result;
    if(static_cast<unsigned>(d.status)>static_cast<unsigned>(AiDialogueStatus::Chosen)||
        d.work>131072||d.choice>INT64_MAX||d.score< -1020000||d.score>1020000)return false;
    if(!c.sampled)return !c.listener.valid()&&!c.tick&&!c.revision&&!c.conversation&&!c.turn&&
        d.status==AiDialogueStatus::Invalid&&!d.choice&&!d.disclosedTopics&&!d.score&&!d.work;
    if(!c.listener.valid()||!c.conversation||!c.turn)return false;
    return d.status==AiDialogueStatus::Chosen?d.choice!=0:(!d.choice&&!d.disclosedTopics&&!d.score);
}
inline void io(Archive& a,AiDialogueComponent& c){
    auto& d=c.result;
    a(c.listener,c.tick,c.revision,c.conversation,c.turn,c.sampled,d.status,d.choice,d.disclosedTopics,d.score,d.work);
    if(!a.ok()||!validAiDialogue(c))a.fail();
}
inline void registerAiDialogueComponent(Simulation& sim){
    sim.registerPersistentComponent<AiDialogueComponent>("ai.dialogue.proposal",1);
}
// Owner supplies the current authorized conversation snapshot, not global
// narrative facts. SOCIETY's fresh speaker knowledge overrides caller masks.
// The trusted predicate verifies listener identity, relationship sampling,
// disclosure permission and options against the narrative owner.
template<class Authorize>
AiDialogueStatus evaluateAiDialogue(Simulation& sim,Entity speaker,Entity listener,
    std::uint64_t revision,AiDialogueContext context,std::span<const AiDialogueOption> options,
    std::uint32_t budget,Authorize authorize){
    auto& w=sim.world();const World& read=w;const auto tick=sim.tick();
    const auto* p=read.tryGetConst<AiBudgetParticipant>(speaker);
    const auto* person=read.tryGetConst<society::Person>(speaker);
    if(speaker==listener||!read.alive(listener)||!read.tryGetConst<AiDialogueComponent>(speaker)||
        !p||p->sampleTick!=tick||p->revision!=revision||!person||!person->enabled||
        !society::valid(*person)||person->sampledTick!=tick||!validAiDialogueContext(context)||
        !budget||budget>131072||options.size()>aiDialogueLimit)return AiDialogueStatus::Invalid;
    if(!read.resourceConst<AiSharedBudget>()||!consumeAiChannel(w,speaker,tick,AiChannel::Dialogue,budget))
        return AiDialogueStatus::BudgetExceeded;
    context.knownTopics=person->knowledge;
    AiDialogueChoice result;
    if(authorize(read,speaker,listener,revision,context,options)){
        const auto* personality=read.tryGetConst<AiPersonalityComponent>(speaker);
        const auto* memory=read.tryGetConst<AiMemoryComponent>(speaker);
        result=chooseAiDialogue(context,personality?&personality->personality:nullptr,
            memory?&memory->memory:nullptr,options,tick,budget);
    }
    auto* out=w.tryGet<AiDialogueComponent>(speaker);
    if(!out)return AiDialogueStatus::Invalid;
    *out={listener,tick,revision,context.conversation,context.turn,result,true};
    return result.status;
}
// Use the existing per-actor command stamp, never a parallel action gate.
// Commit is the trusted narrative command owner: it MUST revalidate the
// current scene turn, listener, disclosure and legal choice before enqueueing.
// Accepted means the owner admitted the command, not that a line was spoken.
template<class Commit>
AiChannelAdmission dispatchAiDialogue(Simulation& sim,Entity speaker,Entity listener,
    std::uint64_t conversation,std::uint64_t turn,Commit commit){
    auto& w=sim.world();const World& read=w;const auto tick=sim.tick();
    const auto* c=read.tryGetConst<AiDialogueComponent>(speaker);
    const auto* p=read.tryGetConst<AiBudgetParticipant>(speaker);
    const auto* person=read.tryGetConst<society::Person>(speaker);
    if(!c||!p||!person||!person->enabled||!society::valid(*person)||person->sampledTick!=tick||
        !validAiDialogue(*c)||!c->sampled||c->tick!=tick||c->revision!=p->revision||
        c->listener!=listener||!read.alive(listener)||c->conversation!=conversation||c->turn!=turn||
        c->result.status!=AiDialogueStatus::Chosen||(c->result.disclosedTopics&~person->knowledge)||
        !evaluatedAiChannel(read,speaker,tick,AiChannel::Dialogue))return AiChannelAdmission::Stale;
    const auto snapshot=*c;
    auto* gate=w.tryGet<AiDispatchComponent>(speaker);
    if(!gate)return AiChannelAdmission::Stale;
    return admitAiChannelProposal(gate->stamp,{AiChannel::Dialogue,snapshot.result.choice,{tick,snapshot.revision}},
        {tick,snapshot.revision},[&](AiChannel,std::uint64_t){
            return commit(speaker,listener,snapshot);
        });
}
} // namespace aiverse::lib
