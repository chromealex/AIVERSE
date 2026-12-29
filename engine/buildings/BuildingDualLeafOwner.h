#pragma once
// Independent sliding physical leaves for a generated aperture. Opt-in
// replacement for BuildingApertureOwner; NEVER attach both to one socket.
// Existing SpatialWorld owns collision; game provides swept occupancy test.
// Designed for deterministic world-owner fixed ticks, not render threads.
#include "engine/buildings/BuildingGraphChanges.h"
#include "engine/buildings/BuildingApertureOwner.h"
#include <algorithm>
#include <cstdint>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace nemi::building {

struct BuildingDualLeafIds {uint32_t first=0,second=0;};
struct BuildingDualLeafState {
    BuildingAperturePose pose{};
    uint16_t position=0; // authoritative 0..1000, never visual easing
    bool targetOpen=false;
    bool moving=false;
    BuildingDualLeafIds ids{};
};
struct BuildingLeafMotionCheckpoint {
    std::string socketId;
    uint64_t poseRevision=0;
    uint32_t domains=0;
    bool targetOpen=false,moving=false;
};
struct BuildingDualLeafStep {
    bool committed=false,graphsAcknowledged=false,finished=false;
    uint64_t revision=0;
    std::string error;
};
class BuildingDualLeafOwner {
public:
    using SweptObstruction=std::function<bool(
        const world::Bounds&,const world::Bounds&,uint32_t,uint32_t)>;
    // Boundaries in the generated owner are world-space AABBs. This
    // implementation slides along their dominant X/Z axis (quarter turns).
    // Hinges or curved tracks need a separate mechanism.
    bool attach(const std::vector<BuildingAperturePose>& poses,
                const std::map<std::string,BuildingDualLeafIds>& ids,
                world::SpatialWorld& spatial,uint64_t sceneId,
                SweptObstruction obstruction,std::string* error=nullptr,
                const std::map<std::string,uint16_t>* restoredPositions=nullptr,
                uint64_t restoredRevision=0){
        auto fail=[&](const std::string& why){
            if(error)*error=why;
            return false;
        };
        if(restoredPositions&&restoredPositions->size()!=poses.size())
            return fail("Restored leaf positions must exactly match sockets");
        if(attached_||!sceneId||!obstruction||poses.size()!=ids.size())
            return fail("Invalid dual-leaf scene, collider IDs or sweep probe");
        std::map<std::string,Entry> next;
        rules::Openings authored;
        std::vector<int64_t> pairs,saved;
        for(const auto& pose:poses){
            const auto found=ids.find(pose.socketId);
            const bool known=found!=ids.end()&&!pose.socketId.empty();
            authored.rows.push_back({pose.physicalPermille,pose.open,pose.moving,0,0,0});
            authored.shut.push_back(pose.bounds);
            pairs.push_back(known?found->second.first:0);pairs.push_back(known?found->second.second:0);
            if(!restoredPositions)continue;
            const auto it=restoredPositions->find(pose.socketId);
            saved.push_back(it==restoredPositions->end()?-1:it->second);
        }
        if(const auto wrong=rules::openingsFault(authored,pairs,saved))
            return fail(wrong==1?"Duplicate or invalid physical leaf definition":
                wrong==2?"Invalid authored initial leaf progress":"Missing/invalid restored leaf progress");
        for(const auto& pose:poses){
            const auto found=ids.find(pose.socketId);
            Entry e;
            e.state.pose=pose;
            // Preserve a validated authored initial physical position,
            // including a half-open panel; only 1000 unlocks the passage.
            e.state.position=pose.open?1000:pose.physicalPermille;
            e.state.pose.open=e.state.position==1000;
            if(restoredPositions){
                e.state.position=restoredPositions->at(pose.socketId);
                // A partial restored leaf is physically blocked and
                // stationary until the command owner reauthorizes motion.
                e.state.pose.open=e.state.position==1000;
                e.state.pose.moving=false;
                e.state.pose.revision=restoredRevision;
            }
            e.state.pose.physicalPermille=e.state.position;
            e.state.ids=found->second;
            if(!next.emplace(pose.socketId,std::move(e)).second)
                return fail("Duplicate dual-leaf socket ID");
        }
        // SpatialWorld::add replaces an existing ID. Reject rather than
        // borrowing colliders that belong to other scene/physics owners.
        for(const auto id:pairs)
            if(spatial.colliders().contains(uint32_t(id)))
                return fail("Dual-leaf collider ID is already owned");
        std::vector<const BuildingDualLeafState*> list;
        std::vector<uint8_t> open;
        for(const auto& [key,e]:next){(void)key;list.push_back(&e.state);open.push_back(e.state.position==1000);}
        const auto put=rules::inWorld(spatial,[&](int32_t i){const auto& two=list[size_t(i/2)]->ids;return i%2?two.second:two.first;},
            [&](int32_t i,int32_t){
                const auto& s=*list[size_t(i/2)];
                const auto both=leafBounds(s.pose.bounds,s.position,s.pose.kind);
                return i%2?both.second:both.first;
            },[](int32_t,int32_t,int32_t){return int64_t(0);});
        if(const auto refused=rules::holdLeaves(open,2,rules::asker(put));refused>=0)
            return fail(refused%2?"Could not attach second physical leaf":"Could not attach first physical leaf");
        entries_=std::move(next);
        probe_=std::move(obstruction);
        sceneId_=sceneId;revision_=restoredRevision;
        attached_=true;faulted_=false;
        if(error)error->clear();
        return true;
    }

