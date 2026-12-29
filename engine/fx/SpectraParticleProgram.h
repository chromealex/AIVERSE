// SpectraFX: the bounded program of an emitter ("particleProgram") that changes its particles. engine/fledge/particle_program.fdg reads,
// checks and runs it; it has no access to anything but the numbers of one particle and never to the simulation.
#pragma once

#include "engine/data/Json.h"
#include "engine/fx/fledge/Particles.h"
#include <cmath>
#include <string>
#include <vector>

namespace nemi::spectra::program {

using Stage = fledge::ParticleStage;

inline bool number(float x) {return std::isfinite(x) && std::abs(x)<=1.0e7f;}

inline bool compile(const Json& json,std::vector<float>& out,std::vector<std::string>& errors) {
    const std::string text=json.dump(-1),fault=fledge::particleProgramFault(text);
    out=fault.empty()?fledge::particleProgram(text):std::vector<float>{};
    if(!fault.empty())errors.push_back(fault);
    return fault.empty();
}

} // namespace nemi::spectra::program
