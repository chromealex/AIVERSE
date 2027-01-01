// Cameras: over the ground, on a boom, on rails, shaken, over a planet, on rigs, and their lenses (engine/render/Camera*.h,
// engine/gameplay/Camera.h, ThirdPersonCamera.h). The recorded results are those of the C++ before.
#include "engine/gameplay/Camera.h"
#include "engine/render/CameraDirector.h"
#include "engine/render/CameraEdgeScroll.h"
#include "engine/render/CameraLensPhysics.h"
#include "engine/render/CameraSphereOrbit.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <memory>
using namespace nemi;
using namespace nemi::render;
namespace boom = nemi::lib::gameplay::camera;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % n);
}
static bool chance(uint32_t percent) { return below(100) < percent; }
static float real(double lo, double hi) { return float(lo + (hi - lo) * (below(1u << 24u) / double(1u << 24u))); }

static uint32_t hash = 2166136261u;
static FILE* dump;
static void add(double v) {
    if (dump) std::fprintf(dump, "%.17g\n", v);
    uint64_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 8);
    if (v != v) bits = 1;
    for (int i = 0; i < 8; ++i) hash = (hash ^ uint32_t((bits >> (8 * i)) & 255u)) * 16777619u;
}
static void add(float3 v) { add(v.x), add(v.y), add(v.z); }
static void add(quat q) { add(q.x), add(q.y), add(q.z), add(q.w); }
static void add(boom::V3 v) { add(v.x), add(v.y), add(v.z); }
static uint32_t taken(const char* what) {
    if (dump) std::fprintf(dump, "# %s\n", what);
    const uint32_t out = hash;
    hash = 2166136261u;
    return out;
}
static int failed = 0;
static void expect(const char* what, uint32_t is, uint32_t want) {
    if (is != want) std::printf("FAIL %s: %08x, want %08x\n", what, is, want), failed = 1;
}


// Randoms are taken one after the other: the order of arguments is not the same everywhere.
static float3 place(float size) {
    const float x = real(-size, size), y = real(-size, size), z = real(-size, size);
    return {x, y, z};
}
static Real exact(double v) { return Real::fromRaw(int64_t(v * double(Fixed::kOne))); }
static Real fixed(double lo, double hi) { return exact(real(lo, hi)); }
static Vec3 fixedPlace(double size) {
    const Real x = fixed(-size, size), y = fixed(-size, size), z = fixed(-size, size);
    return {x, y, z};
}

static void add(const Camera& c) {
    add(c.target), add(c.distance), add(c.pitch), add(c.yaw), add(c.fovY), add(c.minDistance), add(c.maxDistance), add(c.ortho), add(c.zNear), add(c.zFar);
    add(c.usePose), add(c.position), add(c.rotation), add(c.orthoHalfHeightOverride), add(c.designAspect);
}

// ---- Over the ground ----

static CameraFollowSettings followSettings() {
    CameraFollowSettings c;
    c.pitch = real(0, 100), c.yaw = real(-500, 500), c.distance = real(.5, 60), c.minDistance = real(0, 40), c.maxDistance = real(10, 90);
    c.smoothing = chance(20) ? 0 : real(0, 15);
    c.lookAhead = real(0, 5), c.aimLookAhead = real(0, 4), c.lookAheadSmoothing = chance(20) ? 0 : real(0, 8);
    c.lockOffsetIfNoInput = chance(50);
    if (chance(60)) c.speedFrom = real(0, 8), c.speedTo = real(0, 25), c.speedDistance = real(5, 90), c.speedSmoothing = chance(20) ? 0 : real(0, 4);
    if (chance(50)) c.velocityLookAhead = real(-.2, 1);
    if (chance(50)) c.maxLookAhead = real(-1, 6);
    c.bounds = chance(70), c.margin = real(0, 20);
    if (chance(50)) c.fov = real(-10, 140);
    c.projection = CameraFollowSettings::Projection(below(3));
    c.fogFollow = chance(70);
    return c;
}

