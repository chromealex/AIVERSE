#pragma once
// Dynamic aperture collision overlay for the existing native nav::Source.
// Derived navigation only. Does not own SpatialWorld, entities or graphs.
// Collision snapshots are copied after authoritative physics commits.
#include "engine/buildings/BuildingNavSource.h"
#include "engine/buildings/BuildingApertureOwner.h"
#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace nemi::building {

class BuildingDynamicNavSource final {
public:
    // The static source must outlive this view, and may not be rebuilt
    // while a nav::Mesh is refreshing against it.
    explicit BuildingDynamicNavSource(const BuildingNavSource& base)
        :base_(base){}

    // Refuse a mismatch between aperture-owner state and the *actual*
    // registered SpatialWorld collision. On failure, leave the previous
    // committed source snapshot unchanged and return false. Game owner must
    // keep affected nav tiles dirty until reconciliation succeeds.
    template<class ApertureOwner>
    bool synchronize(const ApertureOwner& owner,
                     const world::SpatialWorld& spatial,
                     std::string* error=nullptr,
                     const std::vector<world::Bounds>& verifiedExtra={}){
        if(!owner.attached()){
            if(error)*error="Aperture owner is not attached";
            return false;
        }
        const auto ids=owner.ownedColliderIds();
        const auto closed=owner.closedColliderBounds();
        std::vector<world::Bounds> updated;
        updated.reserve(closed.size());
        std::vector<uint32_t> leaves;
        std::vector<uint8_t> held;
        for(const auto& [id,bounds]:closed){
            if(!ids.contains(id)){
                if(error)*error="Aperture closed collider does not belong to owner";
                return false;
            }
            leaves.push_back(id);held.push_back(1);
            updated.push_back(bounds);
        }
        for(uint32_t id:ids)
            if(!closed.contains(id)){leaves.push_back(id);held.push_back(0);}
        const auto answers=[&](int32_t,int32_t i,int32_t there){
            return int64_t(rules::isInWorld(spatial,leaves[size_t(i)],there?&updated[size_t(i)]:nullptr));
        };
        if(const auto wrong=rules::leavesAgree(held,rules::asker(answers));wrong>=0){
            if(error)*error=held[size_t(wrong)]?"Aperture collision is not committed in SpatialWorld":
                "Opened aperture still has a registered blocking collider";
            return false;
        }
        // Until the authoritative full endpoint, navigation must not
        // choose a route through the physical gap between moving leaves.
        for(const auto& pose:owner.poses())
            if(!pose.open)updated.push_back(pose.bounds);
        updated.insert(updated.end(),verifiedExtra.begin(),verifiedExtra.end());
        blockers_=std::move(updated);
        if(error)error->clear();
        return true;
    }

    void spans(int32_t x,int32_t z,std::vector<nav::Span>& out)const{
        std::vector<nav::Span> original;
        base_.spans(x,z,original);
        if(original.empty())return;
        const auto heights=heightsOf(original);
        std::vector<uint8_t> marks(original.size());
        rules::groundStays(ground(),x,z,heights,blockers_,marks);
        for(size_t i=0;i<original.size();++i)if(marks[i])out.push_back(original[i]);
    }

    // Span indices passed by nav::Mesh refer to the FILTERED lists. Translate
    // them back to their original source index before delegating a link.
    // Otherwise removing one lower floor would connect the wrong upper floor.
    bool link(int32_t x0,int32_t z0,uint32_t i,
              int32_t x1,int32_t z1,uint32_t j)const{
        std::vector<nav::Span> as,bs;
        base_.spans(x0,z0,as);base_.spans(x1,z1,bs);
        // Both must be among the standing surfaces that are left, and the crossing midpoint
        // must be free of dynamic blockers at the higher surface elevation.
        std::array<int32_t,2> which{};
        return rules::groundBetween(ground(),{x0,z0,x1,z1},heightsOf(as),heightsOf(bs),i,j,blockers_,which)&&
            base_.link(x0,z0,uint32_t(which[0]),x1,z1,uint32_t(which[1]));
    }

    const nav::Config& config()const noexcept{return base_.config();}
    size_t blockerCount()const noexcept{return blockers_.size();}

private:
    rules::Ground ground()const{
        const auto& c=base_.config();
        return {c.originX,c.originZ,c.cell,base_.standingHeight()};
    }
    static std::vector<Real> heightsOf(const std::vector<nav::Span>& list){
        std::vector<Real> out;out.reserve(list.size());
        for(const auto& span:list)out.push_back(span.y);
        return out;
    }
    const BuildingNavSource& base_;
    std::vector<world::Bounds> blockers_;
};

// Register this callback for Navigation on the existing graph-change router.
// Keep the source alive while nav::Mesh uses it. Acknowledgement is only a
// successful overlay snapshot and dirty-tile mark, NOT a completed rebuild.
// The existing nav owner later calls mesh.refresh(source) on its own phase.
inline BuildingGraphChangeRouter::Consumer buildingDynamicNavInvalidator(
    BuildingDynamicNavSource& source,
    const BuildingApertureOwner& apertures,
    const world::SpatialWorld& spatial,nav::Mesh& mesh){
    return [&source,&apertures,&spatial,&mesh](
        const BuildingGraphChange& change){
        if(!mesh.built()||!source.synchronize(apertures,spatial))
            return false;
        markBuildingNavCollisionChanged(mesh,change.bounds);
        return true;
    };
}


// Use this variant when the alternate two-leaf collider owner is selected.
// It delegates to the same physical snapshot validation and existing
// native nav::Mesh dirty-tile mechanism; never combine both owners for
// the same aperture.
template<class ApertureOwner>
inline BuildingGraphChangeRouter::Consumer buildingDualLeafNavInvalidator(
    BuildingDynamicNavSource& source,
    const ApertureOwner& apertures,
    const world::SpatialWorld& spatial,nav::Mesh& mesh){
    return [&source,&apertures,&spatial,&mesh](
        const BuildingGraphChange& change){
        if(!mesh.built()||!source.synchronize(apertures,spatial))
            return false;
        markBuildingNavCollisionChanged(mesh,change.bounds);
        return true;
    };
}
} // namespace nemi::building
