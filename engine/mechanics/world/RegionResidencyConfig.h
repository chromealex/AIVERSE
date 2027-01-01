// Authored region residency policy (W1.40): rules.regionOwnership.residency.
// One parser for the native host (ActorHost), MCP operations and Studio.
// Hosts may raise the radius further to cover their interaction reach.
#pragma once
#include "engine/data/fledge/RuleRows.h"
#include <cstdint>
#include <string>

namespace nemi::world {

struct RegionResidencyConfig {
    bool enabled=false;
    uint32_t radius=2;                 // regions (32 m) around an observer kept resident
    uint32_t maxTransitionsPerTick=4;  // parked regions queued per tick (wakes are never deferred)
    bool operator==(const RegionResidencyConfig&)const=default;
};

namespace residencyDetail {
inline RegionResidencyConfig read(const Json& j,fledge::RuleFile what){fledge::RuleRows in(j,what);RegionResidencyConfig c;in(c.enabled,c.radius,c.maxTransitionsPerTick);return c;}
}
// Reads the `residency` object of rules.regionOwnership (absent = disabled).
inline RegionResidencyConfig readRegionResidencyBlock(const Json& block) { return residencyDetail::read(block,fledge::RuleFile::ResidencyBlock); }
// Reads the whole rules.regionOwnership value (absent or {} = disabled).
inline RegionResidencyConfig readRegionResidency(const Json& ownership) { return residencyDetail::read(ownership,fledge::RuleFile::Residency); }
// Operation form {enabled,radius,maxTransitionsPerTick}, validated.
inline RegionResidencyConfig readRegionResidencyConfig(const Json& j) { return residencyDetail::read(j,fledge::RuleFile::ResidencyConfig); }

inline Json regionResidencyConfigJson(const RegionResidencyConfig& c) {
    Json j=Json::object();
    j.set("enabled",Json::fromBool(c.enabled));
    j.set("radius",Json::number(int64_t(c.radius)));
    j.set("maxTransitionsPerTick",Json::number(int64_t(c.maxTransitionsPerTick)));
    return j;
}

// The rules.regionOwnership value that authors `c` (residency off keeps
// plain region ownership {}).
inline Json regionOwnershipRulesJson(const RegionResidencyConfig& c) {
    Json ownership=Json::object();
    if(!c.enabled)return ownership;
    Json block=Json::object();
    block.set("radius",Json::number(int64_t(c.radius)));
    block.set("maxTransitionsPerTick",Json::number(int64_t(c.maxTransitionsPerTick)));
    ownership.set("residency",block);
    return ownership;
}

} // namespace nemi::world
