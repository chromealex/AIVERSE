#pragma once
// Authoritative binary gate / roof-hatch collision owner for generated
// buildings. Uses the EXISTING SpatialWorld and revisioned graph router.
// The authored fraction and stepped motion share one physical AABB formula.
// Graph traversal is authorized only at the fully open, acknowledged endpoint.
#include "engine/buildings/BuildingDoorRules.h"
#include "engine/buildings/BuildingGraphChanges.h"
#include <engine/toolkit/RuntimeBuildingGenerator.h>
#include <cmath>
#include <algorithm>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace nemi::building {

struct BuildingAperturePose {
    std::string socketId;
    uint32_t featureIndex=0;
    BuildingFeatureKind kind=BuildingFeatureKind::PersonnelDoor;
    bool open=false;
    uint64_t revision=0;
    world::Bounds bounds{}; // original fully closed bounds
    uint16_t physicalPermille=0; // committed sliding position, 0..1000
    bool moving=false;
};
struct BuildingApertureUpdate {
    bool collisionCommitted=false;
    bool graphsAcknowledged=false;
    uint64_t revision=0;
    std::string error;
};

inline bool buildingOperableAperture(BuildingFeatureKind kind){
    return kind==BuildingFeatureKind::PersonnelDoor||
           kind==BuildingFeatureKind::LargeGate||
           kind==BuildingFeatureKind::SmallGate||
           kind==BuildingFeatureKind::SlidingRoof;
}
// Runtime functional module: every door/gate/roof socket plus windows that
// the recipe marked operable (a double-hung sash).
inline bool buildingOperableSocket(const BuildingGraphSocket& socket){
    return buildingOperableAperture(socket.kind)||
           (socket.kind==BuildingFeatureKind::Window&&socket.operable);
}
// Shared, side-effect-free conversion: never publish a temporary collider.
inline bool buildingAuthoredAperturePoses(
    const RuntimeBuildingResult& generated,Vec3 origin,uint32_t yaw,
    std::vector<BuildingAperturePose>& out,std::string* error=nullptr){
    auto fail=[&](const char* msg){if(error)*error=msg;return false;};
    if(!generated||!generated.structureGraph||yaw>3)
        return fail("Invalid generated aperture scene");
    const float W=generated.building.constructionSize.width;
    const float H=generated.building.constructionSize.height;
    const float D=generated.building.constructionSize.depth;
    if(!(W>0&&H>0&&D>0))return fail("Invalid construction dimensions");
    std::map<std::string,BuildingAperturePose> staged;
    for(const auto& socket:generated.structureGraph.sockets){
        if(!buildingOperableSocket(socket))continue;
        if(socket.id.empty()||staged.contains(socket.id))
            return fail("Missing or duplicate aperture socket");
        BuildingAperturePose pose;
        pose.socketId=socket.id;
        pose.featureIndex=socket.featureIndex;
        pose.kind=socket.kind;
        // The authored functional recipe may start a door partially
        // open. Its physical AABB and graph-facing open flag must agree
        // with the quantized progress used on the first motion tick.
        if(!std::isfinite(socket.open)||socket.open<0.f||socket.open>1.f)
            return fail("Invalid initial aperture progress");
        pose.physicalPermille=uint16_t(std::clamp(
            int(std::lround(socket.open*1000.f)),0,1000));
        pose.open=pose.physicalPermille==1000;
        pose.revision=1;
        // Store the original full-width slab as the closed reference.
        // This owner models one translating physical slab; use the
        // independent dual-leaf owner for paired sliding panels.
        std::array<float,6> opening{};
        if(!buildingSocketOpening(socket,W,H,D,opening))
            return fail("Invalid operable window sash");
        pose.bounds=buildingBoxToWorld(opening,W,D,origin,yaw);
        staged.emplace(socket.id,std::move(pose));
    }
    std::vector<BuildingAperturePose> result;
    result.reserve(staged.size());
    for(auto& [id,pose]:staged){
        (void)id;
        if(pose.bounds.min.x>=pose.bounds.max.x||
           pose.bounds.min.y>=pose.bounds.max.y||
           pose.bounds.min.z>=pose.bounds.max.z)
            return fail("Invalid authored aperture bounds");
        result.push_back(std::move(pose));
    }
    out=std::move(result);
    if(error)error->clear();return true;
}

