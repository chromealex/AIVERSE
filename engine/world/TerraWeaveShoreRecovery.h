// TerraWeave Stage 64 — deterministic post-flood shoreline ecology.
// A single record represents one GrassPatch, NOT one blade or ECS entity.
// (Fledge: engine/fledge/grass_cover.fdg.) Recovers eroded/drowned coverage using a seed bank, light and moisture,
// without changing NEREID water, Earthworks ground mass or fallen tree state.
#pragma once
#include "engine/world/TerraWeaveGrassCover.h"
#include "engine/core/Archive.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <functional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::terraweave {

struct ShoreRecoverySettings {
    uint32_t periodTicks=600;                  // 1..100000 simulation ticks
    uint32_t maxPatches=4096;                 // <=GrassCoverRegistry::kMaxPatches
    uint32_t floodDamagePermillePerPeriod=80; // 0..1000
    uint32_t regrowthPermillePerPeriod=90;    // 0..1000
    uint32_t seedGainPermillePerPeriod=12;    // 0..1000
    uint32_t soilCoverGainPermillePerPeriod=8;
    uint32_t soilCoverLossPermillePerPeriod=50;
    uint32_t maxPeriodsPerStep=32;            // catchup cap (1..100)
    uint32_t wetThresholdPermille=250;        // sampled 5-point flooded fraction
    uint32_t minLightPermille=180;
};

inline void validateShoreRecoverySettings(
        const ShoreRecoverySettings& s){
    if(!s.periodTicks || s.periodTicks>100000 ||
       !s.maxPatches || s.maxPatches>GrassCoverRegistry::kMaxPatches ||
       s.floodDamagePermillePerPeriod>1000 ||
       s.regrowthPermillePerPeriod>1000 ||
       s.seedGainPermillePerPeriod>1000 ||
       s.soilCoverGainPermillePerPeriod>1000 ||
       s.soilCoverLossPermillePerPeriod>1000 ||
       !s.maxPeriodsPerStep || s.maxPeriodsPerStep>100 ||
       s.wetThresholdPermille>1000 ||
       s.minLightPermille>1000)
        throw std::invalid_argument("TerraWeave invalid shore recovery settings");
}

struct ShoreRecoveryPatchState {
    uint64_t key=0;
    uint64_t wetTicks=0,dryTicks=0;           // saturated/cumulative dwell
    uint32_t seedBankPermille=750;           // persistent regrowth potential
    uint32_t soilCoverPermille=500;          // aggregate surface shield, NO grass roots
    constexpr bool operator==(const ShoreRecoveryPatchState&) const = default;
};

struct ShoreRecoveryResource {
    uint32_t version=1;
    uint64_t lastTick=0;
    bool initialized=false;
    uint64_t revision=0;
    std::vector<ShoreRecoveryPatchState> patches; // strictly sorted patch IDs
};

inline void validateShoreRecoveryResource(
        const ShoreRecoveryResource& state) {
    if(state.version!=1 ||
       state.patches.size()>GrassCoverRegistry::kMaxPatches)
        throw std::invalid_argument("TerraWeave invalid ecology resource");
    uint64_t last=0;
    for(const auto& item:state.patches) {
        if(!item.key || item.key<=last ||
           item.seedBankPermille>1000 ||
           item.soilCoverPermille>1000)
            throw std::invalid_argument("TerraWeave invalid ecology patch");
        last=item.key;
    }
}

struct ShorePatchClimate {
    uint32_t floodedPermille=0;              // 0..1000, NEREID water coverage
    uint32_t waterPermille=600;               // 0..1000, PHYSIS water availability
    uint32_t lightPermille=1000;              // 0..1000, canopy/shadow input
    uint32_t nutrientsPermille=1000;          // 0..1000, soil fertility
};
using ShorePatchClimateSampler=
    std::function<ShorePatchClimate(const GrassPatch&)>;

struct ShoreRecoveryChange {
    uint64_t key=0;
    uint32_t oldCoveragePermille=0,newCoveragePermille=0;
    uint32_t soilCoverPermille=0;
    PlantEnvironment environment{};
};

struct ShoreRecoveryResult {
    uint32_t evaluatedPatches=0;
    std::vector<ShoreRecoveryChange> changed;
    uint64_t revision=0;  // ecology revision, NOT Earthworks soil revision
};

inline void io(Archive& a,ShoreRecoveryPatchState& p){
    a(p.key,p.wetTicks,p.dryTicks,
      p.seedBankPermille,p.soilCoverPermille);
}
inline void io(Archive& a,ShoreRecoveryResource& state){
    a(state.version,state.lastTick,state.initialized,state.revision);
    const uint32_t count=a.count(state.patches.size(),32);
    if(!a.ok() || count>GrassCoverRegistry::kMaxPatches){
        a.fail();return;
    }
    if(!a.writing())state.patches.assign(count,{});
    for(auto& p:state.patches)if(a.ok())a(p);
    if(!a.writing() && a.ok()){
        try{validateShoreRecoveryResource(state);}
        catch(const std::exception&){a.fail();}
    }
}

