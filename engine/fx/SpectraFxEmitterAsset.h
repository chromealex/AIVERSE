// SpectraFX emitter program asset codec v1. Strict JSON and atomic parse.
// The code is engine/fledge/emitter_files.fdg.
// Effect names resolve lazily through the existing ParticleSystem loader.
#pragma once
#include <string>
#include "../data/Json.h"
#include "SpectraFxEmitterRuntime.h"

namespace nemi::fx {

class SpectraFxEmitterAssetCodec {
public:
    static bool read(const Json& root,SpectraFxEmitterProgram& output,
                     std::string* error=nullptr);
    static bool readText(const std::string& json,SpectraFxEmitterProgram& output,
                         std::string* error=nullptr);
    static Json write(const SpectraFxEmitterProgram& program);
};

} // namespace nemi::fx
