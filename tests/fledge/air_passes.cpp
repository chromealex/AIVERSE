// The sky of a planet, local fog and weather as passes over a picture (engine/render/PhysicalSky.h, LocalFog.h, WeatherVolumes.h): what they
// send to the graphics card and answer is that of the old C++. NEMI_TIME=1 prints how long it takes.
#include "engine/render/LocalFogData.h"
#include "engine/render/PhysicalSky.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/WeatherVolumes.h"
#include <bit>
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
static bool chance(int perThousand) { return upTo(1000) < perThousand; }
static float some(float lo, float hi) { return lo + (hi - lo) * float(next() % 65536) / 65535.f; }
static void mix(const void* p, size_t n) {
    for (size_t i = 0; i < n; ++i) gHash = (gHash ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
}
static void put(float v) {
    if (v == 0) v = 0;
    if (std::isnan(v)) v = NAN;
    mix(&v, 4);
}
static void put(double v) { put(float(v)), put(float(v - double(float(v)))); }
static void put(int v) { mix(&v, 4); }
static void put(float3 v) { put(v.x), put(v.y), put(v.z); }
static void put(const std::string& s) { put(int(s.size())), mix(s.data(), s.size()); }
static void expect(const char* what, uint32_t want) {
    if (gHash != want) ++gFailed, std::printf("FAIL %s: %08x, want %08x\n", what, gHash, want);
    gHash = 2166136261u;
}
static volatile double gKeep;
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

// Notes what a pass sends.
struct Recorder final : gfx::Device {
    gfx::DeviceInfo about;
    std::string error;
    uint32_t made = 100;
    int slots = 16;
    bool noted = true;
    const gfx::DeviceInfo& info() const override { return about; }
    const std::string& lastError() const override { return error; }
    int maxFragmentTextureSlots() const override { return slots; }
    bool supportsRenderTargetPasses() const override { return true; }
    gfx::BufferHandle createBuffer(const gfx::BufferDesc&) override { return {++made}; }
    void updateBuffer(gfx::BufferHandle, const void* p, size_t n, size_t) override { floats(p, n); }
    void destroyBuffer(gfx::BufferHandle) override {}
    gfx::TextureHandle createTexture(const gfx::TextureDesc& t) override { return note(t.width), note(t.height), gfx::TextureHandle{++made}; }
    void updateTexture(gfx::TextureHandle, int, int, int, int, const void*, int) override {}
    void destroyTexture(gfx::TextureHandle) override {}
    gfx::ShaderHandle createShader(const gfx::ShaderDesc&) override { return {++made}; }
    void destroyShader(gfx::ShaderHandle) override {}
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc&) override { return {++made}; }
    void destroyPipeline(gfx::PipelineHandle) override {}
    void beginFrame(int, int) override {}
    void endFrame() override {}
    void beginPass(const gfx::PassDesc& p) override { note(int(p.colorTarget.id)), note(int(p.depthTarget.id)); }
    void endPass() override {}
    void setViewport(const gfx::Rect&) override {}
    void setScissor(const gfx::Rect&) override {}
    void setPipeline(gfx::PipelineHandle p) override { note(int(p.id)); }
    void setVertexBuffer(gfx::BufferHandle b, size_t) override { note(int(b.id)); }
    void setIndexBuffer(gfx::BufferHandle, size_t) override {}
    void setTexture(int i, gfx::TextureHandle t) override { note(i), note(int(t.id)); }
    void setUniforms(int, const void* p, size_t n) override { floats(p, n); }
    void draw(uint32_t n, uint32_t) override { note(int(n)); }
    void drawIndexed(uint32_t, uint32_t, int32_t, uint32_t) override {}
    void note(int v) { if (noted) put(v); }
    void floats(const void* p, size_t n) {
        if (!noted) return;
        put(int(n));
        for (size_t i = 0; i < n / 4; ++i) put(static_cast<const float*>(p)[i]);
    }
};

