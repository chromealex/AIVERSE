// Shadows in corners for a whole scene (engine/render/HybridAoScenePolicy.h, LumaWeaveHybridAo{RendererCapture,GpuSources,GeometryCooker}.h;
// engine/fledge/ao_policy.fdg, ao_capture.fdg, ao_sources.fdg): what fits a budget, the scene that is made of the things drawn from picture to picture
// and what is told about it are those of the old C++, also with wrong settings, broken things, shapes that bend, and a card that fails.
#include "engine/render/LumaWeaveHybridAoRendererCapture.h"
#include "engine/render/LumaWeaveHybridAoGeometryCooker.h"
#include "engine/render/HybridAoScenePolicy.h"
#include "trace_device.h"
#include <chrono>
#include <cstdlib>
#include <random>

using namespace nemi;
using namespace nemi::render;
using namespace nemi::render::hybrid;

static std::mt19937 r;
static uint32_t below(uint32_t n) { return uint32_t(r() % n); }
static bool one(uint32_t n) { return below(n) == 0; }
static uint32_t more(uint32_t n, uint32_t k) { const uint32_t v = n; return v + one(k); }   // one more at times
static float real(double a, double b) { return float(a + (b - a) * (double(r() >> 8) / 16777216.)); }
static float odd(float usual) {
    const float few[] = {usual, 0, -1, 1, 0.01f, 1000, 2e6f, NAN, INFINITY, std::nextafter(0.01f, 1.f), 1024, 0.25f};
    return few[below(12)];
}

struct Card : TraceDevice {
    bool supportsGlesComputeResources(uint32_t, uint32_t) const override { return true; }
    bool bindComputeGeometryRead(int s, gfx::BufferHandle b, bool) override { return note("compute geometry", {double(s), double(b.id)}), good(); }
    // Buffers of poses may go in any order.
    uint64_t gone = 0;
    void destroyBuffer(gfx::BufferHandle b) override { gone += b.id * 1000003ull, buffers.erase(b.id); }
    gfx::BufferHandle has(size_t bytes, bool storage = true) {
        buffers[++made] = {bytes, 1, storage};
        return {made};
    }
};
static void backend(Card& d) {
    const gfx::Backend all[] = {gfx::Backend::Metal, gfx::Backend::Vulkan, gfx::Backend::GLES3, gfx::Backend::GL33};
    d.about.backend = all[one(12) ? 3 : below(3)];
    d.about.rayTracing = d.about.rayTracingHardware = !one(4);
}
static uint64_t end(Card& d, const char* name) {
    std::printf("%s: %016llx, %llu calls\n", name, (unsigned long long)d.hash, (unsigned long long)d.calls);
    return d.hash;
}