class BuildingApertureOwner {
public:
    using ObstructionProbe=std::function<bool(const world::Bounds&)>;
    // IDs are game-owned: exactly one unique dynamic collider per operable
    // socket. The static generated model MUST be the runtime variant with
    // DoorLeaf and RoofPanel excluded from static collision and rendering.
    bool attach(const RuntimeBuildingResult& generated,
                world::SpatialWorld& spatial,
                uint64_t sceneId,Vec3 origin,uint32_t yaw,
                const std::map<std::string,uint32_t>& colliderIds,
                ObstructionProbe obstruction,
                std::string* error=nullptr){
        auto fail=[&](const char* msg){if(error)*error=msg;return false;};
        if(attached_||!generated||!generated.structureGraph||sceneId==0||
           yaw>3||!obstruction)return fail("Invalid aperture scene or safety probe");
        std::vector<BuildingAperturePose> poses;
        if(!buildingAuthoredAperturePoses(generated,origin,yaw,poses,error))return false;
        // This legacy single-slab owner models horizontal slides only.
        for(const auto& pose:poses)
            if(pose.kind==BuildingFeatureKind::Window)
                return fail("Operable windows require BuildingDualLeafOwner / BuildingWorldRuntime");
        std::map<std::string,Entry> staged;
        std::set<uint32_t> seen;
        for(const auto& pose:poses){
            auto it=colliderIds.find(pose.socketId);
            if(it==colliderIds.end()||!it->second||!seen.insert(it->second).second)
                return fail("Missing or duplicate dynamic aperture collider ID");
            Entry e;e.pose=pose;e.colliderId=it->second;
            staged.emplace(pose.socketId,std::move(e));
        }
        if(staged.size()!=colliderIds.size())
            return fail("Collider IDs contain unknown or unsupported aperture sockets");
        // SpatialWorld::add replaces an existing ID. Verify every lease
        // (including currently open sockets) before publishing anything.
        for(uint32_t id:seen)
            if(spatial.colliders().contains(id))
                return fail("Aperture collider ID is already owned");
        std::vector<const Entry*> list;
        std::vector<uint8_t> open;
        for(const auto& [id,e]:staged){(void)id;list.push_back(&e);open.push_back(e.pose.open);}
        const auto put=rules::inWorld(spatial,[&](int32_t i){return list[size_t(i)]->colliderId;},
            [&](int32_t i,int32_t){const auto& p=list[size_t(i)]->pose;return physicalBounds(p.bounds,p.physicalPermille);},
            [](int32_t,int32_t,int32_t){return int64_t(0);});
        if(rules::holdLeaves(open,1,rules::asker(put))>=0)
            return fail("Could not publish initial aperture collision");
        entries_=std::move(staged);
        sceneId_=sceneId;
        obstruction_=std::move(obstruction);
        revision_=0;pendingChange_={};attached_=true;faulted_=false;
        if(error)error->clear();
        return true;
    }

