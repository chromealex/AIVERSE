// The world of a game written as one web page: things are ECS entities, their data are components, the functions of
// `Game` are the systems that run on every tick. The page never owns state: it asks to spawn, to move and to remove,
// and reads the poses back. No device here, so tests can run it.
#pragma once
#include "demos/shared/Shapes.h"
#include "engine/core/ECS.h"
#include "engine/data/Json.h"
#include "engine/physics/Character.h"
#include "engine/physics/Scene.h"
#include <array>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace aiverse::artifact {
using demo::Paint;
using demo::Solid;
using render::float2;
using render::float3;
using render::float4;
using render::mat4;
using render::quat;

inline constexpr float kTick = 1.f / 60, kDegree = demo::kPi / 180;
inline constexpr uint32_t kThings = 8192, kNothing = 0; // ids of the page: 1 + entity index

// ---- components
struct Pose { float3 at{}, was{}; quat turn{}, before{}; bool jumped = true; }; // `jumped`: no blending from the last tick
struct Part { Solid solid; mat4 local; float3 size; float detail; Paint paint; float3 hinge{}; float swing = 0, phase = 0; };
struct Look { std::vector<Part> parts; float scale = 1; bool visible = true, robot = false; Paint paint{0xffffff}; float flash = 0; };
struct Plant { int kind = 0, seed = 1; float height = 0; bool rock = false; float scale = 1; bool visible = true; };
struct Drift { float3 velocity{}; };                       // a thing without a body that flies by itself
struct Spin { float3 rate{}; float bob = 0, phase = 0; };  // for the eye only
struct Lamp { float3 colour{1, 1, 1}, offset{}; float radius = 6, intensity = 1; };
struct Body { physics::BodyHandle handle = 0; float3 offset{}; bool sensor = false; };
struct Walker {
    physics::CharacterParams params; physics::CharacterState state;
    float x = 0, z = 0; bool jump = false, run = false, faces = true;
    float facing = 0, stride = 0; float3 throwBy{};
};
struct Shot { float3 velocity{}; float radius = .1f, gravity = 0, life = 3; uint32_t owner = kNothing; };
struct Gone {};

struct Event { float kind, a, b, speed, x, y, z, unused; }; // kind: 1 touch, 2 leave, 3 shot hit, 4 shot faded
enum class Set { At, Velocity, Push, Turn, Scale, Visible, Glow, Spin, Walk, Facing, Colour, Light, Rotate, Throw };

inline quat euler(float x, float y, float z) { // degrees; yaw, then pitch, then roll
    return render::qnormalize(quat::axisAngle({0, 1, 0}, y * kDegree) * quat::axisAngle({1, 0, 0}, x * kDegree) * quat::axisAngle({0, 0, 1}, z * kDegree));
}
inline b3Vec3 b3(float3 v) { return {v.x, v.y, v.z}; }
inline float3 f3(b3Vec3 v) { return {v.x, v.y, v.z}; }
inline float norm(float3 v) { return std::sqrt(render::dot(v, v)); }