static uint64_t policies() {
    r.seed(1);
    Card d;
    uint32_t ready = 0, kept = 0, said = 0;
    for (int i = 0; i < 60000; ++i) {
        SceneAoPolicy p;
        p.mode = SceneAoMode(one(20) ? below(5) : 1 + below(2)), p.alpha = SceneAoAlpha(below(one(20) ? 5 : 3));
        p.certified = !one(20), p.customSourcesCertified = one(4);
        p.divisor = 1 + below(33), p.samples = 1 + below(one(9) ? 17 : 4), p.maxVisits = 1 + below(one(9) ? 4097 : 300);
        p.triangles = 1 + below(one(3) ? 4000010 : 90000), p.nodes = 1 + below(one(3) ? 4000010 : 90000), p.instances = 1 + below(one(9) ? 65600 : 3000);
        p.geometryMiB = 1 + below(one(2) ? 1030 : 90), p.scratchMiB = 1 + below(one(2) ? 515 : 40), p.targetMiB = 1 + below(515);
        p.traceMegaWork = 1 + below(one(2) ? 4100 : 200), p.temporal = !one(3), p.historyMiB = 1 + below(515), p.historyMegaWork = 1 + below(one(2) ? 4100 : 9);
        p.reactiveTemporal = one(2), p.deformedTemporal = one(2);
        if (one(6)) {
            uint32_t* const words[] = {&p.divisor, &p.samples, &p.maxVisits, &p.triangles, &p.nodes, &p.instances, &p.geometryMiB, &p.scratchMiB, &p.targetMiB, &p.poseMiB, &p.traceMegaWork, &p.buildMegaWork, &p.maxPrimitives, &p.historyMiB, &p.historyMegaWork, &p.historyFrames, &p.secondaryMaxViews, &p.regionHalfExtent, &p.regionHalfHeight, &p.nativeValidationGeometryMiB, &p.nativeValidationScratchMiB, &p.nativeValidationBuildMegaWork, &p.nativeValidationMegaWork};
            uint32_t& w = *words[below(std::size(words))];
            const uint32_t few[] = {0, 1, 2, 4, 5, 64, 65, 256, 257, 512, 513, 1024, 1025, 4096, 4097, 65537, 4000001, UINT32_MAX};
            w = few[below(std::size(few))];
        }
        if (one(6)) {
            float* const reals[] = {&p.radius, &p.bias, &p.epsilon, &p.boundsPadding, &p.distanceError, &p.barycentricGuard, &p.parallelGuard, &p.strength, &p.historyWeight};
            float& f = *reals[below(std::size(reals))];
            f = odd(f);
        }
        const uint32_t w = one(30) ? below(16386) : 1 + below(4000), h = one(30) ? below(16386) : 1 + below(2200);
        const bool backed = !one(20), covered = !one(20), again = one(3);
        const SceneAoPlan a = planSceneAo(p, w, h, backed, covered, again);
        ready += a.ready(), kept += a.historyBytes != 0;
        d.note("plan", {double(p.valid()), double(a.status), double(a.width), double(a.height), double(a.divisor), double(a.geometryBytes), double(a.scratchBytes), double(a.targetBytes), double(a.traceWork),
                        double(a.buildWork), double(a.poseBytes), double(a.historyBytes), double(a.historyWork)});
    }
    for (int i = 0; i < 40000; ++i) {
        HybridAoSoftwareCertificate c;
        c.uploadVersion = !one(20), c.sceneToken = !one(20), c.geometryRevision = !one(20), c.maxVisits = one(20) ? below(2) * 65537 : 65536;
        c.snapshotCertified = !one(20), c.opaqueTwoSided = !one(20), c.completeCoverage = !one(20), c.numericsCertified = !one(20), c.alphaCutoutCertified = one(2), c.transmissionCertified = one(3);
        float* const reals[] = {&c.boundsPadding, &c.distanceError, &c.barycentricGuard, &c.parallelGuard, &c.transmissionTolerance};
        float& f = *reals[below(5)];
        if (one(2)) f = odd(f);
        HybridAoReceiverRegion g;
        g.enabled = !one(4), g.boundedY = one(3);
        const float x = real(-9, 9), z = real(-9, 9);
        if (g.enabled || one(9)) g.bounds = {x, z, x + real(-1, 9), z + real(-1, 9)}, g.halo = odd(3);
        if (g.boundedY || one(9)) g.yBounds = {real(-9, 1), real(0, 9)};
        if (one(9)) { const uint32_t at = below(4); g.bounds[at] = odd(1); }
        if (one(9)) { const uint32_t at = below(2); g.yBounds[at] = odd(1); }
        const float px = real(-9, 9), py = real(-9, 9), pz = real(-9, 9), sides[4]{g.bounds[0], g.bounds[1], g.bounds[2], g.bounds[3]};
        const float heights[4]{g.yBounds[0], g.yBounds[1], one(9) ? 1.f : 0.f, 0};
        d.note("region", {double(c.valid()), double(g.valid()), double(g.contains(px, py, pz)), double(validHybridAoReceiverBounds(sides)), double(validHybridAoReceiverYBounds(heights)),
                          hybridAoRegionMinHalo(px + 9, 0.1f, 0.001f, py + 9, pz + 9)});
        HybridAoReactiveHistory h;
        const uint32_t n = below(12);
        for (uint32_t k = 0; k < n; ++k) {
            HybridAoReactiveBox b;
            for (int m = 0; m < 3; ++m) b.lo[m] = real(-9, 9), b.hi[m] = b.lo[m] + real(one(30) ? -1 : 0, 4);
            if (one(60)) { const uint32_t at = below(3); b.lo[at] = odd(2); }
            d.note("box", {double(b.valid()), double(b.contains(px, py, pz))});
            h.add(b);
        }
        h.world = !one(9), h.sequence = 5 + below(2), h.previousSequence = one(4) ? 0 : 4 + below(2), h.revision = 3 + below(4), h.halo = odd(2), h.gpuBounds = one(2), h.poseSources = one(2) ? below(140) : 0;
        if (one(9)) h = {};
        d.note("history", {double(h.count), double(h.valid())}), d.bytes(h.boxes.data(), sizeof h.boxes);
        HybridAoResourceAlphaPolicy a;
        a.enabled = !one(9), a.epoch = !one(9), a.maxTexels = one(9) ? below(2) * 16777217 : 16777216, a.maxPages = one(9) ? below(2) * 4097 : 4096, a.mode = HybridAoResourceAlphaMode(below(one(9) ? 5 : 3));
        if (one(4)) a.uvError = odd(a.uvError);
        if (one(4)) a.alphaError = odd(a.alphaError);
        d.note("pages", {double(a.valid())});
    }
    SceneAoEye last;
    for (int i = 0; i < 20000; ++i) {
        SceneAoEye now = last;
        now.known = !one(9), now.ortho = one(20);
        for (int k = 0; k < 3; ++k) now.eye[k] += real(-1, 1), now.target[k] += real(-1, 1);
        if (one(9)) { const uint32_t at = below(3); now.eye[at] = odd(3); }
        if (one(9)) now = {{1, 2, 3}, {4, 5, 6}, false, true};
        d.note("eye", {double(sceneAoEyeMove(last, now, real(0.1, 3)))});
        last = now;
        SceneAoTold t;
        const uint64_t bits = r();
        bool* const facts[] = {&t.native, &t.regional, &t.assist, &t.assistEncoded, &t.assistScene, &t.assistRequested, &t.assistAdaptive, &t.assistComparable, &t.assistSelected, &t.assistCounts, &t.validation, &t.validationSubmitted, &t.validationScene, &t.validationRequested, &t.validationCounts, &t.validationGeometry, &t.temporal, &t.temporalConsumed, &t.historyUsed, &t.deformed};
        for (size_t k = 0; k < std::size(facts); ++k) *facts[k] = bits >> k & 1;
        t.backend = uint8_t(below(8)), t.width = below(5000), t.height = below(5000), t.softwareSamples = below(3), t.assistSamples = below(3), t.softwareMs = real(0, 30), t.assistMs = real(0, 0.01);
        t.view = r(), t.fence = r(), t.prefix = r(), t.noPrefixFallback = r(), t.prefixFallback = r(), t.invalid = below(3), t.validationView = r(), t.validationFence = r(), t.hits = r(), t.misses = r();
        t.conflicts = below(9), t.unknown = below(9), t.reactiveRevision = below(2), t.reactiveBoxes = below(9), t.poseSources = below(99);
        const std::string s = sceneAoStatus(t);
        said += uint32_t(s.size()), d.word(s.c_str());
    }
    std::printf("%u plans fit, %u keep pictures, %u letters\n", ready, kept, said);
    return end(d, "policies");
}

