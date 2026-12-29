// Doors, gates and lifts of houses that move in the world, who may open them, those who ride, and the ground that they take away
// (engine/fledge/house_doors.fdg, house_orders.fdg behind engine/buildings). The digests are those of the C++ before. Prints times with an argument.
#include "engine/buildings/BuildingActorLifecycleTick.h"
#include "engine/buildings/BuildingApertureFixedTick.h"
#include "engine/buildings/BuildingDoorRules.h"
#include "engine/buildings/BuildingDualLeafGameSession.h"
#include "engine/buildings/BuildingDynamicNavSource.h"
#include "engine/buildings/BuildingLiftGameSession.h"
#include "engine/core/HashPrimitives.h"
#include "house_fixture.h"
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
void add(uint64_t& h, const world::SpatialWorld& w) {
    for (const auto& [id, c] : w.colliders()) add(h, id), add(h, c.bounds);
}
void add(uint64_t& h, const std::vector<BuildingAperturePose>& poses) {
    for (const auto& p : poses) add(h, p.socketId), add(h, p.open), add(h, p.moving), add(h, p.physicalPermille), add(h, p.revision);
}
void same(const char* what, uint64_t h, uint64_t wanted) {
    std::printf("%s 0x%016llx\n", what, (unsigned long long)h);
    if (h != wanted) std::printf("FAILED %s, expected 0x%016llx\n", what, (unsigned long long)wanted), ++failed;
}
const uint32_t kNews = buildingGraphBit(BuildingGraphDomain::Navigation) | buildingGraphBit(BuildingGraphDomain::Spatial);

// Everybody who wants to open doors, and those who have to hear of it.
struct Town {
    Random r;
    uint64_t h = kStart;
    World ecs;
    std::vector<Entity> people;
    BuildingGraphChangeRouter router;
    explicit Town(uint64_t seed) : r(seed) {
        for (int i = 0; i < 4; ++i) people.push_back(ecs.create());
        for (const auto domain : {BuildingGraphDomain::Navigation, BuildingGraphDomain::Spatial})
            router.registerConsumer(domain, [this](const BuildingGraphChange& c) {
                add(h, c.revision), add(h, c.featureIndex), add(h, c.kind), add(h, c.domains), add(h, c.bounds), add(h, c.open);
                return r.below(12) != 0;
            });
    }
    bool chance(uint32_t of) { return r.below(of) != 0; }
    Entity somebody() { return chance(60) ? people[r.below(4)] : Entity{}; }
    void change() {
        if (chance(60)) return;
        const uint32_t i = r.below(4);
        ecs.destroy(people[i]), people[i] = ecs.create();
    }
    BuildingApertureCommand command(uint64_t scene, const std::vector<BuildingAperturePose>& poses, uint64_t& number) {
        BuildingApertureCommand c;
        c.sceneId = chance(40) ? scene : 9, c.actor = somebody(), c.sequence = chance(8) ? ++number : r.below(uint32_t(number) + 2);
        c.socketId = chance(20) && !poses.empty() ? poses[r.below(uint32_t(poses.size()))].socketId : chance(3) ? "nowhere" : "";
        c.open = r.below(2), c.graphDomains = chance(30) ? kNews : r.below(3) ? 0x40000000u : 0;
        c.authenticatedPlayer = uint8_t(r.below(4)), c.toggle = r.below(3) == 0, c.stepPermille = uint16_t(chance(3) ? 0 : r.below(280));
        return c;
    }
    // Somebody else changes a box that is not its own.
    void spoil(world::SpatialWorld& w, uint32_t first, uint32_t many) {
        if (chance(90) || !many) return;
        const uint32_t id = first + r.below(many);
        if (r.below(2)) w.remove(id);
        else w.add({id, {{0_fx, 0_fx, 0_fx}, {1_fx, 1_fx, 1_fx}}});
    }
};

