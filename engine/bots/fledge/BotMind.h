// What a bot decides in one tick and the ways of its points and floors, in Fledge: bot_mind.fdg and bot_ways.fdg say what the lists hold.
#pragma once
#include "engine/core/Fixed.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

struct BotWords {
    int64_t slot = 0, target = 0, life = 0, targetLife = 0, lastTick = 0, lastSensor = 0, acquired = 0, lastSeen = 0, sequence = 0, begun = 0, patrol = 0, decision = 0;
    int64_t reaction = 0, memory = 0, sensor = 0, ways = 0, fleesAt = 0, strafe = 0;
    int64_t lastSequence = 0, ammo = 0, reserve = 0, reloadsUntil = 0, switchesUntil = 0, nextFire = 0, fireHeld = 0, blindUntil = 0, automatic = 0;
    int64_t tick = 0, hasGoal = 0, hasMesh = 0, zone = 0, zoneStart = 0, zoneTime = 0;
    int64_t ahead = 0, aside = 0, keys = 0;
};
struct BotNumbers {
    Vec3 known{};
    Real sight, halfView, turn, aimNear, aimError, likes, arrived;
    Vec3 goal{};
    Real yaw, pitch, range, radius, height;
    Vec3 middle{};
    Real zoneRadius, zoneEnd, arrivedWay;
    Vec3 from{}, way{}, half{};
};
struct BotPerson {
    int64_t slot = 0, team = 0, life = 0, health = 0;
};
struct BotPlace {
    Vec3 at{};
    Real height;
};
static_assert(sizeof(BotWords) == 36 * 8 && sizeof(BotNumbers) == 33 * sizeof(Real) && sizeof(BotPlace) == 4 * sizeof(Real));

enum BotQuestion : int32_t { BotSweep, BotPatrolPlace, BotStep };
bool soundBotRules(const BotWords& w, const BotNumbers& n);
bool soundBotState(const BotWords& w, const BotNumbers& n);
bool botThinks(BotWords& w, BotNumbers& n, std::span<const BotPerson> who, std::span<const BotPlace> at, int32_t me, std::span<const Vec3> points, std::span<const uint8_t> cover,
               bool (*ask)(void*, int32_t, int64_t), void* own);

// Links of point i are links[from[i]] to links[from[i + 1]].
bool soundBotPoints(std::span<const Vec3> points, std::span<const int32_t> from, std::span<const int64_t> links);
// points.size() + 1 for the goal, a point, or -1; `clear` is asked about two of them, where points.size() is the start.
int32_t nextBotPoint(std::span<const int32_t> from, std::span<const int64_t> links, int64_t budget, bool (*clear)(void*, int32_t, int32_t), void* own);

struct BotAgent {
    Real x, z, low, high, cell, radius, height, step;
};
enum BotFloorQuestion : int32_t { BotBoxes, BotTouched };
// The heights at which a body stands in each column, `count` for each of them; count[0] is -1 or -2 if something is above its limit.
std::vector<Real> botFloors(const BotAgent& agent, int32_t wide, int32_t deep, int64_t most, std::span<Real, 6> box, std::span<const Real> near, std::span<int32_t> count,
                            int32_t (*ask)(void*, int32_t), void* own);

} // namespace nemi::fledge
