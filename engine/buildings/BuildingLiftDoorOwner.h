#pragma once
// Physical lift landing doors on the existing SpatialWorld, independent of
// game and architectural palette. Fully open only when cabin is physically
// at that floor AND the authoritative lift phase is Open. The game assigns
// collider IDs; no new physics world or ECS entity namespace is invented.
//
// Geometry: two 0.12m-thick sliding leaves mounted at the local shaft's
// front (-Z) edge. A normal static building has no opaque facade across the
// lift core; these colliders are the sole gameplay barrier at the landing.
#include "engine/buildings/BuildingLiftColliderOwner.h"
#include <engine/toolkit/BuildingCirculationRuntime.h>
#include <algorithm>
#include <cmath>
#include <compare>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace nemi::building {
struct BuildingLiftDoorKey {
    uint32_t feature=0,floor=0;
    auto operator<=>(const BuildingLiftDoorKey&) const = default;
};
struct BuildingLiftDoorIds {
    uint32_t left=0,right=0;
};
struct BuildingLiftDoorPose {
    BuildingLiftDoorKey key;
    bool opened=false;
    float x0=0,z=0,x1=0;
    int64_t yMm=0;
    uint64_t revision=0;
};

class BuildingLiftDoorOwner {
private:
    struct Door {
        BuildingLiftDoorIds ids;
        uint32_t feature=0,floor=0;
        float x0=0,x1=0,frontZ=0,width=0,depth=0;
        int64_t yMm=0;
        Vec3 origin{};
        uint32_t yaw=0;
        bool open=false;
        uint64_t revision=0;
    };
    // Leaves are numbered door by door, left before right.
    static auto answers(world::SpatialWorld& spatial,const std::vector<Door*>& list,const std::function<void(int32_t)>& changed){
        return rules::inWorld(spatial,[&list](int32_t i){const auto& two=list[size_t(i/2)]->ids;return i%2?two.right:two.left;},
            [&list](int32_t i,int32_t){const auto both=leafBounds(*list[size_t(i/2)]);return i%2?both.second:both.first;},
            [&changed](int32_t what,int32_t a,int32_t){if(what==rules::LeafChange)changed(a);return int64_t(0);});
    }
public:
    bool attach(world::SpatialWorld& spatial,nav::Mesh* navmesh,
                const BuildingStructureGraph& graph,
                const std::map<uint32_t,BuildingLiftController>& controllers,
                const std::map<BuildingLiftDoorKey,BuildingLiftDoorIds>& ids,
                float width,float depth,Vec3 origin,uint32_t yaw,
                std::string* error=nullptr) {
        auto fail=[&](const std::string& msg){if(error)*error=msg;return false;};
        if(!entries_.empty()||yaw>3||width<=0||depth<=0)
            return fail("Door owner already attached or invalid building transform");
        std::set<uint32_t> allIds;
        std::map<BuildingLiftDoorKey,Door> staged;
        for(const auto& [feature,lift]:controllers) {
            const auto& pose=lift.platformPose();
            for(uint32_t floor=0;floor<lift.floorCount();++floor) {
                const BuildingLiftDoorKey key{feature,floor};
                auto entry=ids.find(key);
                if(entry==ids.end()||!entry->second.left||!entry->second.right||
                   entry->second.left==entry->second.right||
                   !allIds.insert(entry->second.left).second||
                   !allIds.insert(entry->second.right).second)
                    return fail("Missing/duplicate landing door collider IDs");
                // Graph stores the lower landing on each vertical link
                // and highest room floor height as its final destination.
                int64_t mm=0;
                bool found=false;
                for(const auto& socket:graph.sockets)
                    if(socket.kind==BuildingFeatureKind::Elevator&&
                       socket.featureIndex==feature&&socket.repeatIndex==floor){
                        mm=std::llround(double(socket.y)*1000.);found=true;break;
                    }
                if(!found){
                    for(const auto& room:graph.rooms)
                        if(room.floor==floor){
                            mm=std::llround(double(room.y0)*1000.);
                            found=true;break;
                        }
                }
                if(!found)return fail("Cannot resolve lift door landing height");
                Door door;
                door.ids=entry->second;door.feature=feature;door.floor=floor;
                door.x0=pose.x0;door.x1=pose.x1;door.frontZ=pose.z0;
                door.yMm=mm;door.width=width;door.depth=depth;
                door.origin=origin;door.yaw=yaw;
                door.open=lift.readyAt(floor);
                door.revision=lift.snapshot().revision;
                staged.emplace(key,door);
            }
        }
        if(staged.size()!=ids.size())
            return fail("Unexpected door IDs without matching lift");
        for(uint32_t id:allIds)
            if(spatial.colliders().contains(id))return fail("Landing door collider ID occupied");
        // Register closed leaves; open landing doors are absent from
        // SpatialWorld. Roll back ALL new colliders on any failure.
        std::vector<Door*> list;
        std::vector<uint8_t> open;
        for(auto& [key,door]:staged){(void)key;list.push_back(&door);open.push_back(door.open);}
        const std::function<void(int32_t)> none=[](int32_t){};
        const auto put=answers(spatial,list,none);
        if(const auto refused=rules::holdLeaves(open,2,rules::asker(put));refused>=0)
            return fail(refused%2?"Could not register right lift door":"Could not register left lift door");
        for(const auto* door:list)if(!door->open)mark(navmesh,*door);
        entries_=std::move(staged);
        if(error)error->clear();
        return true;
    }

