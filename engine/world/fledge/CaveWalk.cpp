// Calls of engine/fledge/cave_walk.fdg for engine/world/TerraWeaveCavernsNavigationData.h: a place, a step, a whole way or many cells in one call,
// and the answers of the game that they need.
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveCavernsNavigationData.h"
#include <exception>

namespace nemi::terraweave::caverns {
using fledge::detail::ThreadMemory;
using fledge::detail::items;

static CavePoint pointOf(PointCm p) { return {p.x, p.y, p.z}; }
static CaveCells cellsOf(const CaveGraphGrid& g) {
    return {.x = g.origin.x, .y = g.origin.y, .z = g.origin.z, .wide = int32_t(g.width), .high = int32_t(g.height), .deep = int32_t(g.depth), .size = g.cellCm};
}

namespace {
enum Question { IsThere, IsWet, CanClimb, Cost, HasLink, Area, Holds, Up };
enum Task { There, Upright, Free, Floor, Look, Passes, PassesUpright };

// What the game answers during one call. What it throws goes on after the call; until then every answer is no.
struct Host {
    const CaveNavigationCallbacks& game;
    const CaveResidencyCheck& resident;
    const CaveAgentProfile& agent;
    int64_t axes[9]{};
    std::exception_ptr error{};

    int32_t known() const {
        return int32_t(bool(resident)) << IsThere | int32_t(bool(game.submerged)) << IsWet | int32_t(bool(game.climbable)) << CanClimb |
               int32_t(bool(game.traversalCost)) << Cost | int32_t(bool(game.customLink)) << HasLink | int32_t(bool(game.areaAt)) << Area |
               int32_t(bool(game.groundSupportAllowed)) << Holds | int32_t(bool(game.groundUp)) << Up;
    }
    int64_t answer(int32_t what, PointCm p, PointCm q) {
        switch (what) {
        case IsThere: return resident(p, q);
        case IsWet: return game.submerged(p);
        case CanClimb: return game.climbable(p, q);
        case Cost: return game.traversalCost(p, agent.traversal);
        case HasLink: return game.customLink(p, q, agent);
        case Area: return game.areaAt(p);
        case Holds: return game.groundSupportAllowed(p);
        default: {
            const std::optional<Vec3> up = game.groundUp(p);
            static_assert(sizeof(Vec3) == 3 * sizeof(int64_t));
            if (up) std::memcpy(axes, &*up, sizeof(Vec3));
            return bool(up);
        }
        }
    }
    static int64_t ask(void* host, int32_t what, int64_t x, int64_t y, int64_t z, int64_t x2, int64_t y2, int64_t z2) {
        Host& h = *static_cast<Host*>(host);
        if (h.error) return 0;
        try { return h.answer(what, {x, y, z}, {x2, y2, z2}); } catch (...) { h.error = std::current_exception(); }
        return 0;
    }
};
} // namespace

// Gives `call` what all calls need: the scene, shafts, balls, index, the place for the axes, and whom to ask.
template <class Call> auto CaveNavigationDataProvider::walk(const CaveAgentProfile& a, Call call) const {
    validateProfile(a);
    const CaveVolumeSnapshot& w = index_->snapshot();
    const Settings& s = w.settings;
    CaveScene scene{};
    scene.form = {.seed = s.seed, .bottom = s.minYcm, .top = s.maxYcm, .cell = s.cellCm, .tunnel = s.tunnelRadiusCm, .chamber = s.chamberRadiusCm,
                  .tunnels = int32_t(s.tunnelChance), .chambers = int32_t(s.chamberChance)};
    scene.body = {.way = int32_t(a.traversal), .radius = a.radiusCm, .high = a.heightCm, .step = a.maxStepCm, .probe = a.groundProbeCm, .apart = a.sampleCm, .areas = a.areaMask};
    Host host{callbacks_, residency_, a};
    scene.known = host.known();
    scene.is_float = std::is_same_v<Real, FloatReal>;
    const fl_fn_int_long_long_long_long_long_long__long ask{Host::ask, &host};
    const ThreadMemory memory;
    const auto out = call(scene, items(std::span<const Entrance>(w.entrances)), items(std::span<const CaveSphereStamp>(w.stamps)), items(index_->index()),
                          items(std::span<int64_t>(host.axes)), ask);
    if (host.error) std::rethrow_exception(host.error);
    return out;
}

bool CaveNavigationDataProvider::chartYCompatible(PointCm p, const CaveAgentProfile& agent) const {
    return walk(agent, [&](auto&&... o) { return nemi_fdg_cave_walk(o..., Upright, pointOf(p), pointOf(p)); }) != 0;
}
bool CaveNavigationDataProvider::residentSegment(PointCm a, PointCm b, const CaveAgentProfile& agent) const {
    return walk(agent, [&](auto&&... o) { return nemi_fdg_cave_walk(o..., There, pointOf(a), pointOf(b)); }) != 0;
}
bool CaveNavigationDataProvider::clearAt(PointCm p, const CaveAgentProfile& agent) const {
    return walk(agent, [&](auto&&... o) { return nemi_fdg_cave_walk(o..., Free, pointOf(p), pointOf(p)); }) != 0;
}
bool CaveNavigationDataProvider::hasSupport(PointCm p, const CaveAgentProfile& agent) const {
    return walk(agent, [&](auto&&... o) { return nemi_fdg_cave_walk(o..., Floor, pointOf(p), pointOf(p)); }) != 0;
}
CaveNavigationCell CaveNavigationDataProvider::sample(PointCm p, const CaveAgentProfile& agent) const {
    const int64_t bits = walk(agent, [&](auto&&... o) { return nemi_fdg_cave_walk(o..., Look, pointOf(p), pointOf(p)); });
    return {p, (bits & 1) != 0, (bits & 2) != 0, (bits & 4) != 0, uint16_t(bits >> 3), uint32_t(bits >> 19)};
}
bool CaveNavigationDataProvider::canTraverse(PointCm a, PointCm b, const CaveAgentProfile& agent, bool requireChartY) const {
    return walk(agent, [&](auto&&... o) { return nemi_fdg_cave_walk(o..., requireChartY ? PassesUpright : Passes, pointOf(a), pointOf(b)); }) != 0;
}
bool CaveNavigationDataProvider::holdsWay(PointCm start, PointCm goal, const std::vector<PointCm>& way, const CaveAgentProfile& agent, bool requireChartY) const {
    static_assert(sizeof(PointCm) == 3 * sizeof(int64_t));
    const fledge::detail::Items places{const_cast<PointCm*>(way.data()), way.size() * 3, sizeof(int64_t)};
    return walk(agent, [&](auto&&... o) { return nemi_fdg_cave_way(o..., pointOf(start), pointOf(goal), places, requireChartY); });
}
std::vector<std::pair<int64_t, uint16_t>> CaveNavigationDataProvider::floors(int64_t x, int64_t z, int64_t low, int64_t high, int32_t step, uint32_t most,
                                                                             const CaveAgentProfile& agent) const {
    return walk(agent, [&](auto&&... o) {
        const auto list = nemi_fdg_cave_floors(o..., x, z, low, high, step, int32_t(most));
        std::vector<std::pair<int64_t, uint16_t>> out;
        for (int64_t i = 0; i < list.len; i += 2) out.emplace_back(list.ptr[i], uint16_t(list.ptr[i + 1]));
        return out;
    });
}
int32_t CaveNavigationDataProvider::steps(const CaveGraphGrid& grid, uint32_t cell, const CaveAgentProfile& agent, std::span<int32_t, 12> out) const {
    return walk(agent, [&](auto&&... o) { return nemi_fdg_cave_steps(o..., cellsOf(grid), int32_t(cell), items(out)); });
}
std::vector<int32_t> CaveNavigationDataProvider::gates(const CaveGraphGrid& grid, uint32_t block, const CaveAgentProfile& agent) const {
    return walk(agent, [&](auto&&... o) { return fledge::detail::copiedAs<int32_t>(nemi_fdg_cave_gates(o..., cellsOf(grid), int32_t(block))); });
}

CaveGraphGrid caveGridBetween(PointCm a, PointCm b, int32_t cellCm, int32_t margin, uint32_t most) {
    const CaveCells g = nemi_fdg_cave_between(pointOf(a), pointOf(b), cellCm, margin, int32_t(most));
    return {{g.x, g.y, g.z}, uint32_t(g.wide), uint32_t(g.high), uint32_t(g.deep), cellCm, most};
}

} // namespace nemi::terraweave::caverns