static void alpha(Card& d, const std::optional<HybridAoAlphaSource>& a) {
    if (!a) return d.note("no holes");
    d.note("holes", {double(a->certified), double(a->offset), double(a->width), double(a->height), double(a->uvWord), double(a->vertexAlphaWord), double(a->flags), a->factor, a->cutoff, a->uvError, a->alphaError});
    d.bytes(a->uvTransform.data(), 24);
}
static void source(Card& d, const HybridAoGpuIndexedSource& s) {
    d.note("source", {double(s.vertices.handle.id), double(s.vertices.bytes), double(s.indices.handle.id), double(s.indices.bytes), double(s.vertexOffsetWords), double(s.vertexStrideWords), double(s.vertexCount), double(s.firstIndex),
                      double(s.indexCount), double(s.firstValidVertex), double(s.submissionFence), double(s.storageBindable)});
    d.bytes(s.world, 64);
    alpha(d, s.alpha.enabled ? std::optional(s.alpha) : std::nullopt);
}
static HybridAoAlphaPage page() {
    HybridAoAlphaPage p;
    p.offset = below(500), p.width = 1 + below(30), p.height = 1 + below(16), p.flags = below(one(9) ? 32 : 8), p.certified = !one(20);
    return p;
}
static Material material(bool part) {
    Material m;
    m.alpha = one(12) ? AlphaMode(below(5)) : part ? AlphaMode::Blend : AlphaMode::Mask, m.transparent = one(20);
    if (one(9)) m.team = TeamMode(below(5));
    if (one(9)) m.shading = ShadingModel(below(6)), m.humanProfile.x = real(0, 3);
    if (one(20)) m.thinTransmission = 0.5f;
    if (one(9)) m.subsurface.mode = SubsurfaceMode(below(4));
    if (one(30)) m.subsurface.thinTransmission = 0.5f;
    m.vertexColors = one(2), m.vertexOcclusion = one(2);
    m.uvRotation = one(2) ? 0.f : real(-4, 4), m.uvScale = {real(-3, 3), real(-3, 3)}, m.uvOffset = {real(-3, 3), real(-3, 3)};
    m.baseColor.w = one(20) ? 1.5f : real(0, 1), m.alphaCutoff = real(0, 1);
    return m;
}

