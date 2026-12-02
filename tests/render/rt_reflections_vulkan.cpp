// RT reflections (rt/reflections stages A, 4 and 6) on a real Vulkan device with VK_KHR_ray_query
// (Mesa lavapipe in CI/dev; exit 77 = SKIP without Vulkan / ray query / bindless tables):
//  A) end to end through the TLAS: Renderer3D RtScene rows -> RtSceneTables (row = custom index) ->
//     a probe kernel built from the reflection kernel's own code (RtReflectionShaders.h) traces rays at
//     a textured quad; the hit's material evaluation returns the texel colour of the 2x2 base texture,
//     the custom index is the RtScene row and the hit distance is exact;
//  B) PRISMA rayTracedReflections, mirror floor, camera looking down: the floor reflects a red quad that
//     hangs ABOVE the camera, outside the frustum (no SSR can see it) -- in full and in hybrid mode;
//     without the effect the floor shows the environment;
//  C) energy: metallic sphere over the mirror floor in a uniform environment: the ray-traced reflection
//     of the sphere matches the rasterized sphere within 10 % (mean linear luminance of the LDR pixels);
//  D) a device without ray tracing (AIVERSE_VK_RAYTRACING=0): the effect reports why it is inactive and
//     the frame is byte-for-byte the frame without the effect (SSR chain as before).
//  E) sun energy (rt/fixes-m3): a sun-lit diffuse red box over the mirror floor, eye at the box's mid height (only
//     its front face is seen, directly and in the mirror): the RT reflection of the face matches the rasterized
//     face within 10 % in full mode -- for a plain and for a mirrored (scale x -1) transform. Hit normals that
//     face the wrong way (the Metal facing bug) shade the lit face as unlit and fail this;
//  F) the RT quality governor gets GPU time without a host feed: Prisma's own whole-frame timer through the
//     device's GpuTimingRouter (Vulkan timestamps; Metal command-buffer GPUStartTime / GPUEndTime);
//  G) hybrid seam: a tall box whose reflection is partly SSR (short SSR rays) and partly RT; the row-mean
//     luminance of the reflected face has no step (max adjacent-row jump <= 6 % of its mean) and matches full;
//  H) material zoo (the M3 GPU fault of museum hall 1): many materials and textures (sRGB / linear / normal / ORM /
//     emissive / alpha-tested / blended / unlit / vertex colours / subsurface presets / per-instance overrides /
//     mirrored) traced with glass, hit AO, shadow rays and 2 bounces; the device stays healthy, every TLAS row has a
//     record (RtInstanceTable::reserveRows) and the kernel bounds (rtrRecordOk) skip rows without one.
//     Run with AIVERSE_VK_VALIDATION=1 AIVERSE_VK_ROBUST=1 for the validation layer / robustBufferAccess2;
//  I) TLAS = raster (phantom geometry in the museum mirrors): a draw faded to zero opacity, a hidden material (alpha
//     blended at zero opacity, VIVID / MetaHuman eye shells) and a short override list (the raster keeps the
//     model's materials) -- only what the raster shows is traced.
#include "engine/gfx/vulkan/Vulkan.h"
#include "engine/gfx/vulkan/VkShaderCompiler.h"
#include "engine/data/Json.h"
#include "engine/render/Prisma.h"
#include "engine/render/PrismaData.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/RtMaterials.h"
#include "engine/render/RtReflectionShaders.h"
#include "engine/render/RtReflections.h"
#include "engine/render/RtScene.h"
#include "engine/render/Subsurface.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

using namespace aiverse;
using namespace aiverse::render;

