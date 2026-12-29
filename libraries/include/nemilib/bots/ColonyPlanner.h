#pragma once
// A bot that keeps a settlement going with the commands of a player (planColony): engine/toolkit/fledge/Colony.h. Its state is record kind 110 of
// mechanics::save/load.
#include "../mechanics/ColonyRunner.h"
#include "engine/core/Hash.h"
#include "engine/mechanics/Persistence.h"
#include <string>
namespace nemi::lib::bots {
// Persistence (mechanics::save/load record kind 110) and checksum hashing.
inline void io(Archive& a,ColonyPlannerState& s){a(s.lastPlan,s.nextSeq,s.lastTick,s.readyAt,s.planned,s.initialized);}
inline uint16_t stateKind(const ColonyPlannerState&){return 110;}
inline uint64_t colonyPlannerHash(const ColonyPlannerState& s){std::string bytes;Archive a(&bytes);auto copy=s;uint16_t kind=110;a(kind,copy);Hasher h;h.str(bytes);return h.value();}
}