static uint64_t sources() {
    r.seed(2);
    Card d;
    uint32_t holes = 0, good = 0, still = 0;
    for (int i = 0; i < 30000; ++i) {
        const bool part = one(3);
        const Material m = material(part);
        const HybridAoAlphaPage p = page();
        const auto a = makeHybridAoModelAlphaSource(m, p, 1024, part, one(20) ? 1.2f : real(0, 1));
        holes += a.has_value(), alpha(d, a);
        if (i % 8 == 0) backend(d), d.buffers.clear();
        d.completed = one(20) ? d.fence : d.fence - 1;
        gfx::AccelTriangleGeometry g;
        g.vertexStride = one(9) ? below(80) : a ? 60 : 12 + 4 * below(13), g.vertexCount = below(300), g.indexCount = more(3 * below(200), 30);
        g.vertexOffset = one(2) ? 0 : more(60 * below(20), 20), g.indexOffset = one(2) ? 0 : more(4 * below(300), 20);
        const size_t some = size_t(g.vertexStride) * g.vertexCount + (one(9) ? 0 : g.vertexOffset), others = size_t(g.indexCount) * 4 + (one(9) ? 0 : g.indexOffset);
        g.vertexBuffer = d.has(some, !one(20)), g.indexBuffer = d.has(others, !one(20));
        if (one(40)) g.indexBuffer = g.vertexBuffer;
        if (one(40)) g.vertexBuffer = {77};
        if (one(40)) g.indexType = gfx::IndexType::UInt16;
        if (one(60)) g.vertexOffset = 1ull << (32 + below(32));
        g.opaque = one(30) != !a;
        mat4 world;
        for (int k = 0; k < 15; ++k) if (k % 4 != 3) world.m[k] = real(-3, 3);
        if (one(40)) world.m[below(16)] = NAN;
        const bool storage = !one(9);
        const uint32_t first = one(4) ? below(100) : 0;
        const auto s = makeHybridAoGpuIndexedSource(d, g, world.m, storage, first, a.value_or(HybridAoAlphaSource{}));
        good += s.has_value(), s ? source(d, *s) : d.note("no source");
        Model model;
        model.meshes.resize(1 + below(2));
        for (auto& mesh : model.meshes) {
            mesh.primitives.resize(1 + below(2));
            for (auto& q : mesh.primitives) {
                q.firstVertex = below(100), q.vertexCount = below(90), q.firstIndex = below(100), q.indexCount = more(3 * below(60), 20);
                q.morphTargets = one(20);
                if (one(20)) q.jointPalette = {1};
                if (one(60)) q.firstVertex = UINT32_MAX - below(100);
                if (one(60)) q.firstIndex = UINT32_MAX - below(100);
            }
        }
        model.gpuBaseVertex = one(2) ? 0 : below(50), model.gpuFirstIndex = one(2) ? 0 : below(50);
        model.vb = d.has(60 * (100 + below(300))), model.ib = d.has(4 * (100 + below(400)));
        const uint32_t mesh = below(3), primitive = below(2);
        const auto t = makeHybridAoGpuStableModelSource(d, model, mesh, primitive, world, storage);
        still += t.has_value(), t ? source(d, *t) : d.note("no model");
        model.vb = model.ib = {};
        d.note("may be read", {double(hybridAoStorageBindable(d, g.vertexBuffer))});
    }
    std::printf("%u holes, %u sources, %u models\n", holes, good, still);
    return end(d, "sources");
}

// ---- scenes

struct Shape { gfx::BufferHandle vertices, indices; uint32_t points, corners; uint64_t owner, part, revision; };
struct Thing { size_t shape; float world[16]; uint64_t id; int kind; HybridAoStaticMaterialIdentity look; };   // kind: 0 still, 1 bends, 2 holes, 3 seen through, 4 of a scene of its own

