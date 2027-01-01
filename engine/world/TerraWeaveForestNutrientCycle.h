// TerraWeave Stage68: deterministic bounded nutrient uptake, rain leaching
// and water-current-driven dissolved transport. This is a pure gameplay policy:
// (Fledge: engine/fledge/dead_wood.fdg.) PHYSIS supplies weather samples; NEREID supplies water ownership and flow.
// TerraWeave does NOT solve water, change Earthworks ground or allocate
// per-blade/per-foliage ECS entities.
#pragma once
#include "engine/world/TerraWeaveForestDeadwood.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::terraweave {

struct ForestNutrientCellClimate {
    uint32_t rainfallPermille=0;       // from PHYSIS, 0..1000
    uint32_t soilMoisturePermille=700;  // from PHYSIS, 0..1000
    uint32_t submergedPermille=0;      // from NEREID, 0..1000
    int32_t currentXcmPerSec=0;        // authoritative NEREID current
    int32_t currentZcmPerSec=0;
    uint64_t waterBodyKey=0;           // 0 = no active NEREID water
    uint32_t demandUnits=0;           // rooted shrubs/trees + grass patches
};
using ForestNutrientCellSampler=std::function<
    ForestNutrientCellClimate(int64_t cellX,int64_t cellZ)>;

struct ForestNutrientCycleSettings {
    uint32_t intervalTicks=256;
    uint32_t maxSoilCellsPerStep=256;  // bounded O(N) map setup once/due tick
    uint32_t maxWaterCellsPerStep=256;
    uint32_t maxUptakeUnitsPerCell=32;
    uint32_t maxLeachUnitsPerCell=64;
    uint32_t maxAdvectionUnitsPerCell=128;
    uint32_t minFlowCmPerSec=4;
    uint32_t waterSamplesPerAxis=8;       // 4m probes in 32m water cell
    uint32_t maxJunctionTransfersPerStep=64; // NEREID-authored edges only
};
inline void validateForestNutrientCycleSettings(
        const ForestNutrientCycleSettings& s) {
    if(!s.intervalTicks || s.intervalTicks>100000 ||
       !s.maxSoilCellsPerStep || s.maxSoilCellsPerStep>1024 ||
       !s.maxWaterCellsPerStep || s.maxWaterCellsPerStep>1024 ||
       s.maxUptakeUnitsPerCell>100000 ||
       s.maxLeachUnitsPerCell>100000 ||
       s.maxAdvectionUnitsPerCell>100000 ||
       s.minFlowCmPerSec>10000 ||
       (s.waterSamplesPerAxis!=1 && s.waterSamplesPerAxis!=2 &&
        s.waterSamplesPerAxis!=4 && s.waterSamplesPerAxis!=8) ||
       !s.maxJunctionTransfersPerStep ||
       s.maxJunctionTransfersPerStep>256)
        throw std::invalid_argument("TerraWeave invalid nutrient cycle settings");
}
inline void validateForestNutrientCellClimate(
        const ForestNutrientCellClimate& c) {
    if(c.rainfallPermille>1000 ||
       c.soilMoisturePermille>1000 || c.submergedPermille>1000 ||
       c.currentXcmPerSec<-10000 || c.currentXcmPerSec>10000 ||
       c.currentZcmPerSec<-10000 || c.currentZcmPerSec>10000 ||
       c.demandUnits>1000000)
        throw std::invalid_argument("TerraWeave invalid nutrient weather/water");
}

// One directed, verified topological link between distinct NEREID bodies.
// Producer MUST validate its water-body ECS handles and wetted geometry at
// the same completed ECS read barrier. 32m cells cannot disambiguate two
// different water bodies IN THE SAME CELL; such links are omitted.
struct ForestNutrientJunctionLink {
    uint64_t linkKey=0; // unique, stable ECS junction/cascade ID + inlet slot
    int64_t sourceX=0,sourceZ=0,targetX=0,targetZ=0;
    uint64_t sourceBodyKey=0,targetBodyKey=0; // (packed Entity + 1)
    uint32_t maxTransferUnits=32;
};