static void ground() {
    for (int i = 0; i < 40000; ++i) {
        boom::Pose p{real(-90, 90), real(-90, 90), real(-5, 90), real(-900, 900), real(-20, 120)}, to = p;
        if (chance(80)) to.x = real(-90, 90), to.yaw = real(-900, 900), to.zoom = real(-5, 90), to.pitch = real(-20, 120);
        boom::Limits l;
        if (chance(60)) l.minX = real(-80, 20), l.maxX = real(-20, 80), l.minZ = real(-80, 0), l.maxZ = real(0, 80), l.minZoom = real(-1, 30), l.maxZoom = real(10, 80);
        if (chance(3)) p.x = NAN;
        if (chance(3)) l.maxZ = INFINITY;
        if (chance(50)) add(boom::constrain(p, l));
        const float dt = chance(3) ? -1 : real(0, .2), response = chance(3) ? NAN : real(0, 20);
        add(boom::advance(p, to, l, dt, response));
        add(p.x == p.x ? p.x : 0), add(p.z), add(p.zoom), add(p.yaw), add(p.pitch);
    }
    expect("poses within limits", taken("poses"), 0xe018e490);
    for (int i = 0; i < 1500; ++i) {
        CameraFollowSettings c = followSettings();
        finishCameraFollow(c);
        add(c.pitch), add(c.yaw), add(c.fov), add(c.minDistance), add(c.maxDistance), add(c.velocityLookAhead), add(c.maxLookAhead), add(cameraFogScale(c));
        CameraFollow follow;
        Camera cam;
        if (chance(20)) cam.ortho = true;
        CameraFollowInput in;
        in.focus = place(60);
        in.moveLookAhead = chance(70), in.focusHeight = chance(40);
        if (chance(70)) in.mapW = real(5, 120), in.mapH = real(5, 120), in.mapX = real(-60, 10), in.mapZ = real(-60, 10);
        float vx = real(-20, 20), vz = real(-20, 20);
        for (int f = 0; f < 90; ++f) {
            in.dt = below(20) == 0 ? 0 : real(.004, .05);
            if (below(200) == 0) in.dt = -1;
            if (below(20) == 0) vx = real(-20, 20), vz = real(-20, 20);
            in.focus.x += vx * in.dt, in.focus.z += vz * in.dt;
            if (below(60) == 0) in.focus = place(60);
            in.haveFocus = below(15) != 0;
            in.aiming = chance(20);
            if (chance(30)) in.moveX = real(-1, 1), in.moveZ = real(-1, 1), in.aimX = real(-1, 1), in.aimZ = real(-1, 1);
            else if (chance(40)) in.moveX = in.moveZ = 0;
            if (below(10) == 0) cam.distance *= real(.7, 1.4);
            if (below(400) == 0) follow.reset();
            follow.update(c, in, cam);
            add(cam), add(follow.speed());
        }
    }
    expect("a camera that follows", taken("follow"), 0x94d5a210);
    for (int i = 0; i < 20000; ++i) {
        CameraOverhead c;
        c.present = !chance(5), c.ortho = chance(50);
        c.pitch = real(.1, 1.5), c.yaw = real(-3, 3), c.fovY = real(.1, 2);
        if (chance(50)) c.zoom = real(-1, 60);
        if (chance(50)) c.zoomMin = real(-1, 20);
        if (chance(50)) c.zoomMax = real(-1, 80);
        if (chance(50)) c.pixelsPerCell = real(0, 60);
        if (chance(30)) c.designAspect = real(0, 2);
        if (c.zoomMin > 0 && c.zoomMax > 0 && c.zoomMax < c.zoomMin) c.zoomMax = c.zoomMin; // the limits of a game are in order
        Camera cam;
        const float height = chance(5) ? 0 : real(100, 2000);
        add(applyOverheadCamera(c, cam, height)), add(cam), add(overheadDistanceFor(c, 18));
        cam.distance = real(1, 500);
        cameraClipPlanes(cam);
        add(cam.zNear), add(cam.zFar);
    }
    expect("a camera from above", taken("overhead"), 0x952a566f);
    for (int i = 0; i < 400; ++i) {
        CameraEdgeScroll s{real(0, 40), chance(30) ? 0 : real(0, .5), real(0, 3)};
        EdgeScrollPointer pointer;
        const float w = real(20, 400), h = real(20, 400);
        float x = 0, y = 0;
        for (int f = 0; f < 60; ++f) {
            if (below(8) == 0) x = real(-5, w + 5), y = real(-5, h + 5);
            const float dt = chance(5) ? 0 : real(0, .1);
            const float2 v = pointer.sample(s, x, y, w, h, dt, !chance(2));
            add(v.x), add(v.y);
        }
    }
    expect("edges of the screen", taken("edges"), 0x439dac39);
}

