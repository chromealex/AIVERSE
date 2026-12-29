#pragma once
#include <cstdint>
#include <map>
#include <optional>
#include "engine/toolkit/fledge/Sightings.h"
namespace nemi::lib::systems {
using Observation=fledge::SeenThing;
struct MemoryConfig {std::size_t capacity=128;std::uint64_t lifetime=200;};
struct PerceptionMemory {std::map<std::int64_t,Observation> known;};
// Caller provides only observations allowed by gameplay visibility, never omniscient world queries.
// The rules are in Fledge (engine/fledge/sightings.fdg).
inline bool observe(PerceptionMemory& memory,MemoryConfig config,Observation value){return fledge::noteSighting(memory.known,config.capacity,value);}
inline bool expire(PerceptionMemory& memory,MemoryConfig config,std::uint64_t now){return fledge::forgetSightings(memory.known,now,config.lifetime);}
inline std::optional<Observation> highestThreat(const PerceptionMemory& memory,std::uint64_t now,MemoryConfig config){return fledge::worstSighting(memory.known,now,config.lifetime);}
}