RuntimeBuildingResult houseWith(Random& r, bool windows) {
    auto made = house(r);
    for (auto& s : made.structureGraph.sockets) {
        if (!windows && s.kind == BuildingFeatureKind::Window) s.kind = BuildingFeatureKind::PersonnelDoor;
        s.open = std::min(s.open, 1.f), s.width = std::max(s.width, .7f), s.height = std::max(s.height, .7f);
    }
    return made;
}

uint64_t slabs(int runs) {
    Town t(5);
    int moved = 0, done = 0;
    for (int run = 0; run < runs; ++run) {
        const auto made = houseWith(t.r, t.r.below(12) == 0);
        const Vec3 origin = place(t.r);
        const uint32_t yaw = t.r.below(4);
        std::vector<BuildingAperturePose> poses;
        std::string error = "kept";
        buildingAuthoredAperturePoses(made, origin, yaw, poses, &error);
        std::map<std::string, uint32_t> ids;
        for (const auto& p : poses) ids[p.socketId] = t.chance(60) ? 100 + uint32_t(ids.size()) : 100;
        world::SpatialWorld spatial;
        if (!t.chance(20)) spatial.add({102, {{0_fx, 0_fx, 0_fx}, {1_fx, 1_fx, 1_fx}}});
        BuildingApertureOwner owner;
        const bool there = owner.attach(made, spatial, 7, origin, yaw, ids, [&](const world::Bounds& b) { return add(t.h, b), !t.chance(14); }, &error);
        add(t.h, there), add(t.h, error), add(t.h, spatial);
        BuildingApertureFixedTickOwner tick;
        tick.attach(7, [&](Entity e, const std::string& id, bool open) { return add(t.h, e.packed()), add(t.h, id), add(t.h, open), t.chance(20); },
            [&](Entity, const world::Bounds& b) { return add(t.h, b), t.chance(20); });
        const bool stepped = t.chance(3);
        tick.setSteppedMotion(stepped, uint16_t(t.r.below(300)));
        uint64_t number = 1;
        for (uint64_t now = 1; now < 40; ++now) {
            for (uint32_t i = t.r.below(4); i > 0; --i) add(t.h, tick.enqueue(t.ecs, t.command(7, poses, number), &error)), add(t.h, error);
            t.change(), t.spoil(spatial, 100, uint32_t(ids.size()));
            const auto frame = tick.advance(t.ecs, owner, spatial, t.router, t.chance(30) ? now : 1);
            add(t.h, frame.revision), add(t.h, frame.complete), add(t.h, frame.error), add(t.h, frame.committedPoses);
            for (const auto& c : frame.commands)
                add(t.h, c.actor.packed()), add(t.h, c.sequence), add(t.h, c.accepted), add(t.h, c.physicsCommitted), add(t.h, c.graphAccepted), add(t.h, c.reason);
            add(t.h, owner.poses()), add(t.h, spatial), add(t.h, owner.faulted()), add(t.h, owner.motionActive());
            for (const auto& [id, b] : owner.closedColliderBounds()) add(t.h, id), add(t.h, b);
            moved += owner.motionActive(), done += frame.complete;
        }
        owner.detach(spatial), t.router.forgetScene(7);
        add(t.h, spatial);
    }
    std::printf("%d steps of slabs, %d full ticks\n", moved, done);
    return t.h;
}