// ---- On a boom ----

static boom::BoomProfile boomProfile() {
    boom::BoomProfile p;
    p.distance = real(.5, 8), p.minDistance = real(.1, .5), p.height = real(-1, 3), p.shoulder = chance(20) ? 0 : real(0, 1.5), p.probeRadius = real(0, .5);
    if (chance(50)) p.minPitch = real(-85, -5), p.maxPitch = real(5, 85);
    p.pullInResponse = real(5, 60), p.pushOutResponse = real(1, 9), p.recenterAfter = real(0, 1), p.recenterResponse = chance(20) ? 0 : real(0, 5), p.fov = real(20, 110);
    if (chance(50)) p.headingResponse = real(0, 9);
    p.returnWhileMoving = chance(50), p.pitch = real(-90, 90);
    if (chance(4)) p.fov = 190;
    if (chance(2)) p.minDistance = 90;
    return p;
}

static void booms() {
    for (int i = 0; i < 2500; ++i) {
        const boom::BoomProfile base = boomProfile();
        add(boom::valid(base));
        boom::ProfileStack stack;
        stack.blendSeconds = chance(20) ? 0 : real(0, 1);
        boom::BoomState s;
        boom::BoomInput in;
        in.targetYaw = real(-400, 400);
        const float wall = real(.05, 9), side = real(.05, 2);
        const boom::SweepQuery sweep = [&](boom::V3 from, boom::V3 along, float most, float radius) {
            add(from), add(along), add(most), add(radius);
            return below(300) == 0 ? NAN : most > 2 ? std::min(most, wall + from.x * .1f) : std::min(most, side);
        };
        for (int f = 0; f < 70; ++f) {
            if (below(30) == 0) {
                const uint32_t id = below(4);
                add(boom::pushProfile(stack, s, base, id, boomProfile()));
            }
            if (below(40) == 0) add(boom::popProfile(stack, s, base, below(4)));
            in.target = {real(-20, 20), real(-2, 2), real(-20, 20)};
            in.targetYaw += real(-9, 9);
            in.lookYaw = chance(30) ? real(-20, 20) : 0, in.lookPitch = chance(30) ? real(-20, 20) : 0;
            in.dt = below(80) == 0 ? 2 : real(0, .1);
            in.swapShoulder = below(20) == 0, in.moving = chance(60);
            boom::BoomPose out;
            const bool open = i % 5 == 0;
            const bool good = boom::updateBoom(s, base, stack, in, open ? boom::SweepQuery{} : sweep, out);
            add(good);
            if (good) add(out.eye), add(out.pivot), add(out.lookAt), add(out.distance), add(out.fov), add(out.occluded);
            add(s.yaw), add(s.pitch), add(s.distance), add(s.idle), add(s.shoulderSign), add(s.blend), add(s.heading), add(s.orbit), add(s.from.distance);
        }
        add(boom::effective(s, stack, base).shoulder), add(boom::forwardFrom(s.yaw, s.pitch)), add(boom::wrapDegrees(in.targetYaw));
    }
    expect("a camera on a boom", taken("booms"), 0xff814c99);
    for (int i = 0; i < 300; ++i) {
        CameraShoulder s;
        s.enabled = chance(95), s.left = chance(50);
        s.profile.distance = real(1, 6), s.profile.headingResponse = i & 1 ? real(1, 9) : 0;
        const float wall = real(.3, 8);
        const boom::SweepQuery sweep = [&](boom::V3, boom::V3, float most, float) { return below(200) == 0 ? -1.f : std::min(most, wall); };
        Camera cam;
        for (int f = 0; f < 60; ++f) {
            const float3 at = place(9);
            const float yaw = real(-2, 2), pitch = real(-.3, .3), dt = real(0, .1);
            const bool good = i & 1 ? s.evaluateHeading(at, yaw, pitch * 9, pitch, chance(50), dt, sweep, cam) : s.evaluate(at, yaw, pitch, dt, sweep, cam);
            add(good), add(cam);
        }
    }
    expect("over a shoulder", taken("shoulders"), 0x49f6cfc3);
}

