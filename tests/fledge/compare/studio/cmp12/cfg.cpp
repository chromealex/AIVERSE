#include "engine/actor/ActorModule.h"
namespace nemi::actor{Config readConfig(const Json& j){Config c;c.tickRate=int(j["actor"].getInt("tickRate",30));c.maxPlayers=int(j["actor"].getInt("maxPlayers",8));return c;}}