// Caller passes a staging copy of canonical ECS GrassPatch vectors. This
// function stages BOTH resource and patches, and commits only after all
// validation, climate callbacks and allocations succeed. No per-blade loop.
inline ShoreRecoveryResult advanceShoreRecovery(
        ShoreRecoveryResource& recovery,
        std::vector<GrassPatch>& grass,
        uint64_t completedTick,
        const ShorePatchClimateSampler& climate,
        ShoreRecoverySettings settings={}) {
    validateShoreRecoverySettings(settings);
    validateShoreRecoveryResource(recovery);
    if(!climate || grass.size()>settings.maxPatches ||
       (recovery.initialized && completedTick<recovery.lastTick))
        throw std::invalid_argument("TerraWeave shore recovery tick/patch budget");
    std::vector<GrassPatch> nextGrass=grass;
    std::sort(nextGrass.begin(),nextGrass.end(),
        [](const GrassPatch& a,const GrassPatch& b){return a.key<b.key;});
    checkGrassPatches(nextGrass);
    for(size_t i=0;i<nextGrass.size();++i){
        if(!nextGrass[i].key || (i && nextGrass[i-1].key==nextGrass[i].key))
            throw std::invalid_argument("TerraWeave duplicated ecology grass patch");
    }
    ShoreRecoveryResource next=recovery;
    if(!next.initialized) {
        next.initialized=true;
        next.lastTick=completedTick;
        next.patches.clear();
        next.patches.reserve(nextGrass.size());
        for(const auto& patch:nextGrass)
            next.patches.push_back({patch.key});
        recovery=std::move(next);
        return {};
    }
    const uint64_t delta=completedTick-next.lastTick;
    if(delta<settings.periodTicks)return {};
    const uint64_t periods=std::min<uint64_t>(
        settings.maxPeriodsPerStep,delta/settings.periodTicks);
    // Advance the clock only by processed time. Large tick gaps continue
    // catching up over consecutive owner phases without skipping ecology.
    const uint64_t elapsed=periods*settings.periodTicks;
    if(next.lastTick>UINT64_MAX-elapsed)
        throw std::overflow_error("TerraWeave ecology clock overflow");
    next.lastTick+=elapsed;
    const uint64_t ageLimit=1000000000000ull;

    // Both lists are sorted by key, so one walk finds what each patch was.
    const std::vector<ShoreRecoveryPatchState> old=std::move(next.patches);
    auto was=old.begin();
    next.patches.clear();
    next.patches.reserve(nextGrass.size());

    ShoreRecoveryResult result;
    result.evaluatedPatches=uint32_t(nextGrass.size());
    std::vector<ShorePatchClimate> climates;
    std::vector<int32_t> covers;
    std::vector<uint8_t> aged; // or another climate: it counts as changed
    climates.reserve(nextGrass.size());
    covers.reserve(nextGrass.size());
    aged.reserve(nextGrass.size());
    for(auto& patch:nextGrass) {
        ShoreRecoveryPatchState state;
        while(was!=old.end() && was->key<patch.key)++was;
        if(was!=old.end() && was->key==patch.key)
            state=*was;
        else state.key=patch.key;
        const ShorePatchClimate sampled=climate(patch);
        const uint64_t maxTick=UINT64_MAX-elapsed;
        if(state.wetTicks>maxTick || state.dryTicks>maxTick)
            throw std::overflow_error("TerraWeave shore exposure clock overflow");

        auto& env=patch.environment;
        const PlantEnvironment before=env;
        env.ageTicks=std::min<uint64_t>(
            ageLimit,env.ageTicks+std::min<uint64_t>(
                elapsed,ageLimit-env.ageTicks));
        env.waterPermille=sampled.waterPermille;
        env.lightPermille=sampled.lightPermille;
        env.nutrientsPermille=sampled.nutrientsPermille;
        aged.push_back(!(env==before));

        next.patches.push_back(state);
        climates.push_back(sampled);
        covers.push_back(int32_t(patch.coveragePermille));
    }
    if(!fledge::recoverGrass(next.patches,covers,climates,settings,uint32_t(periods),elapsed))
        throw std::invalid_argument("TerraWeave invalid sampled shore climate");
    for(size_t i=0;i<nextGrass.size();++i) {
        auto& patch=nextGrass[i];
        const uint32_t old=patch.coveragePermille;
        patch.coveragePermille=uint32_t(covers[i]);
        if(patch.coveragePermille!=old || aged[i])
            result.changed.push_back({
                patch.key,old,patch.coveragePermille,
                next.patches[i].soilCoverPermille,patch.environment});
    }
    if(next.revision==UINT64_MAX)
        throw std::overflow_error("TerraWeave ecology revision overflow");
    ++next.revision;
    result.revision=next.revision;
    recovery=std::move(next);
    grass=std::move(nextGrass);
    return result;
}


// How much of the soil the grass holds at each of <=16k auto shoreline ECS bank
// vertices, 0..1000. This is NOT root-binding and never creates per-blade ECS data.
inline std::vector<uint32_t> shoreSoilShields(
        const std::vector<GrassPatch>& grass,
        const ShoreRecoveryResource& recovery,
        std::span<const fledge::GroundPlace> places) {
    validateShoreRecoveryResource(recovery);
    if(grass.size()>GrassCoverRegistry::kMaxPatches)
        throw std::length_error("TerraWeave cover index patch budget");
    std::vector<const GrassPatch*> patches;
    std::vector<int32_t> shields;
    checkGrassPatches(grass);
    for(const auto& patch:grass){
        const auto it=std::lower_bound(recovery.patches.begin(),recovery.patches.end(),patch.key,
            [](const ShoreRecoveryPatchState& s,uint64_t key){return s.key<key;});
        if(it==recovery.patches.end() || it->key!=patch.key)continue;
        patches.push_back(&patch);
        shields.push_back(int32_t(it->soilCoverPermille*patch.coveragePermille/1000));
    }
    return fledge::soilShields(patches,shields,places);
}

} // namespace nemi::terraweave