// ---- On rails ----

static CameraRailComponent rail() {
    CameraRailComponent r;
    r.count = uint8_t(below(11));
    for (Vec3& p : r.points) p = fixedPlace(chance(10) ? .001 : 30);
    if (chance(10)) for (Vec3& p : r.points) p = r.points[0];
    if (chance(20)) r.points[2] = r.points[1];
    r.duration = chance(3) ? 0_fx : fixed(.1, 20);
    r.loop = chance(40), r.constantSpeed = chance(50);
    r.interpolation = CameraRailInterpolation(below(2)), r.ease = CameraRailEase(below(2));
    if (chance(20)) r.interpolation = CameraRailInterpolation::Linear, r.constantSpeed = false, r.ease = CameraRailEase::None;
    return r;
}

static CameraShakeComponent shaking() {
    CameraShakeComponent s;
    s.positionAmplitude = fixed(0, 2), s.rotationAmplitude = fixed(0, .3), s.frequency = fixed(.1, 40), s.startTime = fixed(-3, 5), s.duration = fixed(-.2, 9);
    s.style = CameraShakeStyle(below(2)), s.seed = below(0xffffffffu), s.fadeExponent = chance(40) ? 1_fx : fixed(-1, 4);
    return s;
}

static void rails() {
    for (int i = 0; i < 6000; ++i) {
        const CameraRailComponent r = rail();
        add(cameraRailSegments(r));
        for (int k = 0; k < 12; ++k) {
            const double t = below(100) == 0 ? double(INFINITY) : double(real(-3, 40));
            const CameraRailSample s = cameraRailSample(r, t);
            add(s.valid), add(s.position), add(s.tangent);
            if (t < 100) add(cameraRailPosition(r, t));
        }
    }
    expect("rails", taken("rails"), 0x27e19e6c);
    for (int i = 0; i < 6000; ++i) {
        const CameraShakeComponent s = shaking();
        for (int k = 0; k < 10; ++k) {
            const CameraShakeOffset o = cameraShakeOffset(s, real(-4, 12));
            add(o.active), add(o.position), add(o.rotation);
        }
    }
    expect("shaking", taken("shakes"), 0x40d31586);
}

// ---- Over a planet ----

static void planets() {
    for (int i = 0; i < 700; ++i) {
        CameraSphereOrbit o;
        SphereOrbitInput in;
        in.center = place(300), in.radius = real(1, 200), in.ground = real(-2, 9), in.systemCenter = place(300), in.systemExtent = real(4, 3000);
        const float3 to = chance(5) ? float3{} : place(1), hint = chance(5) ? to : place(1);
        o.place(to, hint);
        o.distance = real(1, 5000), o.pitch = real(0, 1.6), o.minDistance = real(1, 9), o.fovY = real(.3, 1.5);
        for (int f = 0; f < 60; ++f) {
            const float a = real(-60, 60), b = real(-60, 60);
            switch (below(12)) {
                case 0: o.pan(a, b, chance(5) ? 0 : 900); break;
                case 1: o.move(a, b); break;
                case 2: o.zoom(real(.3, 3)); break;
                case 3: o.rotate(real(-1, 1)); break;
                case 4: o.setDir(chance(10) ? o.dir() : place(1)); break;
                case 5: o.beginTransition(), in.center = place(300), in.radius = real(1, 200); break;
                case 6: o.zoom(chance(50) ? .01f : 90.f); break;
                case 7: o.pitch = real(-.1, 1.7); break;
                default: break;
            }
            const float dt = below(20) == 0 ? 0 : real(0, .1);
            o.update(in, dt);
            const SphereViewFrame& v = o.frame();
            add(v.origin), add(v.right), add(v.up), add(v.back), add(o.camera()), add(o.dir()), add(o.forward()), add(o.inTransition());
            add(o.sphereBlend()), add(o.systemBlend()), add(o.maxDistance()), add(o.distance);
        }
    }
    expect("over a planet", taken("planets"), 0xa737ef8a);
}

