#pragma once
// Native adapters for EXISTING graph owners. No duplicate A*/HPA*/flow
// solver, no independent room topology, and no game-specific commands.
// Register only after authoritative gameplay/physics state is committed.
#include "engine/buildings/BuildingGraphChanges.h"
#include "engine/nav/MapGrid.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace nemi::building {

// MapGrid's existing cellChanged() already invalidates clearance,
// NavMesh, HPA* clusters and flow-field stamps. The actual grid's
// flags/blocked/etc MUST have been changed by the owning game system
// first. Building geometry is not silently projected into a 2D map.
struct BuildingGridGraphAdapter {
    // Host opts into grid.setPathTelemetryEnabled(true). These are cumulative
    // grid-wide counters, not a claim that one building caused all work.
    static Json telemetry(const game::MapGrid& grid){
        const auto& t=grid.pathTelemetry();
        Json out=Json::object();
        auto work=[](const game::MapPathWorkCounter& c){
            Json j=Json::object();
            j.set("calls",Json::string(std::to_string(c.calls)));
            j.set("items",Json::string(std::to_string(c.items)));
            j.set("lastNs",Json::string(std::to_string(c.lastNs)));
            j.set("totalNs",Json::string(std::to_string(c.totalNs)));return j;
        };
        out.set("scope",Json::string("grid-wide cumulative"));
        out.set("cellInvalidations",Json::string(std::to_string(t.cellInvalidations)));
        out.set("dirtyFlatHpaClusters",Json::number(int64_t(grid.dirtyFlatHpaClusters())));
        out.set("cachedFlowFields",Json::number(int64_t(grid.flowCount())));
        Json cells=Json::array(),clusters=Json::array();
        for(int id:t.recentCellIds)cells.push(Json::number(int64_t(id)));
        for(int id:t.lastHpaClusterIds)clusters.push(Json::number(int64_t(id)));
        out.set("recentCellIds",std::move(cells));
        out.set("lastHpaClusterIds",std::move(clusters));
        out.set("lastHpaLayer",Json::number(int64_t(t.lastHpaLayer)));
        out.set("gridWidth",Json::number(int64_t(grid.w)));
        out.set("gridHeight",Json::number(int64_t(grid.h)));
        // Flat grid footprints at Y=0 are a projection, not terrain heights.
        // Do not project cube-sphere IDs as flat world coordinates.
        if(!grid.sphere()&&grid.w>0&&grid.h>0){
            Json bounds=Json::array();
            const std::vector<int32_t> cells(t.recentCellIds.begin(),t.recentCellIds.end()),blocks(t.lastHpaClusterIds.begin(),t.lastHpaClusterIds.end());
            const auto shown=rules::shownGridCells(cells,blocks,grid.w,grid.h,fledge::kMapTile);
            for(size_t i=0;i<shown.size();i+=6){
                const int32_t* r=&shown[i];
                Json row=Json::object(),lo=Json::array(),hi=Json::array();
                row.set("kind",Json::string(r[0]?"hpa-clusters":"grid-cells"));
                row.set("id",Json::string(std::to_string(r[1])));
                for(int v:{r[2],0,r[3]})lo.push(Json::number(int64_t(v)));
                for(int v:{r[2]+r[4],0,r[3]+r[5]})hi.push(Json::number(int64_t(v)));
                row.set("min",std::move(lo));row.set("max",std::move(hi));bounds.push(std::move(row));
            }
            out.set("overlayScope",Json::string("grid-wide flat XZ projection at Y=0, not terrain height"));
            out.set("overlayBounds",std::move(bounds));
        }
        out.set("flatHpa",work(t.flatHpa));
        out.set("fullFlowFields",work(t.flowFull));
        out.set("flowClusterBlocks",work(t.flowCluster));
        return out;
    }
    using CommittedProjection=std::function<bool(const BuildingGraphChange&)>;
    static BuildingGraphChangeRouter::Consumer consumer(
        game::MapGrid& grid,CommittedProjection committed,
        uint32_t maxTouchedCells=4096){
        return [&grid,committed=std::move(committed),maxTouchedCells](
            const BuildingGraphChange& change)->bool{
            if(!committed||!committed(change)||grid.sphere()||
               grid.w<=0||grid.h<=0||maxTouchedCells==0)return false;
            // MapGrid coordinates are integer world X/Z on FLAT maps.
            // If the map uses a different projection, caller supplies an
            // alternative existing-owner adapter instead.
            const auto& b=change.bounds;
            if(b.max.x<b.min.x||b.max.z<b.min.z)return false;
            std::array<int32_t,4> c{};
            const auto touched=rules::touchedGridCells(b,grid.w,grid.h,maxTouchedCells,c);
            if(touched==rules::Touched::Nowhere)
                return true; // no affected flat-map columns
            if(touched==rules::Touched::Whole){
                // Broad source replacement: invalidates HPA*/nav pathing
                // AND throws away flow caches. No claim of local refresh.
                grid.invalidatePathing();
                grid.flowDropAll();
                return true;
            }
            for(int z=c[1];z<=c[3];++z)
                for(int x=c[0];x<=c[2];++x)
                    grid.cellChanged(x,z);
            return true;
        };
    }
};

