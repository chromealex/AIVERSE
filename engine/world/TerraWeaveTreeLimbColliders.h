// TerraWeave Arbor limb colliders: capsules along the SAME presentation
// centrelines the bark mesh is built from (branchCurves of buildArborMesh,
// including natural limb kinks and senescent deadwood), for one tree that a
// player can walk up to (hero trees, museum exhibits, climbable trees).
//
// Forests keep the cheap one-capsule-per-trunk path in TerraWeaveTreeColliders.h.
// This is presentation/host collision only: it does not make a tree
// authoritative simulation state. Units are the skeleton's local centimetres;
// TerraWeaveTreeCollidersBox3D.h converts them to Box3D bodies.
#pragma once
#include "engine/world/TerraWeaveArborMesh.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace nemi::terraweave {

struct TreeLimbCapsule {
    float ax=0,ay=0,az=0;   // segment end points (cm, tree-local)
    float bx=0,by=0,bz=0;
    float radiusCm=0;
    int32_t branch=-1;      // TreeSkeleton::branches index (0 = trunk)
};

struct TreeLimbColliderSettings {
    int32_t minRadiusCm=6;          // thinner wood (twigs) gets no collider
    int32_t maxLowestPointCm=100000;// skip segments entirely above this height (unreachable crown)
    uint32_t radiusPermille=1000;   // collider radius vs visible bark radius
    bool includeTrunk=true;
    size_t maxCapsules=2048;
};

inline std::vector<TreeLimbCapsule> treeLimbCapsules(const TreeSkeleton& livingTree,
        const ArborMeshSettings& mesh,const TreeLimbColliderSettings& settings={}) {
    if(settings.minRadiusCm<1||settings.radiusPermille<100||settings.radiusPermille>2000||
       settings.maxCapsules<1||settings.maxCapsules>65536||mesh.deadwoodPermille>1000)
        throw std::invalid_argument("TerraWeave limb collider settings");
    return fledge::treeCapsules(livingTree,nullptr,mesh,settings);
}

// Capsules of a continuous life pose (ArborGrowthView): the visible part of
// every reference curve with the view's radii. Unborn wood (visible 0 or thin
// radius) and shed/broken-off wood get no capsule, so colliders follow the
// current age exactly. Units: reference-skeleton centimetres (multiply by the
// host's size scale).
inline std::vector<TreeLimbCapsule> treeLimbCapsules(const ArborGrowthView& growth,
        const ArborMeshSettings& mesh,const TreeLimbColliderSettings& settings={}) {
    if(settings.minRadiusCm<1||settings.radiusPermille<100||settings.radiusPermille>2000||
       settings.maxCapsules<1||settings.maxCapsules>65536)
        throw std::invalid_argument("TerraWeave limb collider settings");
    if(!growth.reference)throw std::invalid_argument("TerraWeave Arbor growth view reference");
    return fledge::treeCapsules(*growth.reference,&growth,mesh,settings);
}

} // namespace nemi::terraweave
