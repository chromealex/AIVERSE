#pragma once
#include <aiverselib/BehaviorLearning.h>
#include "engine/sim/Simulation.h"

namespace aiverse::lib {
struct AiOnlineLearningComponent {Entity model{kNullEntity};AiOnlineLearning learning;};
inline void io(Archive& a,AiOnlineLearningComponent& c){
    auto& s=c.learning;auto& p=s.pending;auto& cfg=s.config;
    if(a.writing()&&(!c.model.valid()||!validAiOnlineLearning(s))){a.fail();return;}
    a(c.model,cfg.capacity,cfg.alphaPermille,cfg.explorationBonus,cfg.timeoutTicks,s.revision,s.lastReceipt,
        p.receipt,p.acceptedTick,p.context,p.action,p.active);
    std::uint32_t n=static_cast<std::uint32_t>(s.values.size());a(n);
    if(!a.ok()||n>aiOnlineLearningLimit||n>cfg.capacity){a.fail();return;}
    if(!a.writing())s.values.resize(n);
    for(auto& v:s.values)a(v.context,v.action,v.visits,v.rewardMilli,v.lastReceipt);
    if(!a.ok()||!c.model.valid()||!validAiOnlineLearning(s))a.fail();
}
inline void registerAiOnlineLearningComponent(Simulation& sim){
    sim.registerPersistentComponent<AiOnlineLearningComponent>("ai.learned.experience",1);
}
// Lifecycle outcome verifier is an authoritative read-only callback.
// The existing command receipt owner owns action success, not this learner.
template<class Verify>
bool recordAiLearningOutcome(Simulation& sim,Entity actor,std::uint64_t revision,
    std::uint64_t receipt,std::int32_t reward,Verify verify){
    auto& w=sim.world();const World& read=w;
    const auto* c=read.tryGetConst<AiOnlineLearningComponent>(actor);
    if(!c||!c->learning.pending.active||c->learning.pending.receipt!=receipt||
        !verify(read,actor,sim.tick(),c->learning.pending,reward))return false;
    auto staged=c->learning;
    if(!finishAiLearningTrial(staged,revision,receipt,sim.tick(),reward))return false;
    auto* out=w.tryGet<AiOnlineLearningComponent>(actor);
    if(!out)return false;
    out->learning=std::move(staged);return true;
}
inline bool expireAiLearningTrial(Simulation& sim,Entity actor){
    auto& w=sim.world();const World& read=w;
    const auto* c=read.tryGetConst<AiOnlineLearningComponent>(actor);
    if(!c)return false;
    auto staged=c->learning;
    if(!expireAiLearningTrial(staged,staged.revision,sim.tick()))return false;
    auto* out=w.tryGet<AiOnlineLearningComponent>(actor);
    if(!out)return false;
    out->learning=std::move(staged);return true;
}
} // namespace aiverse::lib
