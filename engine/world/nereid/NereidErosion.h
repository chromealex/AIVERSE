// Nemi NEREID: deterministic shoreline erosion/deposition policy.
// Pure authoritative fixed/integer mechanics. The host samples ECS water
// on a completed simulation tick, updates its terrain owner and schedules
// collider/navmesh/visual dirty regions. This module never mutates an ECS
// world, WorldScene, render buffers or gameplay from a worker thread.
#pragma once
#include "NereidWater.h"
#include "engine/fledge/Water.h"
#include <array>
#include <cstdint>
#include <stdexcept>

namespace nemi::lib::nereid {

enum class ShoreSoil : uint8_t {
    Sand=0, Silt=1, Loam=2, Clay=3, Gravel=4, Rock=5
};

// Values are per terrain sample (equal-area cells). "suspended" represents
// sediment temporarily held in that cell's water column; erosion/deposition
// transfers *the same centimetre-equivalent volume* between earth and water.
struct ShoreErosionCell {
    ShoreSoil soil=ShoreSoil::Loam;
    int32_t groundCm=0;
    int32_t bedrockCm=-20000; // ground may never fall below this plane
    uint32_t suspendedCm=0;   // 0..1e6 for bounded mass accounting
    uint32_t erosionCarryMilliCm=0;    // 0..999; preserves sub-cm progress
    uint32_t depositionCarryMilliCm=0; // 0..999
    uint32_t rootBindingPermille=0;    // vegetation root reinforcement 0..1000
};

// This is a *snapshot* produced by NEREID's existing WaterSample query.
// "contactPermille" must be zero outside the real wet bank/splash zone.
// The same surface X/Z may erode at a bank and deposit in a quiet backwater.
// No camera/time/FP source determines simulation results.
struct ShoreErosionForcing {
    Vec3 flow{};              // existing NEREID fixed metres per second
    uint32_t waveEnergyPermille=0; // 0..1000, optional host PHYSIS forcing
    uint32_t wetContactPermille=0; // 0..1000, wet bank fraction
    uint32_t bankSlopePermille=0;  // 0..8000, rise/run
    // Independent from tree/shrub ROOTS. Recovered grass cover, litter and
    // biological crust shield the topsoil from surface shear/wave splash,
    // but do NOT give grass physical anchor roots.
    uint32_t surfaceShieldPermille=0; // 0..1000, stage64 opt-in
};

struct ShoreErosionSettings {
    uint32_t maxCutCmPerStep=8;         // <=100 cm
    uint32_t maxDepositCmPerStep=8;     // <=100 cm
    uint32_t ratePermille=1000;         // speed multiplier, <=10000
};

struct ShoreErosionResult {
    ShoreErosionCell cell{};
    uint32_t removedCm=0;
    uint32_t depositedCm=0;
    bool changed=false;
};

inline fledge::ShoreNumbers shoreNumbers(const ShoreErosionForcing& f,const ShoreErosionSettings& s,uint32_t dtMs) {
    return {int32_t(f.waveEnergyPermille),int32_t(f.wetContactPermille),int32_t(f.bankSlopePermille),int32_t(f.surfaceShieldPermille),
            int32_t(s.maxCutCmPerStep),int32_t(s.maxDepositCmPerStep),int32_t(s.ratePermille),int32_t(dtMs)};
}
inline std::array<int32_t,7> shorePlace(const ShoreErosionCell& c) {
    return {int32_t(c.soil),c.groundCm,c.bedrockCm,int32_t(c.suspendedCm),int32_t(c.erosionCarryMilliCm),
            int32_t(c.depositionCarryMilliCm),int32_t(c.rootBindingPermille)};
}
inline void validateShoreErosion(const ShoreErosionCell& cell,
                                const ShoreErosionForcing& forcing,
                                const ShoreErosionSettings& settings) {
    if(!fledge::goodShore(shorePlace(cell),shoreNumbers(forcing,settings,1)))
        throw std::invalid_argument("NEREID invalid shore erosion parameters");
}

// Fixed m/s as a cheap measure of the current in cm/s, at most 50000.
inline uint32_t shoreFlowSpeedCmPerSec(Vec3 flow) { return fledge::shoreSpeed(q16(flow.x),q16(flow.z)); }

// One bounded deterministic simulation tick, dtMs 1..1000. A suspended
// sediment unit is exactly one ground centimetre of equal sample area.
// There is intentionally no authoritative claim of fluid dynamics here:
// currents/waves originate in existing NEREID/PHYSIS components, and this
// conservative bank material policy adds terrain deformation to a host ECS
// system once per simulation tick. A callback/adapter commits results.
inline ShoreErosionResult erodeShore(const ShoreErosionCell& source,
                                    const ShoreErosionForcing& forcing,
                                    uint32_t dtMs,
                                    ShoreErosionSettings settings={}) {
    validateShoreErosion(source,forcing,settings);
    if(dtMs==0 || dtMs>1000)
        throw std::invalid_argument("NEREID shore erosion timestep");
    auto place=shorePlace(source);
    const int32_t cut=fledge::erodeShore(place,shoreNumbers(forcing,settings,dtMs),q16(forcing.flow.x),q16(forcing.flow.z));
    return {{source.soil,place[1],place[2],uint32_t(place[3]),uint32_t(place[4]),uint32_t(place[5]),uint32_t(place[6])},
            uint32_t(cut>0?cut:0),uint32_t(cut<0?-cut:0),cut!=0};
}

} // namespace nemi::lib::nereid