// ---- reading what the page wrote
inline float number(const Json& j, const char* key, float def) { return j[key].isNumber() ? float(j[key].toDouble(def)) : def; }
inline float3 vector(const Json& j, float3 def) {
    if (j.isNumber()) { const float v = float(j.toDouble()); return {v, v, v}; }
    if (!j.isArray() || j.size() < 3) return def;
    return {float(j[size_t(0)].toDouble()), float(j[1].toDouble()), float(j[2].toDouble())};
}
inline uint32_t colour(const Json& j, uint32_t def) { // the page turns every CSS colour into 0xRRGGBB
    return j.isNumber() ? uint32_t(j.toDouble()) & 0xffffff : def;
}
inline Paint paint(const Json& j, Paint def) {
    return {colour(j["color"], def.rgb), number(j, "glow", def.glow), number(j, "alpha", def.alpha), number(j, "gloss", def.gloss)};
}
inline Part part(const Json& j, Paint def) {
    static constexpr std::pair<std::string_view, Solid> names[]{{"box", Solid::Rounded}, {"cube", Solid::Box}, {"ball", Solid::Ball}, {"cylinder", Solid::Cylinder},
        {"cone", Solid::Cone}, {"ring", Solid::Ring}, {"crystal", Solid::Crystal}, {"wedge", Solid::Wedge}, {"capsule", Solid::Ball}};
    const std::string name = j.getStr("shape", "box");
    Part p{Solid::Rounded, {}, {1, 1, 1}, 0, paint(j, def)};
    for (const auto& [n, s] : names) if (n == name) p.solid = s;
    const float3 size = vector(j["size"], {1, 1, 1}), at = vector(j["at"], {}), rot = vector(j["rot"], {});
    const auto centred = [&](float3 s) { return mat4::scale(s) * mat4::translate({0, -.5f, 0}); }; // solids of the engine stand on y = 0
    mat4 inner;
    p.size = size;
    switch (p.solid) {
    case Solid::Rounded: p.detail = std::min({number(j, "edge", .05f), size.x * .45f, size.y * .45f, size.z * .45f}); break;
    case Solid::Box: inner = mat4::scale(size); break;
    case Solid::Ball: inner = mat4::scale(size * .5f); break;
    case Solid::Ring: { // size: outer diameter, thickness, outer diameter
        const float tube = size.y / 2, radius = std::max(.01f, size.x / 2 - tube);
        inner = mat4::scale({radius, radius, radius}); p.detail = std::round(tube / radius * 100) * .01f; break;
    }
    case Solid::Wedge: inner = mat4::translate({-size.x / 2, size.y / 2, -size.z / 2}) * mat4::scale(size); break;
    default: inner = centred({size.x / 2, size.y, size.z / 2}); break;
    }
    p.local = mat4::translate(at) * mat4::rotate(euler(rot.x, rot.y, rot.z)) * inner;
    p.swing = number(j, "swing", 0) * kDegree; p.phase = number(j, "phase", 0) * 2 * demo::kPi;
    p.hinge = vector(j["hinge"], at + float3{0, size.y / 2, 0});
    return p;
}
// Half size and centre of the box around the parts at rest.
inline void bounds(const std::vector<Part>& parts, float3& centre, float3& half) {
    float3 lo{1e9f, 1e9f, 1e9f}, hi{-1e9f, -1e9f, -1e9f};
    for (const auto& p : parts) {
        float3 a{-1, -1, -1}, b{1, 1, 1};
        if (p.solid == Solid::Rounded) { a = p.size * -.5f; b = p.size * .5f; }
        else if (p.solid == Solid::Box) { a = {-.5f, -.5f, -.5f}; b = {.5f, .5f, .5f}; }
        else if (p.solid == Solid::Ring) { const float r = 1 + p.detail; a = {-r, -p.detail, -r}; b = {r, p.detail, r}; }
        else if (p.solid == Solid::Wedge) { a = {0, -1, 0}; b = {1, 0, 1}; }
        else if (p.solid != Solid::Ball) a.y = 0;
        for (int i = 0; i < 8; ++i) {
            const float3 v = p.local.transformPoint({i & 1 ? a.x : b.x, i & 2 ? a.y : b.y, i & 4 ? a.z : b.z});
            lo = {std::min(lo.x, v.x), std::min(lo.y, v.y), std::min(lo.z, v.z)}; hi = {std::max(hi.x, v.x), std::max(hi.y, v.y), std::max(hi.z, v.z)};
        }
    }
    centre = (lo + hi) * .5f; half = (hi - lo) * .5f;
}

class Game {
public:
    aiverse::World world;
    std::unique_ptr<physics::Scene> scene;
    std::vector<Event> events;
    // What the page reads: position, turn, velocity, flags, yaw, ground. 16 numbers for each id.
    static constexpr size_t kStride = 16;
    std::vector<float> state = std::vector<float>(size_t(kThings + 1) * kStride);
    float gravity = 20;
    uint64_t tick = 0;

