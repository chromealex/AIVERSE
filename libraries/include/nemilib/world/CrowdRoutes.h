// CROWD authoritative route intent and waypoint cursor.
// The existing engine/nav/NavMesh.h computes paths. CROWD consumes only
// quantized waypoints and does not own, duplicate or rebuild NavMesh.
#pragma once
// The rules are in Fledge: engine/fledge/crowd_ways.fdg.
#include "CrowdEcs.h"
#include "engine/world/CrowdWays.h"
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace nemi::crowd {
inline constexpr std::size_t kMaxRoutePoints=128;
struct Waypoint { I x=0,z=0; };
struct Route {
    std::vector<Waypoint> points;
    std::uint16_t cursor=0;
    std::uint32_t navigationRevision=0;
    std::uint32_t sampledTick=UINT32_MAX;
    I arrivalRadius=20;
    bool active=false;
};
static_assert(sizeof(Waypoint)==2*sizeof(I)&&offsetof(Waypoint,z)==sizeof(I)); // Fledge reads them in place
namespace detail {
inline std::span<const I> numbers(const std::vector<Waypoint>& points){return {points.empty()?nullptr:&points[0].x,2*points.size()};}
}
inline bool valid(const Waypoint& p){return soundWay({0,0,1},{&p.x,2});}
inline bool valid(const Route& r){
    return r.points.size()<=kMaxRoutePoints&&
        soundWay({r.arrivalRadius,0,std::int32_t(r.points.size()),r.cursor,r.sampledTick,r.active},detail::numbers(r.points));
}
inline void io(Archive& archive,Waypoint& p){archive(p.x,p.z);}
inline void io(Archive& archive,Route& r){
    archive(r.points,r.cursor,r.navigationRevision,r.sampledTick,
            r.arrivalRadius,r.active);
    if(!archive.writing()&&!valid(r))archive.fail();
}
// Install a full newly validated route on one live CROWD Agent. The native
// host calls this on the World owner thread during its command barrier.
inline bool assignRoute(World& world,Entity e,
                        std::vector<Waypoint> waypoints,
                        std::uint32_t revision,I arrivalRadius=20){
    if(!world.alive(e)||!world.has<Agent>(e)||
       waypoints.empty()||waypoints.size()>kMaxRoutePoints||
       arrivalRadius<0||arrivalRadius>kMaxRadius)return false;
    for(const auto& p:waypoints)if(!valid(p))return false;
    Route r;
    r.points=std::move(waypoints);
    r.navigationRevision=revision;
    r.arrivalRadius=arrivalRadius;
    r.active=true;
    // A changed navmesh source invalidates the route, not the CROWD pool.
    if(world.has<Route>(e))world.get<Route>(e)=std::move(r);
    else world.add<Route>(e,std::move(r));
    return true;
}
// Routed agents expose the next waypoint to CROWD's existing movement/slot
// scheduler. Route progression is snapshot-isolated and generation-safe.
// Call this BEFORE crowd::advance on every fixed simulation tick.
inline bool advanceRoutes(World& world,std::uint32_t tick){
    const World& read=world;
    if(read.countExisting<Route>()>kMaxAgents)return false;
    std::vector<Entity> owners;std::vector<WayRow> ways;std::vector<I> points;
    bool small=true;
    read.eachExistingConst<Route>([&](Entity e,const Route& r){
        if(!read.alive(e))return;
        small&=r.points.size()<=kMaxRoutePoints;if(!small)return;
        owners.push_back(e);
        ways.push_back({r.arrivalRadius,std::int32_t(points.size()/2),std::int32_t(r.points.size()),r.cursor,r.sampledTick,r.active});
        const auto numbers=detail::numbers(r.points);points.insert(points.end(),numbers.begin(),numbers.end());
    });
    if(!small||(!owners.empty()&&!followWays(world,ways,owners,points,tick)))return false;
    if(owners.empty())return true;
    if(!world.prepareExistingWrite<Route>())return false;
    for(std::size_t i=0;i<owners.size();++i){
        auto& r=world.get<Route>(owners[i]);
        r.cursor=std::uint16_t(ways[i].cursor);r.sampledTick=ways[i].tick;r.active=ways[i].goes;
    }
    return true;
}
inline void installRoutes(Simulation& sim,
                          std::string name="crowd.nav_routes"){
    sim.registerPersistentComponent<Route>("crowd.route",1);
    sim.addSystem(SystemAccess::named(std::move(name))
        .write<Agent, Route>().stage("crowd.routes"), [](Simulation& s){
        (void)advanceRoutes(s.world(),s.tick());
    });
}
} // namespace nemi::crowd
