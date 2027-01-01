// The C++ side of engine/fledge/house_panes.fdg, lift_passage.fdg and of the stairs in building_route.fdg.
#include "engine/buildings/BuildingBoxes.h"
#include "engine/fledge/Call.h"

namespace nemi::building {
using namespace fledge::detail;
static_assert(sizeof(world::Bounds) == 6 * sizeof(Real) && sizeof(Vec3) == 3 * sizeof(Real));

namespace {
std::span<const Real> reals(const Vec3& v) { return {&v.x, 3}; }
std::span<const Real> reals(std::span<const world::Bounds> list) {
    return {list.empty() ? nullptr : &list.data()->min.x, 6 * list.size()};
}
std::span<const Real> reals(const world::Bounds& b) { return {&b.min.x, 6}; }
template <class Out> std::span<Real> into(Out& out) { return {reinterpret_cast<Real*>(&out), sizeof(Out) / sizeof(Real)}; }
template <class T> struct Two {
    T a, b;
    std::pair<T, T> both() const { return {a, b}; }
};
}

#define NEMI_REAL_CALL(name) pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)

Vec3 buildingLocalToWorld(float x, float y, float z, float width, float depth, Vec3 origin, uint32_t yaw) {
    const SmallMemory memory;
    const std::array<float, 3> place{x, y, z};
    Vec3 out{};
    NEMI_REAL_CALL(house_spots)(items(reals(origin)), int32_t(yaw), width, depth, items(std::span(place)), items(into(out)));
    return out;
}

std::vector<Vec3> buildingLocalToWorld(std::span<const float> places, float width, float depth, Vec3 origin, uint32_t yaw) {
    std::vector<Vec3> out(places.size() / 3);
    if (out.empty()) return out;
    const SmallMemory memory;
    NEMI_REAL_CALL(house_spots)(items(reals(origin)), int32_t(yaw), width, depth, items(places), items(std::span(&out.data()->x, 3 * out.size())));
    return out;
}

world::Bounds buildingBoxToWorld(const std::array<float, 6>& corners, float width, float depth, Vec3 origin, uint32_t yaw) {
    const SmallMemory memory;
    world::Bounds out;
    NEMI_REAL_CALL(house_boxes)(items(reals(origin)), int32_t(yaw), width, depth, items(std::span(corners)), items(into(out)));
    return out;
}

bool buildingSocketOpening(const BuildingGraphSocket& s, float width, float height, float depth, std::array<float, 6>& corners) {
    const SmallMemory memory;
    const std::array<float, 7> row{s.x, s.z, s.width, s.height, s.depth, buildingSocketWallPlane(s, width, depth), s.openingBottom};
    return nemi_fdg_house_opening(int32_t(s.kind), int32_t(s.side), items(std::span(row)), height, items(std::span(corners)));
}

BoxPair buildingPaneHalves(const world::Bounds& shut, uint16_t permille, bool rises) {
    const SmallMemory memory;
    Two<world::Bounds> out;
    NEMI_REAL_CALL(house_halves)(items(reals(shut)), permille, rises, items(into(out)));
    return out.both();
}

world::Bounds buildingPaneSlab(const world::Bounds& shut, uint16_t permille) {
    const SmallMemory memory;
    world::Bounds out;
    NEMI_REAL_CALL(house_slab)(items(reals(shut)), permille, items(into(out)));
    return out;
}

std::pair<Vec3, Vec3> buildingPaneFollow(BuildingPaneView& view, bool alongX, bool rises, uint16_t permille, uint32_t spentMs, uint32_t mostMs) {
    const SmallMemory memory;
    Two<Vec3> out;
    NEMI_REAL_CALL(house_shown)(items(into(view)), alongX ? 0 : 2, rises, permille, spentMs, mostMs, items(into(out)));
    return out.both();
}

BoxPair buildingLiftDoorHalves(float x0, float x1, float front, int64_t yMm, float width, float depth, Vec3 origin, uint32_t yaw) {
    const SmallMemory memory;
    Two<world::Bounds> out;
    NEMI_REAL_CALL(house_lift_doors)(items(reals(origin)), int32_t(yaw), width, depth, x0, x1, front, yMm, items(into(out)));
    return out.both();
}

std::pair<Vec3, Vec3> buildingLiftLeafPlaces(float x0, float x1, float front, int64_t yMm, float open, float width, float depth, Vec3 origin, uint32_t yaw) {
    const SmallMemory memory;
    Two<Vec3> out;
    NEMI_REAL_CALL(house_lift_leaves)(items(reals(origin)), int32_t(yaw), width, depth, x0, x1, front, yMm, open, items(into(out)));
    return out.both();
}

world::Bounds buildingLiftFloorBox(float x0, float z0, float x1, float z1, float thickness, int64_t yMm, float width, float depth, Vec3 origin, uint32_t yaw) {
    const SmallMemory memory;
    world::Bounds out;
    NEMI_REAL_CALL(house_lift_floor)(items(reals(origin)), int32_t(yaw), width, depth, x0, z0, x1, z1, thickness, yMm, items(into(out)));
    return out;
}

bool buildingNavCells(const world::Bounds& b, const nav::Mesh& mesh, std::array<int32_t, 4>& cells) {
    const SmallMemory memory;
    const auto& c = mesh.config();
    const int64_t x = q16(c.originX), z = q16(c.originZ);
    const std::array<int64_t, 4> box{q16(b.min.x) - x, q16(b.min.z) - z, q16(b.max.x) - x, q16(b.max.z) - z};
    return nemi_fdg_house_cells(items(std::span(box)), q16(c.cell), c.width, c.depth, items(std::span(cells)));
}

std::array<Vec3, 9> buildingRoomLandings(const BuildingGraphRoom& room, float width, float depth, Vec3 origin, uint32_t yaw) {
    const SmallMemory memory;
    const std::array<float, 5> row{room.x0, room.y0, room.z0, room.x1, room.z1};
    std::array<Vec3, 9> out;
    NEMI_REAL_CALL(house_landings)(items(reals(origin)), int32_t(yaw), width, depth, items(std::span(row)), items(into(out)));
    return out;
}

int32_t buildingStairFeature(const std::string& edgeId) {
    const SmallMemory memory;
    return nemi_fdg_building_lift_of(given(edgeId));
}

std::vector<Vec3> buildingStairWay(const BuildingStructureGraph& graph, uint32_t feature, float low, float high, bool up, float width, float depth, Vec3 origin,
                                   uint32_t yaw) {
    std::vector<float> solids;
    std::vector<int64_t> parts;
    for (const auto& s : graph.solids) {
        if (s.part != BuildingGraphPart::StairTread && s.part != BuildingGraphPart::StairLanding) continue;
        solids.insert(solids.end(), {s.x0, s.y0, s.z0, s.x1, s.y1, s.z1});
        parts.push_back(s.featureIndex);
    }
    const ThreadMemory memory;
    const auto way = nemi_fdg_house_climb(items(std::span<const float>(solids)), items(std::span<const int64_t>(parts)), feature, low, high, up);
    return buildingLocalToWorld(std::span<const float>(way.ptr, size_t(way.len)), width, depth, origin, yaw);
}

int32_t buildingPaneStep(uint32_t durationMs, uint32_t tickRate, int32_t most) {
    const SmallMemory memory;
    return nemi_fdg_house_step(durationMs, tickRate, most);
}

namespace liftPassage {
bool gap(Boxes one, Boxes other, bool alongX, world::Bounds& out) {
    const SmallMemory memory;
    return NEMI_REAL_CALL(lift_gap)(items(reals(one)), items(reals(other)), alongX ? 0 : 2, items(into(out)));
}
bool moved(const world::Bounds& from, const world::Bounds& to) {
    const SmallMemory memory;
    return NEMI_REAL_CALL(lift_moved)(items(reals(from)), items(reals(to)));
}
bool through(const world::Bounds& from, const world::Bounds& to, const world::Bounds& gap, bool alongX, Boxes parts) {
    const SmallMemory memory;
    return NEMI_REAL_CALL(lift_through)(items(reals(from)), items(reals(to)), items(reals(gap)), alongX ? 0 : 2, items(reals(parts)));
}
bool hits(const world::Bounds& box, Boxes list) {
    const SmallMemory memory;
    return NEMI_REAL_CALL(lift_hits)(items(reals(box)), items(reals(list)));
}
bool carried(const world::Bounds& body, Boxes list, Real tolerance) {
    const SmallMemory memory;
    return NEMI_REAL_CALL(lift_carried)(items(reals(body)), items(reals(list)), items(std::span(&tolerance, 1)));
}
bool together(Boxes from, Boxes to, std::span<const uint64_t> groups) {
    const SmallMemory memory;
    return NEMI_REAL_CALL(lift_together)(items(reals(from)), items(reals(to)), items(groups));
}
bool collide(Boxes from, Boxes to, std::span<const uint64_t> groups, Boxes parts, Boxes ends) {
    const SmallMemory memory;
    return NEMI_REAL_CALL(lift_collide)(items(reals(from)), items(reals(to)), items(groups), items(reals(parts)), items(reals(ends)));
}
}

} // namespace nemi::building
