#pragma once
#include <array>
#include <cstdint>
#include <limits>

namespace aiverse::lib::mechanics {

// Optional ordinary-wave pacing, owned by the existing encounter gate.
// Never changes boss requests, spawns, damage, scheduled windows or clocks.
inline constexpr std::uint32_t waveRestMaxTicks=36000;
struct WaveRestWindow {
    std::uint32_t start{},until{}; // half-open [start,until); zero = absent
};
struct WavePacingState {
    std::uint32_t maxRestTicks{};
    std::array<WaveRestWindow,256> rests{};
};
inline bool validWavePacing(const WavePacingState& s) {
    if (!s.maxRestTicks || s.maxRestTicks>waveRestMaxTicks) return false;
    for (std::size_t i=0;i<s.rests.size();++i) {
        const auto& r=s.rests[i];
        if (!r.start && !r.until) continue;
        if (!i || i==255 || !r.start || r.until<=r.start ||
            r.until-r.start>s.maxRestTicks) return false;
    }
    return true;
}
inline bool waveRestActive(const WavePacingState& s,std::uint8_t participant,std::uint32_t tick) {
    const auto& r=s.rests[participant];
    return r.start && tick>=r.start && tick<r.until;
}
inline bool waveRestPendingOrActive(const WavePacingState& s,std::uint8_t participant,std::uint32_t tick) {
    const auto& r=s.rests[participant];
    return r.start && tick<r.until;
}
// Start next tick so late director decisions do not retroactively change the
// current wave stage. A live/pending rest cannot be shortened or extended.
// Require at least one free tick before the next request can take effect.
inline bool beginWaveRest(WavePacingState& s,std::uint8_t participant,
                          std::uint32_t tick,std::uint32_t duration) {
    if (!validWavePacing(s) || !participant || participant==255 ||
        !duration || duration>s.maxRestTicks ||
        waveRestPendingOrActive(s,participant,tick) ||
        std::uint64_t(tick)+1+duration>std::numeric_limits<std::uint32_t>::max())
        return false;
    s.rests[participant]={tick+1,tick+1+duration};
    return true;
}
template<class Archive>
void io(Archive& a,WavePacingState& s) {
    a(s.maxRestTicks);
    for (auto& r:s.rests) a(r.start,r.until);
    if (!validWavePacing(s)) a.fail();
}

} // namespace aiverse::lib::mechanics
