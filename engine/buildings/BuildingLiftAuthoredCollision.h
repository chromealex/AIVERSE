#pragma once
// Imported geometry publication into the existing SpatialWorld. No controller,
// independent tick, ECS or alternate solver. Sparse owner-phase box batches.
#include "engine/buildings/BuildingBoxes.h"
#include "engine/buildings/BuildingLiftAuthoredPose.h"
#include "engine/mechanics/world/SpatialWorld.h"
#include <map>
#include <optional>
#include <set>
#include <utility>

namespace nemi::building {
class BuildingLiftAuthoredCollision {
    using Controller=lib::systems::BuildingLiftController;
    struct Lease {uint32_t id=0;uint64_t generation=0;world::Bounds bounds;};
    using LocalBoxes=std::map<std::string,std::vector<world::Bounds>>;
public:
    using Ids=std::map<std::string,std::vector<uint32_t>>;
    // Plan a deterministic contiguous ID slice within the caller's reserved
    // namespace. No world mutation; input row order does not affect IDs.
    // The full geometry and motion binding are still validated by attach().
    static std::optional<Ids> planIds(const Json& doc,uint32_t feature,
                                      uint64_t first,uint64_t last){
        if(!first||first>last||last>UINT32_MAX)return {};
        const auto layout=BuildingLiftAuthoredLayout::read(doc["motion"],feature);
        if(!layout)return {};
        const auto boxes=readBoxes(doc,*layout);
        if(!boxes)return {};
        size_t total=0;
        for(const auto& [id,local]:*boxes)total+=local.size();
        if(total>last-first+1)return {};
        Ids result;
        for(const auto& [id,local]:*boxes){
            auto& slice=result[id];
            slice.reserve(local.size());
            for(size_t i=0;i<local.size();++i)slice.push_back(uint32_t(first++));
        }
        return result;
    }

    // The existing navigation owner supplies an invalidation callback.
    // Called after successful publication; must not throw.
    using Dirty=std::function<void(const world::Bounds&)>;
    BuildingLiftAuthoredCollision()=default;
    BuildingLiftAuthoredCollision(const BuildingLiftAuthoredCollision&)=delete;
    BuildingLiftAuthoredCollision& operator=(const BuildingLiftAuthoredCollision&)=delete;
    BuildingLiftAuthoredCollision(BuildingLiftAuthoredCollision&&)=delete;
    BuildingLiftAuthoredCollision& operator=(BuildingLiftAuthoredCollision&&)=delete;

