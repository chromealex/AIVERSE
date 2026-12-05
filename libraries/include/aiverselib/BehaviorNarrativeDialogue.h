#pragma once
// Optional composition adapter. Include only from a project that already
// owns NarrativeWorld/NarrativeState and links narrative-graphs.
#include <aiverselib/BehaviorDialogueEcs.h>
#include <aiverselib/mechanics/NarrativeScenes.h>

namespace aiverse::lib {
// Construct a canonical Choose command at the existing narrative barrier.
// Never step NarrativeState here: the owner calls stepNarrative once per tick,
// checks its report and retains its own command sequence and persistence.
// turn is the owner's monotonic turn token, not a node ID (nodes may repeat).
inline std::optional<mechanics::NarrativeCommand> makeAiNarrativeChoice(
    const mechanics::NarrativeWorld& world,const mechanics::NarrativeState& state,
    const AiDialogueComponent& proposal,std::uint64_t conversation,std::uint64_t turn,
    std::int64_t expectedNode,std::uint64_t commandId){
    if(!validAiDialogue(proposal)||!proposal.sampled||
        proposal.result.status!=AiDialogueStatus::Chosen||proposal.conversation!=conversation||
        proposal.turn!=turn||!state.inScene||state.node!=expectedNode||commandId<=state.lastCommand||
        commandId>INT64_MAX)return {};
    const auto node=world.nodes.find(state.node);
    if(node==world.nodes.end())return {};
    const auto choice=std::find_if(node->second.choices.begin(),node->second.choices.end(),
        [&](const auto& c){return c.id==static_cast<std::int64_t>(proposal.result.choice);});
    if(choice==node->second.choices.end()||!mechanics::sceneChoiceAllowed(world,state,*choice))return {};
    return mechanics::NarrativeCommand{commandId,mechanics::NarrativeCommandKind::Choose,choice->id};
}
} // namespace aiverse::lib
