// RT reflections: multi-bounce paths (rt/denoise stage 1) and the reflection denoiser (stage 2) on a real
// Vulkan device with VK_KHR_ray_query (Mesa lavapipe; exit 77 = SKIP without Vulkan / ray query / bindless):
//  E) mirror corridor (mirror floor + mirror ceiling, camera between them looking down, a red unlit wall far
//     ahead that the camera never sees directly): the centre pixel's path floor -> ceiling -> floor -> wall
//     needs three ray segments. bounces 1 and 2 show the environment there, bounces 3 and 4 the red wall;
//     bounces = 1 is byte-for-byte the frame without the parameter; furnace (uniform environment, no sun, no
//     wall): mean floor luminance does not grow with the bounce count; measured mean path length.
//  F) denoiser, camera looking down at a floor that reflects a colour-checker ceiling ABOVE the camera
//     (never rasterized, every pixel is a reflection):
//     F1 rough floor (0.4, 1 ray per pixel): temporal variance per pixel over 8 frames and spatial noise
//        (pixel - 3x3 mean) drop by large factors with the denoiser, the mean stays within 5 % of the
//        average of 32 raw frames;
//     F2 mirror floor: the denoised frame equals the raw one (PSNR, edge energy kept);
//     F3 a red object moves on a rough floor: its old reflection is gone after 2 frames (history rejected /
//        clipped per pixel, no ghost);
//     F4 history reset: camera teleport, rotation jump, another view id, resize; steady frames keep it.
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
        const std::string base = R"({"type":"rayTracedReflections","adaptive":false,"mode":"full","resolutionScale":1,"temporal":false,"denoise":false)";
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

    // ================================================================ F) denoiser
    {
        W = 128; H = 96;
        Material checkerMat;
        checkerMat.baseColor = {1, 1, 1, 1};
        checkerMat.shading = ShadingModel::Unlit;
        checkerMat.doubleSided = true;
        checkerMat.baseTex = 0;
        auto ceiling = makeQuad({1, 0, 0}, {0, 0, 1}, {0, -1, 0}, 12.0f, checkerMat, "rt-dn-checker");
        Image img;
        img.name = "rt-dn-checker-8x8";
        img.width = 8; img.height = 8; img.nearest = true; img.repeat = false;
        const uint8_t pal[4][3] = {{255, 40, 40}, {40, 255, 40}, {40, 80, 255}, {16, 16, 16}};
        for (int y = 0; y < 8; ++y)
            for (int x = 0; x < 8; ++x) {
                const uint8_t* c = pal[((x + y) & 1) ? 3 : (x / 2 + y / 2) % 3];
                img.rgba.insert(img.rgba.end(), {c[0], c[1], c[2], 255});
            }
        ceiling->images.push_back(img);
        CHECK(uploadModel(d, *ceiling));
        auto makeFloor = [&](float rough, const char* name) {
            Material m; m.baseColor = {0.95f, 0.95f, 0.95f, 1}; m.metallic = 1.0f; m.roughness = rough; m.doubleSided = true;
            auto q = makeQuad({1, 0, 0}, {0, 0, -1}, {0, 1, 0}, 30.0f, m, name);
            CHECK(uploadModel(d, *q));
            return q;
        };
        auto roughFloor = makeFloor(0.4f, "rt-dn-rough-floor");
        auto mirrorFloor = makeFloor(0.045f, "rt-dn-mirror-floor");
        Camera cam;
        cam.target = {0, 0, 0}; cam.distance = 3; cam.pitch = 1.25f; cam.yaw = 0;
        cam.minDistance = 0.1f; cam.zNear = 0.05f; cam.zFar = 200; cam.fovY = 0.9f;
        const auto lumaOf = [](const Shot& s) {
            std::vector<float> l(size_t(W) * size_t(H), 0.0f);
            for (int y = 0; y < H && !s.rgba.empty(); ++y) for (int x = 0; x < W; ++x) l[size_t(y) * size_t(W) + size_t(x)] = luminance(px(s, x, y));
            return l;
        };
        const auto spatialNoise = [&](const std::vector<float>& l) {
            double sum = 0; int n = 0;
            for (int y = 1; y + 1 < H; ++y) for (int x = 1; x + 1 < W; ++x) {
                double m = 0;
                for (int j = -1; j <= 1; ++j) for (int i = -1; i <= 1; ++i) m += l[size_t(y + j) * size_t(W) + size_t(x + i)];
                sum += std::fabs(l[size_t(y) * size_t(W) + size_t(x)] - m / 9.0); ++n;
            }
            return n ? sum / n : 0.0;
        };
        const auto mean = [](const std::vector<float>& l) { double s = 0; for (float v : l) s += v; return l.empty() ? 0.0 : s / double(l.size()); };
        // Run `frames` frames, capture the listed ones.
        auto run = [&](const std::string& rt, Model* floorModel, int frames, std::vector<int> capture,
                       const std::function<Camera(int)>& cameraAt, const std::function<void(Renderer3D&, int)>& extra = nullptr) {
            Renderer3D r;
            CHECK(r.init(d));
            setupRenderer(r, false);
            r.lighting.sunIntensity = 0.0f;
            Prisma post;
            CHECK(post.init(d));
            post.setQuality(PrismaQuality::High);
            post.setSettings(settingsFrom("[" + rt + "]"));
            auto shots = renderSequence(d, r, post, frames, cameraAt, [&](int i) {
                ModelDraw f; f.model = floorModel; f.persistentId = 61; r.drawModel(f);
                ModelDraw c; c.model = ceiling.get(); c.world = mat4::translate({0, 6, 0}); c.persistentId = 62; r.drawModel(c);
                if (extra) extra(r, i);
            }, capture);
            d.waitIdle();
            post.shutdown();
            r.shutdown();
            return shots;
        };
        const auto still = [&](int) { return cam; };
        // "adaptive": false -- the denoiser is checked at its authored settings: PRISMA times the frames itself
        // (rt/fixes-m3), and lavapipe's ~100 ms frames would make the quality governor step down within 40 frames.
        const std::string raw = R"({"type":"rayTracedReflections","adaptive":false,"mode":"full","resolutionScale":1,"temporal":false,"denoise":false})";
        const std::string dn = R"({"type":"rayTracedReflections","adaptive":false,"mode":"full","resolutionScale":1,"denoise":true})";
        const std::string dnHalf = R"({"type":"rayTracedReflections","adaptive":false,"mode":"full","resolutionScale":0.5,"denoise":true})";

        // ---- F1 rough floor: noise down, mean kept.
        {
            std::vector<int> last8, all32;
            for (int i = 32; i < 40; ++i) last8.push_back(i);
            for (int i = 8; i < 40; ++i) all32.push_back(i);
            const auto rawShots = run(raw, roughFloor.get(), 40, all32, still);
            const auto dnShots = run(dn, roughFloor.get(), 40, last8, still);
            const auto dnHalfShots = run(dnHalf, roughFloor.get(), 40, last8, still);
            CHECK(rawShots.size() == 32 && dnShots.size() == 8 && dnHalfShots.size() == 8);
            if (rawShots.size() == 32 && dnShots.size() == 8 && dnHalfShots.size() == 8) {
                const Shot& d0 = dnShots.back();
                std::printf("  F1 denoise %d iterations %d passes %d reset %d reason '%s' | half: denoise %d passes %d %dx%d\n",
                            int(d0.stats.rtDenoise), d0.stats.rtDenoiseIterations, d0.stats.rtDenoisePasses,
                            int(d0.stats.rtHistoryReset), d0.stats.rtDenoiseReason.c_str(), int(dnHalfShots.back().stats.rtDenoise),
                            dnHalfShots.back().stats.rtDenoisePasses, dnHalfShots.back().stats.rtWidth, dnHalfShots.back().stats.rtHeight);
                CHECK(d0.stats.rtDenoise && d0.stats.rtDenoiseIterations == 3 && d0.stats.rtDenoisePasses == 4 && !d0.stats.rtHistoryReset);
                CHECK(dnHalfShots.back().stats.rtDenoise && dnHalfShots.back().stats.rtDenoisePasses == 5);   // + upsample
                std::vector<double> ref(size_t(W) * size_t(H), 0.0);
                for (const Shot& s : rawShots) { const auto l = lumaOf(s); for (size_t i = 0; i < l.size(); ++i) ref[i] += l[i] / 32.0; }
                const auto temporalVar = [&](const std::vector<Shot>& shots, size_t first) {
                    std::vector<std::vector<float>> ls;
                    for (size_t k = first; k < shots.size(); ++k) ls.push_back(lumaOf(shots[k]));
                    double sum = 0;
                    for (size_t i = 0; i < ls[0].size(); ++i) {
                        double m = 0, m2 = 0;
                        for (const auto& l : ls) { m += l[i]; m2 += double(l[i]) * l[i]; }
                        m /= double(ls.size()); m2 /= double(ls.size());
                        sum += std::max(m2 - m * m, 0.0);
                    }
                    return sum / double(ls[0].size());
                };
                const double vRaw = temporalVar(rawShots, 24), vDn = temporalVar(dnShots, 0), vHalf = temporalVar(dnHalfShots, 0);
                const double sRaw = spatialNoise(lumaOf(rawShots.back())), sDn = spatialNoise(lumaOf(d0)),
                             sHalf = spatialNoise(lumaOf(dnHalfShots.back()));
                double refMean = 0; for (double v : ref) refMean += v; refMean /= double(ref.size());
                const double mDn = mean(lumaOf(d0)), mHalf = mean(lumaOf(dnHalfShots.back())), mRaw = mean(lumaOf(rawShots.back()));
                std::printf("  F1 temporal variance raw %.3g, denoised %.3g (x%.1f), half %.3g (x%.1f)\n", vRaw, vDn, vRaw / std::max(vDn, 1e-12),
                            vHalf, vRaw / std::max(vHalf, 1e-12));
                std::printf("  F1 spatial noise raw %.4f, denoised %.4f (x%.1f), half %.4f (x%.1f)\n", sRaw, sDn, sRaw / std::max(sDn, 1e-12),
                            sHalf, sRaw / std::max(sHalf, 1e-12));
                std::printf("  F1 mean: 32-frame raw average %.4f, raw frame %.4f, denoised %.4f (%+.1f %%), half %.4f (%+.1f %%)\n",
                            refMean, mRaw, mDn, 100.0 * (mDn / refMean - 1.0), mHalf, 100.0 * (mHalf / refMean - 1.0));
                // Error against the 32-frame raw average (bias / over-blur shows here, not in the noise figures).
                const auto rmse = [&](const std::vector<float>& l) {
                    double e = 0; for (size_t i = 0; i < l.size(); ++i) e += (l[i] - ref[i]) * (l[i] - ref[i]);
                    return std::sqrt(e / double(l.size()));
                };
                const double eRaw = rmse(lumaOf(rawShots.back())), eDn = rmse(lumaOf(d0)), eHalf = rmse(lumaOf(dnHalfShots.back()));
                std::printf("  F1 RMSE vs the 32-frame average: raw frame %.4f, denoised %.4f, half %.4f (average's own noise ~%.4f)\n",
                            eRaw, eDn, eHalf, eRaw / std::sqrt(32.0));
                CHECK(eDn * 4.0 < eRaw && eHalf * 4.0 < eRaw);
                CHECK(vRaw > 0 && vDn * 8.0 < vRaw && vHalf * 8.0 < vRaw);
                CHECK(sDn * 2.0 < sRaw && sHalf * 2.0 < sRaw);
                CHECK(std::fabs(mDn / refMean - 1.0) < 0.05 && std::fabs(mHalf / refMean - 1.0) < 0.05);
                if (!g_dumpDir.empty()) {
                    Shot avg = rawShots.back();
                    for (size_t i = 0; i < avg.rgba.size(); ++i) {
                        double acc = 0; for (const Shot& sh : rawShots) acc += sh.rgba[i];
                        avg.rgba[i] = uint8_t(std::lround(acc / double(rawShots.size())));
                    }
                    writePpm(g_dumpDir + "/rough-raw-average32.ppm", avg);
                    writePpm(g_dumpDir + "/rough-raw.ppm", rawShots.back());
                    writePpm(g_dumpDir + "/rough-denoised.ppm", d0);
                    writePpm(g_dumpDir + "/rough-denoised-half.ppm", dnHalfShots.back());
                }
            }
        }
        // ---- F2 mirror: sharpness kept.
        {
            const auto rawShots = run(raw, mirrorFloor.get(), 12, {}, still);
            const auto dnShots = run(dn, mirrorFloor.get(), 12, {}, still);
            if (!rawShots.empty() && !dnShots.empty() && !rawShots[0].rgba.empty() && !dnShots[0].rgba.empty()) {
                const auto a = lumaOf(rawShots[0]), b = lumaOf(dnShots[0]);
                double mse = 0, ea = 0, eb = 0;
                for (int y = 0; y < H; ++y) for (int x = 0; x < W; ++x) {
                    const size_t i = size_t(y) * size_t(W) + size_t(x);
                    for (int c = 0; c < 3; ++c) {
                        const double dd = double(px(rawShots[0], x, y)[c]) - double(px(dnShots[0], x, y)[c]);
                        mse += dd * dd;
                    }
                    if (x + 1 < W) { ea += std::fabs(a[i + 1] - a[i]); eb += std::fabs(b[i + 1] - b[i]); }
                    if (y + 1 < H) { ea += std::fabs(a[i + size_t(W)] - a[i]); eb += std::fabs(b[i + size_t(W)] - b[i]); }
                }
                mse /= double(W * H * 3);
                const double psnr = mse > 0 ? 10.0 * std::log10(255.0 * 255.0 / mse) : 99.0;
                std::printf("  F2 mirror: PSNR denoised vs raw %.1f dB, edge energy %.3f vs %.3f (ratio %.3f), denoise %d\n", psnr, eb, ea,
                            eb / std::max(ea, 1e-9), int(dnShots[0].stats.rtDenoise));
                CHECK(dnShots[0].stats.rtDenoise && psnr > 40.0 && eb > ea * 0.97);
                if (!g_dumpDir.empty()) { writePpm(g_dumpDir + "/mirror-raw.ppm", rawShots[0]); writePpm(g_dumpDir + "/mirror-denoised.ppm", dnShots[0]); }
            } else CHECK(false);
        }
        // ---- F3 moving object: no ghost.
        {
            Material red;
            red.baseColor = {1, 0.05f, 0.05f, 1};
            red.shading = ShadingModel::Unlit;
            auto ball = makeSphere(0.35f, red);
            CHECK(uploadModel(d, *ball));
            Material grey; grey.baseColor = {0.9f, 0.9f, 0.9f, 1}; grey.metallic = 1.0f; grey.roughness = 0.25f; grey.doubleSided = true;
            auto floor25 = makeQuad({1, 0, 0}, {0, 0, -1}, {0, 1, 0}, 30.0f, grey, "rt-dn-floor-025");
            CHECK(uploadModel(d, *floor25));
            Camera side;
            side.target = {0, 0.2f, 0}; side.distance = 4; side.pitch = 0.45f; side.yaw = 0;
            side.minDistance = 0.1f; side.zNear = 0.05f; side.zFar = 200; side.fovY = 0.9f;
            const auto sideCam = [&](int) { return side; };
            const int moveAt = 24;
            const auto ballAt = [&](float x) {
                return [&ball, x](Renderer3D& r, int) {
                    ModelDraw b; b.model = ball.get(); b.world = mat4::translate({x, 0.5f, 0}); b.persistentId = 63; r.drawModel(b);
                };
            };
            const auto moving = [&](Renderer3D& r, int i) { ballAt(i < moveAt ? -1.2f : 1.2f)(r, i); };
            const auto seq = run(dn, floor25.get(), moveAt + 3, {moveAt - 1, moveAt, moveAt + 1, moveAt + 2}, sideCam, moving);
            const auto settledNew = run(dn, floor25.get(), moveAt, {}, sideCam, ballAt(1.2f));
            CHECK(seq.size() == 4 && settledNew.size() == 1);
            if (seq.size() == 4 && settledNew.size() == 1) {
                int ghostSet = 0, ghost[3] = {};
                for (int y = 0; y < H; ++y) for (int x = 0; x < W; ++x) {
                    if (!isRed(px(seq[0], x, y)) || isRed(px(settledNew[0], x, y))) continue;   // red only at the old place
                    ++ghostSet;
                    for (int k = 0; k < 3; ++k) if (isRed(px(seq[size_t(k + 1)], x, y))) ++ghost[k];
                }
                std::printf("  F3 old-place red pixels %d; still red after the move: frame+0 %d, +1 %d, +2 %d\n", ghostSet, ghost[0], ghost[1], ghost[2]);
                CHECK(ghostSet > 40);
                CHECK(ghost[1] * 10 <= ghostSet && ghost[2] * 20 <= ghostSet);
                if (!g_dumpDir.empty()) { writePpm(g_dumpDir + "/move-before.ppm", seq[0]); writePpm(g_dumpDir + "/move-after1.ppm", seq[2]); }
            }
            // ---- F5 moving camera (dolly + pan, 0.08 units / frame): no trail behind the moving reflection.
            {
                const auto movingCam = [&](int i) { Camera c = side; c.target.x += 0.08f * float(i); c.yaw = 0.01f * float(i); return c; };
                const int frames = 20;
                const auto seqMove = run(dn, floor25.get(), frames, {}, movingCam, ballAt(0.0f));
                const auto lastPose = [&](int) { return movingCam(frames - 1); };
                const auto staticRef = run(dn, floor25.get(), 24, {}, lastPose, ballAt(0.0f));
                const auto mirrorMove = run(dn, mirrorFloor.get(), frames, {}, movingCam, ballAt(0.0f));
                const auto mirrorRaw = run(raw, mirrorFloor.get(), 6, {}, lastPose, ballAt(0.0f));
                if (!seqMove.empty() && !staticRef.empty() && !mirrorMove.empty() && !mirrorRaw.empty()) {
                    int trail = 0, refRed = 0;
                    for (int y = 0; y < H; ++y) for (int x = 0; x < W; ++x) {
                        const bool a = isRed(px(seqMove[0], x, y)), b = isRed(px(staticRef[0], x, y));
                        if (b) ++refRed;
                        if (a && !b) ++trail;
                    }
                    double mse = 0;
                    for (size_t i = 0; i < mirrorMove[0].rgba.size(); ++i) {
                        if ((i & 3) == 3) continue;
                        const double dd = double(mirrorMove[0].rgba[i]) - double(mirrorRaw[0].rgba[i]);
                        mse += dd * dd;
                    }
                    mse /= double(W * H * 3);
                    const double psnr = mse > 0 ? 10.0 * std::log10(255.0 * 255.0 / mse) : 99.0;
                    std::printf("  F5 moving camera: red pixels %d (static converged reference), trail (red only while moving) %d; "
                                "mirror moving vs raw PSNR %.1f dB, reset %d\n", refRed, trail, psnr, int(seqMove[0].stats.rtHistoryReset));
                    CHECK(refRed > 40 && trail * 10 <= refRed && !seqMove[0].stats.rtHistoryReset);
                    CHECK(psnr > 30.0);
                    if (!g_dumpDir.empty()) { writePpm(g_dumpDir + "/camera-move-denoised.ppm", seqMove[0]); writePpm(g_dumpDir + "/camera-move-static-ref.ppm", staticRef[0]); }
                } else CHECK(false);
            }
            d.waitIdle();
            releaseModel(d, *ball); releaseModel(d, *floor25);
        }
        // ---- F4 history reset rules.
        {
            Renderer3D r;
            CHECK(r.init(d));
            setupRenderer(r, false);
            Prisma post;
            CHECK(post.init(d));
            post.setQuality(PrismaQuality::High);
            post.setSettings(settingsFrom("[" + dn + "]"));
            Camera far = cam; far.target = {0, 0, -20};                 // 20 units away: teleport
            Camera turned = cam; turned.pitch = 0.3f;                   // forward turns ~55 degrees in one frame
            struct Step { const char* what; Camera c; uint64_t view; int w, h; bool reset; };
            const std::vector<Step> steps = {
                {"first frame (no traced scene yet)", cam, 0, 128, 96, false}, {"first traced frame", cam, 0, 128, 96, true}, {"steady", cam, 0, 128, 96, false},
                {"teleport", far, 0, 128, 96, true}, {"steady", far, 0, 128, 96, false},
                {"back (teleport)", cam, 0, 128, 96, true}, {"rotation jump", turned, 0, 128, 96, true}, {"steady", turned, 0, 128, 96, false},
                {"other view id", turned, 7, 128, 96, true}, {"view 7 steady", turned, 7, 128, 96, false},
                {"view 0 again (same pose)", turned, 0, 128, 96, false}, {"resize", turned, 0, 112, 80, true},
                {"steady", turned, 0, 112, 80, false}};
            for (const Step& st : steps) {
                post.setViewId(st.view);
                W = st.w; H = st.h;
                d.beginFrame(W, H);
                r.beginScene(st.c, W, H);
                ModelDraw f; f.model = roughFloor.get(); f.persistentId = 61; r.drawModel(f);
                ModelDraw c; c.model = ceiling.get(); c.world = mat4::translate({0, 6, 0}); c.persistentId = 62; r.drawModel(c);
                r.render(gfx::PassDesc{}, &post);
                r.resolvePrisma();
                d.endPass();
                d.endFrame();
                const PrismaStats& ps = post.stats();
                std::printf("  F4 %-34s view %llu %dx%d: denoise %d reset %d (expected %d) reason '%s'\n", st.what,
                            (unsigned long long)st.view, W, H, int(ps.rtDenoise), int(ps.rtHistoryReset), int(st.reset), ps.rtReason.c_str());
                if (&st == &steps.front()) CHECK(!ps.rtReflections && ps.rtReason == "no traced geometry yet");
                else CHECK(ps.rtDenoise && ps.rtHistoryReset == st.reset);
            }
            W = 128; H = 96;
            d.waitIdle();
            post.shutdown();
            r.shutdown();
        }
        d.waitIdle();
        releaseModel(d, *ceiling); releaseModel(d, *roughFloor); releaseModel(d, *mirrorFloor);
    }
    std::printf("rt_denoise_vulkan: %d checks, %d failures\n", g_checks, g_errors);
    return g_errors ? 1 : 0;
}

#ifdef __ANDROID__
int main(int argc, char** argv) { return aiverseMain(argc, argv); }
#endif