static const float kBad[]{NAN, INFINITY, -INFINITY, 1e30f, -1e30f, -1.f, 0.f};
// Mostly inside the range, sometimes outside, seldom no number.
static float odd(float lo, float hi) {
    if (chance(12)) return kBad[upTo(7)];
    const float far = (hi - lo) * .3f, low = chance(100) ? lo - far : lo, high = chance(100) ? hi + far : hi;
    return some(low, high);
}
static float3 odd3(float lo, float hi) {
    float3 v;
    v.x = odd(lo, hi), v.y = odd(lo, hi), v.z = odd(lo, hi);
    return v;
}
static float3 some3(float lo, float hi) {
    float3 v;
    v.x = some(lo, hi), v.y = some(lo, hi), v.z = some(lo, hi);
    return v;
}

static PostFrame frame(float high) {
    PostFrame f;
    f.cameraPos = some3(-3000, 3000), f.cameraPos.y = some(0, high);
    const float3 to = f.cameraPos + some3(-1, 1);
    const float angle = some(.5f, 1.4f), wide = some(1, 2);
    const mat4 view = mat4::lookAt(f.cameraPos, to, {0, 1, 0}), lens = mat4::perspective(angle, wide, .1f, 5000, false);
    f.viewProj = lens * view;
    if (chance(500)) f.hasRelativeViewProj = true, f.relativeViewProj = lens * mat4::lookAt({}, to - f.cameraPos, {0, 1, 0});
    f.lightViewProj = mat4::lookAt(some3(-10, 10), {0, 0, 0}, {0, 1, 0});
    f.lighting.sunDir = some3(-1, 1);
    if (chance(700)) f.lighting.sunDir.y = std::abs(f.lighting.sunDir.y);
    f.lighting.sunColor = some3(0, 1.2f), f.lighting.skyColor = some3(0, 1), f.lighting.sunIntensity = some(-.1f, 3);
    f.width = 1 + upTo(2600), f.height = 1 + upTo(1500);
    if (chance(500)) f.sunShadow = {7};
    if (chance(500)) f.resolvedJitter.x = some(-.001f, .001f), f.resolvedJitter.y = chance(50) ? NAN : some(-.001f, .001f);
    return f;
}
static void shape(Recorder& d) {
    d.about.backend = chance(150) ? gfx::Backend::GLES3 : gfx::Backend::GL33;
    d.about.renderTargetFlipY = chance(500), d.about.clipDepthZeroToOne = chance(500);
}
static double clockTime() { return chance(20) ? double(NAN) : chance(100) ? 1e7 * some(0, 1) : double(some(-1, 5000)); }

