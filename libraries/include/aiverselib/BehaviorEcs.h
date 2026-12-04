#pragma once
#include <aiverselib/BehaviorPlanning.h>
#include "engine/sim/Simulation.h"
#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace aiverse::lib {

// Opt-in ECS adapter. Facts come from the authoritative observation/gameplay
// owner. This system publishes a proposal; only the command owner can execute.
struct AiPlanningInputComponent {
    std::uint32_t definition{};
    AiFacts facts{};
    AiCondition goal{};
};
struct AiPlanningIntentComponent {
    std::uint32_t tick{}, definition{}, action{};
    AiPlanStatus status{AiPlanStatus::Invalid};
    std::uint64_t cost{};
};
inline void io(Archive& a, AiPlanningInputComponent& c) {
    a(c.definition, c.facts, c.goal.yes, c.goal.no);
    if (!c.definition || !c.goal.valid()) a.fail();
}
inline void io(Archive& a, AiPlanningIntentComponent& c) {
    a(c.tick, c.definition, c.action, c.status, c.cost);
    if (static_cast<std::uint8_t>(c.status)>static_cast<std::uint8_t>(AiPlanStatus::Invalid) ||
        (c.status!=AiPlanStatus::Found && (c.action || c.cost)) ||
        (c.status==AiPlanStatus::Found && (!c.definition || ((c.action==0)!=(c.cost==0)))))
        a.fail();
}
struct AiPlanningDefinition {
    std::uint32_t id{};
    std::vector<AiAction> actions;
    std::size_t stateBudget{256}, workBudget{4096};
};
inline void registerAiPlanningComponents(Simulation& sim) {
    sim.registerPersistentComponent<AiPlanningInputComponent>("ai.planning.input",1);
    sim.registerPersistentComponent<AiPlanningIntentComponent>("ai.planning.intent",1);
}

// Definitions are immutable for the lifetime of a Simulation; the host must
// bind the same versioned definitions to its project/save envelope.
// Reads AiPlanningInputComponent, writes AiPlanningIntentComponent.
// Register after observation refresh and before intent/command validation.
inline void addAiPlanningSystem(Simulation& sim, std::string name,
                                std::vector<AiPlanningDefinition> definitions) {
    if (definitions.empty() || definitions.size()>1024)
        throw std::invalid_argument("invalid AI planning definition count");
    std::sort(definitions.begin(),definitions.end(),[](const auto& a,const auto& b){return a.id<b.id;});
    for (std::size_t i=0;i<definitions.size();++i) {
        const auto& d=definitions[i];
        // An already-satisfied empty goal validates every action and budget
        // without expanding the search frontier.
        if (!d.id || (i && definitions[i-1].id==d.id) ||
            planActions(0,{},d.actions,d.stateBudget,d.workBudget).status!=AiPlanStatus::Found)
            throw std::invalid_argument("invalid AI planning definition");
    }
    sim.addSystem(std::move(name),[definitions=std::move(definitions)](Simulation& current) {
        auto& world=current.world();
        auto* outputs=world.prepareExistingWrite<AiPlanningIntentComponent>();
        if (!outputs) return;
        const World& read=world;
        for (std::size_t i=0;i<outputs->size();++i) {
            const Entity entity=outputs->entityAt(i);
            if (!world.alive(entity)) continue;
            const auto* input=read.tryGetConst<AiPlanningInputComponent>(entity);
            AiPlanningIntentComponent result{};
            result.tick=current.tick();
            if (input) {
                result.definition=input->definition;
                const auto it=std::lower_bound(definitions.begin(),definitions.end(),input->definition,
                    [](const auto& d,std::uint32_t id){return d.id<id;});
                if (it!=definitions.end() && it->id==input->definition) {
                    const auto plan=planActions(input->facts,input->goal,it->actions,it->stateBudget,it->workBudget);
                    result.status=plan.status;
                    result.cost=plan.cost;
                    if (!plan.actions.empty()) result.action=plan.actions.front();
                }
            }
            outputs->dataAt(i)=result;
        }
    });
}

} // namespace aiverse::lib
