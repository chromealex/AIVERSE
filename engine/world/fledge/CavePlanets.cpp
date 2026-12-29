// Calls of cave_planet.fdg for engine/world/TerraWeaveCavernsPlanet*.h and ...NavigationEnvironment.h, and the wall of a shaft (cave_show.fdg).
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveCavernsNavigationEnvironment.h"
#include "engine/world/TerraWeaveCavernsPlanetCut.h"
#include "engine/world/TerraWeaveCavernsPlanetDemand.h"
#include "engine/world/TerraWeaveCavernsPlanetMotion.h"
#include "engine/world/TerraWeaveCavernsShaftMesh.h"

namespace nemi::terraweave::caverns {
using fledge::detail::SmallMemory;
using fledge::detail::ThreadMemory;
using fledge::detail::items;
#define CALL(name) fledge::detail::pick<Real>(nemi_fdg_cave_##name, nemi_fdg_cave_##name##_float)

static_assert(sizeof(Vec3) == 3 * sizeof(Real) && sizeof(CavePlanetSurfaceSlotKey) == sizeof(CaveLeaf));
static fledge::detail::Items numbers(const Vec3& v) { return items(std::span<const Real>(&v.x, 3)); }
template <class T> static fledge::detail::Items listOf(const std::vector<T>& list) { return items(std::span<const T>(list)); }

// ---- axes

bool cavePlanetAxes(int face, Vec3 place, Vec3& east, Vec3& up, Vec3& south) {
    Real a[9]{};
    const SmallMemory memory;
    const bool good = CALL(chart_axes)(face, numbers(place), items(std::span<Real>(a)));
    east = {a[0], a[1], a[2]}, up = {a[3], a[4], a[5]}, south = {a[6], a[7], a[8]};
    return good;
}
CavePlanetMotionBasis cavePlanetMotionBasis(Vec3 acceleration, Vec3 east, Vec3 south) {
    Real a[10]{};
    const SmallMemory memory;
    const bool good = CALL(moving_axes)(numbers(acceleration), numbers(east), numbers(south), items(std::span<Real>(a)));
    return {{a[0], a[1], a[2]}, {a[3], a[4], a[5]}, {a[6], a[7], a[8]}, acceleration, a[9], good};
}

// ---- charts and their blocks

bool cavePlanetFramesMayOverlap(const CavePlanetFrame& a, const CavePlanetFrame& b) {
    if (a.anchor().bodyId != b.anchor().bodyId) return false;
    const SmallMemory memory;
    return CALL(may_touch)(numbers(a.originBody()), numbers(b.originBody()), a.anchor().halfExtentCm, b.anchor().halfExtentCm);
}
CavePlanetDemandConfig resolvePlanetDemandLattice(const CavePlanetAnchor& anchor, CavePlanetDemandConfig cfg) {
    if (!cfg.resolution || cfg.resolution > 64 || cfg.spacingCm < 0 || cfg.spacingCm > 10000) throw std::invalid_argument("Caverns gameplay lattice config");
    if (cfg.spacingCm) return cfg;
    const SmallMemory memory;
    cfg.spacingCm = int32_t(nemi_fdg_cave_cell_size(anchor.halfExtentCm, int32_t(cfg.resolution)));
    if (!cfg.spacingCm) throw std::length_error("Caverns chart too small for auto lattice");
    return cfg;
}
std::set<ChunkKey3, KeyLess> planetInteriorKeys(const CavePlanetAnchor& anchor, const CavePlanetDemandConfig& input) {
    const auto cfg = resolvePlanetDemandLattice(anchor, input);
    if (!cfg.maxVolumeSlots || cfg.maxVolumeSlots > 64) throw std::invalid_argument("Caverns gameplay lattice config");
    int32_t state = 0;
    const ThreadMemory memory;
    const auto list = nemi_fdg_cave_inner(anchor.halfExtentCm, int32_t(cfg.resolution), cfg.spacingCm, int32_t(cfg.maxVolumeSlots), items(std::span<int32_t>(&state, 1)));
    if (state == 1) throw std::invalid_argument("Caverns gameplay lattice Q16");
    if (state) throw std::length_error("Caverns gameplay interior slot budget");
    std::set<ChunkKey3, KeyLess> keys;
    for (int64_t i = 0; i < list.len; ++i) keys.insert(keys.end(), {list.ptr[i].x, list.ptr[i].y, list.ptr[i].z});
    return keys;
}

// How far the nearest observer on the same planet is.
static Real nearestTo(const CavePlanetFrame& frame, const game::Surface& surface, std::span<const CavePlanetObserver> observers) {
    std::vector<Real> places;
    for (const auto& o : observers) {
        if (o.body != frame.body() || !game::Surface::onSphere(o.simulationPosition) || surface.bodyAt(o.simulationPosition) != o.body) continue;
        const auto p = o.simulationPosition - game::Surface::anchor(o.body) - frame.originBody();
        places.insert(places.end(), {p.x, p.y, p.z});
    }
    const Vec3 axes[]{frame.east(), frame.up(), frame.south()};
    Real out{};
    const SmallMemory memory;
    CALL(nearest)(items(std::span<const Real>(&axes[0].x, 9)), listOf(places), frame.anchor().halfExtentCm, items(std::span<Real>(&out, 1)));
    return out;
}
CavePlanetDemand selectPlanetCaveDemand(const CavePlanetAuthoritySet& set, const std::shared_ptr<const game::Surface>& surface,
                                        std::span<const CavePlanetObserver> observers, const std::set<uint64_t>& resident, const std::set<uint64_t>& pins,
                                        const CavePlanetDemandConfig& cfg) {
    if (!surface || observers.size() > 128 || pins.size() > kMaxPlanetCaveRegions || cfg.enterCm < 0 || cfg.leaveCm < cfg.enterCm || cfg.leaveCm > 100000 ||
        !cfg.maxRegions || cfg.maxRegions > kMaxPlanetCaveRegions || !cfg.maxVolumeSlots || cfg.maxVolumeSlots > 64)
        throw std::invalid_argument("Caverns planetary demand budget");
    validatePlanetCaveSet(set);
    CavePlanetDemand out;
    const auto refuse = [&](uint64_t id, bool pinned) { out.refused.push_back(id), out.pinnedOverflow |= pinned; };
    std::set<uint64_t> unknown = pins;
    std::vector<CaveWish> wishes;
    std::vector<const std::string*> bodies;
    for (const auto& entry : set.regions) {
        unknown.erase(entry.id);
        const bool pinned = pins.contains(entry.id);
        const Real far = nearestTo(CavePlanetFrame::make(surface, entry.region.anchor), *surface, observers);
        if (!pinned && far > Real::fromRatio(resident.contains(entry.id) ? cfg.leaveCm : cfg.enterCm, 100)) continue;
        try {
            wishes.push_back({entry.id, far.toDouble(), int32_t(planetInteriorKeys(entry.region.anchor, cfg).size()), pinned});
            bodies.push_back(&entry.region.anchor.bodyId);
        } catch (const std::length_error&) { refuse(entry.id, pinned); }
    }
    for (const uint64_t id : unknown) refuse(id, true);
    const ThreadMemory memory;
    const auto chosen = nemi_fdg_cave_chosen(listOf(wishes), int32_t(cfg.maxRegions), int32_t(cfg.maxVolumeSlots));
    for (size_t i = 0; i < wishes.size(); ++i) {
        if (!chosen.ptr[i]) refuse(wishes[i].id, wishes[i].is_held);
        else out.bodies[*bodies[i]].push_back(wishes[i].id), out.volumeSlots += size_t(wishes[i].blocks);
    }
    std::sort(out.refused.begin(), out.refused.end());
    return out;
}

static CaveLeaf leafOf(const CavePlanetSurfaceSlotKey& k) { return {k.face, k.x, k.z, k.size, k.level}; }
bool isPlanetLeaf(const CavePlanetSurfaceSlotKey& key) {
    const SmallMemory memory;
    return nemi_fdg_cave_is_leaf(leafOf(key));
}
bool planetLeafCovered(std::span<const CavePlanetSurfaceSlotKey> list, const CavePlanetSurfaceSlotKey& key) {
    const SmallMemory memory;
    return nemi_fdg_cave_over(items(list), leafOf(key)) >= 0;
}

// ---- what a step costs, the wall of a shaft

uint32_t caveStepCost(const CaveEnvironmentCostSettings& s, bool wet, int64_t grip) {
    const SmallMemory memory;
    return uint32_t(nemi_fdg_cave_cost(s.baseCost, wet ? s.waterSurcharge : 0, s.maxCost, grip));
}
ShaftSurface makeEntranceShaftSurface(const Entrance& e, const std::function<double(int64_t, int64_t)>& heightAt, uint32_t sides, uint32_t sections) {
    if (e.radiusCm < 1 || e.surfaceYcm < e.caveYcm || sides < 6 || sides > 64 || sections < 1 || sections > 256)
        throw std::invalid_argument("Caverns shaft surface settings");
    struct Ground {
        const std::function<double(int64_t, int64_t)>& height;
        std::exception_ptr error{};
        static double at(void* host, int64_t x, int64_t z) {
            Ground& g = *static_cast<Ground*>(host);
            if (g.error) return 0;
            try { return g.height(x, z); } catch (...) { g.error = std::current_exception(); }
            return 0;
        }
    } ground{heightAt};
    std::vector<int32_t> faces(size_t(sides) * sections * 6);
    const ThreadMemory memory;
    const auto list = nemi_fdg_cave_shaft_wall({.id = e.id, .x = e.xCm, .z = e.zCm, .top = e.surfaceYcm, .floor = e.caveYcm, .radius = e.radiusCm}, int32_t(sides),
                                               int32_t(sections), {Ground::at, &ground}, items(std::span(faces)));
    if (ground.error) std::rethrow_exception(ground.error);
    ShaftSurface out;
    out.entranceId = e.id;
    static_assert(sizeof(ShaftVertexCm) == 3 * sizeof(double));
    const auto* first = reinterpret_cast<const ShaftVertexCm*>(list.ptr);
    out.vertices.assign(first, first + list.len / 3);
    out.indices.assign(faces.begin(), faces.end());
    return out;
}
#undef CALL
} // namespace nemi::terraweave::caverns
