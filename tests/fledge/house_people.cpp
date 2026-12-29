// People whom the computer leads through houses, news about changed houses, linked rooms, ground to stand on, houses that break, cabins of lifts
// (engine/fledge/house_walker.fdg, house_rider.fdg, house_links.fdg, house_ground.fdg, house_damage.fdg, lift_frame.fdg). The digests are those of the
// C++ before. Prints times with an argument.
#include "engine/buildings/BuildingAgentNavigation.h"
#include "engine/buildings/BuildingAuthoredNavSource.h"
#include "engine/buildings/BuildingDestructionAdapter.h"
#include "engine/buildings/BuildingGraphOwnerAdapters.h"
#include "engine/buildings/BuildingLiftPlatformModel.h"
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include <chrono>
#include <cstdio>

using namespace nemi;
using namespace nemi::building;

namespace {
int failed = 0;
constexpr bool kFloat = !std::is_same_v<Real, Fixed>;
constexpr uint64_t kStart = 1469598103934665603ull;
template <class T> void add(uint64_t& h, const T& v) {
    static_assert(std::is_arithmetic_v<T> || std::is_enum_v<T>);
    h = fnv1a64(reinterpret_cast<const uint8_t*>(&v), sizeof v, h);
}
void add(uint64_t& h, const std::string& s) { h = fnv1a64(reinterpret_cast<const uint8_t*>(s.data()), s.size(), h), add(h, uint8_t(255)); }
void add(uint64_t& h, Real v) { add(h, int64_t(std::llround(v.toDouble() * 65536))); }
void add(uint64_t& h, Vec3 v) { add(h, v.x), add(h, v.y), add(h, v.z); }
void add(uint64_t& h, const world::Bounds& b) { add(h, b.min), add(h, b.max); }
void same(const char* what, uint64_t h, uint64_t wanted) {
    std::printf("%s 0x%016llx\n", what, (unsigned long long)h);
    if (h != wanted) std::printf("FAILED %s, expected 0x%016llx\n", what, (unsigned long long)wanted), ++failed;
}
Real eighths(int64_t n) { return Real::fromRatio(n, 8); }
Vec3 spot(Random& r) {
    const auto x = r.below(200), y = r.below(3), z = r.below(200);
    return {eighths(x), eighths(24 * y), eighths(z)};
}

// The world, the game, the house and the body of the walker: they answer by chance and write down what they are asked.
struct Fake {
    Random r;
    uint64_t h = kStart;
    uint32_t now = 1;
    Owner owner{};
    Transform body{};
    BuildingLiftPassenger rider{};
    bool nobody = false;

    bool chance(uint32_t of) { return r.below(of) != 0; }
    Fake& world() { return *this; }
    uint32_t tick() const { return now; }
    bool alive(Entity) const { return true; }
    template <class T> const T* tryGetConst(Entity) const {
        if constexpr (std::is_same_v<T, Owner>) return &owner;
        else if constexpr (std::is_same_v<T, Transform>) return nobody ? nullptr : &body;
        else return &rider;
    }
    template <class... T> void note(const char* what, const T&... of) { add(h, std::string(what)), (add(h, of), ...); }

