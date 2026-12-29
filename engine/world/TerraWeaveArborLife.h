// TerraWeave Arbor life: ONE tree topology for the whole life of a tree.
//
// The mature seeded skeleton (generateTree of the preset profile) is the
// reference topology. planArborLife gives every branch a birth time, a growth
// duration and a senescence schedule (when it starts to shed, how long it
// takes, how much of it remains); arborGrowthView evaluates them for one
// ArborLifeState into an ArborGrowthView: the visible fraction of every
// reference curve (a limb grows by extending its tip along its mature path and
// breaks by losing it again from the tip inward), its radii, every leaf
// cluster's position/scale, and per-branch bark / per-leaf colour tints.
// Every view of one plan has the same mesh layout (buildArborGrowthMesh), so
// hosts can blend vertex keys or evaluate the view per frame: growth and death
// are continuous, never a swap between differently branched trees.
//
// Presentation only (game-independent): live ForestScene/ForestEcology keep
// their own policies. Pure function of (preset profile, seed, state):
// deterministic, no clocks, no global state.
#pragma once
#include "engine/world/fledge/TreeLife.h"
#include "engine/world/TerraWeaveArborMesh.h"
#include "engine/world/TerraWeaveTreePresets.h"
#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace nemi::terraweave {

struct ArborLifeState {
    uint32_t maturityPermille = 1000;   // growth clock: 0 seed, 1000 mature
    uint32_t sizePermille = 1000;       // whole-tree scale (plantAppearance)
    uint32_t leafCoveragePermille = 1000;
    uint32_t agingPermille = 0;         // leaf senescence colour, bark weathering
    uint32_t deadwoodPermille = 0;      // shedding / breakage / snag
    constexpr bool operator==(const ArborLifeState&) const = default;
};

// The state of the same ecology clock the stage recipes use
// (plantAppearance, treeCanopyAtGrowth, treeDeadwoodAtAge).
inline ArborLifeState arborLifeStateAt(const TreePreset& preset,const PlantEnvironment& environment,
                                       const CanopyPhenology& season={}) {
    const auto appearance=plantAppearance(environment);
    ArborLifeState s;
    s.maturityPermille=environment.matureTicks==0?1000u:
        uint32_t(std::min<uint64_t>(1000,environment.ageTicks*1000/environment.matureTicks));
    s.sizePermille=appearance.sizePermille;
    s.leafCoveragePermille=treeCanopyAtGrowth(preset,environment,season);
    s.agingPermille=appearance.agingPermille;
    s.deadwoodPermille=treeDeadwoodAtAge(environment);
    return s;
}

// Tint headroom: tints are stored as RGBA8 multipliers divided by these, and
// the host multiplies the bark/leaf material base colour by them once, so a
// green leaf texture can still turn yellow (red > 1) through vertex colour.
inline constexpr float kArborBarkTintHeadroom[3]={2.0f,2.0f,2.0f};
inline constexpr float kArborLeafTintHeadroom[3]={2.6f,1.15f,1.0f};

struct ArborBranchLife {
    float attach = 0;          // parameter on the parent's reference curve (0 for the trunk)
    float birth = 0, grow = 1; // growth clock (raw units, see ArborLifePlan::growthSpan)
    float shedStart = 1000, shedWindow = 100, finalKeep = 1; // deadwood clock (permille)
    uint32_t depth = 0;
};

struct ArborLifePlan {
    TreeSkeleton reference;
    std::vector<ArborBranchLife> branches;
    std::vector<float> leafFraction; // owner-curve parameter of each leaf on the mature tree
    std::vector<float> leafOrder;    // 0..1: leaves with high order colour and drop first
    float trunkLow = .2f;            // visible trunk fraction of a seedling
    float trunkSpan = .75f;          // raw growth time until the trunk reaches full height
    float growthSpan = 1;            // raw growth time of the whole crown (maturity 1000)
};

inline ArborLifePlan planArborLife(TreeSkeleton reference) { return fledge::treeLife(std::move(reference)); }
inline ArborLifePlan planArborLife(const TreeProfile& matureProfile,uint64_t seed) {
    return planArborLife(generateTree(matureProfile,seed,TreeLOD::High));
}

inline ArborGrowthView arborGrowthView(const ArborLifePlan& plan,const ArborLifeState& state) {
    if(state.maturityPermille>1000||state.sizePermille>2000||state.leafCoveragePermille>1000||
       state.agingPermille>1000||state.deadwoodPermille>1000)
        throw std::invalid_argument("TerraWeave Arbor life state");
    return fledge::treeLifeView(plan,state);
}

// Bark surface response by age for hosts that blend material parameters per
// frame: young bark is smooth (weak normal map, less rough), mature bark is the
// texture as authored, old and dead bark deeply furrowed, dry and rough.
struct ArborBarkSurface { float normalScale = 1, roughness = .9f, occlusion = 1; };
inline ArborBarkSurface arborBarkSurface(const ArborLifeState& s) { return fledge::treeLifeBark(s); }

// Key ages for a blended life (dense where shape changes fast: early growth
// and death; sparse over the stable mature plateau).
inline std::vector<float> arborLifeKeyAges(const PlantEnvironment& environment,float maxAgeTicks,uint32_t count) {
    if(count<4||count>256||!(maxAgeTicks>0))throw std::invalid_argument("TerraWeave Arbor life keys");
    return fledge::treeLifeAges(environment.matureTicks,environment.lifespanTicks,maxAgeTicks,count);
}

} // namespace nemi::terraweave