static void put(const PhysicalSkySettings& s) {
    for (float v : {s.metersPerUnit, s.seaLevel, s.rayleigh, s.mie, s.sunRadiance, s.cloudBase, s.cloudThickness, s.cloudScale, s.coverage, s.extinction, s.anisotropy, s.windX, s.windZ, s.haze,
                    s.rayDistance, s.starBrightness, s.starDensity, s.twinkle, s.milkyWay, s.nightGlow, s.latitude, s.north, s.starRotation, s.moonPhase, s.moonSize, s.moonBrightness, s.moonTilt,
                    s.planetRadius, s.atmosphereHeight, s.rayleighHeight, s.mieHeight, s.mieTint[0], s.mieTint[1], s.mieTint[2], s.groundAlbedo[0], s.groundAlbedo[1], s.groundAlbedo[2]})
        put(v);
    for (bool b : {s.enabled, s.clouds, s.godRays, s.stars, s.moon}) put(int(b));
}
static PhysicalSkySettings sky() {
    PhysicalSkySettings s;
    const auto maybe = [](float& v, float lo, float hi) { if (chance(400)) v = odd(lo, hi); };
    maybe(s.metersPerUnit, .001f, 2), maybe(s.seaLevel, -500, 500), maybe(s.rayleigh, 0, 8), maybe(s.mie, 0, 8), maybe(s.sunRadiance, 0, 100), maybe(s.cloudBase, 100, 15000);
    maybe(s.cloudThickness, 100, 8000), maybe(s.cloudScale, 100, 50000), maybe(s.coverage, 0, 1), maybe(s.extinction, 0, .1f), maybe(s.anisotropy, -.9f, .9f), maybe(s.windX, -200, 200);
    maybe(s.windZ, -200, 200), maybe(s.haze, 0, .002f), maybe(s.rayDistance, 1, 50000), maybe(s.starBrightness, 0, 20), maybe(s.starDensity, 0, 4), maybe(s.twinkle, 0, 4), maybe(s.milkyWay, 0, 8);
    maybe(s.nightGlow, 0, 10), maybe(s.latitude, -90, 90), maybe(s.north, -360, 360), maybe(s.starRotation, -360, 360), maybe(s.moonPhase, 0, 1), maybe(s.moonSize, .2f, 8);
    maybe(s.moonBrightness, 0, 20), maybe(s.moonTilt, -30, 30), maybe(s.planetRadius, 1e5f, 1e8f), maybe(s.atmosphereHeight, 1000, 2e6f), maybe(s.rayleighHeight, 100, 2e5f), maybe(s.mieHeight, 10, 5e4f);
    for (float& v : s.mieTint) maybe(v, 0, 1);
    for (float& v : s.groundAlbedo) maybe(v, 0, 1);
    s.enabled = !chance(50), s.clouds = !chance(200), s.godRays = !chance(200), s.stars = !chance(200), s.moon = !chance(200);
    return s;
}
static std::string number() {
    char text[40];
    std::snprintf(text, sizeof text, "%.5g", double(some(-3, 3)) * std::pow(10., upTo(8) - 3));
    return text;
}
static std::string anything() {
    switch (upTo(9)) {
    case 0: return "true";
    case 1: return "false";
    case 2: return "\"text\"";
    case 3: return "null";
    case 4: return "[1, 0.5, 0.25]";
    case 5: return "[1, \"a\", 2]";
    case 6: return "{\"a\": 1}";
    default: return number();
    }
}
static std::string block() {
    static const char* kKeys[]{"enabled", "clouds", "godRays", "stars", "moon", "metersPerUnit", "seaLevel", "rayleigh", "mie", "sunRadiance", "cloudBase", "cloudThickness", "cloudScale", "coverage", "extinction", "anisotropy", "windX",
        "windZ", "haze", "rayDistance", "starBrightness", "starDensity", "twinkle", "milkyWay", "nightGlow", "latitude", "north", "starRotation", "moonPhase", "moonSize", "moonBrightness", "moonTilt", "planetRadius", "atmosphereHeight",
        "rayleighHeight", "mieHeight", "mieTint", "groundAlbedo", "typo", "Mie", "wind\\u0058"};
    if (chance(60)) return "{}";
    if (chance(60)) return "{\"physicalSky\": " + anything() + "}";
    std::string s = "{\"physicalSky\": {";
    for (int i = upTo(9); i >= 0; --i) {
        const int k = upTo(41);
        s += std::string("\"") + kKeys[k] + "\": ";
        s += chance(150) ? anything() : k < 5 ? (chance(500) ? "true" : "false") : k == 36 || k == 37 ? "[" + number() + ", 0.5, 1]" : number();
        if (i) s += ", ";
    }
    return s + "}}";
}

static void skies() {
    for (int i = 0; i < 3000; ++i) {
        const std::string first = block(), second = block();
        std::vector<std::string> wrong{"before"};
        put(parsePhysicalSky(Json::parse(first), Json::parse(second), &wrong));
        for (const auto& w : wrong) put(w);
        const PhysicalSkySettings s = sky(), t = sanitizePhysicalSky(s);
        put(t);
        const float3 sun = some3(-1, 1), way = some3(-1, 1), axis = normalize(way);
        const float angle = some(-7, 7), high = some(-10, 20000);
        const bool raw = chance(500), none = chance(20);
        const auto c = evaluatePhysicalSkyCelestial(raw ? s : t, none ? float3{} : sun);
        put(c.pole), put(c.axisX), put(c.axisY), put(c.moonDir), put(c.moonIllumination), put(c.moonRadius);
        put(physicalSkyRotate(sun, axis, angle));
        const int steps = upTo(20), light = upTo(7);
        put(physicalSkyRadiance(t, sun, way, high, steps, light));
        const auto b = physicalSkyBudget(upTo(6) - 1);
        put(b.atmosphereSteps), put(b.cloudSteps), put(b.lightSteps), put(b.raySteps);
    }
    expect("settings and light of the sky", 0x26c70ba2);
    int shafts = 0;
    for (int i = 0; i < 400; ++i) {
        PhysicalSky pass;
        Recorder d;
        shape(d);
        const PhysicalSkySettings s = sky();
        PostFrame f = frame(3000);
        double seconds = clockTime();
        for (int k = 0; k < 6; ++k) {
            const uint32_t before = d.made;
            float2 moved;
            moved.x = odd(-1e6f, 1e6f), moved.y = odd(-1e6f, 1e6f);
            const int quality = 1 + upTo(3);
            const bool own = chance(300);
            put(int(pass.draw(d, f, s, quality, seconds, {1}, {2}, {3}, {4}, {5}, own ? &moved : nullptr)));
            shafts += d.made > before + 3;
            f.cameraPos.x += some(-3000, 3000), seconds += .1;
            if (chance(300)) f.lighting.sunDir = some3(-1, 1);
        }
    }
    put(shafts);
    if (shafts < 60) ++gFailed, std::printf("FAIL too few maps of shafts: %d\n", shafts);
    expect("passes of the sky", 0x566fedf8);
}

