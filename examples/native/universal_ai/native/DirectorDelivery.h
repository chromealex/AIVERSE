#pragma once
#include <aiverselib/BehaviorDecisionEcs.h>
#include "engine/game/Encounters.h"
#include "engine/game/Components.h"

namespace ai_waypoint_demo {

// Concrete project adapter, not an engine dependency on the AI library.
// Events describe an accepted request, not a boss spawn or challenge result.
// The project's event consumer may decide whether/how to launch content.
template<class Authorize>
aiverse::lib::AiDispatchStatus dispatchDirectorToEncounter(
    aiverse::Simulation& sim,aiverse::Entity director,aiverse::game::Encounters& owner,
    std::uint8_t participant,std::uint32_t restTicks,std::int64_t restEvent,
    std::int64_t challengeEvent,Authorize authorize) {
    using namespace aiverse;
    using namespace aiverse::lib;
    return dispatchAiDecision(sim,director,AiChannel::Director,[&](Entity actor,AiChannel channel,std::uint64_t id){
        if (actor!=director || channel!=AiChannel::Director || restEvent<=0 ||
            challengeEvent<=0 || restEvent==challengeEvent ||
            !authorize(static_cast<const World&>(sim.world()),actor,participant,id)) return false;
        if (id==static_cast<std::uint8_t>(AiDirectorCue::Rest)) {
            if (!owner.requestWaveRest(sim,participant,restTicks)) return false;
            sim.emit({game::kEvNative,participant,actor,kNullEntity,restEvent,{}});
            return true;
        }
        if (id==static_cast<std::uint8_t>(AiDirectorCue::Challenge)) {
            if (!owner.waveChallengeAllowed(sim,participant)) return false;
            sim.emit({game::kEvNative,participant,actor,kNullEntity,challengeEvent,{}});
            return true;
        }
        return false;
    });
}

} // namespace ai_waypoint_demo
