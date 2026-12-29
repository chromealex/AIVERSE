// Stage 87: host-owned, deterministic fracture -> rooted-plant fall ledger.
// Lives outside PHYSIS core. Simulation + World own save/rollback; Box3D is
// only a reconstructed consumer. This is not NEREID water or Terra soil logic.
// Which record counts is decided in Fledge: engine/fledge/plant_falls.fdg.
#pragma once
#include "engine/physis/PhysisFractureDelivery.h"
#include "engine/sim/Simulation.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <compare>
#include <limits>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::world {

struct NatureFallPlantId {
    std::uint32_t speciesId = 0;
    std::uint64_t plantKey = 0;
    constexpr auto operator<=>(const NatureFallPlantId&) const = default;
};

// The stable TerraWeave plant a rooted-plant entity stands for: a component on that entity (ECS-only E2.4;
// formerly a sorted binding vector in NatureFallHostState). It leaves with the entity.
struct NatureFallPlant {
    NatureFallPlantId plant{};
};

struct NatureFallRecord {
    std::uint64_t entityPacked = 0;
    std::uint64_t climateTick = 0;
    std::uint64_t eventKey = 0;
    NatureFallPlantId plant{};
    // TerraWeave PlantFallEvent payload, stored as exact integers. No float.
    std::uint8_t habit = 0; // 0 tree, 1 shrub, never 2 grass
    std::int64_t xCm = 0, zCm = 0;
    std::int32_t plantedHeightCm = 0;
    std::int32_t directionXPermille = 0, directionZPermille = 0;
    std::uint32_t supportPermille = 0, exposedCm = 0;
    std::uint64_t soilRevision = 0;
    bool active = true; // false after a trusted repair/replant
};

struct NatureFallHostState {
    static constexpr std::size_t kMaxBindings = 8192;
    static constexpr std::size_t kMaxRecords = 32768;
    std::uint64_t revision = 0;
    std::vector<NatureFallRecord> records;  // sorted by (entity,tick,key)
};

inline void io(Archive& a, NatureFallPlantId& value) {
    a(value.speciesId, value.plantKey);
}
inline void io(Archive& a, NatureFallPlant& value) {
    a(value.plant);
}
const NatureFallPlantId* natureFallPlantOf(const World& world, Entity entity);
// Load check: each component names a real plant and no plant is bound to two entities.
bool natureFallPlantsValid(const World& world, std::string& why);
inline void io(Archive& a, NatureFallRecord& value) {
    a(value.entityPacked, value.climateTick, value.eventKey, value.plant,
      value.habit, value.xCm, value.zCm, value.plantedHeightCm,
      value.directionXPermille, value.directionZPermille,
      value.supportPermille, value.exposedCm, value.soilRevision, value.active);
}
bool natureFallValid(const NatureFallRecord& r);
// By entity, tick and event.
bool natureFallRecordLess(const NatureFallRecord& a, const NatureFallRecord& b);
// Sound records in their order, and no plant lies twice.
bool natureFallsValid(const std::vector<NatureFallRecord>& records);
// The way of a stem in permille of its stronger axis under a force in 65536ths of a newton; without one it falls where the roots let go.
std::pair<std::int32_t, std::int32_t> natureFallWay(std::int64_t forceX, std::int64_t forceZ, std::int32_t rootX, std::int32_t rootZ);

// Dedicated bounded v1 resource. Defaults OFF: an opt-in game must explicitly
// register this before the persistent ECS registry is sealed in setup().
inline void io(Archive& a, NatureFallHostState& value) {
    a(value.revision);
    std::uint32_t count = a.count(value.records.size(), 76);
    if (count > NatureFallHostState::kMaxRecords) { a.fail(); return; }
    if (!a.writing()) value.records.resize(count);
    for (auto& item : value.records) {
        if (!a.ok()) return;
        a(item);
    }
    if (!a.writing() && a.ok() && !natureFallsValid(value.records)) a.fail();
}

void installNatureFallHost(Simulation& sim);

// A binding is a generation-safe ECS Entity -> TerraWeave stable plant key.
// One active entity may not claim a plant already bound to another entity.
bool bindNatureFallPlant(World& world, Entity entity, NatureFallPlantId plant);

// Release a generation-safe association after a game object is removed or
// a plant is replaced. Never detach an object with an active fall record:
// the host must durably repair/transfer that record first.
bool unbindNatureFallPlant(World& world, Entity entity);

// Returns true only when the record is already stored in the authoritative
// World resource. Invoke within the PHYSIS dispatcher sink. The enclosing
// committed World save/snapshot is the durable record, NOT a Box3D body.
// Physical reconciliation must run in a separate post-tick owner barrier.
physis::NatureFractureDisposition stageNatureFall(World& world, const physis::NatureFractureEvent& source, const NatureFallRecord& record);

// Call after PHYSIS rearm succeeded and the game has committed the repaired
// rooted-plant state. Tombstones remain for replay/deduplication; Box3D's
// derived body is removed by reconcile, not by authoritative simulation.
bool retireNatureFall(World& world, Entity entity, std::uint64_t key, std::uint64_t tick);

// The host may trim retired tombstones only AFTER its maximum rollback,
// replay, replication and checkpoint horizon has passed. Never prune active
// falls. Bounded work also protects large-world save sizes.
std::size_t pruneNatureFallHistory(World& world, std::uint64_t beforeTick, std::size_t maxRemove = 256);

} // namespace nemi::world
