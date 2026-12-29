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

// Both in engine/fx/fledge/EffectGraph.cpp. `output` stays as it is if the table is wrong.
bool instanceParameterNameOk(std::string_view name);
bool loadInstanceParameterTable(const Json& source, InstanceParameterTable& output, std::vector<std::string>& errors);
inline bool checkInstanceParameterValue(const InstanceParameterDef& def,float value) {
    return std::isfinite(value) && value>=def.minimum && value<=def.maximum;
}
// Compatible live schema migration preserves the existing source contract.
// Existing lanes keep their values and may widen bounds; new named lanes
// start at their declared defaults. Work on a copy until all checks pass.
inline bool migrateLiveInstanceParameters(const InstanceParameterTable& before,
        const InstanceParameterTable& after,const std::array<float,8>& current,
        std::array<float,8>& migrated)noexcept{
    auto next=current;
    std::array<bool,8> occupied{};
    for(const auto& [name,old]:before){
        if(old.slot>=8||!checkInstanceParameterValue(old,current[old.slot]))return false;
        const auto found=after.find(name);
        if(found==after.end()||found->second.slot!=old.slot||
           found->second.minimum>old.minimum||found->second.maximum<old.maximum||
           !checkInstanceParameterValue(found->second,current[old.slot]))return false;
    }
    for(const auto& [name,param]:after){
        if(param.slot>=8||occupied[param.slot]||
           !checkInstanceParameterValue(param,param.initial))return false;
        occupied[param.slot]=true;
        if(!before.count(name))next[param.slot]=param.initial;
    }
    migrated=next;return true;
}
} // namespace nemi::spectra
