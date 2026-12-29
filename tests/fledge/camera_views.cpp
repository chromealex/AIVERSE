// Cameras that draw into textures, and the settings of cameras: the order, cubes, eyes, portals, mirrors, headsets, parts of the screen, and blocks
// of JSON (engine/render/Camera*.h). The recorded results are those of the C++ before. NEMI_TIME=1 prints how long it takes.
#include "engine/render/CameraCaptureGraph.h"
#include "engine/render/CameraCompositor.h"
#include "engine/render/CameraHdrResolve.h"
#include "engine/render/CameraRenderScheduler.h"
#include "engine/render/CameraShoulder.h"
#include "engine/render/CameraTemporalPolicy.h"
#include "engine/render/CameraXrViews.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace nemi;
using namespace nemi::render;
static uint32_t gState = 1, gHash = 2166136261u;
static int gFailed = 0;
static uint32_t next() { return gState = gState * 1664525u + 1013904223u, gState >> 8; }
static int upTo(int n) { return int(next() % uint32_t(n)); }
static bool chance(int percent) { return upTo(100) < percent; }
static float some(float lo, float hi) { return lo + (hi - lo) * float(next() % 65536) / 65535.f; }
template <class T> static void put(T v) {
    uint8_t b[sizeof v];
    std::memcpy(b, &v, sizeof v);
    for (uint8_t x : b) gHash = (gHash ^ x) * 16777619u;
}
static void put(float v) { put(uint32_t(v == 0 ? 0 : std::bit_cast<uint32_t>(v))); }
static void put(float3 v) { put(v.x), put(v.y), put(v.z); }
static void expect(const char* what, uint32_t want) {
    if (gHash != want) ++gFailed, std::printf("FAIL %s: %08x, want %08x\n", what, gHash, want);
    gHash = 2166136261u;
}
template <class F> static void timed(const char* what, int n, F f) {
    if (!std::getenv("NEMI_TIME")) return;
    double best = 1e30;
    for (int k = 0; k < 7; ++k) {
        const auto t = std::chrono::steady_clock::now();
        for (int i = 0; i < n; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count() / n);
    }
    std::printf("%s %.3f us\n", what, best);
}
static volatile double gKeep;

static float3 place(float size) {
    float3 v;
    v.x = some(-size, size), v.y = some(-size, size), v.z = some(-size, size);
    return v;
}
static quat turned() {
    quat q;
    q.x = some(-1, 1), q.y = some(-1, 1), q.z = some(-1, 1), q.w = some(-1, 1);
    return q;
}
static void put(const Camera& c) {
    put(c.target), put(c.distance), put(c.pitch), put(c.yaw), put(c.fovY), put(c.ortho), put(c.zNear), put(c.zFar), put(c.usePose), put(c.position);
    put(c.rotation.x), put(c.rotation.y), put(c.rotation.z), put(c.rotation.w), put(c.lensShift.x), put(c.lensShift.y), put(c.jitter.x), put(c.designAspect);
    put(c.useFrustumTangents), put(c.frustumLeftTan), put(c.frustumUpTan), put(c.obliqueClip);
}
static void put(const CameraCaptureView& v) {
    put(v.camera), put(v.targetAssetKey), put(v.width), put(v.height), put(v.hdr), put(v.shadowBounds), put(v.shadowMin), put(v.shadowMax);
}
static Camera camera() {
    Camera c;
    c.target = place(20), c.distance = some(1, 40), c.pitch = some(-1.6f, 1.6f), c.yaw = some(-4, 4), c.fovY = some(.2f, 2);
    c.jitter = {.1f, .2f}, c.lensShift = {.3f, 0}, c.ortho = chance(20);
    if (chance(20)) c.orthoHalfHeightOverride = some(1, 9);
    if (chance(60)) {
        const float3 p = place(30);
        c.setPose(p, turned());
    }
    return c;
}

// ---- the order

