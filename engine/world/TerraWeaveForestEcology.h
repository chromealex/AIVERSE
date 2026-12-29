// TerraWeave Stage65: budgeted deterministic tree/shrub ecology. The work is in Fledge: engine/fledge/forest.fdg.
// Uses existing RootAnchor/PlantEnvironment and Arbor forest presentation.
// Does not allocate an ECS entity for cosmetic trees or for grass blades.
// NEREID owns water; the host supplies light/moisture/nutrient snapshots.
// Dead != fallen != harvested. Recruitment creates NEW stable plant IDs.
#pragma once
#include "engine/world/TerraWeaveRootEvents.h"
#include "engine/core/Archive.h"
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::terraweave {

struct ForestEcologySpecies {
    uint32_t speciesId=0;
    uint64_t matureTicks=120000;
    uint64_t lifespanTicks=2400000;
    uint64_t seedIntervalTicks=24000;
    uint64_t shadeDeathTicks=240000;
    uint64_t floodDeathTicks=80000; // continuous flooded exposure
    uint64_t droughtDeathTicks=240000;
    uint32_t shadeTolerancePermille=240;
    uint32_t floodTolerancePermille=450; // 0..1000 tolerated immersion
    uint32_t minSoilWaterPermille=150;
    uint32_t crownRadiusFactorPermille=3000; // multiplier of root radius
    uint32_t seedSpreadCm=700;
    uint32_t inheritancePermille=0; // zero keeps the original lifecycle
    uint32_t variationPermille=0;   // founder and per-birth deviation
};

inline void validateForestEcologySpecies(const ForestEcologySpecies& s) {
    if(!fledge::goodForest(s))
        throw std::invalid_argument("TerraWeave invalid forest ecology species");
}

struct ForestEcologySettings {
    uint32_t intervalTicks=32;      // process bounded slice every N sim ticks
    uint32_t maxPlantsPerStep=256;  // <=1024 expensive shade/light checks
    uint32_t maxTrackedPlants=65536;// only interactable rooted subset
    uint32_t maxRecruitsPerStep=8;   // <=64 authoritative saplings/tick slice
    uint32_t minimumSoilWaterPermille=250;
    uint32_t minimumSoilNutrientsPermille=250;
};

inline void validateForestEcologySettings(const ForestEcologySettings& s) {
    if(!fledge::goodForest(s))
        throw std::invalid_argument("TerraWeave invalid forest ecology settings");
}

struct ForestLineage {
    uint64_t parentKey=0;
    uint32_t generation=0;
    uint32_t maturityFactor=1000,waterFactor=1000;
    bool established=false;
    bool operator==(const ForestLineage&) const = default;
};

struct ForestEcologyPlantState {
    AnchoredPlantId id{};
    uint64_t lastEvaluatedTick=0;
    uint64_t shadeStressTicks=0;
    uint64_t floodStressTicks=0,droughtStressTicks=0;
    uint64_t lastSeedEpoch=0;
    bool dead=false;
    bool recruited=false; // new procedural-age sapling, not an old scatter tree
    ForestLineage lineage{};
};

struct ForestEcologyResource {
    uint32_t version=1;
    uint64_t initialTick=0;
    uint64_t lastStepTick=0;
    uint64_t cursor=0;        // next rooted plant in stable species/key order
    uint64_t revision=0;
    bool initialized=false;
    std::vector<ForestEcologyPlantState> plants; // sorted by id
};

inline void validateForestEcologyResource(const ForestEcologyResource& state) {
    if((state.version!=1 && state.version!=2) || state.plants.size()>262144u ||
       (state.initialized && state.lastStepTick<state.initialTick))
        throw std::invalid_argument("TerraWeave invalid forest ecology resource");
    if(!fledge::goodForest(state))
        throw std::invalid_argument("TerraWeave malformed forest ecology record");
}
inline void io(Archive& a,ForestEcologyPlantState& p) {
    a(p.id.speciesId,p.id.key,p.lastEvaluatedTick,
      p.shadeStressTicks,p.floodStressTicks,p.droughtStressTicks,
      p.lastSeedEpoch,p.dead,p.recruited);
}
inline void io(Archive& a,ForestEcologyResource& state) {
    a(state.version,state.initialTick,state.lastStepTick,
      state.cursor,state.revision,state.initialized);
    if(state.version!=1 && state.version!=2){a.fail();return;}
    uint32_t count=a.count(state.plants.size(),state.version==2?75:54);
    if(!a.ok() || count>262144u){a.fail();return;}
    if(!a.writing())state.plants.assign(count,{});
    for(auto& p:state.plants) {
        if(!a.ok())break;
        a(p);
        if(state.version==2){
            auto& g=p.lineage;
            a(g.parentKey,g.generation,g.maturityFactor,g.waterFactor,g.established);
        }
    }
    if(!a.writing() && a.ok()) {
        try{validateForestEcologyResource(state);}
        catch(const std::exception&){a.fail();}
    }
}

struct ForestEcologyClimate {
    uint32_t sunPermille=1000;   // PHYSIS / canopy base illumination
    uint32_t floodedPermille=0;  // submerged root zone from NEREID
    uint32_t waterPermille=1000; // NEREID soil water or existing state
    uint32_t nutrientsPermille=1000;
};
using ForestEcologyClimateSampler=
    std::function<ForestEcologyClimate(const AnchoredPlant&)>;
using ForestEcologySoilSampler=SoilHeightSampler;

struct ForestEcologyDeath {
    AnchoredPlantId id{};
    uint64_t tick=0;
};
struct ForestEcologyBirth {
    AnchoredPlantId id{},parent{};
    int64_t xCm=0,zCm=0;
    uint64_t tick=0;
};
struct ForestEcologyResult {
    size_t processed=0;
    std::vector<AnchoredPlantId> changed;
    std::vector<ForestEcologyDeath> died;
    std::vector<ForestEcologyBirth> born;
    bool populationChanged=false;
    uint64_t revision=0;
};

// Optional coordinate policy. The shared lifecycle owns age, stress,
// mortality, seed attempts, identities and budgets. Geometry owns only
// canopy queries and a candidate root placement. No persistent callbacks.
struct ForestEcologyGeometry {
    std::function<uint32_t(const AnchoredPlant&,uint32_t)> light;
    std::function<std::optional<RootAnchor>(const AnchoredPlant&,AnchoredPlantId,int64_t,int64_t)> recruit;
    bool allowGrassClumps=false; // mapped aggregate patches only, no individual blades
};

// Plants must be a stable, rooted, interactable subset. O(N) index creation
// occurs once PER ECOLOGY PERIOD (not each rendered frame); the costly shade,
// health, seed and death evaluation is capped at maxPlantsPerStep.
// The entire operation stages new resource/roots before a single commit.
// World-level harvest/Box3D body removal is NOT performed here.
inline ForestEcologyResult advanceForestEcology(
        ForestEcologyResource& forest,
        std::vector<AnchoredPlant>& rooted,
        uint64_t completedTick,
        const std::vector<ForestEcologySpecies>& species,
        const ForestEcologySoilSampler& soilHeight,
        ForestEcologyClimateSampler climate={},
        ForestEcologySettings cfg={},const ForestEcologyGeometry* geometry=nullptr) {
    validateForestEcologySettings(cfg);
    validateForestEcologyResource(forest);
    if((geometry?(!geometry->light||!geometry->recruit):!soilHeight) || rooted.size()>cfg.maxTrackedPlants ||
       forest.plants.size()>cfg.maxTrackedPlants ||
       (forest.initialized && completedTick<forest.lastStepTick))
        throw std::invalid_argument("TerraWeave forest ecology budget/tick");
    if(species.size()>64)
        throw std::length_error("TerraWeave ecology species budget");
    for(size_t i=0;i<species.size();++i) {
        validateForestEcologySpecies(species[i]);
        for(size_t k=0;k<i;++k)
            if(species[k].speciesId==species[i].speciesId)
                throw std::invalid_argument("TerraWeave duplicate ecology species");
    }

    if(!forest.initialized){
        forest.initialized=true;
        forest.initialTick=forest.lastStepTick=completedTick;
        return {};
    }
    if(completedTick-forest.lastStepTick<cfg.intervalTicks)return {};
    if(forest.revision==UINT64_MAX)
        throw std::overflow_error("TerraWeave forest ecology revision overflow");
    return fledge::stepForest(forest,rooted,completedTick,species,soilHeight,climate,cfg,geometry);
}

} // namespace nemi::terraweave
