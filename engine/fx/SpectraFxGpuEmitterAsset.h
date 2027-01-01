// SpectraFX GPU emitter authored asset v1.
// GPU is an optional presentation optimization. CPU effect remains the
// complete compatibility fallback; no gameplay save format is affected.
// The code is engine/fledge/emitter_files.fdg.
#pragma once
#include <cstdint>
#include <string>
#include "../data/Json.h"
#include "SpectraFxHybridEmitter.h"

namespace nemi::fx {

class SpectraFxGpuEmitterAsset {
public:
    static constexpr uint32_t kVersion=1;
    static bool read(const Json& doc,SpectraFxHybridEmitter::Config& output,
                     std::string* error=nullptr);
    static bool readText(const std::string& text,SpectraFxHybridEmitter::Config& output,
                         std::string* error=nullptr);
};
} // namespace nemi::fx