static void worlds() {
    for (int run = 0; run < 400; ++run) {
        World world;
        std::vector<Entity> all;
        const int count = 1 + upTo(9);
        const auto dress = [&](Entity e) {
            CameraOutputComponent out;
            out.kind = CameraOutputKind(chance(3) ? 2 : chance(80));
            out.targetAssetKey = uint64_t(chance(4) ? 0 : chance(8) ? 1 + upTo(9) : 1000 + e.packed() % 4096);
            out.width = uint16_t(chance(5) ? 0 : 64 << upTo(2)), out.height = uint16_t(out.width == 0 && chance(70) ? 0 : 64);
            out.hdr = chance(30), out.depth = chance(90);
            world.add<CameraOutputComponent>(e, out);
            CameraUpdateComponent u;
            u.mode = CameraUpdateMode(upTo(5)), u.everyNFrames = uint16_t(upTo(4)), u.rateHz = uint16_t(upTo(60));
            world.add<CameraUpdateComponent>(e, u);
        };
        const auto wire = [&](Entity e) {
            CameraDependenciesComponent d;
            d.count = uint8_t(chance(3) ? 9 : chance(50) ? 0 : 1 + upTo(3));
            for (int k = 0; k < std::min<int>(d.count, 8); ++k) {
                const auto* o = world.tryGetConst<CameraOutputComponent>(all[size_t(upTo(int(all.size())))]);
                d.reads[size_t(k)] = chance(2) ? 0 : chance(3) ? 77 : o ? o->targetAssetKey : 5;
            }
            world.add<CameraDependenciesComponent>(e, d);
        };
        const auto make = [&] {
            const Entity e = world.create();
            CameraComponent c;
            c.priority = upTo(4) - 1, c.enabled = !chance(4);
            world.add<CameraComponent>(e, c);
            world.add<WorldTransform>(e, hierarchy_detail::root({}));
            if (chance(90)) dress(e);
            if (chance(5)) {
                CameraViewportComponent v;
                v.enabled = true;
                world.add<CameraViewportComponent>(e, v);
            }
            all.push_back(e);
        };
        for (int i = 0; i < count; ++i) make();
        for (const Entity e : all) if (chance(50)) wire(e);
        CameraRenderScheduler s;
        double now = 0;
        for (uint64_t frame = 1; frame < 14; ++frame) {
            now += some(-.01f, .1f);
            if (chance(10)) s.requestCapture(all[size_t(upTo(int(all.size())))]);
            if (chance(10)) s.markDirty(all[size_t(upTo(int(all.size())))]);
            if (chance(3)) s.forget(all[size_t(upTo(int(all.size())))]);
            if (chance(8)) {
                const Entity e = all[size_t(upTo(int(all.size())))];
                if (world.alive(e)) world.destroy(e);
                make();
            }
            if (chance(10) && world.alive(all[0])) {
                CameraOutputComponent out;
                if (const auto* had = world.tryGetConst<CameraOutputComponent>(all[0])) out = *had;
                out.hdr = !out.hdr;
                world.add<CameraOutputComponent>(all[0], out);
            }
            auto plan = s.buildPlan(world, frame, chance(2) ? NAN : now);
            // Cameras that share a texture were told in any order before.
            std::stable_sort(plan.diagnostics.begin(), plan.diagnostics.end(), [](const auto& a, const auto& b) {
                return a.reason == CameraPlanIssue::DuplicateOutput && b.reason == a.reason && a.entity.packed() < b.entity.packed();
            });
            put(plan.jobs.size());
            for (const auto& j : plan.jobs) {
                put(j.entity.packed()), put(j.priority);
                const bool drawn = !chance(10);
                s.acknowledge(j.entity, j.output, frame, now, drawn);
            }
            for (const auto& d : plan.diagnostics) put(d.entity.packed()), put(d.reason), put(d.targetAssetKey);
        }
    }
    expect("worlds", 0x7855c3a2);
}

