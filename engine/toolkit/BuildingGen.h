#pragma once
// Procedural enterable buildings made of axis-aligned boxes, for any game whose collision is boxes (character
// module, AABB navmesh, top-down cover, voxel-free shooters): a rectangular footprint with 1..10 floors,
// outer walls with a door on a seeded side and windows per floor, an interior partition with a doorway,
// a switchback stairwell (two lanes: flights alternate +Z / -Z so no flight blocks the one below) with
// holes in the slabs above, a roof, loot spots in every
// room and the outside door point. Rise per step <= maxStepRise so a stepping motor walks up; every opening
// leaves room for an agent of the given size. Fixed math only; the same definition + seed gives the same
// boxes on every platform. Quarter-turn yaw keeps boxes axis-aligned.
#include "engine/core/Fixed.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>
namespace nemi::lib::systems {
struct BuildingBox{Vec3 min,max;bool operator==(const BuildingBox&)const=default;};
struct BuildingDef{
    Real width=12_fx,depth=10_fx,floorHeight=Real::fromRatio(32,10),wall=Real::fromRatio(25,100),slab=Real::fromRatio(2,10);
    uint32_t floors=2;
    Real doorWidth=Real::fromRatio(16,10),doorHeight=Real::fromRatio(23,10);
    Real windowWidth=Real::fromRatio(12,10),windowHeight=Real::fromRatio(12,10),windowSill=Real::fromRatio(9,10),windowSpacing=4_fx;
    Real stairWidth=Real::fromRatio(14,10),stairRun=Real::fromRatio(3,10),maxStepRise=Real::fromRatio(25,100);
    bool partition=true,roof=true;
    Real agentRadius=Real::fromRatio(3,10),agentHeight=Real::fromRatio(18,10);
    bool operator==(const BuildingDef&)const=default;
};
struct BuildingLayout{
    std::vector<BuildingBox> boxes;std::vector<Vec3> lootSpots;Vec3 door{},doorOutside{};
    std::vector<std::pair<Vec3,Vec3>> stairs;   // bottom and top walking points of each flight
    std::vector<std::pair<Vec3,Vec3>> stairHalls;   // open floor beside each end of a flight, clear of the walls (nav goals)
    uint32_t doorSide=0;                        // 0 = -Z, 1 = +X, 2 = +Z, 3 = -X (before yaw)
    struct Opening{BuildingBox hole;uint32_t floor=0,side=0;bool door=false;bool operator==(const Opening&)const=default;};
    std::vector<Opening> openings;              // every window and the door: the empty volume through the outer wall
};
// Whether a house of these numbers can be built at all.
bool valid(const BuildingDef& d);
// Boxes in world space: origin = the building's minimum corner after yaw (quarter turns about +Y). engine/fledge/box_house.fdg builds them.
std::optional<BuildingLayout> generateBuilding(const BuildingDef& d,uint64_t seed,Vec3 origin,uint32_t yaw=0);
// {"width":12,"depth":10,"floors":2,"floorHeight":3.2,"wall":0.25,"door":[1.4,2.3],"window":[1.2,1.2,0.9,4],
//  "stair":[1.4,0.3,0.25],"partition":true,"roof":true}  (metres; window = width, height, sill, spacing;
//  stair = width, run, max rise). Errors: JsonError("<path>.<key>: ...").
inline BuildingDef readBuildingDef(const Json& j,const std::string& path="building"){
    if(!j.isObject())throw JsonError(path+": expected object");
    static const char* names[]={"width","depth","floors","floorHeight","wall","slab","door","window","stair","partition","roof"};
    for(const auto& [k,v]:j.members()){(void)v;if(std::none_of(std::begin(names),std::end(names),[&](const char* n){return k==n;}))throw JsonError(path+": unknown key '"+k+"'");}
    BuildingDef d;
    auto num=[&](const Json& v,const std::string& p){bool ok=false;if(!v.isNumber())throw JsonError(p+": expected number");auto f=Real::parse(v.numberLiteral(),&ok);if(!ok)throw JsonError(p+": expected number");return f;};
    auto list=[&](const char* key,std::initializer_list<Real*> out){if(!j.has(key))return;const auto& a=j[key];if(!a.isArray()||a.size()!=out.size())throw JsonError(path+"."+key+": expected "+std::to_string(out.size())+" numbers");
        size_t i=0;for(auto* o:out){*o=num(a[i],path+"."+key+"["+std::to_string(i)+"]");++i;}};
    if(j.has("width"))d.width=num(j["width"],path+".width");if(j.has("depth"))d.depth=num(j["depth"],path+".depth");
    if(j.has("floorHeight"))d.floorHeight=num(j["floorHeight"],path+".floorHeight");if(j.has("wall"))d.wall=num(j["wall"],path+".wall");if(j.has("slab"))d.slab=num(j["slab"],path+".slab");
    if(j.has("floors")){auto f=num(j["floors"],path+".floors");if(q16(f)%kQ16One||f<1_fx||f>10_fx)throw JsonError(path+".floors: expected 1..10");d.floors=uint32_t(f.toInt());}
    list("door",{&d.doorWidth,&d.doorHeight});list("window",{&d.windowWidth,&d.windowHeight,&d.windowSill,&d.windowSpacing});list("stair",{&d.stairWidth,&d.stairRun,&d.maxStepRise});
    if(j.has("partition"))d.partition=j["partition"].boolean(true);if(j.has("roof"))d.roof=j["roof"].boolean(true);
    if(!valid(d))throw JsonError(path+": does not fit (footprint 6..200 m, floors 1..10, the stairwell, doors and windows must fit the walls and the agent)");
    return d;
}
}
