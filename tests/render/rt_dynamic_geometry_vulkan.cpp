// RT dynamic geometry on a real Vulkan device (lavapipe ray query; exit 77 = SKIP):
//   A. skinning: a skinned quad (2 joints) moves its pose; a ray hits the NEW pose (t changes) with
//      the BLAS refit in place (no rebuild every frame); the record points at the pose buffer whose
//      positions / normals are the skinned ones (hit shading matches the pose);
//   B. morph targets: the same through a morph delta;
//   C. refit budget: N skinned objects, at most K refits per frame (the rest deferred), rebuild after M;
//   D. RtDeform copy mode (compute vertex streams, VIVID) reproduces the source stream;
//   E. tree: trunk opaque (bit0) hit, leaves alpha-tested (bit2, non-opaque BLAS), copies share BLAS;
//      grass (kDrawRtFoliage) stays out unless setRayTracingFoliage(true);
//   F. custom renderer provider: called once per scene while RT is on, its mesh-layout source
//      (36-byte stride) is traced; nothing is called while RT is off;
//   G. PRISMA rayTracedReflections: a mirror reflects a skinned object BEHIND the camera; changing the
//      pose changes the reflection (RT off: never visible). Captures written when a directory is given.
#include "engine/gfx/vulkan/Vulkan.h"
#include "engine/render/Renderer3D.h"
#include "engine/data/Json.h"
#include "engine/render/Animation.h"
#include "engine/render/Prisma.h"
#include "engine/render/PrismaData.h"
#include "engine/render/RtDeform.h"
#include "engine/render/RtScene.h"

#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

using namespace nemi;
using namespace nemi::render;

namespace {
int g_errors = 0, g_checks = 0;
#define CHECK(c) do { ++g_checks; if (!(c)) { ++g_errors; std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
constexpr int W = 64, H = 64;

// Ray query probe: committed hit t, custom index and the instance mask class of the hit.
const char* kQueryKernel = R"(
layout(set = 0, binding = 12, std430) buffer Out { uvec4 r[]; } result;
layout(set = 0, binding = 16, std140) uniform U { vec4 origin[8]; vec4 dir[8]; uvec4 mask[8]; } u;
layout(set = 0, binding = 17) uniform accelerationStructureEXT scene;
void main() {
    uint i = gl_GlobalInvocationID.x;
    if (i >= 8u) return;
    rayQueryEXT q;
    rayQueryInitializeEXT(q, scene, gl_RayFlagsNoneEXT, u.mask[i].x, u.origin[i].xyz, 0.0, u.dir[i].xyz, 1000.0);
    uint candidates = 0u;
    while (rayQueryProceedEXT(q)) { ++candidates; rayQueryConfirmIntersectionEXT(q); }
    if (rayQueryGetIntersectionTypeEXT(q, true) == gl_RayQueryCommittedIntersectionNoneEXT) { result.r[i] = uvec4(0u, 0u, 0u, candidates); return; }
    result.r[i] = uvec4(1u, floatBitsToUint(rayQueryGetIntersectionTEXT(q, true)),
                        uint(rayQueryGetIntersectionInstanceCustomIndexEXT(q, true)), candidates);
}
)";
struct Hit { bool hit; float t; uint32_t custom; uint32_t candidates; };
struct Ray { float o[3], d[3]; uint32_t mask = 0xFF; };

std::vector<Hit> trace(gfx::Device& d, gfx::ComputeHandle kernel, gfx::BufferHandle out,
                       gfx::AccelerationStructureHandle tlas, const std::vector<Ray>& rays) {
    struct { float origin[8][4]; float dir[8][4]; uint32_t mask[8][4]; } u{};
    for (size_t i = 0; i < rays.size(); ++i) {
        for (int k = 0; k < 3; ++k) { u.origin[i][k] = rays[i].o[k]; u.dir[i][k] = rays[i].d[k]; }
        u.mask[i][0] = rays[i].mask;
    }
    std::vector<Hit> hits(rays.size());
    if (!tlas.valid()) { CHECK(false); return hits; }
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
    for (size_t i = 0; i < rays.size(); ++i) {
        hits[i].hit = raw[i * 4] == 1;
        std::memcpy(&hits[i].t, &raw[i * 4 + 1], 4);
        hits[i].custom = raw[i * 4 + 2];
        hits[i].candidates = raw[i * 4 + 3];
    }
    return hits;
}

