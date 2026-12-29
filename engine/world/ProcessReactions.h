#pragma once
// What people do once they know something, what flames do to the gas around them, how gravity and warmth move gas, grains and soft bodies: in
// Fledge (society.fdg, aether.fdg, local_pull.fdg). The systems and what is saved are in nemilib/world/SocietyNpcTriggers.h, AetherPhysisBridge.h,
// AetherPhysisStratification.h and WorldProcessGravity.h.
#include "engine/physis/PhysisDisasters.h"
#include "engine/world/AetherEcs.h"
#include "engine/world/SocietyEcs.h"
#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace nemi::society {

inline constexpr std::size_t kMaxTriggers=16384;
enum class TriggerMode:std::uint8_t {
    AllTopics=0,AnyTopic=1,NoTopics=2
};
struct NpcTrigger {
    Entity person=kNullEntity;
    Mask topics=0;
    std::uint32_t actionId=0;   // project-defined route/behavior/quest action
    TriggerMode mode=TriggerMode::AllTopics;
    bool enabled=true,once=true;
    bool active=false,fired=false;
    std::uint32_t sampledTick=UINT32_MAX;
    std::uint32_t changedTick=UINT32_MAX;
    std::uint32_t transition=0;
};
bool valid(const NpcTrigger& t);
bool evaluate(TriggerMode mode,Mask knowledge,Mask topics);
// Called after society.knowledge has completed the same tick. A newly
// learned topic can drive an explicit behavior transition. A one-shot
// trigger stays fired through save/load; rollback restores original flag.
bool updateNpcTriggers(World& world,std::uint32_t tick);

} // namespace nemi::society

namespace nemi::aether {

struct FireCoupling {
    Mass oxygenConsumedAtFullFire=0;
    Mass smokeProducedAtFullFire=0;
    std::uint64_t processedClimateTick=std::numeric_limits<std::uint64_t>::max();
    bool enabled=true;
};
// Call after PHYSIS environmental update and AETHER transport. One cell can
// attach BOTH GasCell and PHYSIS HazardCell. Does not modify fire strength:
// turning off fire when oxygen runs out needs an explicit PHYSIS authority API.
// This coupling is a mass conversion heuristic, not combustion chemistry.
// Returns false transactionally on invalid authoring, leaving World unchanged.
bool applyPhysisFire(World& world);

struct StratificationSettings {
    // Effective buoyancy, not molecular density: positive rises opposite
    // gravity, negative settles along it. Units are gameplay permille.
    std::array<int32_t,3> buoyancyPermille{350,-350,0};
    int32_t thermalPerDegree=5;
    int32_t referenceCelsius=20;
};
namespace stratification_detail {
struct Sample {
    Vec3 position{},gravity{};
    int body=-1;
    std::optional<Real> temperature;
};
// What is added to the difference of the two cells of each open way, in thousandths of their mean. `samples`: of each cell that an open way
// has. False if a way goes from one planet to another.
bool leans(const Ways& ways,std::span<const std::optional<Sample>> samples,const StratificationSettings& settings,std::vector<Mass>& lean);
// The difference that moves gas, for diagnostics (Studio). `forward`: the first cell comes first in the order of entities.
Mass effectiveHead(size_t kind,const Sample& a,const Sample& b,Mass from,Mass to,bool forward,const StratificationSettings& settings);
} // namespace stratification_detail

} // namespace nemi::aether

namespace nemi::lib::worldprocess {

// `local`: east, up and south of the frame of a place.
bool validLocalGravity(Vec3 local);
// GRANULAR's legacy field is a 2D vertical section: +x east, +row down.
// Quantize the in-plane acceleration to the dominant cardinal direction.
// No motion below the dead zone. The out-of-plane component is not simulated.
enum class GravityAxis {None,Down,Up,Left,Right};
std::optional<GravityAxis> granularGravityAxis(Vec3 local,Real deadZone=Real::fromRatio(1,100));
// The push of a tick, east, up and south, or nothing if something is out of bounds.
std::optional<std::array<std::int64_t,3>> localPush(Vec3 local,Real impulseScale);

} // namespace nemi::lib::worldprocess
