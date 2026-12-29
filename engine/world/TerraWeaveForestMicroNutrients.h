// TerraWeave Stage70 — authoritative sparse 4m NEREID-body nutrient grid.
// (Fledge: engine/fledge/dead_wood.fdg.) Pure deterministic fixed integer ledger; NO water/hydrology solver, no
// renderer/Box3D, and no ECS mutation inside the processing callbacks.
// The v2 32m untagged dissolved nutrient pool is never implicitly re-labeled.
#pragma once
#include "engine/world/TerraWeaveForestDeadwood.h"
#include <algorithm>
#include <cstdint>
#include <functional>
#include <map>
#include <set>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace nemi::terraweave {

struct ForestMicroKey {
    uint64_t bodyKey=0; // NEREID packed Entity + 1
    int64_t x=0,z=0;    // 4m signed lattice
    constexpr auto operator<=>(const ForestMicroKey&) const = default;
};
inline ForestMicroKey microKeyOf(const ForestMicroWaterCell& cell) {
    return {cell.bodyKey,cell.x,cell.z};
}
inline std::pair<int64_t,int64_t> microToCoarse(ForestMicroKey k) {
    return {detail::floorDiv(k.x,8),detail::floorDiv(k.z,8)};
}
inline void validateForestMicroKey(ForestMicroKey k) {
    const int64_t limit=kWorldLimitCm/ForestDeadwoodResource::kMicroWaterCellCm;
    if(!k.bodyKey || k.x<=-limit || k.x>=limit ||
       k.z<=-limit || k.z>=limit)
        throw std::invalid_argument("TerraWeave invalid micro water key");
}

struct ForestMicroSample {
    uint64_t bodyKey=0;
    bool submerged=false;
    int32_t currentXcmPerSec=0,currentZcmPerSec=0;
};
// When preferredBodyKey=0, the actual NEREID wet body at the point is
// returned. Otherwise it must be the requested generation-safe body;
// call-sites MUST check returned bodyKey to avoid cross-river transport.
using ForestMicroWaterSampler=std::function<ForestMicroSample(
    int64_t x4m,int64_t z4m,uint64_t preferredBodyKey)>;

struct ForestMicroSoilSample {
    uint32_t rainfallPermille=0,moisturePermille=700;
    uint32_t demandUnits=0;
};
using ForestMicroSoilSampler=std::function<ForestMicroSoilSample(
    int64_t coarseX,int64_t coarseZ)>;

struct ForestMicroJunction {
    uint64_t linkKey=0; // sorted, stable link ID from actual NEREID ECS
    ForestMicroKey source{},destination{};
    uint32_t maximumUnits=32;
};

struct ForestMicroSettings {
    uint32_t intervalTicks=256;
    uint32_t maxSoilPerStep=256;
    uint32_t maxWaterPerStep=256;
    uint32_t maxJunctions=64;
    uint32_t maxUptakePerSoil=32;
    uint32_t maxLeachPerSoil=64;
    uint32_t maxTransportPerWater=64;
    uint32_t minimumFlowCmPerSec=4;
};
inline void validateForestMicroSettings(ForestMicroSettings s) {
    if(!s.intervalTicks || s.intervalTicks>100000 ||
       !s.maxSoilPerStep || s.maxSoilPerStep>1024 ||
       !s.maxWaterPerStep || s.maxWaterPerStep>1024 ||
       !s.maxJunctions || s.maxJunctions>256 ||
       s.maxUptakePerSoil>100000 || s.maxLeachPerSoil>100000 ||
       s.maxTransportPerWater>100000 ||
       s.minimumFlowCmPerSec>10000)
        throw std::invalid_argument("TerraWeave invalid 4m nutrient budget");
}
inline void validateForestMicroSample(ForestMicroSample s) {
    if(s.currentXcmPerSec<-10000 || s.currentXcmPerSec>10000 ||
       s.currentZcmPerSec<-10000 || s.currentZcmPerSec>10000 ||
       (s.submerged && !s.bodyKey))
        throw std::invalid_argument("TerraWeave invalid NEREID 4m water sample");
}

struct ForestMicroOutcome {
    bool due=false;
    uint32_t soilProcessed=0,waterProcessed=0,junctionsProcessed=0;
    uint64_t absorbed=0,leached=0,advected=0,junctionTransferred=0;
    uint64_t stateRevision=0;
};

// One bounded due tick. Old v2 coarse dissolved records remain frozen
// until an explicitly validated split is applied via claimLegacyWater.
// Stage68 coarse and Stage70 micro systems are mutually exclusive;
// they share nutrientInitialized, lastNutrientTick and soilCursor.
inline ForestMicroOutcome advanceForestMicroNutrients(
        ForestDeadwoodResource& resource,uint64_t completedTick,
        ForestMicroSoilSampler soilWeather,
        ForestMicroWaterSampler waterAt,
        ForestMicroSettings settings={},
        std::span<const ForestMicroJunction> links={}) {
    validateForestMicroSettings(settings);
    validateForestDeadwoodResource(resource);
    if(!soilWeather || !waterAt)
        throw std::invalid_argument("TerraWeave missing nutrient sampling callbacks");
    if(resource.initialized && completedTick<resource.lastStepTick)
        throw std::invalid_argument("TerraWeave nutrient before deadwood step");
    if(resource.nutrientInitialized &&
       completedTick<resource.lastNutrientTick)
        throw std::invalid_argument("TerraWeave reversed micro nutrient tick");
    if(resource.nutrientInitialized &&
       completedTick-resource.lastNutrientTick<settings.intervalTicks)
        return {};
    return fledge::feedForest(resource,completedTick,settings,links,soilWeather,waterAt);
}

