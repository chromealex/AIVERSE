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

namespace aiverse::terraweave {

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
    const TreeSkeleton tree=mesh.deadwoodPermille?senescentTree(livingTree,mesh.deadwoodPermille):livingTree;
    using namespace arbor_detail;
    std::vector<BranchCurve> curves;
    if(mesh.organicBranches)curves=branchCurves(tree,mesh);
    std::vector<TreeLimbCapsule> out;
    const float scale=float(settings.radiusPermille)*.001f;
    for(size_t i=0;i<tree.branches.size();++i) {
        const auto& b=tree.branches[i];
        if(b.parent<0&&!settings.includeTrunk)continue;
        const float dx=float(b.x1-b.x0),dy=float(b.y1-b.y0),dz=float(b.z1-b.z0);
        if(dx*dx+dy*dy+dz*dz<1.f)continue;                       // removed deadwood slot
        if(std::max(b.startRadiusCm,b.endRadiusCm)<settings.minRadiusCm)continue;
        // Conifer limbs are rendered at 30% radius (see buildArborMesh).
        const float thin=mesh.naturalConifer&&std::abs(dy)<.95f*std::sqrt(dx*dx+dy*dy+dz*dz)&&b.parent>=0?.30f:1.f;
        const uint32_t rings=curves.empty()?std::max(1u,std::min(8u,uint32_t(std::sqrt(dx*dx+dy*dy+dz*dz)/150.f)+1u)):curves[i].rings;
        const auto at=[&](float t){
            if(!curves.empty())return curveSample(curves[i],t);
            return V3{float(b.x0)+dx*t,float(b.y0)+dy*t,float(b.z0)+dz*t};
        };
        const auto ringT=[&](uint32_t ring){
            const float step=float(ring)/float(rings);
            return curves.empty()?step:curveRingT(curves[i],step);
        };
        for(uint32_t ring=0;ring<rings;++ring) {
            const float t0=ringT(ring),t1=ringT(ring+1);
            // The thinner end decides: a capsule never sticks out of the bark.
            const float r=(float(b.startRadiusCm)*(1-t1)+float(b.endRadiusCm)*t1)*thin*scale;
            if(r<float(settings.minRadiusCm))break;              // tapering further: done with this limb
            const V3 p=at(t0),q=at(t1);
            if(std::min(p.y,q.y)>float(settings.maxLowestPointCm))continue;
            if(out.size()>=settings.maxCapsules)throw std::length_error("TerraWeave limb collider budget");
            out.push_back({p.x,p.y,p.z,q.x,q.y,q.z,r,int32_t(i)});
        }
    }
    return out;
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
    arbor_detail::validateGrowthView(growth,mesh);
    using namespace arbor_detail;
    const TreeSkeleton& tree=*growth.reference;
    const auto curves=branchCurves(tree,mesh);
    std::vector<TreeLimbCapsule> out;
    const float scale=float(settings.radiusPermille)*.001f;
    for(size_t i=0;i<tree.branches.size();++i) {
        const auto& b=tree.branches[i];
        if(b.parent<0&&!settings.includeTrunk)continue;
        const float dx=float(b.x1-b.x0),dy=float(b.y1-b.y0),dz=float(b.z1-b.z0);
        const float k=growth.visible[i];
        if((dx*dx+dy*dy+dz*dz)*k*k<1.f)continue;                 // unborn or shed wood
        const float r0=growth.startRadius[i],r1=growth.endRadius[i];
        if(std::max(r0,r1)*scale<float(settings.minRadiusCm))continue;
        const uint32_t rings=curves[i].rings;
        for(uint32_t ring=0;ring<rings;++ring) {
            const float u0=curveRingT(curves[i],float(ring)/float(rings)),u1=curveRingT(curves[i],float(ring+1)/float(rings));
            const float r=(r0*(1-u1)+r1*u1)*scale;
            if(r<float(settings.minRadiusCm))break;
            const V3 p=curveSample(curves[i],u0*k),q=curveSample(curves[i],u1*k);
            if(std::min(p.y,q.y)>float(settings.maxLowestPointCm))continue;
            if(out.size()>=settings.maxCapsules)throw std::length_error("TerraWeave limb collider budget");
            out.push_back({p.x,p.y,p.z,q.x,q.y,q.z,r,int32_t(i)});
        }
    }
    return out;
}

} // namespace aiverse::terraweave
