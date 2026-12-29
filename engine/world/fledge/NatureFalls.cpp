// The C++ side of plant_falls.fdg: the ledger of plants that nature has broken.
#include "engine/fledge/Call.h"
#include "engine/world/PhysisNatureFallHost.h"
#include <cstddef>
#include <tuple>

namespace nemi::world {

using namespace fledge::detail;

namespace {

// The words that plant_falls.fdg reads.
using R = NatureFallRecord;
static_assert(sizeof(R) == 104 && offsetof(R, climateTick) == 8 && offsetof(R, eventKey) == 16 && offsetof(R, plant.speciesId) == 24 && offsetof(R, plant.plantKey) == 32 &&
              offsetof(R, habit) == 40 && offsetof(R, xCm) == 48 && offsetof(R, zCm) == 56 && offsetof(R, plantedHeightCm) == 64 && offsetof(R, directionXPermille) == 68 &&
              offsetof(R, directionZPermille) == 72 && offsetof(R, supportPermille) == 76 && offsetof(R, exposedCm) == 80 && offsetof(R, soilRevision) == 88 && offsetof(R, active) == 96);

fl_arr_u32 words(const NatureFallRecord* first, std::size_t count) {
    return {reinterpret_cast<std::uint32_t*>(const_cast<NatureFallRecord*>(first)), std::int64_t(count * (sizeof(R) / 4))};
}
fl_arr_u32 words(const std::vector<NatureFallRecord>& all) { return words(all.data(), all.size()); }

const NatureFallHostState& ledger(const World& world) {
    const auto* state = world.resourceConst<NatureFallHostState>();
    if (!state) throw std::logic_error("nature fall host not installed");
    return *state;
}

void countUp(std::uint64_t& revision) {
    if (revision == UINT64_MAX) throw std::overflow_error("nature fall host revision overflow");
    ++revision;
}

} // namespace

const NatureFallPlantId* natureFallPlantOf(const World& world, Entity entity) {
    const auto* bound = world.tryGetConst<NatureFallPlant>(entity);
    return bound ? &bound->plant : nullptr;
}

bool natureFallPlantsValid(const World& world, std::string& why) {
    std::vector<RootId> plants;
    world.eachExistingConst<NatureFallPlant>([&](Entity, const NatureFallPlant& b) { plants.push_back({.key = b.plant.plantKey, .species = b.plant.speciesId}); });
    const SmallMemory memory;
    const bool ok = nemi_fdg_falls_plants(items(std::span(plants)));
    if (!ok) why = "nature fall: empty or duplicate rooted plant binding";
    return ok && plants.size() <= NatureFallHostState::kMaxBindings;
}

bool natureFallValid(const NatureFallRecord& r) { return nemi_fdg_falls_one(words(&r, 1), kNullEntity.packed()); }

bool natureFallRecordLess(const NatureFallRecord& a, const NatureFallRecord& b) {
    return std::tie(a.entityPacked, a.climateTick, a.eventKey) < std::tie(b.entityPacked, b.climateTick, b.eventKey);
}

bool natureFallsValid(const std::vector<NatureFallRecord>& records) {
    const ThreadMemory memory;
    return nemi_fdg_falls_sound(words(records), kNullEntity.packed());
}

std::pair<std::int32_t, std::int32_t> natureFallWay(std::int64_t forceX, std::int64_t forceZ, std::int32_t rootX, std::int32_t rootZ) {
    const FallWay w = nemi_fdg_falls_way(forceX, forceZ, rootX, rootZ);
    return {w.x, w.z};
}

void installNatureFallHost(Simulation& sim) {
    // v2: the plant bindings moved out of the resource into NatureFallPlant components (ECS-only E2.4).
    sim.registerPersistentResource<NatureFallHostState>("world.physis_nature_fall", 2);
    sim.registerPersistentComponent<NatureFallPlant>("world.physis_nature_fall_plant", 1);
    // Corrupt imported state must never alias one rooted plant to several entities (duplicate physical bodies).
    sim.addPersistentLoadValidator("world.physis_nature_fall_plant", natureFallPlantsValid);
    if (!sim.world().resourceConst<NatureFallHostState>()) sim.world().setResource<NatureFallHostState>(NatureFallHostState{});
}

bool bindNatureFallPlant(World& world, Entity entity, NatureFallPlantId plant) {
    if (!world.alive(entity) || !plant.speciesId || !plant.plantKey) return false;
    (void)ledger(world);
    if (const auto* bound = natureFallPlantOf(world, entity)) return *bound == plant;
    bool taken = false;
    world.eachExistingConst<NatureFallPlant>([&](Entity, const NatureFallPlant& b) { taken = taken || b.plant == plant; });
    if (taken || world.countExisting<NatureFallPlant>() >= NatureFallHostState::kMaxBindings) return false;
    std::uint64_t revision = ledger(world).revision;
    countUp(revision);
    world.add<NatureFallPlant>(entity, NatureFallPlant{plant});
    world.resource<NatureFallHostState>()->revision = revision;
    return true;
}

bool unbindNatureFallPlant(World& world, Entity entity) {
    const auto& state = ledger(world);
    if (!natureFallPlantOf(world, entity) || nemi_fdg_falls_of(words(state.records), entity.packed())) return false;
    std::uint64_t revision = state.revision;
    countUp(revision);
    world.remove<NatureFallPlant>(entity);
    world.resource<NatureFallHostState>()->revision = revision;
    return true;
}

physis::NatureFractureDisposition stageNatureFall(World& world, const physis::NatureFractureEvent& source, const NatureFallRecord& record) {
    using physis::NatureFractureDisposition;
    if (!world.alive(source.entity) || !natureFallValid(record) || record.entityPacked != source.entity.packed() || record.eventKey != source.eventKey ||
        record.climateTick != source.climateTick || !record.active)
        return NatureFractureDisposition::Retry;
    const auto* box = static_cast<const World&>(world).tryGetConst<physis::NatureFractureOutboxComponent>(source.entity);
    const auto& state = ledger(world);
    if (!box || box->delivery != physis::NatureFractureDelivery::Pending || box->eventKey != source.eventKey || box->climateTick != source.climateTick)
        return NatureFractureDisposition::Retry;
    const auto* binding = natureFallPlantOf(world, source.entity);
    if (!binding || *binding != record.plant) return NatureFractureDisposition::Retry;
    // -1: not now, -2: this very record is there already, else its place.
    const int place = nemi_fdg_falls_placed(words(state.records), words(&record, 1), int(NatureFallHostState::kMaxRecords));
    if (place == -2) return NatureFractureDisposition::DurablyCommitted;
    if (place < 0) return NatureFractureDisposition::Retry;
    auto updated = state;
    updated.records.insert(updated.records.begin() + place, record);
    countUp(updated.revision);
    world.setResource<NatureFallHostState>(std::move(updated));
    return NatureFractureDisposition::DurablyCommitted;
}

bool retireNatureFall(World& world, Entity entity, std::uint64_t key, std::uint64_t tick) {
    const auto& state = ledger(world);
    const NatureFallRecord lookup{entity.packed(), tick, key};
    const int at = nemi_fdg_falls_lying(words(state.records), words(&lookup, 1));
    if (at < 0) return false;
    const auto* box = static_cast<const World&>(world).tryGetConst<physis::NatureFractureOutboxComponent>(entity);
    if (!world.alive(entity) || !box || box->delivery != physis::NatureFractureDelivery::Empty || box->eventKey != key || box->climateTick != tick) return false;
    auto updated = state;
    updated.records[std::size_t(at)].active = false;
    countUp(updated.revision);
    world.setResource<NatureFallHostState>(std::move(updated));
    return true;
}

std::size_t pruneNatureFallHistory(World& world, std::uint64_t beforeTick, std::size_t maxRemove) {
    if (maxRemove == 0 || maxRemove > 4096) throw std::invalid_argument("nature fall prune budget 1..4096");
    const auto& state = ledger(world);
    const SmallMemory memory;
    const auto old = nemi_fdg_falls_old(words(state.records), beforeTick, int(maxRemove));
    if (!old.len) return 0;
    NatureFallHostState next{state.revision, {}};
    next.records.reserve(state.records.size() - std::size_t(old.len));
    std::int64_t gone = 0;
    for (std::size_t i = 0; i < state.records.size(); ++i) {
        if (gone < old.len && old.ptr[gone] == int(i)) ++gone;
        else next.records.push_back(state.records[i]);
    }
    countUp(next.revision);
    world.setResource<NatureFallHostState>(std::move(next));
    return std::size_t(gone);
}

} // namespace nemi::world