    void begin(float g) {
        gravity = g;
        physics::SceneConfig c; c.gravity = {0, -g, 0}; c.maxBodies = kThings + 8;
        world.clear(); events.clear(); touching_.clear(); std::fill(state.begin(), state.end(), 0.f);
        scene = std::make_unique<physics::Scene>(c);
    }
    void floor(float y) { // flat ground without an end
        physics::BodyDesc d; d.motion = physics::Motion::Static; d.size = {4000, 10, 4000}; d.position = {0, y - 5, 0}; d.friction = .8f;
        scene->create(d);
    }
    Entity find(uint32_t id) const {
        if (id == kNothing || id > ids_.size()) return kNullEntity;
        const Entity e = ids_[id - 1];
        return e.valid() && world.alive(e) && !world.has<Gone>(e) ? e : kNullEntity;
    }
    static uint32_t id(Entity e) { return e.valid() ? e.index + 1 : kNothing; }

    uint32_t spawn(const Json& j) {
        const Entity e = world.create();
        if (e.index >= kThings) { world.destroy(e); return kNothing; }
        if (e.index >= ids_.size()) ids_.resize(e.index + 1);
        ids_[e.index] = e;
        Pose pose; pose.at = pose.was = vector(j["at"], {}); { const float3 r = vector(j["rot"], {}); pose.turn = pose.before = euler(r.x, r.y, r.z); }
        world.add<Pose>(e, pose);
        const std::string shape = j.getStr("shape");
        const float scale = std::max(.001f, number(j, "scale", 1));
        float3 centre{}, half{.5f, .5f, .5f};
        const Paint base = paint(j, Paint{0xd8d2c8});
        if (j.has("plant") || j.has("rock")) {
            Plant p; p.rock = j.has("rock"); p.kind = int(j[p.rock ? "rock" : "plant"].integer()); p.seed = int(j.getInt("seed", 1));
            p.height = number(j, "height", 0); p.scale = scale;
            world.add<Plant>(e, p);
            const float h = p.height > 0 ? p.height : p.rock ? 1.6f : 6;
            half = p.rock ? float3{h * .5f, h * .4f, h * .5f} : float3{std::clamp(h * .025f, .08f, .5f), h * .5f, std::clamp(h * .025f, .08f, .5f)};
            half = half * scale; centre = {0, half.y, 0};
        } else if (shape != "none") {
            Look look; look.scale = scale; look.paint = base; look.robot = shape == "robot";
            if (j["parts"].isArray()) for (const auto& p : j["parts"].items()) look.parts.push_back(part(p, base));
            else if (!look.robot) { Json own = j; own.erase("at"); own.erase("rot"); look.parts.push_back(part(own, base)); }
            if (look.robot) { centre = {0, .95f, 0}; half = {.45f, .95f, .35f}; } else if (!look.parts.empty()) bounds(look.parts, centre, half);
            centre = centre * scale; half = half * scale;
            world.add<Look>(e, std::move(look));
        } else half = vector(j["size"], {1, 1, 1}) * .5f;
        if (j.has("spin") || j.has("bob")) { Spin s; s.rate = j["spin"].isNumber() ? float3{0, number(j, "spin", 0), 0} : vector(j["spin"], {}); s.bob = number(j, "bob", 0); s.phase = float(e.index % 17); world.add<Spin>(e, s); }
        if (j["light"].isObject()) {
            const auto& l = j["light"]; const uint32_t c = colour(l["color"], base.rgb);
            world.add<Lamp>(e, Lamp{{float(c >> 16 & 255) / 255, float(c >> 8 & 255) / 255, float(c & 255) / 255}, vector(l["at"], centre), number(l, "radius", 6), number(l, "power", 1)});
        }
        body(e, j, centre, half);
        if (const auto v = vector(j["velocity"], {}); norm(v) > 0) set(id(e), Set::Velocity, v, 0);
        publish(e);
        return id(e);
    }
    void remove(uint32_t i) {
        const Entity e = find(i);
        if (!e.valid()) return;
        if (const auto* b = world.tryGet<Body>(e)) scene->destroy(b->handle);
        world.add<Gone>(e);
        state[i * kStride + 10] = 0;
        std::erase_if(touching_, [&](const auto& p) { return p.first == i || p.second == i; });
    }
    void set(uint32_t i, Set what, float3 v, float w) {
        const Entity e = find(i);
        if (!e.valid()) return;
        auto& pose = world.get<Pose>(e);
        auto* body = world.tryGet<Body>(e); auto* walker = world.tryGet<Walker>(e); auto* look = world.tryGet<Look>(e); auto* plant = world.tryGet<Plant>(e);
        const auto place = [&] {
            if (walker) { walker->state.position = b3(pose.at); scene->moveCharacter(body->handle, walker->state, true); return; }
            if (!body) return;
            const float3 p = pose.at + pose.turn.rotate(body->offset); const b3Quat q{{pose.turn.x, pose.turn.y, pose.turn.z}, pose.turn.w};
            // A moving platform carries and pushes; `w` asks for a jump to the place.
            if (scene->motion(body->handle) == physics::Motion::Kinematic && !body->sensor && w == 0) scene->moveKinematic(body->handle, b3(p), q);
            else { scene->setTransform(body->handle, b3(p), q); scene->setAwake(body->handle, true); }
        };
        switch (what) {
        case Set::At: pose.at = v; if (w != 0 || norm(v - pose.was) > 3) pose.jumped = true; if (w != 0 && walker) walker->state.velocity = {}; place(); break;
        case Set::Rotate: pose.turn = euler(v.x, v.y, v.z); place(); break;
        case Set::Velocity:
            if (walker) walker->state.velocity = b3(v);
            else if (body && scene->motion(body->handle) != physics::Motion::Static) { scene->setLinearVelocity(body->handle, b3(v)); scene->setAwake(body->handle, true); }
            else if (auto* s = world.tryGet<Shot>(e)) s->velocity = v;
            else world.add<Drift>(e, Drift{v});
            break;
        case Set::Push: // metres per second, whatever the mass is
            if (walker) { walker->state.velocity = b3(f3(walker->state.velocity) + v); walker->state.grounded = false; }
            else if (body && scene->motion(body->handle) == physics::Motion::Dynamic) { scene->setAwake(body->handle, true); scene->setLinearVelocity(body->handle, b3(f3(scene->linearVelocity(body->handle)) + v)); }
            break;
        case Set::Turn: if (body && !walker) { scene->setAwake(body->handle, true); scene->setAngularVelocity(body->handle, b3(v * kDegree)); } break;
        case Set::Scale: if (look) look->scale = std::max(.001f, v.x); if (plant) plant->scale = std::max(.001f, v.x); break;
        case Set::Visible: if (look) look->visible = v.x != 0; if (plant) plant->visible = v.x != 0; break;
        case Set::Glow: if (look) look->flash = v.x; break;
        case Set::Spin: { auto* s = world.tryGet<Spin>(e); if (!s) s = &world.add<Spin>(e); s->rate = v; break; }
        case Set::Walk: if (walker) { walker->x = v.x; walker->z = v.z; walker->jump = int(w) & 1; walker->run = int(w) & 2; } break;
        case Set::Facing: if (walker) { walker->faces = w == 0; walker->facing = v.x * kDegree; pose.turn = quat::axisAngle({0, 1, 0}, walker->facing); } else { pose.turn = euler(0, v.x, 0); place(); } break;
        case Set::Colour:
            if (look) { const uint32_t c = uint32_t(v.x) & 0xffffff; const int n = int(w); look->paint.rgb = c;
                for (int k = 0; k < int(look->parts.size()); ++k) if (n < 0 || n == k) look->parts[size_t(k)].paint.rgb = c; }
            break;
        case Set::Light: if (auto* l = world.tryGet<Lamp>(e)) { l->intensity = v.x; if (v.y > 0) l->radius = v.y; } break;
        case Set::Throw: break;
        }
        publish(e);
    }
    // The first thing on a line. Fills id, x, y, z, normal, distance.
    std::array<float, 8> ray(float3 from, float3 way, uint32_t ignore) const {
        physics::QueryFilter f; f.mask = ~uint64_t(physics::kCategorySensor);
        if (const Entity e = find(ignore); e.valid()) if (const auto* b = world.tryGetConst<Body>(e)) f.ignore = b->handle;
        const auto h = scene->raycast(b3(from), b3(way), f);
        if (h.body == physics::kNoBody) return {-1, 0, 0, 0, 0, 0, 0, 0};
        return {float(scene->userData(h.body)), h.point.x, h.point.y, h.point.z, h.normal.x, h.normal.y, h.normal.z, h.fraction * norm(way)};
    }

