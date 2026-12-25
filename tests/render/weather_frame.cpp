// Weather volumes through the production Renderer3D and PRISMA on real devices: Linux GLES3 (EGL llvmpipe) and
// Vulkan (lavapipe): `aiverse_weather_frame gles3|vulkan`. Exit 77 = no such device here.
//
//   * no weather, and weather with nothing in it, give the same frame byte for byte;
//   * a funnel darkens the sky where it stands, turns with time, and a wall in front of it hides it;
//   * rain, snow, dust and strokes of lightning change the frame the way they should;
//   * a hurricane seen from above has a clear eye inside a white wall;
//   * a PHYSIS world goes to the picture through PhysisWeatherPresentation.
//
// AIVERSE_WEATHER_DIR=<dir> also writes every frame as PPM; AIVERSE_WEATHER_SIZE=<width> makes them larger.
#include "engine/gfx/Gfx.h"
#include "engine/gfx/vulkan/Vulkan.h"
#include "engine/data/Json.h"
#include "engine/physis/PhysisProjectConfig.h"
#include "engine/render/CameraRig.h"
#include "engine/render/Prisma.h"
#include "engine/render/PrismaData.h"
#include "engine/render/Renderer3D.h"
#include "engine/world/PhysisWeatherPresentation.h"
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace {
namespace gfx = aiverse::gfx;
using namespace aiverse::render;
int kWide = 192, kHigh = 108;
int g_checks = 0, g_failures = 0;
std::string g_dir, g_backend;
void check(bool ok, const std::string& what) {
    ++g_checks;
    if (!ok) { ++g_failures; std::fprintf(stderr, "FAIL [weather] %s\n", what.c_str()); }
}

struct EglOwner {
    EGLDisplay display = EGL_NO_DISPLAY;
    EGLContext context = EGL_NO_CONTEXT;
    EGLSurface surface = EGL_NO_SURFACE;
    bool init() {
        auto platform = reinterpret_cast<PFNEGLGETPLATFORMDISPLAYEXTPROC>(eglGetProcAddress("eglGetPlatformDisplayEXT"));
        if (platform) display = platform(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, nullptr);
        if (display == EGL_NO_DISPLAY) display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
        if (display == EGL_NO_DISPLAY || !eglInitialize(display, nullptr, nullptr)) return false;
        if (!eglBindAPI(EGL_OPENGL_ES_API)) return false;
        const EGLint attrs[] = {EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
                                EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_DEPTH_SIZE, 24, EGL_NONE};
        EGLConfig config{};
        EGLint count = 0;
        if (!eglChooseConfig(display, attrs, &config, 1, &count) || count != 1) return false;
        const EGLint contextAttrs[] = {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE};
        context = eglCreateContext(display, config, EGL_NO_CONTEXT, contextAttrs);
        const EGLint surfaceAttrs[] = {EGL_WIDTH, kWide, EGL_HEIGHT, kHigh, EGL_NONE};
        surface = eglCreatePbufferSurface(display, config, surfaceAttrs);
        return context != EGL_NO_CONTEXT && surface != EGL_NO_SURFACE &&
               eglMakeCurrent(display, surface, surface, context) == EGL_TRUE;
    }
    ~EglOwner() {
        if (display == EGL_NO_DISPLAY) return;
        eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        if (surface != EGL_NO_SURFACE) eglDestroySurface(display, surface);
        if (context != EGL_NO_CONTEXT) eglDestroyContext(display, context);
        eglTerminate(display);
    }
};

using Frame = std::vector<uint8_t>;   // RGBA, rows from the top
struct Rgb { double r = 0, g = 0, b = 0; double luma() const { return .2126 * r + .7152 * g + .0722 * b; } };
// Mean colour of a box, in shares of the frame.
Rgb mean(const Frame& f, double x0, double y0, double x1, double y1) {
    Rgb s; int n = 0;
    for (int y = int(y0 * kHigh); y < int(y1 * kHigh); ++y)
        for (int x = int(x0 * kWide); x < int(x1 * kWide); ++x, ++n) {
            const uint8_t* p = f.data() + (size_t(y) * size_t(kWide) + size_t(x)) * 4;
            s.r += p[0] / 255.; s.g += p[1] / 255.; s.b += p[2] / 255.;
        }
    n = std::max(n, 1);
    return {s.r / n, s.g / n, s.b / n};
}
int changed(const Frame& a, const Frame& b, int over = 0) {
    int n = 0;
    for (size_t i = 0; i < std::min(a.size(), b.size()); i += 4)
        n += std::max({std::abs(a[i] - b[i]), std::abs(a[i + 1] - b[i + 1]), std::abs(a[i + 2] - b[i + 2])}) > over;
    return n;
}

std::unique_ptr<Model> box(float3 h, float4 color) {
    auto m = std::make_unique<Model>();
    m->path = "weather-test/box"; m->batching.autoLod = false;
    const float3 axes[3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    for (int a = 0; a < 3; ++a)
        for (float s : {1.f, -1.f}) {
            const float3 n = axes[a] * s, t = axes[(a + 1) % 3], b = cross(n, t);
            const float ht = std::fabs(dot(t, h)), hb = std::fabs(dot(b, h)), hn = std::fabs(dot(n, h));
            const uint32_t base = uint32_t(m->vertices.size());
            const float c[4][2] = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
            for (auto& q : c) {
                ModelVertex v; v.pos = n * hn + t * (q[0] * ht) + b * (q[1] * hb); v.nrm = n; v.tangent = {t.x, t.y, t.z, 1};
                m->vertices.push_back(v);
            }
            m->indices.insert(m->indices.end(), {base, base + 1, base + 2, base, base + 2, base + 3});
        }
    Primitive p; p.indexCount = uint32_t(m->indices.size()); p.vertexCount = uint32_t(m->vertices.size()); p.material = 0;
    p.boundsMin = h * -1.f; p.boundsMax = h;
    MeshDef mesh; mesh.name = "box"; mesh.primitives.push_back(p); mesh.boundsMin = p.boundsMin; mesh.boundsMax = p.boundsMax;
    m->meshes.push_back(std::move(mesh));
    Node node; node.name = "box"; node.mesh = 0; m->nodes.push_back(node);
    Material mat; mat.baseColor = color; mat.roughness = .95f; mat.doubleSided = true; m->materials.push_back(mat);
    m->finalize();
    return m;
}

struct Shot {
    float3 eye{0, 12, 0}, target{0, 120, -900};
    float3 sun{.5f, .7f, .4f};
    float sunIntensity = 1.6f;
    float3 sky{.42f, .47f, .55f};
    bool wall = false;              // between the eye and the weather
    PrismaQuality quality = PrismaQuality::High;
};

struct Host {
    gfx::Device* dev = nullptr;
    Renderer3D r;
    Prisma post;
    std::unique_ptr<Model> ground, wall, post_;
    bool init() {
        if (!r.init(*dev) || !post.init(*dev)) return false;
        r.setShadowQuality(ShadowQuality::Off); r.setTraceEnabled(false); r.setModelReflectionsEnabled(false);
        r.setMaterialQuality(MaterialQuality::High); r.lights.setQuality(LightQuality::Off);
        PrismaSettings ps = parsePrisma(aiverse::Json::parse(R"({"effects":[{"type":"bloom","threshold":1.2,"intensity":0.12}]})"), aiverse::Json());
        ps.hdr = HdrMode::On;
        post.setFixedSamplingSeed(true);
        post.setSettings(ps);
        ground = box({60000, 1, 60000}, {.17f, .20f, .11f, 1});
        wall = box({30, 30, 1}, {.45f, .20f, .15f, 1});
        post_ = box({1.2f, 9, 1.2f}, {.35f, .30f, .24f, 1});
        return uploadModel(*dev, *ground) && uploadModel(*dev, *wall) && uploadModel(*dev, *post_);
    }
    void shutdown() {
        dev->waitForResourceIdle();
        for (auto* m : {ground.get(), wall.get(), post_.get()}) if (m) releaseModel(*dev, *m);
        post.shutdown(); r.shutdown();
    }
    Frame shot(const std::string& name, const WeatherView& weather, const Shot& s = {}) {
        post.setQuality(s.quality); post.setWeather(weather);
        r.lighting.fogDensity = 0; r.lighting.sunDir = normalize(s.sun); r.lighting.sunIntensity = s.sunIntensity;
        r.lighting.sunColor = {1, .97f, .92f}; r.lighting.skyColor = s.sky; r.lighting.groundColor = {.10f, .11f, .10f};
        Camera cam; cam.zNear = .1f; cam.zFar = 90000; cam.fovY = .9f; cam.target = s.target;
        cam.setPose(s.eye, cameraLookRotation(s.eye, s.target));
        Frame out;
        for (int f = 0; f < 3; ++f) {
            if (f == 2) dev->captureNextFrame([&out](int, int, std::vector<uint8_t> px) { out = std::move(px); });
            dev->beginFrame(kWide, kHigh);
            r.beginScene(cam, kWide, kHigh);
            ModelDraw d; d.flags = kDrawStatic;
            d.model = ground.get(); d.world = mat4::translate({0, -1, 0}); d.persistentId = 1; r.drawModel(d);
            for (int i = 0; i < 6; ++i) {       // posts at growing distance show what the air hides
                const float away = 30.f * float(1 << i);
                d.model = post_.get(); d.world = mat4::translate({(i % 2 ? .45f : -.35f - .06f * float(i)) * away, 9, -away}); d.persistentId = 10 + uint32_t(i); r.drawModel(d);
            }
            if (s.wall) { d.model = wall.get(); d.world = mat4::translate({0, 30, -40}); d.persistentId = 2; r.drawModel(d); }
            gfx::PassDesc pass{};
            pass.clearColor[0] = s.sky.x; pass.clearColor[1] = s.sky.y; pass.clearColor[2] = s.sky.z; pass.clearColor[3] = 1;
            r.render(pass, &post); r.resolvePrisma();
            dev->endPass(); dev->endFrame();
        }
        for (int k = 0; k < 4 && out.empty(); ++k) { dev->beginFrame(kWide, kHigh); dev->endFrame(); }
        check(out.size() == size_t(kWide) * size_t(kHigh) * 4, name + ": no capture");
        out.resize(size_t(kWide) * size_t(kHigh) * 4);
        if (!g_dir.empty()) {
            std::ofstream file(g_dir + "/" + g_backend + "-" + name + ".ppm", std::ios::binary);
            file << "P6\n" << kWide << " " << kHigh << "\n255\n";
            for (size_t i = 0; i < out.size(); i += 4) file.write(reinterpret_cast<const char*>(out.data() + i), 3);
        }
        return out;
    }
};

WeatherView funnel(double turned = 3) {
    WeatherView v; v.enabled = true; v.seconds = 20; v.daylight = .5f;
    auto& f = v.funnels[0]; f.id = 5; f.foot = {0, 0, -900}; f.radius = 35; f.ceiling = 520; f.turned = turned;
    return v;
}
WeatherView falling(float amount, float snow) {
    WeatherView v; v.enabled = true; v.daylight = .4f;
    v.fall.amount = amount; v.fall.snow = snow; v.fall.speed = snow > .5f ? 1.1f : 6.5f; v.fall.wind = {4, 0, 1};
    v.fall.extinction = snow > .5f ? .008f : .0035f; v.fall.fallen = 40; v.fall.carried = {12, 0, 3};
    return v;
}
} // namespace

int aiverseMain(int argc, char** argv) {
    if (argc < 2 || (std::string(argv[1]) != "gles3" && std::string(argv[1]) != "vulkan")) {
        std::fputs("Usage: aiverse_weather_frame {gles3|vulkan}\n", stderr);
        return 2;
    }
    g_backend = argv[1];
    if (const char* d = std::getenv("AIVERSE_WEATHER_DIR")) g_dir = d;
    if (const char* d = std::getenv("AIVERSE_WEATHER_SIZE")) { kWide = std::clamp(std::atoi(d), 64, 3840) & ~1; kHigh = kWide * 9 / 16; }
    EglOwner egl;
    std::unique_ptr<gfx::Device> dev;
    if (g_backend == "vulkan") {
        std::string error;
        dev = gfx::createVulkanDevice(gfx::VulkanWindow{}, &error);
        if (!dev) { std::printf("[weather] SKIP: no Vulkan (%s)\n", error.c_str()); return 77; }
    } else {
        if (!egl.init() || !glGetString(GL_VERSION)) { std::printf("[weather] SKIP: no EGL GLES3\n"); return 77; }
        dev = gfx::createGLDevice(gfx::Backend::GLES3);
        if (!dev) { std::fputs("FAIL [weather] GLES3 device\n", stderr); return 1; }
    }
    std::printf("[weather] backend=%s device=%s\n", g_backend.c_str(), dev->info().name.c_str());
    Host host; host.dev = dev.get();
    if (!host.init()) { std::fprintf(stderr, "FAIL [weather] init: %s\n", dev->lastError().c_str()); return 1; }
    const int all = kWide * kHigh;

    const Frame clear = host.shot("clear", {});
    { WeatherView nothing; nothing.enabled = true; check(changed(clear, host.shot("nothing", nothing)) == 0, "weather with nothing in it changes nothing"); }

    // ---- funnels
    const Frame twister = host.shot("tornado", funnel());
    check(host.post.stats().weatherEncoded, "the weather pass ran: " + host.post.lastError());
    check(mean(twister, .42, .02, .56, .18).luma() < mean(clear, .42, .02, .56, .18).luma() - .08, "the cloud of a funnel is darker than the sky behind it");
    check(changed(clear, twister, 2) > all / 40 && changed(clear, twister, 2) < all * 9 / 10, "a funnel takes a part of the frame");
    check(changed(twister, host.shot("tornado-turned", funnel(4)), 4) > all / 400, "a funnel turns");
    { Shot s; s.wall = true; s.target = {0, 30, -900};
      const Frame bare = host.shot("wall", {}, s), hidden = host.shot("wall-tornado", funnel(), s);
      check(changed(bare, hidden, 2) < changed(clear, twister, 2) / 2, "a wall in front hides most of a funnel");
      const Rgb a = mean(bare, .45, .45, .55, .60), b = mean(hidden, .45, .45, .55, .60);
      check(std::fabs(a.luma() - b.luma()) < .01, "nothing of the funnel in front of the wall"); }
    { WeatherView v = funnel(); v.funnels[0].waterspout = true; host.shot("waterspout", v);
      v.funnels[0].waterspout = false; v.funnels[0].fire = 1; v.daylight = .2f;
      const Frame fire = host.shot("fire-whirl", v);
      const Rgb c = mean(fire, .47, .52, .53, .60); check(c.r > c.b * 1.3, "a fire whirl glows red"); }

    // ---- what falls and hangs in the air
    const Frame rain = host.shot("rain", falling(1, 0));
    check(changed(clear, rain, 2) > all / 4, "rain veils the distance");
    { WeatherView dry = falling(1, 0); dry.fall.amount = 0;
      check(changed(host.shot("rain-veil-only", dry), rain, 3) > all / 1500, "drops are drawn over the veil");
      dry.fall.extinction = 0; check(changed(clear, host.shot("dry", dry)) == 0, "dry clear air changes nothing"); }
    check(mean(host.shot("snow", falling(1, 1)), 0, .6, 1, 1).luma() > mean(clear, 0, .6, 1, 1).luma() + .05, "snow whitens the ground's distance");
    { WeatherView v; v.enabled = true; v.fall.extinction = .0098f; v.fall.color = {.55f, .40f, .26f}; v.fall.wind = {22, 0, 0};
      const Rgb c = mean(host.shot("dust", v), 0, 0, 1, .4); check(c.r > c.b * 1.2, "dust is brown"); }
    { Shot low; low.quality = PrismaQuality::Low;
      check(changed(host.shot("clear-low", {}, low), host.shot("rain-low", falling(1, 0), low), 2) == 0, "the lowest quality has no HDR frame and draws none of it"); }
    { Shot medium; medium.quality = PrismaQuality::Medium;
      check(changed(host.shot("clear-medium", {}, medium), host.shot("tornado-medium", funnel(), medium), 2) > all / 40, "a funnel at medium quality"); }

    // ---- lightning
    { Shot night; night.sun = {.2f, .3f, 1}; night.sunIntensity = .05f; night.sky = {.03f, .035f, .05f}; night.target = {0, 420, -2500};
      aiverse::physis::LightningStrike s; s.id = 1; s.kind = aiverse::physis::LightningKind::Ground; s.seed = 77;
      using aiverse::Real;
      s.from = {Real::fromInt(-150), Real::fromInt(1100), Real::fromInt(-2600)}; s.to = {Real::fromInt(120), Real{}, Real::fromInt(-2500)};
      WeatherView v; v.enabled = true; v.flash = .8f; v.fall.extinction = .00015f; v.bolts.push_back(aiverse::world::weatherBolt(s, 1));
      const Frame dark = host.shot("night", {}, night), bolt = host.shot("lightning", v, night);
      int bright = 0; for (size_t i = 0; i < bolt.size(); i += 4) bright += bolt[i + 2] > 200 && dark[i + 2] < 100;
      check(bright > kHigh / 3, "a stroke is a bright line from the cloud to the ground");
      check(aiverse::world::lightningGlow(3, 3, 1) == 0 && aiverse::world::lightningGlow(0, 3, 1) == 1, "a stroke lasts a moment"); }

    // ---- a hurricane from above and from its eye
    { WeatherView v; v.enabled = true; auto& h = v.hurricane; h.enabled = true; h.center = {0, 900, -30000}; h.eyeRadius = 6000; h.outerRadius = 34000; h.height = 9000; h.turned = 2;
      Shot above; above.eye = {0, 46000, 6000}; above.target = {0, 0, -31000};
      const Frame land = host.shot("land", {}, above), storm = host.shot("hurricane", v, above);
      const double eye = mean(storm, .48, .42, .52, .45).luma(), wall = mean(storm, .44, .54, .56, .62).luma();
      std::printf("[weather] hurricane: eye %.3f, wall %.3f, land %.3f\n", eye, wall, mean(land, .48, .47, .52, .52).luma());
      check(wall > eye + .12, "a clear eye inside a white wall");
      check(changed(land, storm, 8) > all / 4, "arms of cloud far from the eye");
      Shot inside; inside.eye = {0, 20, -30000}; inside.target = {0, 1500, -33000}; host.shot("hurricane-eye", v, inside); }

    // ---- a wall of dust that comes nearer
    { WeatherView v; v.enabled = true; auto& w = v.front; w.enabled = true; w.halfWidth = 9000; w.height = 900; w.way = {0, 0, 1}; w.rolled = 4000;
      const auto edge = [&](float ahead) { w.center = {}; w.center.z = -ahead - dustFrontInside(w, {}); for (int i = 0; i < 8; ++i) w.center.z -= ahead + dustFrontInside(w, {}); };
      Shot s; s.eye = {0, 12, 0}; s.target = {0, 260, -900};
      const Frame bare = host.shot("front-none", {}, s);
      edge(2600); const Frame far = host.shot("front", v, s);
      const Rgb sky = mean(bare, .4, .62, .6, .74), wall = mean(far, .4, .62, .6, .74);
      std::printf("[weather] wall of dust: %.3f %.3f %.3f, sky %.3f %.3f %.3f\n", wall.r, wall.g, wall.b, sky.r, sky.g, sky.b);
      check(wall.r > wall.b * 1.3 && changed(bare, far, 4) > all / 5, "a wall of dust stands brown against the sky");
      check(changed(bare, far, 2) < all * 8 / 10, "the sky over it is as it was");
      w.rolled += 200; check(changed(far, host.shot("front-rolled", v, s), 4) > all / 100, "its billows roll");
      edge(900); const Frame near_ = host.shot("front-near", v, s);
      check(changed(bare, near_, 4) > changed(bare, far, 4), "nearer it covers more of the sky");
      Shot high = s; high.eye = {0, 2600, 0}; high.target = {0, 300, -6000}; edge(5000); host.shot("front-from-above", v, high);
      Shot side = s; side.eye = {-14000, 700, 3000}; side.target = {0, 300, -4000}; edge(1500); host.shot("front-side", v, side);
      Shot low = s; low.sun = {.2f, .25f, -1}; edge(2600); const Frame shade = host.shot("front-backlit", v, low);
      check(mean(shade, .4, .62, .6, .74).luma() < wall.luma(), "it is darker with the star behind it");
      Shot medium = s; medium.quality = PrismaQuality::Medium; check(changed(host.shot("front-none-medium", {}, medium), host.shot("front-medium", v, medium), 4) > all / 5, "a wall of dust at medium quality");
      Shot hidden = s; hidden.wall = true; hidden.target = {0, 30, -900};
      const Rgb a = mean(host.shot("wall-again", {}, hidden), .45, .45, .55, .60), b = mean(host.shot("wall-front", v, hidden), .45, .45, .55, .60);
      check(std::fabs(a.luma() - b.luma()) < .01, "nothing of the dust in front of a wall that is nearer"); }

    // ---- from a PHYSIS world to the picture
    {
        using namespace aiverse;
        World w; physis::Settings g; g.width = g.height = 8; g.cellSizeMeters = 500; g.seed = 11; g.originX = g.originZ = -4;
        physis::initialize(w, g);
        w.setResource<physis::WeatherAir>(physis::weatherAirPreset(physis::WeatherAirKind::Water));
        const float3 eye{0, 12, 0};
        world::PhysisWeatherPresentation presentation;
        const Vec3 at{Real{}, Real::fromInt(12), Real{}};
        auto& air = *w.tryGet<physis::Atmosphere>(physis::cellAtPosition(w, at));
        air.rain = Real::fromRatio(8, 10); air.temperature = Real::fromInt(12);
        const auto view = presentation.update(w, eye, 0, .05, 0, 1);
        check(view.enabled && view.fall.amount > .5f && view.fall.extinction > .0005f && view.fall.snow == 0, "rain of the PHYSIS cell at the eye");
        check(changed(clear, host.shot("physis-rain", view), 2) > all / 8, "rain of a PHYSIS world is seen");

        // A front rolls over the eye: before it, at its edge, in it.
        World m; g.originX = g.originZ = -20; g.width = g.height = 40; physis::initialize(m, g);
        m.setResource<physis::WeatherAir>(physis::weatherAirPreset(physis::WeatherAirKind::Dust));
        physis::WeatherBank b; b.kind = physis::WeatherBankKind::DustFront; b.radiusMeters = Real::fromInt(8000); b.heightMeters = Real::fromInt(800);
        b.driftPerTick = {Real{}, Real{}, Real::fromInt(1)}; b.rampTicks = 0;
        const auto place = [&](int ahead) { b.center = {}; for (int i = 0; i < 10; ++i) b.center.z = b.center.z - Real::fromInt(ahead) - physis::dustFrontInside(b, {}); };
        place(1500); const Entity e = physis::addWeatherBank(m, b);
        Shot s; s.target = {0, 200, -900};
        world::PhysisWeatherPresentation p; const Frame bare = host.shot("front-physis-none", {}, s);
        const auto before = p.update(m, eye, 0, .05, 0, 1); const Frame seen = host.shot("front-physis", before, s);
        check(before.front.enabled && before.fall.extinction < .0005f && changed(bare, seen, 4) > all / 5, "a front of a PHYSIS world is seen before it comes");
        place(-40); m.tryGet<physis::WeatherBank>(e)->center = b.center; world::PhysisWeatherPresentation q; host.shot("front-edge", q.update(m, eye, 0, .05, 0, 1), s);
        place(-900); m.tryGet<physis::WeatherBank>(e)->center = b.center; world::PhysisWeatherPresentation r; const auto in = r.update(m, eye, 0, .05, 0, 1);
        const Frame inside = host.shot("front-inside", in, s); const Rgb c = mean(inside, .2, 0, .8, .4);
        std::printf("[weather] in the dust: %.3f %.3f %.3f\n", c.r, c.g, c.b);
        check(in.fall.extinction > .008f && in.fall.grains > .9f && c.r > c.b * 1.2 && c.luma() < mean(bare, .2, 0, .8, .4).luma(), "within it all is brown and darker");
    }
    host.shutdown();
    std::printf("[weather] %d checks, %d failures\n", g_checks, g_failures);
    return g_failures ? 1 : 0;
}