static FogRegion region() {
    FogRegion r;
    r.center = some3(-8, 8), r.radius = odd(.5f, 12), r.halfExtents = some3(.5f, 9), r.feather = some(0, 4);
    if (chance(500)) r.shape = FogShape::Obb;
    if (chance(700)) r.orientation.x = some(-1, 1), r.orientation.y = some(-1, 1), r.orientation.z = some(-1, 1), r.orientation.w = some(-1, 1);
    if (chance(200)) r.feather = 0;
    if (chance(20)) r.center.y = kBad[upTo(5)];
    if (chance(20)) r.halfExtents.x = kBad[upTo(7)];
    if (chance(20)) r.feather = kBad[upTo(6)];
    if (chance(20)) r.orientation = {0, 0, 0, 0};
    if (chance(20)) r.shape = FogShape(2);
    return r;
}
static FogVolume volume() {
    FogVolume v;
    v.id = uint32_t(upTo(12)), v.region = region(), v.density = some(0, 3), v.color = some3(0, 1), v.fieldMask = chance(500);
    auto& s = v.structure;
    if (chance(700)) {
        s.amount = some(0, 1), s.scale = some3(.1f, 20), s.coverage = some(0, 1), s.softness = some(.01f, 1), s.heightBase = some(-5, 5), s.heightFalloff = some(0, 1);
        s.wind = some3(-20, 20), s.heightVariation = some(0, 4), s.warp = some(0, 2), s.edgeErosion = some(0, 1);
    }
    if (chance(200)) s.amount = 0;
    if (chance(200)) s.wind.y = 0;
    if (chance(60)) (&s.scale.x)[upTo(3)] = odd(0, 60000);
    if (chance(60)) s.softness = odd(0, 1.2f);
    if (chance(60)) s.wind.z = odd(-1100, 1100);
    if (chance(60)) v.density = odd(-1, 110);
    if (chance(60)) v.color.y = odd(0, 1);
    return v;
}
static void put(const FogRegion& r) {
    put(int(r.shape)), put(r.center), put(r.radius), put(r.halfExtents), put(r.orientation.x), put(r.orientation.y), put(r.orientation.z), put(r.orientation.w), put(r.feather);
}
static void put(const LocalFogScene& scene) {
    for (const auto& v : scene.volumes()) {
        const auto& s = v.structure;
        put(int(v.id)), put(v.region), put(v.density), put(v.color), put(s.amount), put(s.scale), put(s.coverage), put(s.softness), put(s.heightBase), put(s.heightFalloff), put(s.wind);
        put(s.heightVariation), put(s.warp), put(s.edgeErosion), put(int(v.fieldMask));
    }
    for (const auto& r : scene.reveals()) put(int(r.id)), put(r.region), put(r.strength);
}
static std::string fogBlock() {
    static const char* kIds[]{"1", "2", "3", "4294967295", "4294967296", "0", "1.0", "2.5", "-2", "\"1\"", "99999999999"};
    if (chance(40)) return "{}";
    if (chance(40)) return "{\"localFog\": " + anything() + "}";
    std::string s = "{\"localFog\": {\"enabled\": ";
    s += chance(30) ? anything() : std::string(chance(800) ? "true" : "false");
    if (chance(300)) s += ", \"ambient\": " + (chance(200) ? anything() : std::to_string(upTo(11)));
    if (chance(950)) {
        s += ", \"volumes\": [";
        for (int i = upTo(chance(100) ? 11 : 4); i >= 0; --i) {
            s += "{\"id\": ", s += chance(100) ? kIds[upTo(11)] : std::to_string(10 + i);
            s += ", \"center\": ", s += chance(30) ? anything() : "[" + number() + ", 1, 2]";
            s += ", \"density\": " + (chance(30) ? anything() : std::string("0.25"));
            if (chance(400)) s += ", \"color\": " + (chance(50) ? anything() : std::string("[0.1, 0.9, 1]"));
            if (chance(400)) s += ", \"feather\": " + (chance(50) ? anything() : std::string("1.5"));
            if (chance(500)) {
                s += ", \"halfExtents\": " + (chance(30) ? anything() : std::string("[3, 2, 5]"));
                if (chance(500)) s += ", \"rotation\": " + (chance(50) ? anything() : "[17, " + std::to_string(upTo(360)) + ", 10]");
                if (chance(20)) s += ", \"radius\": 2";
            } else {
                s += ", \"radius\": " + (chance(30) ? anything() : std::string("4.5"));
                if (chance(20)) s += ", \"rotation\": [1, 2, 3]";
            }
            s += i ? "}, " : "}";
        }
        s += "]";
    }
    return s + "}}";
}

