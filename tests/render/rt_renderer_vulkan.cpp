// Renderer3D ray tracing selection on a real Vulkan device (lavapipe in CI/dev): objects behind
// the camera and outside the frustum are in the TLAS (frustum-independent rayDistance sphere) and
// a ray shot backwards hits them; objects beyond rayDistance are not; registered objects are
// traced without being drawn; userIds stay stable and the BLAS is reused across frames.
// Exit 77 (registered SKIP) without Vulkan or without VK_KHR_ray_query.
#include "engine/gfx/vulkan/Vulkan.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/RtScene.h"

#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <memory>
#include <vector>

using namespace aiverse;
using namespace aiverse::render;

namespace {
int g_errors = 0, g_checks = 0;
#define CHECK(c) do { ++g_checks; if (!(c)) { ++g_errors; std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
constexpr int W = 64, H = 64;

const char* kQueryKernel = R"(
layout(set = 0, binding = 12, std430) buffer Out { uvec4 r[]; } result;
layout(set = 0, binding = 16, std140) uniform U { vec4 origin[8]; vec4 dir[8]; } u;
layout(set = 0, binding = 17) uniform accelerationStructureEXT scene;
void main() {
    uint i = gl_GlobalInvocationID.x;
    if (i >= 8u) return;
    rayQueryEXT q;
    rayQueryInitializeEXT(q, scene, gl_RayFlagsNoneEXT, 0xFFu, u.origin[i].xyz, 0.0, u.dir[i].xyz, 1000.0);
    while (rayQueryProceedEXT(q)) rayQueryConfirmIntersectionEXT(q);
    if (rayQueryGetIntersectionTypeEXT(q, true) == gl_RayQueryCommittedIntersectionNoneEXT) { result.r[i] = uvec4(0u); return; }
    result.r[i] = uvec4(1u, floatBitsToUint(rayQueryGetIntersectionTEXT(q, true)),
                        uint(rayQueryGetIntersectionInstanceCustomIndexEXT(q, true)), 0u);
}
)";
struct Hit { bool hit; float t; uint32_t custom; };

std::vector<Hit> trace(gfx::Device& d, gfx::ComputeHandle kernel, gfx::BufferHandle out,
                       gfx::AccelerationStructureHandle tlas, const std::vector<std::array<float, 6>>& rays) {
    struct { float origin[8][4]; float dir[8][4]; } u{};
    for (size_t i = 0; i < rays.size(); ++i)
        for (int k = 0; k < 3; ++k) { u.origin[i][k] = rays[i][size_t(k)]; u.dir[i][k] = rays[i][size_t(3 + k)]; }
    d.beginFrame(W, H);
    if (d.beginCompute(kernel)) {
        d.setComputeBuffer(0, out);
        CHECK(d.bindComputeAccel(0, tlas));
        d.setComputeUniforms(&u, sizeof u);
        CHECK(d.dispatchChecked(8, 1));
        d.endCompute();
    } else CHECK(false);
    d.endFrame();
    std::vector<uint32_t> raw(32, 0);
    CHECK(d.readBuffer(out, raw.data(), raw.size() * 4));
    std::vector<Hit> hits(rays.size());
    for (size_t i = 0; i < rays.size(); ++i) {
        hits[i].hit = raw[i * 4] == 1;
        std::memcpy(&hits[i].t, &raw[i * 4 + 1], 4);
        hits[i].custom = raw[i * 4 + 2];
    }
    return hits;
}

// 2 x 2 quad in the XY plane (one primitive), uploaded like any loaded model.
std::unique_ptr<Model> makeQuad() {
    auto m = std::make_unique<Model>();
    const float p[4][2] = {{-1, -1}, {1, -1}, {1, 1}, {-1, 1}};
    for (auto& xy : p) {
        ModelVertex v;
        v.pos = {xy[0], xy[1], 0};
        v.nrm = {0, 0, 1};
        m->vertices.push_back(v);
    }
    m->indices = {0, 1, 2, 0, 2, 3};
    Primitive prim;
    prim.indexCount = 6; prim.vertexCount = 4; prim.material = 0;
    MeshDef mesh; mesh.name = "quad"; mesh.primitives.push_back(prim);
    m->meshes.push_back(std::move(mesh));
    Node node; node.name = "quad"; node.mesh = 0;
    m->nodes.push_back(node);
    Material mat; mat.doubleSided = true;
    m->materials.push_back(mat);
    m->finalize();
    return m;
}

uint32_t customOf(const RtScene& scene, uint64_t objectId) {
    for (const auto& r : scene.instances()) if (r.objectId == objectId) return r.userId;
    return ~0u;
}
} // namespace