    // The caller must authenticate the actor and access policy before use.
    // A close is rejected if live actors/cargo/vehicles obstruct the aperture.
    // On publish failure, physical state stays authoritative, and the
    // router retains pending notifications for an explicit retry.
    BuildingApertureUpdate setOpen(
        const std::string& socketId,bool open,
        world::SpatialWorld& spatial,BuildingGraphChangeRouter& router,
        uint32_t domains) {
        BuildingApertureUpdate out;
        int32_t at=-1;
        auto all=openings(&socketId,&at);
        const auto answers=rules::inWorld(spatial,[&](int32_t){return std::next(entries_.begin(),all.at)->second.colliderId;},
            [&](int32_t,int32_t after){return all.box[after?2:0];},
            [&](int32_t,int32_t,int32_t){return int64_t(obstruction_(all.box[6]));});
        const auto moved=attached_?rules::setOpening(all,at,open,domains,kBuildingGraphAll,rules::asker(answers)):rules::Moved::Busy;
        switch(moved){
            case rules::Moved::Done:break;
            case rules::Moved::There:
                out.collisionCommitted=true;out.graphsAcknowledged=true;out.revision=revision_;return out;
            case rules::Moved::Busy:out.error="Scene inactive or prior graph event awaiting acknowledgement";return out;
            case rules::Moved::Nobody:out.error="Invalid aperture or graph domains";return out;
            case rules::Moved::Lost:out.error="Aperture collider lost ownership";return out;
            case rules::Moved::Blocked:out.error="Authoritative obstruction sensor blocks closure";return out;
            default:out.error="Could not install closed aperture collider";return out;
        }
        // Closing from a partially open authored pose invalidates the old physical position as well as the opening.
        const auto& e=taken(all,at);
        pendingChange_=BuildingGraphChange{sceneId_,revision_,e.pose.featureIndex,
            BuildingGraphChangeKind::ApertureChanged,domains,all.box[6],open};
        return tell(router);
    }

    BuildingApertureUpdate retryGraphPublication(BuildingGraphChangeRouter& router){
        BuildingApertureUpdate out;
        if(!pendingChange_){out.error="No pending graph publication";return out;}
        return tell(router);
    }

    // Opt-in stepped physical motion. The single conservative full-width
    // barrier slides out of the opening; this is NOT a two-leaf collider.
    // No gameplay passage authorization is granted until fully opened.
    bool beginMotion(const std::string& socketId,bool open,
                     uint32_t domains,std::string* error=nullptr){
        int32_t at=-1;
        auto all=openings(&socketId,&at);
        const auto begun=attached_?rules::beginOpening(all,at,open,domains,kBuildingGraphAll):rules::Moved::Busy;
        if(begun!=rules::Moved::Done){
            if(error)*error=begun==rules::Moved::Busy?"Motion requires idle scene and valid graph consumers":
                "Invalid aperture or already at requested endpoint";
            return false;
        }
        taken(all,at);
        if(error)error->clear();
        return true;
    }

    // One bounded deterministic movement step per authoritative owner tick.
    // Authoritative actor/cargo sensor must inspect the entire swept AABB.
    // Real collision/nav ownership stays in SpatialWorld + graph router.
    BuildingApertureUpdate advanceMotion(world::SpatialWorld& spatial,
                       BuildingGraphChangeRouter& router,uint16_t stepPermille=100){
        BuildingApertureUpdate out;
        auto all=openings();
        const auto answers=rules::inWorld(spatial,[&](int32_t){return std::next(entries_.begin(),all.at)->second.colliderId;},
            [&](int32_t,int32_t after){return all.box[after?2:0];},
            [&](int32_t,int32_t,int32_t){return int64_t(obstruction_(all.box[6]));});
        const auto moved=attached_?rules::advanceOpening(all,1,stepPermille,rules::asker(answers)):rules::Moved::Busy;
        if(moved!=rules::Moved::Done){
            faulted_=all.broken!=0;
            out.error=moved==rules::Moved::Busy?"Motion unavailable, pending graph ACK or invalid step":
                moved==rules::Moved::Idle?"No moving aperture":
                moved==rules::Moved::Blocked?"Actor/vehicle/cargo obstructs swept aperture trajectory":
                moved==rules::Moved::Lost?(all.rows[size_t(all.at)].open?"Opened aperture unexpectedly has a collider":
                    "Moving aperture collider ownership lost"):
                moved==rules::Moved::Broken?"Motion failed and collider rollback failed; scene faulted":
                    "Motion collider publication rejected and rolled back";
            return out;
        }
        const auto& e=taken(all,all.at);
        pendingChange_=BuildingGraphChange{sceneId_,revision_,
            e.pose.featureIndex,BuildingGraphChangeKind::Moved,
            e.motionDomains,all.box[6],e.pose.open};
        return tell(router);
    }

