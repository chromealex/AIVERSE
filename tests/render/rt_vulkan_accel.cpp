// Real Vulkan ray tracing on an offscreen device (CI/dev: Mesa lavapipe, VK_KHR_ray_query):
// caps, BLAS from vertex/index buffers (dedicated, Dynamic, pooled Storage with offsets),
// TLAS with userId/mask/flags, inline ray queries from compute (hit t, instanceCustomIndex,
// instance id, cull masks, non-opaque candidates), TLAS refit, BLAS compaction, deferred
// destruction, RtScene on the device backend and the RtDebugPass image.
// Exit 77 (registered SKIP) without a Vulkan driver or without ray tracing.
#include "engine/gfx/vulkan/Vulkan.h"
#include "engine/gfx/RayTracing.h"
#include "engine/render/RtScene.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <memory>
#include <vector>

using namespace aiverse;
using namespace aiverse::gfx;

namespace {
int g_errors = 0, g_checks = 0;
#define CHECK(c) do { ++g_checks; if (!(c)) { ++g_errors; std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
constexpr int W = 32, H = 32;

const char* kQueryKernel = R"(
layout(set = 0, binding = 12, std430) buffer Out { uvec4 r[]; } result;
layout(set = 0, binding = 16, std140) uniform U { vec4 origin[8]; vec4 dir[8]; } u;
layout(set = 0, binding = 17) uniform accelerationStructureEXT scene;
void main() {
    uint i = gl_GlobalInvocationID.x;
    if (i >= 8u) return;
    rayQueryEXT q;
    rayQueryInitializeEXT(q, scene, gl_RayFlagsNoneEXT, uint(u.origin[i].w), u.origin[i].xyz, 0.0, u.dir[i].xyz, 1000.0);
    uint candidates = 0u;
    while (rayQueryProceedEXT(q)) {
        if (rayQueryGetIntersectionTypeEXT(q, false) == gl_RayQueryCandidateIntersectionTriangleEXT) {
            ++candidates;
            rayQueryConfirmIntersectionEXT(q);
        }
    }
    if (rayQueryGetIntersectionTypeEXT(q, true) == gl_RayQueryCommittedIntersectionNoneEXT) {
        result.r[i] = uvec4(0u, 0u, 0u, candidates << 16);
        return;
    }
    result.r[i] = uvec4(1u, floatBitsToUint(rayQueryGetIntersectionTEXT(q, true)),
                        uint(rayQueryGetIntersectionInstanceCustomIndexEXT(q, true)),
                        uint(rayQueryGetIntersectionInstanceIdEXT(q, true)) | (candidates << 16));
}
)";

struct Ray { float o[3]; uint32_t mask; float d[3]; };
struct Result { uint32_t hit; float t; uint32_t custom; uint32_t instance; uint32_t candidates; };

// 60-byte vertices (ModelVertex layout: position at offset 0) of a unit quad in the XY plane.
std::vector<float> quadVertices(float size) {
    std::vector<float> v(4 * 15, 0.0f);
    const float p[4][2] = {{-size, -size}, {size, -size}, {size, size}, {-size, size}};
    for (int i = 0; i < 4; ++i) { v[size_t(i) * 15] = p[i][0]; v[size_t(i) * 15 + 1] = p[i][1]; }
    return v;
}
const uint32_t kQuadIndices[6] = {0, 1, 2, 0, 2, 3};

void translate(AccelInstance& in, float x, float y, float z) { in.transform[3] = x; in.transform[7] = y; in.transform[11] = z; }