namespace {
int g_errors = 0, g_checks = 0;
#define CHECK(c) do { ++g_checks; if (!(c)) { ++g_errors; std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
constexpr int W = 96, H = 64;

// Quad of size 2 * half in the plane spanned by axes a, b (normal n), uv over the quad.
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
    // Winding: counter-clockwise seen from +n.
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
    m->path = "rt-sphere";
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

// Axis-aligned box of half extents h, faces counter-clockwise seen from outside, per-face normals.
std::unique_ptr<Model> makeBox(float3 h, const Material& mat, const char* name) {
    auto m = std::make_unique<Model>();
    m->path = name;
    m->batching.autoLod = false;
    const float3 axes[3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    for (int f = 0; f < 6; ++f) {
        const float3 n = axes[f / 2] * (f % 2 ? -1.0f : 1.0f);
        const float3 a = axes[(f / 2 + 1) % 3], b = axes[(f / 2 + 2) % 3];   // a x b = +axis
        const float3 c{n.x * h.x, n.y * h.y, n.z * h.z};
        const float ha = dot(a, h), hb = dot(b, h);
        const uint32_t base = uint32_t(m->vertices.size());
        const float p[4][2] = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
        for (auto& xy : p) {
            ModelVertex v;
            v.pos = c + a * (xy[0] * ha) + b * (xy[1] * hb);
            v.nrm = n;
            v.uv = {(xy[0] + 1) * 0.5f, (xy[1] + 1) * 0.5f};
            v.tangent = {a.x, a.y, a.z, 1};
            m->vertices.push_back(v);
        }
        if (f % 2 == 0) m->indices.insert(m->indices.end(), {base, base + 1, base + 2, base, base + 2, base + 3});
        else m->indices.insert(m->indices.end(), {base, base + 2, base + 1, base, base + 3, base + 2});
    }
    Primitive prim;
    prim.indexCount = uint32_t(m->indices.size()); prim.vertexCount = uint32_t(m->vertices.size()); prim.material = 0;
    prim.boundsMin = {-h.x, -h.y, -h.z}; prim.boundsMax = h;
    MeshDef mesh; mesh.name = name; mesh.primitives.push_back(prim);
    mesh.boundsMin = prim.boundsMin; mesh.boundsMax = prim.boundsMax;
    m->meshes.push_back(std::move(mesh));
    Node node; node.name = name; node.mesh = 0;
    m->nodes.push_back(node);
    m->materials.push_back(mat);
    m->finalize();
    return m;
}

// ---- A) probe kernel: the reflection kernel's code + a main that evaluates materials at hits.
std::string probeKernel(uint32_t capacity) {
    return rtrefl::glslKernelCommon(capacity) + R"(
layout(set = 0, binding = 14, std430) buffer ProbeOut { vec4 probe[]; };
void main() {
    uint i = gl_GlobalInvocationID.x;
    if (i >= 4u) return;
    vec2 xy = vec2((i & 1u) == 0u ? -0.5 : 0.5, (i & 2u) == 0u ? -0.5 : 0.5);
    RtrHit h = rtrTrace(vec3(xy, 0.0), vec3(0.0, 0.0, -1.0), 100.0, 5u, false);
    if (!h.hit) { probe[i * 2u] = vec4(-1.0); probe[i * 2u + 1u] = vec4(-1.0); return; }
    RtInstance inst = rtInstances[h.custom];
    RtMaterial m = rtMaterials[inst.materialIndex];
    RtVertexData vd = rtrFetch(inst, h.prim, h.bc);
    RtSurface sf = rtEvaluateMaterial(m, inst, vd.uv, vd.n, vd.t, vd.c, h.front, 0.0);
    probe[i * 2u] = vec4(sf.base, float(h.custom));
    probe[i * 2u + 1u] = vec4(h.t, vd.uv, sf.normal.z);
}
)";
}

float srgbToLinear(uint8_t v) { return rtSrgbDecode(float(v) / 255.0f); }

struct Shot { std::vector<uint8_t> rgba; PrismaStats stats; };

// Renders `frames` frames and returns the last presented image (RGBA8) and PRISMA stats.
template <class Submit>
Shot renderFrames(gfx::Device& d, Renderer3D& r, Prisma& post, const Camera& cam, int frames, Submit submit) {
    Shot out;
    for (int i = 0; i < frames; ++i) {
        auto color = std::make_shared<std::vector<uint8_t>>();
        const bool last = i + 1 == frames;
        if (last) d.captureNextFrame([color](int, int, std::vector<uint8_t> px) { *color = std::move(px); });
        d.beginFrame(W, H);
        r.beginScene(cam, W, H);
        submit();
        r.render(gfx::PassDesc{}, &post);
        r.resolvePrisma();
        d.endPass();
        d.endFrame();
        if (last) {
            for (int k = 0; k < 4 && color->empty(); ++k) { d.beginFrame(W, H); d.endFrame(); }
            out.rgba = *color;
            out.stats = post.stats();
        }
    }
    return out;
}

const uint8_t* px(const Shot& s, int x, int y) { return s.rgba.data() + (size_t(y) * W + size_t(x)) * 4; }
// AIVERSE_RT_TEST_DUMP=<dir>: the checked frames as PPM files (debugging aid).
void dumpShot(const Shot& s, const char* name) {
    const char* dir = std::getenv("AIVERSE_RT_TEST_DUMP");
    if (!dir || s.rgba.empty()) return;
    const std::string path = std::string(dir) + "/" + name + ".ppm";
    if (FILE* f = std::fopen(path.c_str(), "wb")) {
        std::fprintf(f, "P6\n%d %d\n255\n", W, H);
        for (size_t i = 0; i < size_t(W) * H; ++i) std::fwrite(s.rgba.data() + i * 4, 1, 3, f);
        std::fclose(f);
    }
}

PrismaSettings settingsFrom(const std::string& effects) {
    std::vector<std::string> issues;
    PrismaSettings s = parsePrisma(Json::parse("{\"effects\":" + effects + "}"), Json(), &issues);
    for (const auto& i : issues) std::printf("  prisma issue: %s\n", i.c_str());
    s.hdr = HdrMode::On;
    return s;
}

void setupRenderer(Renderer3D& r) {
    r.setShadowQuality(ShadowQuality::Off);
    r.setMaterialQuality(MaterialQuality::High);
    r.lighting.fogDensity = 0;
}

float luminance(const uint8_t* p) {
    return 0.2126f * srgbToLinear(p[0]) + 0.7152f * srgbToLinear(p[1]) + 0.0722f * srgbToLinear(p[2]);
}
} // namespace

