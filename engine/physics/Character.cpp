// The world of the capsule that walks (capsule_walk.fdg): it touches, casts and solves in Box3D.
#include "engine/physics/Character.h"
#include "engine/fledge/Call.h"
#include <cmath>

namespace nemi::physics {
namespace {

using namespace fledge::detail;

constexpr int kMostTouches = 256; // of which the walk takes 64
constexpr int kMostPlanes = 64;
constexpr int kMostPushes = 320; // planes times rounds
constexpr int kNumbers = 12;     // of CharacterParams
constexpr int kStands = 1, kBad = 2, kJumps = 1, kRuns = 2;

static_assert(offsetof(CharacterParams, maxSpeed) == (kNumbers - 1) * sizeof(float));
static_assert(sizeof(WalkPlane) == sizeof(b3CollisionPlane) && offsetof(WalkPlane, limit) == offsetof(b3CollisionPlane, pushLimit) &&
              offsetof(WalkPlane, push) == offsetof(b3CollisionPlane, push) && offsetof(WalkPlane, clips) == offsetof(b3CollisionPlane, clipVelocity));
static_assert(sizeof(WalkPush) == sizeof(Push) && offsetof(WalkPush, x) == offsetof(Push, point) && offsetof(WalkPush, dx) == offsetof(Push, direction) &&
              offsetof(WalkPush, speed) == offsetof(Push, speed) && offsetof(WalkPush, most) == offsetof(Push, maxImpulse));
static_assert(sizeof(b3BodyId) == sizeof(int64_t));

bool accept(b3ShapeId shape, BodyHandle self) {
    if (b3Shape_IsSensor(shape)) return false;
    return self == kNoBody || Scene::handleOf(b3Shape_GetBody(shape)) != self;
}

// Answers what the walk asks (`Questions to the host` in capsule_walk.fdg). Lies on the stack of the call.
struct World {
    b3WorldId world;
    b3QueryFilter filter;
    BodyHandle self;
    int touches = 0;
    int32_t pushes = 0;
    bool hit = false;
    float nearest = 2;
    b3Vec3 normal{0, 0, 0};
    float talk[24];
    int64_t ids[1];
    WalkTouch touched[kMostTouches];
    WalkPlane planes[kMostPlanes];

    World(b3WorldId w, uint64_t mask, BodyHandle own) : world(w), filter{kCategoryQuery, mask, 0, nullptr}, self(own) {}

    b3Vec3 vec(int at) const { return {talk[at], talk[at + 1], talk[at + 2]}; }
    void put(int at, b3Vec3 v) { talk[at] = v.x; talk[at + 1] = v.y; talk[at + 2] = v.z; }
    b3Capsule capsule() const { return {vec(16), vec(19), talk[22]}; }
    b3BodyId body() const { b3BodyId id; std::memcpy(&id, ids, sizeof id); return id; }

    // A body moves freely by the category of its shape, not by its type: the kinematic stand-ins of bodies that the server
    // moves (prediction) behave like those.
    static bool touch(b3ShapeId shape, const b3PlaneResult* r, int n, void* c) {
        auto& w = *static_cast<World*>(c);
        if (!accept(shape, w.self)) return true;
        const b3BodyId body = b3Shape_GetBody(shape);
        const uint64_t is = b3Shape_GetFilter(shape).categoryBits;
        const int32_t kind = ((is & kCategoryDynamic) != 0 ? 1 : 0) | ((is & kCategoryCharacter) != 0 ? 2 : 0);
        int64_t id;
        std::memcpy(&id, &body, sizeof id);
        const b3Vec3 at = kind & 2 ? b3Body_GetPosition(body) : b3Vec3{0, 0, 0};
        for (int i = 0; i < n && w.touches < kMostTouches; ++i) {
            WalkTouch& t = w.touched[w.touches++];
            t.body = id;
            t.nx = r[i].plane.normal.x; t.ny = r[i].plane.normal.y; t.nz = r[i].plane.normal.z; t.depth = r[i].plane.offset;
            t.x = r[i].point.x; t.y = r[i].point.y; t.z = r[i].point.z;
            t.bx = at.x; t.by = at.y; t.bz = at.z;
            t.kind = kind;
        }
        return w.touches < kMostTouches;
    }
    static bool passes(b3ShapeId shape, void* c) { return accept(shape, static_cast<World*>(c)->self); }
    static float ray(b3ShapeId shape, b3Pos, b3Vec3 normal, float fraction, uint64_t, int, int, void* c) {
        auto& w = *static_cast<World*>(c);
        if (!accept(shape, w.self)) return -1;
        if (fraction < w.nearest) { w.hit = true; w.normal = normal; w.nearest = fraction; }
        return fraction;
    }

