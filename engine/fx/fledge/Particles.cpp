#include "engine/fx/fledge/Particles.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {

std::string particleProgramFault(const std::string& json) {
    const detail::ThreadMemory memory;
    return detail::text(nemi_fdg_fx_program_fault(detail::given(json)));
}

std::vector<float> particleProgram(const std::string& json) {
    const detail::ThreadMemory memory;
    return detail::copiedAs<float>(nemi_fdg_fx_program(detail::given(json)));
}

std::string particleProgramCardFault(const std::string& json, bool birthRandom) {
    const detail::ThreadMemory memory;
    return detail::text(nemi_fdg_fx_program_card(detail::given(json), birthRandom));
}

bool runParticleProgram(const std::vector<float>& program, ParticleStage stage, std::array<float, kProgramFields>& fields) {
    if (program.empty()) return true;
    const detail::SmallMemory memory;
    std::array<float, 128> stack;
    return nemi_fdg_fx_program_run(detail::view(program), int(stage), detail::view(fields), detail::view(stack));
}

} // namespace nemi::fledge
