#pragma once
// Read-only DTO for the native authored room graph. No gameplay state or new route solver: the rules are apps/editor/fledge/building_rooms.fdg.
#include <engine/toolkit/BuildingCirculationRuntime.h>
#include "apps/editor/fledge/EditorOps.h"
#include "engine/data/Json.h"
#include <charconv>
#include <cmath>
#include <initializer_list>
#include <string>

namespace nemi::studio {
namespace buildingTopologyDetail {
// Exactly this number; null if there is none.
inline Json number(float v){
    if(!std::isfinite(v))return {};
    char digits[32];
    return Json::numberText(std::string(digits,std::to_chars(digits,digits+sizeof digits,double(v)).ptr));
}
inline Json numbers(std::initializer_list<float> list){
    Json out=Json::array();
    for(float v:list)out.push(number(v));
    return out;
}
inline Json graphFacts(const lib::systems::BuildingStructureGraph& graph){
    const auto whole=[](auto v){return Json::number(int64_t(v));};
    Json out=Json::object(),rooms=Json::array(),edges=Json::array(),sockets=Json::array(),exterior=Json::array();
    out.set("wrong",whole(graph?0:1));
    for(const auto& r:graph.rooms){
        Json row=Json::object();
        row.set("id",Json::string(r.id));row.set("floor",whole(r.floor));row.set("x",whole(r.x));row.set("z",whole(r.z));
        row.set("min",numbers({r.x0,r.y0,r.z0}));row.set("max",numbers({r.x1,r.y1,r.z1}));
        rooms.push(std::move(row));
    }
    for(const auto& e:graph.connections){
        Json row=Json::object();
        row.set("id",Json::string(e.id));row.set("from",Json::string(e.from));row.set("to",Json::string(e.to));
        row.set("floor",whole(e.floor));row.set("kind",whole(e.kind));row.set("position",numbers({e.x,e.y,e.z}));
        row.set("width",number(e.width));row.set("height",number(e.height));
        edges.push(std::move(row));
    }
    for(const auto& s:graph.sockets){
        Json row=Json::object();
        row.set("id",Json::string(s.id));row.set("kind",whole(s.kind));row.set("repeat",whole(s.repeatIndex));
        sockets.push(std::move(row));
    }
    for(const auto& a:graph.exteriorApertures){
        Json row=Json::object();
        row.set("socketId",Json::string(a.socketId));row.set("roomId",Json::string(a.roomId));
        row.set("start",number(a.start));row.set("end",number(a.end));
        exterior.push(std::move(row));
    }
    out.set("rooms",std::move(rooms));out.set("connections",std::move(edges));out.set("sockets",std::move(sockets));out.set("exterior",std::move(exterior));
    return out;
}
} // namespace buildingTopologyDetail

inline Json studioBuildingTopology(const lib::systems::BuildingStructureGraph& graph){
    return fledge::roomsStep("topology",buildingTopologyDetail::graphFacts(graph));
}
// Explicit authored route, independent of live lift state and physical clearance.
inline Json studioBuildingRoute(const lib::systems::BuildingStructureGraph& graph,const Json& query){
    Json asked=buildingTopologyDetail::graphFacts(graph);
    asked.set("query",query);
    return fledge::roomsStep("route",asked);
}
} // namespace nemi::studio