uint64_t leaves(int runs, uint64_t& ground) {
    Town t(6);
    const BuildingStyle look = style();
    int moved = 0, done = 0, links = 0;
    ground = kStart;
    for (int run = 0; run < runs; ++run) {
        const auto made = houseWith(t.r, true);
        const float wide = made.building.constructionSize.width, deep = made.building.constructionSize.depth;
        const Vec3 origin = place(t.r);
        const uint32_t yaw = t.r.below(4);
        std::vector<BuildingAperturePose> poses;
        std::string error = "kept";
        buildingAuthoredAperturePoses(made, origin, yaw, poses, &error);
        if (poses.empty()) continue;
        std::map<std::string, BuildingDualLeafIds> ids;
        std::map<std::string, uint16_t> saved;
        for (auto& p : poses) {
            const uint32_t id = 100 + 2 * uint32_t(ids.size());
            ids[p.socketId] = {id, t.chance(80) ? id + 1 : t.r.below(3) ? 101u : 0u};
            if (t.chance(80)) saved[p.socketId] = uint16_t(t.chance(80) ? t.r.below(1001) : 1001);
            if (!t.chance(80)) p.physicalPermille = 1200;
            if (!t.chance(80)) p.bounds.max.x = p.bounds.min.x;
        }
        if (!t.chance(40)) ids.erase(ids.begin());
        world::SpatialWorld spatial;
        if (!t.chance(20)) spatial.add({102, {{0_fx, 0_fx, 0_fx}, {1_fx, 1_fx, 1_fx}}});
        BuildingDualLeafOwner owner;
        const auto probe = [&](const world::Bounds& a, const world::Bounds& b, uint32_t one, uint32_t two) {
            return add(t.h, a), add(t.h, b), add(t.h, one), add(t.h, two), !t.chance(14);
        };
        const bool there = t.r.below(2) ? owner.attach(poses, ids, spatial, 7, probe, &error) : owner.attachRestored(poses, ids, saved, 5, spatial, 7, probe, &error);
        add(t.h, there), add(t.h, error), add(t.h, spatial);
        if (!there) continue;
        // Movements that go on after loading.
        std::vector<BuildingLeafMotionCheckpoint> motion;
        add(t.h, owner.captureMotionCheckpoint(motion));
        for (auto& m : motion) {
            m.moving = t.r.below(motion.size() + 1) == 0, m.targetOpen = t.r.below(2), m.domains = t.chance(20) ? kNews : t.r.below(2) * 0x40000000u;
            if (!t.chance(20)) m.poseRevision = t.r.below(2) ? 900 : uint64_t(-1);
            if (!t.chance(40)) m.socketId = motion[0].socketId;
        }
        if (t.r.below(3) == 0) add(t.h, owner.restoreMotionCheckpoint(motion)), add(t.h, owner.poses());
        BuildingDualLeafGameSession session;
        add(t.h, session.attach(7, owner, look, [&](Entity e, const std::string& id, bool open) { return add(t.h, e.packed()), add(t.h, id), add(t.h, open), t.chance(20); },
            [&](Entity, const world::Bounds& b) { return add(t.h, b), t.chance(20); }, &error)), add(t.h, error);
        if (t.r.below(2)) session.setQueuedActorGuard([&](const World&, uint8_t player, Entity) { return player != 3 || t.r.below(2) != 0; });
        BuildingNavSource base;
        BuildingNavSourceOptions options;
        const bool walks = run % 6 == 0 && base.initialize(made.structureGraph, wide, deep, origin, yaw, options);
        BuildingDynamicNavSource source(base);
        uint64_t number = 1;
        for (uint64_t now = 1; now < 40; ++now) {
            for (uint32_t i = t.r.below(4); i > 0; --i) add(t.h, session.enqueue(t.ecs, t.command(7, poses, number), &error)), add(t.h, error);
            t.change(), t.spoil(spatial, 100, uint32_t(2 * ids.size()));
            const auto frame = session.fixedTick(t.ecs, owner, spatial, t.router, t.chance(30) ? now : 1, uint16_t(t.chance(30) ? 20 + t.r.below(230) : t.r.below(2) * 300));
            add(t.h, frame.revision), add(t.h, frame.graphAcknowledged), add(t.h, frame.moving), add(t.h, frame.fullyOpen), add(t.h, frame.error);
            for (const auto& c : frame.commands) add(t.h, c.actor.packed()), add(t.h, c.sequence), add(t.h, c.accepted), add(t.h, c.error);
            add(t.h, owner.poses()), add(t.h, spatial), add(t.h, owner.faulted()), add(t.h, session.activeStep());
            moved += owner.moving(), done += frame.graphAcknowledged;
            BuildingDualLeafSessionCheckpoint all;
            if (t.r.below(10) == 0 && session.captureCheckpoint(all)) add(t.h, uint32_t(all.queue.size())), add(t.h, session.restoreCheckpoint(all, owner));
            if (!walks || now % 9) continue;
            add(ground, source.synchronize(owner, spatial, &error)), add(ground, error), add(ground, uint32_t(source.blockerCount()));
            const auto& c = source.config();
            for (int32_t z = 0; z < c.depth; ++z)
                for (int32_t x = 0; x < c.width; ++x) {
                    std::vector<nav::Span> here;
                    source.spans(x, z, here);
                    for (const auto& s : here) add(ground, s.y);
                    for (uint32_t i = 0; i < here.size() + 1; ++i)
                        for (uint32_t j = 0; j < 3; ++j) {
                            const bool right = source.link(x, z, i, x + 1, z, j), down = source.link(x, z, i, x, z + 1, j);
                            add(ground, right), add(ground, down), links += right + down;
                        }
                }
        }
        session.detach(), owner.detach(spatial), t.router.forgetScene(7);
        add(t.h, spatial);
    }
    std::printf("%d steps of leaves, %d told, %d links\n", moved, done, links);
    return t.h;
}

