// Reads "synth" of audio.json; the code is Fledge (engine/fledge/synth_file.fdg).
#include "Synth.h"
#include "../data/Json.h"
#include "engine/fledge/Call.h"
#include <cstddef>

namespace nemi::audio {
namespace fc = fledge::detail;
static_assert(sizeof(SynthLayer) == sizeof(Layer) && offsetof(SynthLayer, crush) == offsetof(Layer, crush) && offsetof(SynthLayer, wave) == offsetof(Layer, wave));

bool parseSynth(const Json& j, std::vector<SynthLayer>& out, std::string& error) {
    const std::string text = j.dump(-1);
    const fc::SmallMemory memory;
    out = fc::copiedAs<SynthLayer>(nemi_fdg_synth_layers(fc::given(text)));
    if (out.empty()) error = fc::text(nemi_fdg_synth_fault(fc::given(text)));
    return !out.empty();
}

} // namespace nemi::audio
