#pragma once
// PHYSIS snow columns; the rules are in Fledge (snow.fdg). No ECS, renderer, terrain or water dependency.
// Fixed Q47.16 metres of water equivalent (SWE) and geometrical snow depth.
// Transport primitive is topology-neutral, but conserves SWE only between
// equal-area columns. Unequal-area/planet volume transport needs its own
// explicit area-aware host policy, never a global XZ projection.
#include "../core/Fixed.h"
#include "engine/fledge/Weather.h"
#include <array>
#include <bit>
#include <cstdint>

namespace nemi::physis {

struct SnowpackConfig {
    uint32_t tickRate=60;
    uint32_t snowfallMmPerHour=8; // SWE at normalized snowfall intensity 1
    uint32_t meltMmPerHourPerC=2; // SWE per positive degree above freezing
    uint32_t compactMmPerHour=1;  // geometrical depth loss, mass unchanged
    uint32_t driftMmPerHour=15;   // SWE at full wind/mobility
    uint32_t freshDensityPermille=120; // relative to liquid-water density
    uint32_t packedDensityPermille=600;
    uint32_t windStartMps=5,windFullMps=20;
    bool operator==(const SnowpackConfig&) const = default;
};
constexpr Real snowpackMaxSWE=Real::fromInt(10);
constexpr uint32_t snowpackMaxCells=262144;

inline bool validSnowpackConfig(const SnowpackConfig& c) noexcept {
    return c.tickRate>=1&&c.tickRate<=1000&&
        c.snowfallMmPerHour<=100000&&c.meltMmPerHourPerC<=100000&&
        c.compactMmPerHour<=100000&&c.driftMmPerHour<=100000&&
        c.freshDensityPermille>=50&&c.packedDensityPermille<=900&&
        c.freshDensityPermille<c.packedDensityPermille&&
        c.windStartMps<c.windFullMps&&c.windFullMps<=100;
}
struct SnowpackLayer {
    Real depth{}; // actual geometrical thickness, not optical depth
    int64_t snowfallCarry=0,meltCarry=0,compactCarry=0,driftCarry=0;
    Real snowfallAccepted{},snowfallRejected{},meltedSWE{};
    uint64_t lastTick=0; // completed PHYSIS climate tick; 0 = not yet stepped
    bool operator==(const SnowpackLayer&) const = default;
};
struct SnowpackState {
    SnowpackConfig config{};
    uint64_t lastTick=0;
};
struct SnowColumn {
    Real swe{},depth{};
    bool operator==(const SnowColumn&) const = default;
};
struct SnowpackInput {
    Real snowfall{};       // normalized PHYSIS precipitation
    Real aboveFreezing{};  // Celsius relative to local material freezing point
    Real windSpeed{};      // dominant local horizontal component, m/s
};

// The config as the nine numbers of snow.fdg, in its order.
inline std::array<uint32_t,9> snowRules(const SnowpackConfig& c) noexcept {
    static_assert(sizeof(SnowpackConfig)==9*sizeof(uint32_t));
    return std::bit_cast<std::array<uint32_t,9>>(c);
}
inline Real snowDepthFor(Real swe,uint32_t density) { return fledge::snowDepth(swe,density); }
inline Real snowDensity(SnowColumn a) { return fledge::snowPart(a.swe,a.depth); }
inline void normalizeSnowDepth(SnowColumn& a,const SnowpackConfig& c) { a.depth=fledge::fittedSnow(a.swe,a.depth,snowRules(c)); }
inline bool validSnowLayer(Real swe,const SnowpackLayer& l,const SnowpackConfig& c) {
    const std::array<Real,5> column{swe,l.depth,l.snowfallAccepted,l.snowfallRejected,l.meltedSWE};
    const std::array<int64_t,4> rest{l.snowfallCarry,l.meltCarry,l.compactCarry,l.driftCarry};
    const std::array<uint8_t,1> live{1};
    return fledge::soundSnow<Real>(column,rest,live,snowRules(c));
}
inline bool validSnowColumn(SnowColumn a,const SnowpackConfig& c) { return validSnowLayer(a.swe,{.depth=a.depth},c); }

// Precondition: validated config/column/carries. Excess whole-quantum snowfall at the safety cap is
// reported, not silently counted as accumulated mass. Returns the SWE that the wind can take.
inline Real advanceSnowColumn(SnowColumn& a,SnowpackLayer& l,SnowpackInput input,const SnowpackConfig& c) {
    std::array<Real,5> column{a.swe,a.depth,l.snowfallAccepted,l.snowfallRejected,l.meltedSWE};
    std::array<int64_t,4> rest{l.snowfallCarry,l.meltCarry,l.compactCarry,l.driftCarry};
    const Real request=fledge::stepSnow<Real>(column,rest,input.snowfall,input.aboveFreezing,input.windSpeed,snowRules(c));
    a={column[0],column[1]};
    l={column[1],rest[0],rest[1],rest[2],rest[3],column[2],column[3],column[4],l.lastTick};
    return request;
}
} // namespace nemi::physis
