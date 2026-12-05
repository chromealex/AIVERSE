#pragma once
#include "CommunityEvolution.h"
#include <aiverselib/BehaviorCreativityEcs.h>
#include <aiverselib/BehaviorGameOrders.h>

namespace ai_gather_demo {
inline constexpr std::uint32_t communityCreativeDefinition=4,communityCreativeCredits=2048;
inline constexpr std::uint64_t communityCreativeContext=1;
inline AiFacts communityNodeFact(std::uint32_t key){return key>=1&&key<=2?AiFacts{1}<<key:0;}
inline AiCreativityConfig communityCreativeConfig(){
    AiCreativityConfig c;c.stateBudget=32;c.workPerSearch=128;c.variants=2;
    c.costWeight=100;c.noveltyWeight=100;return c;
}
// Immutable authored vocabulary: action 1/2 selects node 1/2. Neither
// planner effect mutates world resources; only the real deposit completes it.
inline bool validCommunityCreativeDefinition(const AiPlanningDefinition& d){
    if(d.id!=communityCreativeDefinition||d.kind!=AiPlannerKind::Goap||d.actions.size()!=2||
       !validAiDefinition(d))return false;
    for(std::uint32_t i=1;i<=2;++i){
        const auto& a=d.actions[i-1];
        if(a.id!=i||a.requiresFacts.yes!=communityNodeFact(i)||a.requiresFacts.no!=1||
           a.set!=1||a.clear!=0)return false;
    }
    return true;
}
struct CommunityCreativeTrip {
    std::uint64_t model{},revision{};
    Entity target{kNullEntity};
    std::uint32_t action{},acceptedTick{};
    bool active{};
};
inline bool validCommunityCreativeTrip(const CommunityCreativeTrip& t){
    return t.active?t.model&&t.revision&&t.target.valid()&&t.action>=1&&t.action<=2:
        !t.model&&!t.revision&&!t.target.valid()&&!t.action&&!t.acceptedTick;
}
inline void io(Archive& ar,CommunityCreativeTrip& t){
    ar(t.model,t.revision,t.target,t.action,t.acceptedTick,t.active);
    if(!ar.ok()||!validCommunityCreativeTrip(t))ar.fail();
}
template<class Agents,class Slots>
void setupCommunityCreativity(Simulation& sim,const Agents& agents,const Slots& slots,const AiPlanningDefinition& d){
    if(slots.size()!=2||!validCommunityCreativeDefinition(d))
        throw std::invalid_argument("Community creativity requires two authored nodes");
    registerAiCreativityComponent(sim);
    sim.registerPersistentComponent<CommunityCreativeTrip>("demo.ai.community.creative-trip",1);
    auto& w=sim.world();
    const auto model=aiDefinitionHash(std::span<const AiPlanningDefinition>(&d,1));
    for(const auto& a:agents)if(a.definition==d.id){
        w.add<AiCreativityComponent>(a.actor);
        w.add<CommunityCreativeTrip>(a.actor);
    }
    sim.addPersistentLoadValidator("demo.ai.community.creativity",[agents,slots,model](const World& read,std::string& reason){
        for(const auto& a:agents)if(a.definition==communityCreativeDefinition&&read.alive(a.actor)){
            const auto* c=read.tryGetConst<AiCreativityComponent>(a.actor);
            const auto* t=read.tryGetConst<CommunityCreativeTrip>(a.actor);
            const auto* p=read.tryGetConst<GatherProgress>(a.actor);
            if(!c||!t||!p||!validAiCreativityComponent(*c)||!validCommunityCreativeTrip(*t)||
               (c->sampled&&(c->model!=model||c->context!=communityCreativeContext))||
               (t->active&&(!p->inFlight||t->model!=model||p->key!=t->action||p->object!=t->target||
                  p->revision!=t->revision||slots[t->action-1].object!=t->target))){
                reason="Community creativity binding invalid";return false;
            }
            for(const auto& row:c->history.rows)
                if(row.model!=model||row.context!=communityCreativeContext||row.actions.size()!=1||
                   row.actions.front()<1||row.actions.front()>2){
                    reason="Community creativity history invalid";return false;
                }
        }
        return true;
    });
}
inline void evaluateCommunityCreativity(g::GameCore& game,Simulation& sim,Entity base,Entity actor,
    const AiPlanningDefinition& definition){
    const World& w=sim.world();
    const auto* p=w.tryGetConst<GatherProgress>(actor);
    const auto* input=w.tryGetConst<AiPlanningInputComponent>(actor);
    if(!p||!input||p->candidateTick!=sim.tick()||p->inFlight||
       input->definition!=definition.id||!communityMayWork(w,base,actor,sim.tick()))return;
    (void)evaluateAiCreativity(sim,actor,input->revision,communityCreativeContext,definition,
        communityCreativeConfig(),communityCreativeCredits,
        [&](const World& snapshot,Entity who,const AiPlanningInputComponent& in,const AiPlanningDefinition& d,std::uint64_t ctx){
            return who==actor&&ctx==communityCreativeContext&&validCommunityCreativeDefinition(d)&&
                in.goal.yes==1&&!in.goal.no&&!(in.facts&~AiFacts{6})&&in.facts&&
                communityWorker(game,sim,base,who)&&communityMayWork(snapshot,base,who,sim.tick());
        });
}
// The ordinary planner has already consumed its own grant. A current complete
// one-action creative plan may replace that intent, not the command gate.
// On a missing/stale advisory result the ordinary valid planner intent remains.
template<class Slots>
std::optional<std::uint32_t> selectCommunityCreativeAction(Simulation& sim,Entity actor,
    const AiPlanningDefinition& definition,const Slots& slots,std::uint32_t preferred=0){
    auto& w=sim.world();const World& r=w;const auto tick=sim.tick();
    const auto* in=r.tryGetConst<AiPlanningInputComponent>(actor);
    const auto* intent=r.tryGetConst<AiPlanningIntentComponent>(actor);
    const auto* progress=r.tryGetConst<GatherProgress>(actor);
    if(!in||!intent||!progress||in->definition!=definition.id||intent->definition!=definition.id||
       in->sampleTick!=tick||intent->tick!=tick||intent->revision!=in->revision||
       progress->revision!=in->revision||progress->candidateTick!=tick||intent->waiting||
       intent->status!=AiPlanStatus::Found||!evaluatedAiChannel(r,actor,tick,AiChannel::Planning))return {};
    auto action=intent->action;
    const auto model=aiDefinitionHash(std::span<const AiPlanningDefinition>(&definition,1));
    const auto* creative=currentAiCreativity(sim,actor);
    if(creative&&creative->model==model&&creative->context==communityCreativeContext){
        const auto& plan=creative->result.plans.front();
        if(plan.actions.size()==1&&validateAiCreativePlan(in->facts,in->goal,definition.actions,plan)&&
           aiCreativeFirstAction(sim,actor,communityCreativeContext,model)==plan.actions.front()){
            action=plan.actions.front();
        }
    }
    // Recorded strategy is advisory and only chooses a currently generated
    // legal creative plan. It never replaces a scored genome's selection.
    if(preferred&&preferred<=2&&!currentAiEvolutionGenome(sim,actor)&&creative&&
       creative->model==model&&creative->context==communityCreativeContext){
        for(const auto& plan:creative->result.plans)
            if(plan.actions.size()==1&&plan.actions.front()==preferred&&
               validateAiCreativePlan(in->facts,in->goal,definition.actions,plan)&&
               aiFeedback(in->feedback,preferred)==AiActionFeedback::Ready){
                action=preferred;break;
            }
    }
    if(!action||action>2||slots.size()!=2||!(in->facts&communityNodeFact(action))||
       !definition.actions[action-1].requiresFacts.matches(in->facts))return {};
    const auto target=slots[action-1].object;
    if(!r.alive(target))return {};
    auto* out=w.tryGet<AiPlanningIntentComponent>(actor);
    auto* p=w.tryGet<GatherProgress>(actor);
    if(!out||!p)return {};
    out->action=action;out->cost=definition.actions[action-1].cost;
    p->object=target;p->slot=target;p->key=action;
    return action;
}
inline void beginCommunityCreativeTrip(Simulation& sim,Entity actor,const AiGameOrderReceipt& receipt,
    const AiPlanningDefinition& d){
    auto& w=sim.world();const World& r=w;
    const auto* p=r.tryGetConst<GatherProgress>(actor);
    if(!p||receipt.kind!=AiGameOrderKind::Gather||receipt.action<1||receipt.action>2||
       p->key!=receipt.action||p->object!=receipt.target||p->revision!=receipt.revision||
       !verifyAiGameOrderReceipt(r,actor,sim.tick(),receipt))
        throw std::runtime_error("Community creative order receipt invalid");
    auto* t=w.tryGet<CommunityCreativeTrip>(actor);
    if(!t||t->active)throw std::runtime_error("Community creative trip state invalid");
    *t={aiDefinitionHash(std::span<const AiPlanningDefinition>(&d,1)),receipt.revision,
        receipt.target,receipt.action,receipt.tick,true};
}
inline void cancelCommunityCreativeTrip(Simulation& sim,Entity actor){
    if(auto* t=sim.world().tryGet<CommunityCreativeTrip>(actor))*t={};
}
inline void finishCommunityCreativeTrip(g::GameCore& game,Simulation& sim,Entity base,Entity actor,
    std::size_t ordinal,const AiOwnerEventBatch& deposits){
    auto& w=sim.world();const World& r=w;const auto tick=sim.tick();
    const auto* t=r.tryGetConst<CommunityCreativeTrip>(actor);
    const auto* c=r.tryGetConst<AiCreativityComponent>(actor);
    if(!t||!t->active)return;
    const auto trip=*t;
    if(!c||!communityWorker(game,sim,base,actor)||tick<=trip.acceptedTick){
        cancelCommunityCreativeTrip(sim,actor);return;
    }
    const std::array actions{trip.action};
    const auto receipt=(std::uint64_t(tick)+1)*256+ordinal;
    if(!recordAiCreativeCompletion(sim,actor,c->history.revision,receipt,communityCreativeContext,trip.model,actions,
        [&](const World& snapshot,Entity who,std::uint32_t now,std::uint64_t id,std::uint64_t ctx,
            std::uint64_t model,std::span<const std::uint32_t> sequence){
            const auto* p=snapshot.tryGetConst<GatherProgress>(who);
            return who==actor&&id==receipt&&ctx==communityCreativeContext&&model==trip.model&&
                sequence.size()==1&&sequence.front()==trip.action&&p&&p->inFlight&&
                p->revision==trip.revision&&p->key==trip.action&&p->object==trip.target&&
                std::any_of(deposits.rows.begin(),deposits.rows.end(),[&](const auto& row){
                    return row.tick==now&&row.event.kind==1&&row.event.actor==who&&row.event.object==base;
                });
        }))throw std::runtime_error("Community creative completion rejected");
    cancelCommunityCreativeTrip(sim,actor);
}
} // namespace ai_gather_demo