    // Restore a brand-new physical owner from the persisted ECS
    // canonical positions. Never operate on an attached instance: first
    // retire the old renderer/graph/Spatial owners and their ID leases.
    // Caller MUST invalidate and rebuild graph overlays before commands.
    bool attachRestored(
        const std::vector<BuildingAperturePose>& generated,
        const std::map<std::string,BuildingDualLeafIds>& ids,
        const std::map<std::string,uint16_t>& positions,
        uint64_t savedRevision,
        world::SpatialWorld& spatial,uint64_t sceneId,
        SweptObstruction probe,std::string* error=nullptr){
        // Revision zero is a valid snapshot before the first door motion.
        // The graph reconciliation layer publishes a nonzero invalidation
        // revision before the scene may resume handling interactions.
        if(attached_){
            if(error)*error="Restored dual leaf owner must be detached";
            return false;
        }
        return attach(generated,ids,spatial,sceneId,std::move(probe),
                      error,&positions,savedRevision);
    }

    bool begin(const std::string& socketId,bool targetOpen,uint32_t domains,
               std::string* error=nullptr){
        int32_t at=-1;
        auto all=openings(&socketId,&at);
        const auto begun=attached_?rules::beginOpening(all,at,targetOpen,domains,kBuildingGraphAll):rules::Moved::Busy;
        if(begun!=rules::Moved::Done){
            if(error)*error=begun==rules::Moved::Busy?"Dual-leaf motion busy or invalid domains":"Unknown aperture or already at target";
            return false;
        }
        taken(all,at);
        if(error)error->clear();
        return true;
    }

