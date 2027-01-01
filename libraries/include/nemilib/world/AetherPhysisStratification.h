// Optional bounded gameplay stratification, NOT atmospheric CFD.
// PHYSIS owns gravity and temperature; AETHER owns quantized gas masses.
#pragma once
#include "engine/world/ProcessReactions.h" // the rules, in Fledge
#include <optional>
#include "engine/world/WorldProcessSurfaceFrame.h"
#include "engine/core/FixedMath.h"
#include "engine/sim/CommonComponents.h"
#include "engine/physis/PhysisGravity.h"

namespace nemi::aether {
inline bool valid(const StratificationSettings& s){
    for(auto b:s.buoyancyPermille)if(b< -1000||b>1000)return false;
    return s.thermalPerDegree>=0&&s.thermalPerDegree<=20&&
        s.referenceCelsius>=-100&&s.referenceCelsius<=200;
}
namespace stratification_detail {
inline std::optional<Sample> sample(const World& world,const game::Surface* surface,Entity e){
    const auto* tr=world.tryGetConst<Transform>(e);
    if(!tr)return {};
    constexpr auto bound=Real::fromInt(1000000);
    for(auto v:{tr->pos.x,tr->pos.y,tr->pos.z})if(v< -bound||v>bound)return {};
    const auto frame=lib::worldprocess::surfaceFrame(surface,tr->pos);
    if(!frame)return {};
    Sample result{tr->pos,physis::gravityAt(world,tr->pos),frame->body,{}};
    // Never infer planetary weather from a global planar PHYSIS cell.
    // An explicit co-located authoritative Atmosphere is optional.
    if(const auto* air=world.tryGetConst<physis::Atmosphere>(e))
        result.temperature=fxClamp(air->temperature,Real::fromInt(-100),Real::fromInt(200));
    return result;
}
} // namespace stratification_detail
inline bool advanceWithStratification(World& world,const game::Surface* surface,
        uint32_t tick,const StratificationSettings& settings={}){
    if(!valid(settings))return false;
    return advanceWithLean(world,tick,[&](const World& read,const Ways& ways,std::vector<Mass>& lean){
        std::vector<std::optional<stratification_detail::Sample>> samples(ways.cells.size());
        // Only endpoints of actual nonzero ducts require spatial data.
        for(size_t w=0;w<ways.from.size();++w){
            if(!ways.cap[w])continue;
            const auto from=size_t(ways.from[w]),to=size_t(ways.to[w]);
            for(auto i:{from,to}){
                if(!samples[i])samples[i]=stratification_detail::sample(read,surface,ways.cells[i]);
                if(!samples[i])return false;
            }
        }
        // An interplanetary transfer is a separate explicit owner action,
        // not a local atmospheric duct. Fail atomically on bad topology.
        return stratification_detail::leans(ways,samples,settings,lean);
    });
}
} // namespace nemi::aether
