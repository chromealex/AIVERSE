#pragma once
// TerraWeave Caverns Stage41: shared navigation DATA provider, NOT a pathfinder.
// A*/HPA*/FlowField/Hybrid, nav::Mesh and custom solvers consume the same
// revisioned source and deterministic topology. No game-module or renderer deps.
// Coordinates in signed centimetres; no floating-point gameplay decisions.
#include "engine/world/TerraWeaveCavernsSdfSpatialIndex.h"
#include "engine/world/TerraWeaveCavernsRaycast.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include "engine/core/FixedMath.h"
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::terraweave::caverns {

enum class CaveTraversal : uint8_t {
    Ground, Flying, Swimming, Climbing, Custom
};
struct CaveAgentProfile {
    CaveTraversal traversal=CaveTraversal::Ground;
    int32_t radiusCm=30;
    int32_t heightCm=180;
    int32_t maxStepCm=45;
    // Ground/surface queries: sample up to this far below the cell centre
    // to detect a support floor. Flying ignores support.
    int32_t groundProbeCm=100;
    int32_t sampleCm=25;
    uint32_t areaMask=0xffffffffu;
};
struct CaveNavigationCell {
    PointCm centre{};
    bool traversable=false;
    bool hasFloor=false;
    bool flooded=false;
    uint16_t area=0;
    uint32_t cost=10;  // integer solver cost; never negative
};
struct CaveGraphGrid {
    PointCm origin{};
    uint32_t width=1,height=1,depth=1;
    int32_t cellCm=100;
    uint32_t maxCells=65536;
};
// Cells around the two ends of a way, `margin` cells more on each side, inside of the world. Width 0: they are more than `most`.
CaveGraphGrid caveGridBetween(PointCm a,PointCm b,int32_t cellCm,int32_t margin,uint32_t most);
struct CaveNavigationChange {
    uint64_t fromRevision=0,toRevision=0;
    CaveDirtyBounds bounds{}; // half-open, with caller-provided halo
    bool fullRebuild=false;
};
struct CaveNavigationCallbacks {
    // Water, hazards, climbable surfaces and custom costs belong to their
    // existing engine owners (NEREID, PHYSIS, project ECS).
    // These callbacks are sampled from one immutable published world epoch.
    std::function<bool(PointCm)> submerged;
    std::function<bool(PointCm,PointCm)> climbable;
    std::function<uint32_t(PointCm,CaveTraversal)> traversalCost;
    std::function<bool(PointCm,PointCm,const CaveAgentProfile&)> customLink;
    std::function<uint16_t(PointCm)> areaAt;
    // Optional compatibility with local chart support axis (e.g. PHYSIS).
    std::function<bool(PointCm)> groundSupportAllowed;
    // Optional unit up in provider/chart coordinates; nullopt means no
    // grounded traversal. Only Ground uses this frame; other modes retain policy.
    std::function<std::optional<Vec3>(PointCm)> groundUp;
};
// Inclusive centimetre bounds; immutable, owner-published residency policy.
using CaveResidencyCheck=std::function<bool(PointCm,PointCm)>;
class CaveNavigationDataProvider {
public:
    explicit CaveNavigationDataProvider(
        std::shared_ptr<const CaveSnapshotSpatialIndex> index,
        CaveNavigationCallbacks callbacks={},uint64_t environmentRevision=0,
        CaveResidencyCheck residency={},uint64_t scopeId=0)
        :index_(std::move(index)),callbacks_(std::move(callbacks)),
         environmentRevision_(environmentRevision),residency_(std::move(residency)),scopeId_(scopeId){
        if(!index_||!index_->revision())
            throw std::invalid_argument("Caverns navigation source epoch");
    }
    uint64_t scopeId()const noexcept{return scopeId_;}
    uint64_t revision()const noexcept{return index_->revision();}
    uint64_t environmentRevision()const noexcept{return environmentRevision_;}
    const CaveSnapshotSpatialIndex& sdf()const noexcept{return *index_;}
    std::shared_ptr<const CaveSnapshotSpatialIndex> indexedSource()const{
        return index_;
    }
    bool hasResidencyFilter()const noexcept{return bool(residency_);}
    bool orientedGround(const CaveAgentProfile& agent)const noexcept{
        return agent.traversal==CaveTraversal::Ground&&bool(callbacks_.groundUp);
    }
    // The rules of a place and of a step are in engine/fledge/cave_walk.fdg; CaveWalk.cpp asks the callbacks for it.
    bool chartYCompatible(PointCm p,const CaveAgentProfile& agent)const;
    // Whether all that a body needs from a to b is loaded.
    bool residentSegment(PointCm a,PointCm b,const CaveAgentProfile& agent)const;
    static void validateProfile(CaveAgentProfile p) {
        if(p.radiusCm<0||p.radiusCm>10000||
           p.heightCm<1||p.heightCm>10000||
           p.maxStepCm<0||p.maxStepCm>10000||
           p.groundProbeCm<1||p.groundProbeCm>10000||
           p.sampleCm<1||p.sampleCm>1000)
            throw std::invalid_argument("Caverns agent profile");
    }
    // Whether a body is free of walls, and whether ground below carries it: nine lines along its height, one down.
    bool clearAt(PointCm p,const CaveAgentProfile& agent)const;
    bool hasSupport(PointCm p,const CaveAgentProfile& agent)const;
    CaveNavigationCell sample(PointCm p,const CaveAgentProfile& agent)const;
    // Strict directed edge legality. Asymmetric costs/one-way links are
    // allowed by custom algorithms but require the caller's own policy.
    bool canTraverse(PointCm a,PointCm b,const CaveAgentProfile& agent,bool requireChartY=false)const;
    // Whether each part of a way from start over the points to goal can be taken; false also for more than 1048576 places to look at.
    bool holdsWay(PointCm start,PointCm goal,const std::vector<PointCm>& way,const CaveAgentProfile& agent,bool requireChartY=false)const;
    // The floors of a column from low to high, each step: the lowest height of a piece where the body may be, and its area.
    // One more than `most` says that there are too many.
    std::vector<std::pair<int64_t,uint16_t>> floors(int64_t x,int64_t z,int64_t low,int64_t high,int32_t step,uint32_t most,const CaveAgentProfile& agent)const;
    // Steps to the cells next to one, in -X,+X,-Y,+Y,-Z,+Z order: `out` gets pairs of cell and cost.
    int32_t steps(const CaveGraphGrid& grid,uint32_t cell,const CaveAgentProfile& agent,std::span<int32_t,12> out)const;
    // Steps from one block of cells to another: cell, cell, cost.
    std::vector<int32_t> gates(const CaveGraphGrid& grid,uint32_t block,const CaveAgentProfile& agent)const;
private:
    template<class Call>auto walk(const CaveAgentProfile& agent,Call call)const;
    std::shared_ptr<const CaveSnapshotSpatialIndex> index_;
    CaveNavigationCallbacks callbacks_;
    uint64_t environmentRevision_=0;
    CaveResidencyCheck residency_;
    uint64_t scopeId_=0;
};
} // namespace nemi::terraweave::caverns