static void fogs() {
    int kept = 0;
    LocalFogScene read;
    LocalFogSettings options;
    for (int i = 0; i < 4000; ++i) {
        const std::string first = fogBlock(), second = fogBlock();
        std::vector<std::string> wrong;
        const bool good = readLocalFog(Json::parse(first), Json::parse(second), options, read, &wrong);
        kept += good, put(int(good)), put(read), put(int(options.enabled)), put(options.ambient);
        for (const auto& w : wrong) put(w);
    }
    put(kept);
    if (kept < 1500) ++gFailed, std::printf("FAIL too few blocks of fog: %d\n", kept);
    expect("blocks of fog", 0xc1fa01b0);
    for (int i = 0; i < 1500; ++i) {
        LocalFogScene scene;
        for (int k = upTo(14); k > 0; --k) {
            FogReveal r;
            r.id = uint32_t(upTo(6)), r.region = region(), r.strength = odd(0, 1);
            const FogVolume v = volume();
            put(int(scene.upsert(v)));
            if (chance(300)) put(int(scene.upsert(r)));
            if (chance(60)) put(int(scene.removeVolume(uint32_t(upTo(12)))));
            if (chance(60)) put(int(scene.removeReveal(uint32_t(upTo(6)))));
        }
        put(scene);
        for (int k = 0; k < 12; ++k) {
            const float3 p = chance(10) ? float3{NAN, 0, 0} : some3(-9, 9);
            const FogRegion r = region();
            const double seconds = clockTime();
            put(scene.densityAt(p, seconds)), put(fogRegionWeight(r, p));
        }
        LocalFog pass;
        Recorder d;
        shape(d);
        LocalFogSettings s;
        s.enabled = true, s.maxDistance = odd(1, 50000), s.ambient = odd(0, 10), s.anisotropy = odd(-.9f, .9f), s.selfShadow = odd(0, 1), s.shadowDistance = odd(.1f, 1000);
        FogFieldMask m;
        m.field = {uint32_t(8 * upTo(2))}, m.originX = some(-9, 9), m.originZ = some(-9, 9), m.sizeX = some(-1, 90), m.sizeZ = some(1, 90), m.unexplored = odd(0, 1), m.explored = odd(0, 1), m.visible = odd(0, 1);
        m.groundY = odd(-9, 9), m.height = odd(0, 20), m.softTop = odd(.01f, 1), m.billow = odd(0, 1), m.billowScale = odd(.1f, 100), m.shroud = chance(500), m.edge = odd(0, 10), m.edgeWidth = odd(.01f, 1);
        m.ground = {uint32_t(9 * upTo(2))}, m.groundOriginX = some(-9, 9), m.groundOriginZ = some(-9, 9), m.groundSizeX = some(-1, 9), m.groundSizeZ = some(1, 9), m.groundMin = odd(-9, 9), m.groundRange = odd(0, 90);
        const PostFrame f = frame(50);
        const double seconds = clockTime();
        const int quality = 1 + upTo(3);
        const bool masked = chance(600);
        put(int(pass.draw(d, f, s, scene, quality, {1}, {2}, {3}, {4}, {5}, seconds, masked ? &m : nullptr)));
    }
    expect("fog", 0xec9e366d);
}

