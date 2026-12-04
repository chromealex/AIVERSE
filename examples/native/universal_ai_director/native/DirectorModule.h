#pragma once
#include "engine/game/Native.h"
#include <aiverselib/BehaviorOwnerEvents.h>

namespace ai_director_lab {
struct Progress {
    aiverse::Entity challenge=aiverse::kNullEntity;
    std::uint32_t restRequests{},challengeRequests{},spawned{},allianceRequests{},alliances{};
};
inline void io(aiverse::Archive& a,Progress& p){
    a(p.challenge,p.restRequests,p.challengeRequests,p.spawned,p.allianceRequests,p.alliances);
    if(p.spawned>p.challengeRequests||p.alliances>p.allianceRequests||p.spawned>3||p.alliances>1)a.fail();
}
}
std::unique_ptr<aiverse::game::NativeModule> createAiDirectorLab();
