// SpectraFX graph-v2 named live instance scalar parameters.
// Pure metadata: slot bindings are validated once and never interpreted in
// the per-particle hot path. No ECS ownership, RHI, or game assumptions.
#pragma once
#include "engine/data/Json.h"
#include <array>
#include <cmath>
#include <cstdint>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::spectra {

struct InstanceParameterDef {
    uint32_t slot=0;
    float initial=0;
    float minimum=-1.0e7f;
    float maximum=1.0e7f;
};
using InstanceParameterTable=std::map<std::string,InstanceParameterDef>;

// All in engine/fx/fledge/EffectGraph.cpp. `output` stays as it is if the table is wrong.
bool instanceParameterNameOk(std::string_view name);
bool loadInstanceParameterTable(const Json& source, InstanceParameterTable& output, std::vector<std::string>& errors);
inline bool checkInstanceParameterValue(const InstanceParameterDef& def,float value) {
    return std::isfinite(value) && value>=def.minimum && value<=def.maximum;
}
// Compatible live schema migration preserves the existing source contract.
// Existing lanes keep their values and may widen bounds; new named lanes
// start at their declared defaults. Work on a copy until all checks pass.
bool migrateLiveInstanceParameters(const InstanceParameterTable& before,const InstanceParameterTable& after,const std::array<float,8>& current,
                                   std::array<float,8>& migrated)noexcept;
} // namespace nemi::spectra