static WeatherView weather() {
    WeatherView v;
    v.enabled = !chance(30), v.flash = chance(500) ? odd(0, 4) : 0.f, v.daylight = odd(0, 1), v.seconds = clockTime();
    for (auto& f : v.funnels) {
        if (chance(500)) continue;
        f.id = uint32_t(upTo(400)), f.foot = chance(20) ? odd3(-9, 9) : some3(-900, 900), f.ceiling = odd(10, 3000), f.radius = odd(1, 200), f.grown = odd(0, 1), f.clockwise = chance(500);
        f.waterspout = chance(300), f.turned = double(some(-1e6f, 1e6f)) * 1.7, f.fire = odd(0, 1), f.dust = odd3(0, 1);
        if (chance(20)) f.turned = INFINITY;
    }
    auto& h = v.hurricane;
    if (chance(300)) {
        h.enabled = true, h.center = some3(-9000, 9000), h.eyeRadius = odd(20, 5000), h.outerRadius = odd(50, 90000), h.height = odd(50, 30000), h.strength = odd(0, 1), h.clockwise = chance(500);
        h.turned = double(some(-1e5f, 1e5f)) * 1.3;
        if (chance(20)) h.center.z = NAN;
    }
    auto& d = v.front;
    if (chance(500)) {
        d.enabled = true, d.center = some3(-20000, 20000), d.center.y = some(-10, 50), d.way = some3(-1, 1), d.halfWidth = odd(1000, 30000), d.height = odd(10, 3000), d.grown = odd(0, 1), d.strength = odd(0, 1);
        d.rolled = double(some(0, 1e6f)) * 1.1, d.color = odd3(0, 1);
        if (chance(20)) d.way = {0, 1, 0};
    }
    for (int i = upTo(7); i > 1; --i) {
        WeatherBolt b;
        b.light = odd(0, 4);
        for (int k = chance(50) ? 100 : upTo(20); k > 0; --k) {
            WeatherBoltPoint p;
            p.position = chance(10) ? odd3(-1, 1) : some3(-900, 900), p.bright = odd(0, 1);
            b.points.push_back(p);
        }
        v.bolts.push_back(b);
    }
    auto& r = v.fall;
    r.amount = chance(400) ? 0.f : odd(0, 1), r.grains = chance(600) ? 0.f : odd(0, 1), r.snow = odd(0, 1), r.speed = odd(.05f, 30), r.wind = odd3(-60, 60), r.extinction = odd(0, 1), r.color = odd3(0, 1);
    r.fallen = double(some(0, 1e6f)) * 3.3;
    for (auto& c : r.carried) c = double(some(-1e6f, 1e6f)) * 1.9;
    if (chance(20)) r.carried[upTo(3)] = NAN;
    return v;
}
static void put(const WeatherLineVertex& v) { put(v.a), put(v.b), put(v.side), put(v.end), put(v.width), put(v.bright), put(v.color.x), put(v.color.y), put(v.color.z), put(v.color.w); }
static void put(const WeatherView& v) {
    for (const auto& f : v.funnels) put(int(f.id)), put(f.foot), put(f.ceiling), put(f.radius), put(f.grown), put(int(f.clockwise)), put(int(f.waterspout)), put(f.turned), put(f.fire), put(f.dust);
    const auto& h = v.hurricane;
    put(int(h.enabled)), put(h.center), put(h.eyeRadius), put(h.outerRadius), put(h.height), put(h.strength), put(int(h.clockwise)), put(h.turned);
    const auto& d = v.front;
    put(int(d.enabled)), put(d.center), put(d.way), put(d.halfWidth), put(d.height), put(d.grown), put(d.strength), put(d.rolled), put(d.color);
    const auto& r = v.fall;
    put(r.amount), put(r.snow), put(r.speed), put(r.wind), put(r.fallen), put(r.carried[0]), put(r.carried[1]), put(r.carried[2]), put(r.extinction), put(r.color), put(r.grains);
    put(v.flash), put(v.daylight), put(v.seconds), put(int(v.bolts.size()));
    for (const auto& b : v.bolts) {
        put(b.light), put(int(b.points.size()));
        for (const auto& p : b.points) put(p.position), put(p.bright);
    }
}

