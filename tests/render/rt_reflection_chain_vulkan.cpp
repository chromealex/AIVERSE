// Reflection chain on one floor (integration/rt-20261129): RT hit -> box reflection probe -> global
// environment, on a real Vulkan device with VK_KHR_ray_query (lavapipe; exit 77 = SKIP otherwise).
// Mirror floor (static), a static green unlit ceiling at y = 7.9 (seen by the probe, beyond the RT ray
// distance of 5 m), a DYNAMIC red unlit panel at y = 3 over the left half (x < 0: traced, but not captured
// by the static-only probe), a box probe around the room. Camera looks down at the floor; the panel and
// the ceiling are never rasterized. Expected floor colours (left = x < 0, right = x > 0):
//   RT + probe : left red (RT hit),          right green (RT miss -> probe)
//   probe only : left green (probe),          right green (probe)
//   RT only    : left red (RT hit),          right blue  (RT miss -> global environment)
//   neither    : left blue (environment),    right blue
#include "engine/gfx/vulkan/Vulkan.h"
#include "engine/data/Json.h"
#include "engine/render/Prisma.h"
#include "engine/render/PrismaData.h"
#include "engine/render/ReflectionProbes.h"
#include "engine/render/PrismaScreenLighting.h"
#include "engine/render/Renderer3D.h"

#include <cmath>
#include <cstdio>
#include <memory>
#include <string>
#include <vector>

using namespace aiverse;
using namespace aiverse::render;

namespace {
int g_errors = 0, g_checks = 0;
#define CHECK(c) do { ++g_checks; if (!(c)) { ++g_errors; std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
constexpr int W = 96, H = 64;

// Quad centred at the origin in the plane of axes a, b, normal n (counter-clockwise seen from n).
std::unique_ptr<Model> quad(float3 a, float3 b, float3 n, float ha, float hb, const Material& mat, const char* name) {
    auto m = std::make_unique<Model>();
    m->path = name;
    m->batching.autoLod = false;
    const float p[4][2] = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
    float3 lo{1e9f, 1e9f, 1e9f}, hi{-1e9f, -1e9f, -1e9f};
    for (auto& xy : p) {
        ModelVertex v;
        v.pos = a * (xy[0] * ha) + b * (xy[1] * hb);
        v.nrm = n;
        v.uv = {(xy[0] + 1) * 0.5f, (xy[1] + 1) * 0.5f};
        v.tangent = {a.x, a.y, a.z, 1};
        lo = {std::min(lo.x, v.pos.x), std::min(lo.y, v.pos.y), std::min(lo.z, v.pos.z)};
        hi = {std::max(hi.x, v.pos.x), std::max(hi.y, v.pos.y) + 0.01f, std::max(hi.z, v.pos.z)};
        m->vertices.push_back(v);
    }
    if (dot(cross(a, b), n) >= 0) m->indices = {0, 1, 2, 0, 2, 3}; else m->indices = {0, 2, 1, 0, 3, 2};
    Primitive prim;
    prim.indexCount = 6; prim.vertexCount = 4; prim.material = 0;
    prim.boundsMin = lo; prim.boundsMax = hi;
    MeshDef mesh; mesh.name = name; mesh.primitives.push_back(prim);
    mesh.boundsMin = lo; mesh.boundsMax = hi;
    m->meshes.push_back(std::move(mesh));
    Node node; node.name = name; node.mesh = 0;
    m->nodes.push_back(node);
    m->materials.push_back(mat);
    m->finalize();
    return m;
}

struct Sample { float left[3], right[3]; PrismaStats stats; ReflectionProbeStats probes; std::vector<uint8_t> image; };

enum Colour { Red, Green, Blue, Other };
Colour classify(const float c[3]) {
    if (c[0] > 0.5f && c[1] < 0.35f && c[2] < 0.35f) return Red;
    if (c[1] > 0.4f && c[0] < 0.35f && c[1] > c[2] + 0.15f) return Green;
    if (c[2] > 0.5f && c[0] < 0.4f && c[2] > c[1] + 0.15f) return Blue;
    return Other;
}
const char* name(Colour c) { return c == Red ? "red" : c == Green ? "green" : c == Blue ? "blue" : "other"; }
} // namespace