int aiverseMain(int, char**) {
    std::string err;
    auto dev = gfx::createVulkanDevice(gfx::VulkanWindow{}, &err);
    if (!dev) { std::printf("rt_renderer_vulkan: SKIPPED (no Vulkan: %s)\n", err.c_str()); return 77; }
    gfx::Device& d = *dev;
    if (!d.info().rayTracing) { std::printf("rt_renderer_vulkan: SKIPPED (no VK_KHR_ray_query)\n"); return 77; }
    std::printf("%s\n", d.info().name.c_str());
    Renderer3D renderer;
    CHECK(renderer.init(d));
    CHECK(renderer.setRayTracingScene(true));
    renderer.setRayTracingDistance(20.0f);
    auto quad = makeQuad();
    CHECK(uploadModel(d, *quad));
    gfx::ComputeDesc cd; cd.glsl = kQueryKernel; cd.vulkanLayout = gfx::VulkanComputeLayout::TextureResourcesRayQuery;
    const gfx::ComputeHandle kernel = d.createCompute(cd);
    gfx::BufferDesc ob; ob.type = gfx::BufferType::Storage; ob.size = 8 * 16;
    const gfx::BufferHandle out = d.createBuffer(ob);
    CHECK(kernel.valid() && out.valid());

    // Camera at the origin looking down -z (eye = target + (0, 0, distance)).
    Camera cam;
    cam.target = {0, 0, -10}; cam.distance = 10; cam.pitch = 0; cam.yaw = 0;
    cam.minDistance = 0.1f; cam.zNear = 0.1f; cam.zFar = 100; cam.fovY = 1.0f;
    const auto frame = [&](bool drawFront, bool drawBehind, bool drawFar) {
        d.beginFrame(W, H);
        renderer.beginScene(cam, W, H);
        ModelDraw md; md.model = quad.get();
        if (drawFront) { md.world = mat4::translate({0, 0, -5}); md.persistentId = 1; renderer.drawModel(md); }
        if (drawBehind) { md.world = mat4::translate({0, 0, 5}); md.persistentId = 2; renderer.drawModel(md); }
        if (drawFar) { md.world = mat4::translate({0, 0, 40}); md.persistentId = 3; renderer.drawModel(md); }
        gfx::PassDesc pass;
        renderer.render(pass);
        d.endPass();
        d.endFrame();
    };
    frame(true, true, true);
    const RtScene* scene = renderer.rayTracingScene();
    CHECK(scene && scene->topLevel().valid());
    if (!scene || !scene->topLevel().valid()) {
        std::printf("rt_renderer_vulkan: no TLAS (%s)\n", d.lastError().c_str());
        return 1;
    }
    const auto& st = scene->stats();
    std::printf("frame 1: sources %u, instances %u, skippedDistance %u, BLAS cached %u, camera model triangles %u\n",
                st.sources, st.instances, st.skippedDistance, st.blasCached, unsigned(renderer.profile().cameraModelTriangles));
    CHECK(st.instances == 2 && st.skippedDistance == 1 && st.blasCached == 1);   // one BLAS for all copies
    CHECK(renderer.profile().cameraModelTriangles == 2);   // the camera rasterized only the front quad
    // objectIds of drawn copies follow the RtScene contract: mix(persistentId, node) then primitive.
    uint32_t frontRow = ~0u, behindRow = ~0u;
    for (const auto& r : scene->instances()) {
        if (r.transform[11] == -5) frontRow = r.userId;
        if (r.transform[11] == 5) behindRow = r.userId;
    }
    CHECK(frontRow != ~0u && behindRow != ~0u && frontRow != behindRow);
    const std::vector<std::array<float, 6>> rays = {{0, 0, 0, 0, 0, 1}, {0, 0, 0, 0, 0, -1}, {30, 0, 0, 0, 0, 1}};
    auto hits = trace(d, kernel, out, scene->topLevel(), rays);
    CHECK(hits[0].hit && std::fabs(hits[0].t - 5) < 1e-3f && hits[0].custom == behindRow);   // backward ray
    CHECK(hits[1].hit && std::fabs(hits[1].t - 5) < 1e-3f && hits[1].custom == frontRow);
    CHECK(!hits[2].hit);
    std::printf("backward ray: hit=%d t=%.3f custom=%u (behind row %u)\n", int(hits[0].hit), hits[0].t, hits[0].custom, behindRow);

    // Frame 2: identical submission: no new BLAS, TLAS untouched, rows unchanged.
    const uint64_t blasBuilds = scene->stats().blasBuilds;
    std::vector<std::pair<uint64_t, uint32_t>> rows1;
    for (const auto& r : scene->instances()) rows1.push_back({r.objectId, r.userId});
    frame(true, true, true);
    CHECK(scene->stats().blasBuilds == blasBuilds && scene->stats().tlasUnchanged >= 1);
    for (const auto& [id, row] : rows1) CHECK(customOf(*scene, id) == row);

    // Frame 3: the front object is no longer drawn; the one behind keeps its row.
    frame(false, true, false);
    CHECK(scene->stats().instances == 1 && scene->instances()[0].userId == behindRow);

    // Registered object (not drawn at all): traced while in range.
    renderer.registerRayTracingModel(77, quad.get(), mat4::translate({3, 0, 3}));
    frame(false, false, false);
    CHECK(scene->stats().instances == 1 && renderer.rayTracingRegisteredObjects() == 1);
    hits = trace(d, kernel, out, scene->topLevel(), {{3, 0, 0, 0, 0, 1}});
    CHECK(hits[0].hit && std::fabs(hits[0].t - 3) < 1e-3f);
    renderer.unregisterRayTracingObject(77);
    frame(false, false, false);
    CHECK(scene->stats().instances == 0 && !scene->topLevel().valid());

    // Whole scene: the far object is traced too.
    renderer.setRayTracingWholeScene(true);
    frame(true, true, true);
    CHECK(scene->stats().instances == 3);

    d.waitIdle();
    renderer.shutdown();
    releaseModel(d, *quad);
    d.destroyCompute(kernel);
    d.destroyBuffer(out);
    std::printf("rt_renderer_vulkan: %d checks, %d failures\n", g_checks, g_errors);
    return g_errors ? 1 : 0;
}

#ifdef __ANDROID__
int main(int argc, char** argv) { return aiverseMain(argc, argv); }
#endif
