#pragma once
// Optional composition adapter for projects already using the narrative and
// quest libraries. Their owners retain all state, conditions and progression.
#include <aiverselib/BehaviorEmergentStoryEcs.h>
#include <aiverselib/mechanics/NarrativeScenes.h>
#include <aiverselib/mechanics/QuestJournal.h>

namespace aiverse::lib {
inline std::optional<mechanics::NarrativeCommand> makeAiStoryScene(
    const mechanics::NarrativeWorld& world,const mechanics::NarrativeState& state,
    const AiStoryOpportunity& p,std::uint64_t commandId){
    if(p.status!=AiStoryStatus::Chosen||p.target!=AiStoryTarget::Scene||
        !p.targetId||p.targetId>INT64_MAX||state.inScene||
        commandId<=state.lastCommand||commandId>INT64_MAX||
        !world.scenes.contains(static_cast<std::int64_t>(p.targetId)))return {};
    return mechanics::NarrativeCommand{commandId,mechanics::NarrativeCommandKind::StartScene,
        static_cast<std::int64_t>(p.targetId)};
}
inline std::optional<mechanics::QuestCommand> makeAiStoryQuest(
    const mechanics::QuestDefs& defs,const mechanics::QuestLog& log,const AiStoryOpportunity& p){
    if(p.status!=AiStoryStatus::Chosen||p.target!=AiStoryTarget::Quest||!p.targetId||p.targetId>INT64_MAX)return {};
    const auto id=static_cast<std::int64_t>(p.targetId);
    const auto d=defs.find(id);
    if(d==defs.end()||!mechanics::valid(d->second))return {};
    const auto old=log.quests.find(id);
    if(old!=log.quests.end()&&(old->second.status==mechanics::QuestStatus::Active||
        (!d->second.repeatable&&old->second.status!=mechanics::QuestStatus::Abandoned)))return {};
    for(auto required:d->second.prerequisites){
        const auto it=log.quests.find(required);
        if(it==log.quests.end()||it->second.status!=mechanics::QuestStatus::Completed)return {};
    }
    return mechanics::QuestCommand{mechanics::QuestCommandKind::Start,id,0};
}
// Caller enqueues to its existing once-per-tick stepNarrative/stepQuests.
// The returned command is NOT an accepted scene/quest or reward receipt.
} // namespace aiverse::lib