void add(uint64_t& h, const BuildingSceneUpdate& u) {
    add(h, u.published), add(h, u.navDirty), add(h, u.error), add(h, uint32_t(u.tick.events.size()));
    for (const auto& list : {u.tick.platformMovements, u.publishedPlatforms})
        for (const auto& m : list) add(h, m.featureIndex), add(h, m.oldYmm), add(h, m.newYmm), add(h, m.revision);
    for (const auto& list : {u.tick.riderMovements, u.publishedRiders})
        for (const auto& m : list) add(h, m.actorId), add(h, m.liftFeature), add(h, m.fromYmm), add(h, m.toYmm), add(h, m.revision);
}

// A lift of a generated house with doors at its landings, a body on its floor, and a client that hears of it.
uint64_t lifts(int runs) {
    Random r(8);
    uint64_t h = kStart;
    int rode = 0, ticks = 0;
    const auto chance = [&](uint32_t of) { return r.below(of) != 0; };
    for (int run = 0; run < runs; ++run) {
        const auto made = house(r);
        const float wide = made.building.constructionSize.width, deep = made.building.constructionSize.depth;
        const Vec3 origin = place(r);
        const uint32_t yaw = r.below(4);
        World ecs;
        const Entity one = ecs.create(), other = ecs.create();
        for (const Entity e : {one, other}) ecs.add<Transform>(e, Transform{});
        world::SpatialWorld spatial;
        nav::Mesh mesh;
        std::string error = "kept";
        BuildingLiftGameSession<Transform> session;
        add(h, session.attach(made, spatial, &mesh, {{5, 40}}, 3, origin, yaw, [&](Entity) { return chance(30); }, &error)), add(h, error);
        if (!session.attached()) continue;
        const std::map<BuildingLiftDoorKey, BuildingLiftDoorIds> doors{{{5, 0}, {41, 42}}, {{5, 1}, {43, 44}}};
        if (!chance(20)) spatial.add({43, {{0_fx, 0_fx, 0_fx}, {1_fx, 1_fx, 1_fx}}});
        add(h, session.attachDoors(spatial, &mesh, doors, [&](uint32_t f, uint32_t floor) { return add(h, f), add(h, floor), !chance(9); }, &error)), add(h, error);
        BuildingLiftReplica client;
        auto far = session.scene().host().lifts();
        std::optional<BuildingLiftStateFrame> old;
        for (uint64_t now = 1; now < 60; ++now) {
            for (const Entity e : {one, other}) {
                auto& body = ecs.get<Transform>(e);
                const auto& lift = session.scene().host().lifts().at(5);
                const auto pose = lift.platformPose();
                const bool rides = session.scene().host().isRider(e.packed(), 5);
                if (!rides || r.below(6) == 0) {
                    const bool out = r.below(2) != 0;
                    const float x = pose.x0 + (pose.x1 - pose.x0) * float(r.below(1001)) / 1000.f, z = out ? pose.z0 - .8f : pose.z0 + (pose.z1 - pose.z0) * float(r.below(1001)) / 1000.f;
                    const Vec3 feet = buildingLocalToWorld(x, 0, z, wide, deep, origin, yaw);
                    const Vec3 to{feet.x, origin.y + Real::fromRatio(pose.yMm + int64_t(std::llround(double(pose.thickness) * 1000.)) + int64_t(r.below(500)) - 250, 1000), feet.z};
                    if (!rides || lift.snapshot().doorsOpen()) body.pos = to;
                }
                switch (r.below(8)) {
                case 0: add(h, session.call(ecs, e, 5, r.below(3))); break;
                case 1: case 2: add(h, session.board(ecs, e, 5, &error)), add(h, error); break;
                case 3: add(h, session.requestDestination(ecs, e, 5, r.below(3))); break;
                case 4: add(h, session.exit(ecs, e, 5, lift.snapshot().currentFloor)); break;
                case 5: if (r.below(4) == 0) add(h, session.releaseAtLanding(ecs, e, 5)); break;
                default: break;
                }
                rode += session.scene().host().isRider(e.packed(), 5);
            }
            if (!chance(200)) spatial.remove(40 + r.below(5));
            const auto tick = session.advance(ecs, spatial, &mesh, chance(60) ? 50 + r.below(950) : r.below(2) * 1200, chance(30) ? now : 1);
            add(h, tick.complete), add(h, tick.error), add(h, tick.scene), add(h, spatial), add(h, ecs.get<Transform>(one).pos), add(h, ecs.get<Transform>(other).pos);
            for (const auto& p : session.scene().doors().poses()) add(h, p.opened), add(h, p.revision);
            ticks += tick.complete;
            if (!tick.frame) continue;
            auto sent = *tick.frame;
            if (!chance(8)) sent.serverTick -= r.below(3);
            if (!chance(12)) sent.lifts[0].revision -= sent.lifts[0].revision > 2 ? 2 : 0;
            if (old && !chance(12)) sent = *old;
            old = *tick.frame;
            add(h, client.acceptServerFrame(sent, chance(40) ? 3 : 4, &error)), add(h, error);
            add(h, client.applyToClient(far, &error)), add(h, error), add(h, far.at(5).snapshot().platformYmm);
        }
        session.detach(spatial, &mesh);
        add(h, spatial);
    }
    std::printf("%d ticks with lifts, %d on board\n", ticks, rode);
    return h;
}