    BuildingDualLeafStep advance(world::SpatialWorld& spatial,
                                 BuildingGraphChangeRouter& router,
                                 uint16_t step=100){
        BuildingDualLeafStep result;
        auto all=openings();
        const auto ids=[&]{return std::next(entries_.begin(),all.at)->second.state.ids;};
        const auto answers=rules::inWorld(spatial,[&](int32_t leaf){return leaf?ids().second:ids().first;},
            [&](int32_t leaf,int32_t after){return all.box[size_t((after?2:0)+leaf)];},
            [&](int32_t,int32_t,int32_t){return int64_t(probe_(all.box[4],all.box[5],ids().first,ids().second));});
        const auto moved=attached_?rules::advanceOpening(all,2,step,rules::asker(answers)):rules::Moved::Busy;
        if(moved!=rules::Moved::Done){
            faulted_=all.broken!=0;
            result.error=moved==rules::Moved::Busy?"Dual-leaf scene unavailable or graph ACK pending":
                moved==rules::Moved::Idle?"No active dual-leaf motion":
                moved==rules::Moved::Blocked?"Swept actor or cargo obstructs moving leaves":
                moved==rules::Moved::Lost?"Authoritative leaf collider ownership changed":
                moved==rules::Moved::Broken?"Dual-leaf rollback failed; scene requires reconciliation":
                    "Dual-leaf collision commit rejected; old state restored";
            return result;
        }
        const auto& e=taken(all,all.at);
        pending_=BuildingGraphChange{
            sceneId_,revision_,e.state.pose.featureIndex,
            BuildingGraphChangeKind::Moved,e.domains,
            all.box[6],e.state.pose.open};
        result=tell(router);
        result.finished=!e.state.moving;
        return result;
    }

    // One revision stream for all physical owners of this building.
    // A committed lift change uses the same ACK gate as a leaf movement.
    BuildingDualLeafStep publishExternalCommit(BuildingGraphChangeRouter& router,
                    world::Bounds affected,uint32_t domains){
        BuildingDualLeafStep result;
        if(!attached_||faulted_||pending_||!domains||(domains&~kBuildingGraphAll)||
           revision_==UINT64_MAX){
            result.error="External graph commit unavailable";return result;
        }
        pending_=BuildingGraphChange{sceneId_,++revision_,UINT32_MAX,
            BuildingGraphChangeKind::Moved,domains,affected,false};
        return tell(router);
    }
    BuildingDualLeafStep retry(BuildingGraphChangeRouter& router){
        BuildingDualLeafStep result;
        if(!pending_){result.error="No pending graph event";return result;}
        return tell(router);
    }