static void pictures() {
    for (int run = 0; run < 3000; ++run) {
        std::vector<CameraCaptureNode> nodes(size_t(run % 500 == 0 ? 300 : 1 + upTo(12)));
        for (auto& n : nodes) {
            n.capture.targetAssetKey = uint64_t(chance(3) ? 0 : 1 + upTo(40)), n.capture.width = chance(2) ? 0 : 8, n.capture.height = 8;
            n.recursionDepth = uint8_t(upTo(chance(90) ? 4 : 7)), n.sampleCount = uint8_t(chance(2) ? 9 : chance(50) ? 0 : 1 + upTo(3));
        }
        for (auto& n : nodes)
            for (int k = 0; k < std::min<int>(n.sampleCount, 8); ++k) n.samples[size_t(k)] = chance(3) ? 0 : nodes[size_t(upTo(int(nodes.size())))].capture.targetAssetKey;
        const auto plan = makeCameraCaptureGraphPlan(nodes, unsigned(upTo(6)));
        for (const auto& v : plan.ordered) put(v.targetAssetKey);
        for (const auto& d : plan.diagnostics) put(d.targetKey), put(d.issue);
    }
    expect("pictures", 0x28a1c590);
}

// ---- views

static void views() {
    for (int i = 0; i < 20000; ++i) {
        const Camera c = camera();
        const float reach = chance(10) ? 0 : chance(3) ? INFINITY : some(1, 90);
        for (const auto& v : makeCubemapCameraViews(c, {1, 2, 3, 4, 5, 6}, 64, chance(50), reach)) put(v);
        const float ipd = some(-.1f, .3f), meet = some(-1, 9);
        for (const auto& v : makeStereoCameraViews(c, ipd, meet, {7, 8}, 32, 16)) put(v);
        const float3 n = chance(2) ? float3{} : place(1);
        put(makeMirrorCamera(c, n, some(-9, 9)));
        const float3 a = place(9), b = place(9), s{some(.5f, 2), 1, 1};
        const quat qa = qnormalize(turned()), qb = qnormalize(turned());
        put(makePortalCamera(c, mat4::trs(a, qa, s), mat4::trs(b, qb, {1, 1, 1})));
    }
    expect("views", 0x58792180);
    for (int i = 0; i < 20000; ++i) {
        CameraXrFrame f;
        for (auto& e : f.eyes) {
            e.position = place(3), e.orientation = chance(2) ? quat{0, 0, 0, 0} : turned(), e.targetAssetKey = uint64_t(1 + upTo(20)), e.width = chance(2) ? 0 : 9, e.height = 8;
            e.leftTan = some(-2, .05f), e.rightTan = some(-.05f, 2), e.downTan = some(-2, .05f), e.upTan = some(-.05f, 2), e.hdr = chance(50);
            if (chance(2)) e.position.y = NAN;
            if (chance(2)) e.upTan = INFINITY;
        }
        if (chance(2)) f.predictedDisplayTime = NAN;
        Camera c = camera();
        if (chance(3)) c.zNear = 0;
        std::array<CameraCaptureView, 2> out{};
        put(makeXrCameraViews(f, c, out)), put(out[0]), put(out[1]);
    }
    expect("headsets", 0x1919462d);
}

static void screens() {
    for (int i = 0; i < 60000; ++i) {
        CameraViewportComponent v;
        const auto part = [&](float lo, float hi) { return Real::fromRaw(int64_t(some(lo, hi) * double(Fixed::kOne))); };
        v.x = part(-.05f, .6f), v.y = part(-.05f, .6f), v.width = part(-.05f, .7f), v.height = part(-.05f, .7f), v.enabled = !chance(5);
        const int w = upTo(3000) - 20, h = upTo(2000) - 20;
        const auto r = cameraViewportRect(v, w, h);
        put(r.x), put(r.y), put(r.w), put(r.h);
        const float light = some(-1, chance(50) ? 1 : 90), stops = some(-9, 9);
        put(cameraHdrToSrgb(light, stops));
    }
    expect("screens", 0x71f37ce5);
    int jumps = 0;
    for (int i = 0; i < 60000; ++i) {
        EcsCameraView view;
        view.camera = camera();
        view.output.kind = CameraOutputKind(chance(50)), view.output.targetAssetKey = 5;
        const auto was = cameraSignature(view, 100, 100);
        Camera& c = view.camera;
        if (chance(20)) c = camera();
        const float3 step = place(chance(50) ? .1f : 2.f);
        c.target = c.target + step, c.position = c.position + step, c.fovY += some(-.1f, .1f), c.yaw += some(-.4f, .4f);
        if (chance(5)) c.usePose = !c.usePose;
        if (chance(5)) c.ortho = !c.ortho;
        if (chance(5)) view.output.hdr = true;
        if (chance(5)) view.output.targetAssetKey = 6;
        const bool over = invalidateCameraHistory(was, cameraSignature(view, chance(3) ? 0 : 100, 100));
        jumps += over, put(over);
    }
    put(jumps);
    expect("histories", 0xd1908387);
}