std::vector<Result> trace(Device& d, ComputeHandle kernel, BufferHandle out, AccelerationStructureHandle tlas,
                          const std::vector<Ray>& rays) {
    struct { float origin[8][4]; float dir[8][4]; } u{};
    for (size_t i = 0; i < rays.size() && i < 8; ++i) {
        for (int k = 0; k < 3; ++k) { u.origin[i][k] = rays[i].o[k]; u.dir[i][k] = rays[i].d[k]; }
        u.origin[i][3] = float(rays[i].mask);
    }
    d.beginFrame(W, H);
    bool ok = d.beginCompute(kernel);
    CHECK(ok);
    if (ok) {
        d.setComputeBuffer(0, out);
        CHECK(d.bindComputeAccel(0, tlas));
        d.setComputeUniforms(&u, sizeof u);
        CHECK(d.dispatchChecked(8, 1));
        d.endCompute();
    }
    d.endFrame();
    std::vector<uint32_t> raw(8 * 4, 0xFFFFFFFFu);
    CHECK(d.readBuffer(out, raw.data(), raw.size() * 4));
    std::vector<Result> r(rays.size());
    for (size_t i = 0; i < rays.size(); ++i) {
        r[i].hit = raw[i * 4];
        std::memcpy(&r[i].t, &raw[i * 4 + 1], 4);
        r[i].custom = raw[i * 4 + 2];
        r[i].instance = raw[i * 4 + 3] & 0xFFFFu;
        r[i].candidates = raw[i * 4 + 3] >> 16;
    }
    return r;
}
bool nearT(float a, float b) { return std::fabs(a - b) < 1.0e-3f; }
} // namespace

