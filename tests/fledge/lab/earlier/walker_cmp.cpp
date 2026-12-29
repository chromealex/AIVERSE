#include "engine/physics/Character.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
using namespace nemi::physics;
namespace nemi::physics {
BodyHandle Scene::handleOf(b3BodyId body) {
    if (!b3Body_IsValid(body)) return kNoBody;
    return BodyHandle(uintptr_t(b3Body_GetUserData(body)) & 0xFFFFFFFFu);
}
}
static long S[7];
struct Dice { uint64_t s; uint32_t next() { s = s * 6364136223846793005ull + 1442695040888963407ull; return uint32_t(s >> 33); }
    float f(float a, float b) { return a + (b - a) * float(next() % 100001) / 100000.f; } int i(int n) { return int(next() % uint32_t(n)); } };
static uint32_t bits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static uint64_t h = 1469598103934665603ull;
static void mix(uint64_t v) { h = (h ^ v) * 1099511628211ull; }
static void mix(b3Vec3 v) { mix(uint64_t(bits(v.x))); mix(uint64_t(bits(v.y))); mix(uint64_t(bits(v.z))); }
static void mix(const CharacterState& s) { mix(s.position); mix(s.velocity); mix(uint64_t(bits(s.yaw))); mix(uint64_t(s.grounded)); mix(uint64_t(s.ground)); mix(uint64_t(bits(s.groundTurn))); }
static void mix(const Pushes& p) { mix(uint64_t(p.size())); for (auto& x : p) { mix(uint64_t(x.body)); mix(x.point); mix(x.direction); mix(uint64_t(bits(x.speed))); mix(uint64_t(bits(x.maxImpulse))); } }
struct Bodies {
    b3WorldId w; std::vector<b3BodyId> all, moving, dynamic; uint32_t n = 0;
    b3BodyId add(b3BodyType type, b3Vec3 p, b3Quat q, uint64_t cat, uint32_t handle) {
        auto bd = b3DefaultBodyDef(); bd.type = type; bd.position = p; bd.rotation = q; bd.userData = (void*)uintptr_t(handle);
        (void)cat; auto b = b3CreateBody(w, &bd); all.push_back(b); return b;
    }
    b3ShapeDef def(uint64_t cat, bool sensor = false) { auto sd = b3DefaultShapeDef(); sd.filter.categoryBits = cat; sd.isSensor = sensor; sd.density = 100; return sd; }
};
static b3Quat turn(Dice& d, float most) {
    b3Vec3 a = b3Normalize({d.f(-1, 1), d.f(-1, 1), d.f(-1, 1)}); if (a.x == 0 && a.y == 0 && a.z == 0) a = {0, 1, 0};
    return b3NormalizeQuat(b3MakeQuatFromAxisAngle(a, d.f(-most, most)));
}
int main(int argc, char** argv) {
    int rounds = argc > 1 ? atoi(argv[1]) : 20; Dice d{uint64_t(argc > 2 ? atoi(argv[2]) : 1) * 7919};
    bool times = getenv("T"); double spent[4] = {}; long calls[4] = {};
    auto now = [] { return std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now().time_since_epoch()).count(); };
    for (int r = 0; r < rounds; ++r) {
        auto wd = b3DefaultWorldDef(); wd.gravity = {0, -10, 0}; Bodies B{b3CreateWorld(&wd), {}, {}, {}};
        uint32_t id = 0x10001;
        { auto b = B.add(b3_staticBody, {0, -0.5f, 0}, b3Quat_identity, 0, id++); auto sd = B.def(kCategoryStatic); auto hu = b3MakeBoxHull(30, 0.5f, 30); b3CreateHullShape(b, &sd, &hu.base); }
        int n = 5 + d.i(40);
        for (int i = 0; i < n; ++i) {
            int what = d.i(10); b3Vec3 p{d.f(-8, 8), d.f(-0.3f, 3), d.f(-8, 8)};
            bool level = d.i(3); b3Quat q = level ? b3MakeQuatFromAxisAngle({0, 1, 0}, d.f(-3, 3)) : turn(d, d.i(2) ? 0.8f : 3.f);
            uint32_t handle = id++ + (uint32_t(d.i(5)) << 16); b3Vec3 half{d.f(0.1f, 2), d.f(0.05f, d.i(2) ? 0.2f : 1.5f), d.f(0.1f, 2)};
            if (what < 5) { // steps, walls, slopes
                auto b = B.add(b3_staticBody, p, q, 0, handle); auto sd = B.def(kCategoryStatic, d.i(15) == 0);
                if (d.i(6) == 0) { b3Sphere s{{0, 0, 0}, half.x}; b3CreateSphereShape(b, &sd, &s); } else { auto hu = b3MakeBoxHull(half.x, half.y, half.z); b3CreateHullShape(b, &sd, &hu.base); }
            } else if (what < 7) {
                auto b = B.add(b3_kinematicBody, p, q, 0, handle); auto sd = B.def(d.i(4) ? kCategoryKinematic : kCategoryDynamic); auto hu = b3MakeBoxHull(half.x + 1, half.y, half.z + 1); b3CreateHullShape(b, &sd, &hu.base);
                b3Body_SetLinearVelocity(b, {d.f(-2, 2), d.f(-.5f, .5f), d.f(-2, 2)}); b3Body_SetAngularVelocity(b, d.i(3) ? b3Vec3{0, d.f(-2, 2), 0} : b3Vec3{d.f(-.3f, .3f), d.f(-2, 2), d.f(-.3f, .3f)});
                B.moving.push_back(b);
            } else if (what < 9) {
                auto b = B.add(b3_dynamicBody, p, q, 0, handle); auto sd = B.def(kCategoryDynamic); float s = d.f(0.15f, 0.6f);
                if (d.i(3) == 0) { b3Sphere sp{{0, 0, 0}, s}; b3CreateSphereShape(b, &sd, &sp); } else { auto hu = b3MakeBoxHull(s, s, s); b3CreateHullShape(b, &sd, &hu.base); }
            } else {
                p.y = 0; auto b = B.add(b3_kinematicBody, p, b3Quat_identity, 0, handle); auto sd = B.def(kCategoryCharacter); b3Capsule c{{0, .35f, 0}, {0, 1.45f, 0}, .35f}; b3CreateCapsuleShape(b, &sd, &c);
            }
        }
        for (int m = 0; m < 4; ++m) {
            CharacterParams p; if (d.i(2)) { p.radius = d.f(.2f, .6f); p.height = 2 * p.radius + d.f(.02f, 1.5f); p.stepHeight = d.i(4) ? d.f(0, std::min(p.height, .6f)) : 0; p.maxSlope = d.f(.2f, 1.3f); p.airControl = d.f(0, 1); p.jumpSpeed = d.i(5) ? d.f(2, 9) : 0; p.maxSpeed = d.f(5, 60); p.gravity = d.i(6) ? d.f(5, 30) : 0; }
            if (d.i(60) == 0) p.radius = d.i(2) ? NAN : -1; if (d.i(40) == 0) p.mask = kCategoryStatic;
            CharacterState st; st.position = {d.f(-7, 7), d.f(0, 4), d.f(-7, 7)};
            if (d.i(3) == 0 && !B.all.empty()) st.position = b3Body_GetPosition(B.all[d.i(int(B.all.size()))]);
            BodyHandle self = d.i(3) ? kNoBody : 0x30000u + uint32_t(d.i(70000));
            CharacterState at = st; b3Quat q = turn(d, 3); int kind = d.i(4); CharacterInput in;
            b3BodyId own = b3_nullBodyId; if (self != kNoBody) { own = B.add(b3_kinematicBody, st.position, b3Quat_identity, 0, self); auto sd = B.def(kCategoryCharacter); b3Capsule c = characterCapsule(CharacterParams{}); b3CreateCapsuleShape(own, &sd, &c); }
            for (int t = 0; t < 90; ++t) {
                if (d.i(12) == 0) { in.moveX = d.f(-1.2f, 1.2f); in.moveZ = d.f(-1.2f, 1.2f); in.yaw = d.f(-9, 9); in.run = d.i(2); in.jump = d.i(4) == 0; if (d.i(50) == 0) in.moveX = NAN; if (d.i(50) == 0) in.yaw = INFINITY; }
                CharacterInput use = d.i(2) ? in : in.quantized(); mix(uint64_t(bits(use.moveX))); mix(uint64_t(bits(use.yaw)));
                float dt = d.i(100) ? 1.f / 60 : d.f(-.01f, .12f); Pushes push; Pushes* out = d.i(3) ? &push : nullptr; bool ok = true;
                if (d.i(300) == 0) at.velocity.y = d.i(2) ? NAN : 500;
                double a = times ? now() : 0;
                if (kind < 2) stepCharacter(B.w, p, at, use, dt, out, self);
                else if (kind == 2) ok = stepCharacterOriented(B.w, p, at, use, dt, d.i(4) ? q : b3Quat{{0, 0, 0}, d.i(5) ? 1.0002f : 1.1f}, d.i(5) != 0, out, self);
                else ok = sweepCharacterVelocityOriented(B.w, p, at, {d.f(-6, 6), d.f(-6, 6), d.f(-6, 6)}, dt, d.i(3) ? q : b3Quat_identity, self);
                if (times) { spent[kind] += now() - a; ++calls[kind]; }
                uint64_t before = h; S[0]+=at.grounded; S[1]+=push.size(); S[2]+=at.groundTurn!=0; S[3]+=!ok; S[4]+=kind<2&&!validParams(p); S[5]+=bits(at.velocity.y)!=0; ++S[6]; mix(at); mix(push); mix(uint64_t(ok)); (void)before;
                printf("%s %016llx\n", kind < 2 ? "step" : kind == 2 ? "turned" : "sweep", (unsigned long long)h);
                if (self != kNoBody && b3IsValidVec3(at.position)) b3Body_SetTransform(own, at.position, b3Quat_identity);
                if (t % 3 == 0) b3World_Step(B.w, 1.f / 60, 2);
                h = 1469598103934665603ull;
            }
        }
        b3DestroyWorld(B.w);
    }
    for (int i = 0; i < 20000; ++i) { CharacterInput in; in.moveX = d.f(-1.3f, 1.3f); in.moveZ = d.i(9) ? d.f(-1, 1) : NAN; in.yaw = d.i(9) ? d.f(-40, 40) : d.f(-1e6f, 1e6f); in.jump = d.i(2); in.run = d.i(2);
        auto b = in.pack(); if (d.i(4) == 0) for (auto& x : b) x = uint8_t(d.i(256)); if (d.i(50) == 0) b.pop_back(); auto o = CharacterInput::unpack(b); uint64_t v = 0; for (auto x : b) v = v << 8 | x;
        printf("pack %llx %08x %08x %08x %d %d\n", (unsigned long long)v, bits(o.moveX), bits(o.moveZ), bits(o.yaw), o.jump, o.run); }
    if (getenv("S")) fprintf(stderr,"grounded %ld pushes %ld turned %ld refused %ld bad %ld moving %ld of %ld\n",S[0],S[1],S[2],S[3],S[4],S[5],S[6]);
    if (times) for (int k = 0; k < 4; ++k) fprintf(stderr, "%s%d %.0f\n", k < 2 ? "step" : k == 2 ? "turned" : "sweep", k, spent[k] / std::max(1L, calls[k]));
}