    // layout and local boxes come from the SAME reviewed immutable resource.
    // Host reserves disjoint collider IDs and must not also attach generated
    // platform/door collision. All methods run under world-owner exclusion.
    bool attach(world::SpatialWorld& spatial,const Json& doc,uint32_t feature,
                const Controller& controller,const Ids& ids,const Dirty& dirty){
        if(spatial_||faulted_||!dirty)return false;
        auto layout=BuildingLiftAuthoredLayout::read(doc["motion"],feature);
        if(!layout)return false;
        auto frame=layout->project(controller);
        if(!frame)return false;
        auto read=readBoxes(doc,*layout);
        if(!read)return false;
        auto& boxes=*read;
        if(ids.size()!=boxes.size())return false;
        std::map<uint32_t,world::Bounds> desired;
        if(!build(*frame,boxes,ids,desired))return false;
        std::vector<world::BoxUpdate> updates;updates.reserve(desired.size());
        std::map<uint32_t,Lease> leases;
        for(const auto& [id,b]:desired){
            updates.push_back({id,0,b});
            leases.emplace(id,Lease{id,0,b});
        }
        auto savedIds=ids;
        if(!spatial.applyBoxBatch(updates))return false;
        for(auto& [id,l]:leases)l.generation=spatial.colliderGeneration(id);
        spatial_=&spatial;layout_=std::move(layout);boxes_=std::move(boxes);ids_=std::move(savedIds);
        leases_=std::move(leases);published_=std::move(frame);
        for(const auto& [id,l]:leases_){(void)id;dirty(l.bounds);}
        return true;
    }
    enum class MotionCheck { Clear, Obstructed, OwnershipFault };
    // Conservative clear aperture between the two fully open landing leaves.
    // This is the leaf gap, not a proof of a traversable landing or a nav link.
    std::optional<world::Bounds> landingAperture(const Controller& controller,uint32_t floor)const{
        if(!spatial_||faulted_||!published_||!layout_||
           !controller.readyAt(floor)||preflight(controller)!=MotionCheck::Clear)return {};
        const auto pair=layout_->landingDoorPair(floor);
        if(!pair)return {};
        const auto a=boxesOf(pair->negative),b=boxesOf(pair->positive);
        world::Bounds gap;
        if(!liftPassage::gap(a,b,pair->alongX,gap))return {};
        return gap;
    }
    // Test a straight, translation-only passage across the landing aperture.
    // The motor supplies both endpoint volumes and remains responsible for
    // external obstacles, floor support, actor ownership and path history.
    bool fitsLandingPassage(const Controller& controller,uint32_t floor,
                            const world::Bounds& from,const world::Bounds& to)const{
        if(!liftPassage::moved(from,to))return false;
        const auto gap=landingAperture(controller,floor);
        const auto pair=layout_?layout_->landingDoorPair(floor):std::nullopt;
        if(!gap||!pair)return false;
        // Only a horizontal normal-axis crossing is certified here.
        return liftPassage::through(from,to,*gap,pair->alongX,leaseBoxes());
    }
    // Conservative landing validation for a straight completed crossing.
    // The motor supplies the actor's current box lease (or zero for a body
    // without a SpatialWorld collider). Never ignore an unverified ID.
    // Only solid external boxes can establish full-footprint floor support;
    // triangle bounds are blockers, not proof of a supporting surface.
    bool hasClearSupportedLanding(const Controller& controller,uint32_t floor,
                                  const world::Bounds& from,const world::Bounds& to,
                                  uint32_t actorId,uint64_t actorGeneration,
                                  Real tolerance)const{
        const auto zero=Real::fromInt(0);
        if(tolerance<zero||tolerance>Real::fromRatio(100,1000)||
           !fitsLandingPassage(controller,floor,from,to))return false;
        if(actorId){
            if(!actorGeneration||leases_.contains(actorId)||
               spatial_->colliderGeneration(actorId)!=actorGeneration||
               !same(spatial_->colliders().at(actorId).bounds,to))return false;
        }else if(actorGeneration)return false;
        const auto way=swept(from,to);
        std::vector<world::Bounds> close;
        for(auto id:spatial_->query(way))
            if(id!=actorId)close.push_back(spatial_->colliders().at(id).bounds);
        if(liftPassage::hits(way,close))return false;
        // Reject destinations still on the cabin footprint, including
        // partial overlap; support must belong to the external world.
        const auto pose=controller.platformPose();
        const auto x0=Real::fromRatio(int64_t(std::llround(double(pose.x0)*1000.)),1000);
        const auto x1=Real::fromRatio(int64_t(std::llround(double(pose.x1)*1000.)),1000);
        const auto z0=Real::fromRatio(int64_t(std::llround(double(pose.z0)*1000.)),1000);
        const auto z1=Real::fromRatio(int64_t(std::llround(double(pose.z1)*1000.)),1000);
        if(to.min.x<x1&&to.max.x>x0&&to.min.z<z1&&to.max.z>z0)return false;
        const world::Bounds below{{to.min.x,to.min.y-tolerance-Real::fromRatio(1,1000),to.min.z},
                                  {to.max.x,to.min.y,to.max.z}};
        close.clear();
        for(auto id:spatial_->query(below))
            if(id!=actorId&&!leases_.contains(id)&&spatial_->isBoxCollider(id))
                close.push_back(spatial_->colliders().at(id).bounds);
        return liftPassage::carried(to,close,tolerance);
    }
    // Query only committed geometry under the existing world owner phase.
    // The motor supplies the complete body bounds, not just its origin.
    bool admitsPassenger(const Controller& controller,const world::Bounds& body,
                         Real feetTolerance)const{
        if(!spatial_||faulted_||!published_||!layout_||
           preflight(controller)!=MotionCheck::Clear||
           !layout_->supportsPassenger(controller,body.min,body.max,feetTolerance))return false;
        // Conservative full-volume clearance against authored cabin/door/
        // shaft boxes. Touching the floor is allowed, penetration is not.
        return !liftPassage::hits(body,leaseBoxes());
    }