    bool captureMotionCheckpoint(std::vector<BuildingLeafMotionCheckpoint>& out)const{
        if(!attached_||faulted_||pending_)return false;
        std::vector<BuildingLeafMotionCheckpoint> next;
        for(const auto& [id,e]:entries_)
            next.push_back({id,e.state.pose.revision,e.domains,e.state.targetOpen,e.state.moving});
        out=std::move(next);return true;
    }
    // The caller has already restored exact physical positions and
    // reserved IDs. Rehydrate command target and per-leaf revision without
    // moving a collider, advancing time, or allocating a model.
    bool restoreMotionCheckpoint(const std::vector<BuildingLeafMotionCheckpoint>& saved){
        if(!attached_)return false;
        std::map<std::string,int64_t> places;
        for(const auto& [id,e]:entries_){(void)e;places.emplace(id,int64_t(places.size()));}
        std::vector<rules::SavedOpening> list;
        for(const auto& item:saved){
            const auto it=places.find(item.socketId);
            list.push_back({it==places.end()?-1:it->second,int64_t(item.poseRevision),item.domains,item.targetOpen,item.moving});
        }
        auto all=openings();
        if(!rules::resumeOpenings(all,list,kBuildingGraphAll))return false;
        for(size_t i=0;i<all.rows.size();++i)taken(all,int64_t(i));
        return true;
    }
    uint64_t sceneId()const noexcept{return sceneId_;}
    bool attached()const noexcept{return attached_;}
    bool moving()const{
        for(const auto& [id,e]:entries_){
            (void)id;
            if(e.state.moving)return true;
        }
        return false;
    }
    // Direction of each socket's motion in progress (read-only, for the
    // canonical ECS record and gameplay queries). Absent = not moving.
    std::map<std::string,bool> motionTargets()const{
        std::map<std::string,bool> out;
        for(const auto& [id,e]:entries_)if(e.state.moving)out.emplace(id,e.state.targetOpen);
        return out;
    }
    bool pendingGraphs()const{return pending_.has_value();}
    bool faulted()const{return faulted_;}
    uint64_t revision()const{return revision_;}
    std::vector<BuildingAperturePose> poses()const{
        std::vector<BuildingAperturePose> out;
        for(const auto& [id,e]:entries_){(void)id;out.push_back(e.state.pose);}
        return out;
    }
    std::set<uint32_t> ownedColliderIds()const{
        std::set<uint32_t> ids;
        for(const auto& [key,e]:entries_){
            (void)key;ids.insert(e.state.ids.first);ids.insert(e.state.ids.second);
        }
        return ids;
    }
    std::map<uint32_t,world::Bounds> closedColliderBounds()const{
        std::map<uint32_t,world::Bounds> out;
        for(const auto& [id,e]:entries_){
            (void)id;
            if(e.state.position==1000)continue;
            const auto pair=leafBounds(e.state.pose.bounds,e.state.position,e.state.pose.kind);
            out.emplace(e.state.ids.first,pair.first);
            out.emplace(e.state.ids.second,pair.second);
        }
        return out;
    }
    void detach(world::SpatialWorld& spatial){
        for(const auto& [id,e]:entries_){
            (void)id;
            spatial.remove(e.state.ids.first);
            spatial.remove(e.state.ids.second);
        }
        entries_.clear();probe_={};pending_.reset();
        sceneId_=revision_=0;attached_=faulted_=false;
    }
private:
    struct Entry{BuildingDualLeafState state;uint32_t domains=0;};
    rules::Openings openings(const std::string* socketId=nullptr,int32_t* at=nullptr)const{
        rules::Openings out;
        out.broken=faulted_;out.waits=pending_.has_value();out.number=int64_t(revision_);
        for(const auto& [id,e]:entries_){
            if(socketId&&*socketId==id)*at=int32_t(out.rows.size());
            const auto& s=e.state;
            out.rows.push_back({s.position,s.pose.open,s.moving,s.targetOpen,int64_t(s.pose.revision),e.domains});
            out.shut.push_back(s.pose.bounds);out.rises.push_back(s.pose.kind==BuildingFeatureKind::Window);
        }
        return out;
    }
    Entry& taken(const rules::Openings& from,int64_t at){
        auto& e=std::next(entries_.begin(),at)->second;
        const auto& r=from.rows[size_t(at)];
        e.state.position=e.state.pose.physicalPermille=uint16_t(r.share);e.state.pose.open=r.open!=0;
        e.state.moving=e.state.pose.moving=r.moves!=0;e.state.targetOpen=r.goal!=0;
        e.state.pose.revision=uint64_t(r.changed);e.domains=uint32_t(r.owners);
        faulted_=from.broken!=0;revision_=uint64_t(from.number);
        return e;
    }
    BuildingDualLeafStep tell(BuildingGraphChangeRouter& router){
        BuildingDualLeafStep result;
        result.committed=true;result.revision=pending_->revision;
        const auto ack=router.publish(*pending_);
        result.graphsAcknowledged=ack.complete;result.error=ack.error;
        if(ack.complete)pending_.reset();
        return result;
    }
public:
    // Shared physical leaf geometry (also used by presentation tests).
    // Doors/gates/roof: two halves slide apart by half the opening each.
    // Operable window: the closed lower sash, split in two halves that rise
    // together by the sash height; fully raised it sits behind the fixed
    // upper pane, so the owner then releases both colliders.
    static std::pair<world::Bounds,world::Bounds> leafBounds(
        const world::Bounds& b,uint16_t value,
        BuildingFeatureKind kind=BuildingFeatureKind::PersonnelDoor){
        return buildingPaneHalves(b,value,kind==BuildingFeatureKind::Window);
    }
private:
    std::map<std::string,Entry> entries_;
    SweptObstruction probe_;
    std::optional<BuildingGraphChange> pending_;
    uint64_t sceneId_=0,revision_=0;
    bool attached_=false,faulted_=false;
};

} // namespace nemi::building
