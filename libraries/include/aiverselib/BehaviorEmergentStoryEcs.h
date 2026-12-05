#pragma once
#include <aiverselib/BehaviorEmergentStory.h>
#include <aiverselib/BehaviorOwnerEvents.h>
#include <aiverselib/BehaviorMemoryEcs.h>
#include <aiverselib/BehaviorEcs.h>

namespace aiverse::lib {
struct AiEmergentStoryComponent {
    AiOwnerEventCursor cursor;
    AiStoryHistory history;
    AiStoryOpportunity proposal;
    std::uint64_t observedRevision{},historyRevision{};
    std::uint32_t tick{};
    bool sampled{};
};
inline bool validAiEmergentStory(const AiEmergentStoryComponent& c){
    const auto& p=c.proposal;
    if(!validAiStoryHistory(c.history)||(!c.cursor.initialized&&c.cursor.tick)||
        static_cast<unsigned>(p.status)>static_cast<unsigned>(AiStoryStatus::Chosen)||
        static_cast<unsigned>(p.target)>static_cast<unsigned>(AiStoryTarget::Quest)||
        p.work>2000000||p.score< -1003000||p.score>1003000||
        c.historyRevision>c.history.revision)return false;
    if(!c.sampled&&(c.observedRevision||c.historyRevision||c.tick||p.status!=AiStoryStatus::Invalid||p.work))return false;
    if(p.status==AiStoryStatus::Chosen)
        return p.rule&&p.event&&p.event<=c.history.lastEvent&&p.subject&&p.targetId&&p.targetId<=INT64_MAX;
    return !p.rule&&!p.event&&!p.subject&&!p.object&&!p.targetId&&!p.score;
}
inline void io(Archive& a,AiEmergentStoryComponent& c){
    if(a.writing()&&!validAiEmergentStory(c)){a.fail();return;}
    auto& h=c.history;auto& p=c.proposal;
    a(c.cursor,h.revision,h.lastEvent,h.lastTick);
    std::uint32_t n=static_cast<std::uint32_t>(h.events.size());a(n);
    if(!a.ok()||n>aiStoryEventLimit){a.fail();return;}
    if(!a.writing())h.events.resize(n);
    for(auto& e:h.events)a(e.id,e.subject,e.object,e.tick,e.kind,e.intensity);
    n=static_cast<std::uint32_t>(h.attempts.size());a(n);
    if(!a.ok()||n>aiStoryRuleLimit){a.fail();return;}
    if(!a.writing())h.attempts.resize(n);
    for(auto& v:h.attempts)a(v.rule,v.tick,v.event);
    a(p.status,p.rule,p.work,p.event,p.subject,p.object,p.targetId,p.target,p.score,
        c.observedRevision,c.historyRevision,c.tick,c.sampled);
    if(!a.ok()||!validAiEmergentStory(c))a.fail();
}
inline void registerAiEmergentStoryComponent(Simulation& sim){
    sim.registerPersistentComponent<AiEmergentStoryComponent>("ai.story.opportunity",1);
}
// Reuse the canonical owner event cursor, stage cursor/history together.
// Project validates the real SimEvent; semantic maps the authorized row to
// stable historical IDs and normalized intensity. Both callbacks read-only.
// Overflow leaves cursor/history unchanged; owner must choose bounded input.
template<class Project,class Semantic>
AiOwnerEventStatus collectAiStoryEvents(Simulation& sim,Entity director,std::size_t sourceBudget,
    Project project,Semantic semantic){
    auto& w=sim.world();const World& read=w;
    const auto* c=read.tryGetConst<AiEmergentStoryComponent>(director);
    if(!c||!validAiEmergentStory(*c))return AiOwnerEventStatus::Invalid;
    auto staged=*c;
    const auto batch=consumeAiOwnerEvents(sim,staged.cursor,sourceBudget,project);
    if(batch.status!=AiOwnerEventStatus::Complete)return batch.status;
    std::vector<AiStoryEvent> events;
    for(const auto& row:batch.rows){
        auto e=semantic(read,row);
        if(!e)continue;
        if(events.size()==aiStoryEventLimit)return AiOwnerEventStatus::BudgetExceeded;
        e->id=(std::uint64_t(row.tick)<<32)+row.ordinal+1;
        e->tick=row.tick;events.push_back(*e);
    }
    if(!appendAiStoryEvents(staged.history,staged.history.revision,events,sim.tick()))
        return AiOwnerEventStatus::Invalid;
    auto* out=w.tryGet<AiEmergentStoryComponent>(director);
    if(!out)return AiOwnerEventStatus::Invalid;
    *out=std::move(staged);return AiOwnerEventStatus::Complete;
}
// Called by the existing decision owner after shared grant admission.
template<class Admit>
AiStoryStatus evaluateAiStory(Simulation& sim,Entity director,std::uint64_t revision,
    std::span<const AiStoryRule> rules,std::uint32_t budget,Admit admit){
    auto& w=sim.world();const World& read=w;
    const auto* c=read.tryGetConst<AiEmergentStoryComponent>(director);
    const auto* p=read.tryGetConst<AiBudgetParticipant>(director);
    if(!c||!validAiEmergentStory(*c)||!p||p->revision!=revision||p->sampleTick!=sim.tick()||
        !budget||budget>131072||rules.size()>aiStoryRuleLimit)return AiStoryStatus::Invalid;
    if(!read.resourceConst<AiSharedBudget>()||!consumeAiChannel(w,director,sim.tick(),AiChannel::Story,budget))
        return AiStoryStatus::BudgetExceeded;
    const auto* memory=read.tryGetConst<AiMemoryComponent>(director);
    const auto historyRevision=c->history.revision;
    const auto result=chooseAiStory(c->history,rules,memory?&memory->memory:nullptr,sim.tick(),
        budget,[&](const auto& r,const auto& e){return admit(read,director,r,e);});
    auto* out=w.tryGet<AiEmergentStoryComponent>(director);
    if(!out)return AiStoryStatus::Invalid;
    out->proposal=result;out->observedRevision=revision;out->historyRevision=historyRevision;
    out->tick=sim.tick();out->sampled=true;return result.status;
}
// Existing command gate and owner callback; no new quest or scene runtime.
// Commit must revalidate current owner conditions and authorization and must
// not throw. Attempt ledger consumes the anchor before external owner call.
template<class Commit>
AiChannelAdmission dispatchAiStory(Simulation& sim,Entity director,Commit commit){
    auto& w=sim.world();const World& read=w;const auto tick=sim.tick();
    const auto* c=read.tryGetConst<AiEmergentStoryComponent>(director);
    const auto* p=read.tryGetConst<AiBudgetParticipant>(director);
    if(!c||!p||!validAiEmergentStory(*c)||!c->sampled||c->tick!=tick||
        c->observedRevision!=p->revision||c->historyRevision!=c->history.revision||
        c->proposal.status!=AiStoryStatus::Chosen||
        !evaluatedAiChannel(read,director,tick,AiChannel::Story))return AiChannelAdmission::Stale;
    const auto proposal=c->proposal;const auto revision=p->revision;
    auto staged=c->history;
    if(!noteAiStoryAttempt(staged,c->historyRevision,proposal,tick))return AiChannelAdmission::Stale;
    auto* out=w.tryGet<AiEmergentStoryComponent>(director);
    auto* gate=w.tryGet<AiDispatchComponent>(director);
    if(!out||!gate)return AiChannelAdmission::Stale;
    return admitAiChannelProposal(gate->stamp,{AiChannel::Story,proposal.rule,{tick,revision}},
        {tick,revision},[&](AiChannel,std::uint64_t){
            out->history=std::move(staged);
            return commit(director,proposal);
        });
}
} // namespace aiverse::lib