// The lift that somebody made, with bodies that ride and things in its way.
uint64_t made(int runs) {
    const Json doc = Json::parse(kLift);
    const auto ids = BuildingLiftAuthoredCollision::planIds(doc, 17, 100, 200);
    if (!ids) return 1;
    Random r(12);
    uint64_t h = kStart;
    int good = 0, rode = 0;
    const auto mm = [](int64_t v) { return Real::fromRatio(v, 1000); };
    for (int run = 0; run < runs; ++run) {
        world::SpatialWorld spatial;
        BuildingCirculationScene scene;
        std::string error = "kept";
        int wrong = 0;
        if (!scene.attachAuthored(spatial, nullptr, doc, 17, *ids, [&](uint32_t f, uint32_t floor) { return add(h, f), add(h, floor), r.below(9) == 0; }, &error)) return 2;
        World ecs;
        std::map<uint64_t, uint32_t> bodies;
        std::vector<Entity> people;
        for (uint32_t i = 0, n = r.below(4); i < n; ++i) {
            const Entity e = ecs.create();
            const int64_t x = 900 + 300 * int64_t(i), z = -1300 - int64_t(r.below(300));
            if (spatial.add({50 + i, {{mm(x - 140), mm(1000), mm(z - 140)}, {mm(x + 140), mm(2700), mm(z + 140)}}})) bodies[e.packed()] = 50 + i, people.push_back(e);
        }
        const auto stage = [&](const world::SpatialWorld& w, const std::map<uint64_t, uint32_t>& riders, int64_t delta, std::vector<world::BoxUpdate>& out) {
            for (const auto& [actor, feature] : riders) {
                (void)feature;
                const uint32_t id = bodies.at(actor);
                auto b = w.colliders().at(id).bounds;
                const Real up = mm(delta + (wrong == 1 ? 1 : 0));
                b.min.y += up, b.max.y += up;
                if (wrong == 2) b.min.x += mm(1), b.max.x += mm(1);
                if (wrong == 3) continue;
                out.push_back({id, w.colliderGeneration(id), b, wrong == 4 ? 77 : authoredPassengerRigidGroup(Entity::fromPacked(actor))});
            }
            return wrong != 5;
        };
        const auto committed = [&](const world::SpatialWorld&, const std::vector<world::BoxUpdate>& list) { add(h, uint32_t(list.size())); };
        if (r.below(8)) add(h, scene.configureAuthoredPassengerPhysics(stage, committed));
        if (r.below(8)) add(h, scene.enableAuthoredPassengers());
        std::map<uint64_t, uint32_t> riders;
        for (const Entity e : people) {
            riders[e.packed()] = r.below(20) ? 17 : 18;
            wrong = r.below(6) ? 0 : int(r.below(6));
            const bool fits = scene.validateAuthoredPassengerInventory(riders);
            add(h, fits), wrong = 0;
            if (fits && scene.host().boardRider(e.packed(), 17, 0)) ++rode;
            else riders.erase(e.packed());
        }
        BuildingCirculationCheckpoint saved;
        if (r.below(4) == 0 && scene.host().captureCheckpoint(saved)) {
            scene.detach(spatial, nullptr);
            wrong = r.below(4) ? 0 : int(r.below(6));
            const bool again = scene.attachAuthored(spatial, nullptr, doc, 17, *ids, [&](uint32_t, uint32_t) { return r.below(9) == 0; }, &error, &saved, stage, committed);
            add(h, again), add(h, error), wrong = 0;
            if (!again) continue;
        }
        add(h, riders.empty() ? scene.callAuthored(1) : scene.requestAuthoredDestination(17, 1));
        if (r.below(3) == 0) {
            const int64_t y = 1000 + int64_t(r.below(4500)), z = int64_t(r.below(2600)) - 2300;
            spatial.add({2, {{mm(700), mm(y), mm(z)}, {mm(1700), mm(y + 200), mm(z + 200)}}});
        }
        for (int step = 0; step < 30; ++step) {
            if (r.below(12) == 0) spatial.remove(2);
            wrong = r.below(150) ? 0 : int(r.below(6));
            const auto u = scene.update(spatial, nullptr, 20 + r.below(980));
            add(h, u), add(h, spatial), good += u.published;
            const auto& lift = scene.host().lifts().at(17);
            add(h, lift.snapshot().phase), add(h, lift.snapshot().phaseElapsedMs), add(h, lift.snapshot().platformYmm);
            if (lift.readyAt(1) || lift.readyAt(0)) add(h, riders.empty() ? scene.callAuthored(r.below(2)) : scene.requestAuthoredDestination(17, r.below(2)));
        }
    }
    std::printf("%d good ticks of made lifts, %d on board\n", good, rode);
    return h;
}