    static int32_t ask(void* c, int32_t what) {
        auto& w = *static_cast<World*>(c);
        switch (what) {
        case 0: {
            w.touches = 0;
            const b3Capsule capsule = w.capsule();
            b3World_CollideMover(w.world, w.vec(0), &capsule, w.filter, touch, &w);
            return w.touches;
        }
        case 1: {
            const b3Capsule capsule = w.capsule();
            w.talk[0] = b3World_CastMover(w.world, w.vec(0), &capsule, w.vec(3), w.filter, passes, &w);
            return 0;
        }
        case 2:
            w.hit = false;
            w.nearest = 2;
            b3World_CastRay(w.world, w.vec(0), w.vec(3), w.filter, ray, &w);
            w.put(0, w.normal);
            return w.hit;
        case 3: {
            const b3BodyId body = w.body();
            if (b3Body_GetType(body) == b3_staticBody) return 0;
            w.put(0, b3Body_GetWorldPointVelocity(body, w.vec(0)));
            w.put(3, b3Body_GetAngularVelocity(body));
            w.put(6, b3Body_GetWorldCenter(body));
            w.put(9, b3Body_GetLinearVelocity(body));
            return 1;
        }
        case 4: w.put(0, b3RotateVector(b3MakeQuatFromAxisAngle(w.vec(0), w.talk[3]), w.vec(4))); return 0;
        case 5: w.put(0, b3SolvePlanes(w.vec(0), reinterpret_cast<b3CollisionPlane*>(w.planes), int(w.talk[3])).delta); return 0;
        case 6: w.put(0, b3ClipVector(w.vec(0), reinterpret_cast<const b3CollisionPlane*>(w.planes), int(w.talk[3]))); return 0;
        default: w.ids[0] = int64_t(Scene::handleOf(w.body())); return 0;
        }
    }
};

Items numbers(const CharacterParams& p) { return items(std::span(&p.radius, kNumbers)); }

struct Going { // a state as the walk has it
    float n[8];
    explicit Going(const CharacterState& s)
        : n{s.position.x, s.position.y, s.position.z, s.velocity.x, s.velocity.y, s.velocity.z, s.yaw, s.groundTurn} {}
    void to(CharacterState& s) const {
        s.position = {n[0], n[1], n[2]};
        s.velocity = {n[3], n[4], n[5]};
        s.yaw = n[6];
        s.groundTurn = n[7];
    }
};

bool walk(b3WorldId world, const CharacterParams& p, CharacterState& st, const CharacterInput& in, float dt, const float (&turn)[7],
          bool turned, bool ground, Pushes* out, BodyHandle self) {
    SmallMemory memory;
    World w(world, p.mask, self);
    WalkPush pushes[kMostPushes]; // not Push, whose memory would be filled first
    Going s(st);
    const float wish[3] = {in.moveX, in.moveZ, in.yaw};
    const int answer = nemi_fdg_walk_step(numbers(p), items(std::span(s.n)), items(std::span(wish)), (in.jump ? kJumps : 0) | (in.run ? kRuns : 0), dt,
                                          items(std::span(turn)), turned, ground, out != nullptr, int64_t(self), items(std::span(w.talk)),
                                          items(std::span(w.ids)), items(std::span(w.touched)), items(std::span(w.planes)),
                                          items(std::span(pushes)), items(std::span(&w.pushes, 1)), {World::ask, &w});
    if (answer == kBad && turned) return false;
    s.to(st);
    if (answer == kBad) return false;
    st.grounded = answer == kStands;
    st.ground = st.grounded ? BodyHandle(w.ids[0]) : kNoBody;
    if (out && w.pushes) {
        out->resize(size_t(w.pushes));
        std::memcpy(out->data(), pushes, out->size() * sizeof(Push));
    }
    return true;
}

bool sound(b3WorldId world, float dt) { return b3World_IsValid(world) && dt >= 1e-5f && dt <= .1f; }

} // namespace

bool validParams(const CharacterParams& p) { return nemi_fdg_walk_sound(numbers(p)); }

b3Capsule characterCapsule(const CharacterParams& p) {
    return {{0, p.radius, 0}, {0, std::max(p.radius + 0.005f, p.height - p.radius), 0}, p.radius};
}

std::vector<uint8_t> CharacterInput::pack() const {
    const int64_t all = nemi_fdg_walk_pack(moveX, moveZ, yaw, (jump ? kJumps : 0) | (run ? kRuns : 0));
    return {uint8_t(all), uint8_t(all >> 8), uint8_t(all >> 16), uint8_t(all >> 24), uint8_t(all >> 32)};
}

CharacterInput CharacterInput::unpack(const uint8_t* data, size_t size) {
    CharacterInput in;
    if (!data || size < kPackedSize) return in;
    int64_t all = 0;
    for (size_t i = 0; i < kPackedSize; ++i) all |= int64_t(data[i]) << (8 * i);
    float n[3];
    const int keys = nemi_fdg_walk_unpack(all, items(std::span(n)));
    in.moveX = n[0];
    in.moveZ = n[1];
    in.yaw = n[2];
    in.jump = keys & kJumps;
    in.run = keys & kRuns;
    return in;
}

void stepCharacter(b3WorldId world, const CharacterParams& p, CharacterState& st, const CharacterInput& in, float dt, Pushes* out, BodyHandle self) {
    if (out) out->clear();
    if (!b3World_IsValid(world)) {
        st.groundTurn = 0;
        st.velocity = {0, 0, 0};
        return;
    }
    walk(world, p, st, in, dt, {0, 0, 0, 1, 0, 0, 0}, false, true, out, self);
}

bool stepCharacterOriented(b3WorldId world, const CharacterParams& p, CharacterState& st, const CharacterInput& in, float dt, b3Quat localToWorld,
                           Pushes* out, BodyHandle self) {
    return stepCharacterOriented(world, p, st, in, dt, localToWorld, true, out, self);
}

bool validCharacterOrientation(b3Quat q) {
    const float n = b3DotQuat(q, q);
    return std::isfinite(n) && std::abs(n - 1.f) < .001f;
}

bool stepCharacterOriented(b3WorldId world, const CharacterParams& p, CharacterState& st, const CharacterInput& in, float dt, b3Quat localToWorld,
                           bool allowGround, Pushes* out, BodyHandle self) {
    if (out) out->clear();
    if (!sound(world, dt) || !validCharacterOrientation(localToWorld)) return false;
    const b3Quat q = b3NormalizeQuat(localToWorld);
    return walk(world, p, st, in, dt, {q.v.x, q.v.y, q.v.z, q.s, st.position.x, st.position.y, st.position.z}, true, allowGround, out, self);
}

bool sweepCharacterVelocityOriented(b3WorldId world, const CharacterParams& p, CharacterState& st, b3Vec3 worldVelocity, float dt, b3Quat q, BodyHandle self) {
    if (!sound(world, dt) || !b3IsValidQuat(q)) return false;
    SmallMemory memory;
    World w(world, p.mask, self);
    Going s(st);
    WalkPush none[1];
    const float speed[3] = {worldVelocity.x, worldVelocity.y, worldVelocity.z};
    const float turn[7] = {q.v.x, q.v.y, q.v.z, q.s, st.position.x, st.position.y, st.position.z};
    if (!nemi_fdg_walk_sweep(numbers(p), items(std::span(s.n)), items(std::span(speed)), dt, items(std::span(turn)), int64_t(self), items(std::span(w.talk)),
                             items(std::span(w.ids)), items(std::span(w.touched)), items(std::span(w.planes)), items(std::span(none)),
                             items(std::span(&w.pushes, 1)), {World::ask, &w}))
        return false;
    s.to(st);
    st.grounded = false;
    st.ground = kNoBody;
    st.groundTurn = 0;
    return true;
}

} // namespace nemi::physics