// ---- Lens, looks ----

static void lenses() {
    for (int i = 0; i < 30000; ++i) {
        CameraLensValues v;
        v.focalMm = real(8, 400), v.sensorHeightMm = real(4, 60), v.fNumber = real(.9, 32), v.focusMetres = chance(10) ? real(0, .2) : real(.1, 200);
        v.shutterSeconds = real(.0001, 1), v.iso = real(25, 6400), v.cocMm = chance(60) ? 0 : real(0, .1);
        if (chance(3)) v.iso = 0;
        if (chance(3)) v.cocMm = NAN;
        if (chance(3)) v.focusMetres = INFINITY;
        add(cameraLensValuesValid(v)), add(cameraLensExposureStops(v, real(-2, 2)));
        const auto d = cameraLensDepthOfField(v, int(below(3000)) - 20);
        if (d.valid) add(d.nearMetres), add(d.farMetres), add(d.hyperfocalMetres), add(d.blurRadiusAtInfinityPx), add(d.farInfinite);
        const float range = real(1, 900), blur = real(1, 40);
        const auto p = cameraLensDofPass(d, range, blur);
        add(d.valid), add(p.valid), add(p.focusDistance), add(p.focusRange), add(p.maxBlurPx);
    }
    expect("lenses", taken("lenses"), 0xf3dabe58);
    for (int i = 0; i < 30000; ++i) {
        const float3 from = place(20), to = chance(5) ? from : place(20);
        add(cameraLookRotation(from, chance(5) ? float3{from.x, to.y, from.z} : to));
        CameraChaseSettings s;
        s.distance = real(.1, 30), s.height = real(-2, 9), s.pitch = real(-1.4, 1.5), s.lead = real(-3, 9);
        const float turns = real(-9, 9), other = turns + real(-1.4, 5);
        add(chaseCamera(from, turns, s)), add(lerpTurns(turns, other, real(0, 1)));
        CameraLook look;
        look.settings.invertY = chance(50);
        for (int k = 0; k < 3; ++k) {
            const float dx = chance(2) ? NAN : real(-2000, 2000), dy = real(-900, 900);
            look.motion(dx, dy, chance(50));
        }
        add(look.yaw), add(look.pitch), add(look.camera(from));
    }
    expect("looks", taken("looks"), 0x1c0bd261);
}

// ---- Rigs ----

static Rotation turned() {
    const float3 axis = normalize(place(1));
    const quat q = quat::axisAngle(axis, real(-3, 3));
    return {exact(q.x), exact(q.y), exact(q.z), exact(q.w)};
}

