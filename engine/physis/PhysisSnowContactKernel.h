#pragma once
// PHYSIS pressure-driven compaction, topology neutral (snow_tracks.fdg). All arithmetic
// integer, all volume in cm^2 * Q47.16 metres, no renderer or ECS dependency.
// The caller owns SWE; this kernel changes only geometric bulk volume.
#include "PhysisAreaSnowpack.h"
#include "engine/fledge/SnowTracks.h"
#include <cstdint>

namespace nemi::physis {
struct SnowContactConfig {
    uint32_t subdivisions=64; // sparse bins per side of a climate cell
    uint32_t yieldPa=5000,fullPa=120000;
    uint32_t indentationMmPerSecond=150,maxIndentationMm=250;
    uint32_t fillPermille=1000;
    uint32_t tickRate=60;
    bool operator==(const SnowContactConfig&)const=default;
};
constexpr uint64_t snowContactMaxForceMilliN=1000000000000ull;
constexpr uint32_t snowContactMaxSamples=4096,snowContactMaxTracks=32768;
constexpr uint32_t snowContactMaxColumns=4096;
inline bool validSnowContactConfig(const SnowContactConfig& c)noexcept{
    return c.subdivisions>=2&&c.subdivisions<=1024&&
        c.yieldPa<c.fullPa&&c.fullPa<=10000000&&
        c.indentationMmPerSecond<=10000&&c.maxIndentationMm<=2000&&
        c.fillPermille<=1000&&c.tickRate>=1&&c.tickRate<=1000;
}
// Partitions a rounded reference area exactly. Planetary sub-bin area
// uses this uniform parametric approximation, not a second sphere area.
inline uint64_t snowContactBinArea(uint64_t parentArea,uint32_t subdivisions,uint32_t u,uint32_t v)noexcept{
    return fledge::trackArea(parentArea,subdivisions,u,v);
}
inline fledge::TrackRules snowContactRules(const SnowContactConfig& c)noexcept{
    static_assert(sizeof(SnowContactConfig)==7*sizeof(uint32_t));
    return fledge::TrackRules(&c.subdivisions,7);
}
struct SnowContactIndent {
    uint32_t depthRaw=0; // derived local shape memory, not additional mass
    uint32_t rateCarry=0;
    bool operator==(const SnowContactIndent&)const=default;
};
struct SnowContactBulk {
    uint64_t area=0,bulk=0,minimum=0; // water-equivalent volume unchanged
};
inline fledge::TrackBulk snowContactNumbers(SnowContactBulk& b)noexcept{return fledge::TrackBulk(&b.area,3);}
inline std::span<const uint64_t,3> snowContactNumbers(const SnowContactBulk& b)noexcept{return std::span<const uint64_t,3>(&b.area,3);}
inline uint32_t snowContactMaxIndent(const SnowContactConfig& c)noexcept{
    return uint32_t(uint64_t(c.maxIndentationMm)*kQ16One/1000);
}
inline bool validSnowContactIndent(SnowContactIndent v,const SnowContactConfig& c)noexcept{
    return validSnowContactConfig(c)&&v.depthRaw<=snowContactMaxIndent(c)&&
           v.rateCarry<uint64_t(1000)*c.tickRate;
}
inline uint32_t snowContactLocalLimit(const SnowContactBulk& b,const SnowContactConfig& c)noexcept{
    return fledge::trackLimit(snowContactNumbers(b),snowContactRules(c));
}
inline void recoverSnowContactIndent(SnowContactIndent& track,const SnowContactBulk& b,
                                     uint32_t freshDepthRaw,const SnowContactConfig& c)noexcept{
    fledge::recoverTrack(std::span<uint32_t,2>(&track.depthRaw,2),snowContactNumbers(b),freshDepthRaw,snowContactRules(c));
}
// Samples sharing one fine bin are combined by the caller before this
// function: sum loads, cap summed footprint area at bin area. This is a
// bounded uniform-pressure approximation for overlapping contacts.
// The physical compaction loss is the *new* mean bin indentation times
// its area, limited by available bulk. Local relief is a shape memory;
// reducing/clearing it later never restores or destroys water volume.
inline uint64_t compactSnowContact(SnowContactBulk& b,SnowContactIndent& track,
        uint64_t binArea,uint64_t loadMilliN,uint64_t coveredArea,
        const SnowContactConfig& c){
    return fledge::pressTrack(snowContactNumbers(b),std::span<uint32_t,2>(&track.depthRaw,2),binArea,loadMilliN,coveredArea,snowContactRules(c));
}
} // namespace nemi::physis