int aiverseMain(int, char**) {
    std::string err;
    auto dev = gfx::createVulkanDevice(gfx::VulkanWindow{}, &err);
    if (!dev) { std::printf("rt_reflections_vulkan: SKIPPED (no Vulkan: %s)\n", err.c_str()); return 77; }
    gfx::Device& d = *dev;
    if (!d.info().rayTracing || !d.textureTableCaps().supported) {
        std::printf("rt_reflections_vulkan: SKIPPED (ray query %d, bindless %d)\n", int(d.info().rayTracing),
                    int(d.textureTableCaps().supported));
        return 77;
    }
    std::printf("%s\n", d.info().name.c_str());

    // ================================================================ A) TLAS -> tables -> material
    {
        Renderer3D r;
        CHECK(r.init(d));
        CHECK(r.setRayTracingScene(true));
        Material mat;
        mat.doubleSided = true;
        mat.baseColor = {1, 1, 1, 1};
        mat.roughness = 0.5f;
        mat.baseTex = 0;
        auto quad = makeQuad({1, 0, 0}, {0, 1, 0}, {0, 0, 1}, 1.0f, mat, "rt-textured-quad");
        Image img;
        img.name = "rt-probe-2x2";
        img.width = 2; img.height = 2; img.nearest = true; img.repeat = false;
        // texel (x, y): row-major, row 0 first.
        img.rgba = {255, 0, 0, 255,   0, 255, 0, 255,
                    0, 0, 255, 255,   255, 255, 255, 255};
        quad->images.push_back(img);
        CHECK(uploadModel(d, *quad));
        Camera cam;
        cam.target = {0, 0, -10}; cam.distance = 10; cam.pitch = 0; cam.yaw = 0;
        cam.minDistance = 0.1f; cam.zNear = 0.1f; cam.zFar = 100;
        for (int f = 0; f < 2; ++f) {
            d.beginFrame(W, H);
            r.beginScene(cam, W, H);
            ModelDraw md; md.model = quad.get(); md.world = mat4::translate({0, 0, -4}); md.persistentId = 11;
            r.drawModel(md);
            r.render(gfx::PassDesc{});
            d.endPass();
            d.endFrame();
        }
        const RtScene* scene = r.rayTracingScene();
        CHECK(scene && scene->topLevel().valid() && scene->instances().size() == 1);
        std::vector<rt::RtDrawObject> objects;
        r.rayTracingDrawObjects(objects);
        CHECK(objects.size() == 1 && scene && objects[0].row == scene->instances()[0].userId);
        rt::RtSceneTables tables;
        gfx::Device& dd = d;
        const rt::RtGeometryResolver resolve = [&dd](const rt::RtDrawObject& o) {
            return rt::RtGeometryAddress{dd.bufferDeviceAddress(o.vertexBuffer), dd.bufferDeviceAddress(o.indexBuffer)};
        };
        const auto st = tables.update(objects, {d.gpuSubmissionFence(), d.gpuCompletedFence()}, resolve, rtDrawObjectMaterial);
        CHECK(st.added == 1 && st.rejected == 0);
        CHECK(!tables.instances().records().empty() && tables.instances().records()[objects.empty() ? 0 : objects[0].row].vertexAddress != 0);
        const uint32_t capacity = 64;
        d.beginFrame(W, H);
        CHECK(tables.upload(d, capacity));
        d.endFrame();
        const std::string src = probeKernel(tables.textureTableCapacity());
        gfx::ComputeDesc cd;
        cd.glsl = src.c_str();
        cd.vulkanLayout = gfx::VulkanComputeLayout::TextureResourcesRayQuery;
        cd.textureTableCapacity = tables.textureTableCapacity();
        const gfx::ComputeHandle kernel = d.createCompute(cd);
        if (!kernel.valid()) std::printf("probe kernel: %s\n", d.lastError().c_str());
        CHECK(kernel.valid());
        gfx::BufferDesc ob; ob.type = gfx::BufferType::Storage; ob.size = 8 * 16;
        const gfx::BufferHandle out = d.createBuffer(ob);
        if (kernel.valid() && scene) {
            rtrefl::Uniforms u{};
            u.glass[3] = float(tables.instances().records().size());   // table bounds (rtrRecordOk)
            u.ao[3] = float(tables.materials().records().size());
            d.beginFrame(W, H);
            CHECK(d.beginCompute(kernel));
            d.setComputeBuffer(rtrefl::kBufMaterials, tables.materialBuffer());
            d.setComputeBuffer(rtrefl::kBufInstances, tables.instanceBuffer());
            d.setComputeBuffer(2, out);
            d.setComputeUniforms(&u, sizeof u);
            CHECK(d.bindComputeTextureTable(tables.textureTable()));
            CHECK(d.bindComputeAccel(0, scene->topLevel()));
            CHECK(d.dispatchChecked(4, 1));
            d.endCompute();
            d.endFrame();
            std::vector<float> res(32, 0);
            CHECK(d.readBuffer(out, res.data(), res.size() * 4));
            // Ray i at (x, y) = (+-0.5, +-0.5) hits uv ((x+1)/2, (y+1)/2) = texel (u*2, v*2).
            const uint8_t* texel[4] = {&img.rgba[0], &img.rgba[4], &img.rgba[8], &img.rgba[12]};
            for (int i = 0; i < 4; ++i) {
                const float* base = &res[size_t(i) * 8];
                const float* aux = base + 4;
                const uint8_t* t = texel[i];
                std::printf("  ray %d: base (%.3f %.3f %.3f) custom %.0f t %.3f uv (%.2f %.2f) n.z %.2f | texel (%u %u %u)\n",
                            i, base[0], base[1], base[2], base[3], aux[0], aux[1], aux[2], aux[3], t[0], t[1], t[2]);
                CHECK(std::fabs(aux[0] - 4.0f) < 1e-3f);
                CHECK(std::lround(base[3]) == long(scene->instances()[0].userId));
                for (int c = 0; c < 3; ++c) CHECK(std::fabs(base[c] - srgbToLinear(t[c])) < 0.02f);
                CHECK(std::fabs(aux[3] - 1.0f) < 1e-3f);   // world normal +z (front face)
            }
        }
        d.waitIdle();
        tables.releaseGpu(d);
        if (kernel.valid()) d.destroyCompute(kernel);
        d.destroyBuffer(out);
        r.shutdown();
        releaseModel(d, *quad);
    }

    // Shared scene for B / C: mirror floor (white metal, roughness 0.045 -> mirror rays).
    Material floorMat;
    floorMat.baseColor = {1, 1, 1, 1};
    floorMat.metallic = 1.0f; floorMat.roughness = 0.045f;
    floorMat.doubleSided = true;
    auto floor = makeQuad({1, 0, 0}, {0, 0, -1}, {0, 1, 0}, 20.0f, floorMat, "rt-mirror-floor");
    CHECK(uploadModel(d, *floor));

    // ================================================================ B) off-screen object in the mirror
    {
        Material red;
        red.baseColor = {1, 0.05f, 0.05f, 1};
        red.shading = ShadingModel::Unlit;
        red.doubleSided = true;
        auto ceiling = makeQuad({1, 0, 0}, {0, 0, 1}, {0, -1, 0}, 30.0f, red, "rt-red-ceiling");
        CHECK(uploadModel(d, *ceiling));
        Camera cam;
        cam.target = {0, 0, 0}; cam.distance = 3; cam.pitch = 1.25f; cam.yaw = 0;
        cam.minDistance = 0.1f; cam.zNear = 0.1f; cam.zFar = 200; cam.fovY = 0.9f;
        // eye height 3 * sin(1.25) = 2.85; the ceiling at y = 6 is above the camera, every frustum ray
        // points down (pitch 72 deg, half fov 26 deg): the ceiling is never rasterized.
        auto run = [&](const std::string& effects, bool withCeiling, Shot& shot, uint32_t* drawnTriangles) {
            Renderer3D r;
            CHECK(r.init(d));
            setupRenderer(r);
            Prisma post;
            CHECK(post.init(d));
            post.setQuality(PrismaQuality::High);
            post.setSettings(settingsFrom(effects));
            shot = renderFrames(d, r, post, cam, 4, [&]() {
                ModelDraw f; f.model = floor.get(); f.persistentId = 21; r.drawModel(f);
                if (withCeiling) {
                    ModelDraw c; c.model = ceiling.get(); c.world = mat4::translate({0, 6, 0}); c.persistentId = 22;
                    r.drawModel(c);
                }
            });
            if (drawnTriangles) *drawnTriangles = uint32_t(r.profile().cameraModelTriangles);
            const auto& gs = r.surfaceGBufferStatus();
            std::printf("  [%s] rt %d hybrid %d temporal %d %dx%d instances %u reason '%s' gbuffer %d '%s'\n",
                        effects.c_str(), int(shot.stats.rtReflections), int(shot.stats.rtHybrid),
                        int(shot.stats.rtTemporal), shot.stats.rtWidth, shot.stats.rtHeight, shot.stats.rtInstances,
                        shot.stats.rtReason.c_str(), int(gs.written), gs.reason.c_str());
            if (!r.modelError().empty()) std::printf("  model error: %s\n", r.modelError().c_str());
            d.waitIdle();
            post.shutdown();
            r.shutdown();
        };
        Shot off, full, hybrid, fullSsr;
        uint32_t tris = 0;
        run(R"([{"type":"screenSpaceReflections","intensity":0.8}])", true, off, &tris);
        run(R"([{"type":"rayTracedReflections","mode":"full","resolutionScale":1,"temporal":false}])", true, full, nullptr);
        run(R"([{"type":"screenSpaceReflections","intensity":0.8},{"type":"rayTracedReflections","mode":"hybrid","resolutionScale":0.5}])", true, hybrid, nullptr);
        run(R"([{"type":"screenSpaceReflections","intensity":0.8},{"type":"rayTracedReflections","mode":"full","resolutionScale":1,"temporal":false}])", true, fullSsr, nullptr);
        CHECK(fullSsr.stats.rtReflections && !fullSsr.stats.rtHybrid && fullSsr.stats.rtSsrFallback && !full.stats.rtSsrFallback);
        CHECK(!fullSsr.rgba.empty() && fullSsr.rgba == full.rgba);   // every ray hits the ceiling: SSR fallback unused
        // The ceiling's bounding sphere passes CPU culling (submitted, then clipped by the GPU); what matters
        // is that no pixel of it is visible: the SSR-only frame below has no red pixel at all.
        std::printf("  camera model triangles submitted (off run): %u\n", tris);
        const float3 eye = cam.eye();
        CHECK(eye.y < 6.0f && cam.pitch - cam.fovY * 0.5f > 0.5f);   // every frustum ray points down
        CHECK(full.stats.rtReflections && !full.stats.rtHybrid && full.stats.rtReason.empty());
        CHECK(hybrid.stats.rtReflections && hybrid.stats.rtHybrid && hybrid.stats.rtTemporal);
        CHECK(full.stats.rtInstances == 2);
        if (!off.rgba.empty() && !full.rgba.empty() && !hybrid.rgba.empty()) {
            const uint8_t* a = px(off, W / 2, H / 2);
            const uint8_t* b = px(full, W / 2, H / 2);
            const uint8_t* c = px(hybrid, W / 2, H / 2);
            std::printf("  floor centre: off (%u %u %u)  RT full (%u %u %u)  RT hybrid (%u %u %u)\n",
                        a[0], a[1], a[2], b[0], b[1], b[2], c[0], c[1], c[2]);
            CHECK(b[0] > 150 && b[1] < 80 && b[2] < 80);      // the off-screen red ceiling in the mirror
            CHECK(c[0] > 150 && c[1] < 80 && c[2] < 80);
            CHECK(!(a[0] > 150 && a[1] < 80));                // SSR cannot see it
            // Whole floor: red almost everywhere with RT (mirror reflects the ceiling in every direction).
            int redFull = 0, redOff = 0;
            for (int y = 0; y < H; ++y) for (int x = 0; x < W; ++x) {
                const uint8_t* p = px(full, x, y); if (p[0] > 150 && p[1] < 80) ++redFull;
                const uint8_t* q = px(off, x, y); if (q[0] > 150 && q[1] < 80) ++redOff;
            }
            std::printf("  red pixels: off %d, RT full %d of %d\n", redOff, redFull, W * H);
            CHECK(redFull > W * H * 9 / 10 && redOff == 0);
        } else CHECK(false);
        releaseModel(d, *ceiling);
    }

    // ================================================================ C) energy: sphere vs its reflection
    {
        Material metal;
        metal.baseColor = {1.0f, 0.35f, 0.3f, 1};
        metal.metallic = 1.0f; metal.roughness = 0.3f;
        auto sphere = makeSphere(0.5f, metal);
        CHECK(uploadModel(d, *sphere));
        Camera cam;
        cam.target = {0, 0.75f, -3}; cam.distance = 3; cam.pitch = 0.32f; cam.yaw = 0;
        cam.minDistance = 0.1f; cam.zNear = 0.1f; cam.zFar = 200; cam.fovY = 1.0f;
        Renderer3D r;
        CHECK(r.init(d));
        setupRenderer(r);
        r.lighting.sunIntensity = 0.0f;   // uniform environment only: view-independent radiance of the sphere
        r.lighting.skyColor = {0.6f, 0.6f, 0.6f};
        r.lighting.groundColor = {0.6f, 0.6f, 0.6f};
        Prisma post;
        CHECK(post.init(d));
        post.setQuality(PrismaQuality::High);
        post.setSettings(settingsFrom(R"([{"type":"rayTracedReflections","mode":"full","resolutionScale":1,"maxRoughness":0.2,"temporal":false}])"));
        const Shot shot = renderFrames(d, r, post, cam, 4, [&]() {
            ModelDraw f; f.model = floor.get(); f.persistentId = 31; r.drawModel(f);
            ModelDraw s; s.model = sphere.get(); s.world = mat4::translate({0, 0.9f, -3}); s.persistentId = 32; r.drawModel(s);
        });
        CHECK(shot.stats.rtReflections);
        // Rows containing sphere-coloured pixels: two clusters (sphere, its mirror image) split at the gap.
        std::vector<int> rowCount(H, 0);
        const auto sphereColoured = [](const uint8_t* p) { return int(p[0]) - int(p[1]) > 40; };
        for (int y = 0; y < H && !shot.rgba.empty(); ++y)
            for (int x = 0; x < W; ++x) if (sphereColoured(px(shot, x, y))) ++rowCount[size_t(y)];
        int first = -1, last = -1, gapStart = -1, gapLen = 0;
        for (int y = 0; y < H; ++y) if (rowCount[size_t(y)]) { if (first < 0) first = y; last = y; }
        for (int y = first, run = 0; y >= 0 && y <= last; ++y) {
            if (!rowCount[size_t(y)]) { ++run; if (run > gapLen) { gapLen = run; gapStart = y - run + 1; } }
            else run = 0;
        }
        CHECK(first >= 0 && gapLen > 0);
        if (first >= 0 && gapLen > 0) {
            double sum[2] = {0, 0}; int n[2] = {0, 0};
            for (int y = first; y <= last; ++y)
                for (int x = 0; x < W; ++x) {
                    const uint8_t* p = px(shot, x, y);
                    if (!sphereColoured(p)) continue;
                    const int side = y < gapStart ? 0 : 1;
                    sum[side] += luminance(p); ++n[side];
                }
            const double m0 = n[0] ? sum[0] / n[0] : 0, m1 = n[1] ? sum[1] / n[1] : 0;
            const double ratio = m0 > 0 && m1 > 0 ? std::max(m0, m1) / std::min(m0, m1) : 0;
            std::printf("  energy: cluster A %d px mean %.4f, cluster B %d px mean %.4f, ratio %.3f (rows %d..%d gap %d+%d)\n",
                        n[0], m0, n[1], m1, ratio, first, last, gapStart, gapLen);
            CHECK(n[0] > 40 && n[1] > 20);
            CHECK(ratio > 0 && ratio < 1.10);
        }
        d.waitIdle();
        post.shutdown();
        r.shutdown();
        releaseModel(d, *sphere);
    }
    // ================================================================ E) sun energy: lit face vs its reflection
    {
        Material red;
        red.baseColor = {0.8f, 0.08f, 0.06f, 1};
        red.metallic = 0.0f; red.roughness = 0.8f;
        auto box = makeBox({0.6f, 0.6f, 0.6f}, red, "rt-sun-box");
        CHECK(uploadModel(d, *box));
        Camera cam;   // eye (0, 0.8, 0) at the box's mid height: directly only its +z face is seen
        cam.target = {0, 0.8f, -3}; cam.distance = 3; cam.pitch = 0; cam.yaw = 0;
        cam.minDistance = 0.1f; cam.zNear = 0.1f; cam.zFar = 200; cam.fovY = 1.6f;
        double reflMedian[2] = {0, 0};
        for (int mirrored = 0; mirrored < 2; ++mirrored) {
            Renderer3D r;
            CHECK(r.init(d));
            setupRenderer(r);
            r.lighting.sunDir = normalize(float3{0.4f, 1.0f, 0.3f});   // the Mac capture scene's sun
            r.lighting.skyColor = {0.3f, 0.3f, 0.32f};
            r.lighting.groundColor = {0.3f, 0.3f, 0.3f};
            Prisma post;
            CHECK(post.init(d));
            post.setQuality(PrismaQuality::High);
            post.setSettings(settingsFrom(R"([{"type":"rayTracedReflections","mode":"full","resolutionScale":1,"temporal":false,"denoise":false,"adaptive":false}])"));
            const mat4 world = mat4::translate({0, 0.8f, -3}) * (mirrored ? mat4::scale({-1, 1, 1}) : mat4{});
            const Shot shot = renderFrames(d, r, post, cam, 4, [&]() {
                ModelDraw f; f.model = floor.get(); f.persistentId = 51; r.drawModel(f);
                ModelDraw b; b.model = box.get(); b.world = world; b.persistentId = 52; r.drawModel(b);
            });
            CHECK(shot.stats.rtReflections);
            dumpShot(shot, mirrored ? "sun-energy-mirrored" : "sun-energy");
            // Box pixels split at the horizon (eye height): above = the face, below = its mirror image (the face and
            // a strip of the unlit bottom face, seen from below in the mirror). Median of interior pixels.
            const int horizon = H / 2;
            std::vector<double> lum[2];
            for (int y = 1; y + 1 < H && !shot.rgba.empty(); ++y)
                for (int x = 2; x < W - 2; ++x) {
                    bool inner = true;
                    for (int k = 0; inner && k < 5; ++k) {
                        const uint8_t* o = px(shot, x + (k == 1) - (k == 2), y + (k == 3) - (k == 4));
                        inner = int(o[0]) - int(o[1]) > 40;
                    }
                    if (inner) lum[y < horizon ? 0 : 1].push_back(luminance(px(shot, x, y)));
                }
            double med[2] = {0, 0};
            for (int k = 0; k < 2; ++k)
                if (!lum[k].empty()) {
                    std::nth_element(lum[k].begin(), lum[k].begin() + lum[k].size() / 2, lum[k].end());
                    med[k] = lum[k][lum[k].size() / 2];
                }
            reflMedian[mirrored] = med[1];
            const double ratio = med[0] > 0 && med[1] > 0 ? med[1] / med[0] : 0;
            std::printf("  sun energy (%s): face %zu px median %.4f, reflection %zu px median %.4f, ratio %.3f\n",
                        mirrored ? "mirrored transform" : "plain transform", lum[0].size(), med[0], lum[1].size(), med[1], ratio);
            CHECK(lum[0].size() > 60 && lum[1].size() > 100);
            // The raster pass draws a mirrored transform's box inside out (known raster limit, outside RT), so the
            // mirrored case is checked against the plain transform's reflection instead of its own raster face.
            if (!mirrored) CHECK(ratio > 0.90 && ratio < 1.10);
            d.waitIdle();
            post.shutdown();
            r.shutdown();
        }
        const double mirrorRatio = reflMedian[0] > 0 ? reflMedian[1] / reflMedian[0] : 0;
        std::printf("  sun energy: mirrored / plain reflection %.3f\n", mirrorRatio);
        CHECK(mirrorRatio > 0.97 && mirrorRatio < 1.03);
        releaseModel(d, *box);
    }

    // ================================================================ F) governor GPU time without a host feed
    {
        // The device's whole-frame timer through the router (what renderbench and Prisma use).
        auto& router = d.gpuTimingRouter();
        const auto sub = router.subscribe();
        CHECK(sub != 0);
        bool requested = false;
        std::vector<gfx::GpuTimingRouter::Sample> samples;
        for (int f = 0; f < 6; ++f) {
            d.beginFrame(W, H);
            if (f == 0) requested = router.request(d, sub, 777);
            d.endFrame();
            router.poll(d);
            for (const auto& t : router.take(sub)) samples.push_back(t);
        }
        d.waitIdle();
        router.poll(d);
        for (const auto& t : router.take(sub)) samples.push_back(t);
        router.unsubscribe(sub);
        std::printf("  frame timer: requested %d, samples %zu, first %.4f ms valid %d\n", int(requested), samples.size(),
                    samples.empty() ? 0.0 : samples[0].milliseconds, samples.empty() ? 0 : int(samples[0].valid));
        CHECK(requested && samples.size() == 1 && samples[0].tag == 777 && samples[0].valid && samples[0].milliseconds > 0);

        Renderer3D r;
        CHECK(r.init(d));
        setupRenderer(r);
        Prisma post;
        CHECK(post.init(d));
        post.setQuality(PrismaQuality::High);
        post.setSettings(settingsFrom(R"([{"type":"rayTracedReflections","mode":"full","resolutionScale":0.5}])"));   // adaptive by default
        Camera cam;
        cam.target = {0, 0, 0}; cam.distance = 3; cam.pitch = 0.6f; cam.yaw = 0;
        cam.minDistance = 0.1f; cam.zNear = 0.1f; cam.zFar = 200;
        const Shot shot = renderFrames(d, r, post, cam, 8, [&]() {
            ModelDraw f; f.model = floor.get(); f.persistentId = 61; r.drawModel(f);
        });
        std::printf("  governor: gpu %.4f ms timer '%s' level %d tier '%s'\n", shot.stats.rtGovernorGpuMs,
                    shot.stats.rtGovernorTimer.c_str(), shot.stats.rtGovernorLevel, shot.stats.rtTier.c_str());
        CHECK(shot.stats.rtReflections && shot.stats.rtGovernorGpuMs > 0 && shot.stats.rtGovernorTimer == "frame");
        d.waitIdle();
        post.shutdown();
        r.shutdown();
    }

    // ================================================================ G) hybrid seam: SSR -> RT along the reflection
    {
        Material teal;
        teal.baseColor = {0.1f, 0.7f, 0.65f, 1};
        teal.metallic = 0.0f; teal.roughness = 0.8f;
        auto pillar = makeBox({0.9f, 1.2f, 0.4f}, teal, "rt-seam-pillar");
        CHECK(uploadModel(d, *pillar));
        Camera cam;
        cam.target = {0, 0.4f, -4}; cam.distance = 4.5f; cam.pitch = 0.18f; cam.yaw = 0;
        cam.minDistance = 0.1f; cam.zNear = 0.1f; cam.zFar = 200; cam.fovY = 1.25f;
        const auto run = [&](const std::string& effects, Shot& shot) {
            Renderer3D r;
            CHECK(r.init(d));
            setupRenderer(r);
            r.lighting.sunDir = normalize(float3{0.4f, 1.0f, 0.3f});
            r.lighting.skyColor = {0.3f, 0.3f, 0.32f};
            r.lighting.groundColor = {0.3f, 0.3f, 0.3f};
            Prisma post;
            CHECK(post.init(d));
            post.setQuality(PrismaQuality::High);
            post.setSettings(settingsFrom(effects));
            shot = renderFrames(d, r, post, cam, 4, [&]() {
                ModelDraw f; f.model = floor.get(); f.persistentId = 71; r.drawModel(f);
                ModelDraw b; b.model = pillar.get(); b.world = mat4::translate({0, 1.35f, -4}); b.persistentId = 72; r.drawModel(b);
            });
            d.waitIdle();
            post.shutdown();
            r.shutdown();
        };
        // Short SSR rays: the upper part of the mirrored pillar (short rays) is SSR, the lower part RT.
        const std::string ssr = R"({"type":"screenSpaceReflections","intensity":1,"maxDistance":2.2,"fresnel":0,"surfaceGBuffer":1})";
        const std::string rt = R"("resolutionScale":1,"temporal":false,"denoise":false,"adaptive":false})";
        Shot ssrOnly, hybrid, full;
        run("[" + ssr + "]", ssrOnly);
        run("[" + ssr + R"(,{"type":"rayTracedReflections","mode":"hybrid",)" + rt + "]", hybrid);
        run(R"([{"type":"rayTracedReflections","mode":"full",)" + rt + "]", full);
        CHECK(hybrid.stats.rtReflections && hybrid.stats.rtHybrid && full.stats.rtReflections && !full.stats.rtHybrid);
        dumpShot(ssrOnly, "seam-ssr"); dumpShot(hybrid, "seam-hybrid"); dumpShot(full, "seam-full");
        // Reflected pillar rows: below the pillar's base (its lowest box-coloured row in the upper half).
        const auto teal3 = [](const uint8_t* q) { return int(q[1]) - int(q[0]) > 40 && int(q[2]) - int(q[0]) > 30; };
        const auto rowMean = [&](const Shot& sh, int y, int& count) {
            double sum = 0; count = 0;
            for (int x = 2; x < W - 2; ++x) {
                const uint8_t* q = px(sh, x, y);
                if (!teal3(q) || !teal3(px(sh, x - 2, y)) || !teal3(px(sh, x + 2, y))) continue;
                sum += luminance(q); ++count;
            }
            return count ? sum / count : 0.0;
        };
        // The pillar's unlit bottom face (seen from below in the mirror) separates it from its reflection; the first
        // reflected rows after it are the contact region, where SSR is unreliable by nature (2x2 footprint across the
        // base, low hit confidence): the window starts 5 rows later.
        int gapRow = -1;
        for (int y = 0, seen = 0; y < H && !full.rgba.empty(); ++y) {
            int c = 0; rowMean(full, y, c);
            if (c) seen = 1; else if (seen) { gapRow = y; break; }
        }
        int start = -1;
        for (int y = std::max(gapRow, 0), bright = 0; y < H && gapRow >= 0; ++y) {
            int c = 0; rowMean(full, y, c);
            if (c >= 3 && ++bright == 6) { start = y; break; }
        }
        std::vector<double> mh, mf;
        int ssrRows = 0;
        for (int y = std::max(start, 0); y < H && start >= 0; ++y) {
            int ch = 0, cf = 0, cs = 0;
            const double h = rowMean(hybrid, y, ch), f = rowMean(full, y, cf);
            rowMean(ssrOnly, y, cs);
            if (ch < 3 || cf < 3) { if (!mh.empty()) break; continue; }
            mh.push_back(h); mf.push_back(f);
            if (cs >= 3) ++ssrRows;
        }
        double mean = 0, jump = 0, diff = 0;
        for (size_t i = 0; i < mh.size(); ++i) {
            mean += mh[i] / double(mh.size());
            if (i) jump = std::max(jump, std::fabs(mh[i] - mh[i - 1]));
            diff = std::max(diff, std::fabs(mh[i] - mf[i]) / std::max(mf[i], 1e-4));
        }
        std::printf("  hybrid seam: %zu reflection rows (%d with an SSR reflection), mean %.4f, max row jump %.4f (%.1f %%), "
                    "max |hybrid - full| %.1f %%\n", mh.size(), ssrRows, mean, jump, mean > 0 ? 100 * jump / mean : 0.0, 100 * diff);
        CHECK(mh.size() >= 8 && ssrRows >= 2 && ssrRows < int(mh.size()));   // both SSR and RT rows in the reflection
        CHECK(mean > 0 && jump <= 0.06 * mean);
        CHECK(diff <= 0.10);
        releaseModel(d, *pillar);
    }

    // ================================================================ H) material zoo under every hit feature
    {
        // CPU: rows of the TLAS without an object record read an empty record, never past the table.
        {
            rt::RtSceneTables t;
            t.instances().reserveRows(5);
            const auto& rec = t.instances().records();
            CHECK(rec.size() == 5 && rec[4].materialIndex == rt::kRtNoSlot && rec[4].mask == 0 && rec[4].vertexAddress == 0);
        }
        auto zooModel = makeBox({0.3f, 0.3f, 0.3f}, Material{}, "rt-zoo-box");
        const auto image = [&](const char* name, uint8_t r, uint8_t g, uint8_t b, uint8_t a, bool linear) {
            Image img;
            img.name = name; img.width = 4; img.height = 4; img.repeat = true; img.nearest = linear;
            for (int i = 0; i < 16; ++i) img.rgba.insert(img.rgba.end(), {uint8_t(r ^ (i * 13)), g, uint8_t(b + i), uint8_t(i % 3 ? a : 40)});
            zooModel->images.push_back(img);
            return int(zooModel->images.size()) - 1;
        };
        const int base = image("zoo-base", 200, 60, 40, 255, false), nrm = image("zoo-normal", 128, 128, 255, 255, true);
        const int orm = image("zoo-orm", 255, 140, 30, 255, true), emi = image("zoo-emissive", 40, 200, 90, 255, false);
        const int mask = image("zoo-mask", 90, 90, 220, 255, false);
        std::vector<Material> zoo;
        { Material m; m.baseTex = base; m.normalTex = nrm; m.mrTex = orm; m.occlusionTex = orm; zoo.push_back(m); }
        { Material m; m.baseTex = base; m.emissiveTex = emi; m.emissive = {1, 1, 1}; m.emissiveStrength = 2; zoo.push_back(m); }
        { Material m; m.baseTex = mask; m.alpha = AlphaMode::Mask; m.alphaCutoff = 0.5f; m.doubleSided = true; zoo.push_back(m); }
        { Material m; m.baseColor = {0.3f, 0.6f, 1.0f, 0.35f}; m.alpha = AlphaMode::Blend; m.roughness = 0.05f; zoo.push_back(m); }
        { Material m; m.baseColor = {1, 0.9f, 0.2f, 1}; m.shading = ShadingModel::Unlit; zoo.push_back(m); }
        { Material m; m.vertexColors = true; m.metallic = 1; m.roughness = 0.2f; zoo.push_back(m); }
        for (const auto& name : subsurfacePresetNames()) {
            Material m; m.baseColor = {0.8f, 0.5f, 0.4f, 1};
            if (subsurfacePreset(name, m.subsurface)) zoo.push_back(m);
            if (zoo.size() >= 12) break;
        }
        zooModel->materials = {zoo[0]};   // one material: each instance replaces it with a one-entry override
        zooModel->finalize();
        CHECK(uploadModel(d, *zooModel));
        std::vector<std::vector<Material>> overrides;
        for (size_t i = 0; i < zoo.size(); ++i) overrides.push_back({zoo[i]});
        Renderer3D r;
        CHECK(r.init(d));
        setupRenderer(r);
        r.lighting.sunDir = normalize(float3{0.4f, 1.0f, 0.3f});
        Prisma post;
        CHECK(post.init(d));
        post.setQuality(PrismaQuality::High);
        post.setSettings(settingsFrom(R"([{"type":"rayTracedReflections","mode":"full","resolutionScale":1,"glass":true,"hitAo":true,"shadowRays":true,"bounces":2,"adaptive":false}])"));
        Camera cam;
        cam.target = {0, 0.3f, -3}; cam.distance = 4; cam.pitch = 0.45f; cam.yaw = 0;
        cam.minDistance = 0.1f; cam.zNear = 0.1f; cam.zFar = 200; cam.fovY = 1.1f;
        const Shot shot = renderFrames(d, r, post, cam, 4, [&]() {
            ModelDraw f; f.model = floor.get(); f.persistentId = 81; r.drawModel(f);
            for (size_t i = 0; i < overrides.size(); ++i) {
                ModelDraw b; b.model = zooModel.get(); b.materials = &overrides[i];
                const float x = (float(i % 6) - 2.5f) * 0.8f, z = -2.4f - float(i / 6) * 0.9f;
                b.world = mat4::translate({x, 0.35f, z}) * (i % 4 == 3 ? mat4::scale({-1, 1, 1}) : mat4{});
                b.persistentId = 90 + i;
                r.drawModel(b);
            }
        });
        dumpShot(shot, "material-zoo");
        int lit = 0;
        for (size_t i = 0; i + 3 < shot.rgba.size(); i += 4) lit += shot.rgba[i] + shot.rgba[i + 1] + shot.rgba[i + 2] > 30;
        std::printf("  material zoo: %zu materials, rt %d instances %u reason '%s', healthy %d, lit pixels %d\n", zoo.size(),
                    int(shot.stats.rtReflections), shot.stats.rtInstances, shot.stats.rtReason.c_str(), int(d.gpuHealthy()), lit);
        CHECK(zoo.size() >= 10 && shot.stats.rtReflections && shot.stats.rtReason.empty() && d.gpuHealthy());
        CHECK(shot.stats.rtInstances == 1 + zoo.size() && lit > W * H / 2);
        d.waitIdle();
        post.shutdown();
        r.shutdown();
        releaseModel(d, *zooModel);
    }

    // ================================================================ I) TLAS holds what the raster draws
    {
        Material shown; shown.baseColor = {0.8f, 0.2f, 0.2f, 1};
        Material hidden = shown; hidden.alpha = AlphaMode::Blend; hidden.transparent = true; hidden.baseColor.w = 0;
        auto visibleBox = makeBox({0.3f, 0.3f, 0.3f}, shown, "rt-tlas-visible");
        auto hiddenBox = makeBox({0.3f, 0.3f, 0.3f}, hidden, "rt-tlas-hidden-material");
        CHECK(uploadModel(d, *visibleBox) && uploadModel(d, *hiddenBox));
        // A short override list is ignored by the raster (needs >= the model's material count): the RT copy must
        // keep the model's visible material too, i.e. a hidden override does not hide it from the TLAS.
        auto twoMat = makeBox({0.3f, 0.3f, 0.3f}, shown, "rt-tlas-two-materials");
        twoMat->materials.push_back(shown);
        twoMat->finalize();
        CHECK(uploadModel(d, *twoMat));
        const std::vector<Material> shortOverride{hidden};
        Renderer3D r;
        CHECK(r.init(d));
        setupRenderer(r);
        Prisma post;
        CHECK(post.init(d));
        post.setQuality(PrismaQuality::High);
        post.setSettings(settingsFrom(R"([{"type":"rayTracedReflections","mode":"full","glass":true,"adaptive":false}])"));
        Camera cam;
        cam.target = {0, 0.3f, -3}; cam.distance = 4; cam.pitch = 0.45f; cam.yaw = 0;
        cam.minDistance = 0.1f; cam.zNear = 0.1f; cam.zFar = 200;
        const Shot shot = renderFrames(d, r, post, cam, 3, [&]() {
            ModelDraw f; f.model = floor.get(); f.persistentId = 101; r.drawModel(f);
            ModelDraw a; a.model = visibleBox.get(); a.world = mat4::translate({-1, 0.3f, -3}); a.persistentId = 102; r.drawModel(a);
            ModelDraw faded; faded.model = visibleBox.get(); faded.world = mat4::translate({0, 0.3f, -3});
            faded.tint = {1, 1, 1, 0}; faded.persistentId = 103; r.drawModel(faded);
            ModelDraw h; h.model = hiddenBox.get(); h.world = mat4::translate({1, 0.3f, -3}); h.persistentId = 104; r.drawModel(h);
            ModelDraw o; o.model = twoMat.get(); o.materials = &shortOverride; o.world = mat4::translate({0, 0.3f, -4});
            o.persistentId = 105; r.drawModel(o);
        });
        std::printf("  TLAS = raster: %u instances (floor, visible box, override box; faded and hidden-material boxes out)\n",
                    shot.stats.rtInstances);
        CHECK(shot.stats.rtReflections && shot.stats.rtInstances == 3);
        d.waitIdle();
        post.shutdown();
        r.shutdown();
        releaseModel(d, *visibleBox); releaseModel(d, *hiddenBox); releaseModel(d, *twoMat);
    }

    d.waitIdle();
    releaseModel(d, *floor);

    // ================================================================ D) device without ray tracing
    {
#ifdef _WIN32
        _putenv_s("AIVERSE_VK_RAYTRACING", "0");
#else
        setenv("AIVERSE_VK_RAYTRACING", "0", 1);
#endif
        auto plainDev = gfx::createVulkanDevice(gfx::VulkanWindow{}, &err);
#ifdef _WIN32
        _putenv_s("AIVERSE_VK_RAYTRACING", "");   // an empty value removes it on Windows
#else
        unsetenv("AIVERSE_VK_RAYTRACING");
#endif
        CHECK(plainDev && !plainDev->info().rayTracing);
        if (plainDev) {
            gfx::Device& p = *plainDev;
            auto plainFloor = makeQuad({1, 0, 0}, {0, 0, -1}, {0, 1, 0}, 20.0f, floorMat, "rt-mirror-floor-plain");
            Material grey; grey.baseColor = {0.5f, 0.5f, 0.5f, 1}; grey.roughness = 0.6f;
            auto box = makeSphere(0.5f, grey);
            CHECK(uploadModel(p, *plainFloor) && uploadModel(p, *box));
            Camera cam;
            cam.target = {0, 0.5f, -3}; cam.distance = 3; cam.pitch = 0.4f; cam.yaw = 0;
            cam.minDistance = 0.1f; cam.zNear = 0.1f; cam.zFar = 200;
            auto run = [&](const std::string& effects, PrismaStats* stats, std::string* report) {
                Renderer3D r;
                CHECK(r.init(p));
                setupRenderer(r);
                Prisma post;
                CHECK(post.init(p));
                post.setQuality(PrismaQuality::High);
                post.setSettings(settingsFrom(effects));
                CHECK(!post.wantsRayTracedReflections());
                const Shot s = renderFrames(p, r, post, cam, 3, [&]() {
                    ModelDraw f; f.model = plainFloor.get(); f.persistentId = 41; r.drawModel(f);
                    ModelDraw b; b.model = box.get(); b.world = mat4::translate({0, 0.6f, -3}); b.persistentId = 42; r.drawModel(b);
                });
                if (stats) *stats = s.stats;
                if (report)
                    for (uint64_t id : post.effectReportViewIds())
                        if (const auto* rep = post.effectReport(id))
                            for (const auto& e : rep->effects)
                                if (e.type == PrismaType::RayTracedReflections) *report = e.reason;
                CHECK(!r.rayTracingSceneEnabled() && !r.surfaceGBufferStatus().requested);
                p.waitIdle();
                post.shutdown();
                r.shutdown();
                return s.rgba;
            };
            PrismaStats st;
            std::string reason;
            // surfaceGBuffer 0: the SSR default (1) requests the surface G-buffer on any device; this checks RT alone.
            const auto without = run(R"([{"type":"screenSpaceReflections","intensity":0.8,"surfaceGBuffer":0}])", nullptr, nullptr);
            const auto with = run(R"([{"type":"screenSpaceReflections","intensity":0.8,"surfaceGBuffer":0},{"type":"rayTracedReflections","mode":"full"}])", &st, &reason);
            std::printf("  no-RT device: rt %d reason '%s' report '%s', frames %zu / %zu bytes\n", int(st.rtReflections),
                        st.rtReason.c_str(), reason.c_str(), without.size(), with.size());
            CHECK(!st.rtReflections && st.rtReason == "device has no ray tracing" && reason == st.rtReason);
            CHECK(!without.empty() && without == with);
            releaseModel(p, *plainFloor);
            releaseModel(p, *box);
        }
    }
    std::printf("rt_reflections_vulkan: %d checks, %d failures\n", g_checks, g_errors);
    return g_errors ? 1 : 0;
}

#ifdef __ANDROID__
int main(int argc, char** argv) { return aiverseMain(argc, argv); }
#endif