    // ---- systems, in the order of a tick. The page runs its own rules before `step`.
    void sweep() {
        std::vector<Entity> dead;
        world.eachExisting<Gone>([&](Entity e, Gone&) { dead.push_back(e); });
        for (Entity e : dead) { ids_[e.index] = kNullEntity; world.destroy(e); }
    }
    void step() {
        events.clear();
        world.each<Pose>([](Entity, Pose& p) { if (p.jumped) { p.was = p.at; p.before = p.turn; } });
        remember();
        walk();
        scene->step();
        follow();
        drift();
        shoot();
        touch();
        world.each<Pose>([&](Entity e, Pose&) { publish(e); });
        ++tick;
    }

private:
    void body(Entity e, const Json& j, float3 centre, float3 half) {
        std::string kind = j.getStr("body", world.has<Plant>(e) ? "static" : "none");
        if (kind == "none") return;
        const bool sensor = kind == "sensor", moving = kind == "kinematic";
        if (j.has("bodySize")) { const float3 s = vector(j["bodySize"], half * 2) * .5f; centre.y += s.y - half.y; half = s; }
        half = {std::max(half.x, .01f), std::max(half.y, .01f), std::max(half.z, .01f)};
        Pose& pose = world.get<Pose>(e);
        if (kind == "shot") {
            Shot s; s.radius = std::min({half.x, half.y, half.z}); s.gravity = number(j, "gravity", 0) * gravity; s.life = number(j, "life", 3); s.owner = uint32_t(j.getInt("owner", 0));
            world.add<Shot>(e, s);
            return;
        }
        if (kind == "walker") {
            Walker w; auto& p = w.params;
            p.height = std::max(.2f, number(j, "tall", half.y * 2)); p.radius = std::clamp(number(j, "wide", std::max(half.x, half.z) * 2) / 2, .05f, p.height / 2 - .006f);
            p.walkSpeed = number(j, "speed", 5); p.runSpeed = number(j, "runSpeed", p.walkSpeed * 1.7f); p.gravity = number(j, "gravity", 1) * gravity;
            p.jumpSpeed = std::sqrt(2 * p.gravity * number(j, "jump", 1.6f)); p.airControl = number(j, "airControl", .5f); p.acceleration = number(j, "acceleration", 45);
            p.stepHeight = std::min(.35f, p.height * .25f); p.pushImpulseLimit = number(j, "strength", 60);
            w.state.position = b3(pose.at);
            const auto handle = scene->createCharacter(p, w.state.position, id(e));
            if (!handle) return;
            const float3 f = pose.turn.rotate({0, 0, 1}); w.facing = std::atan2(f.x, f.z);
            world.add<Walker>(e, w); world.add<Body>(e, Body{handle, {}, false});
            return;
        }
        physics::BodyDesc d;
        d.motion = kind == "dynamic" ? physics::Motion::Dynamic : moving || sensor ? physics::Motion::Kinematic : physics::Motion::Static;
        d.sensor = sensor; d.userData = id(e);
        const std::string fit = j.getStr("fit", j.getStr("shape") == "ball" && !j.has("parts") ? "ball" : world.has<Plant>(e) && !j.has("rock") ? "capsule" : "box");
        float volume;
        if (fit == "ball") { d.shape = physics::ShapeKind::Sphere; d.radius = std::max({half.x, half.y, half.z}); volume = 4.18879f * d.radius * d.radius * d.radius; }
        else if (fit == "capsule") { d.shape = physics::ShapeKind::Capsule; d.radius = std::min(std::max(half.x, half.z), half.y); d.halfHeight = std::max(.001f, half.y - d.radius); volume = 6.28318f * d.radius * d.radius * (d.halfHeight + d.radius * .6667f); }
        else { d.size = b3(half * 2); volume = 8 * half.x * half.y * half.z; }
        d.density = std::max(1.f, j.has("mass") ? number(j, "mass", 1) / volume : 300);
        d.friction = number(j, "friction", .6f); d.restitution = number(j, "bounce", 0); d.gravityScale = number(j, "gravity", 1);
        d.linearDamping = number(j, "drag", .05f); d.angularDamping = number(j, "spinDrag", .2f); d.bullet = j.getBool("fast");
        d.position = b3(pose.at + pose.turn.rotate(centre)); d.rotation = {{pose.turn.x, pose.turn.y, pose.turn.z}, pose.turn.w};
        if (const auto handle = scene->create(d)) world.add<Body>(e, Body{handle, centre, sensor});
    }
    void remember() {
        world.each<Pose>([](Entity, Pose& p) { p.was = p.at; p.before = p.turn; p.jumped = false; });
    }
    void walk() {
        physics::Pushes pushes;
        world.each<Walker, Pose, Body>([&](Entity, Walker& w, Pose& pose, Body& b) {
            if (!scene->valid(b.handle)) return;
            const float n = std::max(1.f, std::hypot(w.x, w.z));
            physics::CharacterInput in; in.moveX = w.x / n; in.moveZ = -w.z / n; in.jump = w.jump; in.run = w.run;
            physics::stepCharacter(scene->world(), w.params, w.state, in, kTick, &pushes, b.handle);
            scene->moveCharacter(b.handle, w.state);
            pose.at = f3(w.state.position);
            const float speed = std::hypot(w.state.velocity.x, w.state.velocity.z);
            if (w.state.grounded) w.stride = speed > .2f ? w.stride + speed * kTick * 3.2f / std::max(.4f, w.params.height * .55f) : 0;
            if (w.faces && std::hypot(w.x, w.z) > .05f) {
                float d = std::remainder(std::atan2(w.x, w.z) - w.facing, 2 * demo::kPi);
                w.facing += std::clamp(d, -14 * kTick, 14 * kTick);
            }
            pose.turn = quat::axisAngle({0, 1, 0}, w.facing);
        });
        scene->applyPushes(pushes);
    }
    void follow() {
        world.each<Body, Pose>([&](Entity e, Body& b, Pose& pose) {
            if (world.has<Walker>(e) || !scene->valid(b.handle) || scene->motion(b.handle) == physics::Motion::Static) return;
            const auto q = scene->rotation(b.handle);
            pose.turn = {q.v.x, q.v.y, q.v.z, q.s};
            pose.at = f3(scene->position(b.handle)) - pose.turn.rotate(b.offset);
        });
    }
    void drift() {
        world.each<Drift, Pose>([&](Entity e, Drift& d, Pose& p) {
            p.at = p.at + d.velocity * kTick;
            if (const auto* b = world.tryGetConst<Body>(e)) scene->setTransform(b->handle, b3(p.at + p.turn.rotate(b->offset)), {{p.turn.x, p.turn.y, p.turn.z}, p.turn.w});
        });
    }
    void shoot() {
        world.each<Shot, Pose>([&](Entity e, Shot& s, Pose& p) {
            if (world.has<Gone>(e)) return;
            s.velocity.y -= s.gravity * kTick; s.life -= kTick;
            const float3 way = s.velocity * kTick;
            physics::QueryFilter f; f.mask = ~uint64_t(physics::kCategorySensor);
            if (const Entity o = find(s.owner); o.valid()) if (const auto* b = world.tryGetConst<Body>(o)) f.ignore = b->handle;
            const auto h = scene->sphereCast(b3(p.at), b3(way), s.radius, f);
            if (norm(way) > 1e-5f) p.turn = quat::axisAngle({0, 1, 0}, std::atan2(way.x, way.z)) * quat::axisAngle({1, 0, 0}, -std::atan2(way.y, std::hypot(way.x, way.z)));
            if (h.body != physics::kNoBody) {
                p.at = p.at + way * h.fraction;
                events.push_back({3, float(id(e)), float(scene->userData(h.body)), norm(s.velocity), h.point.x, h.point.y, h.point.z, 0});
                s.velocity = {}; s.life = 1e9f; s.gravity = 0;
            } else if (s.life <= 0) { events.push_back({4, float(id(e)), 0, 0, p.at.x, p.at.y, p.at.z, 0}); s.life = 1e9f; }
            else p.at = p.at + way;
        });
    }
    float3 speedOf(uint32_t i) const {
        const Entity e = find(i);
        if (!e.valid()) return {};
        if (const auto* p = world.tryGetConst<Pose>(e)) return (p->was - before(i)) * 60;
        return {};
    }
    float3 before(uint32_t i) const { return {state[i * kStride + 13], state[i * kStride + 14], state[i * kStride + 15]}; }
    void touch() {
        const auto say = [&](float kind, uint32_t a, uint32_t b, float3 at) {
            if (a || b) events.push_back({kind, float(a), float(b), norm(speedOf(a) - speedOf(b)), at.x, at.y, at.z, 0});
        };
        for (const auto& s : scene->sensorEvents()) {
            const uint32_t a = scene->valid(s.sensor) ? scene->userData(s.sensor) : 0, b = scene->valid(s.visitor) ? scene->userData(s.visitor) : 0;
            if (a && b) say(s.begin ? 1.f : 2.f, a, b, f3(scene->position(s.visitor)));
        }
        for (const auto& c : scene->contactBegins()) say(1, scene->userData(c.a), scene->userData(c.b), f3(c.point));
        // Bodies pass no contacts to a walker, so it looks around itself.
        std::set<std::pair<uint32_t, uint32_t>> now;
        world.each<Walker, Body>([&](Entity e, Walker& w, Body& b) {
            if (!scene->valid(b.handle)) return;
            physics::QueryFilter f; f.mask = physics::kCategoryDynamic | physics::kCategoryKinematic | physics::kCategoryCharacter; f.ignore = b.handle;
            const float r = w.params.radius; const float3 at = f3(w.state.position);
            for (const auto h : scene->overlapCapsule(b3(at + float3{0, r, 0}), b3(at + float3{0, w.params.height - r, 0}), r + .06f, f))
                if (const uint32_t o = scene->userData(h); o && find(o).valid()) now.insert(std::minmax(id(e), o));
        });
        for (const auto& p : now) if (!touching_.contains(p)) say(1, p.first, p.second, world.get<Pose>(find(p.first)).at);
        for (const auto& p : touching_) if (!now.contains(p) && find(p.first).valid() && find(p.second).valid()) say(2, p.first, p.second, world.get<Pose>(find(p.first)).at);
        touching_ = std::move(now);
    }
    void publish(Entity e) {
        if (world.has<Gone>(e)) return;
        const auto& p = world.get<Pose>(e);
        float* s = &state[size_t(id(e)) * kStride];
        const auto* w = world.tryGetConst<Walker>(e); const auto* b = world.tryGetConst<Body>(e);
        const float3 v = w ? f3(w->state.velocity) : b && scene->valid(b->handle) ? f3(scene->linearVelocity(b->handle)) : world.has<Drift>(e) ? world.get<Drift>(e).velocity
            : world.has<Shot>(e) ? world.get<Shot>(e).velocity : float3{};
        const float3 f = p.turn.rotate({0, 0, 1});
        const float values[]{p.at.x, p.at.y, p.at.z, p.turn.x, p.turn.y, p.turn.z, p.turn.w, v.x, v.y, v.z, w && w->state.grounded ? 3.f : 1.f, std::atan2(f.x, f.z) / kDegree,
            w && w->state.grounded && scene->valid(w->state.ground) ? float(scene->userData(w->state.ground)) : 0.f, p.was.x, p.was.y, p.was.z};
        std::copy(std::begin(values), std::end(values), s);
    }
    std::vector<Entity> ids_;
    std::set<std::pair<uint32_t, uint32_t>> touching_;
};
} // namespace aiverse::artifact