int aiverseMain(int, char**) {
    std::string err;
    auto dev = gfx::createVulkanDevice(gfx::VulkanWindow{}, &err);
    if (!dev) { std::printf("rt_reflection_chain_vulkan: SKIPPED (no Vulkan: %s)\n", err.c_str()); return 77; }
    gfx::Device& d = *dev;
    if (!d.info().rayTracing || !d.textureTableCaps().supported) {
        std::printf("rt_reflection_chain_vulkan: SKIPPED (no ray query / bindless)\n");
        return 77;
    }
    std::printf("%s\n", d.info().name.c_str());
    Material mirror; mirror.baseColor = {1, 1, 1, 1}; mirror.metallic = 1; mirror.roughness = 0.045f; mirror.doubleSided = true;
    mirror.castShadow = false;
    Material green; green.baseColor = {0.05f, 0.9f, 0.1f, 1}; green.shading = ShadingModel::Unlit; green.doubleSided = true;
    green.castShadow = false;
    Material red; red.baseColor = {0.95f, 0.05f, 0.05f, 1}; red.shading = ShadingModel::Unlit; red.doubleSided = true;
    red.castShadow = false;
    auto floor = quad({1, 0, 0}, {0, 0, -1}, {0, 1, 0}, 6, 6, mirror, "chain-floor");
    auto ceiling = quad({1, 0, 0}, {0, 0, 1}, {0, -1, 0}, 6, 6, green, "chain-green-ceiling");
    auto panel = quad({1, 0, 0}, {0, 0, 1}, {0, -1, 0}, 3, 6, red, "chain-red-panel");
    CHECK(uploadModel(d, *floor) && uploadModel(d, *ceiling) && uploadModel(d, *panel));
    ReflectionProbe probe;
    probe.id = "room"; probe.boxMin = {-6, 0, -6}; probe.boxMax = {6, 8, 6};
    probe.position = {0, 4, 0}; probe.resolution = 64; probe.blendDistance = 0.25f;
    Camera cam;
    cam.target = {0, 0, 0}; cam.distance = 2.6f; cam.pitch = 1.15f; cam.yaw = 0;
    cam.minDistance = 0.1f; cam.zNear = 0.05f; cam.zFar = 100; cam.fovY = 0.9f;

    const Model* ceilingModel = ceiling.get();
    bool volumetric = false;   // PrismaScreenLighting volumetric light + aerial haze in front of PRISMA (museum)
    const auto run = [&](bool rt, bool probes) {
        Sample out{};
        Renderer3D r;
        CHECK(r.init(d));
        r.setShadowQuality(ShadowQuality::Off);
        r.setMaterialQuality(MaterialQuality::High);
        r.lighting.fogDensity = 0;
        r.lighting.sunIntensity = 0.2f;
        r.lighting.skyColor = {0.1f, 0.25f, 0.95f};      // global environment: blue
        r.lighting.groundColor = {0.1f, 0.25f, 0.95f};
        r.setReflectionProbeStaticOnly(true);             // the dynamic red panel is not captured
        if (probes) r.setReflectionProbes({probe});
        Prisma post;
        CHECK(post.init(d));
        post.setQuality(PrismaQuality::High);
        std::string effects = R"([{"type":"bloom","threshold":64,"intensity":0.01})";
        if (rt) effects += R"(,{"type":"rayTracedReflections","mode":"full","resolutionScale":1,"temporal":false,"rayDistance":5})";
        effects += "]";
        PrismaSettings s = parsePrisma(Json::parse("{\"effects\":" + effects + "}"), Json());
        s.hdr = HdrMode::On;
        post.setSettings(s);
        PrismaScreenLighting screen;
        PostProcess* chain = &post;
        if (volumetric) {
            CHECK(screen.init(d, post));
            screen.setEnabled(true);
            VolumetricLight v;
            v.enabled = true; v.density = 0.05f; v.maxDistance = 20; v.steps = 8;
            v.ambient = {0.02f, 0.022f, 0.026f}; v.ambientDensity = 0.08f;
            screen.setVolumetricLight(v);
            chain = &screen;
        }
        std::vector<uint8_t> image;
        for (int f = 0; f < 8; ++f) {
            auto color = std::make_shared<std::vector<uint8_t>>();
            if (f == 7) d.captureNextFrame([color](int, int, std::vector<uint8_t> px) { *color = std::move(px); });
            d.beginFrame(W, H);
            r.beginScene(cam, W, H);
            ModelDraw fl; fl.model = floor.get(); fl.persistentId = 1; fl.flags = kDrawStatic; r.drawModel(fl);
            ModelDraw ce; ce.model = ceilingModel; ce.world = mat4::translate({0, 7.9f, 0}); ce.persistentId = 2;
            ce.flags = kDrawStatic; r.drawModel(ce);
            ModelDraw pa; pa.model = panel.get(); pa.world = mat4::translate({-3, 3, 0}); pa.persistentId = 3; r.drawModel(pa);
            r.render(gfx::PassDesc{}, chain);
            r.resolvePrisma();
            d.endPass();
            d.endFrame();
            if (f == 7) {
                for (int k = 0; k < 4 && color->empty(); ++k) { d.beginFrame(W, H); d.endFrame(); }
                image = *color;
            }
        }
        out.stats = post.stats();
        out.probes = r.reflectionProbeStats();
        out.image = image;
        CHECK(image.size() == size_t(W * H * 4));
        const auto mean = [&](int x0, int x1, float c[3]) {
            int n = 0; c[0] = c[1] = c[2] = 0;
            for (int y = H * 3 / 8; y < H * 5 / 8; ++y)
                for (int x = x0; x < x1; ++x, ++n)
                    for (int k = 0; k < 3; ++k) c[k] += float(image[(size_t(y) * W + size_t(x)) * 4 + size_t(k)]) / 255.0f;
            for (int k = 0; k < 3; ++k) c[k] /= float(std::max(n, 1));
        };
        if (image.size() == size_t(W * H * 4)) { mean(W / 8, W * 3 / 8, out.left); mean(W * 5 / 8, W * 7 / 8, out.right); }
        if (!r.modelError().empty()) std::printf("  model error: %s\n", r.modelError().c_str());
        d.waitIdle();
        if (volumetric) screen.shutdown();
        post.shutdown();
        r.shutdown();
        return out;
    };
    struct Case { bool rt, probes; Colour left, right; const char* label; };
    const Case cases[] = {
        {true, true, Red, Green, "RT + probe"},
        {false, true, Green, Green, "probe only"},
        {true, false, Red, Blue, "RT only"},
        {false, false, Blue, Blue, "neither"},
    };
    for (const Case& c : cases) {
        const Sample s = run(c.rt, c.probes);
        const Colour l = classify(s.left), rr = classify(s.right);
        std::printf("  %-10s left (%.2f %.2f %.2f) %s | right (%.2f %.2f %.2f) %s | rt %d reason '%s' | probes baked %d active %d\n",
                    c.label, s.left[0], s.left[1], s.left[2], name(l), s.right[0], s.right[1], s.right[2], name(rr),
                    int(s.stats.rtReflections), s.stats.rtReason.c_str(), s.probes.baked, s.probes.active);
        CHECK(l == c.left);
        CHECK(rr == c.right);
        CHECK(s.stats.rtReflections == c.rt);
        if (c.probes) CHECK(s.probes.baked == 1 && s.probes.active == 1);
    }
    // rt/phantoms: a very bright ceiling (HDR emissive, like the museum's LED strips) in the box probe. The composite
    // replaces the probe's specular E by the traced reflection; it must never remove more than the pixel holds:
    // before, wherever E exceeded the colour the model wrote, `colour - E` clamped to black ("black tubes" under
    // reflected LED strips in the museum hall 4 floor). No pixel of the RT frame may be much darker than the same
    // pixel with the probe alone where that one is lit. With PrismaScreenLighting's volumetric light / aerial haze
    // in front of PRISMA (as renderbench --profile full and the museum), the scene colour reaching the composite is
    // attenuated while E is not: that made E exceed the colour.
    {
        Material glow = green; glow.shading = ShadingModel::Pbr; glow.baseColor = {0.02f, 0.02f, 0.02f, 1};
        glow.emissive = {1.0f, 0.95f, 0.9f}; glow.emissiveStrength = 24.0f;
        auto bright = quad({1, 0, 0}, {0, 0, 1}, {0, -1, 0}, 6, 6, glow, "chain-bright-ceiling");
        CHECK(uploadModel(d, *bright));
        ceilingModel = bright.get();
        volumetric = true;   // the museum case: the volumetric pass attenuates the scene before the RT composite
        const Sample probeOnly = run(false, true), traced = run(true, true);
        volumetric = false;
        ceilingModel = ceiling.get();
        int lit = 0, holes = 0;
        if (probeOnly.image.size() == traced.image.size() && !traced.image.empty())
            for (size_t i = 0; i + 3 < traced.image.size(); i += 4) {
                const float a = (probeOnly.image[i] + probeOnly.image[i + 1] + probeOnly.image[i + 2]) / 765.0f;
                const float b = (traced.image[i] + traced.image[i + 1] + traced.image[i + 2]) / 765.0f;
                if (a < 0.2f) continue;
                ++lit;
                if (b < 0.25f * a) ++holes;
            }
        std::printf("  bright probe content: %d lit pixels, %d dark holes in the RT frame (rt %d)\n", lit, holes,
                    int(traced.stats.rtReflections));
        CHECK(traced.stats.rtReflections && lit > W * H / 4 && holes == 0);
        d.waitIdle();
        releaseModel(d, *bright);
    }
    d.waitIdle();
    releaseModel(d, *floor); releaseModel(d, *ceiling); releaseModel(d, *panel);
    std::printf("rt_reflection_chain_vulkan: %d checks, %d failures\n", g_checks, g_errors);
    return g_errors ? 1 : 0;
}
