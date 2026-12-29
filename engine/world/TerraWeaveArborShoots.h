// Tree-local centimetres; botanical presentation derived from TreeSkeleton.
#pragma once
#include "TerraWeaveBotanicalAppearance.h"
#include "engine/world/fledge/TreeShoots.h"

namespace nemi::terraweave {
using ArborShootVector=arbor_detail::V3;
struct ArborShoot {
    uint64_t id;
    int32_t ownerBranch,parentShoot; // -1 attaches directly to structural wood
    float branchT,parentStation;
    ArborShootVector baseCm,midCm,tipCm;
    float baseRadiusCm,tipRadiusCm;
};
struct ArborShootLeaf {
    uint64_t id;
    uint32_t shootIndex;
    float station;
    ArborShootVector baseCm,direction,side;
    float lengthCm,widthCm,petioleCm;
};
struct ArborShootLayout {
    std::vector<ArborShoot> shoots;
    std::vector<ArborShootLeaf> leaves;
};

struct ArborSprigPlacement {
    uint32_t parentShoot,sourceShoot;
    float station;
    ArborShootVector rootCm,heading,side;
};

// The two woody segments share the exact midpoint. Consumers can tessellate
// them independently and still attach any leaf at exactly the same station.
inline ArborShootVector arborShootPoint(const ArborShoot& shoot,float station) { return fledge::treeShootPoint(shoot,station); }

inline ArborShootLayout buildArborShootLayout(const TreeSkeleton& livingTree,const TreePreset& preset,
        const ArborMeshSettings& settings,unsigned maxShootsPerBranch=3) {
    if(livingTree.speciesId!=preset.profile.speciesId||maxShootsPerBranch>12||settings.leafCoveragePermille>1000||settings.deadwoodPermille>1000)
        throw std::invalid_argument("Arbor shoot layout species or budget");
    return fledge::treeShoots(livingTree,settings,preset.name,maxShootsPerBranch);
}

// Reuse complete native sprigs (woody axis, all laterals and all needles).
// Rigid placement preserves the physical needle dimensions on every copy.
inline std::vector<ArborSprigPlacement> buildArborConiferSprigs(const ArborShootLayout& crown,const TreePreset& preset){
    return fledge::treeSprigCopies(crown,preset.name);
}
} // namespace nemi::terraweave