static void shoulders() {
    for (int run = 0; run < 300; ++run) {
        CameraShoulder s;
        s.enabled = !chance(3), s.left = chance(50);
        s.profile.distance = some(1, 8), s.profile.headingResponse = chance(40) ? some(1, 9) : 0.f;
        Camera c;
        float yaw = some(-2, 2), pitch = 0;
        float3 at = place(9);
        const float wall = some(.2f, 12);
        const bool open = chance(30);
        for (int f = 0; f < 60; ++f) {
            yaw += some(-.05f, .05f), pitch = some(-.2f, .2f), at = at + place(.2f);
            const auto sweep = [&](auto, auto, float most, float) { return chance(1) ? NAN : std::min(most, wall); };
            const float dt = chance(2) ? -1 : some(0, .05f), look = some(-9, 9);
            const lib::gameplay::camera::SweepQuery query = open ? lib::gameplay::camera::SweepQuery{} : sweep;
            put(run % 2 ? s.evaluate(at, yaw, pitch, dt, query, c) : s.evaluateHeading(at, yaw, look, pitch * 9, chance(60), dt, query, c));
            put(c), put(s.state.yaw), put(s.state.distance);
        }
    }
    expect("shoulders", 0xcb2ceba6);
}

// ---- settings

static std::string number() {
    char text[32];
    const float v = some(-20, 200);
    std::snprintf(text, sizeof text, upTo(3) ? "%.3f" : "%.0f", double(v));
    return text;
}
static std::string anything() { return chance(4) ? "\"ortho\"" : chance(4) ? "true" : chance(3) ? "null" : chance(2) ? "[1]" : number(); }
static std::string block(const std::vector<const char*>& keys) {
    if (chance(2)) return chance(50) ? "null" : "[3]";
    std::string out = "{";
    const auto add = [&](const std::string& key, const std::string& v) { out += (out.size() > 1 ? ", \"" : "\"") + key + "\": " + v; };
    if (chance(60)) {
        const auto names = cameraPresetNames();
        add("preset", chance(5) ? "\"none\"" : chance(3) ? "4" : "\"" + names[size_t(upTo(int(names.size())))] + "\"");
    }
    for (const char* k : keys) {
        if (!chance(35)) continue;
        const std::string key = k;
        const bool flag = key == "rotate" || key == "bounds" || key == "lockOffsetIfNoInput" || key == "fogFollow" || key == "invertY" || key == "enabled" || key == "left";
        if (flag) add(key, chance(5) ? anything() : chance(50) ? "true" : "false");
        else if (key == "projection") add(key, chance(10) ? anything() : chance(40) ? "\"ortho\"" : chance(70) ? "\"perspective\"" : "\"else\"");
        else if (key == "speedZoom") {
            std::string zoom = "{\"from\": " + anything();
            if (chance(70)) zoom += ", \"to\": " + anything();
            if (chance(70)) zoom += ", \"distance\": " + anything();
            if (chance(70)) zoom += ", \"smoothing\": " + anything();
            add(key, chance(5) ? anything() : zoom + "}");
        } else add(key, anything());
    }
    return out + "}";
}