// Explicit, reversible full-cell legacy migration. The OLD 32m v2 water
// record has no body ID, so it must NOT be assigned using a guessed
// dominant river. A game/level migration author chooses a complete set
// of valid 4m body-tagged allocations. This function checks conservation
// and spatial membership; the caller must also verify actual NEREID wet
// body IDs for every allocation at the authoritative ECS barrier.
struct ForestLegacyMicroAllocation {
    ForestMicroKey key{};
    uint64_t units=0;
};
struct ForestLegacyMicroClaim {
    int64_t coarseX=0,coarseZ=0;
    std::vector<ForestLegacyMicroAllocation> allocations;
};
inline uint64_t claimForestLegacyWater(
        ForestDeadwoodResource& resource,
        std::span<const ForestLegacyMicroClaim> claims,
        const std::function<bool(ForestMicroKey)>& isVerifiedWetBody) {
    validateForestDeadwoodResource(resource);
    if(!isVerifiedWetBody || claims.size()>256)
        throw std::invalid_argument("TerraWeave invalid legacy split plan");
    if(claims.empty())return 0;
    using OldKey=std::pair<int64_t,int64_t>;
    std::map<OldKey,uint64_t> coarse;
    for(const auto& cell:resource.water)
        coarse.emplace(OldKey{cell.x,cell.z},cell.dissolvedUnits);
    std::map<ForestMicroKey,uint64_t> micro;
    for(const auto& cell:resource.microWater)
        micro.emplace(microKeyOf(cell),cell.dissolvedUnits);
    std::set<OldKey> seen;
    uint64_t totalClaimed=0;
    const auto checkedAdd=[](uint64_t& a,uint64_t b) {
        if(a>UINT64_MAX-b)
            throw std::overflow_error("TerraWeave legacy claim units");
        a+=b;
    };
    for(const auto& claim:claims){
        const OldKey old{claim.coarseX,claim.coarseZ};
        if(!seen.insert(old).second || claim.allocations.empty() ||
           claim.allocations.size()>64)
            throw std::invalid_argument("TerraWeave duplicate/empty legacy claim");
        const auto prior=coarse.find(old);
        if(prior==coarse.end())
            throw std::invalid_argument("TerraWeave unknown legacy 32m water cell");
        uint64_t subtotal=0;
        std::set<ForestMicroKey> local;
        for(const auto& allocation:claim.allocations){
            validateForestMicroKey(allocation.key);
            if(!allocation.units || !local.insert(allocation.key).second ||
               microToCoarse(allocation.key)!=old ||
               !isVerifiedWetBody(allocation.key))
                throw std::invalid_argument(
                    "TerraWeave invalid/unverified 4m legacy allocation");
            checkedAdd(subtotal,allocation.units);
        }
        if(subtotal!=prior->second)
            throw std::invalid_argument(
                "TerraWeave legacy split must conserve entire coarse cell");
        for(const auto& allocation:claim.allocations)
            checkedAdd(micro[allocation.key],allocation.units);
        checkedAdd(totalClaimed,subtotal);
        coarse.erase(prior);
    }
    if(resource.revision==UINT64_MAX)
        throw std::overflow_error("TerraWeave legacy split revision");
    ForestDeadwoodResource next=resource;
    next.water.clear();
    for(const auto& [key,units]:coarse)
        next.water.push_back({key.first,key.second,units});
    next.microWater.clear();
    next.microWater.reserve(micro.size());
    for(const auto& [key,units]:micro)
        if(units)next.microWater.push_back({
            key.bodyKey,key.x,key.z,units});
    if(next.microWater.size()>ForestDeadwoodResource::kMaxMicroWaterCells)
        throw std::length_error("TerraWeave legacy 4m allocation budget");
    ++next.revision;
    validateForestDeadwoodResource(next);
    resource=std::move(next);
    return totalClaimed;
}

// An authored NEREID river outlet may remove dissolved nutrients from a
// SINGLE body-tagged 4m cell. Same monotonic replay command stream as
// Stage68 coarse export; a zero-volume command is still consumed.
inline uint64_t exportForestMicroDissolvedNutrients(
        ForestDeadwoodResource& resource,ForestMicroKey key,
        uint64_t maximumUnits,uint64_t commandId) {
    validateForestMicroKey(key);
    validateForestDeadwoodResource(resource);
    if(!commandId)
        throw std::invalid_argument("TerraWeave 4m outlet command ID");
    if(commandId<=resource.lastOutflowCommandId)return 0;
    ForestDeadwoodResource next=resource;
    auto pos=std::lower_bound(next.microWater.begin(),
        next.microWater.end(),key,
        [](const ForestMicroWaterCell& cell,ForestMicroKey rhs){
            return microKeyOf(cell)<rhs;
        });
    uint64_t exported=0;
    if(pos!=next.microWater.end() && microKeyOf(*pos)==key){
        exported=std::min(pos->dissolvedUnits,maximumUnits);
        if(next.totalRunoffExportUnits>UINT64_MAX-exported)
            throw std::overflow_error("TerraWeave 4m outlet mass overflow");
        pos->dissolvedUnits-=exported;
        if(!pos->dissolvedUnits)next.microWater.erase(pos);
        next.totalRunoffExportUnits+=exported;
    }
    if(next.revision==UINT64_MAX)
        throw std::overflow_error("TerraWeave 4m outlet revision overflow");
    next.lastOutflowCommandId=commandId;
    ++next.revision;
    validateForestDeadwoodResource(next);
    resource=std::move(next);
    return exported;
}

} // namespace nemi::terraweave
