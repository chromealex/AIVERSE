#pragma once
#include <aiverselib/BehaviorAdaptiveEcs.h>
#include <aiverselib/BehaviorEcs.h>
#include <aiverselib/BehaviorEnvironmentEcs.h>
#include <aiverselib/BehaviorSocialEcs.h>

namespace aiverse::lib {

// Query channels publish context, not executable action IDs. A host uses
// the result only when its evaluation is from this tick and observation
// revision. This prevents a skipped or refused query becoming a safe cell.
inline const AiEnvironmentResultComponent* currentAiEnvironment(
    const Simulation& sim,Entity actor) {
    const auto& w=sim.world();
    if (!evaluatedAiChannel(w,actor,sim.tick(),AiChannel::Environment)) return nullptr;
    const auto* out=w.tryGetConst<AiEnvironmentResultComponent>(actor);
    return out && out->tick==sim.tick() && out->status==AiQueryStatus::Complete?out:nullptr;
}
inline const AiInfluenceResultComponent* currentAiInfluence(
    const Simulation& sim,Entity actor) {
    const auto& w=sim.world();
    if (!evaluatedAiChannel(w,actor,sim.tick(),AiChannel::Influence)) return nullptr;
    const auto* out=w.tryGetConst<AiInfluenceResultComponent>(actor);
    return out && out->tick==sim.tick() && out->status==AiQueryStatus::Complete?out:nullptr;
}

// Single action stamp for all channels, including planner dispatch.
// The host chooses the channel in its canonical action arbitration stage;
// this API never interprets offer IDs as action IDs in another channel.
// Commit must revalidate live targets, ownership and permissions atomically,
// and must not throw. It must not bypass existing command owners.
template<class Commit>
AiDispatchStatus dispatchAiDecision(Simulation& sim,Entity actor,AiChannel channel,Commit commit) {
    if (channel==AiChannel::Planning)
        return dispatchAiIntent(sim,actor,[&](Entity e,std::uint32_t action) {
            return commit(e,channel,std::uint64_t(action));
        });
    auto& w=sim.world();
    const World& read=w;
    const auto tick=sim.tick();
    if (!evaluatedAiChannel(read,actor,tick,channel)) return AiDispatchStatus::Stale;
    const auto* participant=read.tryGetConst<AiBudgetParticipant>(actor);
    if (!participant) return AiDispatchStatus::Stale;
    std::uint64_t action=0;
    switch (channel) {
    case AiChannel::Director: {
        const auto* input=read.tryGetConst<AiDirectorInputComponent>(actor);
        const auto* out=read.tryGetConst<AiDirectorIntentComponent>(actor);
        if (input && input->ready && input->tick==tick && out &&
            out->tick==tick && out->accepted &&
            static_cast<std::uint8_t>(out->decision.cue)<=2)
            action=static_cast<std::uint8_t>(out->decision.cue);
        break;
    }
    case AiChannel::Learned: {
        const auto* input=read.tryGetConst<AiLearnedInputComponent>(actor);
        const auto* out=read.tryGetConst<AiLearnedIntentComponent>(actor);
        if (!input || !input->ready || input->tick!=tick || !out ||
            out->tick!=tick || !out->accepted) break;
        const auto* model=read.tryGetConst<AiFrozenPolicyComponent>(input->model);
        if (!model || !validFrozenPolicy(model->policy)) break;
        if(const auto* online=read.tryGetConst<AiOnlineLearningComponent>(actor);
            online&&(online->model!=input->model||!validAiOnlineLearning(online->learning)||online->learning.pending.active))break;
        for (std::size_t i=0;i<model->policy.actions.size();++i)
            if (model->policy.actions[i].id==out->action &&
                (input->eligibleMask&(std::uint32_t{1}<<i))) action=out->action;
        break;
    }
    case AiChannel::Social: {
        const auto* person=read.tryGetConst<society::Person>(actor);
        const auto* query=read.tryGetConst<AiSocialQueryComponent>(actor);
        const auto* out=read.tryGetConst<AiSocialIntentComponent>(actor);
        if (person && person->enabled && society::valid(*person) && person->sampledTick==tick &&
            query && query->definition && out && out->tick==tick && out->accepted) action=out->action;
        break;
    }
    case AiChannel::Negotiation: {
        const auto* query=read.tryGetConst<AiNegotiationQueryComponent>(actor);
        const auto* out=read.tryGetConst<AiNegotiationIntentComponent>(actor);
        if (query && query->definition && out && out->tick==tick && out->choice.valid)
            action=out->choice.offer;
        break;
    }
    default:return AiDispatchStatus::Stale;
    }
    if (!action) return AiDispatchStatus::Stale;
    const auto revision=participant->revision;
    auto* gate=w.tryGet<AiDispatchComponent>(actor);
    if (!gate) return AiDispatchStatus::Stale;
    return admitAiChannelProposal(gate->stamp,{channel,action,{tick,revision}},{tick,revision},
        [&](AiChannel kind,std::uint64_t id){return commit(actor,kind,id);});
}

// Invoke only after actual accepted Learned-channel command receipt. A consumed
// dispatch stamp alone does not establish acceptance; the owner verifier must.
template<class Verify>
bool recordAiLearningTrial(Simulation& sim,Entity actor,std::uint64_t learningRevision,
    std::uint64_t receiptRevision,std::uint32_t action,Verify verify){
    auto& w=sim.world();const World& read=w;const auto tick=sim.tick();
    const auto* c=read.tryGetConst<AiOnlineLearningComponent>(actor);
    const auto* p=read.tryGetConst<AiBudgetParticipant>(actor);
    const auto* input=read.tryGetConst<AiLearnedInputComponent>(actor);
    const auto* intent=read.tryGetConst<AiLearnedIntentComponent>(actor);
    const auto* stamp=read.tryGetConst<AiDispatchComponent>(actor);
    if(!c||!p||!input||!intent||!stamp||!action||!input->ready||input->tick!=tick||
        c->model!=input->model||!intent->accepted||intent->tick!=tick||intent->action!=action||
        p->revision!=receiptRevision||!stamp->stamp.consumed||stamp->stamp.tick!=tick||
        stamp->stamp.revision!=receiptRevision||!evaluatedAiChannel(read,actor,tick,AiChannel::Learned))return false;
    const auto* model=read.tryGetConst<AiFrozenPolicyComponent>(c->model);
    if(!model||!validFrozenPolicy(model->policy))return false;
    const auto& actions=model->policy.actions;
    const auto it=std::lower_bound(actions.begin(),actions.end(),action,[](const auto& a,auto id){return a.id<id;});
    if(it==actions.end()||it->id!=action||
        !(input->eligibleMask&(std::uint32_t{1}<<static_cast<unsigned>(it-actions.begin())))||
        !verify(read,actor,tick,receiptRevision,action,input->features))return false;
    auto staged=c->learning;
    if(!beginAiLearningTrial(staged,learningRevision,receiptRevision,tick,action,input->features))return false;
    auto* out=w.tryGet<AiOnlineLearningComponent>(actor);
    if(!out)return false;
    out->learning=std::move(staged);return true;
}
} // namespace aiverse::lib
