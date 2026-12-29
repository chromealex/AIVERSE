// Rests between waves: wave_rests.fdg.
#include "engine/fledge/Call.h"
#include "engine/mechanics/EncounterPacing.h"

namespace nemi::lib::mechanics {

using namespace fledge::detail;

static Items row(const WavePacingState& s) {
    static_assert(sizeof(s.rests) == 512 * sizeof(uint32_t));
    return items(std::span(&s.rests[0].start, 512));
}

bool validWavePacing(const WavePacingState& s) { return nemi_fdg_wave_rests_sound(row(s), s.maxRestTicks); }

bool beginWaveRest(WavePacingState& s, uint8_t participant, uint32_t tick, uint32_t duration) {
    return nemi_fdg_wave_rests_begin(row(s), s.maxRestTicks, participant, tick, duration);
}

} // namespace nemi::lib::mechanics