static HybridAoAutomaticCaptureSettings settings(int kind, uint64_t world, uint64_t token) {
    HybridAoAutomaticCaptureSettings s;
    s.sourceId = world;
    if (kind) s.origin[0] = 100, s.origin[2] = -50;
    s.arenaTriangles = one(40) ? below(400) : 100000, s.arenaNodes = one(40) ? below(400) : 100000, s.arenaInstances = one(40) ? below(60) : 2048, s.maxPrimitives = one(40) ? below(60) : 512;
    s.ordering = HybridAoGpuOrdering(!one(9)), s.poseByteBudget = one(9) ? 60 * 300 : 1 << 24, s.poseVertexBudget = one(9) ? 300 : 1 << 20;
    auto& c = s.certificate;
    c.sceneToken = c.geometryRevision = token, c.maxVisits = 128, c.boundsPadding = c.distanceError = 0.005f;
    c.snapshotCertified = c.opaqueTwoSided = c.completeCoverage = c.numericsCertified = true;
    s.includeRegisteredSources = false, s.customSourcesCertified = kind == 3;
    s.trackStableSceneRevision = kind < 2;
    if (kind == 1) s.trackReactiveHistory = true, s.trackDeformedHistory = world % 2, s.reactiveHalo = 3.5f;
    if (kind == 2) {
        c.alphaCutoutCertified = true, c.transmissionCertified = world % 2;
        if (world % 3 == 0) s.resourceAlpha.enabled = true, s.resourceAlpha.maxTexels = 5000;
        else {
            auto atlas = std::make_shared<HybridAoAlphaAtlas>();
            atlas->revision = 1, atlas->certified = true, atlas->texels.assign(1000, 65280);
            s.alphaAtlas = atlas;
            s.alphaPageResolver = [](const Model&, const Material& m) -> std::optional<HybridAoAlphaPage> {
                if (m.metallic > 0.9f) return std::nullopt;
                return HybridAoAlphaPage{uint32_t(m.metallic * 500), 4, 4, 1, 1e-6f, 1e-5f, true};
            };
        }
    }
    if (kind == 4) s.receiverRegion.enabled = true, s.receiverRegion.bounds = {-5, -5, 5, 5}, s.receiverRegion.halo = 4, s.trackStableSceneRevision = false;
    s.prepareNativeOpaquePlan = one(2), s.nativeStageBytes = one(5) ? 1000 : 1 << 24, s.nativeStageWork = 1 << 24;
    if (one(30)) {
        switch (below(14)) {
        case 0: s.sourceId = 0; break;
        case 1: c.uploadVersion = 1; break;
        case 2: s.reactiveHalo = odd(2); break;
        case 3: s.trackDeformedHistory = !s.trackDeformedHistory; break;
        case 4: s.includeRegisteredSources = true; break;
        case 5: s.origin[1] = odd(3); break;
        case 6: s.quality.enabled = true; break;
        case 7: s.quality.maxProbes = 0, s.quality.enabled = true; break;
        case 8: s.ordering = HybridAoGpuOrdering(7); break;
        case 9: c.alphaCutoutCertified = !c.alphaCutoutCertified; break;
        case 10: s.alphaPageResolver = nullptr; break;
        case 11: s.resourceAlpha.enabled = !s.resourceAlpha.enabled; break;
        case 12: c.sceneToken = token + 1; break;
        case 13: s.maxPrimitives = 1025; break;
        }
    }
    return s;
}

static uint32_t scenes_made = 0, scenes_steady = 0, scenes_moved = 0, scenes_solid = 0, reasons[24];

