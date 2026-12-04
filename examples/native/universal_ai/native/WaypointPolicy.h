#pragma once
#include <cstdint>
#include <limits>

namespace ai_waypoint_demo {

// Task progress, not a second transform or movement authority.
// Facts are monotonic actual arrivals; a command acceptance is not arrival.
struct Progress {
    std::uint8_t visited{};
    std::uint32_t retryAt{};
    std::uint64_t revision{1};
};
inline bool valid(Progress p) {
    return p.visited<=2 && p.revision!=0;
}
inline std::uint64_t facts(Progress p) {
    return p.visited==2?3u:p.visited==1?1u:0u;
}
inline std::uint32_t desiredAction(Progress p) {
    return p.visited<2?std::uint32_t(p.visited)+1:0;
}
// Called only with the current observed position/idle state. Retry requires
// an explicit cooldown and an already-consumed revision.
inline bool observe(Progress& p,bool eligible,bool idle,bool atDestination,
                    std::uint32_t tick,bool revisionConsumed) {
    if (!valid(p)||!eligible) return false;
    if (p.visited<2 && atDestination && idle) {
        if (p.revision==std::numeric_limits<std::uint64_t>::max()) return false;
        ++p.visited;++p.revision;p.retryAt=tick;
        revisionConsumed=false;
    }
    if (!idle || tick<p.retryAt) return false;
    if (revisionConsumed && p.visited<2) {
        if (p.revision==std::numeric_limits<std::uint64_t>::max()) return false;
        ++p.revision;
    }
    return true;
}
inline void attempted(Progress& p,std::uint32_t tick) {
    constexpr auto max=std::numeric_limits<std::uint32_t>::max();
    p.retryAt=tick>max-20?max:tick+20;
}
} // namespace ai_waypoint_demo
