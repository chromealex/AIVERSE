#pragma once
// PHYSIS snow column reference. No ECS, renderer, terrain or water dependency.
// Fixed Q47.16 metres of water equivalent (SWE) and geometrical snow depth.
// Transport primitive is topology-neutral, but conserves SWE only between
// equal-area columns. Unequal-area/planet volume transport needs its own
// explicit area-aware host policy, never a global XZ projection.
#include "../core/Fixed.h"
#include <cstdint>

namespace aiverse::physis {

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
constexpr Fixed snowpackMaxSWE=Fixed::fromInt(10);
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
    Fixed depth{}; // actual geometrical thickness, not optical depth
    int64_t snowfallCarry=0,meltCarry=0,compactCarry=0,driftCarry=0;
    Fixed snowfallAccepted{},snowfallRejected{},meltedSWE{};
    uint64_t lastTick=0; // completed PHYSIS climate tick; 0 = not yet stepped
    bool operator==(const SnowpackLayer&) const = default;
};
struct SnowpackState {
    SnowpackConfig config{};
    uint64_t lastTick=0;
};
struct SnowColumn {
    Fixed swe{},depth{};
    bool operator==(const SnowColumn&) const = default;
};
struct SnowpackInput {
    Fixed snowfall{};       // normalized PHYSIS precipitation
    Fixed aboveFreezing{};  // Celsius relative to local material freezing point
    Fixed windSpeed{};      // dominant local horizontal component, m/s
};
struct SnowTransfer { Fixed swe{},depth{}; };

constexpr int64_t snowRateDenominator(const SnowpackConfig& c) noexcept {
    return int64_t(3600000)*c.tickRate;
}
// Nonnegative, bounded operands. One raw Fixed unit is 1/65536 metre;
// retain the rational remainder so real mm/hour rates work at 60+ Hz.
inline Fixed snowRate(uint32_t mmPerHour,Fixed factor,int64_t& carry,
                      const SnowpackConfig& c) noexcept {
    const int64_t den=snowRateDenominator(c);
    const int64_t numerator=int64_t(mmPerHour)*factor.raw+carry;
    carry=numerator%den;
    return Fixed::fromRaw(numerator/den);
}
inline Fixed snowDepthFor(Fixed swe,uint32_t density) noexcept {
    return Fixed::fromRaw((swe.raw*1000+int64_t(density)-1)/density);
}
inline Fixed snowProportion(Fixed value,Fixed part,Fixed total) noexcept {
    return total.raw>0?Fixed::fromRaw(value.raw*part.raw/total.raw):Fixed{};
}
inline Fixed snowUnitRatio(Fixed value,Fixed total) noexcept {
    if(total.raw<=0||value.raw<=0)return {};
    if(value>=total)return Fixed::fromInt(1);
    return Fixed::fromRaw(value.raw*Fixed::kOne/total.raw);
}
inline Fixed snowDensity(SnowColumn a) noexcept {
    return snowUnitRatio(a.swe,a.depth);
}
inline void normalizeSnowDepth(SnowColumn& a,const SnowpackConfig& c) noexcept {
    a.depth=fxClamp(a.depth,snowDepthFor(a.swe,c.packedDensityPermille),
                           snowDepthFor(a.swe,c.freshDensityPermille));
}
inline bool validSnowColumn(SnowColumn a,const SnowpackConfig& c) noexcept {
    return a.swe>=Fixed{}&&a.swe<=snowpackMaxSWE&&
        a.depth>=snowDepthFor(a.swe,c.packedDensityPermille)&&
        a.depth<=snowDepthFor(a.swe,c.freshDensityPermille);
}
inline bool validSnowLayer(Fixed swe,const SnowpackLayer& l,const SnowpackConfig& c) noexcept {
    const int64_t den=snowRateDenominator(c);
    const auto carry=[&](int64_t v){return v>=0&&v<den;};
    return validSnowColumn({swe,l.depth},c)&&carry(l.snowfallCarry)&&carry(l.meltCarry)&&
        carry(l.compactCarry)&&carry(l.driftCarry)&&
        l.snowfallAccepted>=Fixed{}&&l.snowfallAccepted<=snowpackMaxSWE&&
        l.snowfallRejected>=Fixed{}&&l.snowfallRejected<=Fixed::fromInt(100)&&
        l.meltedSWE>=Fixed{}&&l.meltedSWE<=snowpackMaxSWE;
}

