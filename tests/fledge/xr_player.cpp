// A player in a headset (engine/xr): the commands of the tick are the same to the bit as in the old C++, the poses of the frame nearly.
#include "engine/platform/InputFlow.h"
#include "engine/xr/XrGrab.h"
#include "engine/xr/XrTeleport.h"
#include "engine/xr/XrWorldUi.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>

using namespace nemi;
namespace ei = lib::gameplay::inputflow;

namespace {

uint64_t seed = 7;
uint32_t R(uint32_t n) {
    seed = seed * 6364136223846793005ull + 1442695040888963407ull;
    return uint32_t(seed >> 33) % n;
}
float F(float size) { return (float(R(20001)) - 10000.0f) * 0.0001f * size; }
Real N(int size) { return Real::fromRatio(int64_t(R(uint32_t(2 * size * 1024 + 1))) - size * 1024, 1024); }
Vec3 V(int size) {
    Vec3 v;
    v.x = N(size);
    v.y = N(size);
    v.z = N(size);
    return v;
}

uint64_t digest = 1469598103934665603ull;
void add(uint64_t v) { digest = (digest ^ v) * 1099511628211ull; }
void add(Real v) { add(uint64_t(std::llround(v.toDouble() * 65536.0))); }
void add(const Vec3& v) { add(v.x); add(v.y); add(v.z); }

struct Sum {
    const char* name;
    double wanted;
    double value = 0;
    int count = 0;
    void add(float v) { value += double(v) * (1 + count++ % 7); }
    void add(const ei::XrVec3& v) { add(v.x); add(v.y); add(v.z); }
    void add(const ei::XrPose& p) {
        add(p.position);
        for (float f : {p.orientation.x, p.orientation.y, p.orientation.z, p.orientation.w}) add(f);
        add(p.valid ? 1.0f : 0.0f);
    }
    bool good() const {
        const bool same = std::abs(value - wanted) <= std::abs(wanted) * 1e-4 + 0.05;
        std::printf("%s %.6f of %d numbers%s\n", name, value, count, same ? "" : " WRONG");
        return same;
    }
};

ei::XrPose turnedPose(ei::XrVec3 p, float yaw, float pitch) {
    const float a = std::sin(yaw * 0.5f), b = std::cos(yaw * 0.5f), c = std::sin(pitch * 0.5f), d = std::cos(pitch * 0.5f);
    return {p, {b * c, a * d, -a * c, b * d}, true};
}

void ticks() {
    World world;
    std::vector<Entity> rigs, things;
    for (int i = 0; i < 6; ++i) {
        const Entity e = world.create();
        world.add<Transform>(e).pos = V(3);
        auto& r = world.add<xr::XrRig>(e);
        r.turnMode = xr::XrTurnMode(i % 3);
        r.moveSpeed = Real::fromRatio(1 + i, 2);
        if (i) world.add<xr::XrTeleporter>(e).maxDistance = Real::fromInt(4 + i);
        rigs.push_back(e);
    }
    for (int i = 0; i < 12; ++i) {
        const Entity e = world.create();
        world.add<Transform>(e).pos = V(2);
        auto& g = world.add<xr::XrGrabbable>(e);
        g.nearDistance = Real::fromRatio(5, 2);
        g.allowRemote = i % 2;
        g.twoHanded = i % 3 == 0;
        g.maxHoldDistance = Real::fromInt(4);
        things.push_back(e);
    }
    things.push_back(rigs[0]);
    const Real tick = Real::fromRatio(1, 50);
    for (int t = 0; t < 4000; ++t) {
        std::vector<xr::XrRigCommand> moves;
        std::vector<xr::XrGrabCommand> grabs;
        std::vector<xr::XrTeleportCommand> jumps;
        for (uint32_t n = R(4); n > 0; --n) {
            xr::XrRigCommand c;
            c.rig = rigs[R(6)];
            c.move = V(1);
            if (R(2)) c.move = c.move * Real::fromRatio(1, 32);
            c.turn = N(1);
            moves.push_back(c);
        }
        for (uint32_t n = R(6); n > 0; --n) {
            xr::XrGrabCommand c;
            c.rig = rigs[R(3)];
            c.target = things[R(uint32_t(things.size()))];
            c.hand = uint8_t(R(20) ? R(2) : 2);
            c.op = xr::XrGrabOp(R(3));
            c.remote = R(3) == 0;
            c.handPosition = V(2);
            c.position = V(5);
            c.orientation.x = N(1);
            c.orientation.y = N(1);
            c.orientation.z = N(1);
            c.orientation.w = N(1);
            if (!R(30)) c.orientation = {Real{}, Real{}, Real{}, Real{}};
            c.velocity = V(30);
            c.angularVelocity = V(40);
            grabs.push_back(c);
        }
        for (uint32_t n = R(3); n > 0; --n) {
            xr::XrTeleportCommand c;
            c.rig = rigs[R(6)];
            c.target = V(R(20) ? 5 : 1500000);
            c.turn = N(2);
            jumps.push_back(c);
        }
        xr::applyXrRigCommands(world, moves, tick);
        for (const auto& r : xr::applyXrTeleportCommands(world, jumps, tick, [](Entity, const Vec3& p) { return p.y > Real::fromInt(-3); }))
            add(uint64_t(r.reject));
        for (const auto& w : xr::applyXrGrabCommands(world, grabs)) {
            add(w.target.index);
            add(w.velocity);
            add(w.angularVelocity);
        }
        for (Entity e : rigs) {
            const auto& p = world.get<Transform>(e);
            add(p.pos);
            add(p.prevPos);
            add(p.yaw);
        }
        for (Entity e : things)
            if (const auto* h = world.tryGet<xr::XrHeld>(e)) {
                add(h->hands);
                add(h->targetPosition);
                for (Real v : {h->targetOrientation.x, h->targetOrientation.y, h->targetOrientation.z, h->targetOrientation.w}) add(v);
            }
    }
}

struct Body {
    ei::XrPose at;
    ei::XrVec3 speed, spin;
};
struct Scene {
    std::map<uint32_t, Body> bodies;
    ei::XrVec3 position(uint32_t b) const { return bodies.at(b).at.position; }
    ei::XrQuat rotation(uint32_t b) const { return bodies.at(b).at.orientation; }
    void setLinearVelocity(uint32_t b, ei::XrVec3 v) { bodies[b].speed = v; }
    void setAngularVelocity(uint32_t b, ei::XrVec3 v) { bodies[b].spin = v; }
};

} // namespace