    enum class Status { Active, Asleep };
    enum class AuthoredTripPhase : uint8_t { Unavailable, Queued, WaitingForCabin, EnterCabin, Ride, ExitCabin };
    struct AgentEntrance {
        Vec3 outside{}, inside{};
        std::string room;
    };
    struct AgentLiftAccess {
        uint32_t feature = 0, fromFloor = 0, toFloor = 0;
        Vec3 approach{}, board{}, exit{};
    };
    uint64_t soil = 5, time = 1;
    bool ready() { return chance(40); }
    Status status(uint64_t) { return chance(40) ? Status::Active : Status::Asleep; }
    bool agentEntrance(uint64_t, const std::string& id, AgentEntrance& out) {
        note("entrance", id);
        out = {spot(r), spot(r), "hall"};
        return chance(30);
    }
    bool canTraverse(uint64_t, const std::string&) { return note("traverse"), r.below(3) != 0; }
    std::optional<Command> made(uint64_t kind) {
        if (!chance(8)) return {};
        Command c;
        c.seq = uint32_t(kind);
        return c;
    }
    std::optional<Command> makeCommand(uint64_t, const std::string&, Entity, uint8_t player, bool open) { return note("door", player, open), made(1); }
    std::optional<Command> makeLiftCommand(uint64_t, uint32_t feature, uint32_t floor, Entity, uint8_t, BuildingLiftCommandKind kind) {
        return note("lift", feature, floor, kind), made(2);
    }
    bool enqueueAgentCommand(Command c) { return note("send", c.seq), true; }
    BuildingNavRoute route(uint64_t, const std::string& from, const std::string& to) {
        note("route", from, to);
        BuildingNavRoute out;
        out.navRevision = soil, out.reachable = chance(6), out.error = out.reachable ? "" : "shut";
        for (uint32_t i = out.reachable ? r.below(12) ? 1 : 0 : 0; i > 0; --i) {
            BuildingNavRouteStep s;
            s.toRoom = r.below(3) ? "kitchen" : to, s.action = BuildingRouteAction(r.below(3));
            if (chance(12)) s.from = spot(r);
            if (chance(12)) s.to = spot(r);
            s.corridor.resize(r.below(60) ? 1 + r.below(5) : 4095);
            for (auto& p : s.corridor) p = spot(r);
            out.steps.push_back(s);
        }
        return out;
    }
    bool agentLiftAccess(uint64_t, const BuildingNavRouteStep&, AgentLiftAccess& out) {
        note("access");
        out = {7, r.below(3), 3 + r.below(3), spot(r), spot(r), spot(r)};
        return chance(20);
    }
    bool agentPath(uint64_t, Vec3 from, Vec3 to, std::vector<Vec3>& out, uint64_t& revision) {
        note("path", from, to), revision = soil;
        if (!chance(12)) return false;
        out.resize(r.below(80) ? r.below(4) : 4097);
        for (auto& p : out) p = spot(r);
        if (!out.empty()) out.back() = to;
        return true;
    }
    uint64_t agentNavRevision(uint64_t) {
        if (!chance(30)) ++soil;
        return note("soil"), chance(40) ? soil : 0;
    }
    bool canBoardLift(uint64_t, uint32_t feature, uint32_t floor) { return note("open", feature, floor), r.below(2) != 0; }

