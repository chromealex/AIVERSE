#include "engine/world/ProcessTrails.h"
#include "engine/core/Staged.h"
#include <bit>

namespace nemi {
using namespace fledge::detail;
using fledge::owners;
using fledge::rows;
using fledge::slots;
namespace {
template <class T> Items held(Pool<T>* pool) { return items(pool ? pool->values() : std::span<T>()); }
template <class T> void allTouched(World& world, std::size_t many) {
    std::vector<std::int32_t> all(many);
    std::iota(all.begin(), all.end(), 0);
    world.columnTouched<T>(all);
}
template <class T> std::size_t many(const Pool<T>* pool) { return pool ? pool->size() : 0; }
constexpr std::size_t kMostRows = 8192; // trackers, switches, things
} // namespace

namespace imprint {
static_assert(sizeof(Tracker) == sizeof(::TraceTracker) && offsetof(Tracker, residue) == offsetof(::TraceTracker, residue) &&
              offsetof(Tracker, emittedTick) == offsetof(::TraceTracker, stamped) && offsetof(Tracker, enabled) == offsetof(::TraceTracker, on));

bool valid(const Tracker& v) { return nemi_fdg_trails_sound(std::bit_cast<::TraceTracker>(v)); }
bool stampMotion(World& world, std::uint32_t tick) {
    const auto* trackers = world.readColumn<Tracker>();
    const auto* cells = world.readColumn<Cell>();
    if (many(trackers) > kMostRows) return false;
    const auto ready = nemi_fdg_trails_ready(rows(trackers), slots(cells), owners(cells), rows(cells), view(world.generations()), fledge::flags(world.livingFlags()), tick);
    if (ready != fledge::Changed) return ready != fledge::Refused;
    auto* next = world.writeColumn<Tracker>();
    auto* under = many(cells) ? world.writeColumn<Cell>() : nullptr;
    std::vector<std::int32_t> touched(next->size());
    touched.resize(std::size_t(nemi_fdg_trails_stamp(held(next), slots(under), owners(under), held(under), tick, items(std::span(touched)))));
    allTouched<Tracker>(world, next->size());
    world.columnTouched<Cell>(touched);
    return true;
}
Follows followOnGround(const World& world, std::span<const Tracker> trackers, std::span<const std::int64_t> seen, std::span<const std::int32_t> spot,
                       std::span<const std::int32_t> lies, std::uint32_t tick) {
    const auto* cells = world.readPool<Cell>();
    Follows out;
    out.does.resize(trackers.size());
    out.takes.resize(trackers.size());
    const ThreadMemory memory;
    out.good = nemi_fdg_trails_follow(items(trackers), items(seen), items(spot), slots(cells), owners(cells), rows(cells), items(lies), tick,
                                      items(std::span(out.does)), items(std::span(out.takes)));
    return out;
}
void leaveTraces(World& world, std::span<const Tracker> trackers, std::span<const std::int32_t> who, std::span<const std::int32_t> at) {
    if (who.empty()) return;
    nemi_fdg_trails_leave(held(world.writeColumn<Cell>()), items(trackers), items(who), items(at));
    world.columnTouched<Cell>(at);
}
} // namespace imprint

namespace circuit {
static_assert(sizeof(Switch) == sizeof(::CircuitSwitch) && offsetof(Switch, enabled) == offsetof(::CircuitSwitch, on));
static_assert(sizeof(Device) == sizeof(::CircuitDevice) && offsetof(Device, requireSignal) == offsetof(::CircuitDevice, needs_signal) &&
              offsetof(Device, valid) == offsetof(::CircuitDevice, sound) && offsetof(Device, sampledTick) == offsetof(::CircuitDevice, tick) &&
              offsetof(Device, transition) == offsetof(::CircuitDevice, turns));

bool synchronizeSwitches(World& world) {
    const auto* switches = world.readColumn<Switch>();
    if (many(switches) > kMostRows) return false;
    if (!many(switches) || !many(world.readColumn<Node>())) return true;
    std::vector<std::int32_t> touched(switches->size());
    auto* nodes = world.writeColumn<Node>();
    const ThreadMemory memory;
    const auto driven = nemi_fdg_switches_drive(rows(switches), slots(nodes), owners(nodes), held(nodes), items(std::span(touched)));
    if (driven < 0) return false;
    touched.resize(std::size_t(driven));
    world.columnTouched<Node>(touched);
    return true;
}
bool updateDevices(World& world, std::uint32_t tick) {
    const auto* devices = world.readColumn<Device>();
    const auto* nodes = world.readColumn<Node>();
    if (many(devices) > kMostRows) return false;
    const auto ready = nemi_fdg_devices_ready(rows(devices), slots(nodes), owners(nodes), rows(nodes), tick);
    if (ready != fledge::Changed) return ready != fledge::Refused;
    auto* next = world.writeColumn<Device>();
    nemi_fdg_devices_update(held(next), slots(nodes), owners(nodes), rows(nodes), tick);
    allTouched<Device>(world, next->size());
    return true;
}
} // namespace circuit
} // namespace nemi
