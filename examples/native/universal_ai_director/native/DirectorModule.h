#pragma once
#include "engine/game/Native.h"
#include <nemilib/BehaviorOwnerEvents.h>

namespace ai_director_lab {
struct Progress {
    nemi::Entity challenge=nemi::kNullEntity;
    std::uint32_t restRequests{},challengeRequests{},spawned{},allianceRequests{},alliances{};
};
inline void io(nemi::Archive& a,Progress& p){
    a(p.challenge,p.restRequests,p.challengeRequests,p.spawned,p.allianceRequests,p.alliances);
    if(p.spawned>p.challengeRequests||p.alliances>p.allianceRequests||p.spawned>3||p.alliances>1)a.fail();
}
}
std::unique_ptr<nemi::game::NativeModule> createAiDirectorLab();
