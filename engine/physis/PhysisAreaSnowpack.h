#pragma once
// PHYSIS unequal-area snow columns. Area is quantized cm^2; both water and
// bulk volume use cm^2 * Q47.16 metres (1 unit = 1/(10000*65536) m^3).
// Water volume is the sole conserved snow mass ledger on this topology.
// The planar SWE kernel and its legacy ECS schema are unchanged.
#include "PhysisSnowpack.h"
#include <span>
#include <cstddef>

namespace nemi::physis {
constexpr uint64_t snowMaxAreaCm2=100000000000ull;
constexpr uint64_t snowMaxTotalAreaCm2=1000000000000ull;
constexpr std::size_t snowMaxAreaColumns=4096;
constexpr uint64_t snowWaterCapacity(uint64_t area) noexcept {
    return area*uint64_t(q16(snowpackMaxSWE));
}

// Exact floor(a*b/d), with 0<=b<=d and d>0.
inline uint64_t snowVolumeProportion(uint64_t a,uint64_t b,uint64_t d) { return fledge::snowVolumeShare(a,b,d); }
// Precondition: validated bounds/config.
inline uint64_t snowBulkAtDensity(uint64_t water,uint32_t permille) { return uint64_t(fledge::snowVolumeBulk(int64_t(water),permille)); }
struct AreaSnowColumn {
    uint64_t areaCm2=0,water=0,bulk=0;
    int64_t snowfallCarry=0,meltCarry=0,compactCarry=0,driftCarry=0;
    uint64_t accepted=0,rejected=0,melted=0;
    bool operator==(const AreaSnowColumn&) const = default;
};
// The ten numbers of snow_volume.fdg.
inline std::span<int64_t,10> snowVolume(AreaSnowColumn& c) {
    static_assert(sizeof(AreaSnowColumn)==10*sizeof(int64_t));
    return std::span<int64_t,10>(reinterpret_cast<int64_t*>(&c),10);
}
inline Real areaSnowDensity(const AreaSnowColumn& c) {
    return fromQ16(int64_t(snowVolumeProportion(kQ16One,c.water,c.bulk)));
}
inline Real areaSnowDepth(uint64_t units,uint64_t area) noexcept {
    // Round up at the read-only Q16 column boundary; sub-quantum volumes
    // are still retained exactly in the authoritative volume ledger.
    return area?fromQ16(int64_t(units/area+(units%area!=0))):Real{};
}
inline bool validAreaSnowColumn(AreaSnowColumn a,const SnowpackConfig& c) {
    return validSnowpackConfig(c)&&fledge::soundSnowVolume(snowVolume(a),snowRules(c));
}
inline bool makeAreaSnowColumn(uint64_t area,SnowColumn initial,
                               const SnowpackConfig& c,AreaSnowColumn& out) {
    if(!validSnowpackConfig(c)||!area||area>snowMaxAreaCm2||!validSnowColumn(initial,c))return false;
    AreaSnowColumn next;
    next.areaCm2=area;next.water=area*uint64_t(q16(initial.swe));
    next.bulk=area*uint64_t(q16(initial.depth));
    fledge::fitSnowVolume(snowVolume(next),snowRules(c));
    out=next;return true;
}
inline void normalizeAreaSnowBulk(AreaSnowColumn& a,const SnowpackConfig& c) { fledge::fitSnowVolume(snowVolume(a),snowRules(c)); }

// Same rate/temperature/density policies as the planar model, but apply
// local changes in exact water and bulk volume. Even less than one raw SWE
// quantum of incoming snow can melt; there is no discarded division remainder.
inline uint64_t advanceAreaSnowColumn(AreaSnowColumn& a,SnowpackInput input,const SnowpackConfig& c) {
    return uint64_t(fledge::stepSnowVolume(snowVolume(a),input.snowfall,input.aboveFreezing,input.windSpeed,snowRules(c)));
}
struct AreaSnowTransfer {uint64_t water=0,bulk=0;};
inline AreaSnowTransfer planAreaSnowTransfer(const AreaSnowColumn& frozen,
                                             const AreaSnowColumn& destination,
                                             uint64_t request) {
    const auto room=snowWaterCapacity(destination.areaCm2)-destination.water;
    auto volume=request<frozen.water?request:frozen.water;
    if(volume>room)volume=room;
    return {volume,snowVolumeProportion(frozen.bulk,volume,frozen.water)};
}
inline void applyAreaSnowTransfer(AreaSnowColumn& donor,AreaSnowColumn& receiver,
                                  AreaSnowTransfer t) noexcept {
    donor.water-=t.water;receiver.water+=t.water;
    donor.bulk-=t.bulk;receiver.bulk+=t.bulk;
}
} // namespace nemi::physis
