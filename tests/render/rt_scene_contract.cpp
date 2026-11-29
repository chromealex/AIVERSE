// CPU contracts of the ray tracing stage 0/1 (no GPU): device caps of non-RT backends, TLAS
// instance packing for Vulkan and Metal, RtScene instance order / userId / masks, BLAS cache,
// TLAS refit vs rebuild vs unchanged, eviction, compaction (storage generation forces a rebuild),
// presentation budget, deformable exclusion and the debug view names.
#include "engine/gfx/RayTracing.h"
#include "engine/render/RtScene.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <vector>

using namespace aiverse;
using namespace aiverse::render;

namespace {
int g_errors = 0, g_checks = 0;
#define CHECK(c) do { ++g_checks; if (!(c)) { ++g_errors; std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

// Records every call; structures become Built once the "GPU" completed their fence.
struct FakeBackend final : RtAccelBackend {
    struct As { bool top = false; gfx::AccelState state = gfx::AccelState::Encoded; size_t bytes = 1000; uint64_t fence = 0; uint64_t prims = 0; };
    std::map<uint32_t, As> live;
    uint32_t next = 1;
    uint64_t submitted = 1, completed = 0;
    int blasCreates = 0, tlasCreates = 0, builds = 0, refits = 0, compactsEncoded = 0, destroyed = 0;
    std::vector<gfx::AccelInstance> lastInstances;
    size_t budgetLimit = 0, charged = 0;
    bool rt = true;
    uint32_t lastBlasFlags = 0;
    int blasRefits = 0;
    bool refuseRefit = false;
    bool supported() const override { return rt; }
    bool refitBlas(gfx::AccelerationStructureHandle h, const gfx::BottomLevelAccelDesc& d) override {
        if (refuseRefit || !live.count(h.id) || !gfx::validateBottomLevelAccelDesc(d)) return false;
        ++blasRefits; live[h.id].fence = submitted; live[h.id].state = gfx::AccelState::Encoded;
        return true;
    }
    gfx::AccelerationStructureHandle createBlas(const gfx::BottomLevelAccelDesc& d) override {
        if (!gfx::validateBottomLevelAccelDesc(d)) return {};
        ++blasCreates;
        lastBlasFlags = d.flags;
        As a; a.fence = submitted; a.prims = d.geometries[0].indexCount / 3; a.bytes = 1000 + size_t(a.prims) * 10;
        live[next] = a;
        return {next++};
    }
    gfx::AccelerationStructureHandle createTlas(const gfx::TopLevelAccelDesc& d) override {
        ++tlasCreates; As a; a.top = true; a.bytes = 64u * d.maxInstances; a.state = gfx::AccelState::Empty;
        live[next] = a; return {next++};
    }
    bool buildTlas(gfx::AccelerationStructureHandle h, const gfx::AccelInstance* in, uint32_t n, bool refit) override {
        auto it = live.find(h.id);
        if (it == live.end() || !it->second.top) return false;
        for (uint32_t i = 0; i < n; ++i) if (!live.count(in[i].blas.id) || !gfx::validateAccelInstance(in[i])) return false;
        lastInstances.assign(in, in + n);
        it->second.state = gfx::AccelState::Encoded; it->second.fence = submitted; it->second.prims = n;
        (refit ? refits : builds)++;
        return true;
    }
    bool compact(gfx::AccelerationStructureHandle h) override {
        auto it = live.find(h.id);
        if (it == live.end() || it->second.top || it->second.fence > completed || it->second.state == gfx::AccelState::Compacted) return false;
        it->second.state = gfx::AccelState::Compacted; it->second.bytes /= 2; it->second.fence = submitted;
        ++compactsEncoded; return true;
    }
    void destroy(gfx::AccelerationStructureHandle h) override { if (live.erase(h.id)) ++destroyed; }
    bool info(gfx::AccelerationStructureHandle h, gfx::AccelStructureInfo& out) const override {
        auto it = live.find(h.id);
        if (it == live.end()) return false;
        out.topLevel = it->second.top;
        out.state = it->second.state == gfx::AccelState::Encoded && it->second.fence <= completed ? gfx::AccelState::Built : it->second.state;
        out.bytes = it->second.bytes; out.primitives = it->second.prims; out.buildFence = it->second.fence;
        return true;
    }
    uint64_t submissionFence() const override { return submitted; }
    uint64_t completedFence() const override { return completed; }
    bool reserve(size_t bytes) override {
        if (budgetLimit && charged + bytes > budgetLimit) return false;
        charged += bytes; return true;
    }
    void retire(size_t bytes, uint64_t) override { charged -= std::min(charged, bytes); }
    // One GPU frame: the previous frame completes, a new one starts.
    void frame() { completed = submitted; ++submitted; }
};

RtSourceItem source(const void* owner, uint64_t primitive, float x, uint32_t vb = 10, uint32_t ib = 11, uint32_t indexCount = 6) {
    RtSourceItem s;
    s.owner = owner;
    s.ownerRevision = 1;
    s.primitive = primitive;
    s.materialIndex = int32_t(primitive);
    s.geometry.vertexBuffer = {vb};
    s.geometry.indexBuffer = {ib};
    s.geometry.vertexStride = 60;
    s.geometry.vertexCount = 4;
    s.geometry.indexCount = indexCount;
    s.world[12] = x;   // column-major translation
    return s;
}

void packing() {
    gfx::AccelInstance in;
    in.transform[3] = 5; in.transform[7] = -2; in.transform[11] = 7;   // row-major translation
    in.userId = 0x00ABCDEF; in.mask = gfx::kAccelMaskAlphaTested;
    in.flags = gfx::kAccelInstanceCullDisable | gfx::kAccelInstanceForceNoOpaque;
    in.blas = {3};
    CHECK(gfx::validateAccelInstance(in));
    const auto vk = gfx::packVulkanInstance(in, 0x1234567890ull);
    CHECK((vk.customIndexAndMask & 0xFFFFFFu) == 0xABCDEFu);
    CHECK((vk.customIndexAndMask >> 24) == gfx::kAccelMaskAlphaTested);
    CHECK((vk.sbtOffsetAndFlags >> 24) == (gfx::kVkInstanceCullDisable | gfx::kVkInstanceForceNoOpaque));
    CHECK(vk.blasAddress == 0x1234567890ull);
    CHECK(vk.transform[3] == 5 && vk.transform[7] == -2 && vk.transform[11] == 7);
    const auto mtl = gfx::packMetalInstance(in, 4);
    CHECK(mtl.userID == 0xABCDEFu && mtl.mask == gfx::kAccelMaskAlphaTested && mtl.accelerationStructureIndex == 4);
    CHECK(mtl.columns[3][0] == 5 && mtl.columns[3][1] == -2 && mtl.columns[3][2] == 7);   // column 3 = translation
    CHECK(mtl.columns[0][0] == 1 && mtl.columns[1][1] == 1 && mtl.columns[2][2] == 1);
    CHECK((mtl.options & gfx::kMtlInstanceDisableTriangleCulling) && (mtl.options & gfx::kMtlInstanceNonOpaque));
    CHECK(mtl.options & gfx::kMtlInstanceTriangleFrontFacingWindingCCW);   // engine fronts are CCW
    in.flags = gfx::kAccelInstanceFlipFacing;
    CHECK(!(gfx::packMetalInstance(in, 0).options & gfx::kMtlInstanceTriangleFrontFacingWindingCCW));
    in.userId = gfx::kAccelMaxUserId + 1;
    CHECK(!gfx::validateAccelInstance(in));
    in.userId = 0; in.flags = gfx::kAccelInstanceForceOpaque | gfx::kAccelInstanceForceNoOpaque;
    CHECK(!gfx::validateAccelInstance(in));
    in.flags = 0; in.transform[0] = NAN;
    CHECK(!gfx::validateAccelInstance(in));
    // column-major mat4 -> row-major 3x4
    float m[16] = {1, 2, 3, 0, 4, 5, 6, 0, 7, 8, 9, 0, 10, 11, 12, 1}, t[12];
    gfx::accelTransformFromColumnMajor(m, t);
    CHECK(t[0] == 1 && t[1] == 4 && t[2] == 7 && t[3] == 10 && t[4] == 2 && t[7] == 11 && t[11] == 12);
    float mirror[12] = {-1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    CHECK(gfx::accelTransformDeterminant(mirror) < 0);
    // geometry validation
    gfx::AccelTriangleGeometry g;
    g.vertexBuffer = {1}; g.indexBuffer = {2}; g.vertexCount = 3; g.indexCount = 3;
    CHECK(gfx::validateAccelTriangleGeometry(g));
    g.indexCount = 4; CHECK(!gfx::validateAccelTriangleGeometry(g));
    g.indexCount = 3; g.indexOffset = 2; CHECK(!gfx::validateAccelTriangleGeometry(g));
    g.indexOffset = 0; g.positionFormat = gfx::VertexFormat::Float2; CHECK(!gfx::validateAccelTriangleGeometry(g));
    std::printf("packing/validation: %d checks\n", g_checks);
}

void nonRtDevice() {
    // A device that does not override the ray tracing calls (GL/GLES/D3D/CPU) refuses all of them.
    auto cpu = gfx::createCpuDevice();
    CHECK(cpu && !cpu->info().rayTracing && !cpu->info().rayTracingHardware && !cpu->supportsRayTracing());
    if (!cpu) return;
    gfx::AccelTriangleGeometry g; g.vertexBuffer = {1}; g.indexBuffer = {2}; g.vertexCount = 3; g.indexCount = 3;
    gfx::BottomLevelAccelDesc d; d.geometries = &g; d.geometryCount = 1;
    CHECK(!cpu->createBottomLevelAccel(d).valid());
    gfx::TopLevelAccelDesc td; td.maxInstances = 4;
    CHECK(!cpu->createTopLevelAccel(td).valid());
    CHECK(!cpu->buildTopLevelAccel({1}, nullptr, 0, false));
    CHECK(!cpu->bindComputeAccel(0, {1}));
    gfx::AccelStructureInfo info;
    CHECK(!cpu->accelInfo({1}, info));
    CHECK(cpu->rayTracingStats().bottomLevelBuilds == 0);
    // RtScene on a non-RT device: no work, no TLAS.
    RtScene scene(makeDeviceRtBackend(*cpu));
    scene.beginFrame();
    scene.add(source(&g, 1, 0));
    CHECK(!scene.build() && !scene.topLevel().valid() && scene.cachedBlas() == 0);
}

void sceneContracts() {
    auto backendOwned = std::make_unique<FakeBackend>();
    FakeBackend& b = *backendOwned;
    RtSceneSettings settings;
    settings.evictAfterFrames = 3;
    settings.compaction = false;   // compaction is covered by compactionForcesRebuild()
    RtScene scene(std::move(backendOwned), settings);
    const int modelA = 0, modelB = 0;
    // Frame 1: three instances of two meshes, one deformable, one alpha-tested, one transparent.
    scene.beginFrame();
    auto a0 = source(&modelA, 1, 0);
    auto a1 = source(&modelA, 1, 5);           // same mesh, second draw: shares the BLAS
    auto bAlpha = source(&modelB, 2, 9, 20, 21);
    bAlpha.geometry.opaque = false; bAlpha.mask = gfx::kAccelMaskAlphaTested; bAlpha.doubleSided = true;
    auto skinned = source(&modelB, 3, 0, 30, 31); skinned.deformable = true;
    auto glass = source(&modelB, 4, 2, 40, 41); glass.mask = gfx::kAccelMaskTransparent;
    for (const auto& s : {a0, a1, bAlpha, skinned, glass}) scene.add(s);
    CHECK(scene.build());
    CHECK(scene.topLevel().valid());
    CHECK(scene.instances().size() == 4 && scene.stats().skippedDeformable == 1);
    CHECK(b.blasCreates == 3 && b.tlasCreates == 1 && b.builds == 1 && b.refits == 0);
    for (size_t i = 0; i < scene.instances().size(); ++i) {
        CHECK(scene.instances()[i].userId == i);              // userId == TLAS order (RtInstanceTable row)
        CHECK(b.lastInstances[i].userId == i);
    }
    CHECK(b.lastInstances[0].blas == b.lastInstances[1].blas);   // BLAS cached per mesh
    CHECK(scene.instances()[0].mask == gfx::kAccelMaskOpaque);
    CHECK(scene.instances()[2].mask == gfx::kAccelMaskAlphaTested && (scene.instances()[2].flags & gfx::kAccelInstanceCullDisable));
    CHECK(scene.instances()[3].mask == gfx::kAccelMaskTransparent);
    CHECK(scene.instances()[1].transform[3] == 5);            // row-major translation from column-major world
    CHECK(scene.instances()[0].objectId != scene.instances()[1].objectId);   // distinct draws, distinct ids
    const uint64_t firstIds[2] = {scene.instances()[0].objectId, scene.instances()[1].objectId};
    const uint64_t rev1 = scene.tableRevision();

    // Frame 2: identical: no BLAS build, no TLAS work, same ids and table revision.
    b.frame();
    scene.beginFrame();
    for (const auto& s : {a0, a1, bAlpha, skinned, glass}) scene.add(s);
    CHECK(scene.build());
    CHECK(b.blasCreates == 3 && b.builds == 1 && b.refits == 0 && scene.stats().tlasUnchanged == 1);
    CHECK(scene.instances()[0].objectId == firstIds[0] && scene.instances()[1].objectId == firstIds[1]);
    CHECK(scene.tableRevision() == rev1);

    // Frame 3: a moved instance: refit (same list), no BLAS build.
    b.frame();
    scene.beginFrame();
    auto a1Moved = a1; a1Moved.world[12] = 6;
    for (const auto& s : {a0, a1Moved, bAlpha, glass}) scene.add(s);
    CHECK(scene.build());
    CHECK(b.blasCreates == 3 && b.refits == 1 && b.builds == 1);
    CHECK(b.lastInstances[1].transform[3] == 6);
    CHECK(scene.tableRevision() == rev1);   // same owners/materials/masks: rt/materials table still valid

    CHECK(b.compactsEncoded == 0);

    // Frame 4: list changed (instance removed): full rebuild + new table revision.
    b.frame();
    scene.beginFrame();
    for (const auto& s : {a0, glass}) scene.add(s);
    CHECK(scene.build());
    CHECK(b.builds == 2 && b.refits == 1 && scene.instances().size() == 2 && scene.tableRevision() != rev1);
    // Stable rows: a0 keeps row 0, glass keeps row 3; rows 1-2 are free holes.
    CHECK(scene.instances()[0].userId == 0 && scene.instances()[1].userId == 3 && scene.stats().tableSize == 4);
    CHECK(b.lastInstances[1].userId == 3 && scene.instances()[1].mask == gfx::kAccelMaskTransparent);

    // Eviction: bAlpha unused for > evictAfterFrames frames is retired, then destroyed after its fence.
    for (int i = 0; i < 5; ++i) { b.frame(); scene.beginFrame(); scene.add(a0); scene.add(glass); scene.build(); }
    CHECK(scene.cachedBlas() == 2 && scene.stats().blasEvicted >= 1 && b.destroyed >= 1);

    // Geometry revision bump = new BLAS; invalidateOwner drops the owner's BLAS.
    b.frame();
    scene.beginFrame();
    auto a0v2 = a0; a0v2.ownerRevision = 2;
    scene.add(a0v2); scene.add(glass);
    CHECK(scene.build() && b.blasCreates == 4);
    CHECK(RtScene::blasKey(a0) != RtScene::blasKey(a0v2));
    CHECK(scene.cachedBlas() == 3);   // a0 (rev 1, still within the eviction window), a0 rev 2, glass
    scene.invalidateOwner(&modelA);
    CHECK(scene.cachedBlas() == 1);   // only modelB's glass remains

    // Capacity growth: 100 instances need a bigger TLAS (new TLAS object, full build).
    b.frame();
    scene.beginFrame();
    for (int i = 0; i < 100; ++i) scene.add(source(&modelA, 1, float(i)));
    CHECK(scene.build() && b.tlasCreates == 2 && scene.instances().size() == 100);
    CHECK(scene.instances()[99].userId == 99);

    // External sources (custom renderers) are consumed by the next build only.
    b.frame();
    scene.beginFrame();
    scene.addExternal(source(&modelB, 9, 1, 50, 51));
    CHECK(scene.build() && scene.instances().size() == 1);
    b.frame();
    scene.beginFrame();
    CHECK(scene.build() && scene.instances().empty() && !scene.topLevel().valid());

    // Release: every structure handed back for (deferred) destruction.
    scene.releaseAll();
    CHECK(b.live.empty());
}

void compactionForcesRebuild() {
    auto owned = std::make_unique<FakeBackend>();
    FakeBackend& b = *owned;
    RtScene scene(std::move(owned));
    int owner = 0;
    const auto s = source(&owner, 1, 0);
    scene.beginFrame(); scene.add(s);
    CHECK(scene.build() && b.builds == 1 && b.compactsEncoded == 0);   // not compacted before completion
    b.frame();
    scene.beginFrame(); scene.add(s);
    // The build completed: compacted copy encoded, BLAS storage moved -> full TLAS build, no refit.
    CHECK(scene.build() && b.compactsEncoded == 1 && b.builds == 2 && b.refits == 0);
    CHECK(scene.stats().compactions == 1 && scene.stats().blasBytes == 510);   // re-charged at the compacted size
    b.frame();
    scene.beginFrame(); scene.add(s);
    CHECK(scene.build() && b.compactsEncoded == 1 && b.builds == 2 && scene.stats().tlasUnchanged == 1);
}

void budgetAndThrottle() {
    auto owned = std::make_unique<FakeBackend>();
    FakeBackend& b = *owned;
    RtSceneSettings settings;
    settings.maxBlasBuildsPerFrame = 2;
    settings.compaction = false;
    RtScene scene(std::move(owned), settings);
    int owner = 0;
    scene.beginFrame();
    for (uint64_t p = 0; p < 5; ++p) scene.add(source(&owner, p, 0, uint32_t(100 + p), uint32_t(200 + p)));
    CHECK(scene.build());
    CHECK(b.blasCreates == 2 && scene.stats().skippedPending == 3 && scene.instances().size() == 2);
    b.frame();
    scene.beginFrame();
    for (uint64_t p = 0; p < 5; ++p) scene.add(source(&owner, p, 0, uint32_t(100 + p), uint32_t(200 + p)));
    CHECK(scene.build() && b.blasCreates == 4 && scene.instances().size() == 4);
    CHECK(b.compactsEncoded == 0);
    // Budget: a BLAS that does not fit is not kept (and not retried every frame).
    auto owned2 = std::make_unique<FakeBackend>();
    FakeBackend& c = *owned2;
    c.budgetLimit = 1500;
    RtScene limited(std::move(owned2));
    limited.beginFrame();
    limited.add(source(&owner, 1, 0, 1, 2, 6));       // 1020 bytes
    limited.add(source(&owner, 2, 0, 3, 4, 300));     // 2000 bytes: denied
    CHECK(limited.build());
    CHECK(limited.stats().budgetDenied >= 1 && limited.instances().size() == 1);
    c.frame();
    limited.beginFrame();
    limited.add(source(&owner, 1, 0, 1, 2, 6));
    limited.add(source(&owner, 2, 0, 3, 4, 300));
    CHECK(limited.build() && c.blasCreates == 2);     // the denied one is not rebuilt
}

RtSourceItem bounded(const void* owner, uint64_t primitive, float x, float y, float z, uint64_t objectId = 0) {
    RtSourceItem s = source(owner, primitive, x);
    s.world[13] = y; s.world[14] = z;
    s.objectId = objectId;
    s.hasBounds = true;
    for (int i = 0; i < 3; ++i) { s.boundsMin[i] = -0.5f; s.boundsMax[i] = 0.5f; }
    return s;
}

// Frustum-independent selection: everything within rayDistance of the viewer (any direction),
// whole scene when it fits, nearest first over budget, stable userIds, dedupe by objectId.
void distanceSelection() {
    auto owned = std::make_unique<FakeBackend>();
    FakeBackend& b = *owned;
    RtSceneSettings settings;
    settings.rayDistance = 10.0f;
    settings.compaction = false;
    RtScene scene(std::move(owned), settings);
    int owner = 0;
    const float eye[3] = {0, 0, 0};
    scene.setViewer(eye);
    const auto behind = bounded(&owner, 1, 0, 0, 5, 101);      // behind a camera looking down -z
    const auto far = bounded(&owner, 2, 50, 0, 0, 102);        // 49.1 m away: out of range
    const auto edge = bounded(&owner, 3, 0, 0, -10.6f, 103);   // centre 10.6 m, surface 9.73 m: in range
    scene.beginFrame();
    for (const auto& s : {behind, far, edge}) scene.add(s);
    CHECK(scene.build() && scene.instances().size() == 2 && scene.stats().skippedDistance == 1);
    CHECK(scene.instances()[0].userId == 0 && scene.instances()[1].userId == 1);
    const uint64_t edgeId = scene.instances()[1].objectId;

    // Camera moves, the same objects stay in range: no TLAS work, same rows.
    b.frame();
    const float moved[3] = {0, 1, 0};
    scene.setViewer(moved);
    scene.beginFrame();
    for (const auto& s : {behind, far, edge}) scene.add(s);
    CHECK(scene.build() && scene.stats().tlasUnchanged == 1 && scene.instances().size() == 2);

    // "behind" leaves: edge keeps row 1 (row 0 becomes a hole), a new object takes row 0.
    b.frame();
    scene.setViewer(eye);
    scene.beginFrame();
    scene.add(edge);
    CHECK(scene.build() && scene.instances().size() == 1 && scene.instances()[0].userId == 1);
    CHECK(scene.instances()[0].objectId == edgeId && scene.stats().tableSize == 2);
    b.frame();
    scene.beginFrame();
    scene.add(edge);
    scene.add(bounded(&owner, 4, 3, 0, 0, 104));
    CHECK(scene.build() && scene.instances().size() == 2);
    CHECK(scene.instances()[0].userId == 0 && scene.instances()[0].objectId != edgeId);
    CHECK(scene.instances()[1].userId == 1 && scene.instances()[1].objectId == edgeId);

    // Duplicate explicit objectId (drawn + registered copy) is traced once.
    b.frame();
    scene.beginFrame();
    scene.add(edge); scene.add(edge);
    CHECK(scene.build() && scene.instances().size() == 1 && scene.stats().skippedDuplicate == 1);

    // Whole scene: the far object is traced when everything fits maxInstances.
    settings.wholeScene = true;
    scene.setSettings(settings);
    b.frame();
    scene.beginFrame();
    for (const auto& s : {behind, far, edge}) scene.add(s);
    CHECK(scene.build() && scene.instances().size() == 3 && scene.stats().skippedDistance == 0);
    // ...and falls back to the sphere + nearest first when it does not fit.
    settings.maxInstances = 2;
    scene.setSettings(settings);
    b.frame();
    scene.beginFrame();
    for (const auto& s : {far, edge, behind}) scene.add(s);
    CHECK(scene.build() && scene.instances().size() == 2 && scene.stats().skippedDistance == 1);
    settings.maxInstances = 1;
    scene.setSettings(settings);
    b.frame();
    scene.beginFrame();
    for (const auto& s : {edge, behind}) scene.add(s);
    CHECK(scene.build() && scene.instances().size() == 1 && scene.stats().skippedCapacity == 1);
    CHECK(scene.instances()[0].objectId != edgeId);   // "behind" (4.5 m) is nearer than "edge" (9.7 m)

    // No viewer: no distance test at all.
    auto owned2 = std::make_unique<FakeBackend>();
    RtSceneSettings near;
    near.rayDistance = 1.0f;
    RtScene noViewer(std::move(owned2), near);
    noViewer.beginFrame();
    noViewer.add(far);
    CHECK(noViewer.build() && noViewer.instances().size() == 1);

    // BLAS memory cap: the first BLAS is built, later new ones wait (nearest first).
    auto owned3 = std::make_unique<FakeBackend>();
    RtSceneSettings capped;
    capped.maxBlasBytes = 1;
    capped.compaction = false;
    RtScene limited(std::move(owned3), capped);
    limited.setViewer(eye);
    limited.beginFrame();
    limited.add(bounded(&owner, 10, 0, 0, 8, 201));
    limited.add(bounded(&owner, 11, 0, 0, 2, 202));
    CHECK(limited.build() && limited.instances().size() == 1 && limited.stats().skippedBudget == 1);
    CHECK(limited.instances()[0].transform[11] == 2);   // the nearer one got the budget
}

// Deforming sources (skinning / morph / VIVID streams): per-object updatable BLAS, pose updater
// before every build / refit, refit only on pose change, budget, rebuild cadence, foliage switch.
void deformingContracts() {
    auto owned = std::make_unique<FakeBackend>();
    FakeBackend& b = *owned;
    RtSceneSettings settings;
    settings.maxBlasRefitsPerFrame = 2;
    settings.refitFullRateDistance = 1000.0f;
    settings.rebuildAfterRefits = 3;
    RtScene scene(std::move(owned), settings);
    int updates = 0;
    bool refuse = false;
    scene.setPoseUpdater([&](RtSourceItem& s) {
        if (refuse) return false;
        ++updates;
        s.geometry.vertexBuffer = {uint32_t(900 + s.poseJob)};   // the pose buffer replaces the placeholder
        return true;
    });
    const int model = 0;
    const auto skinned = [&](uint64_t id, uint64_t revision) {
        RtSourceItem s = source(&model, 1, float(id));
        s.objectId = id; s.deforming = true; s.poseRevision = revision; s.poseJob = uint32_t(id);
        return s;
    };
    const float eye[3] = {0, 0, 0};
    scene.setViewer(eye);
    const auto frame = [&](uint64_t revision, int count) {
        b.frame();
        scene.beginFrame();
        for (int i = 0; i < count; ++i) scene.add(skinned(uint64_t(i + 1), revision));
        return scene.build();
    };
    CHECK(frame(1, 5));
    CHECK(scene.instances().size() == 5 && scene.stats().deformingInstances == 5 && updates == 5);
    CHECK(b.blasCreates == 5 && (b.lastBlasFlags & gfx::kAccelAllowUpdate) && !(b.lastBlasFlags & gfx::kAccelAllowCompaction));
    CHECK(scene.instances()[0].deforming && scene.instances()[0].geometry.vertexBuffer.id >= 900);   // record = pose buffer
    // Same pose: no update, no refit, TLAS untouched.
    CHECK(frame(1, 5));
    CHECK(updates == 5 && b.blasRefits == 0 && scene.stats().tlasUnchanged >= 1);
    // New pose: 2 refits per frame (budget), 3 deferred; TLAS refit (bounds changed).
    const uint64_t tlasRefits = scene.stats().tlasRefits;
    CHECK(frame(2, 5));
    CHECK(b.blasRefits == 2 && scene.stats().blasRefitsThisFrame == 2 && scene.stats().refitsDeferred == 3 && updates == 7);
    CHECK(scene.stats().tlasRefits == tlasRefits + 1 && b.blasCreates == 5);
    // Next frames: the deferred ones first (longest waiting), until everyone has the pose.
    CHECK(frame(2, 5));
    CHECK(frame(2, 5));
    CHECK(b.blasRefits == 5 && scene.stats().refitsDeferred == 0 && updates == 10);
    // Rebuild cadence: after 3 refits an object's BLAS is rebuilt (new handle -> TLAS full build).
    for (uint64_t r = 3; r < 12; ++r) CHECK(frame(r, 5));
    CHECK(scene.stats().deformRebuilds > 0 && b.blasCreates > 5);
    // Device refuses a refit: rebuilt instead of keeping a stale BLAS.
    settings.rebuildAfterRefits = 0;   // 0 = never rebuild on cadence
    scene.setSettings(settings);
    b.refuseRefit = true;
    const uint64_t rebuilds = scene.stats().deformRebuilds;
    CHECK(frame(20, 1));
    CHECK(scene.stats().blasRefitFailed >= 1 && scene.stats().deformRebuilds == rebuilds + 1);
    b.refuseRefit = false;
    // Pose updater refuses: a new object is skipped, an existing one keeps its last BLAS.
    refuse = true;
    CHECK(frame(21, 2));
    CHECK(scene.stats().skippedPose >= 1 && scene.instances().size() == 2);
    b.frame();
    scene.beginFrame();
    scene.add(skinned(77, 1));
    CHECK(scene.build() && scene.instances().empty() && scene.stats().skippedPose == 1);
    refuse = false;
    // No updater: deforming sources cannot be built.
    RtScene noUpdater(std::make_unique<FakeBackend>());
    noUpdater.beginFrame();
    noUpdater.add(skinned(1, 1));
    CHECK(noUpdater.build() && noUpdater.instances().empty() && noUpdater.stats().skippedPose == 1);
    // Distance rate: far objects are refit every ceil(d / fullRateDistance) frames.
    auto owned2 = std::make_unique<FakeBackend>();
    FakeBackend& b2 = *owned2;
    RtSceneSettings rate;
    rate.refitFullRateDistance = 4.0f;
    rate.refitMaxInterval = 8;
    RtScene rated(std::move(owned2), rate);
    rated.setPoseUpdater([](RtSourceItem&) { return true; });
    rated.setViewer(eye);
    const auto at = [&](uint64_t id, float x, uint64_t rev) {
        RtSourceItem s = skinned(id, rev); s.world[12] = x; s.hasBounds = true; return s;
    };
    for (uint64_t f = 1; f <= 9; ++f) {
        b2.frame();
        rated.beginFrame();
        rated.add(at(1, 1.0f, f));    // near: every frame
        rated.add(at(2, 20.0f, f));   // ~20 m: every 5 frames
        CHECK(rated.build());
    }
    std::printf("deforming: distance rate refits %d over 8 changed frames (near 8 + far 1)\n", b2.blasRefits);
    CHECK(b2.blasRefits == 9);
    // Foliage class: skipped unless settings.foliage.
    auto owned3 = std::make_unique<FakeBackend>();
    RtScene grass(std::move(owned3));
    grass.beginFrame();
    RtSourceItem blade = source(&model, 5, 0); blade.sourceClass = uint8_t(RtSourceClass::Foliage);
    grass.add(blade);
    CHECK(grass.build() && grass.instances().empty() && grass.stats().skippedFoliage == 1);
    RtSceneSettings withFoliage; withFoliage.foliage = true;
    grass.setSettings(withFoliage);
    grass.beginFrame();
    grass.add(blade);
    CHECK(grass.build() && grass.instances().size() == 1 && grass.stats().skippedFoliage == 0);
}

void names() {
    RtDebugView v = RtDebugView::Off;
    CHECK(parseRtDebugView("distance", v) && v == RtDebugView::Distance);
    CHECK(parseRtDebugView("instance", v) && v == RtDebugView::Instance);
    CHECK(parseRtDebugView("mask", v) && v == RtDebugView::Mask);
    CHECK(parseRtDebugView("primitive", v) && v == RtDebugView::Primitive);
    CHECK(parseRtDebugView("off", v) && v == RtDebugView::Off);
    CHECK(!parseRtDebugView("depth", v));
    CHECK(std::strcmp(rtDebugViewName(RtDebugView::Mask), "mask") == 0);
}
} // namespace

int main() {
    packing();
    nonRtDevice();
    sceneContracts();
    compactionForcesRebuild();
    distanceSelection();
    budgetAndThrottle();
    deformingContracts();
    names();
    std::printf("rt_scene_contract: %d checks, %d failures\n", g_checks, g_errors);
    return g_errors ? 1 : 0;
}
