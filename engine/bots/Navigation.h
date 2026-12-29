#pragma once
#include "engine/bots/fledge/BotMind.h"
#include "engine/mechanics/world/SpatialWorld.h"
#include <algorithm>
#include <optional>
#include <vector>
namespace nemi::lib::bots {
struct Waypoint {Vec3 point{};bool cover=false;std::vector<size_t> links;};
using Waypoints=std::vector<Waypoint>;
namespace botDetail {
// The points in rows for bot_ways.fdg.
struct Points {
    std::vector<Vec3> at;std::vector<int32_t> from{0};std::vector<int64_t> links;
    explicit Points(const Waypoints& nodes){
        at.reserve(nodes.size());from.reserve(nodes.size()+1);
        for(const auto& n:nodes){at.push_back(n.point);links.insert(links.end(),n.links.begin(),n.links.end());from.push_back(int32_t(links.size()));}
    }
};
}
inline bool valid(const Waypoints& nodes) {
    if(nodes.empty())return true;
    if(nodes.size()>512)return false;
    const botDetail::Points p(nodes);return fledge::soundBotPoints(p.at,p.from,p.links);
}
// Conservative standing-body sweep, with a skin above floors. Flat authored routes only.
inline bool clearPath(const world::SpatialWorld& world,Vec3 from,Vec3 to,Real radius,Real height) {
    const auto skin=Real::fromRatio(1,100);auto half=Vec3{radius,height/2-skin,radius};
    return !world.cast(from+Vec3{{},height/2,{}},to-from,half).hit;
}
inline std::optional<Vec3> waypointStep(const world::SpatialWorld& world,const Waypoints& nodes,Vec3 from,Vec3 goal,Real radius,Real height,size_t budget=2048) {
    const botDetail::Points p(nodes);
    struct Asked {
        const world::SpatialWorld& world;const botDetail::Points& p;Vec3 from,goal;Real radius,height;
        Vec3 at(int32_t i) const {return size_t(i)<p.at.size()?p.at[size_t(i)]:size_t(i)==p.at.size()?from:goal;}
    } asked{world,p,from,goal,radius,height};
    if(!nodes.empty()&&(nodes.size()>512||!fledge::soundBotPoints(p.at,p.from,p.links))){   // only the straight way then
        if(budget&&clearPath(world,from,goal,radius,height))return goal;
        return {};
    }
    const auto next=fledge::nextBotPoint(p.from,p.links,int64_t(std::min<size_t>(budget,size_t(INT32_MAX))),
        [](void* own,int32_t a,int32_t b){const auto& w=*static_cast<const Asked*>(own);return clearPath(w.world,w.at(a),w.at(b),w.radius,w.height);},&asked);
    if(next<0)return {};
    return asked.at(next);
}
}