struct ForestNutrientCycleOutcome {
    size_t soilCellsProcessed=0,waterCellsProcessed=0;
    uint64_t absorbedUnits=0,leachedUnits=0,advectedUnits=0;
    uint64_t junctionTransferredUnits=0;
    uint32_t junctionLinksProcessed=0;
    uint64_t revision=0;
};

// Optional coordinate policy: the caller selects one adjacent cell and
// projected flow speed, while the shared ledger owns debits/credits,
// cadence, uptake/leaching and simultaneous source accounting.
struct ForestNutrientDownstream {
    int64_t x=0,z=0;
    uint32_t speedCmPerSec=0;
};
using ForestNutrientRouting=std::function<std::optional<ForestNutrientDownstream>(
    int64_t,int64_t,const ForestNutrientCellClimate&)>;
inline ForestNutrientCycleOutcome advanceForestNutrientCycle(
        ForestDeadwoodResource& resource,uint64_t completedTick,
        ForestNutrientCellSampler climate,
        ForestNutrientCycleSettings settings={},
        std::span<const ForestNutrientJunctionLink> junctions={},
        ForestNutrientRouting routing={}) {
    validateForestNutrientCycleSettings(settings);
    if(!climate)
        throw std::invalid_argument("TerraWeave nutrient cycle needs climate/water");
    validateForestDeadwoodResource(resource);
    if(resource.initialized && completedTick<resource.lastStepTick)
        throw std::invalid_argument(
            "TerraWeave nutrient tick precedes saved decay");
    if(resource.nutrientInitialized &&
       completedTick<resource.lastNutrientTick)
        throw std::invalid_argument("TerraWeave reversed nutrient tick");
    if(resource.nutrientInitialized &&
       completedTick-resource.lastNutrientTick<settings.intervalTicks)
        return {};

    return fledge::feedForest(resource,completedTick,settings,junctions,climate,routing);
}

// A game-authored outflow (river exits simulation region) can export
// dissolved nutrient units; boundary water cannot do so implicitly.
// Calling this from a canonical command/event barrier is the host's
// responsibility. The resulting explicit sink is persisted and counted.
inline uint64_t exportForestDissolvedNutrients(
        ForestDeadwoodResource& resource,int64_t x,int64_t z,
        uint64_t maximumUnits,uint64_t commandId) {
    validateForestDeadwoodResource(resource);
    if(!commandId)
        throw std::invalid_argument(
            "TerraWeave nutrient outflow needs nonzero command sequence");
    // Monotonic native sequence suppresses duplicated/out-of-order
    // events across network delivery and rollback replay. A zero-result
    // command is also recorded so it cannot export matter later.
    if(commandId<=resource.lastOutflowCommandId)return 0;
    using Cell=std::pair<int64_t,int64_t>;
    ForestDeadwoodResource copy=resource;
    const auto it=std::lower_bound(
        copy.water.begin(),copy.water.end(),Cell{x,z},
        [](const ForestDeadwoodWaterCell& cell,const Cell& key){
            return Cell{cell.x,cell.z}<key;
        });
    uint64_t exported=0;
    if(it!=copy.water.end() && Cell{it->x,it->z}==Cell{x,z}){
        exported=std::min(it->dissolvedUnits,maximumUnits);
        if(copy.totalRunoffExportUnits>UINT64_MAX-exported)
            throw std::overflow_error("TerraWeave runoff export overflow");
        it->dissolvedUnits-=exported;
        if(!it->dissolvedUnits)copy.water.erase(it);
        copy.totalRunoffExportUnits+=exported;
    }
    if(copy.revision==UINT64_MAX)
        throw std::overflow_error("TerraWeave runoff command revision overflow");
    copy.lastOutflowCommandId=commandId;
    ++copy.revision;
    validateForestDeadwoodResource(copy);
    resource=std::move(copy);
    return exported;
}

} // namespace nemi::terraweave
