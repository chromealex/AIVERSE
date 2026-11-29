// RT reflections: multi-bounce paths (rt/denoise stage 1) and the reflection denoiser (stage 2) on a real
// Vulkan device with VK_KHR_ray_query (Mesa lavapipe; exit 77 = SKIP without Vulkan / ray query / bindless):
//  E) mirror corridor (mirror floor + mirror ceiling, camera between them looking down, a red unlit wall far
//     ahead that the camera never sees directly): the centre pixel's path floor -> ceiling -> floor -> wall
//     needs three ray segments. bounces 1 and 2 show the environment there, bounces 3 and 4 the red wall;
//     bounces = 1 is byte-for-byte the frame without the parameter; furnace (uniform environment, no sun, no
//     wall): mean floor luminance does not grow with the bounce count; measured mean path length.
//  F) denoiser (after RT_DENOISE_PARTS below).
#include "engine/gfx/vulkan/Vulkan.h"
#include "engine/data/Json.h"
#include "engine/render/Prisma.h"
#include "engine/render/PrismaData.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/RtReflections.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <memory>
#include <string>
#include <vector>

using namespace aiverse;
using namespace aiverse::render;

namespace {
int g_errors = 0, g_checks = 0;
#define CHECK(c) do { ++g_checks; if (!(c)) { ++g_errors; std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
int W = 96, H = 64;

std::unique_ptr<Model> makeQuad(float3 a, float3 b, float3 n, float half, const Material& mat, const char* name) {
    auto m = std::make_unique<Model>();
    m->path = name;
    m->batching.autoLod = false;
    const float p[4][2] = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
    float3 lo{1e9f, 1e9f, 1e9f}, hi{-1e9f, -1e9f, -1e9f};
    for (auto& xy : p) {
        ModelVertex v;
        v.pos = a * (xy[0] * half) + b * (xy[1] * half);
        v.nrm = n;
        v.uv = {(xy[0] + 1) * 0.5f, (xy[1] + 1) * 0.5f};
        v.tangent = {a.x, a.y, a.z, 1};
        lo = {std::min(lo.x, v.pos.x), std::min(lo.y, v.pos.y), std::min(lo.z, v.pos.z)};
        hi = {std::max(hi.x, v.pos.x), std::max(hi.y, v.pos.y), std::max(hi.z, v.pos.z)};
        m->vertices.push_back(v);
    }
    const float3 c = cross(a, b);
    if (dot(c, n) >= 0) m->indices = {0, 1, 2, 0, 2, 3}; else m->indices = {0, 2, 1, 0, 3, 2};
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

std::unique_ptr<Model> makeSphere(float radius, const Material& mat) {
    auto m = std::make_unique<Model>();
    m->path = "rt-dn-sphere";
    m->batching.autoLod = false;
    const int rings = 24, segs = 48;
    for (int r = 0; r <= rings; ++r) {
        const float th = 3.14159265f * float(r) / float(rings);
        for (int s = 0; s <= segs; ++s) {
            const float ph = 6.2831853f * float(s) / float(segs);
            ModelVertex v;
            v.nrm = {std::sin(th) * std::cos(ph), std::cos(th), std::sin(th) * std::sin(ph)};
            v.pos = v.nrm * radius;
            v.uv = {float(s) / float(segs), float(r) / float(rings)};
            v.tangent = {-std::sin(ph), 0, std::cos(ph), 1};
            m->vertices.push_back(v);
        }
    }
    for (int r = 0; r < rings; ++r)
        for (int s = 0; s < segs; ++s) {
            const uint32_t i0 = uint32_t(r * (segs + 1) + s), i1 = i0 + 1, i2 = i0 + uint32_t(segs + 1), i3 = i2 + 1;
            m->indices.insert(m->indices.end(), {i0, i1, i2, i1, i3, i2});
        }
    Primitive prim;
    prim.indexCount = uint32_t(m->indices.size()); prim.vertexCount = uint32_t(m->vertices.size()); prim.material = 0;
    prim.boundsMin = {-radius, -radius, -radius}; prim.boundsMax = {radius, radius, radius};
    MeshDef mesh; mesh.name = "sphere"; mesh.primitives.push_back(prim);
    mesh.boundsMin = prim.boundsMin; mesh.boundsMax = prim.boundsMax;
    m->meshes.push_back(std::move(mesh));
    Node node; node.name = "sphere"; node.mesh = 0;
    m->nodes.push_back(node);
    m->materials.push_back(mat);
    m->finalize();
    return m;
}

struct Shot { std::vector<uint8_t> rgba; PrismaStats stats; };

// One frame per call of `frame(i)` (camera per frame), the presented image of the frames listed in
// `capture` (or the last one) is returned in order.
std::vector<Shot> renderSequence(gfx::Device& d, Renderer3D& r, Prisma& post, int frames,
                                 const std::function<Camera(int)>& cameraAt, const std::function<void(int)>& submit,
                                 std::vector<int> capture = {}) {
    if (capture.empty()) capture.push_back(frames - 1);
    std::vector<Shot> out;
    for (int i = 0; i < frames; ++i) {
        auto color = std::make_shared<std::vector<uint8_t>>();
        const bool cap = std::find(capture.begin(), capture.end(), i) != capture.end();
        if (cap) d.captureNextFrame([color](int, int, std::vector<uint8_t> px) { *color = std::move(px); });
        d.beginFrame(W, H);
        r.beginScene(cameraAt(i), W, H);
        submit(i);
        r.render(gfx::PassDesc{}, &post);
        r.resolvePrisma();
        d.endPass();
        d.endFrame();
        if (cap) {
            for (int k = 0; k < 4 && color->empty(); ++k) { d.beginFrame(W, H); d.endFrame(); }
            out.push_back({*color, post.stats()});
        }
    }
    return out;
}

const uint8_t* px(const Shot& s, int x, int y) { return s.rgba.data() + (size_t(y) * size_t(W) + size_t(x)) * 4; }

PrismaSettings settingsFrom(const std::string& effects) {
    std::vector<std::string> issues;
    PrismaSettings s = parsePrisma(Json::parse("{\"effects\":" + effects + "}"), Json(), &issues);
    for (const auto& i : issues) std::printf("  prisma issue: %s\n", i.c_str());
    s.hdr = HdrMode::On;
    return s;
}

float srgbToLinear(uint8_t v) { return rtSrgbDecode(float(v) / 255.0f); }
float luminance(const uint8_t* p) {
    return 0.2126f * srgbToLinear(p[0]) + 0.7152f * srgbToLinear(p[1]) + 0.0722f * srgbToLinear(p[2]);
}
bool isRed(const uint8_t* p) { return p[0] > 120 && p[1] < 90 && p[2] < 90 && int(p[0]) - int(p[1]) > 60; }

void setupRenderer(Renderer3D& r, bool furnace) {
    r.setShadowQuality(ShadowQuality::Off);
    r.setMaterialQuality(MaterialQuality::High);
    r.lighting.fogDensity = 0;
    if (furnace) {
        r.lighting.sunIntensity = 0.0f;
        r.lighting.skyColor = {0.6f, 0.6f, 0.6f};
        r.lighting.groundColor = {0.6f, 0.6f, 0.6f};
    }
}

void writePpm(const std::string& path, const Shot& s) {
    if (path.empty() || s.rgba.empty()) return;
    FILE* f = std::fopen(path.c_str(), "wb");
    if (!f) return;
    std::fprintf(f, "P6\n%d %d\n255\n", W, H);
    for (size_t i = 0; i < size_t(W) * size_t(H); ++i) std::fwrite(s.rgba.data() + i * 4, 1, 3, f);
    std::fclose(f);
}
std::string g_dumpDir;   // AIVERSE_RT_DENOISE_DUMP=<dir>: write the test frames as PPM (evidence)
} // namespace

int aiverseMain(int, char**) {
    if (const char* dump = std::getenv("AIVERSE_RT_DENOISE_DUMP")) g_dumpDir = dump;
    std::string err;
    auto dev = gfx::createVulkanDevice(gfx::VulkanWindow{}, &err);
    if (!dev) { std::printf("rt_denoise_vulkan: SKIPPED (no Vulkan: %s)\n", err.c_str()); return 77; }
    gfx::Device& d = *dev;
    if (!d.info().rayTracing || !d.textureTableCaps().supported) {
        std::printf("rt_denoise_vulkan: SKIPPED (ray query %d, bindless %d)\n", int(d.info().rayTracing),
                    int(d.textureTableCaps().supported));
        return 77;
    }
    std::printf("%s\n", d.info().name.c_str());

    Material mirror;
    mirror.baseColor = {1, 1, 1, 1};
    mirror.metallic = 1.0f; mirror.roughness = 0.045f;
    mirror.doubleSided = true;

    // ================================================================ E) bounces: mirror corridor
    {
        const float ceilingY = 2.5f;
        auto floorQ = makeQuad({1, 0, 0}, {0, 0, -1}, {0, 1, 0}, 40.0f, mirror, "rt-dn-floor");
        auto ceilQ = makeQuad({1, 0, 0}, {0, 0, 1}, {0, -1, 0}, 40.0f, mirror, "rt-dn-ceiling");
        Material red;
        red.baseColor = {1, 0.05f, 0.05f, 1};
        red.shading = ShadingModel::Unlit;
        red.doubleSided = true;
        // Wall facing the camera (+z), spans y 0..ceilingY.
        auto wallQ = makeQuad({1, 0, 0}, {0, 1, 0}, {0, 0, 1}, ceilingY * 0.5f, red, "rt-dn-wall");
        CHECK(uploadModel(d, *floorQ) && uploadModel(d, *ceilQ) && uploadModel(d, *wallQ));
        Camera cam;
        cam.target = {0, 0, 0}; cam.distance = 2; cam.pitch = 0.9f; cam.yaw = 0;
        cam.minDistance = 0.1f; cam.zNear = 0.05f; cam.zFar = 300; cam.fovY = 0.5f;
        // Centre ray: hits the floor at the target, then zigzags along -z with a horizontal advance of
        // ceilingY / tan(pitch) per segment. The wall sits in the middle of the THIRD segment
        // (floor 2 -> ceiling 2): bounces 1 and 2 end before it.
        const float advance = ceilingY / std::tan(cam.pitch);
        const float wallZ = -2.5f * advance;
        const float3 eye = cam.eye();
        const float topPitch = cam.pitch - cam.fovY * 0.5f;
        CHECK(eye.y < ceilingY && topPitch > 0.2f && eye.y / std::tan(topPitch) < eye.z - wallZ);   // never seen directly
        std::printf("  corridor: eye (%.2f %.2f %.2f), segment advance %.3f, wall z %.3f\n", eye.x, eye.y, eye.z, advance, wallZ);
        auto run = [&](const std::string& rt, bool wall, bool furnace, PrismaQuality q = PrismaQuality::High) {
            Renderer3D r;
            CHECK(r.init(d));
            setupRenderer(r, furnace);
            Prisma post;
            CHECK(post.init(d));
            post.setQuality(q);
            post.setSettings(settingsFrom("[" + rt + "]"));
            auto shots = renderSequence(d, r, post, 6, [&](int) { return cam; }, [&](int) {
                ModelDraw f; f.model = floorQ.get(); f.persistentId = 51; r.drawModel(f);
                ModelDraw c; c.model = ceilQ.get(); c.world = mat4::translate({0, ceilingY, 0}); c.persistentId = 52; r.drawModel(c);
                if (wall) {
                    ModelDraw w; w.model = wallQ.get(); w.world = mat4::translate({0, ceilingY * 0.5f, wallZ}); w.persistentId = 53;
                    r.drawModel(w);
                }
            });
            d.waitIdle();
            post.shutdown();
            r.shutdown();
            return shots.back();
        };
        const std::string base = R"({"type":"rayTracedReflections","mode":"full","resolutionScale":1,"temporal":false,"denoise":false)";
        Shot none = run(base + "}", true, false);
        Shot b[5];
        for (int k = 1; k <= 4; ++k) b[k] = run(base + ",\"bounces\":" + std::to_string(k) + "}", true, false);
        const int cx = W / 2, cy = H / 2;
        for (int k = 1; k <= 4; ++k) {
            const uint8_t* c = b[k].rgba.empty() ? nullptr : px(b[k], cx, cy);
            std::printf("  bounces %d: rt %d bounces %d/%d centre (%u %u %u) mean path %.3f rays/px %.3f traced share %.3f reason '%s'\n",
                        k, int(b[k].stats.rtReflections), b[k].stats.rtBounces, b[k].stats.rtBouncesRequested,
                        c ? c[0] : 0, c ? c[1] : 0, c ? c[2] : 0, b[k].stats.rtMeanPathLength,
                        b[k].stats.rtRaysPerTracedPixel, b[k].stats.rtTracedShare, b[k].stats.rtReason.c_str());
            CHECK(b[k].stats.rtReflections && b[k].stats.rtBounces == k && !b[k].rgba.empty());
        }
        CHECK(!none.rgba.empty() && none.rgba == b[1].rgba);   // bounces 1 == the frame without the parameter
        if (!b[1].rgba.empty() && !b[4].rgba.empty()) {
            CHECK(!isRed(px(b[1], cx, cy)) && !isRed(px(b[2], cx, cy)));   // 2nd reflection: environment
            CHECK(isRed(px(b[3], cx, cy)) && isRed(px(b[4], cx, cy)));     // wall through the third segment
            int red[5] = {};
            for (int k = 1; k <= 4; ++k)
                for (int y = 0; y < H; ++y) for (int x = 0; x < W; ++x) if (isRed(px(b[k], x, y))) ++red[k];
            std::printf("  red pixels: bounces 1 %d, 2 %d, 3 %d, 4 %d of %d\n", red[1], red[2], red[3], red[4], W * H);
            CHECK(red[1] < red[2] && red[2] < red[3] && red[3] <= red[4]);
            // Measured path lengths (aux readback): one segment with bounces 1, more with 3.
            CHECK(std::fabs(b[1].stats.rtMeanPathLength - 1.0f) < 1e-3f);
            CHECK(b[3].stats.rtMeanPathLength > 1.5f && b[3].stats.rtMeanPathLength <= 3.0f + 1e-3f);
            CHECK(b[4].stats.rtMeanPathLength >= b[3].stats.rtMeanPathLength - 1e-3f);
        }
        // Furnace (uniform environment, no sun, no wall): energy does not grow with the bounce count.
        double mean[5] = {};
        Shot fb[5];
        for (int k = 1; k <= 4; ++k) {
            fb[k] = run(base + ",\"bounces\":" + std::to_string(k) + "}", false, true);
            double sum = 0;
            for (int y = 0; y < H && !fb[k].rgba.empty(); ++y) for (int x = 0; x < W; ++x) sum += luminance(px(fb[k], x, y));
            mean[k] = sum / double(W * H);
        }
        std::printf("  furnace mean luminance: bounces 1 %.5f, 2 %.5f, 3 %.5f, 4 %.5f\n", mean[1], mean[2], mean[3], mean[4]);
        for (int k = 2; k <= 4; ++k) CHECK(mean[k] > 0 && mean[k] <= mean[1] * 1.01 && mean[k] <= mean[k - 1] * 1.01);
        // Quality cap: the effect itself is High tier; the plan caps a lower tier (QualityGovernor) below.
        const PrismaEffect e = parsePrismaEffect(Json::parse(R"({"type":"rayTracedReflections","bounces":4})"), false, nullptr);
        CHECK(rtReflectionPlan(e, 64, 64, PrismaQuality::High).bounces == 4);
        CHECK(rtReflectionPlan(e, 64, 64, PrismaQuality::Medium).bounces == 2);
        CHECK(rtReflectionPlan(e, 64, 64, PrismaQuality::Low).bounces == 1);
        if (!g_dumpDir.empty()) {
            for (int k = 1; k <= 3; ++k) writePpm(g_dumpDir + "/bounces-" + std::to_string(k) + ".ppm", b[k]);
        }
        d.waitIdle();
        releaseModel(d, *floorQ); releaseModel(d, *ceilQ); releaseModel(d, *wallQ);
    }
    // RT_DENOISE_PARTS
    std::printf("rt_denoise_vulkan: %d checks, %d failures\n", g_checks, g_errors);
    return g_errors ? 1 : 0;
}

#ifdef __ANDROID__
int main(int argc, char** argv) { return aiverseMain(argc, argv); }
#endif