// A derived connectivity cache for the generator's EXISTING room
// connections. Game collision/door/ability owner decides if an edge
// is currently traversable; graph structure is never overwritten.
// Every change reevaluates edge access in deterministic graph order.
// It cannot grant access merely because a network message says "open".
class BuildingRoomGraphCache {
public:
    using CanTraverse=std::function<bool(const BuildingGraphConnection&)>;
    bool initialize(const BuildingStructureGraph& graph,CanTraverse allowed,
                    std::string* error=nullptr){
        if(!graph||!allowed){
            if(error)*error="Room graph or authority callback unavailable";
            return false;
        }
        std::map<std::string,size_t> roomIndex;
        for(size_t i=0;i<graph.rooms.size();++i)
            if(graph.rooms[i].id.empty()||
               !roomIndex.emplace(graph.rooms[i].id,i).second){
                if(error)*error="Duplicate/empty building room ID";
                return false;
            }
        std::vector<int32_t> ends;
        for(const auto& link:graph.connections){
            auto a=roomIndex.find(link.from),b=roomIndex.find(link.to);
            if(a==roomIndex.end()||b==roomIndex.end()||a->second==b->second){
                if(error)*error="Room connection references invalid room";
                return false;
            }
            ends.insert(ends.end(),{int32_t(a->second),int32_t(b->second)});
        }
        const auto links=graph.connections;
        near_=joined(roomIndex.size(),links,ends,allowed);
        rooms_=std::move(roomIndex);links_=links;ends_=std::move(ends);allowed_=std::move(allowed);
        revision_=1;changedRooms_=0;changedRoomIds_.clear();
        if(error)error->clear();
        return true;
    }
    bool invalidate(const BuildingGraphChange& change){
        if(!allowed_||change.revision==0||change.sceneId==0)return false;
        // A complete candidate is built before publication. The
        // authoritative predicate reads the already committed scene.
        auto next=joined(rooms_.size(),links_,ends_,allowed_);
        const auto changed=rules::changedRooms(near_,next,rooms_.size());
        changedRooms_=changed.size();changedRoomIds_.clear();
        for(const auto& [id,index]:rooms_)
            if(changedRoomIds_.size()<128&&std::binary_search(changed.begin(),changed.end(),int32_t(index)))changedRoomIds_.push_back(id);
        near_=std::move(next);
        revision_=change.revision;
        return true;
    }
    BuildingGraphChangeRouter::Consumer consumer(){
        return [this](const BuildingGraphChange& change){
            return invalidate(change);
        };
    }
    bool reachable(const std::string& from,const std::string& to)const{
        const auto a=rooms_.find(from),b=rooms_.find(to);
        if(a==rooms_.end()||b==rooms_.end())return false;
        return rules::roomReaches(near_,rooms_.size(),a->second,b->second);
    }
    uint64_t revision()const noexcept{return revision_;}
    size_t roomCount()const noexcept{return rooms_.size();}
    Json telemetry()const{
        Json out=Json::object();
        out.set("revision",Json::string(std::to_string(revision_)));
        out.set("roomCount",Json::number(int64_t(rooms_.size())));
        out.set("authoredConnections",Json::number(int64_t(links_.size())));
        out.set("activeUniqueRoomPairs",Json::number(int64_t(near_.empty()?0:(near_.size()-rooms_.size()-1)/2)));
        out.set("changedRoomAdjacency",Json::number(int64_t(changedRooms_)));
        Json ids=Json::array();for(const auto& id:changedRoomIds_)ids.push(Json::string(id));
        out.set("changedRoomIds",std::move(ids));
        return out;
    }
private:
    static std::vector<int32_t> joined(size_t rooms,const std::vector<BuildingGraphConnection>& links,const std::vector<int32_t>& ends,const CanTraverse& allowed){
        std::vector<uint8_t> open;open.reserve(links.size());
        for(const auto& link:links)open.push_back(allowed(link));
        return rules::joinRooms(rooms,ends,open);
    }
    std::map<std::string,size_t> rooms_;
    std::vector<BuildingGraphConnection> links_;
    std::vector<int32_t> ends_,near_; // two rooms for each link; rows of neighbours
    CanTraverse allowed_;
    uint64_t revision_=0;
    size_t changedRooms_=0;
    std::vector<std::string> changedRoomIds_;
};

} // namespace nemi::building
