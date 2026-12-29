#pragma once
// Houses by chance and a lift that somebody made, for the tests of engine/buildings.
#include "engine/buildings/BuildingNavMeshBridge.h"
#include "engine/core/Random.h"
#include <engine/toolkit/RuntimeBuildingGenerator.h>
#include <string>

namespace nemi::building {
inline float metres(Random& r, int from, int to) { return float(from + int(r.below(uint32_t(to - from)))) / 1000.f; }
inline Vec3 place(Random& r) {
    const int64_t x = int64_t(r.below(200000)) - 100000, y = int64_t(r.below(20000)) - 5000, z = int64_t(r.below(200000)) - 100000;
    return {Real::fromRatio(x, 77), Real::fromRatio(y, 77), Real::fromRatio(z, 77)};
}

inline BuildingStyle style() {
    BuildingStyle s;
    s.materials.resize(2);
    s.shell = 0, s.window.glass = 1;
    return s;
}

// A house of two rooms above each other with stairs, a lift, and doors in its walls.
inline RuntimeBuildingResult house(Random& r) {
    RuntimeBuildingResult out;
    out.building.mesh.vertices.resize(3);
    auto& size = out.building.constructionSize;
    size.width = metres(r, 6000, 14000), size.height = 6.4f, size.depth = metres(r, 6000, 14000);
    auto& g = out.structureGraph;
    for (uint32_t f = 0; f < 2; ++f) {
        BuildingGraphRoom room;
        room.id = "room/" + std::to_string(f) + "/0", room.floor = f;
        room.x0 = .2f, room.z0 = .2f, room.x1 = size.width - .2f, room.z1 = size.depth - .2f;
        room.y0 = .2f + 3.f * float(f), room.y1 = room.y0 + 2.8f;
        g.rooms.push_back(room);
        BuildingGraphSolid s;
        s.part = BuildingGraphPart::Floor, s.x0 = 0, s.z0 = 0, s.x1 = size.width, s.z1 = size.depth, s.y0 = room.y0 - .2f, s.y1 = room.y0;
        g.solids.push_back(s);
        BuildingGraphSocket lift;
        lift.id = "lift/" + std::to_string(f), lift.kind = BuildingFeatureKind::Elevator, lift.featureIndex = 5, lift.repeatIndex = f, lift.y = room.y0;
        if (f == 0) g.sockets.push_back(lift);
    }
    const uint32_t steps = r.below(14);
    for (uint32_t i = 0; i < steps; ++i) {
        BuildingGraphSolid s;
        s.part = r.below(6) ? BuildingGraphPart::StairTread : r.below(2) ? BuildingGraphPart::StairLanding : BuildingGraphPart::Trim;
        s.featureIndex = r.below(8) ? 7 : 8;
        s.x0 = metres(r, 1000, 2000), s.z0 = metres(r, 1000, 2000), s.x1 = s.x0 + 1, s.z1 = s.z0 + .3f, s.y1 = .2f * float(r.below(18)), s.y0 = s.y1 - .1f;
        g.solids.push_back(s);
    }
    BuildingGraphSolid cabin;
    cabin.part = BuildingGraphPart::ElevatorPlatform, cabin.featureIndex = 5;
    cabin.x0 = metres(r, 1000, 2000), cabin.z0 = metres(r, 1000, 2000), cabin.x1 = cabin.x0 + metres(r, 1500, 2500), cabin.z1 = cabin.z0 + 1.7f, cabin.y0 = .02f, cabin.y1 = .2f;
    g.solids.push_back(cabin);
    static const char* names[] = {"vertical/7/0", "vertical/8/0", "vertical/x7/0", "vertical/1234567890/0", "vertical/7", "stairs"};
    const uint32_t name = r.below(3) ? 0 : r.below(6);
    BuildingGraphConnection c;
    c.id = names[name], c.from = "room/0/0", c.to = "room/1/0", c.kind = BuildingConnectionKind::Stair;
    g.connections.push_back(c);
    const uint32_t openings = 1 + r.below(6);
    for (uint32_t i = 0; i < openings; ++i) {
        BuildingGraphSocket s;
        s.id = "opening/" + std::to_string(i), s.featureIndex = 20 + i;
        s.kind = BuildingFeatureKind(r.below(5)), s.side = BuildingFeatureSide(r.below(4)), s.operable = r.below(5) != 0;
        s.x = metres(r, 1000, 6000), s.z = metres(r, 1000, 6000);
        s.width = metres(r, r.below(30) ? 700 : 50, 3000), s.height = metres(r, r.below(30) ? 500 : 60, 3000), s.depth = metres(r, 900, 4000);
        s.open = r.below(40) ? r.below(3) ? float(r.below(2)) : metres(r, 0, 1001) : 1.5f;
        s.wallPlane = r.below(3) ? -1.f : metres(r, 0, 5000);
        s.openingBottom = metres(r, 0, 1500);
        g.sockets.push_back(s);
    }
    return out;
}

inline const char* const kLift = R"lift({"schema":1,"format":"aiverse-lift-collision-layout","synthetic":true,"motion":{"schema":1,"format":"aiverse-lift-motion-layout","synthetic":true,"units":"mm","axis":"Y-up","sourceAnchorM":[-0.2,-0.3,-1],"referencePlatformYmm":900,"floorThicknessMm":100,"platformXZMm":[300,-2200,2100,-400],"floors":[{"id":"stop-0","platformYmm":900},{"id":"stop-1","platformYmm":3900}],"nodes":[{"id":"c-east","group":"cabin","closedMm":[2000,1000,-500],"slideMm":[0,0,0],"stopMask":0},{"id":"c-floor","group":"cabin","closedMm":[300,900,-400],"slideMm":[0,0,0],"stopMask":0},{"id":"c-north","group":"cabin","closedMm":[300,1000,-2100],"slideMm":[0,0,0],"stopMask":0},{"id":"c-opening-left","group":"cabin-door","closedMm":[850,1000,-510],"slideMm":[-350,0,0],"stopMask":3},{"id":"c-opening-right","group":"cabin-door","closedMm":[1200,1000,-510],"slideMm":[350,0,0],"stopMask":3},{"id":"c-roof","group":"cabin","closedMm":[300,3300,-400],"slideMm":[0,0,0],"stopMask":0},{"id":"c-south","group":"cabin","closedMm":[300,1000,-400],"slideMm":[0,0,0],"stopMask":0},{"id":"c-west","group":"cabin","closedMm":[300,1000,-500],"slideMm":[0,0,0],"stopMask":0},{"id":"e","group":"shaft","closedMm":[2200,0,-300],"slideMm":[0,0,0],"stopMask":0},{"id":"n","group":"shaft","closedMm":[0,0,-2300],"slideMm":[0,0,0],"stopMask":0},{"id":"opening-0-left","group":"landing-door","closedMm":[850,1000,0],"slideMm":[-350,0,0],"stopMask":1},{"id":"opening-0-right","group":"landing-door","closedMm":[1200,1000,0],"slideMm":[350,0,0],"stopMask":1},{"id":"opening-1-left","group":"landing-door","closedMm":[850,4000,0],"slideMm":[-350,0,0],"stopMask":2},{"id":"opening-1-right","group":"landing-door","closedMm":[1200,4000,0],"slideMm":[350,0,0],"stopMask":2},{"id":"s","group":"shaft","closedMm":[0,0,-100],"slideMm":[0,0,0],"stopMask":0},{"id":"w","group":"shaft","closedMm":[0,0,-300],"slideMm":[0,0,0],"stopMask":0}]},"boxes":[{"id":"c-east","boundsMm":[[0,0,-1600,100,2300,0]]},{"id":"c-floor","boundsMm":[[0,0,-1800,1800,100,0]]},{"id":"c-north","boundsMm":[[0,0,-100,1800,2300,0]]},{"id":"c-opening-left","boundsMm":[[0,0,-40,350,2100,0]]},{"id":"c-opening-right","boundsMm":[[0,0,-40,350,2100,0]]},{"id":"c-roof","boundsMm":[[0,0,-1800,1800,100,0]]},{"id":"c-south","boundsMm":[[0,0,-100,550,2300,0],[550,2100,-100,1250,2300,0],[1250,0,-100,1800,2300,0]]},{"id":"c-west","boundsMm":[[0,0,-1600,100,2300,0]]},{"id":"e","boundsMm":[[0,0,-2000,200,8000,0]]},{"id":"n","boundsMm":[[0,0,-200,2400,8000,0]]},{"id":"opening-0-left","boundsMm":[[0,0,-50,350,2100,0]]},{"id":"opening-0-right","boundsMm":[[0,0,-50,350,2100,0]]},{"id":"opening-1-left","boundsMm":[[0,0,-50,350,2100,0]]},{"id":"opening-1-right","boundsMm":[[0,0,-50,350,2100,0]]},{"id":"s","boundsMm":[[0,0,-200,850,8000,0],[850,0,-200,1550,1000,0],[850,3100,-200,1550,4000,0],[850,6100,-200,1550,8000,0],[1550,0,-200,2400,8000,0]]},{"id":"w","boundsMm":[[0,0,-2000,200,8000,0]]}]})lift";
} // namespace nemi::building
