#pragma once
// Traces of those who move, and switches and things of circuits, in Fledge (trails.fdg, switches.fdg). The systems and what is saved are in
// nemilib/world/ImprintTrails.h, ImprintSurfaceTrails.h and CircuitDevices.h.
#include "engine/world/CircuitEcs.h"
#include "engine/world/ImprintEcs.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::imprint {

struct Tracker {
    Entity source=kNullEntity,cell=kNullEntity;
    I lastX=0,lastZ=0,currentX=0,currentZ=0;
    I minimumDistance=25; // centimetres, integer; 0 = always emit once/tick
    I footprint=0,scent=0,residue=0;
    std::uint32_t motionTick=UINT32_MAX;
    std::uint32_t emittedTick=UINT32_MAX;
    bool initialized=false,enabled=true;
};
bool valid(const Tracker& v);
// Traces of all who were sampled in this tick. False, and nothing changes, if a tracker, its source or its cell is not sound.
bool stampMotion(World& world, std::uint32_t tick);

// What a tracker on a planet does in a tick, and in which row of the cells.
enum class Follow : std::int32_t { Skip = 0, Lost = 1, Takes = 2 };
struct Follows {
    bool good = false;
    std::vector<std::int32_t> does, takes;
};
// `seen`: the last tick of each tracker; `spot`: the cell of the ground under its source, -1 for none; `lies`: the cell of
// the ground under each row of the trace cells. Nothing changes.
Follows followOnGround(const World& world, std::span<const Tracker> trackers, std::span<const std::int64_t> seen, std::span<const std::int32_t> spot,
                       std::span<const std::int32_t> lies, std::uint32_t tick);
// Tracker `who[k]` leaves its traces in row `rows[k]` of the cells.
void leaveTraces(World& world, std::span<const Tracker> trackers, std::span<const std::int32_t> who, std::span<const std::int32_t> rows);

} // namespace nemi::imprint

namespace nemi::circuit {

enum class DeviceKind:std::uint8_t {
    Generic=0,Light=1,Door=2,Motor=3,Pump=4,Alarm=5
};
struct Switch {
    Entity node=kNullEntity;
    bool closed=false,enabled=true;
};
// Bind any game object to a CIRCUIT node. Active is a derived ECS
// result, not a second door/light transform or renderer state.
struct Device {
    Entity node=kNullEntity;
    DeviceKind kind=DeviceKind::Generic;
    bool requireSignal=true,enabled=true;
    bool active=false,valid=false;
    std::uint32_t sampledTick=UINT32_MAX;
    std::uint32_t changedTick=UINT32_MAX;
    std::uint32_t transition=0;
};
// Switches drive their nodes. False, and nothing changes, if two of them have one node.
bool synchronizeSwitches(World& world);
// Which things run, from the nodes as CIRCUIT left them in this tick.
bool updateDevices(World& world, std::uint32_t tick);

} // namespace nemi::circuit
