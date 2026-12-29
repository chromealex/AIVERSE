#pragma once
#include <array>
#include <cstdint>

namespace nemi::lib::mechanics {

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
// The rules are in Fledge (engine/fledge/wave_rests.fdg).
bool validWavePacing(const WavePacingState& s);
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
bool beginWaveRest(WavePacingState& s,std::uint8_t participant,
                   std::uint32_t tick,std::uint32_t duration);
template<class Archive>
void io(Archive& a,WavePacingState& s) {
    a(s.maxRestTicks);
    for (auto& r:s.rests) a(r.start,r.until);
    if (!validWavePacing(s)) a.fail();
}

} // namespace nemi::lib::mechanics