    // Call after lift phase transitions, before agents are allowed to board.
    // Partial failure is reported and its owner must not publish a new
    // navmesh revision. Scene integration marks all navigation dirty.
    bool synchronize(world::SpatialWorld& spatial,nav::Mesh* navmesh,
                     const std::map<uint32_t,BuildingLiftController>& controllers) {
        std::vector<Door*> list;
        std::vector<uint8_t> open,now;
        std::vector<uint64_t> revisions;
        for(auto& [key,door]:entries_){
            const auto it=controllers.find(key.feature);
            if(it==controllers.end())return false;
            list.push_back(&door);open.push_back(door.open);now.push_back(it->second.readyAt(key.floor));
            revisions.push_back(it->second.snapshot().revision);
        }
        const std::function<void(int32_t)> changed=[&](int32_t i){
            auto& door=*list[size_t(i)];
            door.open=now[size_t(i)]!=0;door.revision=revisions[size_t(i)];
            mark(navmesh,door);
        };
        const auto moves=answers(spatial,list,changed);
        return rules::swapLandings(open,now,rules::asker(moves));
    }

    bool openAt(uint32_t feature,uint32_t floor)const {
        auto it=entries_.find({feature,floor});
        return it!=entries_.end()&&it->second.open;
    }
    std::set<uint32_t> ownedColliderIds()const{
        std::set<uint32_t> out;
        for(const auto& [key,door]:entries_){
            (void)key;out.insert(door.ids.left);out.insert(door.ids.right);
        }
        return out;
    }
    std::map<uint32_t,world::Bounds> closedColliderBounds()const{
        std::map<uint32_t,world::Bounds> out;
        for(const auto& [key,door]:entries_){
            (void)key;if(door.open)continue;
            const auto b=leafBounds(door);
            out.emplace(door.ids.left,b.first);out.emplace(door.ids.right,b.second);
        }
        return out;
    }
    std::optional<std::pair<world::Bounds,world::Bounds>>
    doorwayBounds(uint32_t feature,uint32_t floor)const{
        auto it=entries_.find({feature,floor});
        if(it==entries_.end())return {};
        return leafBounds(it->second);
    }
    bool enabled()const noexcept{return !entries_.empty();}
    std::vector<BuildingLiftDoorPose> poses()const {
        std::vector<BuildingLiftDoorPose> result;
        for(const auto& [key,door]:entries_)
            result.push_back({key,door.open,door.x0,door.frontZ,
                              door.x1,door.yMm,door.revision});
        return result;
    }
    void detach(world::SpatialWorld& spatial,nav::Mesh* navmesh){
        for(const auto& [key,door]:entries_){
            (void)key;
            if(door.open)continue;
            spatial.remove(door.ids.left);
            spatial.remove(door.ids.right);
            mark(navmesh,door);
        }
        entries_.clear();
    }
private:
    static void mark(nav::Mesh* navmesh,const Door& door){
        if(!navmesh)return;
        const auto both=leafBounds(door);
        markBuildingNavCollisionChanged(*navmesh,both.first);
        markBuildingNavCollisionChanged(*navmesh,both.second);
    }
    static std::pair<world::Bounds,world::Bounds> leafBounds(const Door& door){
        return buildingLiftDoorHalves(door.x0,door.x1,door.frontZ,door.yMm,
                                      door.width,door.depth,door.origin,door.yaw);
    }
    std::map<BuildingLiftDoorKey,Door> entries_;
};
} // namespace nemi::building
