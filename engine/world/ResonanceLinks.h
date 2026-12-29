#pragma once
#include "engine/mechanics/Resonance.h"
#include "engine/world/FractureEcs.h"
#include <optional>
#include <vector>

namespace nemi::lib::mechanics::resonance {

struct Arrival {
    Entity member{};
    Drive drive{};
    uint32_t hops{};
};

inline auto linkAccess() {
    return SystemAccess::named("resonance.links").read<fracture::Member>().read<fracture::Bond>();
}

// One source pulse after fracture.support. No cached graph or writes to structural state.
// Parallel intact links do not multiply a pulse. In Fledge: engine/fledge/resonance.fdg.
std::optional<std::vector<Arrival>> propagate(const World& world, Entity source, Drive drive,
                                              Real retention, uint32_t hopLimit);
} // namespace nemi::lib::mechanics::resonance
