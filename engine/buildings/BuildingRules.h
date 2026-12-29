#pragma once
// Decisions about buildings: engine/fledge/house_walker.fdg, house_rider.fdg, house_links.fdg, house_ground.fdg, house_damage.fdg, lift_frame.fdg.
#include "engine/mechanics/world/SpatialWorld.h"
#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::building::rules {
// A question or an order from Fledge: what, and up to two numbers.
struct Asker {
    void* user;
    int64_t (*answer)(void*, int32_t, int32_t, int32_t);
};
template <class F> Asker asker(const F& f) {
    return {const_cast<F*>(&f), [](void* user, int32_t what, int32_t a, int32_t b) -> int64_t { return (*static_cast<const F*>(user))(what, a, b); }};
}
using Row = std::array<int64_t, 7>;

// One step of somebody who walks through a building. Row: phase, next place of the way, places of the way, number of the last order, tick of the next
// one, tick now, fault.
void stepWalker(Row&, Asker);
enum Ask : int32_t {
    AskStop, AskMove, AskDoor, AskPasses, AskMake, AskSend, AskRider, AskReady, AskHome, AskPlan, AskLift, AskPath, AskStairs, AskClimb, AskSame, AskInside
};
enum Place : int32_t { PlaceApproach, PlaceBoard, PlaceExit, PlaceFoot, PlaceEnd, PlaceWay };
enum Order : int32_t { OrderDoor, OrderCall, OrderBoard, OrderFloor, OrderLeave };
const char* walkerFault(int64_t);

// The same with a lift that somebody made. Row: phase, next place, places, number of the ground, time of the world, crosses the sill, fault.
void stepRider(Row&, Asker);
enum RideAsk : int32_t {
    RideStop, RideIsAt, RideMove, RidePath, RideSoil, RideNow, RideRider, RideReady, RideTrip, RideAskTrip, RideBody, RideFits, RideNear, RideCross,
    RideBoard, RideFloor, RideExit
};
enum RidePlace : int32_t { RideLanding, RideCabin, RideOutside, RideGoal, RideSill, RideWay };
const char* riderFault(int64_t);
bool standsAt(Vec3 here, Vec3 place, Real aside, Real up);

enum class News : int32_t { Again, First, Stale, Earlier, Done, Fewer, Other };
News news(uint64_t latest, uint64_t revision, uint32_t waiting, uint32_t domains, bool alike);
// Tells the owners that wait, in order, until one refuses: gives that one, or 0.
uint32_t tellOwners(uint32_t waiting, uint32_t ready, void* user, bool (*take)(void*, int32_t domain));

// The rooms next to each room: where each list begins (one more than rooms), then the lists.
std::vector<int32_t> joinRooms(size_t rooms, std::span<const int32_t> ends, std::span<const uint8_t> open);
std::vector<int32_t> changedRooms(std::span<const int32_t> before, std::span<const int32_t> after, size_t rooms);
bool roomReaches(std::span<const int32_t> near, size_t rooms, size_t from, size_t to);

enum class Touched : int32_t { Nowhere, Cells, Whole };
Touched touchedGridCells(const world::Bounds&, int32_t width, int32_t depth, uint32_t most, std::array<int32_t, 4>& cells);
// Rows of kind (0 a cell, 1 a block), number, x, z, width, depth.
std::vector<int32_t> shownGridCells(std::span<const int32_t> cells, std::span<const int32_t> blocks, int32_t width, int32_t depth, int32_t block);

bool navGridFits(int32_t width, int32_t depth, int32_t tile, uint32_t spans, Real cell, Real x, Real z, Real height);
// Heights where one can stand on the cell between two corners, from below.
std::vector<Real> standingHeights(Real x0, Real z0, Real x1, Real z1, Real height, std::span<const world::Bounds> boxes, std::span<const uint8_t> carries);

int32_t breaking(uint8_t part); // 0: this part cannot be broken, 2: it bears others
struct Piece {
    int32_t anchored, health, armour, x, y, z, threshold;
};
void breakable(std::span<const uint8_t> parts, std::span<const float> corners, std::span<world::Bounds> boxes, std::span<Piece> pieces);
// `kinds`: 1 stands by itself, 2 bears others, 4 is known.
std::vector<uint8_t> staysUp(std::span<const world::Bounds> boxes, std::span<const uint8_t> kinds, Real tolerance);

std::vector<std::array<float, 6>> cabinBoxes(float width, float depth, float thickness, float headroom);
float cabinRoom(std::span<const int64_t> floorsMm, float thickness); // 0: too low for a frame
bool moveCorners(std::span<uint32_t> corners, uint32_t base, size_t points); // false: a corner that does not exist
} // namespace nemi::building::rules