static void rigs() {
    for (int i = 0; i < 1200; ++i) {
        World world;
        const Entity target = world.create(), eye = world.create();
        LocalTransform at{};
        at.position = fixedPlace(40), at.rotation = turned();
        world.add<WorldTransform>(target, hierarchy_detail::root(at));
        at.position = fixedPlace(40), at.rotation = turned();
        world.add<WorldTransform>(eye, hierarchy_detail::root(at));
        world.add<CameraComponent>(eye, CameraComponent{});
        CameraRigComponent rig;
        rig.mode = CameraRigMode(i % 8);
        rig.target = target, rig.offset = fixedPlace(4), rig.distance = fixed(-.5, 12), rig.yaw = fixed(-3, 3), rig.pitch = fixed(-1.2, 1.2);
        rig.smoothing = chance(20) ? 0_fx : fixed(0, 12), rig.trackTarget = chance(70), rig.enabled = !chance(5);
        world.add<CameraRigComponent>(eye, rig);
        if (rig.mode == CameraRigMode::Rail) world.add<CameraRailComponent>(eye, rail());
        if (rig.mode == CameraRigMode::Follow && chance(50)) {
            CameraFollowComponent f;
            f.distance = fixed(3, 30), f.velocityLookAhead = fixed(0, 1), f.speedTo = fixed(0, 9), f.speedDistance = fixed(5, 40), f.fov = chance(50) ? 0_fx : fixed(20, 90);
            f.bounds = chance(50), f.minX = -20_fx, f.minZ = -20_fx, f.maxX = 20_fx, f.maxZ = 20_fx;
            world.add<CameraFollowComponent>(eye, f);
        }
        if (rig.mode == CameraRigMode::Shoulder && chance(70)) {
            CameraShoulderComponent s;
            s.headingResponse = chance(50) ? 0_fx : fixed(0, 9), s.pitchSensitivity = fixed(0, 1), s.fov = chance(50) ? 0_fx : fixed(20, 90);
            world.add<CameraShoulderComponent>(eye, s);
        }
        if (chance(40)) world.add<CameraShakeComponent>(eye, shaking());
        if (chance(30)) {
            CameraLensComponent lens;
            lens.physicalFov = true, lens.focalLengthMm = fixed(10, 200);
            world.add<CameraLensComponent>(eye, lens);
        }
        CameraRigEvaluator all;
        double seconds = real(0, 4);
        const Vec3 origin = chance(50) ? Vec3{} : fixedPlace(100);
        for (int f = 0; f < 40; ++f) {
            const float dt = real(0, .1);
            seconds += dt;
            LocalTransform next{};
            next.position = fixedPlace(3), next.rotation = turned();
            world.get<WorldTransform>(target) = hierarchy_detail::root(next);
            EcsCameraView view;
            resolveEcsCamera(world, eye, view);
            all.shoulderLookX = real(-20, 20), all.shoulderLookY = real(-20, 20), all.shoulderMoving = chance(50);
            add(all.apply(world, view, seconds, dt, origin)), add(view.camera);
        }
    }
    expect("rigs", taken("rigs"), 0xf841cd50);
    for (int i = 0; i < 1500; ++i) {
        World world;
        std::vector<EcsCameraView> views(3);
        for (auto& v : views) {
            v.entity = world.create(), v.priority = int(below(5)), v.output.kind = chance(90) ? CameraOutputKind::Screen : v.output.kind;
            v.camera.target = place(20), v.camera.distance = real(1, 40), v.camera.yaw = real(-3, 3), v.camera.fovY = real(.3, 1.6), v.camera.ortho = chance(15);
            v.camera.zNear = real(.1, 1), v.camera.zFar = real(50, 2000);
            if (chance(50)) {
                const float3 to = place(30), from = place(30);
                v.camera.setPose(from, cameraLookRotation(from, to));
            }
        }
        CameraDirector director;
        director.setBlendDuration(chance(10) ? 0 : real(0, 1));
        for (int f = 0; f < 40; ++f) {
            if (below(10) == 0) views[below(3)].priority = int(below(9));
            if (below(60) == 0) director.cut();
            const float dt = below(50) == 0 ? -1 : real(0, .15);
            const auto out = director.evaluate(views, dt);
            add(out.valid), add(out.cut), add(out.blendWeight), add(double(out.source.packed())), add(out.camera);
        }
    }
    expect("from one camera to another", taken("directors"), 0xe9e43fcf);
}

// ---- Times ----

static double sink = 0;

template <class F> static void timed(const char* what, int n, F run) {
    double best = 1e30;
    for (int k = 0; k < 7; ++k) {
        const auto start = std::chrono::steady_clock::now();
        run();
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count() / n);
    }
    std::printf("%-44s %10.1f ns\n", what, best);
}