ModelVertex vertex(float3 p, float3 n, uint8_t j0 = 0, uint8_t j1 = 0, uint8_t w0 = 255, uint8_t w1 = 0) {
    ModelVertex v;
    v.pos = p; v.nrm = n; v.uv = {p.x * 0.5f + 0.5f, p.y * 0.5f + 0.5f};
    v.joints[0] = j0; v.joints[1] = j1; v.weights[0] = w0; v.weights[1] = w1;
    return v;
}

// 2 x 2 quad in the XY plane (normal +z). Skinned: two joints (nodes 1 and 2), left half bound to
// joint 0, right half to joint 1 -> moving joint 1 moves the right edge. Morph: one target pushing
// the quad +dz.
std::unique_ptr<Model> makeQuad(bool skinned, float morphDz = 0.0f) {
    auto m = std::make_unique<Model>();
    m->path = skinned ? "rt-skinned-quad" : morphDz != 0.0f ? "rt-morph-quad" : "rt-quad";
    m->batching.autoLod = false;
    m->vertices = {vertex({-1, -1, 0}, {0, 0, 1}, 0, 0, 255), vertex({1, -1, 0}, {0, 0, 1}, 1, 0, 255),
                   vertex({1, 1, 0}, {0, 0, 1}, 1, 0, 255), vertex({-1, 1, 0}, {0, 0, 1}, 0, 0, 255)};
    m->indices = {0, 1, 2, 0, 2, 3};
    Primitive prim;
    prim.indexCount = 6; prim.vertexCount = 4; prim.material = 0;
    prim.boundsMin = {-1, -1, 0}; prim.boundsMax = {1, 1, 0.01f};
    if (skinned) prim.jointPalette = {0, 1};
    if (morphDz != 0.0f) {
        prim.morphTargets = 1;
        for (int v = 0; v < 4; ++v) { const float delta[6] = {0, 0, morphDz, 0, 0, 0}; prim.morphDeltas.insert(prim.morphDeltas.end(), delta, delta + 6); }
    }
    MeshDef mesh; mesh.name = "quad"; mesh.primitives.push_back(prim);
    mesh.boundsMin = prim.boundsMin; mesh.boundsMax = prim.boundsMax;
    m->meshes.push_back(std::move(mesh));
    Node root; root.name = "quad"; root.mesh = 0;
    if (skinned) root.skin = 0;
    m->nodes.push_back(root);
    if (skinned) {
        Node j0; j0.name = "joint0"; m->nodes.push_back(j0);
        Node j1; j1.name = "joint1"; m->nodes.push_back(j1);
        Skin skin; skin.joints = {1, 2}; skin.inverseBind = {mat4{}, mat4{}};
        m->skins.push_back(skin);
    }
    Material mat; mat.doubleSided = true;
    m->materials.push_back(mat);
    m->finalize();
    return m;
}

// Tree: trunk box-ish quad (opaque bark) + leaf quad (alpha-tested, cutoff 0.5) above it.
std::unique_ptr<Model> makeTree() {
    auto m = std::make_unique<Model>();
    m->path = "rt-tree";
    m->batching.autoLod = false;
    // trunk: vertical quad x in [-0.2, 0.2], y in [0, 2], z = 0
    m->vertices = {vertex({-0.2f, 0, 0}, {0, 0, 1}), vertex({0.2f, 0, 0}, {0, 0, 1}),
                   vertex({0.2f, 2, 0}, {0, 0, 1}), vertex({-0.2f, 2, 0}, {0, 0, 1}),
                   // leaves: vertical quad x in [-1, 1], y in [2, 3.5], z = 0
                   vertex({-1, 2, 0}, {0, 0, 1}), vertex({1, 2, 0}, {0, 0, 1}),
                   vertex({1, 3.5f, 0}, {0, 0, 1}), vertex({-1, 3.5f, 0}, {0, 0, 1})};
    m->indices = {0, 1, 2, 0, 2, 3, 4, 5, 6, 4, 6, 7};
    Primitive trunk; trunk.firstIndex = 0; trunk.indexCount = 6; trunk.firstVertex = 0; trunk.vertexCount = 4; trunk.material = 0;
    trunk.boundsMin = {-0.2f, 0, 0}; trunk.boundsMax = {0.2f, 2, 0.01f};
    Primitive leaves; leaves.firstIndex = 6; leaves.indexCount = 6; leaves.firstVertex = 4; leaves.vertexCount = 4; leaves.material = 1;
    leaves.boundsMin = {-1, 2, 0}; leaves.boundsMax = {1, 3.5f, 0.01f};
    MeshDef mesh; mesh.name = "tree"; mesh.primitives = {trunk, leaves};
    mesh.boundsMin = {-1, 0, 0}; mesh.boundsMax = {1, 3.5f, 0.01f};
    m->meshes.push_back(std::move(mesh));
    Node node; node.name = "tree"; node.mesh = 0;
    m->nodes.push_back(node);
    Material bark; bark.baseColor = {0.4f, 0.25f, 0.1f, 1}; bark.doubleSided = true;
    Material leaf; leaf.baseColor = {0.2f, 0.6f, 0.2f, 1}; leaf.alpha = AlphaMode::Mask; leaf.alphaCutoff = 0.5f; leaf.doubleSided = true;
    m->materials = {bark, leaf};
    m->finalize();
    return m;
}

