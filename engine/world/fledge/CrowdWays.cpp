#include "engine/world/CrowdWays.h"
#include "engine/core/Staged.h"

namespace nemi::crowd {
using namespace fledge::detail;

static_assert(sizeof(WayRow) == sizeof(::CrowdRoute) && offsetof(WayRow, cursor) == offsetof(::CrowdRoute, cursor) && offsetof(WayRow, goes) == offsetof(::CrowdRoute, goes));

bool soundWay(const WayRow& way, std::span<const I> points) { return nemi_fdg_crowd_way_sound(std::bit_cast<::CrowdRoute>(way), items(points)); }
bool followWays(World& world, std::span<WayRow> ways, std::span<const Entity> owners, std::span<const I> points, uint32_t tick) {
    return fledge::staged<Agent>(world, [&](auto slot, auto owner, Items agents) {
        return nemi_fdg_crowd_follow(items(ways), fledge::entities(owners), items(points), slot, owner, agents, tick);
    });
}
std::vector<int32_t> placesOnGround(const World& world, std::span<const Entity> agents, std::span<const int32_t> bodies, std::span<const Entity> slots, std::span<const int32_t> slotBodies,
                                    void* owner, bool (*takes)(void*, int32_t, int32_t)) {
    const auto* wishes = world.readPool<Preference>();
    const ThreadMemory memory;
    return copiedAs<int32_t>(nemi_fdg_crowd_places(fledge::entities(agents), items(bodies), fledge::entities(slots), items(slotBodies), fledge::owners(wishes), fledge::rows(wishes), {takes, owner}));
}

} // namespace nemi::crowd