    // Read-only preflight of a temporary controller; caller holds the same
    // exclusive world phase through subsequent publication.
    // External box updates are staged by the authoritative body owner.
    // Validate leases independently; do not transfer their lifetime to us.
    bool validatePassengerBoxes(const std::vector<world::BoxUpdate>& riders)const{
        if(!spatial_||faulted_)return false;
        std::set<uint32_t> seen;
        for(const auto& r:riders){
            if(!r.id||!r.expectedGeneration||leases_.contains(r.id)||
               !seen.insert(r.id).second||!valid(r.bounds)||
               !spatial_->isBoxCollider(r.id)||
               spatial_->colliderGeneration(r.id)!=r.expectedGeneration)return false;
        }
        return true;
    }
    MotionCheck preflight(const Controller& controller,const std::vector<world::BoxUpdate>& riders={})const{
        if(!spatial_||faulted_)return MotionCheck::OwnershipFault;
        auto frame=layout_->project(controller);
        std::map<uint32_t,world::Bounds> desired;
        if(!frame||!build(*frame,boxes_,ids_,desired)||desired.size()!=leases_.size()||
           (published_&&frame->revision<published_->revision))return MotionCheck::OwnershipFault;
        std::vector<uint32_t> changed;
        for(const auto& [id,l]:leases_){
            auto it=spatial_->colliders().find(id);
            if(it==spatial_->colliders().end()||it->second.generation!=l.generation||
               !same(it->second.bounds,l.bounds)||!desired.contains(id))return MotionCheck::OwnershipFault;
            if(!same(l.bounds,desired.at(id)))changed.push_back(id);
        }
        if(!validatePassengerBoxes(riders))return MotionCheck::OwnershipFault;
        return checkSweep(desired,changed,riders);
    }
    bool synchronize(const Controller& controller,const Dirty& dirty,
                     const std::vector<world::BoxUpdate>& riders={}){
        if(!spatial_||faulted_||!dirty)return false;
        auto fail=[&](){faulted_=true;published_.reset();return false;};
        auto frame=layout_->project(controller);
        std::map<uint32_t,world::Bounds> desired;
        if(!frame||!build(*frame,boxes_,ids_,desired)||desired.size()!=leases_.size()||
           (published_&&frame->revision<published_->revision))return fail();
        std::vector<uint32_t> changed;
        for(const auto& [id,l]:leases_){
            auto it=spatial_->colliders().find(id);
            if(it==spatial_->colliders().end()||it->second.generation!=l.generation||
               !same(it->second.bounds,l.bounds)||!desired.contains(id))return fail();
            if(!same(l.bounds,desired.at(id)))changed.push_back(id);
        }
        if(!validatePassengerBoxes(riders)||checkSweep(desired,changed,riders)!=MotionCheck::Clear)return fail();
        if(changed.empty()&&riders.empty()){published_=std::move(frame);return true;}
        std::vector<world::BoxUpdate> updates;updates.reserve(changed.size()+riders.size());
        for(auto id:changed)updates.push_back({id,leases_.at(id).generation,desired.at(id)});
        updates.insert(updates.end(),riders.begin(),riders.end());
        if(!spatial_->applyBoxBatch(updates))return fail();
        for(auto id:changed){
            auto& l=leases_.at(id);dirty(l.bounds);
            l={id,spatial_->colliderGeneration(id),desired.at(id)};
            dirty(l.bounds);
        }
        published_=std::move(frame);
        return true;
    }
    // Explicit teardown before SpatialWorld destruction or restore. Never
    // erase a reused foreign collider ID. Returns false on ownership loss.
    bool detach(const Dirty& dirty){
        if(!spatial_||!dirty)return false;
        bool ok=true;
        for(const auto& [id,l]:leases_){
            if(spatial_->removeIfGeneration(id,l.generation))dirty(l.bounds);
            else ok=false;
        }
        spatial_=nullptr;layout_.reset();boxes_.clear();ids_.clear();leases_.clear();published_.reset();faulted_=false;
        return ok;
    }
    // Detached readback for the existing building world/nav/physics owners.
    // Reject reused IDs and never expose an uncommitted geometry frame.
    std::optional<std::map<uint32_t,world::Bounds>> verifiedBounds()const{
        if(!spatial_||faulted_||!published_)return {};
        std::map<uint32_t,world::Bounds> result;
        for(const auto& [id,lease]:leases_){
            const auto it=spatial_->colliders().find(id);
            if(it==spatial_->colliders().end()||it->second.generation!=lease.generation||
               !same(it->second.bounds,lease.bounds))return {};
            result.emplace(id,lease.bounds);
        }
        return result;
    }
    bool faulted()const{return faulted_;}
    const std::optional<BuildingLiftAuthoredFrame>& published()const{return published_;}
private:
    static world::Bounds swept(const world::Bounds& a,const world::Bounds& b){
        return {{fxMin(a.min.x,b.min.x),fxMin(a.min.y,b.min.y),fxMin(a.min.z,b.min.z)},
                {fxMax(a.max.x,b.max.x),fxMax(a.max.y,b.max.y),fxMax(a.max.z,b.max.z)}};
    }
    std::vector<world::Bounds> leaseBoxes()const{
        std::vector<world::Bounds> out;out.reserve(leases_.size());
        for(const auto& [id,lease]:leases_){(void)id;out.push_back(lease.bounds);}
        return out;
    }
    std::vector<world::Bounds> boxesOf(const std::string& node)const{
        std::vector<world::Bounds> out;
        if(const auto it=ids_.find(node);it!=ids_.end())
            for(auto id:it->second)out.push_back(leases_.at(id).bounds);
        return out;
    }
    MotionCheck checkSweep(const std::map<uint32_t,world::Bounds>& desired,
                           const std::vector<uint32_t>& changed,
                           const std::vector<world::BoxUpdate>& riders)const{
        std::map<uint32_t,const world::BoxUpdate*> moving; // riders by their numbers
        for(const auto& r:riders)moving.emplace(r.id,&r);
        std::vector<world::Bounds> from,to,close;
        std::vector<uint64_t> groups;
        for(const auto& [id,r]:moving){
            from.push_back(spatial_->colliders().at(id).bounds);
            to.push_back(r->bounds);groups.push_back(r->rigidGroup);
        }
        if(!liftPassage::together(from,to,groups))return MotionCheck::OwnershipFault;
        // External static geometry; moving riders are checked separately in
        // relative coordinates, never blindly excluded from collision.
        const auto blocked=[&](const world::Bounds& a,const world::Bounds& b){
            const auto way=swept(a,b);
            close.clear();
            for(auto other:spatial_->query(way))
                if(!leases_.contains(other)&&!moving.contains(other))
                    close.push_back(spatial_->colliders().at(other).bounds);
            return !close.empty()&&liftPassage::hits(way,close);
        };
        for(auto id:changed)
            if(blocked(leases_.at(id).bounds,desired.at(id)))return MotionCheck::Obstructed;
        if(!from.empty()){
            std::vector<world::Bounds> ends;ends.reserve(leases_.size());
            for(const auto& [id,lease]:leases_){(void)lease;ends.push_back(desired.at(id));}
            if(liftPassage::collide(from,to,groups,leaseBoxes(),ends))return MotionCheck::Obstructed;
        }
        for(size_t i=0;i<from.size();++i)
            if(blocked(from[i],to[i]))return MotionCheck::Obstructed;
        return MotionCheck::Clear;
    }
    // The boxes of every part of the layout around its origin; none for a wrong document. engine/fledge/lift_layout.fdg
    static std::optional<LocalBoxes> readBoxes(const Json& doc,const BuildingLiftAuthoredLayout& layout);
    static bool valid(const world::Bounds& b){
        return b.min.x<b.max.x&&b.min.y<b.max.y&&b.min.z<b.max.z;
    }
    static bool same(const world::Bounds& a,const world::Bounds& b){
        return a.min.x==b.min.x&&a.min.y==b.min.y&&a.min.z==b.min.z&&
               a.max.x==b.max.x&&a.max.y==b.max.y&&a.max.z==b.max.z;
    }
    static bool build(const BuildingLiftAuthoredFrame& frame,const LocalBoxes& boxes,const Ids& ids,
                      std::map<uint32_t,world::Bounds>& out){
        for(const auto& n:frame.nodes){
            const auto b=boxes.find(n.id);const auto i=ids.find(n.id);
            if(b==boxes.end()||i==ids.end()||b->second.size()!=i->second.size())return false;
            for(size_t k=0;k<b->second.size();++k){
                const auto& local=b->second[k];const auto id=i->second[k];
                world::Bounds placed{local.min+n.translationFixed,local.max+n.translationFixed};
                if(!id||!valid(placed)||!out.emplace(id,placed).second)return false;
            }
        }
        return true;
    }
    world::SpatialWorld* spatial_=nullptr;
    std::optional<BuildingLiftAuthoredLayout> layout_;
    LocalBoxes boxes_;
    Ids ids_;
    std::map<uint32_t,Lease> leases_;
    std::optional<BuildingLiftAuthoredFrame> published_;
    bool faulted_=false;
};
} // namespace nemi::building
