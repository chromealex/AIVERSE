// RT reflection hit lighting = raster lighting (integration/rt-20261129). A closed room lit by ONE point
// lamp (static light grid as in the museum; no sun, near-black sky/ground), a mirror floor and a matte grey back wall, Vulkan ray query (lavapipe;
// exit 77 = SKIP). The wall pixel rasterized directly and the same wall point seen in the floor mirror (ray
// hit shaded by RtReflectionShaders.h with the raster dynLight / light map / grid data) must match within 15 %
// in mean linear luminance. The same comparison without hit lighting (the lamp ignored at hits) is reported
// to show what the hit lighting fixes.
#include "engine/gfx/vulkan/Vulkan.h"
#include "engine/data/Json.h"
#include "engine/render/Lights.h"
#include "engine/render/Prisma.h"
#include "engine/render/PrismaData.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/RtReflections.h"

#include <algorithm>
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


float srgb(uint8_t v) { return rtSrgbDecode(float(v) / 255.0f); }
} // namespace

int aiverseMain(int, char**) {
    std::string err;
    auto dev = gfx::createVulkanDevice(gfx::VulkanWindow{}, &err);
    if (!dev) { std::printf("rt_hit_lighting_vulkan: SKIPPED (no Vulkan: %s)\n", err.c_str()); return 77; }
    gfx::Device& d = *dev;
    if (!d.info().rayTracing || !d.textureTableCaps().supported) { std::printf("rt_hit_lighting_vulkan: SKIPPED\n"); return 77; }
    std::printf("%s\n", d.info().name.c_str());
    Material mirror; mirror.baseColor = {1, 1, 1, 1}; mirror.metallic = 1; mirror.roughness = 0.045f; mirror.doubleSided = true;
    Material grey; grey.baseColor = {0.7f, 0.7f, 0.7f, 1}; grey.metallic = 0; grey.roughness = 0.9f; grey.doubleSided = true;
    auto floor = quad({1, 0, 0}, {0, 0, -1}, {0, 1, 0}, 3, 3, mirror, "room-floor");
    auto back = quad({1, 0, 0}, {0, 1, 0}, {0, 0, 1}, 3, 1.5f, grey, "room-back-wall");
    auto side = quad({0, 0, 1}, {0, 1, 0}, {1, 0, 0}, 3, 1.5f, grey, "room-side-wall");
    auto ceiling = quad({1, 0, 0}, {0, 0, 1}, {0, -1, 0}, 3, 3, grey, "room-ceiling");
    CHECK(uploadModel(d, *floor) && uploadModel(d, *back) && uploadModel(d, *side) && uploadModel(d, *ceiling));
    Camera cam;
    cam.target = {0, 0.4f, -3}; cam.distance = 5.2f; cam.pitch = 0.12f; cam.yaw = 0;
    cam.minDistance = 0.1f; cam.zNear = 0.05f; cam.zFar = 50; cam.fovY = 1.0f;
    const float3 wallPoint{0, 0.6f, -2.99f}, mirrored{0, -0.6f, -2.99f};
    const auto project = [&](float3 p, int& x, int& y) {
        const mat4 vp = cam.proj(float(W) / float(H), d.info().clipDepthZeroToOne) * cam.view();
        const float4 c = vp * float4{p.x, p.y, p.z, 1};
        x = int((c.x / c.w * 0.5f + 0.5f) * float(W));
        y = int((0.5f - c.y / c.w * 0.5f) * float(H));   // captured rows: top first
    };
    int wx, wy, mx, my;
    project(wallPoint, wx, wy);
    project(mirrored, mx, my);
    std::printf("  wall pixel (%d, %d), its mirror image (%d, %d)\n", wx, wy, mx, my);
    CHECK(wx > 2 && wx < W - 3 && wy > 2 && my < H - 3 && my > wy + 4);
    const auto run = [&](bool rt, bool lamp, bool grid, double& wall, double& reflection, PrismaStats& st) {
        Renderer3D r;
        CHECK(r.init(d));
        r.setShadowQuality(ShadowQuality::Off);
        r.setMaterialQuality(MaterialQuality::High);
        r.lights.setQuality(LightQuality::High);
        r.lighting.fogDensity = 0;
        r.lighting.sunIntensity = 0;
        r.lighting.skyColor = {0.02f, 0.02f, 0.02f};
        r.lighting.groundColor = {0.02f, 0.02f, 0.02f};
        // Static point-light grid, as the museum uses (LightSystem::setStaticPointLights): dynLight then shades
        // with the grid (baked cube shadows when given, indirect field when given), no screen light map.
        if (lamp && grid) {
            PointLight l; l.pos = {0, 2.6f, -0.5f}; l.radius = 8; l.color = {1, 0.9f, 0.8f}; l.intensity = 2.5f;
            CHECK(r.lights.setStaticPointLights({l}, 1.0f));
        }
        Prisma post;
        CHECK(post.init(d));
        post.setQuality(PrismaQuality::High);
        std::string fx = R"([{"type":"bloom","threshold":64,"intensity":0.01})";
        if (rt) fx += R"(,{"type":"rayTracedReflections","mode":"full","resolutionScale":1,"temporal":false,"denoise":false})";
        fx += "]";
        PrismaSettings s = parsePrisma(Json::parse("{\"effects\":" + fx + "}"), Json());
        s.hdr = HdrMode::On;
        post.setSettings(s);
        std::vector<uint8_t> image;
        for (int f = 0; f < 6; ++f) {
            auto color = std::make_shared<std::vector<uint8_t>>();
            if (f == 5) d.captureNextFrame([color](int, int, std::vector<uint8_t> px) { *color = std::move(px); });
            d.beginFrame(W, H);
            r.beginScene(cam, W, H);
            if (lamp && !grid) {   // per-pixel lights + the ground light map (no grid)
                PointLight l; l.pos = {0, 2.6f, -0.5f}; l.radius = 8; l.color = {1, 0.9f, 0.8f}; l.intensity = 2.5f;
                r.lights.add(l);
            }
            ModelDraw m; m.flags = kDrawStatic;
            m.model = floor.get(); m.persistentId = 1; r.drawModel(m);
            m.model = back.get(); m.world = mat4::translate({0, 1.5f, -3}); m.persistentId = 2; r.drawModel(m);
            m.model = side.get(); m.world = mat4::translate({-3, 1.5f, 0}); m.persistentId = 3; r.drawModel(m);
            m.model = side.get(); m.world = mat4::translate({3, 1.5f, 0}); m.persistentId = 4; r.drawModel(m);
            m.model = ceiling.get(); m.world = mat4::translate({0, 3, 0}); m.persistentId = 5; r.drawModel(m);
            r.render(gfx::PassDesc{}, &post);
            r.resolvePrisma();
            d.endPass();
            d.endFrame();
            if (f == 5) { for (int k = 0; k < 4 && color->empty(); ++k) { d.beginFrame(W, H); d.endFrame(); } image = *color; }
        }
        st = post.stats();
        const auto mean = [&](int cx, int cy) {
            double sum = 0; int n = 0;
            for (int y = cy - 1; y <= cy + 1; ++y)
                for (int x = cx - 2; x <= cx + 2; ++x, ++n) {
                    const uint8_t* p = image.data() + (size_t(std::clamp(y, 0, H - 1)) * W + size_t(std::clamp(x, 0, W - 1))) * 4;
                    sum += 0.2126 * srgb(p[0]) + 0.7152 * srgb(p[1]) + 0.0722 * srgb(p[2]);
                }
            return sum / n;
        };
        wall = image.size() == size_t(W * H * 4) ? mean(wx, wy) : 0;
        reflection = image.size() == size_t(W * H * 4) ? mean(mx, my) : 0;
        d.waitIdle();
        post.shutdown();
        r.shutdown();
    };
    for (bool grid : {true, false}) {
        double wall = 0, refl = 0, wallDark = 0, reflDark = 0, wallRaster = 0, reflRaster = 0;
        PrismaStats st, stDark, stRaster;
        run(true, true, grid, wall, refl, st);
        run(true, false, grid, wallDark, reflDark, stDark);
        run(false, true, grid, wallRaster, reflRaster, stRaster);
        const double ratio = wall > 0 ? refl / wall : 0;
        const char* label = grid ? "static light grid" : "per-pixel lights + light map";
        std::printf("  [%s] lamp on,  RT : wall %.4f  reflection %.4f  ratio %.3f (rt %d '%s')\n", label, wall, refl, ratio,
                    int(st.rtReflections), st.rtReason.c_str());
        std::printf("  [%s] lamp off, RT : wall %.4f  reflection %.4f\n", label, wallDark, reflDark);
        std::printf("  [%s] lamp on,  no RT: wall %.4f  floor %.4f\n", label, wallRaster, reflRaster);
        CHECK(st.rtReflections);
        CHECK(wall > 4.0 * wallDark);                 // the lamp lights the wall (raster)
        CHECK(ratio > 0.85 && ratio < 1.15);          // the reflected wall is lit by the same lamp at the hit
        // Grid: the raster floor only has the dark environment there. Light map: the raster floor already shows
        // the light map's glossy "lit ground along R" estimate, which RT frames turn off for opaque models.
        if (grid) CHECK(refl > 2.0 * reflRaster);
    }
    d.waitIdle();
    releaseModel(d, *floor); releaseModel(d, *back); releaseModel(d, *side); releaseModel(d, *ceiling);
    std::printf("rt_hit_lighting_vulkan: %d checks, %d failures\n", g_checks, g_errors);
    return g_errors ? 1 : 0;
}