static void picture(Card& d, HybridAoRendererCapture& c, const HybridAoAutomaticCaptureSettings& s, const std::vector<Shape>& shapes, const std::vector<Thing>& things, uint64_t token) {
    const bool began = c.begin(d, s);
    d.note("begin", {double(began), double(c.enabled()), double(c.active()), double(c.failed()), double(c.alphaTexelCount()), double(d.gone)});
    if (!began) return;
    const Model model;
    for (const Thing& t : things) {
        const Shape& q = shapes[t.shape];
        if (one(4)) c.drawn(t.id);
        d.note("draw", {double(c.beginDraw(t.id)), double(c.drawn(t.id)), double(c.drawn(t.id + 1)), double(c.drawOrdinal()), double(c.nextPoseKey())});
        if (one(300)) { c.excluded(); continue; }
        RtSourceItem i;
        i.owner = reinterpret_cast<const void*>(uintptr_t(q.owner)), i.ownerRevision = q.revision, i.primitive = q.part, i.node = one(2) ? -1 : int(q.part);
        auto& g = i.geometry;
        g.vertexBuffer = q.vertices, g.indexBuffer = q.indices, g.vertexStride = 60, g.vertexCount = q.points, g.indexCount = q.corners;
        std::copy_n(t.world, 16, i.world);
        i.hasBounds = true, i.boundsMin[0] = i.boundsMin[1] = i.boundsMin[2] = -1, i.boundsMax[0] = i.boundsMax[1] = i.boundsMax[2] = 1;
        HybridAoAlphaSource a;
        if (t.kind == 2 || t.kind == 3) {
            Material m;
            m.alpha = t.kind == 3 ? AlphaMode::Blend : AlphaMode::Mask, m.metallic = float(t.shape % 8) / 8, m.uvScale = {real(1, 1), 1};
            const auto found = c.resolveAlpha(d, model, m, t.kind == 3, 0.5f);
            alpha(d, found);
            if (found) a = *found;
            i.mask = t.kind == 3 ? gfx::kAccelMaskTransparent : gfx::kAccelMaskAlphaTested, g.opaque = false;
        }
        if (t.kind == 1) {
            RtDeformJob j;
            j.poseKey = c.nextPoseKey(), j.source = q.vertices, j.bufferVertices = q.points, j.vertexCount = q.points - q.points / 4, j.firstVertex = q.points / 4, j.sourceStorageBindable = true;
            i.deforming = true, i.poseJob = c.deform().addJob(j), g.vertexBuffer = {};
        }
        bool model_part = t.kind != 4, rigid = t.kind == 0, posed = t.kind == 1;
        if (one(2500)) {
            switch (below(16)) {
            case 0: i.owner = nullptr; break;
            case 1: i.mask = 9; break;
            case 2: g.opaque = !g.opaque; break;
            case 3: i.deformable = true; break;
            case 4: g.indexCount = 0; break;
            case 5: ++g.indexCount; break;
            case 6: g.indexType = gfx::IndexType::UInt16; break;
            case 7: g.vertexCount *= 2; break;
            case 8: g.vertexStride = 10; break;
            case 9: g.indexOffset = 1ull << below(64); break;
            case 10: i.world[below(16)] = NAN; break;
            case 11: i.world[12] = 3e6f; break;
            case 12: i.poseJob = 999, i.deforming = true; break;
            case 13: g.indexBuffer = {5}; break;
            case 14: d.buffers[q.vertices.id].computeStorageBindable = false; break;
            case 15: i.boundsMin[1] = 5; break;
            }
        }
        if (one(500)) rigid = !rigid;
        if (one(500)) posed = false;
        if (one(4000)) c.reject();
        if (one(9000)) c.invalidateModels();
        d.note("append", {double(c.append(d, i, t.id, model_part, a, t.look, rigid, posed))});
    }
    if (one(200)) ++d.fence;
    HybridAoGpuGeometrySnapshot v;
    const bool made = c.publish(d, one(100) ? token + 1 : token, v);
    const auto n = c.stats();
    ++reasons[size_t(n.rejection)], scenes_made += made, scenes_steady += n.reusedStaticRevision, scenes_moved += n.reactiveBoxes != 0, scenes_solid += n.nativeOpaquePlanReady;
    d.note("scene", {double(made), double(n.primitives), double(n.uniqueGeometry), double(n.deformed), double(n.excluded), double(n.alphaPrimitives), double(n.transmissionPrimitives), double(n.poseBytes), double(n.poseVertices),
                     double(n.alphaAtlasTexels), double(n.alphaAtlasPages), double(n.alphaSpatialPages), double(n.rejected), double(n.published), double(n.rejection), double(n.staticSceneRevision), double(n.reusedStaticRevision),
                     double(n.reactiveHistoryRevision), double(n.reactiveBoxes), double(n.reactivePoseSources), double(n.nativeOpaquePlanReady), double(n.nativeOpaqueTriangles), double(n.nativeOpaqueInstances), double(c.failed())});
    if (made) {
        d.note("about", {double(v.sourceId), double(v.submissionFence), double(v.certificate.geometryRevision), double(v.certificate.sceneToken), double(v.arenaTriangles), double(v.arenaNodes), double(v.arenaInstances), double(v.maxRefits),
                         double(v.ordering), double(v.staticSceneRevision), double(v.nativeOpaqueCandidate), double(v.receiverRegion.enabled), v.origin[0], v.origin[1], v.origin[2], double(v.alphaAtlas ? v.alphaAtlas->revision : 0)});
        for (const auto& k : v.chunks) {
            d.note("chunk", {double(k.id), double(k.geometryRevision), double(k.spatialKey), double(k.triangleCount), double(k.topologyRevision), double(k.sources.size())});
            for (const auto& q : k.sources) source(d, q);
        }
        for (const auto& k : v.instances) d.note("copy", {double(k.id), double(k.geometryId)}), d.add(k.spatialKey), d.bytes(k.world.data(), 64);
        const auto& h = v.reactiveHistory;
        d.note("moved", {double(h.world), double(h.revision), double(h.sequence), double(h.previousSequence), h.halo, double(h.count), double(h.gpuBounds), double(h.poseSources)});
        d.bytes(h.boxes.data(), h.count * sizeof h.boxes[0]);
        for (uint32_t k = 0; k < h.poseSources; ++k) d.add(v.reactivePoseInstances[k]);
    }
    one(20) ? c.invalidateModels() : void();
    c.resetScene();
}