    bool motionActive()const noexcept{
        for(const auto& [id,e]:entries_){(void)id;if(e.pose.moving)return true;}
        return false;
    }
    bool faulted()const noexcept{return faulted_;}

    std::vector<BuildingAperturePose> poses()const{
        std::vector<BuildingAperturePose> out;
        for(const auto& [id,e]:entries_){(void)id;out.push_back(e.pose);}
        return out;
    }
    // Read-only authoritative collider identity for native navigation
    // overlays. Never treat a generated static preview leaf as dynamic.
    std::map<uint32_t,world::Bounds> closedColliderBounds()const{
        std::map<uint32_t,world::Bounds> result;
        for(const auto& [id,e]:entries_){
            (void)id;
            if(!e.pose.open)result.emplace(e.colliderId,
                physicalBounds(e.pose.bounds,e.pose.physicalPermille));
        }
        return result;
    }
    std::set<uint32_t> ownedColliderIds()const{
        std::set<uint32_t> result;
        for(const auto& [id,e]:entries_){(void)id;result.insert(e.colliderId);}
        return result;
    }
    bool attached()const noexcept{return attached_;}
    bool hasPendingGraphs()const noexcept{return pendingChange_.has_value();}
    uint64_t revision()const noexcept{return revision_;}
    // Only ordinary scene shutdown after all entities have reconciled.
    // Existing game owner retires render resources separately.
    void detach(world::SpatialWorld& spatial){
        for(const auto& [id,e]:entries_){
            (void)id;
            if(!e.pose.open)spatial.remove(e.colliderId);
        }
        entries_.clear();obstruction_={};pendingChange_.reset();
        sceneId_=revision_=0;attached_=false;faulted_=false;
    }
private:
    // Full-width conservative slab translates by its own horizontal span.
    static world::Bounds physicalBounds(const world::Bounds& original,
                                         uint16_t permille){
        return buildingPaneSlab(original,permille);
    }
    struct Entry{
        BuildingAperturePose pose;
        uint32_t colliderId=0;
        bool targetOpen=false;
        uint32_t motionDomains=0;
    };
    // The openings as house_doors.fdg knows them, in the order of the map; `at` gets the place of one of them, or -1.
    rules::Openings openings(const std::string* socketId=nullptr,int32_t* at=nullptr)const{
        rules::Openings out;
        out.broken=faulted_;out.waits=pendingChange_.has_value();out.number=int64_t(revision_);
        for(const auto& [id,e]:entries_){
            if(socketId&&*socketId==id)*at=int32_t(out.rows.size());
            const auto& p=e.pose;
            out.rows.push_back({p.physicalPermille,p.open,p.moving,e.targetOpen,int64_t(p.revision),e.motionDomains});
            out.shut.push_back(p.bounds);out.rises.push_back(0);
        }
        return out;
    }
    Entry& taken(const rules::Openings& from,int64_t at){
        auto& e=std::next(entries_.begin(),at)->second;
        const auto& r=from.rows[size_t(at)];
        e.pose.physicalPermille=uint16_t(r.share);e.pose.open=r.open!=0;e.pose.moving=r.moves!=0;e.pose.revision=uint64_t(r.changed);
        e.targetOpen=r.goal!=0;e.motionDomains=uint32_t(r.owners);
        faulted_=from.broken!=0;revision_=uint64_t(from.number);
        return e;
    }
    BuildingApertureUpdate tell(BuildingGraphChangeRouter& router){
        BuildingApertureUpdate out;
        out.collisionCommitted=true;
        out.revision=pendingChange_->revision;
        const auto dispatch=router.publish(*pendingChange_);
        out.graphsAcknowledged=dispatch.complete;out.error=dispatch.error;
        if(dispatch.complete)pendingChange_.reset();
        return out;
    }
    std::map<std::string,Entry> entries_;
    ObstructionProbe obstruction_;
    std::optional<BuildingGraphChange> pendingChange_;
    uint64_t sceneId_=0,revision_=0;
    bool attached_=false,faulted_=false;
};
} // namespace nemi::building