uint64_t retired(int runs) {
    Random r(14);
    uint64_t h = kStart;
    int gone = 0, waits = 0;
    for (int run = 0; run < runs; ++run) {
        const auto made = house(r);
        World ecs;
        world::SpatialWorld spatial;
        BuildingCirculationEcsScene<Transform> scene;
        std::string error = "kept";
        const uint64_t id = 3 + r.below(2);
        if (!scene.attach(ecs, spatial, nullptr, made, {{5, 40}}, id, {}, 0, &error)) continue;
        BuildingActorLifecycleTickOwner<Transform> owner;
        std::vector<Entity> people;
        for (int i = 0; i < 6; ++i) {
            const Entity e = ecs.create();
            ecs.add<Transform>(e, Transform{}), people.push_back(e);
            if (r.below(3)) continue;
            // They ride, or are only marked so.
            const bool known = r.below(5) != 0 && const_cast<BuildingCirculationHost&>(scene.scene().host()).boardRider(e.packed(), 5, 0);
            ecs.add<BuildingLiftPassenger>(e, BuildingLiftPassenger{r.below(8) ? id : 9, 5, 1, known || r.below(3) != 0});
        }
        for (int step = 0; step < 6; ++step) {
            const Entity e = people[r.below(6)];
            add(h, owner.requestRetirement(ecs, scene, e, BuildingActorRetirementReason::Destroyed, &error)), add(h, error);
            if (r.below(30) == 0) ecs.destroy(people[r.below(6)]);
            if (auto* p = r.below(12) ? nullptr : ecs.tryGet<BuildingLiftPassenger>(e)) p->sceneId = 8;
            if (r.below(5) == 0) const_cast<BuildingCirculationHost&>(scene.scene().host()).callLift(5, 1);
            const auto t = owner.advanceFixedTick(ecs, scene, spatial, nullptr, 200);
            add(h, t.complete), add(h, t.retirement.complete), add(h, t.retirement.error), add(h, uint32_t(owner.pendingCount()));
            for (const auto* list : {&t.retirement.queuedForDestruction, &t.retirement.awaitingLanding, &t.retirement.stale})
                for (const Entity x : *list) add(h, x.packed());
            gone += int(t.retirement.queuedForDestruction.size()), waits += int(t.retirement.awaitingLanding.size());
            ecs.flush();
        }
        scene.detach(spatial, nullptr);
    }
    std::printf("%d left, %d wait\n", gone, waits);
    return h;
}

