// Surface G-buffer (rt/materials stage 3) through the real Renderer3D + PRISMA on a Vulkan device
// (CI / Linux: Mesa lavapipe; skips without a driver):
//  * without a request: no G-buffer texture, no status, SSR uses the depth normal;
//  * PRISMA screenSpaceReflections.surfaceGBuffer = 1 requests it: the opaque model pass is split into
//    an MRT pass, the G-buffer holds the oct-encoded world normal, roughness and metallic of the model
//    and zero on background pixels, and SSR reports that it read it;
//  * Renderer3D::setSurfaceGBufferRequested works without PRISMA consumers (RT pass request);
//  * rayTracingDrawObjects (RtScene -> RT tables adapter) returns the drawn model with its TLAS row.
#include "engine/gfx/vulkan/Vulkan.h"
#include "engine/render/Prisma.h"
#include "engine/render/PrismaData.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/RtMaterials.h"
#include "engine/render/SurfaceGBuffer.h"
#include "engine/data/Json.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <memory>
#include <vector>

using namespace aiverse;

namespace {
int failures = 0;
#define CHECK(c) do { if (!(c)) { ++failures; std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
constexpr int W = 96, H = 64;

float half(uint16_t h) {
    const uint32_t s = (h >> 15) & 1u, e = (h >> 10) & 31u, m = h & 1023u;
    float v = e == 0 ? std::ldexp(float(m), -24) : e == 31 ? INFINITY : std::ldexp(float(m | 1024u), int(e) - 25);
    return s ? -v : v;
}

std::unique_ptr<render::Model> makeQuad() {
    auto m = std::make_unique<render::Model>();
    m->path = "rt-gbuffer-quad";
    m->batching.autoLod = false;
    m->materials.resize(1);
    auto& mat = m->materials[0];
    mat.baseColor = {0.8f, 0.8f, 0.8f, 1};
    mat.roughness = 0.3f; mat.metallic = 0.7f;
    mat.doubleSided = true; mat.castShadow = false;
    render::MeshDef mesh;
    for (const auto& p : std::array<render::float3, 4>{{{-1, -1, 0}, {1, -1, 0}, {-1, 1, 0}, {1, 1, 0}}}) {
        render::ModelVertex v;
        v.pos = p; v.nrm = {0, 0, 1}; v.uv = {(p.x + 1) * 0.5f, (p.y + 1) * 0.5f};
        m->vertices.push_back(v);
    }
    m->indices = {0, 1, 2, 1, 3, 2};
    render::Primitive prim;
    prim.material = 0; prim.firstIndex = 0; prim.indexCount = 6; prim.firstVertex = 0; prim.vertexCount = 4;
    prim.boundsMin = {-1, -1, 0}; prim.boundsMax = {1, 1, 0};
    mesh.primitives.push_back(prim);
    mesh.boundsMin = {-1, -1, 0}; mesh.boundsMax = {1, 1, 0};
    m->meshes.push_back(std::move(mesh));
    render::Node node; node.mesh = 0; node.name = "quad";
    m->nodes.push_back(std::move(node));
    m->finalize();
    return m;
}

struct Frame { std::vector<uint8_t> color; bool written = false; bool ssrGbuffer = false; std::vector<uint8_t> gbuffer; int gw = 0, gh = 0; std::string reason; size_t rtObjects = 0; };

Frame renderFrame(gfx::Device& d, render::Renderer3D& r, render::Prisma& post, const render::Model& model, bool readBack) {
    Frame out;
    auto result = std::make_shared<gfx::TextureReadbackResult>();
    auto done = std::make_shared<bool>(false);
    auto color = std::make_shared<std::vector<uint8_t>>();
    d.captureNextFrame([color](int, int, std::vector<uint8_t> px) { *color = std::move(px); });
    d.beginFrame(W, H);
    render::Camera camera;
    camera.target = {0, 0, 0}; camera.distance = 3.0f; camera.pitch = 0.0f; camera.yaw = 0.0f;
    r.beginScene(camera, W, H);
    render::ModelDraw draw;
    draw.model = &model;
    draw.persistentId = 42;
    draw.flags = render::kDrawStatic;
    r.drawModel(draw);
    r.render(gfx::PassDesc{}, &post);
    std::vector<render::rt::RtDrawObject> objects;
    r.rayTracingDrawObjects(objects);
    out.rtObjects = objects.size();
    if (!objects.empty() && objects[0].row == render::rt::kRtNoSlot) ++failures;
    r.resolvePrisma();
    out.written = r.surfaceGBufferStatus().written;
    out.reason = r.surfaceGBufferStatus().reason;
    out.ssrGbuffer = post.stats().ssrSurfaceGBuffer;
    d.endPass();
    bool queued = false;
    if (readBack && r.surfaceGBuffer().valid())
        queued = d.readTextureAsync(r.surfaceGBuffer(), {}, [result, done](gfx::TextureReadbackResult res) { *result = std::move(res); *done = true; });
    d.endFrame();
    for (int i = 0; i < 12 && queued && !*done; ++i) { d.beginFrame(W, H); d.endFrame(); }
    for (int i = 0; i < 4 && color->empty(); ++i) { d.beginFrame(W, H); d.endFrame(); }
    out.color = *color;
    if (*done && result->success()) { out.gbuffer = result->pixels; out.gw = result->width; out.gh = result->height; }
    if (!r.modelError().empty()) { std::printf("model error: %s\n", r.modelError().c_str()); ++failures; }
    return out;
}

void texel(const Frame& f, int x, int y, float v[4]) {
    const uint16_t* p = reinterpret_cast<const uint16_t*>(f.gbuffer.data()) + (size_t(y) * size_t(f.gw) + size_t(x)) * 4;
    for (int i = 0; i < 4; ++i) v[i] = half(p[i]);
}
} // namespace