static void times() {
    CameraFollowSettings c;
    c.speedFrom = 4, c.speedTo = 16, c.speedDistance = 30, c.velocityLookAhead = .3f, c.maxLookAhead = 5;
    CameraFollow follow;
    Camera cam;
    CameraFollowInput in;
    in.mapW = in.mapH = 200, in.moveX = 1;
    timed("a frame that follows", 1000000, [&] {
        for (int i = 0; i < 1000000; ++i) in.focus.x = float(i & 255) * .3f, in.dt = .016f, follow.update(c, in, cam), sink += cam.target.x;
    });
    boom::BoomProfile base;
    base.headingResponse = 6;
    boom::BoomState s;
    boom::BoomPose pose;
    boom::BoomInput see;
    see.dt = .016f;
    const boom::ProfileStack stack;
    const boom::SweepQuery sweep = [](boom::V3, boom::V3, float most, float) { return most; };
    timed("a frame on a boom", 1000000, [&] {
        for (int i = 0; i < 1000000; ++i) see.targetYaw = float(i & 127), boom::updateBoom(s, base, stack, see, sweep, pose), sink += pose.eye.x;
    });
    CameraRailComponent r;
    r.count = 8, r.interpolation = CameraRailInterpolation::CatmullRom;
    for (int i = 0; i < 8; ++i) r.points[size_t(i)] = {Real::fromInt(i * 3), Real::fromInt(i & 1), Real::fromInt(i * i % 5)};
    timed("a place on a rail", 1000000, [&] { for (int i = 0; i < 1000000; ++i) sink += cameraRailSample(r, i * .001).position.x; });
    r.constantSpeed = true;
    timed("the same at an even speed", 50000, [&] { for (int i = 0; i < 50000; ++i) sink += cameraRailSample(r, i * .001).position.x; });
    r = {};
    r.count = 2, r.points[1] = {20_fx, 0_fx, 0_fx};
    timed("a straight rail", 2000000, [&] { for (int i = 0; i < 2000000; ++i) sink += cameraRailPosition(r, i * .001).x; });
    CameraShakeComponent shake;
    shake.positionAmplitude = 1_fx, shake.duration = 9000_fx, shake.style = CameraShakeStyle::Noise;
    timed("shaking", 2000000, [&] { for (int i = 0; i < 2000000; ++i) sink += cameraShakeOffset(shake, i * .001).position.x; });
    CameraSphereOrbit o;
    SphereOrbitInput ball;
    ball.radius = 60, ball.systemExtent = 900;
    timed("a frame over a planet", 1000000, [&] { for (int i = 0; i < 1000000; ++i) o.move(.1f, .1f), o.update(ball, .016f), sink += o.camera().zNear; });
    CameraLook look;
    timed("a move of the mouse", 4000000, [&] { for (int i = 0; i < 4000000; ++i) look.motion(float(i & 7), 1, false), sink += look.yaw; });
    timed("a camera of the eyes", 4000000, [&] { for (int i = 0; i < 4000000; ++i) look.yaw = float(i & 255) / 256.f, sink += look.camera({1, 2, 3}).target.x; });
    World world;
    const Entity target = world.create(), eye = world.create();
    world.add<WorldTransform>(target, hierarchy_detail::root({}));
    world.add<WorldTransform>(eye, hierarchy_detail::root({}));
    world.add<CameraComponent>(eye, CameraComponent{});
    CameraRigComponent rig;
    rig.target = target, rig.mode = CameraRigMode::Chase, rig.distance = 8_fx;
    world.add<CameraRigComponent>(eye, rig);
    EcsCameraView view;
    resolveEcsCamera(world, eye, view);
    CameraRigEvaluator all;
    timed("a rig of the scene", 1000000, [&] { for (int i = 0; i < 1000000; ++i) all.apply(world, view, i * .016, .016f), sink += view.camera.position.x; });
}

int main() {
    if (const char* path = std::getenv("NEMI_DUMP")) dump = std::fopen(path, "w");
    if (const char* time = std::getenv("NEMI_TIME"); time && *time == '1') {
        times();
        return sink == 1.5;
    }
    ground();
    booms();
    rails();
    planets();
    lenses();
    rigs();
    if (dump) std::fclose(dump);
    std::puts(failed ? "FAILED" : "ok");
    return failed;
}