// Precondition: validated config/column/carries. All rates and temperature
// factors are bounded. Excess whole-quantum snowfall at the safety cap is
// reported, not silently counted as accumulated mass. Melt is actual SWE.
inline Fixed advanceSnowColumn(SnowColumn& a,SnowpackLayer& l,SnowpackInput input,
                               const SnowpackConfig& c) noexcept {
    const auto one=Fixed::fromInt(1);
    const auto potential=snowRate(c.snowfallMmPerHour,fxClamp(input.snowfall,Fixed{},one),l.snowfallCarry,c);
    l.snowfallAccepted=fxMin(potential,snowpackMaxSWE-a.swe);
    l.snowfallRejected=potential-l.snowfallAccepted;
    a.swe+=l.snowfallAccepted;
    a.depth+=snowDepthFor(l.snowfallAccepted,c.freshDensityPermille);

    const auto warm=fxClamp(input.aboveFreezing,Fixed{},Fixed::fromInt(80));
    if(a.swe>Fixed{}&&warm>Fixed{}){
        const auto demand=snowRate(c.meltMmPerHourPerC,warm,l.meltCarry,c);
        l.meltedSWE=fxMin(demand,a.swe);
        a.depth-=snowProportion(a.depth,l.meltedSWE,a.swe);
        a.swe-=l.meltedSWE;
    }else {l.meltedSWE={};l.meltCarry=0;}

    const auto minDepth=snowDepthFor(a.swe,c.packedDensityPermille);
    if(a.swe>Fixed{}&&a.depth>minDepth){
        const auto demand=snowRate(c.compactMmPerHour,one,l.compactCarry,c);
        a.depth=fxMax(minDepth,a.depth-demand);
    }else l.compactCarry=0;
    normalizeSnowDepth(a,c);
    l.depth=a.depth;

    // Only cold snow drifts; progressively compacted snow is less mobile.
    // Wind and mobility are simple bounded authored proxies, not fluid flow.
    if(a.swe<=Fixed{}||warm>Fixed{}){
        l.driftCarry=0;if(a.swe==Fixed{})l.meltCarry=0;
        return {};
    }
    const auto start=Fixed::fromInt(c.windStartMps),full=Fixed::fromInt(c.windFullMps);
    const auto wind=snowUnitRatio(fxClamp(input.windSpeed,Fixed{},full)-start,full-start);
    const auto fresh=Fixed::fromRatio(c.freshDensityPermille,1000);
    const auto packed=Fixed::fromRatio(c.packedDensityPermille,1000);
    const auto mobility=snowUnitRatio(packed-snowDensity(a),packed-fresh);
    if(wind==Fixed{}||mobility==Fixed{}){l.driftCarry=0;return {};}
    return fxMin(a.swe,snowRate(c.driftMmPerHour,wind*mobility,l.driftCarry,c));
}

// Plan from the donor's frozen post-local-step column, never its incoming
// snow. Destination capacity is based on the current accepted result. One
// call per donor, distinct equal-area columns; caller orders competing edges.
inline SnowTransfer planSnowTransfer(SnowColumn original,SnowColumn destination,
                                     Fixed request) noexcept {
    const auto amount=fxClamp(request,Fixed{},fxMin(original.swe,snowpackMaxSWE-destination.swe));
    return {amount,snowProportion(original.depth,amount,original.swe)};
}
inline void applySnowTransfer(SnowColumn& donor,SnowColumn& receiver,SnowTransfer t) noexcept {
    donor.swe-=t.swe;receiver.swe+=t.swe;
    donor.depth-=t.depth;receiver.depth+=t.depth;
}
} // namespace aiverse::physis