static void storms() {
    std::vector<WeatherLineVertex> lines;
    for (int i = 0; i < 800; ++i) {
        const WeatherView v = weather(), t = sanitizeWeather(v);
        put(t), put(int(weatherVisible(v))), put(int(weatherVisible(t)));
        for (int k = 0; k < 4; ++k) {
            const float3 p = some3(-20000, 20000), sun = some3(-1, 1);
            put(dustFrontInside(t.front, p)), put(dustFrontLight(t.front, p, sun));
        }
        const float3 eye = chance(20) ? float3{NAN, 0, 0} : some3(-5000, 5000), light = some3(0, 2);
        const int drops = chance(50) ? upTo(3) - 1 : upTo(300);
        lines.resize(size_t(upTo(3)));
        buildWeatherBolts(t, lines), buildWeatherFall(t, eye, drops, light, lines);
        put(int(lines.size()));
        for (const auto& l : lines) put(l);
        lines.clear();
    }
    expect("weather", 0x977b1578);
    for (int i = 0; i < 60; ++i) {
        WeatherVolumes pass;
        Recorder d;
        shape(d);
        const WeatherView v = weather();
        const PostFrame f = frame(400);
        put(int(pass.draw(d, f, v, 1 + upTo(3), {1}, {2}, {3}, {4}, {5}))), put(int(pass.lastLines()));
    }
    expect("passes of the weather", 0x3d5b3159);
}

static void times() {
    const Json game = Json::parse(R"({"physicalSky": {"enabled": true, "coverage": 0.6, "windX": 20, "mieTint": [1, 0.8, 0.6], "latitude": 50}})"), none = Json::object();
    timed("settings of the sky", 2000, [&](int) { gKeep = parsePhysicalSky(game, none).coverage; });
    PhysicalSkySettings s;
    s.enabled = true;
    timed("light of the sky", 500, [&](int i) { gKeep = physicalSkyRadiance(s, {.3f, .8f, .2f}, {.1f, .001f * float(i), -1}).x; });
    Recorder d;
    d.noted = false;
    PostFrame f = frame(20);
    f.width = 1920, f.height = 1080, f.lighting.sunDir = {.3f, .5f, .2f};
    PhysicalSky one;
    timed("a frame of the sky", 5000, [&](int i) { gKeep = one.draw(d, f, s, 3, i * .1, {1}, {2}, {3}, {4}, {5}); });
    LocalFog two;
    LocalFogSettings o;
    o.enabled = true;
    LocalFogScene scene;
    for (int i = 1; i < 9; ++i) {
        FogVolume v;
        v.id = uint32_t(i), v.structure.amount = .5f, v.structure.wind = {1, 0, 2}, v.region.center.x = float(i);
        scene.upsert(v);
    }
    timed("a frame of fog", 5000, [&](int i) { gKeep = two.draw(d, f, o, scene, 3, {1}, {2}, {3}, {4}, {5}, i * .1); });
    timed("fog at a place", 5000, [&](int i) { gKeep = scene.densityAt({float(i % 9), 1, 2}, i * .1); });
    WeatherVolumes three;
    WeatherView w;
    w.enabled = true, w.fall.amount = 1, w.fall.snow = .3f, w.fall.wind = {5, 0, 2}, w.front.enabled = true, w.front.center = {0, 0, -12000}, w.funnels[0].id = 3;
    timed("a frame of rain", 60, [&](int i) { w.seconds = i * .1, w.fall.fallen = i * .7; gKeep = three.draw(d, f, w, 3, {1}, {2}, {3}, {4}, {5}); });
}

int main() {
    skies(), fogs(), storms(), times();
    if (!gFailed) std::puts("sky, fog and weather over a picture: as before");
    return gFailed;
}