static void settings() {
    for (const auto& name : cameraPresetNames()) {
        for (char c : name + cameraPresetBody(name) + cameraPresets()[name].dump(-1)) put(c);
    }
    put(cameraPresetBody("other").size());
    expect("presets", 0x2672e4f9);
    for (int i = 0; i < 6000; ++i) {
        const auto o = overheadCameraFrom(Json::parse("{\"camera\": " + block({"projection", "pitch", "yaw", "fov", "zoom", "zoomMin", "zoomMax", "pixelsPerCell", "designAspect", "rotate"}) + "}"));
        put(o.present), put(o.ortho), put(o.rotate), put(o.pitch), put(o.yaw), put(o.fovY), put(o.zoom), put(o.zoomMin), put(o.zoomMax), put(o.pixelsPerCell), put(o.designAspect);
        CameraFollowSettings f;
        for (int k = 0; k < 2; ++k)
            readCameraFollow(Json::parse(block({"pitch", "yaw", "distance", "minDistance", "maxDistance", "smoothing", "lookAhead", "aimLookAhead", "lookAheadSmoothing", "margin",
                                               "velocityLookAhead", "maxLookAhead", "fov", "speedZoom", "lockOffsetIfNoInput", "bounds", "fogFollow", "projection"})), f);
        put(f.pitch), put(f.yaw), put(f.distance), put(f.minDistance), put(f.maxDistance), put(f.smoothing), put(f.lookAhead), put(f.aimLookAhead), put(f.lookAheadSmoothing);
        put(f.speedFrom), put(f.speedTo), put(f.speedDistance), put(f.speedSmoothing), put(f.velocityLookAhead), put(f.maxLookAhead), put(f.margin), put(f.fov), put(f.projection);
        put(f.lockOffsetIfNoInput), put(f.bounds), put(f.fogFollow);
        const auto c = cameraChaseFrom(Json::parse(block({"distance", "height", "pitch", "lead", "fov", "near", "far"})));
        put(c.distance), put(c.height), put(c.pitch), put(c.lead), put(c.fovY), put(c.zNear), put(c.zFar);
        const auto l = cameraLookFrom(Json::parse(block({"sensitivity", "aimSensitivity", "pitchLimit", "fov", "near", "far", "invertY"})));
        put(l.sensitivity), put(l.aimSensitivity), put(l.pitchLimit), put(l.fovY), put(l.zNear), put(l.zFar), put(l.invertY);
        const auto s = CameraShoulder::from(Json::parse(block({"enabled", "left", "distance", "minDistance", "height", "offset", "radius", "fov"})));
        put(s.enabled), put(s.left), put(s.profile.distance), put(s.profile.minDistance), put(s.profile.height), put(s.profile.shoulder), put(s.profile.probeRadius), put(s.profile.fov);
    }
    bool refused = false;
    try {
        overheadCameraFrom(Json::parse("{\"camera\": {\"pitch\": 1e2}}"));
    } catch (const JsonError& e) {
        refused = std::strstr(e.what(), "plain decimal") != nullptr;
    }
    put(refused);
    expect("settings", 0x3561b934);
}

static void times() {
    World world;
    for (int i = 0; i < 4; ++i) {
        const Entity e = world.create();
        world.add<CameraComponent>(e, CameraComponent{});
        world.add<WorldTransform>(e, hierarchy_detail::root({}));
        if (i) world.add<CameraOutputComponent>(e, CameraOutputComponent{CameraOutputKind::Texture, uint64_t(i), 64, 64});
    }
    CameraRenderScheduler s;
    uint64_t frame = 1;
    timed("plan of 4 cameras", 20000, [&](int) {
        ++frame;
        const auto p = s.buildPlan(world, frame, double(frame));
        for (const auto& j : p.jobs) s.acknowledge(j.entity, j.output, frame, double(frame), true);
    });
    const Camera c = camera();
    timed("cube of views", 20000, [&](int) { gKeep = double(makeCubemapCameraViews(c, {1, 2, 3, 4, 5, 6}, 64)[3].camera.target.x); });
    timed("mirror", 20000, [&](int) { gKeep = double(makeMirrorCamera(c, {0, 1, 0}, 1).target.x); });
    const Json follow = Json::parse("{\"preset\": \"follow-speed\", \"distance\": 24}");
    CameraFollowSettings f;
    timed("settings of a camera", 5000, [&](int) { readCameraFollow(follow, f); });
    gKeep = double(f.distance);
}

int main() {
    worlds(), pictures(), views(), screens(), shoulders(), settings(), times();
    if (!gFailed) std::puts("cameras for textures and their settings: as before");
    return gFailed;
}
