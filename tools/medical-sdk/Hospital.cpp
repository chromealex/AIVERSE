#include "Facility.h"
#include "PatientFields.h"
#include "engine/nav/NavMesh.h"
#include "engine/systems/BuildingCirculationRuntime.h"
#include <set>
#include <stdexcept>
#include <tuple>

namespace aiverse::medical::facility {
using namespace fields;
namespace sys=lib::systems;

Layout::Layout(const Json& layout){
    count(layout["rooms"],1,128);count(layout["edges"],0,384);
    std::set<std::tuple<int,int,int>> cells;
    for(const auto& r:layout["rooms"].items()){
        Room room{label(r["id"],48),label(r["name"],96),integer(r["floor"],0,7),
            integer(r["x"],0,31),integer(r["z"],0,31),integer(r["clearance"],0,400)};
        require(roomIds.emplace(room.id,int(rooms.size())).second,"Duplicate room ID");
        require(cells.emplace(room.floor,room.x,room.z).second,"Rooms overlap on the same floor");
        rooms.push_back(room);
    }
    for(const auto& e:layout["edges"].items()){
        Connection edge{label(e["id"],48),label(e["kind"],16),room(e["from"]),room(e["to"]),
            integer(e["width"],1,400),0,e.getBool("closed")};
        require(!e.has("closed")||e["closed"].type()==Json::Type::Bool,"Expected closed flag");
        require(edgeIds.emplace(edge.id,int(edges.size())).second,"Duplicate connection ID");
        const auto& a=rooms[edge.a];const auto& b=rooms[edge.b];
        int delta=std::abs(a.x-b.x)+std::abs(a.z-b.z);
        if(edge.kind=="door")require(delta==1&&a.floor==b.floor,"Door requires adjacent rooms on one floor");
        else{
            require(edge.kind=="lift"||edge.kind=="stairs","Unknown connection kind");
            require(!delta&&a.floor!=b.floor,"Vertical connection requires aligned landings");
            if(edge.kind=="lift")edge.depth=integer(e["depth"],1,400);
            else require(std::abs(a.floor-b.floor)==1,"Stair requires adjacent floors");
        }
        edges.push_back(edge);
    }
}
int Layout::room(const Json& id)const{
    auto it=roomIds.find(label(id,48));require(it!=roomIds.end(),"Unknown room");
    return it->second;
}
int Layout::mode(const Json& id){
    for(int i=0;i<int(profiles.size());++i)if(profiles[i].id==id.str())return i;
    throw std::invalid_argument("Expected walk, wheelchair or stretcher");
}

namespace {
// Each cell represents a clear four-metre room. A passage is a symmetric
// NavMesh link only after filtering its mobility envelope and closures.
// Stairs and lifts stay explicit actions in the building graph.
struct FloorSource final:nav::Source {
    std::map<std::pair<int,int>,std::vector<int>> floors;
    std::set<std::pair<int,int>> links;
    static int key(int x,int z,int level){return (level*32+z)*32+x;}
    void spans(int32_t x,int32_t z,std::vector<nav::Span>& out)const override{
        auto it=floors.find({x,z});
        if(it!=floors.end())for(int f:it->second)out.push_back({Fixed::fromRatio(f*7,2),0});
    }
    bool link(int32_t x,int32_t z,uint32_t i,int32_t u,int32_t v,uint32_t j)const override{
        int a=key(x,z,floors.at({x,z}).at(i)),b=key(u,v,floors.at({u,v}).at(j));
        return links.contains(std::minmax(a,b));
    }
};
Vec3 center(const Room& r){
    return {Fixed::fromRatio(r.cx(),100),Fixed::fromRatio(r.height(),100),Fixed::fromRatio(r.cz(),100)};
}
}

Path Layout::route(int from,int to,int mobility)const{
    const auto& profile=profiles.at(mobility);
    const auto& start=rooms.at(from);const auto& goal=rooms.at(to);
    Path result;
    if(start.clearance<profile.width||goal.clearance<profile.width){
        result.reason="Insufficient clear aisle in "+(start.clearance<profile.width?start.id:goal.id);
        return result;
    }
    sys::BuildingStructureGraph graph;
    FloorSource source;
    nav::Config cfg;cfg.cell=Fixed::fromInt(4);
    for(const auto& r:rooms){
        graph.rooms.push_back({r.id,uint32_t(r.floor),uint32_t(r.x),uint32_t(r.z)});
        if(r.clearance<profile.width)continue;
        source.floors[{r.x,r.z}].push_back(r.floor);
        cfg.width=std::max(cfg.width,r.x+1);cfg.depth=std::max(cfg.depth,r.z+1);
    }
    for(auto& cell:source.floors)std::sort(cell.second.begin(),cell.second.end());
    for(const auto& e:edges){
        const auto& a=rooms[e.a];const auto& b=rooms[e.b];
        std::string reason;
        if(e.closed)reason="Closed";
        else if(e.kind=="stairs"&&!profile.stairs)reason="Step-free access required";
        else if(e.width<profile.width)reason="Opening narrower than "+std::to_string(profile.width)+" cm";
        else if(e.kind=="lift"&&e.depth<profile.length)reason="Cabin shorter than "+std::to_string(profile.length)+" cm";
        else if(std::min(a.clearance,b.clearance)<profile.width)reason="Insufficient clear aisle";
        if(!reason.empty()){result.excluded[e.id]=reason;continue;}
        sys::BuildingGraphConnection edge;
        edge.id=e.id;edge.from=a.id;edge.to=b.id;edge.floor=uint32_t(a.floor);edge.width=float(e.width)/100;
        if(e.kind=="door"){
            int x=source.key(a.x,a.z,a.floor),y=source.key(b.x,b.z,b.floor);
            source.links.insert(std::minmax(x,y));
        }else edge.kind=e.kind=="stairs"?sys::BuildingConnectionKind::Stair:sys::BuildingConnectionKind::Elevator;
        graph.connections.push_back(edge);
    }
    nav::Mesh mesh;
    require(mesh.build(source,cfg),"Unable to build facility NavMesh");
    sys::BuildingRoutePolicy policy;
    policy.allowStairs=profile.stairs;
    // The planning document's closed flag is the scheduled availability.
    // This query has no live elevator controllers. FLOW books each trip.
    policy.requireAvailableLift=false;
    const auto path=sys::planBuildingRoomRoute(graph,start.id,goal.id,policy);
    if(!path.reachable){result.reason=path.error;return result;}
    nav::Query query;query.margin=Fixed::fromRatio(profile.width,200);
    for(const auto& step:path.steps){
        int i=edgeIds.at(step.edgeId),a=roomIds.at(step.fromRoom),b=roomIds.at(step.toRoom);
        const auto& e=edges[i];
        int floors=std::abs(rooms[a].floor-rooms[b].floor);
        int duration=(400+profile.speed-1)/profile.speed;
        if(e.kind=="lift")duration=6+4*floors;
        else if(e.kind=="stairs")duration=12*floors;
        else{
            std::vector<Vec3> points;
            require(mesh.findPath(center(rooms[a]),center(rooms[b]),query,points),"Passage outside walkable NavMesh");
        }
        result.legs.push_back({i,a,b,duration});result.ticks+=duration;
    }
    result.reachable=true;return result;
}

Json describe(const Layout& layout,const Path& path){
    Json out=Json::object(),legs=Json::array(),excluded=Json::array();
    out.set("reachable",Json::fromBool(path.reachable));out.set("reason",Json::string(path.reason));
    out.set("ticks",num(path.ticks));
    for(const auto& leg:path.legs){
        Json j=Json::object();j.set("edge",Json::string(layout.edges[leg.edge].id));
        j.set("from",Json::string(layout.rooms[leg.from].id));j.set("to",Json::string(layout.rooms[leg.to].id));
        j.set("ticks",num(leg.ticks));legs.push(std::move(j));
    }
    for(const auto& [id,reason]:path.excluded){
        auto j=Json::object();j.set("edge",Json::string(id));j.set("reason",Json::string(reason));excluded.push(std::move(j));
    }
    out.set("legs",std::move(legs));out.set("excluded",std::move(excluded));return out;
}
}

namespace aiverse::medical {
Json hospitalRoute(const Json& layout,const Json& journey){
    facility::Layout site(layout);
    return facility::describe(site,site.route(site.room(journey["from"]),site.room(journey["to"]),site.mode(journey["mode"])));
}
}
