// The moving parts of buildings (engine/fledge/house_panes.fdg, lift_passage.fdg, room_sight.fdg, lift_frames.fdg, building_route.fdg
// behind engine/buildings): doors, windows, lifts, stairs, rooms one sees. The digests are those of the C++ before. Prints times with
// an argument.
#include "engine/buildings/BuildingAperturePresentation.h"
#include "engine/buildings/BuildingDualLeafOwner.h"
#include "engine/buildings/BuildingLiftAuthoredCollision.h"
#include "engine/buildings/BuildingLiftCommandWire.h"
#include "engine/buildings/BuildingLiftPresentation.h"
#include "engine/buildings/BuildingModuleRuntime.h"
#include "engine/buildings/BuildingNavSource.h"
#include "engine/buildings/BuildingRoomVisibility.h"
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include <chrono>
#include <cstdio>

using namespace nemi;
using namespace nemi::building;
using namespace nemi::lib::systems;

namespace {
int failed = 0;
template <class T> void add(uint64_t& h, const T& v) { h = fnv1a64(reinterpret_cast<const uint8_t*>(&v), sizeof v, h); }
void add(uint64_t& h, const std::string& s) { h = fnv1a64(reinterpret_cast<const uint8_t*>(s.data()), s.size(), h), add(h, uint8_t(255)); }
void add(uint64_t& h, const Vec3& v) { add(h, v.x), add(h, v.y), add(h, v.z); }
void add(uint64_t& h, const world::Bounds& b) { add(h, b.min), add(h, b.max); }
void same(const char* what, uint64_t h, uint64_t wanted) {
    std::printf("%s 0x%016llx\n", what, (unsigned long long)h);
    if (h != wanted) std::printf("FAILED %s, expected 0x%016llx\n", what, (unsigned long long)wanted), ++failed;
}
constexpr uint64_t kStart = 1469598103934665603ull;
constexpr bool kFixed = kDeterministicSimulation;

float metres(Random& r, int from, int to) { return float(from + int(r.below(uint32_t(to - from)))) / 1000.f; }
Vec3 place(Random& r) {
    const int64_t x = int64_t(r.below(200000)) - 100000, y = int64_t(r.below(20000)) - 5000, z = int64_t(r.below(200000)) - 100000;
    return {Real::fromRatio(x, 77), Real::fromRatio(y, 77), Real::fromRatio(z, 77)};
}

BuildingStyle style() {
    BuildingStyle s;
    s.materials.resize(2);
    s.shell = 0, s.window.glass = 1;
    return s;
}

// A house of two rooms above each other with stairs, a lift, and doors in its walls.
RuntimeBuildingResult house(Random& r) {
    RuntimeBuildingResult out;
    out.building.mesh.vertices.resize(3);
    auto& size = out.building.constructionSize;
    size.width = metres(r, 6000, 14000), size.height = 6.4f, size.depth = metres(r, 6000, 14000);
    auto& g = out.structureGraph;
    for (uint32_t f = 0; f < 2; ++f) {
        BuildingGraphRoom room;
        room.id = "room/" + std::to_string(f), room.floor = f;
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
    c.id = names[name], c.from = "room/0", c.to = "room/1", c.kind = BuildingConnectionKind::Stair;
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

uint64_t houses(int runs) {
    Random r(3);
    uint64_t h = kStart;
    const BuildingStyle look = style();
    int doors = 0, ways = 0;
    for (int run = 0; run < runs; ++run) {
        const auto made = house(r);
        const float wide = made.building.constructionSize.width, deep = made.building.constructionSize.depth;
        const Vec3 origin = place(r);
        const uint32_t yaw = r.below(5);
        std::vector<BuildingAperturePose> poses;
        std::string error = "kept";
        add(h, buildingAuthoredAperturePoses(made, origin, yaw, poses, &error)), add(h, error);
        for (const auto& p : poses) {
            ++doors;
            add(h, p.socketId), add(h, p.physicalPermille), add(h, p.bounds);
            for (int i = 0; i < 4; ++i) {
                const uint16_t open = uint16_t(i == 0 ? 0 : i == 1 ? 1000 : r.below(1001));
                const auto halves = BuildingDualLeafOwner::leafBounds(p.bounds, open, p.kind);
                add(h, halves.first), add(h, halves.second);
            }
        }
        if (yaw > 3) continue;
        // One slab for each opening, in a world.
        world::SpatialWorld spatial;
        BuildingApertureOwner owner;
        std::map<std::string, uint32_t> ids;
        for (const auto& p : poses) ids[p.socketId] = 100 + uint32_t(ids.size());
        if (!ids.empty() && owner.attach(made, spatial, 1, origin, yaw, ids, [](const world::Bounds&) { return false; }, &error))
            for (const auto& [id, c] : spatial.colliders()) add(h, id), add(h, c.bounds);
        add(h, error);
        BuildingAperturePresentation view;
        if (view.initialize(poses, look, &error)) {
            for (int step = 0; step < 5; ++step) {
                for (auto& p : poses) p.physicalPermille = uint16_t(r.below(1001)), p.revision = uint64_t(step) + 2;
                add(h, view.acceptPhysicalStep(poses, uint64_t(step) + 1, uint64_t(step) + 2));
                const uint32_t spent = r.below(500), most = r.below(400);
                const auto frame = view.interpolate(spent, most);
                add(h, frame.valid);
                for (const auto& l : frame.leaves) add(h, l.socketId), add(h, l.leaf), add(h, l.worldPosition), add(h, l.opening), add(h, l.revision);
            }
        }
        add(h, error);
        // The lift, its doors and their picture.
        BuildingCirculationHost host;
        add(h, host.initialize(made, origin, yaw, &error)), add(h, error);
        for (int step = 0; step < 4 && !host.lifts().empty(); ++step) {
            auto lift = host.lifts().at(5);
            const auto& pose = lift.platformPose();
            add(h, buildingLiftPlatformWorldBounds(pose, wide, deep, origin, yaw));
            BuildingLiftDoorOwner landing;
            world::SpatialWorld shafts;
            const std::map<uint32_t, BuildingLiftController> lifts{{5, lift}};
            add(h, landing.attach(shafts, nullptr, made.structureGraph, lifts, {{{5, 0}, {1, 2}}, {{5, 1}, {3, 4}}}, wide, deep, origin, yaw, &error)), add(h, error);
            for (const auto& [id, c] : shafts.colliders()) add(h, id), add(h, c.bounds);
            const auto frame = buildingLiftVisualFrame(host, landing.poses(), wide, deep, origin, yaw);
            for (const auto& l : frame.doorLeaves) add(h, l.worldPosition), add(h, l.openFraction);
            for (const auto& l : frame.platforms) add(h, l.worldPosition);
            host.callLift(5, 1);
            host.advance(100 + r.below(500));
        }
        // A way up or down the stairs.
        BuildingNavSourceOptions options;
        options.cell = Real::fromRatio(1, 2);
        BuildingNavSource source;
        nav::Mesh mesh;
        if (!source.initialize(made.structureGraph, wide, deep, origin, yaw, options) || !mesh.build(source, source.config())) continue;
        const auto links = resolveBuildingOffMeshLinks(made.structureGraph, mesh, wide, deep, origin, yaw);
        add(h, links.error);
        for (const auto& room : links.rooms) add(h, room.polygon), add(h, room.point);
        for (int way = 0; way < 2; ++way) {
            const auto route = planBuildingNavRoute(made.structureGraph, mesh, links, way ? "room/1" : "room/0", way ? "room/0" : "room/1");
            add(h, route.reachable), add(h, route.error);
            ways += route.reachable;
            for (const auto& s : route.steps)
                for (const auto& p : s.corridor) add(h, p);
        }
        // Boxes that change mark tiles of the mesh.
        for (int i = 0; i < 6; ++i) {
            world::Bounds b;
            const int64_t x = int64_t(r.below(40000)) - 15000, z = int64_t(r.below(40000)) - 15000;
            const int64_t w = r.below(3000), d = r.below(3000);
            b.min = {origin.x + Real::fromRatio(x, 1000), origin.y, origin.z + Real::fromRatio(z, 1000)};
            b.max = {b.min.x + Real::fromRatio(w, 1000), origin.y, b.min.z + Real::fromRatio(d, 1000)};
            nav::Mesh marked;
            auto config = source.config();
            config.tile = 1;
            if (!marked.build(source, config)) break;
            marked.setRefreshTelemetryEnabled(true);
            markBuildingNavCollisionChanged(marked, b);
            add(h, marked.dirty());
            marked.refresh(source);
            if (const auto& t = marked.lastRefreshTelemetry()) {
                add(h, t->rebuiltTiles);
                for (const uint32_t id : t->tileIds) add(h, id);
            }
        }
    }
    std::printf("%d openings, %d ways\n", doors, ways);
    return h;
}

// A grid of rooms with doors.
BuildingStructureGraph rooms(Random& r, int nx, int nz) {
    BuildingStructureGraph g;
    const float size = 4.f;
    for (int z = 0; z < nz; ++z)
        for (int x = 0; x < nx; ++x) {
            BuildingGraphRoom room;
            room.id = "room/" + std::to_string(x) + "/" + std::to_string(z);
            room.x0 = size * float(x), room.z0 = size * float(z), room.x1 = room.x0 + size, room.z1 = room.z0 + size, room.y1 = 3;
            g.rooms.push_back(room);
        }
    for (int z = 0; z < nz; ++z)
        for (int x = 0; x < nx; ++x)
            for (int way = 0; way < 2; ++way) {
                const int to = way ? z + 1 : x + 1;
                if (to >= (way ? nz : nx) || r.below(5) == 0) continue;
                BuildingGraphConnection c;
                c.id = std::string(way ? "passage/z/" : "passage/x/") + std::to_string(g.connections.size());
                c.from = g.rooms[size_t(z * nx + x)].id, c.to = g.rooms[size_t(way ? to * nx + x : z * nx + to)].id;
                if (r.below(2)) std::swap(c.from, c.to);
                const float side = metres(r, 800, 3200);
                c.x = way ? size * float(x) + side : size * float(to), c.z = way ? size * float(to) : size * float(z) + side;
                c.width = metres(r, 700, 1600);
                g.connections.push_back(c);
            }
    return g;
}

uint64_t sights(int runs) {
    Random r(21);
    uint64_t h = kStart;
    size_t clear = 0, all = 0;
    for (int run = 0; run < runs; ++run) {
        const int nx = 1 + int(r.below(5)), nz = 1 + int(r.below(5));
        auto g = rooms(r, nx, nz);
        if (r.below(40) == 0) g.rooms.push_back(g.rooms[0]);
        if (r.below(40) == 0) g.sockets.emplace_back();
        if (r.below(40) == 0 && !g.connections.empty()) g.connections[0].kind = BuildingConnectionKind::Stair;
        if (r.below(40) == 0 && !g.connections.empty()) g.connections[0].to = "nowhere";
        for (int k = 0; k < 8; ++k) {
            const double x = double(metres(r, 0, 4000 * nx)), z = double(metres(r, 0, 4000 * nz));
            const auto seen = buildingPortalVisibility(g, {x, k ? 1.6 : 3.5, z}, r.below(6) ? 512 : r.below(12));
            add(h, seen.conservativeFallback);
            for (const auto& id : seen.visibleRooms) add(h, id);
            clear += !seen.conservativeFallback, all += seen.visibleRooms.size();
        }
    }
    std::printf("%zu clear views, %zu rooms\n", clear, all);
    return h;
}

uint64_t commands(int runs) {
    Random r(8);
    uint64_t h = kStart;
    int good = 0;
    for (int run = 0; run < runs; ++run) {
        BuildingLiftCommand c;
        c.sceneId = r.below(30), c.actorId = uint64_t(r.below(30)) << 33, c.sequence = r.below(30), c.liftFeature = r.below(1u << 30), c.floor = r.below(9);
        c.kind = BuildingLiftCommandKind(r.below(20) ? r.below(4) : r.below(256));
        std::vector<uint8_t> data{1, 2};
        std::string error = "kept";
        add(h, encodeBuildingLiftCommand(c, data, &error)), add(h, error);
        h = fnv1a64(data.data(), data.size(), h);
        if (r.below(2)) data[r.below(uint32_t(data.size()))] = uint8_t(r.below(256));
        if (r.below(20) == 0) data.pop_back();
        BuildingLiftCommand back;
        const bool read = decodeBuildingLiftCommand(data, back, &error);
        good += read;
        add(h, read), add(h, error);
        add(h, back.sceneId), add(h, back.actorId), add(h, back.sequence), add(h, back.liftFeature), add(h, back.floor), add(h, back.kind);
        const uint32_t time = r.below(3) ? r.below(20000) : r.below(3) * 2147483647u, rate = r.below(130);
        add(h, buildingModuleStepForDuration(time, rate));
    }
    std::printf("%d good commands\n", good);
    return h;
}

const char* const kLift = R"lift({"schema":1,"format":"aiverse-lift-collision-layout","synthetic":true,"motion":{"schema":1,"format":"aiverse-lift-motion-layout","synthetic":true,"units":"mm","axis":"Y-up","sourceAnchorM":[-0.2,-0.3,-1],"referencePlatformYmm":900,"floorThicknessMm":100,"platformXZMm":[300,-2200,2100,-400],"floors":[{"id":"stop-0","platformYmm":900},{"id":"stop-1","platformYmm":3900}],"nodes":[{"id":"c-east","group":"cabin","closedMm":[2000,1000,-500],"slideMm":[0,0,0],"stopMask":0},{"id":"c-floor","group":"cabin","closedMm":[300,900,-400],"slideMm":[0,0,0],"stopMask":0},{"id":"c-north","group":"cabin","closedMm":[300,1000,-2100],"slideMm":[0,0,0],"stopMask":0},{"id":"c-opening-left","group":"cabin-door","closedMm":[850,1000,-510],"slideMm":[-350,0,0],"stopMask":3},{"id":"c-opening-right","group":"cabin-door","closedMm":[1200,1000,-510],"slideMm":[350,0,0],"stopMask":3},{"id":"c-roof","group":"cabin","closedMm":[300,3300,-400],"slideMm":[0,0,0],"stopMask":0},{"id":"c-south","group":"cabin","closedMm":[300,1000,-400],"slideMm":[0,0,0],"stopMask":0},{"id":"c-west","group":"cabin","closedMm":[300,1000,-500],"slideMm":[0,0,0],"stopMask":0},{"id":"e","group":"shaft","closedMm":[2200,0,-300],"slideMm":[0,0,0],"stopMask":0},{"id":"n","group":"shaft","closedMm":[0,0,-2300],"slideMm":[0,0,0],"stopMask":0},{"id":"opening-0-left","group":"landing-door","closedMm":[850,1000,0],"slideMm":[-350,0,0],"stopMask":1},{"id":"opening-0-right","group":"landing-door","closedMm":[1200,1000,0],"slideMm":[350,0,0],"stopMask":1},{"id":"opening-1-left","group":"landing-door","closedMm":[850,4000,0],"slideMm":[-350,0,0],"stopMask":2},{"id":"opening-1-right","group":"landing-door","closedMm":[1200,4000,0],"slideMm":[350,0,0],"stopMask":2},{"id":"s","group":"shaft","closedMm":[0,0,-100],"slideMm":[0,0,0],"stopMask":0},{"id":"w","group":"shaft","closedMm":[0,0,-300],"slideMm":[0,0,0],"stopMask":0}]},"boxes":[{"id":"c-east","boundsMm":[[0,0,-1600,100,2300,0]]},{"id":"c-floor","boundsMm":[[0,0,-1800,1800,100,0]]},{"id":"c-north","boundsMm":[[0,0,-100,1800,2300,0]]},{"id":"c-opening-left","boundsMm":[[0,0,-40,350,2100,0]]},{"id":"c-opening-right","boundsMm":[[0,0,-40,350,2100,0]]},{"id":"c-roof","boundsMm":[[0,0,-1800,1800,100,0]]},{"id":"c-south","boundsMm":[[0,0,-100,550,2300,0],[550,2100,-100,1250,2300,0],[1250,0,-100,1800,2300,0]]},{"id":"c-west","boundsMm":[[0,0,-1600,100,2300,0]]},{"id":"e","boundsMm":[[0,0,-2000,200,8000,0]]},{"id":"n","boundsMm":[[0,0,-200,2400,8000,0]]},{"id":"opening-0-left","boundsMm":[[0,0,-50,350,2100,0]]},{"id":"opening-0-right","boundsMm":[[0,0,-50,350,2100,0]]},{"id":"opening-1-left","boundsMm":[[0,0,-50,350,2100,0]]},{"id":"opening-1-right","boundsMm":[[0,0,-50,350,2100,0]]},{"id":"s","boundsMm":[[0,0,-200,850,8000,0],[850,0,-200,1550,1000,0],[850,3100,-200,1550,4000,0],[850,6100,-200,1550,8000,0],[1550,0,-200,2400,8000,0]]},{"id":"w","boundsMm":[[0,0,-2000,200,8000,0]]}]})lift";

uint64_t cabins(int runs) {
    const Json doc = Json::parse(kLift);
    const auto layout = BuildingLiftAuthoredLayout::read(doc["motion"], 17);
    if (!layout) return 1;
    const auto ids = BuildingLiftAuthoredCollision::planIds(doc, 17, 100, 200);
    if (!ids) return 2;
    Random r(31);
    uint64_t h = kStart;
    int through = 0, stands = 0, clear = 0, met = 0;
    const auto dirty = [](const world::Bounds&) {};
    const auto mm = [](int64_t v) { return Real::fromRatio(v, 1000); };
    const auto body = [&](int64_t x, int64_t y, int64_t z, int64_t w) {
        const int64_t half = 150 + int64_t(r.below(150));
        return world::Bounds{{mm(x - half), mm(y), mm(z - half)}, {mm(x + half), mm(y + w), mm(z + half)}};
    };
    for (int run = 0; run < runs; ++run) {
        BuildingLiftController lift;
        if (!layout->initialize(lift)) return 3;
        world::SpatialWorld spatial;
        const int things = int(r.below(4));
        if (r.below(4)) spatial.add({1, {{mm(-3000), mm(500), mm(0)}, {mm(6000), mm(r.below(4) ? 1000 : 980), mm(4000)}}});
        for (int i = 0; i < things; ++i) {
            const int64_t x = r.below(2500), y = 1000 + r.below(3000), z = int64_t(r.below(4000)) - 2000;
            spatial.add({uint32_t(2 + i), body(x, y, z, 300)});
        }
        BuildingLiftAuthoredCollision owner;
        if (!owner.attach(spatial, doc, 17, lift, *ids, dirty)) return 4;
        // Bodies on their way out through the door.
        for (int k = 0; k < 6; ++k) {
            const int64_t x = 1200 + int64_t(r.below(160)) - 80, y = 1000 + (r.below(8) ? 0 : r.below(400)), z = -700 - int64_t(r.below(500));
            const world::Bounds from = body(x, y, z, 1700);
            const Real way = mm(1000 + r.below(1400));
            world::Bounds to{{from.min.x, from.min.y, from.min.z + way}, {from.max.x, from.max.y, from.max.z + way}};
            if (r.below(12) == 0) to.max.x += mm(1);
            const bool turned = r.below(4) == 0;
            const world::Bounds &a = turned ? to : from, &b = turned ? from : to;
            const auto gap = owner.landingAperture(lift, 0);
            if (gap) add(h, *gap);
            const bool fits = owner.fitsLandingPassage(lift, 0, a, b), lands = owner.hasClearSupportedLanding(lift, 0, a, b, 0, 0, mm(r.below(120)));
            const bool rides = owner.admitsPassenger(lift, from, mm(30));
            add(h, fits), add(h, lands), add(h, rides);
            through += fits, stands += lands;
        }
        // A ride with passengers on the floor of the cabin.
        std::vector<world::BoxUpdate> riders;
        std::vector<world::Bounds> at;
        for (uint32_t i = 0, n = r.below(4); i < n; ++i) {
            const int64_t x = 900 + 300 * int64_t(i) + int64_t(r.below(60)), z = -1200 - int64_t(r.below(400));
            const world::Bounds b = body(x, 1000, z, 1700);
            if (!spatial.add({50 + i, b})) continue;
            at.push_back(b);
            world::BoxUpdate u;
            u.id = 50 + i, u.bounds = b, u.rigidGroup = r.below(2);
            riders.push_back(u);
        }
        lift.call(1);
        Real gone{};
        for (int step = 0; step < 20; ++step) {
            lift.advance(50 + r.below(200));
            if (const auto m = lift.takePlatformMotion()) gone += mm(m->newYmm - m->oldYmm);
            const bool wrong = r.below(30) == 0;
            for (size_t i = 0; i < riders.size(); ++i) {
                riders[i].expectedGeneration = spatial.colliderGeneration(riders[i].id);
                const Real y = gone + (wrong && i == 0 ? mm(int64_t(r.below(400)) - 200) : Real{});
                riders[i].bounds = {{at[i].min.x, at[i].min.y + y, at[i].min.z}, {at[i].max.x, at[i].max.y + y, at[i].max.z}};
            }
            const auto check = owner.preflight(lift, riders);
            add(h, check);
            clear += check == BuildingLiftAuthoredCollision::MotionCheck::Clear, met += check == BuildingLiftAuthoredCollision::MotionCheck::Obstructed;
            const bool done = owner.synchronize(lift, dirty, riders);
            add(h, done);
            if (!done) break;
        }
        for (const auto& [id, c] : spatial.colliders()) add(h, id), add(h, c.bounds);
    }
    std::printf("%d through the door, %d land, %d steps clear, %d meet something\n", through, stands, clear, met);
    return h;
}

template <class F> void timed(const char* what, int count, F&& f) {
    const auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < count; ++i) f(i);
    std::printf("%s %.3f us\n", what, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count() / count);
}
} // namespace

int main(int count, char**) {
    same("houses", houses(400), kFixed ? 0xd0b7805d8636227c : 0x36c2ceb61179362b);
    same("rooms one sees", sights(3000), 0xa98f3d40b4c9e8e3);
    same("orders of lifts", commands(20000), 0x9105c47e76620f15);
    same("lifts with passengers", cabins(1500), kFixed ? 0xf9d2bedd21ed6ff8 : 0xfd899d5d7bcdd365);
    if (count > 1) {
        Random r(2);
        const world::Bounds b{{0_fx, 0_fx, 0_fx}, {4_fx, 2_fx, 1_fx}};
        uint64_t h = 0;
        timed("a place in the world", 1000000, [&](int i) { h += uint64_t(q16(buildingLocalToWorld(float(i & 7), 1, 2, 9, 8, {}, 1).x)); });
        timed("halves of a door", 1000000, [&](int i) { h += uint64_t(q16(BuildingDualLeafOwner::leafBounds(b, uint16_t(i % 1000)).first.min.x)); });
        const auto g = rooms(r, 4, 4);
        timed("rooms one sees", 20000, [&](int i) { h += buildingPortalVisibility(g, {1.0 + (i % 16) * .1, 1.6, 2}).visibleRooms.size(); });
        std::printf("%d\n", int(h & 1));
    }
    return failed != 0;
}
