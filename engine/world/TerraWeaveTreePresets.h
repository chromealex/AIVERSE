// Botanical authoring recipes over the SAME deterministic Arbor generator.
// These are morphology/material choices, not ten independent tree solvers.
#pragma once
#include "engine/world/TerraWeaveArbor.h"
#include "engine/world/TerraWeaveVegetationSoil.h"
#include "engine/world/TerraWeavePhenology.h"
#include "engine/world/TerraWeaveRocks.h"
#include <array>
#include <optional>
#include <string_view>

namespace aiverse::terraweave {
struct TreePreset {
    std::string_view name;
    TreeProfile profile;
    std::string_view barkMaterial, leafMaterial;
};

// Palette index only: reuse the global four-color scatter lattice, with no
// mutable neighborhood cache or second placement generator. Eight neighboring
// cells differ in species (>=4 kinds) or seed variant (single-kind banks).
inline uint32_t treePrototypeVariant(int64_t cellX,int64_t cellZ,uint64_t seed,
        uint32_t speciesCount,uint32_t variantsPerSpecies) {
    if(speciesCount<1||speciesCount>16||variantsPerSpecies<1||variantsPerSpecies>8||
       (speciesCount<4&&variantsPerSpecies<4))
        throw std::invalid_argument("tree palette needs four species or four variants");
    const uint32_t color=rockVariant(cellX,cellZ,seed,4);
    const uint64_t hash=detail::hash2(cellX,cellZ,seed^0xd1b54a32d192ed03ULL);
    const uint32_t species=speciesCount>=4?
        color+4*uint32_t(hash%((speciesCount-1-color)/4+1)):
        uint32_t(hash%speciesCount);
    const uint32_t variant=speciesCount>=4?uint32_t((hash>>32)%variantsPerSpecies):
        color+4*uint32_t((hash>>32)%((variantsPerSpecies-1-color)/4+1));
    return species*variantsPerSpecies+variant;
}

inline const std::array<TreePreset, 10>& botanicalTreePresets() {
    static const auto values=[] {
        std::array<TreePreset,10> out{};
        const auto add=[&](size_t slot,std::string_view name,CrownShape shape,
                int lo,int hi,int radius,uint32_t base,uint32_t limbs,
                uint32_t reach,uint32_t rise,uint32_t leaf,bool evergreen,
                std::string_view bark,std::string_view foliage,uint32_t whorl=0) {
            TreeProfile p;
            p.speciesId=uint32_t(slot+1);p.shape=shape;
            p.minHeightCm=lo;p.maxHeightCm=hi;p.trunkRadiusCm=radius;
            p.crownStartPermille=base;p.primaryBranches=limbs;
            p.branchLengthPermille=reach;p.branchRisePermille=rise;
            p.leafRadiusCm=leaf;p.whorlSize=whorl;
            p.canopyHabit=evergreen?CanopyHabit::Evergreen:CanopyHabit::Deciduous;
            out[slot]={name,p,bark,foliage};
        };
        add(0,"spruce",CrownShape::Conifer,1100,2100,30,90,95,470,35,45,true,"spruce_bark","spruce_leaves",5);
        add(1,"pine",CrownShape::Conifer,1400,2400,34,480,60,690,100,50,true,"pine_bark","pine_leaves",3);
        out[1].profile.roundedConiferCrown=true;
        add(2,"fir",CrownShape::Conifer,1400,2600,35,70,110,390,90,40,true,"spruce_bark","spruce_leaves",6);
        add(3,"larch",CrownShape::Conifer,1200,2200,26,220,75,430,50,38,false,"pine_bark","pine_leaves",4);
        add(4,"oak",CrownShape::Broadleaf,900,1700,48,220,32,650,390,125,false,"oak_bark","oak_leaves");
        add(5,"birch",CrownShape::Broadleaf,1000,1900,18,250,38,350,270,65,false,"birch_bark","birch_leaves");
        add(6,"maple",CrownShape::Broadleaf,800,1600,32,220,38,550,530,105,false,"oak_bark","maple_leaves");
        add(7,"apple",CrownShape::Broadleaf,320,650,24,180,24,800,310,65,false,"oak_bark","apple_leaves");
        add(8,"willow",CrownShape::Broadleaf,700,1400,38,220,44,750,500,120,false,"oak_bark","willow_leaves");
        add(9,"poplar",CrownShape::Columnar,1600,2800,28,180,48,320,1150,70,false,"birch_bark","shrub_leaves");
        // Larch retains its taper while its longer whorled limbs sag.
        out[3].profile.branchDroopPermille=150;
        // The large ascending axes support progressively thinner hanging wood.
        out[5].profile.branchRisePermille=480;
        out[5].profile.branchDroopPermille=180;
        out[5].profile.terminalDroopPermille=780;
        out[8].profile.branchDroopPermille=510;
        out[8].profile.terminalDroopPermille=940;
        for(size_t i=4;i<out.size();++i) {
            out[i].profile.primaryBranches=i==5?24u:i==9?26u:i==7?16u:22u;
            out[i].profile.secondaryBranches=3;
            out[i].profile.tertiaryBranches=2;
            out[i].profile.roundedBroadleafCrown=true;
            out[i].profile.leafRadiusCm=std::min(out[i].profile.leafRadiusCm,55u);
        }
        return out;
    }();
    return values;
}

// The host calendar selects a season. Forests and authored model views
// consume the same pigment multipliers and leaf cover in CanopyPhenology.
enum class CanopySeason { Spring, Summer, Autumn, Winter };

inline CanopyPhenology seasonalCanopy(const TreePreset& preset, CanopySeason season) {
    const bool evergreen = treeIsEvergreen(preset.profile);
    if (season == CanopySeason::Summer) return {};
    if (season == CanopySeason::Winter) return {0, 1000, 820, 890, 970};
    if (season == CanopySeason::Spring)
        return evergreen ? CanopyPhenology{1000,1000,1100,1150,940}
                         : CanopyPhenology{1000,1000,1220,1170,800};
    if (evergreen) return {1000,1000,1030,950,900};
    if (preset.name == "maple") return {1000,1000,2000,530,600};
    if (preset.name == "oak") return {1000,1000,1580,850,740};
    if (preset.name == "larch") return {1000,1000,1900,1150,550};
    if (preset.name == "apple") return {1000,1000,1930,1070,650};
    return {1000,1000,1910,1140,610};
}

inline const TreePreset* findBotanicalPreset(std::string_view name) {
    for (const auto& preset : botanicalTreePresets())
        if (preset.name == name) return &preset;
    return nullptr;
}

// Offline/presentation recipe only. Live ForestScene already applies this
// ecology policy at instance submission: do not apply the size twice there.
inline TreeProfile treeProfileAtAge(const TreePreset& preset,const PlantEnvironment& environment) {
    const auto appearance=plantAppearance(environment);
    TreeProfile profile=preset.profile;
    if (environment.matureTicks && environment.ageTicks<environment.matureTicks) {
        const uint32_t maturity=uint32_t(environment.ageTicks*1000/environment.matureTicks);
        if (preset.name=="pine" || preset.name=="birch") {
            // Juvenile leaders form a cone. Crown lift and widening develop
            // progressively, with most of the change in later growth.
            const uint32_t rounded=maturity*maturity/1000;
            profile.crownRoundnessPermille=rounded;
            if (preset.name=="pine") {
                profile.crownStartPermille=(110*(1000-rounded)+profile.crownStartPermille*rounded)/1000;
                profile.branchLengthPermille=(420*(1000-maturity)+profile.branchLengthPermille*maturity)/1000;
            }
        }
    }
    profile.minHeightCm=std::max<int32_t>(100,int32_t(int64_t(profile.minHeightCm)*appearance.sizePermille/1000));
    profile.maxHeightCm=std::max(profile.minHeightCm,int32_t(int64_t(profile.maxHeightCm)*appearance.sizePermille/1000));
    profile.trunkRadiusCm=std::max<int32_t>(1,int32_t(int64_t(profile.trunkRadiusCm)*appearance.sizePermille/1000));
    profile.leafRadiusCm=std::max<uint32_t>(8,uint32_t(uint64_t(profile.leafRadiusCm)*appearance.sizePermille/1000));
    return profile;
}

// Offline/presentation growth recipe: treeProfileAtAge plus an age-dependent
// branching hierarchy, so a sapling is not a shrunken copy of the mature crown
// (few scaffold limbs and no fine orders yet). A mature environment
// (maturity 1000, or matureTicks 0) returns exactly treeProfileAtAge.
// With instanceSeed the height is that seed's MATURE height times the age
// size, so one tree grows monotonically (without it, the seeded pick inside
// the shrunken min..max range may jump between ages).
inline TreeProfile treeProfileAtGrowth(const TreePreset& preset,const PlantEnvironment& environment,
                                      std::optional<uint64_t> instanceSeed=std::nullopt) {
    TreeProfile profile=treeProfileAtAge(preset,environment);
    const uint32_t maturity=environment.matureTicks==0?1000u:
        uint32_t(std::min<uint64_t>(1000,environment.ageTicks*1000/environment.matureTicks));
    if(maturity>=1000)return profile;
    if(instanceSeed) {
        const int32_t mature=generateTree(preset.profile,*instanceSeed,TreeLOD::Impostor).heightCm;
        const auto size=plantAppearance(environment).sizePermille;
        profile.minHeightCm=profile.maxHeightCm=std::max<int32_t>(
            std::max<int32_t>(100,profile.trunkRadiusCm*2),int32_t(int64_t(mature)*size/1000));
    }
    const uint32_t primaries=preset.profile.primaryBranches;
    profile.primaryBranches=std::min(primaries,std::max(3u,uint32_t((uint64_t(primaries)*(150+850*maturity/1000)+500)/1000)));
    if(profile.whorlSize)profile.primaryBranches=std::max(profile.primaryBranches,profile.whorlSize);
    profile.secondaryBranches=maturity<250?0u:maturity<550?std::min(1u,profile.secondaryBranches):
        maturity<800?std::min(2u,profile.secondaryBranches):profile.secondaryBranches;
    profile.tertiaryBranches=maturity<600?0u:maturity<850?std::min(1u,profile.tertiaryBranches):profile.tertiaryBranches;
    return profile;
}

// Leaf cover of an explicitly grown tree (treeProfileAtGrowth): plantAppearance
// fades foliage in with maturity because live forests submit a fixed-size
// prototype; a grown tree already has fewer limbs, so it keeps full leaves
// for its vigor and only loses them to aging and the season.
inline uint32_t treeCanopyAtGrowth(const TreePreset& preset,const PlantEnvironment& environment,
                                   const CanopyPhenology& season) {
    validateCanopyPhenology(season);
    const auto appearance=plantAppearance(environment);
    return uint32_t(uint64_t(appearance.vigorPermille)*(1000u-appearance.agingPermille)/1000u*
                    canopyCoverPermille(season,treeIsEvergreen(preset.profile))/1000u);
}

// Deadwood for ArborMeshSettings::deadwoodPermille from the same ecology
// clock as plantAppearance: none before 85% of the lifespan, then twigs, limbs
// and finally the trunk top until 125% of the lifespan (a standing snag).
inline uint32_t treeDeadwoodAtAge(const PlantEnvironment& environment) {
    (void)plantAppearance(environment); // validates the environment
    if(!environment.lifespanTicks)return 0;
    const uint64_t begin=environment.lifespanTicks*85/100,end=environment.lifespanTicks*125/100;
    if(environment.ageTicks<=begin)return 0;
    return uint32_t(std::min<uint64_t>(1000,(environment.ageTicks-begin)*1000/std::max<uint64_t>(1,end-begin)));
}

inline uint32_t treeCanopyAtAge(const TreePreset& preset,const PlantEnvironment& environment,
                               const CanopyPhenology& season) {
    validateCanopyPhenology(season);
    return uint32_t(uint64_t(plantAppearance(environment).foliagePermille)*
                    canopyCoverPermille(season,treeIsEvergreen(preset.profile))/1000);
}
} // namespace aiverse::terraweave