const RtInstanceRecord* recordOf(const RtScene& scene, const void* owner, size_t nth = 0) {
    for (const auto& r : scene.instances()) if (r.owner == owner && nth-- == 0) return &r;
    return nullptr;
}

std::vector<ModelVertex> readPose(gfx::Device& d, gfx::BufferHandle b, size_t count) {
    std::vector<ModelVertex> v(count);
    CHECK(d.readBuffer(b, v.data(), count * sizeof(ModelVertex)));
    return v;
}
} // namespace

void writePpm(const std::string& path, const std::vector<uint8_t>& rgba, int w, int h) {
    std::ofstream f(path, std::ios::binary);
    f << "P6\n" << w << " " << h << "\n255\n";
    for (int i = 0; i < w * h; ++i) f.write(reinterpret_cast<const char*>(&rgba[size_t(i) * 4]), 3);
}

int nemiMain(int argc, char** argv) {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    std::string err;
    auto dev = gfx::createVulkanDevice(gfx::VulkanWindow{}, &err);
    if (!dev) { std::printf("rt_dynamic_geometry_vulkan: SKIPPED (no Vulkan: %s)\n", err.c_str()); return 77; }
    gfx::Device& d = *dev;
    if (!d.info().rayTracing || !d.supportsCompute()) { std::printf("rt_dynamic_geometry_vulkan: SKIPPED (no ray query)\n"); return 77; }
    std::printf("%s\n", d.info().name.c_str());
    gfx::ComputeDesc cd; cd.glsl = kQueryKernel; cd.vulkanLayout = gfx::VulkanComputeLayout::TextureResourcesRayQuery;
    const gfx::ComputeHandle kernel = d.createCompute(cd);
    gfx::BufferDesc ob; ob.type = gfx::BufferType::Storage; ob.size = 8 * 16;
    const gfx::BufferHandle out = d.createBuffer(ob);
    CHECK(kernel.valid() && out.valid());

    Camera cam;   // eye at (0, 0, 10) looking down -z
    cam.target = {0, 0, 0}; cam.distance = 10; cam.pitch = 0; cam.yaw = 0;
    cam.minDistance = 0.1f; cam.zNear = 0.1f; cam.zFar = 200; cam.fovY = 1.0f;

    // ---------------- A. skinning ----------------
    {
        Renderer3D r;
        CHECK(r.init(d));
        CHECK(r.setRayTracingScene(true));
        auto quad = makeQuad(true);
        CHECK(uploadModel(d, *quad));
        std::vector<mat4> pose = quad->bindWorld;
        const auto frame = [&](float jointDz) {
            pose[2] = mat4::translate({0, 0, jointDz});   // joint 1: right edge moves along z
            d.beginFrame(W, H);
            r.beginScene(cam, W, H);
            ModelDraw md; md.model = quad.get(); md.persistentId = 7; md.nodeWorld = &pose;
            md.world = mat4::translate({0, 0, -5});
            r.drawModel(md);
            r.render(gfx::PassDesc{});
            d.endPass();
            d.endFrame();
        };
        // Ray along -z at x = 0.9 (right half, joint 1) from z = 10: bind pose plane at z = -5 -> t = 15.
        const std::vector<Ray> rays = {{{0.9f, 0, 10}, {0, 0, -1}}, {{-0.9f, 0, 10}, {0, 0, -1}}};
        frame(0.0f);
        const RtScene* scene = r.rayTracingScene();
        CHECK(scene && scene->topLevel().valid());
        if (!scene || !scene->topLevel().valid()) { std::printf("A: no TLAS: %s\n", d.lastError().c_str()); return 1; }
        const auto st0 = scene->stats();
        std::printf("A frame 1: instances %u deforming %u skippedDeformable %u skippedPose %u blasBuilds %llu\n", st0.instances,
                    st0.deformingInstances, st0.skippedDeformable, st0.skippedPose, (unsigned long long)st0.blasBuilds);
        CHECK(st0.instances == 1 && st0.deformingInstances == 1 && st0.skippedDeformable == 0);
        auto h = trace(d, kernel, out, scene->topLevel(), rays);
        std::printf("A bind: t right %.4f left %.4f\n", double(h[0].t), double(h[1].t));
        CHECK(h[0].hit && std::fabs(h[0].t - 15.0f) < 1e-3f && h[1].hit && std::fabs(h[1].t - 15.0f) < 1e-3f);
        const uint64_t builds = scene->stats().blasBuilds;
        // Pose: joint 1 forward by +2 -> right vertices at z = -3 -> t at x = 0.9: 15 - 2 * 0.95 = 13.1.
        float lastT = h[0].t;
        int changed = 0;
        for (int f = 1; f <= 5; ++f) {
            frame(0.4f * float(f));
            h = trace(d, kernel, out, scene->topLevel(), rays);
            const float expected = 15.0f - 0.4f * float(f) * 0.95f;
            if (std::fabs(h[0].t - expected) < 2e-3f && h[0].t != lastT) ++changed;
            lastT = h[0].t;
            std::printf("A pose %d: t right %.4f (expected %.4f) left %.4f, refits %u, builds %llu, TLAS refits %llu\n", f,
                        double(h[0].t), double(expected), double(h[1].t), scene->stats().blasRefitsThisFrame,
                        (unsigned long long)scene->stats().blasBuilds, (unsigned long long)scene->stats().tlasRefits);
        }
        CHECK(changed == 5);
        CHECK(scene->stats().blasBuilds == builds);    // refit in place, never rebuilt per frame
        CHECK(scene->stats().blasRefits >= 5);
        // Left ray: triangle (0, 2, 3), vertex 2 (joint 1) weight 0.05 -> barely moved.
        CHECK(std::fabs(h[1].t - (15.0f - 0.05f * 2.0f)) < 2e-3f);
        // Unchanged pose: no refit, TLAS untouched.
        const uint64_t refits = scene->stats().blasRefits;
        frame(2.0f);
        CHECK(scene->stats().blasRefits == refits && scene->stats().blasRefitsThisFrame == 0);
        // The record points at the pose buffer (not the bind pose), whose vertices are the pose.
        const RtInstanceRecord* rec = recordOf(*scene, quad.get());
        CHECK(rec && rec->deforming && rec->geometry.vertexBuffer.valid() && rec->geometry.vertexBuffer != quad->vb);
        if (rec) {
            const auto v = readPose(d, rec->geometry.vertexBuffer, 4);
            std::printf("A pose buffer: v1 (%.2f %.2f %.2f) n (%.2f %.2f %.2f) uv (%.2f %.2f)\n", double(v[1].pos.x), double(v[1].pos.y),
                        double(v[1].pos.z), double(v[1].nrm.x), double(v[1].nrm.y), double(v[1].nrm.z), double(v[1].uv.x), double(v[1].uv.y));
            CHECK(std::fabs(v[1].pos.z - 2.0f) < 1e-4f && std::fabs(v[0].pos.z) < 1e-4f);
            CHECK(std::fabs(v[1].nrm.z - 1.0f) < 1e-4f && std::fabs(v[1].uv.x - 1.0f) < 1e-4f);
        }
        // Joint rotation: normals follow the pose (rotate joint 1 by 90 deg about y -> right normal +x).
        pose[2] = mat4::rotateY(1.5707963f);
        d.beginFrame(W, H);
        r.beginScene(cam, W, H);
        { ModelDraw md; md.model = quad.get(); md.persistentId = 7; md.nodeWorld = &pose; md.world = mat4::translate({0, 0, -5}); r.drawModel(md); }
        r.render(gfx::PassDesc{});
        d.endPass(); d.endFrame();
        if (rec) {
            const auto v = readPose(d, scene->instances()[0].geometry.vertexBuffer, 4);
            std::printf("A rotated: n1 (%.2f %.2f %.2f) n0 (%.2f %.2f %.2f)\n", double(v[1].nrm.x), double(v[1].nrm.y), double(v[1].nrm.z),
                        double(v[0].nrm.x), double(v[0].nrm.y), double(v[0].nrm.z));
            CHECK(std::fabs(v[1].nrm.x - 1.0f) < 1e-3f && std::fabs(v[0].nrm.z - 1.0f) < 1e-4f);
        }
        const RtDeform* deform = r.rayTracingDeform();
        CHECK(deform && deform->stats().buffers == 1);
    }

    // ---------------- B. morph targets ----------------
    {
        Renderer3D r;
        CHECK(r.init(d));
        CHECK(r.setRayTracingScene(true));
        auto quad = makeQuad(false, 1.0f);
        CHECK(uploadModel(d, *quad));
        CHECK(quad->morphTex.valid());
        std::vector<NodePose> pose(quad->nodes.size());
        const std::vector<Ray> rays = {{{0, 0, 10}, {0, 0, -1}}};
        float ts[3] = {};
        for (int f = 0; f < 3; ++f) {
            pose[0].w[0] = 0.5f * float(f);   // dz = 0, 0.5, 1
            d.beginFrame(W, H);
            r.beginScene(cam, W, H);
            ModelDraw md; md.model = quad.get(); md.persistentId = 9; md.pose = &pose; md.world = mat4::translate({0, 0, -5});
            r.drawModel(md);
            r.render(gfx::PassDesc{});
            d.endPass(); d.endFrame();
            const RtScene* scene = r.rayTracingScene();
            CHECK(scene && scene->stats().deformingInstances == 1);
            if (!scene || !scene->topLevel().valid()) break;
            ts[f] = trace(d, kernel, out, scene->topLevel(), rays)[0].t;
        }
        std::printf("B morph: t %.4f %.4f %.4f (expected 15, 14.5, 14)\n", double(ts[0]), double(ts[1]), double(ts[2]));
        CHECK(std::fabs(ts[0] - 15.0f) < 1e-3f && std::fabs(ts[1] - 14.5f) < 1e-3f && std::fabs(ts[2] - 14.0f) < 1e-3f);
        CHECK(r.rayTracingScene() && r.rayTracingScene()->stats().blasBuilds == 1);
    }

    // ---------------- C. refit budget ----------------
    {
        Renderer3D r;
        CHECK(r.init(d));
        CHECK(r.setRayTracingScene(true));
        r.setRayTracingRefitBudget(3, 1000.0f, 8, 4);   // 3 refits per frame, all at full rate, rebuild after 4
        auto quad = makeQuad(true);
        CHECK(uploadModel(d, *quad));
        constexpr int N = 8;
        std::vector<mat4> pose = quad->bindWorld;
        const auto frame = [&](float dz) {
            pose[2] = mat4::translate({0, 0, dz});
            d.beginFrame(W, H);
            r.beginScene(cam, W, H);
            for (int i = 0; i < N; ++i) {
                ModelDraw md; md.model = quad.get(); md.persistentId = 100 + uint64_t(i); md.nodeWorld = &pose;
                md.world = mat4::translate({float(i) * 3.0f - 10.0f, 0, -5});
                r.drawModel(md);
            }
            r.render(gfx::PassDesc{});
            d.endPass(); d.endFrame();
        };
        frame(0.0f);
        const RtScene* scene = r.rayTracingScene();
        CHECK(scene && scene->stats().deformingInstances == N);
        uint32_t maxRefits = 0, totalDeferred = 0;
        uint64_t rebuilds = 0;
        for (int f = 1; f <= 12; ++f) {
            frame(0.1f * float(f));
            const auto& st = scene->stats();
            maxRefits = std::max(maxRefits, st.blasRefitsThisFrame + st.deformRebuildsThisFrame);
            totalDeferred += st.refitsDeferred;
            rebuilds = st.deformRebuilds;
            if (f <= 2) std::printf("C frame %d: refits %u rebuilds %u deferred %u\n", f, st.blasRefitsThisFrame, st.deformRebuildsThisFrame, st.refitsDeferred);
        }
        std::printf("C: max refits per frame %u (budget 3), deferred %u, rebuilds after 4 refits %llu, total refits %llu\n",
                    maxRefits, totalDeferred, (unsigned long long)rebuilds, (unsigned long long)scene->stats().blasRefits);
        CHECK(maxRefits == 3 && totalDeferred > 0);
        CHECK(rebuilds > 0);   // after 4 refits an object's BLAS is rebuilt
        // Every object got its turn (longest waiting first): no starvation.
        std::vector<float> ts;
        std::vector<Ray> rays;
        for (int i = 0; i < N && i < 8; ++i) rays.push_back({{float(i) * 3.0f - 10.0f + 0.9f, 0, 10}, {0, 0, -1}});
        const auto hits = trace(d, kernel, out, scene->topLevel(), rays);
        int moved = 0;
        for (const auto& hit : hits) moved += hit.hit && hit.t < 14.5f;
        std::printf("C: objects showing a moved pose %d / %d\n", moved, N);
        CHECK(moved == N);
        // Distance rate: objects far away are refit less often.
        r.setRayTracingRefitBudget(64, 2.0f, 8, 120);
        uint64_t before = scene->stats().blasRefits;
        frame(5.0f);
        const uint64_t firstFrame = scene->stats().blasRefits - before;
        std::printf("C distance rate: refits in one frame with fullRateDistance 2 m: %llu of %d\n", (unsigned long long)firstFrame, N);
        CHECK(firstFrame < uint64_t(N));
    }

    // ---------------- D. RtDeform copy mode (compute vertex streams) ----------------
    {
        auto quad = makeQuad(false);
        const std::vector<ModelVertex> source = quad->vertices;   // uploadModel may release the CPU copy
        CHECK(uploadModel(d, *quad));
        RtDeform deform;
        d.beginFrame(W, H);
        deform.beginFrame();
        RtDeformJob job;
        job.poseKey = 1; job.model = quad.get(); job.source = quad->vb; job.bufferVertices = 4; job.firstVertex = 0; job.vertexCount = 4;
        const uint32_t j = deform.addJob(job);
        const gfx::BufferHandle pose = deform.poseBuffer(d, 1, 4);
        const bool sent = deform.dispatch(d, j);
        if (!sent) std::printf("D refused: %s / %s\n", deform.lastError().c_str(), d.lastError().c_str());
        CHECK(pose.valid() && sent);
        d.endFrame();
        const auto v = readPose(d, pose, 4);
        bool same = true;
        for (size_t i = 0; i < 4; ++i)
            same = same && std::memcmp(&v[i].pos, &source[i].pos, 12) == 0 && v[i].uv.x == source[i].uv.x &&
                   v[i].color == source[i].color && std::memcmp(v[i].joints, source[i].joints, 4) == 0;
        std::printf("D copy: stream reproduced %s, dispatches %u\n", same ? "yes" : "NO", deform.stats().dispatches);
        CHECK(same && deform.stats().dispatches == 1);
        CHECK(deform.stats().bufferBytes == 4 * sizeof(ModelVertex));
        deform.releaseAll(d);
    }

    // ---------------- E. tree + grass ----------------
    {
        Renderer3D r;
        CHECK(r.init(d));
        CHECK(r.setRayTracingScene(true));
        auto tree = makeTree();
        auto grass = makeQuad(false);
        CHECK(uploadModel(d, *tree) && uploadModel(d, *grass));
        const auto frame = [&]() {
            d.beginFrame(W, H);
            r.beginScene(cam, W, H);
            for (int i = 0; i < 3; ++i) {
                ModelDraw md; md.model = tree.get(); md.persistentId = 200 + uint64_t(i); md.flags = kDrawStatic;
                md.world = mat4::translate({float(i) * 4.0f, 0, -5});
                r.drawModel(md);
            }
            ModelDraw g; g.model = grass.get(); g.persistentId = 300; g.flags = kDrawStatic | kDrawRtFoliage;
            g.world = mat4::translate({0, -3, -5});
            r.drawModel(g);
            r.render(gfx::PassDesc{});
            d.endPass(); d.endFrame();
        };
        frame();
        const RtScene* scene = r.rayTracingScene();
        CHECK(scene && scene->topLevel().valid());
        if (scene && scene->topLevel().valid()) {
            uint32_t opaque = 0, alpha = 0, grassInst = 0;
            for (const auto& rec : scene->instances()) {
                if (rec.owner == tree.get() && rec.mask == gfx::kAccelMaskOpaque) ++opaque;
                if (rec.owner == tree.get() && rec.mask == gfx::kAccelMaskAlphaTested && !rec.geometry.opaque) ++alpha;
                if (rec.owner == grass.get()) ++grassInst;
            }
            std::printf("E: trunks opaque %u, leaves alpha-tested %u, grass %u (skippedFoliage %u), BLAS cached %u\n", opaque, alpha,
                        grassInst, scene->stats().skippedFoliage, scene->stats().blasCached);
            CHECK(opaque == 3 && alpha == 3 && grassInst == 0 && scene->stats().skippedFoliage == 1);
            CHECK(scene->stats().blasCached == 2);   // trunk + leaves BLAS shared by every tree copy
            // Trunk: opaque mask ray hits the trunk at t = 15; leaves ray with mask bit2 only sees a
            // candidate (non-opaque geometry: the shader decides), the opaque-only ray passes through.
            const std::vector<Ray> rays = {{{0, 1, 10}, {0, 0, -1}, gfx::kAccelMaskOpaque},
                                           {{0.8f, 3, 10}, {0, 0, -1}, gfx::kAccelMaskAlphaTested},
                                           {{0.8f, 3, 10}, {0, 0, -1}, gfx::kAccelMaskOpaque}};
            const auto h = trace(d, kernel, out, scene->topLevel(), rays);
            std::printf("E: trunk hit %d t %.3f; leaves (bit2) hit %d candidates %u; leaves with opaque mask hit %d\n", int(h[0].hit),
                        double(h[0].t), int(h[1].hit), h[1].candidates, int(h[2].hit));
            CHECK(h[0].hit && std::fabs(h[0].t - 15.0f) < 1e-3f);
            CHECK(h[1].hit && h[1].candidates >= 1);
            CHECK(!h[2].hit);
            r.setRayTracingFoliage(true);
            frame();
            std::printf("E: rtFoliage on: instances %u skippedFoliage %u\n", scene->stats().instances, scene->stats().skippedFoliage);
            CHECK(scene->stats().instances == 7 && scene->stats().skippedFoliage == 0);
        }
    }

    // ---------------- F. custom renderer provider ----------------
    {
        Renderer3D r;
        CHECK(r.init(d));
        // A custom renderer's vertex: MeshVertex prefix + extra data (36 bytes, like terrain chunks).
        struct CustomVertex { float3 pos, nrm; uint32_t rgba; float extra[2]; };
        static_assert(sizeof(CustomVertex) == 36);
        const CustomVertex verts[4] = {{{-2, -2, 0}, {0, 0, 1}, 0xff00ff00u, {0, 0}}, {{2, -2, 0}, {0, 0, 1}, 0xff00ff00u, {0, 0}},
                                       {{2, 2, 0}, {0, 0, 1}, 0xff00ff00u, {0, 0}}, {{-2, 2, 0}, {0, 0, 1}, 0xff00ff00u, {0, 0}}};
        const uint32_t idx[6] = {0, 1, 2, 0, 2, 3};
        gfx::BufferDesc vb; vb.type = gfx::BufferType::Vertex; vb.size = sizeof verts; vb.data = verts;
        gfx::BufferDesc ib; ib.type = gfx::BufferType::Index; ib.size = sizeof idx; ib.data = idx;
        const gfx::BufferHandle vbuf = d.createBuffer(vb), ibuf = d.createBuffer(ib);
        int calls = 0;
        static int materialIdentity = 0;
        r.addRayTracingProvider(42, [&](Renderer3D& renderer) {
            ++calls;
            RtSourceItem s;
            s.owner = &materialIdentity; s.objectId = 4242; s.primitive = 1;
            s.geometry.vertexBuffer = vbuf; s.geometry.vertexStride = 36; s.geometry.vertexCount = 4;
            s.geometry.indexBuffer = ibuf; s.geometry.indexType = gfx::IndexType::UInt32; s.geometry.indexCount = 6;
            s.vertexLayout = uint8_t(RtVertexLayout::Mesh);
            s.material = &materialIdentity; s.meshRoughness = 0.3f;
            const mat4 w = mat4::translate({0, 0, -8});
            std::memcpy(s.world, w.m, sizeof s.world);
            renderer.addRayTracingSource(s);
        });
        const auto frame = [&]() {
            d.beginFrame(W, H);
            r.beginScene(cam, W, H);
            r.render(gfx::PassDesc{});
            d.endPass(); d.endFrame();
        };
        frame();
        CHECK(calls == 0);   // RT off: zero cost
        CHECK(r.setRayTracingScene(true));
        frame();
        const RtScene* scene = r.rayTracingScene();
        std::printf("F: provider calls %d, instances %u\n", calls, scene ? scene->stats().instances : 0);
        CHECK(calls == 1 && scene && scene->stats().instances == 1);
        if (scene && scene->topLevel().valid()) {
            const auto h = trace(d, kernel, out, scene->topLevel(), {{{0, 0, 10}, {0, 0, -1}}});
            CHECK(h[0].hit && std::fabs(h[0].t - 18.0f) < 1e-3f);
            const RtInstanceRecord* rec = recordOf(*scene, &materialIdentity);
            CHECK(rec && rec->geometry.vertexStride == 36 && rec->vertexLayout == uint8_t(RtVertexLayout::Mesh) && rec->meshRoughness == 0.3f);
        }
        r.removeRayTracingProvider(42);
        frame();
        CHECK(calls == 1 && scene->stats().instances == 0);
        d.destroyBuffer(vbuf); d.destroyBuffer(ibuf);
    }

    // ---------------- G. mirror reflects a skinned object behind the camera ----------------
    if (d.textureTableCaps().supported) {
        constexpr int GW = 96, GH = 64;
        auto figure = makeQuad(true);
        figure->materials[0].baseColor = {0.9f, 0.08f, 0.05f, 1};
        figure->materials[0].roughness = 0.6f;
        auto mirror = makeQuad(false);
        mirror->materials[0].baseColor = {1, 1, 1, 1};
        mirror->materials[0].metallic = 1;
        mirror->materials[0].roughness = 0.04f;
        CHECK(uploadModel(d, *figure) && uploadModel(d, *mirror));
        Camera gc;   // eye (0, 1, 4) looking -z at the mirror (z = -4); the figure stands at z = +10 behind
        gc.target = {0, 1, -4}; gc.distance = 8; gc.pitch = 0; gc.yaw = 0;
        gc.minDistance = 0.1f; gc.zNear = 0.1f; gc.zFar = 100; gc.fovY = 1.0f;
        const auto shot = [&](bool rt, float jointUp, std::vector<uint8_t>& image) {
            Renderer3D r;
            CHECK(r.init(d));
            r.setShadowQuality(ShadowQuality::Off);
            r.lighting.fogDensity = 0;
            Prisma post;
            CHECK(post.init(d));
            post.setQuality(PrismaQuality::High);
            std::string fx = R"([{"type":"bloom","threshold":64,"intensity":0.01})";
            if (rt) fx += R"(,{"type":"rayTracedReflections","mode":"full","resolutionScale":1,"temporal":false,"denoise":false})";
            fx += "]";
            PrismaSettings ps = parsePrisma(Json::parse("{\"effects\":" + fx + "}"), Json());
            ps.hdr = HdrMode::On;
            post.setSettings(ps);
            std::vector<mat4> pose = figure->bindWorld;
            pose[2] = mat4::translate({jointUp, 0, 0});   // joint 1 pulls the right edge out: wider figure
            for (int f = 0; f < 5; ++f) {
                auto color = std::make_shared<std::vector<uint8_t>>();
                if (f == 4) d.captureNextFrame([color](int, int, std::vector<uint8_t> px) { *color = std::move(px); });
                d.beginFrame(GW, GH);
                r.beginScene(gc, GW, GH);
                ModelDraw m; m.model = mirror.get(); m.persistentId = 1; m.flags = kDrawStatic;
                m.world = mat4::translate({0, 1, -4}) * mat4::scale({5, 3, 1});
                r.drawModel(m);
                ModelDraw fd; fd.model = figure.get(); fd.persistentId = 2; fd.nodeWorld = &pose;
                fd.world = mat4::translate({0, 1, 10}) * mat4::scale({3, 3, 3});
                r.drawModel(fd);
                r.render(gfx::PassDesc{}, &post);
                r.resolvePrisma();
                d.endPass();
                d.endFrame();
                if (f == 4) { for (int k = 0; k < 4 && color->empty(); ++k) { d.beginFrame(GW, GH); d.endFrame(); } image = *color; }
            }
            if (rt) CHECK(r.rayTracingScene() && r.rayTracingScene()->stats().deformingInstances == 1);
        };
        const auto redPixels = [&](const std::vector<uint8_t>& px) {
            int n = 0;
            for (size_t i = 0; i + 3 < px.size(); i += 4) n += px[i] > 90 && px[i] > 2 * px[i + 1] && px[i] > 2 * px[i + 2];
            return n;
        };
        std::vector<uint8_t> off, bind, lifted;
        shot(false, 0.0f, off);
        shot(true, 0.0f, bind);
        shot(true, 1.0f, lifted);
        const int rOff = redPixels(off), rBind = redPixels(bind), rLifted = redPixels(lifted);
        std::printf("G: red pixels in the image: RT off %d, RT bind pose %d, RT stretched pose %d\n", rOff, rBind, rLifted);
        CHECK(off.size() == size_t(GW * GH * 4) && bind.size() == off.size() && lifted.size() == off.size());
        CHECK(rOff == 0 && rBind > 40 && rLifted > rBind + 20);   // the stretched pose enlarges the reflected figure
        if (argc > 1 && !off.empty() && !bind.empty() && !lifted.empty()) {
            const std::string dir = argv[1];
            writePpm(dir + "/skinned-mirror-rt-off.ppm", off, GW, GH);
            writePpm(dir + "/skinned-mirror-rt-bind.ppm", bind, GW, GH);
            writePpm(dir + "/skinned-mirror-rt-lifted.ppm", lifted, GW, GH);
        }
    }

    d.destroyCompute(kernel);
    d.destroyBuffer(out);
    std::printf("rt_dynamic_geometry_vulkan: %d checks, %d failures\n", g_checks, g_errors);
    return g_errors ? 1 : 0;
}
