#pragma once
// Effects of particles as JSON over fx_read.fdg and fx_write.fdg. FxEffect.cpp adds the parts that have compilers of their own.
#include "engine/fx/FxEffect.h"
#include <string>
#include <vector>

namespace nemi::fledge {

struct EffectLink {
    int index;      // place of the emitter in the list of the file
    bool inputs;    // whether its "graphInputs" are good
    bool compiled;  // whether it has "graphInputs", "shaderGraph" or "particleProgram"
};

// Fills `out`, a new one, with all that is right and adds a text to `errors` for each fault. `links` gets one for each emitter of `out`.
// False for a text that is not JSON as the standard has it: comments and commas at the end of a list are for engine/data/Json.h.
bool readEffect(const std::string& json, const std::string& where, fx::EffectDef& out, std::vector<std::string>& errors, std::vector<EffectLink>& links);
// `distances`: with the volumes of distances. Throws std::runtime_error for a large volume without a file.
std::string writeEffect(const fx::EffectDef& effect, bool distances);
// The effect in the form in which it goes to Fledge; `distances`: with the volumes of distances.
std::vector<unsigned char> effectBytes(const fx::EffectDef& effect, bool distances = true);

} // namespace nemi::fledge
