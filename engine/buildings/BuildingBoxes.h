#pragma once
// Boxes and places of the moving parts of a building in the world: engine/fledge/house_panes.fdg, building_route.fdg, lift_passage.fdg.
#include "engine/mechanics/world/SpatialWorld.h"
#include "engine/nav/NavMesh.h"
#include "engine/toolkit/BuildingStructureGraph.h"
#include <array>
#include <cstdint>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace nemi::building {
using namespace lib::systems;
using BoxPair = std::pair<world::Bounds, world::Bounds>;

// A place inside a building of this width and depth, which stands at `origin` after `yaw` quarters of a turn.
Vec3 buildingLocalToWorld(float x, float y, float z, float width, float depth, Vec3 origin, uint32_t yaw);
std::vector<Vec3> buildingLocalToWorld(std::span<const float> places, float width, float depth, Vec3 origin, uint32_t yaw);
world::Bounds buildingBoxToWorld(const std::array<float, 6>& corners, float width, float depth, Vec3 origin, uint32_t yaw);

// The shut opening of a door, gate, sliding roof or window inside the building; false for a window without room for a sash.
bool buildingSocketOpening(const BuildingGraphSocket&, float width, float height, float depth, std::array<float, 6>& corners);
// An opening that is open to `permille`: both halves (they slide apart, or rise together), or one slab.
BoxPair buildingPaneHalves(const world::Bounds& shut, uint16_t permille, bool rises);
world::Bounds buildingPaneSlab(const world::Bounds& shut, uint16_t permille);
// How a picture follows: moves `open` on and gives the lower corners of both halves.
struct BuildingPaneView {
    Vec3 corner{};
    Real half{}, rise{}, open{};
};
std::pair<Vec3, Vec3> buildingPaneFollow(BuildingPaneView&, bool alongX, bool rises, uint16_t permille, uint32_t spentMs, uint32_t mostMs);

BoxPair buildingLiftDoorHalves(float x0, float x1, float front, int64_t yMm, float width, float depth, Vec3 origin, uint32_t yaw);
std::pair<Vec3, Vec3> buildingLiftLeafPlaces(float x0, float x1, float front, int64_t yMm, float open, float width, float depth, Vec3 origin, uint32_t yaw);
world::Bounds buildingLiftFloorBox(float x0, float z0, float x1, float z1, float thickness, int64_t yMm, float width, float depth, Vec3 origin, uint32_t yaw);

// First and last cell (x, z, x, z) of a mesh of ways that a changed box touches; false when it is outside.
bool buildingNavCells(const world::Bounds&, const nav::Mesh&, std::array<int32_t, 4>& cells);
std::array<Vec3, 9> buildingRoomLandings(const BuildingGraphRoom&, float width, float depth, Vec3 origin, uint32_t yaw);
// The feature in "vertical/NUMBER/...", or -1; the middles of the steps of these stairs between two heights, from below or from above.
int32_t buildingStairFeature(const std::string& edgeId);
std::vector<Vec3> buildingStairWay(const BuildingStructureGraph&, uint32_t feature, float low, float high, bool up, float width, float depth, Vec3 origin, uint32_t yaw);

// How far an opening moves in one tick, of a thousand, to be open after so long.
int32_t buildingPaneStep(uint32_t durationMs, uint32_t tickRate, int32_t most);

namespace liftPassage {
using Boxes = std::span<const world::Bounds>;
bool gap(Boxes one, Boxes other, bool alongX, world::Bounds& out);
bool moved(const world::Bounds& from, const world::Bounds& to); // good boxes, and only their place differs
bool through(const world::Bounds& from, const world::Bounds& to, const world::Bounds& gap, bool alongX, Boxes parts);
bool hits(const world::Bounds& box, Boxes);
bool carried(const world::Bounds& body, Boxes, Real tolerance);
bool together(Boxes from, Boxes to, std::span<const uint64_t> groups);
bool collide(Boxes from, Boxes to, std::span<const uint64_t> groups, Boxes parts, Boxes ends);
}

} // namespace nemi::building