int aiverseMain(int, char**) {
    std::string err;
    auto dev = gfx::createVulkanDevice(gfx::VulkanWindow{}, &err);
    if (!dev) { std::printf("rt_gbuffer_vulkan: skipped (%s)\n", err.c_str()); return 0; }
    gfx::Device& d = *dev;
    std::printf("%s\n", d.info().name.c_str());
    {
        render::Renderer3D r;
        CHECK(r.init(d));
        r.setShadowQuality(render::ShadowQuality::Off);
        r.setMaterialQuality(render::MaterialQuality::High);
        r.lighting.fogDensity = 0;
        render::Prisma post;
        CHECK(post.init(d));
        post.setQuality(render::PrismaQuality::High);
        auto settingsWith = [](float surfaceGBuffer) {
            render::PrismaSettings s = render::parsePrisma(
                Json::parse(std::string(R"({"effects":[{"type":"screenSpaceReflections","intensity":0.6,"surfaceGBuffer":)") +
                            std::to_string(surfaceGBuffer) + "}]}"), Json());
            s.hdr = render::HdrMode::On;
            return s;
        };
        auto model = makeQuad();
        CHECK(render::uploadModel(d, *model));
        const bool rtScene = r.setRayTracingScene(true);   // RtScene rows feed the RT tables adapter

        // 1) No request: nothing allocated or written; SSR uses depth normals.
        post.setSettings(settingsWith(0));
        Frame f0 = renderFrame(d, r, post, *model, true);
        Frame f1 = renderFrame(d, r, post, *model, true);
        CHECK(!f1.written && !r.surfaceGBuffer().valid() && !r.surfaceGBufferStatus().requested && !f1.ssrGbuffer);
        CHECK(!rtScene || f1.rtObjects == 1);

        // 2) PRISMA SSR requests the G-buffer.
        post.setSettings(settingsWith(1));
        Frame g = renderFrame(d, r, post, *model, true);
        g = renderFrame(d, r, post, *model, true);
        std::printf("requested: written=%d ssrGbuffer=%d reason='%s' readback=%dx%d\n", int(g.written), int(g.ssrGbuffer),
                    g.reason.c_str(), g.gw, g.gh);
        CHECK(g.written && g.ssrGbuffer && g.gw == W && g.gh == H && g.gbuffer.size() == size_t(W * H * 8));
        if (g.gbuffer.size() == size_t(W * H * 8)) {
            float c[4], bg[4];
            texel(g, W / 2, H / 2, c);
            texel(g, 1, 1, bg);
            render::gbuffer::OctNormal e{c[0], c[1]};
            float nx, ny, nz;
            render::gbuffer::octDecode(e, nx, ny, nz);
            std::printf("centre: oct=(%.3f %.3f) n=(%.3f %.3f %.3f) rough=%.3f metal=%.3f | corner=(%.3f %.3f %.3f %.3f)\n",
                        c[0], c[1], nx, ny, nz, c[2], c[3], bg[0], bg[1], bg[2], bg[3]);
            CHECK(std::fabs(std::fabs(nz) - 1.0f) < 0.01f);                   // quad normal (0, 0, +-1)
            CHECK(std::fabs(c[2] - 0.3f) < 0.01f && std::fabs(c[3] - 0.7f) < 0.01f);   // roughness, metallic
            CHECK(bg[2] < render::gbuffer::kSurfaceGBufferValidMin);                // background: no model surface
        }

        // 3) Request withdrawn: the texture is released again.
        post.setSettings(settingsWith(0));
        Frame back = renderFrame(d, r, post, *model, false);
        CHECK(!back.written && !r.surfaceGBuffer().valid());

        // 4) Native request (RT pass) without any PRISMA consumer.
        r.setSurfaceGBufferRequested(true);
        Frame n = renderFrame(d, r, post, *model, false);
        CHECK(n.written && !n.ssrGbuffer);
        // The split MRT pass must not change the image: same frame with and without the native request.
        // Deterministic chain for the comparison: SSR (per-frame jitter) off.
        {
            render::PrismaSettings still = render::parsePrisma(
                Json::parse(R"({"effects":[{"type":"screenSpaceReflections","intensity":0}]})"), Json());
            still.hdr = render::HdrMode::On;
            post.setSettings(still);
        }
        r.setSurfaceGBufferRequested(false);
        Frame plain0 = renderFrame(d, r, post, *model, false);
        Frame plain = renderFrame(d, r, post, *model, false);
        size_t noise = 0;
        int noiseMax = 0;
        for (size_t i = 0; i < plain.color.size() && i < plain0.color.size(); ++i) {
            noise += plain.color[i] != plain0.color[i];
            noiseMax = std::max(noiseMax, std::abs(int(plain.color[i]) - int(plain0.color[i])));
        }
        std::printf("two consecutive plain frames: %zu bytes differ (max %d)\n", noise, noiseMax);
        r.setSurfaceGBufferRequested(true);
        Frame split = renderFrame(d, r, post, *model, false);
        size_t diff = 0;
        int diffMax = 0;
        for (size_t i = 0; i < plain.color.size() && i < split.color.size(); ++i) {
            diff += plain.color[i] != split.color[i];
            diffMax = std::max(diffMax, std::abs(int(plain.color[i]) - int(split.color[i])));
        }
        std::printf("image with/without the G-buffer MRT pass: %zu of %zu bytes differ (max %d)\n", diff, plain.color.size(), diffMax);
        // PRISMA's per-frame +-1/255 output dither is the only frame-to-frame change (noiseMax above).
        CHECK(noiseMax <= 1 && !plain.color.empty() && plain.color.size() == split.color.size() && diffMax <= noiseMax && split.written);
        r.setSurfaceGBufferRequested(false);
        (void)f0;
        d.waitIdle();
        post.shutdown();
        r.shutdown();
    }
    std::printf("rt_gbuffer_vulkan: %s\n", failures ? "FAIL" : "PASS");
    return failures ? 1 : 0;
}