static uint64_t scenes() {
    r.seed(3);
    Card d;
    for (int game = 0; game < 160; ++game) {
        backend(d), d.fails = one(4) ? 4 : 0;
        HybridAoRendererCapture c;
        std::vector<Shape> shapes(20 + below(200));
        for (auto& q : shapes) {
            q.points = 12 + below(200), q.corners = 3 * (1 + below(400)), q.owner = 0x1000 + below(40), q.part = 1 + below(6), q.revision = 1 + below(3);
            q.vertices = d.has(60 * q.points), q.indices = d.has(4 * q.corners);
        }
        const int kind = game % 5;
        const bool calm = !one(3);   // most things are sure
        const auto put = [&](Thing& t) {
            t.shape = below(uint32_t(shapes.size()));
            std::fill_n(t.world, 16, 0.f);
            t.world[0] = real(0.5, 2), t.world[5] = real(0.5, 2), t.world[10] = real(0.5, 2), t.world[1] = real(-0.3, 0.3), t.world[15] = 1;
            t.world[12] = real(-300, 300), t.world[13] = real(-30, 30), t.world[14] = real(-300, 300);
            t.id = 1 + below(5000);
            t.kind = kind == 1 ? (game % 4 == 1 && one(6) ? 1 : 0) : kind == 2 ? (one(3) ? 2 + below(2) : one(9) ? 1 : 0) : kind == 3 ? (one(3) ? 4 : 0) : !calm && one(40) ? 1 : 0;
            t.look = {!calm && one(200) ? 0u : 1u + below(3), below(2), below(3), below(5), below(4), below(9)};
        };
        std::vector<Thing> things(1 + below(one(4) ? 500 : 90));
        for (auto& t : things) put(t);
        // Some games have so many cameras that not all are remembered.
        const uint64_t worlds = one(3) ? 11 : 1 + below(3);
        std::vector<uint64_t> tokens(size_t(worlds), 1);
        for (int k = 0; k < 60; ++k) {
            ++d.fence, d.completed = one(60) ? d.fence : d.fence - 1, d.healthy = !one(300);
            const size_t w = size_t(k) % worlds;
            const uint64_t token = tokens[w] += one(20) ? 1 + below(3) : 1;
            if (k == 40 && one(3)) for (int e = 0; e < 125; ++e) ++d.fence, d.completed = d.fence - 1, c.begin(d, settings(0, 99, 1)), c.resetScene();
            if (!one(calm ? 2 : 3)) for (uint32_t e = below(4); e; --e) put(things[below(uint32_t(things.size()))]);
            if (one(8) && things.size() > 2) things.pop_back();
            if (one(8)) things.push_back(things[0]), things.back().world[12] += 1;
            if (one(20)) ++shapes[below(uint32_t(shapes.size()))].revision;
            picture(d, c, settings(kind, 10 + w, token), shapes, things, token);
        }
        c.shutdown(d);
        d.buffers.clear();
    }
    std::printf("%u scenes, %u same as before, %u with things that moved, %u for hardware; refused:", scenes_made, scenes_steady, scenes_moved, scenes_solid);
    for (int i = 1; i < 20; ++i) std::printf(" %u", reasons[i]);
    std::printf("\n");
    return end(d, "scenes");
}

static uint64_t cooks() {
    r.seed(4);
    Card d;
    uint32_t made = 0, kept = 0, taken = 0;
    for (int game = 0; game < 200; ++game) {
        HybridAoGeometryCooker c;
        std::vector<SdfVec3> points(9 + below(60));
        for (auto& p : points) p = {real(-20, 20), real(-20, 20), real(-20, 20)};
        std::vector<uint32_t> order(3 * (3 + below(60)));
        for (auto& i : order) i = below(uint32_t(points.size()));
        uint64_t revision = 1, topology = 1;
        std::shared_ptr<const SdfGpuBvhPacket> last;
        for (int k = 0; k < 30; ++k) {
            if (one(2)) { ++revision; for (auto& p : points) p.x += real(-0.1, 0.1); }
            if (one(12)) { topology += below(2); const uint32_t at = below(uint32_t(order.size())); order[at] = one(5) ? 999 : below(uint32_t(points.size())); }
            if (one(60)) { const uint32_t at = below(uint32_t(points.size())); points[at].y = one(2) ? NAN : 2e9; }
            std::vector<SdfTriangle> triangles(below(2));
            const size_t n = order.size() - one(30);
            const bool ok = appendHybridAoIndexedTriangles(triangles, points, std::span(order).first(n), one(20) ? below(40) : 1000);
            taken += ok, d.note("triangles", {double(ok), double(triangles.size())});
            if (!triangles.empty()) { const float x = float(triangles.back().b.x); d.bytes(&x, 4); }
            HybridAoSoftwareCertificate s;
            s.sceneToken = 1, s.geometryRevision = one(20) ? revision - 1 : revision, s.maxVisits = 64, s.boundsPadding = one(9) ? 0 : 0.01f, s.distanceError = one(9) ? 1e-7f : 0.01f;
            s.snapshotCertified = s.opaqueTwoSided = s.completeCoverage = !one(40), s.numericsCertified = true, s.uploadVersion = one(40);
            SdfVec3 origin{one(9) ? 1. : 0., one(40) ? 0.1 : 0., one(60) ? 2e6 : 0.};
            const uint64_t world = one(40) ? below(3) : 1, build = one(30) ? below(3) : 1 << 24, bytes = one(12) ? below(3000) : 1 << 24;
            const bool again = !one(5);
            const auto p = c.prepare(world, topology, triangles, origin, s, build, bytes, again);
            const auto q = c.cached(world, topology, triangles.size(), origin, s, bytes);
            made += p && p->packet != last, kept += p && p->packet == last;
            if (p) last = p->packet;
            d.note("cook", {double(p.has_value()), double(q.has_value()), double(p ? p->packet->nodes.size() : 0), double(p ? p->packet->coordinateError : 0), double(p ? p->sourceId : 0)});
            if (p) d.bytes(p->packet->nodes.data(), p->packet->nodes.size() * sizeof(SdfGpuNode));
        }
    }
    std::printf("%u trees, %u kept, %u lists of triangles\n", made, kept, taken);
    return end(d, "cooks");
}

