#include <nemilib/bots/Commander.h>
#include "engine/bots/Persistence.h"
#include <nemilib/bots/Waypoints.h>
#include "engine/game/Native.h"
// Engine-specific bot hosts call the adapters before stepping; this TU verifies project-native access.
bool libraryBotConsumerExample(nemi::game::NativeState& state) {
    using namespace nemi::lib::bots;
    auto rts=commanderConfig(nemi::Json::parse(R"({"preset":"rush"})"));
    auto fps=combatantConfig(nemi::Json::parse(R"({"preset":"survivor"})"));
    auto route=readWaypoints(nemi::Json::parse("[]"));
    return rts.firstAttackArmy==4&&fps.retreatHealth==60&&route.empty()&&storeBytes(state,"bots.fps",saveFps({}));
}