uint64_t reaches(int runs) {
    Random r(15);
    uint64_t h = kStart;
    for (int run = 0; run < runs; ++run) {
        std::vector<world::Bounds> list(1 + r.below(5));
        for (auto& b : list) b.min = place(r), b.max = b.min + Vec3{Real::fromRatio(1 + r.below(4000), 1000), Real::fromRatio(1 + r.below(4000), 1000), Real::fromRatio(1 + r.below(4000), 1000)};
        const world::Bounds more{place(r), place(r)};
        add(h, rules::openingsReach(list, r.below(2) ? &more : nullptr));
    }
    return h;
}
} // namespace

int main(int argc, char** argv) {
    same("slabs", slabs(150), kFloat ? 0x6f4ac756883ec8eb : 0x98a232d1499c7e38);
    uint64_t ground = 0;
    const uint64_t two = leaves(150, ground);
    same("leaves", two, kFloat ? 0x6b02aeaec13bacc0 : 0x5a021a5b568017b3), same("ground", ground, kFloat ? 0xa31357158088f081 : 0x9764f885499a9c69);
    same("lifts", lifts(100), kFloat ? 0x99f30507653a5b86 : 0x500dac5fe017c9e8);
    same("made", made(150), kFloat ? 0x30c5fc4f214a9b9a : 0xd0c6caf2e802369c);
    same("retired", retired(200), 0x835fe60c9349710a);
    same("reaches", reaches(500), kFloat ? 0xc94c40018b4798e7 : 0x30066e44e4d02520);
    if (argc > 1) {
        using Clock = std::chrono::steady_clock;
        const auto time = [](const char* what, auto run) {
            const auto from = Clock::now();
            run();
            std::printf("%-20s %8.1f ms\n", what, std::chrono::duration<double, std::milli>(Clock::now() - from).count());
        };
        uint64_t g = 0;
        time("slabs", [] { slabs(600); }), time("leaves and ground", [&] { leaves(600, g); }), time("lifts", [] { lifts(400); }), time("made lifts", [] { made(400); });
        time("retired", [] { retired(1000); });
    }
    return failed != 0;
}
