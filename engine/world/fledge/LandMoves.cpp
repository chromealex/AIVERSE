#include "engine/world/fledge/LandMoves.h"
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveFallenTree.h"
#include "engine/world/TerraWeaveForestMicroNutrients.h"
#include "engine/world/TerraWeaveReplication.h"
#include <cstddef>
#include <exception>
#include <memory>

namespace nemi::fledge {
using namespace terraweave;
using detail::items;
using detail::SmallMemory;
using detail::ThreadMemory;

namespace {
// A function of the caller. What it throws waits here until the Fledge call is over.
template <class Call> struct Question {
    const Call& call;
    std::exception_ptr thrown;
    template <class Answer, class... In> Answer ask(Answer bad, In... in) {
        if (thrown) return bad;
        try {
            return call(in...);
        } catch (...) {
            thrown = std::current_exception();
            return bad;
        }
    }
    void check() const {
        if (thrown) std::rethrow_exception(thrown);
    }
};
PlantId name(const AnchoredPlantId& id) { return {.key = id.key, .species = id.speciesId}; }
} // namespace

std::vector<ShoreCorner> shoreCorners(const ShoreCorners& r, const std::function<WetCorner(int64_t, int64_t)>& water) {
    static_assert(sizeof(ShoreCorner) == sizeof(CornerBank) && offsetof(ShoreCorner, slope) == offsetof(CornerBank, slope) &&
        offsetof(ShoreCorner, wetGroundCm) == offsetof(CornerBank, wet_ground));
    const ThreadMemory memory;
    const auto call = [&](int64_t x, int64_t z) -> CornerWater {
        const auto w = water(x, z);
        return {.surface = w.surfaceCm, .bottom = w.bottomCm, .ground = w.groundCm, .found = w.found};
    };
    using Asked = Question<decltype(call)>;
    Asked asked{call, {}};
    const auto at = [](void* user, int64_t x, int64_t z) -> CornerWater { return static_cast<Asked*>(user)->ask(CornerWater{}, x, z); };
    auto out = detail::copiedAs<ShoreCorner>(nemi_fdg_shore_corners({.west = r.west, .north = r.north, .wide = r.wide, .long_ = r.deep, .side = r.gridCm,
        .splash = r.splashCm, .deepest = r.deepestCm, .shallowest = r.shallowestCm, .least = r.contact, .beds = r.beds}, {at, &asked}));
    asked.check();
    return out;
}

namespace {
ToppledForm form(const FallenPlantBodySpec& s) {
    return {.height = s.heightCm, .radius = s.radiusCm, .size = s.modelScalePermille, .tilt = s.initialTiltMilliDegrees, .spin = s.angularSpeed, .density = s.density,
        .friction = s.friction};
}
} // namespace
bool goodFalling(const FallenPlantBodySpec& s) {
    const SmallMemory memory;
    return nemi_fdg_fallen_good(form(s));
}
FallingBody fallingBody(const PlantFallEvent& f, const FallenPlantBodySpec& s) {
    int32_t x = f.fallDirectionXPermille, z = f.fallDirectionZPermille;
    if (!x && !z) std::tie(x, z) = evenFall(f.id);
    const SmallMemory memory;
    const auto b = nemi_fdg_fallen_body(f.xCm, f.zCm, f.plantedHeightCm, x, z, form(s));
    if (b.fault == 1) throw std::invalid_argument("TerraWeave invalid fall direction");
    if (b.fault) throw std::out_of_range("TerraWeave falling plant exceeds Box3D body bounds");
    return {{b.place.x, b.place.y, b.place.z}, {b.axis.x, b.axis.y, b.axis.z}, {b.spin.x, b.spin.y, b.spin.z}, b.tilt, b.radius, b.half};
}
std::array<int64_t, 4> fallenGround(const std::array<float, 3>& p, const std::array<float, 4>& q, uint32_t heightCm, uint32_t size, uint32_t clearanceCm) {
    const SmallMemory memory;
    const auto g = nemi_fdg_fallen_covers({p[0], p[1], p[2]}, {q[0], q[1], q[2], q[3]}, heightCm, size, int32_t(clearanceCm), kWorldLimitCm);
    if (g.fault == 1) throw std::invalid_argument("TerraWeave invalid fallen body pose");
    if (g.fault) throw std::out_of_range("TerraWeave fallen body navigation extent");
    return {g.x0, g.z0, g.x1, g.z1};
}

uint64_t splitWater(std::vector<ForestDeadwoodWaterCell>& coarse, std::vector<ForestMicroWaterCell>& fine, std::span<const ForestLegacyMicroClaim> claims,
    const std::function<bool(ForestMicroKey)>& wet) {
    static_assert(sizeof(ForestDeadwoodWaterCell) == sizeof(SoilFood) && offsetof(ForestDeadwoodWaterCell, dissolvedUnits) == offsetof(SoilFood, units));
    static_assert(sizeof(ForestMicroWaterCell) == sizeof(WaterFood) && offsetof(ForestMicroWaterCell, dissolvedUnits) == offsetof(WaterFood, units));
    const ThreadMemory memory;
    std::vector<SplitClaim> cells;
    std::vector<WaterFood> shares;
    for (const auto& c : claims) {
        cells.push_back({.x = c.coarseX, .z = c.coarseZ, .shares = int32_t(std::min<size_t>(c.allocations.size(), 65))});
        if (c.allocations.size() > 64) break; // it stops there
        for (const auto& a : c.allocations) shares.push_back({.body = a.key.bodyKey, .x = a.key.x, .z = a.key.z, .units = a.units});
    }
    const auto call = [&](int32_t i) { return wet(ForestMicroKey{shares[size_t(i)].body, shares[size_t(i)].x, shares[size_t(i)].z}); };
    using Asked = Question<decltype(call)>;
    Asked asked{call, {}};
    std::vector<int32_t> taken(coarse.size());
    std::array<uint64_t, 2> report{};
    const auto got = nemi_fdg_wood_split(items(std::span(coarse)), items(std::span(fine)), items(std::span(cells)), items(std::span(shares)),
        {[](void* user, int32_t i) { return static_cast<Asked*>(user)->ask(false, i); }, &asked}, items(std::span(taken)), items(std::span(report)));
    asked.check();
    switch (report[0]) {
    case 0: break;
    case 1: throw std::invalid_argument("TerraWeave duplicate/empty legacy claim");
    case 2: throw std::invalid_argument("TerraWeave unknown legacy 32m water cell");
    case 3: throw std::invalid_argument("TerraWeave invalid/unverified 4m legacy allocation");
    case 4: throw std::invalid_argument("TerraWeave legacy split must conserve entire coarse cell");
    case 5: throw std::overflow_error("TerraWeave legacy claim units");
    default: throw std::length_error("TerraWeave legacy 4m allocation budget");
    }
    fine = detail::copiedAs<ForestMicroWaterCell>(got);
    size_t left = 0;
    for (size_t i = 0; i < coarse.size(); ++i)
        if (!taken[i]) coarse[left++] = coarse[i];
    coarse.resize(left);
    return report[1];
}
std::optional<std::pair<int64_t, int64_t>> nearestWater(int64_t x, int64_t z, uint32_t reach, const std::function<bool(int64_t, int64_t)>& wet) {
    const ThreadMemory memory;
    const auto call = [&](int64_t cx, int64_t cz) { return int32_t(wet(cx, cz)); };
    using Asked = Question<decltype(call)>;
    Asked asked{call, {}};
    const auto n = nemi_fdg_wood_nearest(x, z, int32_t(reach), {[](void* user, int64_t cx, int64_t cz) { return static_cast<Asked*>(user)->ask(-1, cx, cz); }, &asked});
    asked.check();
    if (n.found != 1) return std::nullopt;
    return std::pair{n.x, n.z};
}

const char* newsFault(const TerraWeaveStateDelta& d) {
    static_assert(sizeof(EarthVertexEdit) == sizeof(EarthEdit) && offsetof(EarthVertexEdit, afterCm) == offsetof(EarthEdit, after));
    static constexpr const char* faults[] = {nullptr, "TerraWeave delta budget/revision", "TerraWeave delta has invalid soil revision",
        "TerraWeave unsorted/duplicate earth vertices", "TerraWeave no-op earth delta", "TerraWeave unsorted/duplicate rooted changes",
        "TerraWeave unsorted/duplicate grass changes", "TerraWeave invalid grass delta revision", "TerraWeave unsorted/duplicate fallen changes",
        "TerraWeave invalid falling plant delta", "TerraWeave fall event must accompany uprooted state change"};
    const ThreadMemory memory;
    std::vector<RootNews> roots;
    std::vector<GrassNews> grass;
    std::vector<FallNews> falls;
    roots.reserve(d.rooted.size()), grass.reserve(d.grass.size()), falls.reserve(d.fell.size());
    for (const auto& r : d.rooted) roots.push_back({.id = name(r.id), .fallen = r.fallen, .uprooted = r.support.uprooted});
    for (const auto& g : d.grass) grass.push_back({.key = g.key, .ground = g.earthRevision});
    for (const auto& f : d.fell)
        falls.push_back({.id = name(f.id), .ground = f.sourceSoilRevision, .tick = f.tick, .holds = f.supportPermille, .grass = f.habit == PlantHabit::Grass});
    return faults[nemi_fdg_land_news(items(std::span(d.terrain)), items(std::span(roots)), items(std::span(grass)), items(std::span(falls)),
        int32_t(GrassCoverRegistry::kMaxPatches), d.tick, d.beforeSoilRevision, d.afterSoilRevision)];
}
} // namespace nemi::fledge
