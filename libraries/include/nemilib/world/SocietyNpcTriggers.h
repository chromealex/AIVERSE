// SOCIETY -> deterministic NPC behavior triggers from actual knowledge.
// This is an event/condition contract. Project AI/dialogue/quest systems
// consume triggered actions; SOCIETY never duplicates their state machines.
#pragma once
#include "SocietyEcs.h"
#include "engine/world/ProcessReactions.h" // the rules, in Fledge

namespace nemi::society {
inline void io(Archive& a,NpcTrigger& t){
    a(t.person,t.topics,t.actionId,t.mode,t.enabled,t.once,
      t.active,t.fired,t.sampledTick,t.changedTick,t.transition);
    if(!a.writing()&&!valid(t))a.fail();
}
inline void registerNpcTriggerPersistence(Simulation& sim){
    sim.registerPersistentComponent<NpcTrigger>("society.npc_trigger",1);
}
inline void installNpcTriggers(Simulation& sim){
    sim.addSystem(SystemAccess::named("society.npc_reactions")
        .read<Person>()
        .write<NpcTrigger>().stage("society.reaction"), [](Simulation& s){
        (void)updateNpcTriggers(s.world(),s.tick());
    });
}
} // namespace nemi::society