int main() {
    ticks();
    Sum poses{"poses", 170574.863149}, commands{"commands", 5803.087156}, bodies{"bodies", -104137.244043}, arcs{"arcs", 17358.232335}, panel{"panels", 45969.713543};
    World world;
    const Entity rig = world.create(), thing = world.create();
    world.add<Transform>(rig);
    auto& tuning = world.add<xr::XrRig>(rig);
    world.add<Transform>(thing);
    auto& g = world.add<xr::XrGrabbable>(thing);
    g.nearDistance = Real::fromInt(20);
    g.maxHoldDistance = Real::fromInt(20);
    std::vector<Entity> panels;
    for (int i = 0; i < 5; ++i) {
        const Entity e = world.create();
        auto& t = world.add<Transform>(e);
        t.pos = V(1);
        t.yaw = Real::fromRatio(int64_t(R(1000)), 1000);
        auto& p = world.add<xr::XrWorldPanel>(e);
        p.width = Real::fromRatio(1 + i, 2);
        p.pitch = Real::fromRatio(int64_t(R(100)), 1000);
        p.poke = i != 2;
        p.ray = i != 3;
        panels.push_back(e);
    }
    ei::InputFlow input;
    if (!platform::inputflow_config::installAsset(input, platform::inputflow_presets::xrReference())) return 1;
    ei::XrInput xrInput(input);
    xr::XrRigDriver driver(rig);
    xr::XrTeleportDriver jumps(rig);
    xr::XrWorldUiDriver ui;
    xr::XrGrabDriver grab(rig, [&](ei::XrVec3 p, float) { return p.x > 0 ? thing : kNullEntity; }, [&](ei::XrVec3, ei::XrVec3 d, float) { return d.y > 0 ? thing : kNullEntity; },
                          [&](Entity) { return turnedPose({0.2f, 1.0f, -0.3f}, 0.4f, 0.2f); });
    Scene scene;
    scene.bodies[thing.index].at = turnedPose({0.5f, 1, 0}, 0.3f, 0.1f);
    ei::XrFrame f;
    float yaw[3] = {}, pitch[3] = {};
    ei::XrVec3 at[3] = {{0, 1.7f, 0}, {-0.3f, 1.2f, -0.2f}, {0.3f, 1.2f, -0.2f}};
    for (int t = 0; t < 12000; ++t) {
        const float dt = R(100) ? 0.011f : 0.0f;
        f.time += double(dt);
        if (t % 400 == 0) tuning.turnMode = xr::XrTurnMode(R(3));
        for (int i = 0; i < 3; ++i) {
            yaw[i] += F(0.1f);
            pitch[i] = std::clamp(pitch[i] + F(0.1f), -1.2f, 1.2f);
            at[i].x = std::clamp(at[i].x + F(0.03f), -1.0f, 1.0f);
            at[i].y = std::clamp(at[i].y + F(0.03f), 0.2f, 2.0f);
            at[i].z = std::clamp(at[i].z + F(0.03f), -1.0f, 1.0f);
        }
        f.head = turnedPose(at[0], yaw[0], pitch[0]);
        f.head.valid = R(200) != 0;
        for (int h = 0; h < 2; ++h) {
            auto& c = f.controllers[size_t(h)];
            if (!R(300)) c.active = !c.active;
            if (t == 0) c.active = true;
            c.grip = c.aim = turnedPose(at[1 + h], yaw[1 + h], pitch[1 + h]);
            for (float& v : c.axes) if (!R(20)) v = R(3) ? 0 : F(1);
            for (float& v : c.buttons) if (!R(20)) v = R(2) ? 1.0f : 0.0f;
        }
        xrInput.submit(f);
        input.update(dt);
        if (!R(500)) driver.recenter(xrInput);
        const float turn = F(1);
        const auto c = driver.update(input, xrInput, tuning, turn, dt);
        commands.add(float(c.move.x.toDouble()));
        commands.add(float(c.move.z.toDouble()));
        commands.add(float(c.turn.toDouble()));
        commands.add(driver.vignette());
        const ei::XrVec3 origin{F(2), 0, F(2)};
        std::array<ei::XrPose, 2> hands, aims, tips;
        for (size_t h = 0; h < 2; ++h) {
            hands[h] = driver.worldPose(h ? xr::XrNode::RightGrip : xr::XrNode::LeftGrip, origin, turn);
            aims[h] = driver.worldPose(h ? xr::XrNode::RightAim : xr::XrNode::LeftAim, {}, 0);
            tips[h] = aims[h];
            if (R(3)) tips[h].valid = false;
            poses.add(hands[h]);
        }
        poses.add(xr::XrRigDriver::yawOf(driver.pose(xr::XrNode::Head)));

        const auto grabs = R(400) ? grab.update(input, hands, aims, f.time) : grab.releaseAll();
        for (const auto& q : grabs) {
            add(uint64_t(q.op));
            commands.add(float(q.position.x.toDouble()));
            commands.add(float(q.orientation.w.toDouble()));
            commands.add(float(q.velocity.y.toDouble()) * 0.01f);
            commands.add(float(q.angularVelocity.z.toDouble()) * 0.01f);
        }
        const auto throws = xr::applyXrGrabCommands(world, grabs);
        const auto body = [](Entity e) { return std::optional<uint32_t>(e.index); };
        xr::driveHeldBodies(scene, world, body, 0.02f, 9.0f);
        xr::applyXrThrows(scene, throws, body);
        auto& b = scene.bodies[thing.index];
        bodies.add(b.speed);
        bodies.add(b.spin);
        b.at.position = {b.at.position.x + b.speed.x * 0.02f, b.at.position.y + b.speed.y * 0.02f, b.at.position.z + b.speed.z * 0.02f};
        b.at = turnedPose(b.at.position, yaw[1], pitch[2]);
        if (!(t % 300)) b = {turnedPose({0.5f, 1, 0}, 0.3f, 0.1f), {}, {}};

        const auto ray = [](const ei::XrVec3& from, const ei::XrVec3& to) -> std::optional<xr::XrArcHit> {
            if (from.y < 0 || to.y >= 0) return std::nullopt;
            const float k = from.y / (from.y - to.y);
            const float x = from.x + (to.x - from.x) * k, z = from.z + (to.z - from.z) * k;
            return xr::XrArcHit{{x, 0, z}, {std::sin(x), 1, std::cos(z) * 0.5f}, std::sin(x + z) > -0.7f};
        };
        const auto nav = [](const ei::XrVec3& p) { return p.x > -3 ? std::optional(ei::XrVec3{p.x, 0.1f, p.z}) : std::nullopt; };
        if (const auto jump = jumps.update(input, aims[1], {0.1f, 0, 0.2f}, dt, ray, nav)) {
            arcs.add(float(jump->target.x.toDouble()));
            arcs.add(float(jump->target.z.toDouble()));
        }
        add(uint64_t(jumps.arc().status));
        add(uint64_t(jumps.phase()));
        if (t % 4 == 0) {
            xr::XrTeleportArcOptions o;
            o.maxSegments = int(R(200));
            o.minDropBelowOrigin = -F(4) - 4;
            const auto a = xr::computeTeleportArc(aims[0], ray, {}, o);
            add(a.points.size());
            add(uint64_t(a.status));
            if (!a.points.empty()) arcs.add(a.points.back());
            arcs.add(a.hitNormal);
            arcs.add(a.target);
        }

        const auto frames = xr::collectXrPanels(world);
        const auto events = R(600) ? ui.update(input, aims, tips, frames) : ui.cancel(input);
        for (const auto& e : events) {
            add(e.panel.index);
            add(uint64_t(e.event.type));
            panel.add(e.event.x * 0.01f);
            panel.add(e.event.y * 0.01f);
        }
        for (auto h : {ei::XrHand::Left, ei::XrHand::Right}) {
            add(uint64_t(ui.mode(h)) * 8 + ui.pressed(h) * 4u + ui.hoverEntered(h) * 2u + ui.pressedThisFrame(h));
            panel.add(ui.hit(h).point);
        }
        const auto& p = frames[size_t(R(5))];
        const auto hit = xr::rayPanel(p, aims[0].position, ei::xrRotate(aims[0].orientation, {0, 0, -1}), 3, R(2));
        add(hit.has_value());
        if (hit) panel.add(hit->u);
        const auto touch = xr::pokePanel(p, aims[1].position);
        panel.add(touch.distance);
        panel.add(touch.v);
    }
    std::printf("digest 0x%016llx\n", static_cast<unsigned long long>(digest));
    bool good = true;
    for (const Sum* s : {&poses, &commands, &bodies, &arcs, &panel}) good = s->good() && good;
    return good && digest == 0x17e9517007046088ull ? 0 : 1;
}