    uint64_t commandEpoch() { return time; }
    bool authoredActorRiding(uint64_t, Entity) { return note("rides"), rider.attached; }
    bool authoredLandingReady(uint64_t, uint32_t floor) { return note("landing", floor), r.below(3) != 0; }
    AuthoredTripPhase authoredTripPhase(uint64_t, Entity) { return note("trip"), r.below(3) ? AuthoredTripPhase::EnterCabin : AuthoredTripPhase(r.below(6)); }
    bool enqueueAuthoredTrip(uint64_t, Entity, uint32_t from, uint32_t to) { return note("ask", from, to), true; }
    std::optional<world::Bounds> authoredActorBounds(uint64_t, Entity) {
        note("bounds");
        if (!chance(12)) return {};
        return world::Bounds{body.pos, body.pos + Vec3{eighths(4), eighths(14), eighths(4)}};
    }
    bool validateAuthoredMotorPassage(uint64_t, uint32_t floor, const world::Bounds& from, const world::Bounds& to, bool boards) {
        return note("passage", floor, from, to, boards), r.below(3) == 0;
    }
    bool boardAuthoredLift(uint64_t, Entity) {
        note("board");
        return rider.attached = r.below(3) != 0;
    }
    bool requestAuthoredLiftDestination(uint64_t, Entity, uint32_t floor) { return note("floor", floor), true; }
    bool exitAuthoredLift(uint64_t, Entity, uint32_t floor, const world::Bounds& from, uint32_t id, uint64_t generation) {
        note("exit", floor, from, id, generation);
        if (r.below(3) == 0) return false;
        rider.attached = false;
        return true;
    }
};
struct Motor {
    std::function<BuildingAgentMoveResult(Fake&, Entity, Vec3, BuildingAgentMoveKind)> move = [](Fake& f, Entity, Vec3 to, BuildingAgentMoveKind kind) {
        f.note("move", to, kind);
        const auto went = f.r.below(12);
        if (went == 0) return BuildingAgentMoveResult::Blocked;
        if (went < 9) f.body.pos = to;
        if (went == 8) f.body.pos.x += Real::fromRatio(int64_t(f.r.below(20)), 2000);
        return went < 7 ? BuildingAgentMoveResult::Reached : BuildingAgentMoveResult::Moving;
    };
    std::function<void(Fake&, Entity)> stop = [](Fake& f, Entity) { f.note("stop"); };
};

uint64_t walkers(int people) {
    uint64_t h = kStart;
    int seen[16] = {};
    const Motor motor;
    for (int i = 0; i < people; ++i) {
        Fake f;
        f.r.reseed(uint64_t(i) + 1);
        f.owner.player = uint8_t(f.r.below(20) ? 3 : 0), f.body.pos = spot(f.r);
        BuildingAgentRoute route;
        route.sceneId = 9, route.goal = "attic", route.entrance = "front", route.feature = 7;
        route.phase = f.r.below(2) ? BuildingAgentPhase::ApproachEntrance : BuildingAgentPhase::Plan;
        if (f.r.below(30) == 0) route.sequence = UINT32_MAX - 1;
        if (f.r.below(30) == 0) f.now = UINT32_MAX - 40;
        for (int step = 0; step < 60; ++step, f.now += 1 + f.r.below(6)) {
            const auto way = f.r.below(6);
            f.rider.attached = way > 1, f.rider.sceneId = way == 2 ? 8 : 9, f.rider.liftFeature = 7;
            advanceBuildingAgent(f, f, Entity{}, route, motor);
            ++seen[int(route.phase)];
            for (const auto& p : route.path) add(f.h, p);
            add(f.h, route.phase), add(f.h, route.waypoint), add(f.h, route.sequence), add(f.h, route.nextRequestTick), add(f.h, route.navRevision);
            add(f.h, route.room), add(f.h, route.nextRoom), add(f.h, route.error), add(f.h, route.fromFloor), add(f.h, route.toFloor);
            add(f.h, route.approach), add(f.h, route.board), add(f.h, route.exit);
        }
        add(h, f.h);
    }
    if (people >= 1000) {
        for (int n : seen) std::printf("%d ", n);
        std::printf("steps in each phase\n");
    }
    return h;
}
uint64_t riders(int people) {
    uint64_t h = kStart;
    int seen[9] = {};
    const Motor motor;
    const auto lease = std::function<std::optional<std::pair<uint32_t, uint64_t>>(Fake&, Entity)>([](Fake& f, Entity) {
        f.note("lease");
        return f.chance(5) ? std::optional(std::pair(uint32_t(4), uint64_t(6))) : std::nullopt;
    });
    for (int i = 0; i < people; ++i) {
        Fake f;
        f.r.reseed(uint64_t(i) + 1);
        f.body.pos = spot(f.r);
        BuildingAuthoredAgentRoute route;
        route.sceneId = 9, route.fromFloor = 1, route.toFloor = 2, route.epoch = f.time, route.navRevision = f.soil;
        route.fromLanding = spot(f.r), route.cabinEntry = spot(f.r), route.toLanding = spot(f.r), route.goal = spot(f.r);
        if (f.r.below(2)) route.cabinEntry.x = route.fromLanding.x + Real::fromRatio(4, 1000);
        route.path = {spot(f.r), route.fromLanding};
        for (int step = 0; step < 80; ++step) {
            if (f.r.below(60) == 0) ++f.time;
            if (f.r.below(200) == 0) f.rider.attached = !f.rider.attached;
            f.nobody = f.r.below(60) == 0;
            advanceAuthoredBuildingAgent(f, f, Entity{}, route, motor, lease);
            ++seen[int(route.phase)];
            for (const auto& p : route.path) add(f.h, p);
            add(f.h, route.phase), add(f.h, route.waypoint), add(f.h, route.navRevision), add(f.h, route.epoch), add(f.h, route.crossing), add(f.h, route.error);
            add(f.h, route.crossingFrom), add(f.h, route.crossingTarget);
        }
        add(h, f.h);
    }
    if (people >= 1000) {
        for (int n : seen) std::printf("%d ", n);
        std::printf("steps in each phase\n");
    }
    return h;
}

uint64_t news(int rounds) {
    Random r(3);
    uint64_t h = kStart;
    int whole = 0;
    BuildingGraphChangeRouter router;
    bool takes[8] = {};
    BuildingGraphChange last[3];
    for (int i = 0; i < rounds; ++i) {
        if (r.below(40) == 0) router.forgetScene(r.below(4));
        const uint32_t which = r.below(8);
        const auto domain = BuildingGraphDomain(1u << which);
        takes[which] = r.below(4) != 0;
        if (r.below(10) == 0) router.unregisterConsumer(domain);
        else router.replaceConsumer(domain, [&, which](const BuildingGraphChange& c) {
            add(h, which), add(h, c.revision);
            if (which == 5 && c.revision % 13 == 0) throw std::runtime_error("no");
            return takes[which];
        });
        const uint32_t scene = r.below(3);
        auto c = last[scene];
        c.sceneId = scene + (r.below(60) ? 1 : 0);
        const uint32_t what = r.below(10);
        if (what < 4) c.revision += r.below(3), c.domains = 1 + r.below(255);
        else if (what == 4) c.domains = r.below(300);
        else if (what == 5) c.open = !c.open;
        else if (what == 6) c.bounds.max.z += eighths(1);
        else if (what == 7 && c.revision) c.revision -= r.below(2);
        try {
            const auto told = router.publish(c);
            add(h, told.complete), add(h, told.deliveredDomains), add(h, told.error), whole += told.complete;
        } catch (const std::exception& e) { add(h, std::string(e.what())); }
        const auto d = router.diagnostics(c.sceneId);
        if (d.lastChange) last[scene] = *d.lastChange, add(h, d.lastChange->revision), add(h, d.lastChange->open);
        for (uint32_t n : {d.registeredDomains, d.requestedDomains, d.pendingDomains, d.acknowledgedDomains, d.missingOwners, d.refusedDomains}) add(h, n);
        add(h, d.attempts), add(h, router.pendingDomains(c.sceneId, c.revision)), add(h, router.pendingDomains(c.sceneId, c.revision + 1));
    }
    std::printf("%d of %d taken\n", whole, rounds);
    return h;
}

uint64_t rooms(int houses) {
    Random r(4);
    uint64_t h = kStart;
    for (int i = 0; i < houses; ++i) {
        BuildingStructureGraph graph;
        graph.rooms.resize(1 + r.below(14));
        for (size_t k = 0; k < graph.rooms.size(); ++k) graph.rooms[k].id = "room" + std::to_string(k * 7 % graph.rooms.size() + (r.below(60) == 0));
        graph.solids.resize(1);
        for (uint32_t k = r.below(30); k > 0 && graph.rooms.size() > 1; --k) {
            BuildingGraphConnection c;
            const auto a = r.below(uint32_t(graph.rooms.size())), b = (a + 1 + r.below(uint32_t(graph.rooms.size()) - 1)) % uint32_t(graph.rooms.size());
            c.id = std::to_string(k), c.from = graph.rooms[a].id, c.to = r.below(300) ? graph.rooms[b].id : "nowhere";
            graph.connections.push_back(c);
        }
        uint32_t shut = 0;
        BuildingRoomGraphCache cache;
        std::string error;
        add(h, cache.initialize(graph, [&](const BuildingGraphConnection& c) { return std::stoul(c.id) % 5 != shut; }, &error)), add(h, error);
        for (int step = 0; step < 4; ++step) {
            shut = r.below(6);
            BuildingGraphChange change;
            change.sceneId = 1, change.revision = uint64_t(step);
            add(h, cache.invalidate(change)), add(h, cache.revision()), add(h, cache.telemetry().dump(0));
            for (int k = 0; k < 6; ++k) add(h, cache.reachable("room" + std::to_string(r.below(14)), "room" + std::to_string(r.below(14))));
        }
    }
    return h;
}

uint64_t ground(int fields) {
    Random r(5);
    uint64_t h = kStart;
    for (int i = 0; i < fields; ++i) {
        world::SpatialWorld spatial(8);
        std::map<uint32_t, world::Bounds> boxes;
        std::set<uint32_t> carries;
        const auto put = [&](int64_t x, int64_t y, int64_t z, int64_t w, int64_t t, int64_t d) {
            const world::Bounds b{{eighths(x), eighths(y), eighths(z)}, {eighths(x + w), eighths(y + t), eighths(z + d)}};
            const auto id = uint32_t(boxes.size() + 1);
            if (spatial.add({id, b})) boxes.emplace(id, b);
            return id;
        };
        for (uint32_t k = 1 + r.below(4); k > 0; --k) carries.insert(put(r.below(30), 24 * r.below(3), r.below(30), 20 + r.below(60), 2, 20 + r.below(60)));
        for (uint32_t k = r.below(12); k > 0; --k) put(r.below(80), r.below(60), r.below(80), 1 + r.below(12), 1 + r.below(12), 1 + r.below(12));
        spatial.add({900, {{eighths(8), eighths(3), eighths(8)}, {eighths(20), eighths(9), eighths(20)}}});
        nav::Config c;
        c.width = 1 + int(r.below(16)), c.depth = 1 + int(r.below(16)), c.maxSpans = 1000 + r.below(1048576), c.tile = int(r.below(1100)), c.cell = eighths(1 + r.below(34));
        c.originX = r.below(50) ? eighths(r.below(9)) : Real::fromInt(100001), c.flat = r.below(50) != 0;
        BuildingAuthoredNavSource source;
        const bool fits = source.initialize(spatial, c, eighths(r.below(90)), boxes, carries);
        add(h, fits);
        for (int z = 0; fits && z < c.depth; ++z)
            for (int x = 0; x < c.width; ++x) {
                std::vector<nav::Span> spans;
                source.spans(x, z, spans);
                for (const auto& s : spans) add(h, s.y), add(h, s.area);
                add(h, source.link(x, z, 0, x + 1, z, 0));
            }
    }
    return h;
}

BuildingStructureGraph shell(Random& r, bool wild) {
    BuildingStructureGraph g;
    const auto solid = [&](BuildingGraphPart part, float x0, float y0, float z0, float x1, float y1, float z1) {
        BuildingGraphSolid s;
        s.part = part, s.x0 = x0, s.y0 = y0, s.z0 = z0, s.x1 = x1, s.y1 = y1, s.z1 = z1;
        g.solids.push_back(s);
    };
    const float w = 3.f + float(r.below(900)) * .01f, d = 3.f + float(r.below(900)) * .01f;
    for (uint32_t floor = 0; floor < 1 + r.below(3); ++floor) {
        const float y = float(floor) * 3.f;
        solid(BuildingGraphPart::Floor, 0, y, 0, w, y + .2f, d);
        for (float z : {0.f, d - .3f}) solid(BuildingGraphPart::Wall, 0, y + .2f, z, w, y + 3.f, z + .3f);
        solid(BuildingGraphPart::Wall, 0, y + .2f, .3f, .3f, y + 3.f, d - .3f);
        solid(BuildingGraphPart::WindowPane, w * .3f, y + 1.f, .3f + .06f, w * .5f, y + 2.f, .3f + .1f);
        if (r.below(2)) solid(BuildingGraphPart::Partition, w * .5f, y + .2f, .3f, w * .5f + .1f, y + 2.9f, d - .3f);
        if (r.below(2)) solid(BuildingGraphPart::Trim, w * .2f, y + 2.1f, d, w * .4f, y + 2.3f, d + .08f);
    }
    if (r.below(2)) solid(BuildingGraphPart::Roof, 0, g.solids[0].y1 + 2.8f, 0, w, g.solids[0].y1 + 3.f, d);
    if (wild) solid(BuildingGraphPart(r.below(17)), float(r.below(40)), float(r.below(9)), 0, 40.f, 9.f, float(r.below(3)));
    return g;
}
uint64_t broken(int houses) {
    Random r(6);
    uint64_t h = kStart;
    int fine = 0;
    for (int i = 0; i < houses; ++i) {
        const auto graph = shell(r, r.below(6) == 0);
        std::string error;
        auto state = beginBuildingDestruction(graph, &error, r.below(4) ? BuildingSupportMode::LoadBearing : BuildingSupportMode::DamageOnly);
        add(h, error), add(h, bool(state));
        if (!state) continue;
        ++fine, add(h, state->fingerprint);
        for (const auto& [id, p] : state->structure.pieces) add(h, id), add(h, p.box), add(h, p.health), add(h, p.armor), add(h, p.anchored), add(h, p.fractureX), add(h, p.fractureY), add(h, p.fractureZ), add(h, p.fractureThreshold);
        for (int step = 0; step < 6; ++step) {
            lib::mechanics::StructureDamage hit;
            hit.center = spot(r) * eighths(4), hit.radius = eighths(8 + r.below(30)), hit.amount = 20 + r.below(200);
            const auto frame = stageBuildingDestruction(*state, uint32_t(step + 1), Real::fromRatio(1, 30), std::span(&hit, 1));
            add(h, bool(frame));
            if (!frame) continue;
            for (const auto& p : frame->removed) add(h, p.id);
            for (const auto& p : frame->added) add(h, p.id), add(h, p.box), add(h, p.source.sourceId);
            add(h, frame->debris.size()), add(h, commitBuildingDestruction(*state, *frame));
            for (int64_t id : buildingSupportedPieces(state->structure, state->sources)) add(h, id);
        }
    }
    std::printf("%d of %d houses stand\n", fine, houses);
    return h;
}

uint64_t cabins(int many) {
    Random r(7);
    uint64_t h = kStart;
    BuildingStyle style;
    style.materials.resize(2), style.materials[0].id = "wood", style.materials[1].id = "steel", style.shell = 0, style.structure.plate = 1;
    for (int i = 0; i < many; ++i) {
        BuildingLiftPlatformPose pose;
        pose.x0 = float(r.below(100)) * .1f, pose.x1 = pose.x0 + .05f + float(r.below(400)) * .01f, pose.z0 = 0, pose.z1 = .3f + float(r.below(300)) * .01f;
        pose.thickness = .06f + float(r.below(30)) * .01f;
        try {
            const auto model = building::detail::makeLiftMesh(pose, style, "lift", r.below(2) ? 2.15f + float(r.below(16)) * .01f : 0.f);
            for (const auto& v : model->vertices) for (float n : {v.pos.x, v.pos.y, v.pos.z, v.nrm.x, v.nrm.y, v.nrm.z}) add(h, n);
            for (uint32_t k : model->indices) add(h, k);
        } catch (const std::exception& e) { add(h, std::string(e.what())); }
    }
    // models with a coarser one
    for (int i = 0; i < many; ++i) {
        StyledStructure house;
        house.mesh.materials = style.materials;
        const auto fill = [&](auto& mesh, uint32_t triangles) {
            mesh.vertices.resize(3 + r.below(20));
            for (int part = 0; part < 2; ++part) {
                mesh.parts.push_back({part, {}});
                for (uint32_t k = 0; k < 3 * triangles; ++k) mesh.parts.back().indices.push_back(r.below(uint32_t(mesh.vertices.size()) + (r.below(200) == 0)));
            }
        };
        fill(house.mesh, 4 + r.below(5));
        house.visualLods.resize(1), house.visualLods[0].maxPixels = 40, house.visualLods[0].mesh.materials = style.materials;
        fill(house.visualLods[0].mesh, 1 + r.below(4));
        try {
            const auto model = runtimeBuildingModel(house);
            for (uint32_t k : model->indices) add(h, k);
            for (const auto& mesh : model->meshes) for (const auto& p : mesh.primitives) add(h, p.firstIndex), add(h, p.indexCount), add(h, p.firstVertex);
        } catch (const std::exception& e) { add(h, std::string(e.what())); }
    }
    return h;
}

template <class F> void timed(const char* what, int n, F f) {
    f();
    const auto from = std::chrono::steady_clock::now();
    for (int i = 0; i < n; ++i) f();
    std::printf("%s %.3f us\n", what, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count() / n);
}
void times() {
    timed("60 steps of 100 people", 20, [] { walkers(100); });
    timed("80 steps of 100 riders", 20, [] { riders(100); });
    Random r(1);
    const auto graph = shell(r, false);
    timed("a house to break", 2000, [&] { beginBuildingDestruction(graph); });
    BuildingGraphChangeRouter router;
    for (uint32_t i = 0; i < 8; ++i) router.registerConsumer(BuildingGraphDomain(1u << i), [](const BuildingGraphChange&) { return true; });
    BuildingGraphChange c;
    c.sceneId = 1;
    timed("news", 100000, [&] { ++c.revision, router.publish(c); });
}
} // namespace

int main(int n, char**) {
    same("walkers", walkers(3000), 0xce459292b1a7382dull);
    same("riders", riders(3000), kFloat ? 0x7173ffb3ad8cd601ull : 0xf3d3e87ad3fd9aeeull);
    same("news", news(40000), 0xcb15e96a547b04a5ull);
    same("rooms", rooms(2000), 0x6980fc15194a744aull);
    same("ground", ground(500), 0xc32d05c85adb5037ull);
    same("broken", broken(300), kFloat ? 0x21952c0bc6bf38e9ull : 0xc1b586e5d50eca9cull);
    same("cabins", cabins(400), 0xb3cc1db15d3cf87eull);
    if (n > 1) times();
    return failed;
}
