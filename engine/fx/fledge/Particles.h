#pragma once
// Programs of particles over particle_program.fdg.
#include <array>
#include <cstddef>
#include <string>
#include <vector>

namespace nemi::fledge {

enum class ParticleStage { Spawn, Update, Death, Collision, Trigger };
constexpr size_t kProgramFields = 33;                                  // the numbers that a program can reach, in the order of struct Particle
std::string particleProgramFault(const std::string& json);             // empty: it is good
std::vector<float> particleProgram(const std::string& json);           // as steps to run
std::string particleProgramCardFault(const std::string& json, bool birthRandom);   // empty: a graphics card can run it
// False if a number left its limits; the field keeps what it had then.
bool runParticleProgram(const std::vector<float>& program, ParticleStage stage, std::array<float, kProgramFields>& fields);

} // namespace nemi::fledge