static void speed() {
    r.seed(9);
    Card d;
    std::vector<Shape> shapes(200);
    for (auto& q : shapes) q = {d.has(60 * 200), d.has(4 * 600), 200, 600, 0x1000 + below(90), 1 + below(6), 1};
    std::vector<Thing> things(400);
    for (auto& t : things) {
        t = {below(200), {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, real(-90, 90), 0, real(-90, 90), 1}, 1 + below(9999), 0, {1, 0, 0, 1, 0, 0}};
    }
    HybridAoRendererCapture c;
    double begin = 0, add = 0, publish = 0;
    const auto now = [] { return std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now().time_since_epoch()).count(); };
    for (int k = 0; k < 1000; ++k) {
        ++d.fence, d.completed = d.fence - 1;
        auto s = settings(1, 11, uint64_t(k + 1));
        s.arenaTriangles = s.arenaNodes = 200000, s.arenaInstances = 2048, s.maxPrimitives = 512, s.prepareNativeOpaquePlan = false, s.sourceId = 11, s.certificate.uploadVersion = 0;
        const double a = now();
        c.begin(d, s);
        const double b = now();
        for (const auto& t : things) {
            c.beginDraw(t.id);
            RtSourceItem i;
            const Shape& q = shapes[t.shape];
            i.owner = reinterpret_cast<const void*>(uintptr_t(q.owner)), i.ownerRevision = 1, i.primitive = q.part, i.hasBounds = true;
            i.geometry.vertexBuffer = q.vertices, i.geometry.indexBuffer = q.indices, i.geometry.vertexStride = 60, i.geometry.vertexCount = q.points, i.geometry.indexCount = q.corners;
            std::copy_n(t.world, 16, i.world);
            c.append(d, i, t.id, true, {}, t.look, true);
        }
        const double e = now();
        HybridAoGpuGeometrySnapshot v;
        c.publish(d, uint64_t(k + 1), v);
        const double f = now();
        begin += b - a, add += e - b, publish += f - e;
        c.resetScene();
    }
    SceneAoPolicy p;
    p.mode = SceneAoMode::Auto, p.certified = true;
    double sum = 0;
    const double a = now();
    for (int k = 0; k < 100000; ++k) p.samples = 1 + k % 4, sum += planSceneAo(p, 1920, 1080, true, true).width;
    std::printf("  begin %.2f us, a thing %.3f us, a scene of 400 things %.1f us, a plan %.3f us (%g)\n", begin / 1000, add / 400000, publish / 1000, (now() - a) / 100000, sum);
}

int main() {
    const uint64_t want[]{0x37d593c016b73ae9, 0xaf1a98c10e5ceb67, 0x88ebd4bcbf46cff3, 0x952bdf15078a8b75};
    const uint64_t got[]{policies(), sources(), scenes(), cooks()};
    if (std::getenv("NEMI_TIME")) speed();
    int wrong = 0;
    for (size_t i = 0; i < std::size(want); ++i)
        if (got[i] != want[i]) std::printf("part %zu: 0x%016llx\n", i, (unsigned long long)got[i]), ++wrong;
    return wrong ? 1 : 0;
}
