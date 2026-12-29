#pragma once
// CROWD along the points of ways and to places on planets, in Fledge (crowd_ways.fdg).
#include "engine/world/CrowdEcs.h"
#include <span>
#include <vector>

namespace nemi::crowd {

// The way of an agent: `many` points from `first` on in a list of x and z.
struct WayRow {
    I radius = 0;
    int32_t first = 0, many = 0, cursor = 0;
    uint32_t tick = UINT32_MAX;
    bool goes = false;
};
bool soundWay(const WayRow& way, std::span<const I> points);
// One tick: a way that has come near its next point goes on, and the goals of its agent change. False, and nothing changes, if a way is not sound.
bool followWays(World& world, std::span<WayRow> ways, std::span<const Entity> owners, std::span<const I> points, uint32_t tick);
// The place that each agent gets, or -1. Both lists rise by entity; a body below 0 is of an agent that takes no place.
std::vector<int32_t> placesOnGround(const World& world, std::span<const Entity> agents, std::span<const int32_t> bodies, std::span<const Entity> slots, std::span<const int32_t> slotBodies,
                                    void* owner, bool (*takes)(void*, int32_t agent, int32_t slot));

} // namespace nemi::crowd