int main() {
    std::string err;
    auto dev = createVulkanDevice(VulkanWindow{}, &err);
    if (!dev) { std::printf("rt_vulkan_accel: SKIPPED (no Vulkan: %s)\n", err.c_str()); return 77; }
    Device& d = *dev;
    const auto& info = d.info();
    std::printf("%s\nrayTracing=%d rayTracingHardware=%d maxInstances=%llu maxTriangles=%llu scratchAlign=%u\n",
                info.name.c_str(), int(info.rayTracing), int(info.rayTracingHardware),
                static_cast<unsigned long long>(info.rayTracingLimits.maxInstances),
                static_cast<unsigned long long>(info.rayTracingLimits.maxPrimitivesPerBlas),
                info.rayTracingLimits.scratchAlignment);
    if (!info.rayTracing) { std::printf("rt_vulkan_accel: SKIPPED (device has no VK_KHR_ray_query)\n"); return 77; }
    CHECK(d.supportsRayTracing() && info.rayTracingLimits.maxInstances > 0 && info.rayTracingLimits.refit);

    // Geometry: dedicated immutable VB/IB, and a Storage "pool page" holding a second quad after a
    // 3-vertex / 6-index prefix (BLAS vertex/index offsets as Renderer3D uses for pooled models).
    const auto quad = quadVertices(1.0f);
    BufferDesc vb; vb.type = BufferType::Vertex; vb.size = quad.size() * 4; vb.data = quad.data();
    BufferDesc ib; ib.type = BufferType::Index; ib.size = sizeof kQuadIndices; ib.data = kQuadIndices;
    const BufferHandle vbA = d.createBuffer(vb), ibA = d.createBuffer(ib);
    std::vector<float> poolVerts(3 * 15, 0.0f);
    const auto small = quadVertices(0.5f);
    poolVerts.insert(poolVerts.end(), small.begin(), small.end());
    std::vector<uint32_t> poolIdx = {0, 1, 2, 0, 1, 2};
    poolIdx.insert(poolIdx.end(), kQuadIndices, kQuadIndices + 6);
    BufferDesc pv; pv.type = BufferType::Storage; pv.size = poolVerts.size() * 4; pv.data = poolVerts.data();
    BufferDesc pi; pi.type = BufferType::Storage; pi.size = poolIdx.size() * 4; pi.data = poolIdx.data();
    const BufferHandle vbB = d.createBuffer(pv), ibB = d.createBuffer(pi);
    BufferDesc dyn; dyn.type = BufferType::Vertex; dyn.usage = Usage::Dynamic; dyn.size = quad.size() * 4; dyn.data = quad.data();
    const BufferHandle vbDynamic = d.createBuffer(dyn);
    BufferDesc ob; ob.type = BufferType::Storage; ob.size = 8 * 16;
    const BufferHandle out = d.createBuffer(ob);
    CHECK(vbA.valid() && ibA.valid() && vbB.valid() && ibB.valid() && out.valid() && vbDynamic.valid());

    ComputeDesc cd; cd.glsl = kQueryKernel; cd.vulkanLayout = VulkanComputeLayout::TextureResourcesRayQuery; cd.label = "rt test";
    const ComputeHandle kernel = d.createCompute(cd);
    CHECK(kernel.valid());
    if (!kernel.valid()) std::printf("compute: %s\n", d.lastError().c_str());

    // Outside a frame every build is refused.
    AccelTriangleGeometry gA;
    gA.vertexBuffer = vbA; gA.vertexStride = 60; gA.vertexCount = 4; gA.indexBuffer = ibA; gA.indexCount = 6;
    BottomLevelAccelDesc bdA; bdA.geometries = &gA; bdA.geometryCount = 1;
    CHECK(!d.createBottomLevelAccel(bdA).valid());

    d.beginFrame(W, H);
    const AccelerationStructureHandle blasA = d.createBottomLevelAccel(bdA);
    AccelTriangleGeometry gB;
    gB.vertexBuffer = vbB; gB.vertexOffset = 3 * 60; gB.vertexStride = 60; gB.vertexCount = 4;
    gB.indexBuffer = ibB; gB.indexOffset = 6 * 4; gB.indexCount = 6; gB.opaque = false;   // alpha-tested
    BottomLevelAccelDesc bdB; bdB.geometries = &gB; bdB.geometryCount = 1;
    const AccelerationStructureHandle blasB = d.createBottomLevelAccel(bdB);
    AccelTriangleGeometry gDyn = gA; gDyn.vertexBuffer = vbDynamic;
    BottomLevelAccelDesc bdDyn; bdDyn.geometries = &gDyn; bdDyn.geometryCount = 1;
    const AccelerationStructureHandle blasDyn = d.createBottomLevelAccel(bdDyn);   // Dynamic: current version
    CHECK(blasDyn.valid());
    BufferDesc idx; idx.type = BufferType::Indirect; idx.size = 64;
    const BufferHandle indirect = d.createBuffer(idx);
    AccelTriangleGeometry gInd = gA; gInd.vertexBuffer = indirect;
    BottomLevelAccelDesc bdInd; bdInd.geometries = &gInd; bdInd.geometryCount = 1;
    CHECK(!d.createBottomLevelAccel(bdInd).valid());          // indirect buffers are not geometry
    AccelTriangleGeometry gBad = gA; gBad.indexCount = 9;     // out of range
    BottomLevelAccelDesc bdBad; bdBad.geometries = &gBad; bdBad.geometryCount = 1;
    CHECK(!d.createBottomLevelAccel(bdBad).valid());
    TopLevelAccelDesc td; td.maxInstances = 4;
    const AccelerationStructureHandle tlas = d.createTopLevelAccel(td);
    CHECK(blasA.valid() && blasB.valid() && tlas.valid());
    AccelInstance inst[2];
    inst[0].blas = blasA; inst[0].userId = 7; inst[0].mask = kAccelMaskOpaque; translate(inst[0], 0, 0, -5);
    inst[1].blas = blasB; inst[1].userId = 9; inst[1].mask = kAccelMaskAlphaTested; translate(inst[1], 3, 0, -3);
    inst[1].flags = kAccelInstanceCullDisable;
    CHECK(!d.buildTopLevelAccel(tlas, inst, 2, true) || d.rayTracingStats().topLevelRefits == 0);   // refit before a build -> full build
    CHECK(d.buildTopLevelAccel(tlas, inst, 2, false));
    AccelInstance tooMany[5];
    for (auto& t : tooMany) t.blas = blasA;
    CHECK(!d.buildTopLevelAccel(tlas, tooMany, 5, false));    // over capacity
    AccelStructureInfo ai;
    CHECK(d.accelInfo(blasA, ai) && !ai.topLevel && ai.primitives == 2 && ai.bytes > 0 && ai.state == AccelState::Encoded);
    d.endFrame();
    CHECK(d.accelInfo(blasA, ai) && ai.state == AccelState::Encoded);  // frames in flight: not yet known complete
    for (int i = 0; i < 3; ++i) { d.beginFrame(W, H); d.endFrame(); }
    CHECK(d.accelInfo(blasA, ai) && ai.state == AccelState::Built);    // its frame fence completed

    // 0: center of instance 0 (t=5, id 7), 1: instance 1 alpha-tested candidate (t=3, id 9),
    // 2: miss, 3: instance 1 with the opaque-only mask -> miss, 4: instance 0 with the transparent
    // mask -> miss, 5: inside instance 1's 0.5 extent but outside 1.0 (pool offsets respected) -> miss,
    // 6: instance 1 from behind (CullDisable, no culling anyway in ray query) t=3.
    const std::vector<Ray> rays = {
        {{0, 0, 0}, 0xFF, {0, 0, -1}}, {{3, 0, 0}, 0xFF, {0, 0, -1}}, {{0, 0, 0}, 0xFF, {0, 0, 1}},
        {{3, 0, 0}, kAccelMaskOpaque, {0, 0, -1}}, {{0, 0, 0}, kAccelMaskTransparent, {0, 0, -1}},
        {{3.75f, 0, 0}, 0xFF, {0, 0, -1}}, {{3, 0, -6}, 0xFF, {0, 0, 1}}};
    if (kernel.valid()) {
        auto r = trace(d, kernel, out, tlas, rays);
        CHECK(r[0].hit == 1 && nearT(r[0].t, 5) && r[0].custom == 7 && r[0].instance == 0);
        CHECK(r[1].hit == 1 && nearT(r[1].t, 3) && r[1].custom == 9 && r[1].instance == 1 && r[1].candidates >= 1);
        CHECK(r[2].hit == 0);
        CHECK(r[3].hit == 0);
        CHECK(r[4].hit == 0);
        CHECK(r[5].hit == 0);
        CHECK(r[6].hit == 1 && nearT(r[6].t, 3) && r[6].custom == 9);
        CHECK(r[0].candidates == 0);   // opaque geometry never produces candidates
        for (size_t i = 0; i < r.size(); ++i)
            std::printf("ray %zu: hit=%u t=%.3f custom=%u instance=%u candidates=%u\n", i, r[i].hit, r[i].t, r[i].custom, r[i].instance, r[i].candidates);

        // Refit: move instance 0 to z=-8 (same list -> UPDATE mode).
        const uint64_t refitsBefore = d.rayTracingStats().topLevelRefits;
        d.beginFrame(W, H);
        translate(inst[0], 0, 0, -8);
        CHECK(d.buildTopLevelAccel(tlas, inst, 2, true));
        d.endFrame();
        CHECK(d.rayTracingStats().topLevelRefits == refitsBefore + 1);
        r = trace(d, kernel, out, tlas, rays);
        CHECK(r[0].hit == 1 && nearT(r[0].t, 8) && r[0].custom == 7);

        // Compaction of a completed build, then the TLAS must be rebuilt (storage moved; a refit
        // request is upgraded to a full build by the backend).
        d.beginFrame(W, H);
        const size_t before = d.accelInfo(blasA, ai) ? ai.bytes : 0;
        const bool compacted = d.compactBottomLevelAccel(blasA);
        const uint64_t buildsBefore = d.rayTracingStats().topLevelBuilds;
        CHECK(d.buildTopLevelAccel(tlas, inst, 2, true));
        d.endFrame();
        CHECK(d.accelInfo(blasA, ai) && ai.state == AccelState::Compacted);
        std::printf("compaction: %s, %zu -> %zu bytes\n", compacted ? "copied" : "no gain", before, ai.bytes);
        CHECK(ai.bytes <= before);
        if (compacted) CHECK(d.rayTracingStats().topLevelBuilds == buildsBefore + 1 && d.rayTracingStats().compactions == 1);
        r = trace(d, kernel, out, tlas, rays);
        CHECK(r[0].hit == 1 && nearT(r[0].t, 8) && r[0].custom == 7);
        CHECK(r[1].hit == 1 && nearT(r[1].t, 3) && r[1].custom == 9);

        // BLAS refit (skinning path): an updatable BLAS over a Dynamic vertex stream, vertices
        // moved by updateBuffer, refit in place, TLAS refit -> rays see the new positions.
        AccelTriangleGeometry gSkin = gA; gSkin.vertexBuffer = vbDynamic;
        BottomLevelAccelDesc bdSkin; bdSkin.geometries = &gSkin; bdSkin.geometryCount = 1;
        bdSkin.flags = kAccelPreferFastBuild | kAccelAllowUpdate;
        d.beginFrame(W, H);
        const AccelerationStructureHandle blasSkin = d.createBottomLevelAccel(bdSkin);
        CHECK(blasSkin.valid());
        CHECK(!d.refitBottomLevelAccel(blasA, bdA));                  // not built with kAccelAllowUpdate
        const AccelerationStructureHandle tlasSkin = d.createTopLevelAccel(td);
        AccelInstance skin; skin.blas = blasSkin; skin.userId = 21; translate(skin, 10, 0, -4);
        CHECK(d.buildTopLevelAccel(tlasSkin, &skin, 1, false));
        d.endFrame();
        const std::vector<Ray> skinRays = {{{10, 0, 0}, 0xFF, {0, 0, -1}}};
        auto rs = trace(d, kernel, out, tlasSkin, skinRays);
        CHECK(rs[0].hit == 1 && nearT(rs[0].t, 4) && rs[0].custom == 21);
        auto moved = quad;
        for (size_t v = 0; v < 4; ++v) moved[v * 15 + 2] = -2.0f;    // z of every vertex: -2
        const uint64_t blasRefitsBefore = d.rayTracingStats().bottomLevelRefits;
        d.beginFrame(W, H);
        d.updateBuffer(vbDynamic, moved.data(), moved.size() * 4, 0);
        CHECK(d.refitBottomLevelAccel(blasSkin, bdSkin));
        AccelTriangleGeometry gWrong = gSkin; gWrong.indexCount = 3;
        BottomLevelAccelDesc bdWrong = bdSkin; bdWrong.geometries = &gWrong;
        CHECK(!d.refitBottomLevelAccel(blasSkin, bdWrong));           // different primitive count
        CHECK(d.buildTopLevelAccel(tlasSkin, &skin, 1, true));
        d.endFrame();
        CHECK(d.rayTracingStats().bottomLevelRefits == blasRefitsBefore + 1);
        rs = trace(d, kernel, out, tlasSkin, skinRays);
        CHECK(rs[0].hit == 1 && nearT(rs[0].t, 6) && rs[0].custom == 21);
        std::printf("BLAS refit: t %.3f after moving the vertices by -2\n", rs[0].t);
        CHECK(!d.compactBottomLevelAccel(blasSkin));                   // updatable BLAS are not compacted
        d.beginFrame(W, H); d.destroyAccel(tlasSkin); d.destroyAccel(blasSkin); d.endFrame();
    }

    // RtScene on the device backend + debug view image.
    {
        render::RtScene scene(render::makeDeviceRtBackend(d));
        render::RtSourceItem a;
        int owner = 0;
        a.owner = &owner; a.ownerRevision = 1; a.primitive = 1;
        a.geometry = gA;
        a.world[14] = -4;   // column-major translation z
        render::RtSourceItem b = a;
        b.primitive = 2; b.geometry = gB; b.mask = kAccelMaskAlphaTested; b.world[12] = 2.5f;
        d.beginFrame(W, H);
        scene.beginFrame(); scene.add(a); scene.add(b);
        CHECK(scene.build() && scene.topLevel().valid() && scene.instances().size() == 2);
        // Camera at the origin looking down -z: 90 degree perspective, GL clip ([-1,1] depth).
        const float n = 0.1f, f = 100.0f;
        float proj[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, -(f + n) / (f - n), -1, 0, 0, -2 * f * n / (f - n), 0};
        // inverse of this projection (view = identity)
        float inv[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, (n - f) / (2 * f * n), 0, 0, -1, (f + n) / (2 * f * n)};
        (void)proj;
        render::RtDebugPass& debug = scene.debugPass();
        const bool ready = debug.init(d);
        CHECK(ready);
        if (!ready) std::printf("debug pass: %s\n", debug.lastError().c_str());
        const float eye[3] = {0, 0, 0};
        CHECK(!ready || debug.dispatch(scene.topLevel(), render::RtDebugView::Distance, inv, eye, W, H, 10.0f));
        d.endFrame();
        const uint64_t builds = d.rayTracingStats().bottomLevelBuilds;
        d.beginFrame(W, H);
        scene.beginFrame(); scene.add(a); scene.add(b);
        CHECK(scene.build() && d.rayTracingStats().bottomLevelBuilds == builds);   // BLAS cache: no rebuild
        CHECK(scene.stats().tlasUnchanged == 1);
        d.endFrame();
        std::printf("RtScene: %u instances, %u BLAS cached, %zu BLAS bytes, %zu TLAS bytes\n",
                    scene.stats().instances, scene.stats().blasCached, scene.stats().blasBytes, scene.stats().tlasBytes);
        scene.releaseAll();
        // Debug image: center pixel hits instance a at t=4 (distance colour), corner misses.
        if (ready) {
            std::vector<uint8_t> rgba;
            bool got = false;
            d.beginFrame(W, H);
            // Re-run on a fresh scene to read the image of a completed frame.
            render::RtScene scene2(render::makeDeviceRtBackend(d));
            scene2.beginFrame(); scene2.add(a);
            CHECK(scene2.build());
            render::RtDebugPass pass;
            CHECK(pass.init(d) && pass.dispatch(scene2.topLevel(), render::RtDebugView::Instance, inv, eye, W, H, 10.0f));
            d.endFrame();
            // The debug image is the pass' storage texture: read it through a capture of a blit.
            d.captureNextFrame([&](int w, int h, std::vector<uint8_t> px) { got = w == W && h == H; rgba = std::move(px); });
            d.beginFrame(W, H);
            PassDesc p; d.beginPass(p); d.setViewport({0, 0, W, H}); pass.draw(); d.endPass();
            d.endFrame();
            CHECK(got && rgba.size() == size_t(W * H * 4));
            if (got && rgba.size() == size_t(W * H * 4)) {
                const uint8_t* c = &rgba[(size_t(H / 2) * W + W / 2) * 4];
                const uint8_t* k = &rgba[0];
                std::printf("debug image: center %u,%u,%u corner %u,%u,%u\n", c[0], c[1], c[2], k[0], k[1], k[2]);
                CHECK(c[0] + c[1] + c[2] > 3 * 50);     // hit colour (bright hash)
                CHECK(k[0] < 40 && k[1] < 50 && k[2] < 90);   // miss: dark blue gradient
            }
            d.beginFrame(W, H); scene2.releaseAll(); d.endFrame();
            pass.shutdown();
        }
        debug.shutdown();
    }

    // Deferred destruction: handles die at once, native storage after the frame completed.
    d.beginFrame(W, H);
    d.destroyAccel(tlas); d.destroyAccel(blasA); d.destroyAccel(blasB); d.destroyAccel(blasDyn);
    CHECK(!d.accelInfo(blasA, ai));
    d.endFrame();
    for (int i = 0; i < 3; ++i) { d.beginFrame(W, H); d.endFrame(); }
    const auto stats = d.rayTracingStats();
    std::printf("stats: live BLAS %u TLAS %u, BLAS builds %llu, TLAS builds %llu refits %llu, compactions %llu, refused %llu\n",
                stats.liveBottomLevel, stats.liveTopLevel, static_cast<unsigned long long>(stats.bottomLevelBuilds),
                static_cast<unsigned long long>(stats.topLevelBuilds), static_cast<unsigned long long>(stats.topLevelRefits),
                static_cast<unsigned long long>(stats.compactions), static_cast<unsigned long long>(stats.refusedBuilds));
    CHECK(stats.liveBottomLevel == 0 && stats.liveTopLevel == 0 && stats.accelBytes == 0);
    CHECK(d.gpuHealthy());
    if (kernel.valid()) d.destroyCompute(kernel);
    for (auto h : {vbA, ibA, vbB, ibB, vbDynamic, out, indirect}) d.destroyBuffer(h);
    std::printf("rt_vulkan_accel: %d checks, %d failures\n", g_checks, g_errors);
    return g_errors ? 1 : 0;
}
