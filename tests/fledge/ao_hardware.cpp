// Shadows in corners with ray tracing hardware (engine/render/LumaWeaveHybridAoNative{OpaquePlan,OpaqueOwner,OpaqueValidity,OpaqueValidation,Assist,
// AssistAdaptive,Diagnostic}.h; engine/fledge/ao_hardware.fdg, ao_ahead.fdg): the calls of the device and the answers are those of the old C++, also with
// wrong scenes, little memory, builds that take too much, answers that come late or broken, and a card that fails or is lost.
#include "engine/render/LumaWeaveHybridAoNativeAssist.h"
#include "engine/render/LumaWeaveHybridAoNativeDiagnostic.h"
#include "trace_device.h"
#include <chrono>
#include <cstdlib>
#include <random>

using namespace nemi;
using namespace nemi::render::hybrid;

static std::mt19937 r;
static uint32_t below(uint32_t n) { return uint32_t(r() % n); }
static bool one(uint32_t n) { return below(n) == 0; }
static float real(double a, double b) { return float(a + (b - a) * (double(r() >> 8) / 16777216.)); }

struct Card : TraceDevice {
    std::map<uint32_t, gfx::AccelStructureInfo> accels;
    uint32_t odd = 0;   // of so many structures one is told about wrongly
    bool supportsGlesComputeResources(uint32_t, uint32_t) const override { return true; }
    bool bindComputeGeometryRead(int s, gfx::BufferHandle b, bool) override { return note("compute geometry", {double(s), double(b.id)}), good(); }
    gfx::AccelerationStructureHandle put(bool top, uint64_t count, uint64_t limit) {
        if (!good()) return {};
        gfx::AccelStructureInfo i;
        i.topLevel = top, i.primitives = count, i.bytes = size_t(count * 100 + 50), i.buildFence = fence, i.initialBuildBytes = i.bytes + 200;
        i.state = top ? gfx::AccelState::Empty : gfx::AccelState::Encoded;
        if (limit < i.initialBuildBytes) return {};
        if (odd) {
            const uint32_t how = made * 7919 % odd;
            if (how == 0) ++i.primitives;
            if (how == 1) i.buildFence = 0;
            if (how == 2) i.state = gfx::AccelState::Failed;
            if (how == 3) i.initialBuildBytes = i.bytes - 1;
            if (how == 4) i.initialBuildBytes = size_t(limit) + 1;
        }
        accels[++made] = i;
        return {made};
    }
    gfx::AccelerationStructureHandle createBottomLevelAccel(const gfx::BottomLevelAccelDesc& d) override {
        const auto& g = *d.geometries;
        note("bottom", {double(d.geometryCount), double(d.flags), double(d.initialBuildByteLimit), double(g.vertexBuffer.id), double(g.vertexOffset), double(g.vertexStride), double(g.vertexCount),
                        double(g.indexBuffer.id), double(g.indexOffset), double(g.indexType), double(g.indexCount), double(g.opaque), double(g.positionFormat)});
        word(d.label);
        return put(false, g.indexCount / 3, d.initialBuildByteLimit);
    }
    gfx::AccelerationStructureHandle createTopLevelAccel(const gfx::TopLevelAccelDesc& d) override {
        note("top", {double(d.maxInstances), double(d.flags), double(d.initialBuildByteLimit)}), word(d.label);
        return put(true, d.maxInstances, d.initialBuildByteLimit);
    }
    bool buildTopLevelAccel(gfx::AccelerationStructureHandle h, const gfx::AccelInstance* list, uint32_t n, bool refit) override {
        note("build top", {double(h.id), double(n), double(refit)});
        for (uint32_t i = 0; i < n; ++i) bytes(list[i].transform, 48), add(list[i].userId), add(list[i].mask), add(list[i].flags), add(list[i].blas.id);
        if (accels.count(h.id) && accels[h.id].state == gfx::AccelState::Empty) accels[h.id].state = gfx::AccelState::Encoded;
        return good();
    }
    void destroyAccel(gfx::AccelerationStructureHandle h) override { note("destroy accel", {double(h.id)}), accels.erase(h.id); }
    bool accelInfo(gfx::AccelerationStructureHandle h, gfx::AccelStructureInfo& out) const override {
        const auto i = accels.find(h.id);
        if (i != accels.end()) out = i->second;
        return i != accels.end();
    }
    bool bindComputeAccel(int s, gfx::AccelerationStructureHandle h) override { return note("compute accel", {double(s), double(h.id)}), good(); }

    struct Late { BufferReadFn to; std::vector<uint8_t> data; };
    std::vector<Late> late;
    std::array<uint32_t, 4> sums{};   // of the last kernel
    void setComputeUniforms(const void* p, size_t n) override {
        if (n == 16) std::memcpy(sums.data(), p, 16);
        TraceDevice::setComputeUniforms(p, n);
    }
    bool readBufferAsync(gfx::BufferHandle b, size_t n, BufferReadFn to) override {
        note("read buffer", {double(b.id), double(n)});
        if (!good()) return false;
        // Counts as the card would give them: four that make up all rays, then what belongs to the kind of the reading.
        std::vector<uint8_t> data(::one(25) ? 16 : 32);
        uint32_t w[8]{}, left = sums[3];
        for (int i = 0; i < 3; ++i) w[i] = below(left + 1), left -= w[i];
        w[3] = left;
        const bool ahead = buffers.count(b.id) && buffers[b.id].logicalBytes != 32;
        w[4] = ahead ? sums[3] : 1, w[5] = ahead ? 0 : sums[3];
        if (!ahead && ::one(4)) w[4] = 0, w[0] = w[1] = w[2] = 0, w[3] = sums[3];
        if (::one(15)) w[below(8)] += 1;
        std::memcpy(data.data(), w, data.size());
        late.push_back({std::move(to), std::move(data)});
        return true;
    }
    HybridLightingBuffer buffer(uint64_t bytes) {
        const int before = std::exchange(fails, 0);
        gfx::BufferDesc d;
        d.size = size_t(bytes), d.type = gfx::BufferType::Storage;
        const auto b = createBuffer(d);
        fails = before;
        return {b, bytes};
    }
    void next() {
        if (!::one(12)) ++fence;
        const uint32_t behind = 1 + below(3);
        if (!::one(6)) completed = std::max(completed, fence > behind ? fence - behind : 0);
        std::vector<Late> more;
        for (auto& l : late) {
            if (::one(3)) more.push_back(std::move(l));
            else l.to(std::move(l.data));
        }
        late = std::move(more);
    }
};
static uint64_t end(Card& d, const char* what) {
    std::printf("%s %016llx of %llu calls\n", what, (unsigned long long)d.hash, (unsigned long long)d.calls);
    return d.hash;
}

static HybridAoGpuIndexedSource source(Card& d, uint32_t triangles) {
    HybridAoGpuIndexedSource s;
    s.vertexCount = 3 + below(20), s.vertexStrideWords = 3 + below(4), s.vertexOffsetWords = below(3), s.firstIndex = below(4), s.indexCount = triangles * 3, s.storageBindable = true;
    s.vertices = d.buffer((s.vertexOffsetWords + s.vertexCount * s.vertexStrideWords) * 4), s.indices = d.buffer((s.firstIndex + s.indexCount) * 4);
    return s;
}

static HybridAoGpuGeometrySnapshot models(Card& d) {
    HybridAoGpuGeometrySnapshot v;
    v.sourceId = 7, v.nativeOpaqueCandidate = true;
    auto& c = v.certificate;
    c.maxVisits = 64, c.boundsPadding = 0.01f, c.distanceError = 0.01f, c.geometryRevision = 1;
    c.snapshotCertified = c.opaqueTwoSided = c.completeCoverage = c.numericsCertified = true;
    v.staticSceneRevision = 1;
    const uint32_t n = 1 + below(one(6) ? 60 : 6);
    for (uint32_t i = 0; i < n; ++i) {
        HybridAoGpuChunk m;
        m.id = uint64_t(i + 1) * (one(2) ? 1000003u : 17u) + (uint64_t(below(5)) << 40), m.geometryRevision = m.topologyRevision = 1, m.triangleCount = 1 + below(one(9) ? 20000 : 40);
        m.sources = {source(d, m.triangleCount)}, v.arenaTriangles += m.triangleCount, v.chunks.push_back(m);
    }
    const uint32_t copies = n + below(20);
    for (uint32_t i = 0; i < copies; ++i) {
        HybridAoGpuInstance a;
        a.id = i + 1, a.geometryId = v.chunks[i < n ? i : below(n)].id;
        for (size_t k = 0; k < 3; ++k)
            for (size_t j = 0; j < 3; ++j) a.world[k * 4 + j] = (k == j ? 1.f : 0.f) + real(-0.2, 0.2);
        for (size_t j = 0; j < 3; ++j) a.world[12 + j] = real(-50, 50);
        v.instances.push_back(a);
    }
    v.arenaTriangles += below(4), v.arenaInstances = copies + below(4), v.arenaNodes = 1000;
    return v;
}
static void drop(Card& d, const HybridAoGpuGeometrySnapshot& v) {
    for (const auto& c : v.chunks)
        for (const auto& s : c.sources) d.destroyBuffer(s.vertices.handle), d.destroyBuffer(s.indices.handle);
}

// One thing that must not be so, for a scene that will be thrown away.
static void spoil(HybridAoGpuGeometrySnapshot& v) {
    auto& c = v.chunks[below(uint32_t(v.chunks.size()))];
    auto& i = v.instances[below(uint32_t(v.instances.size()))];
    switch (below(24)) {
    case 0: c.id = v.chunks[0].id; break;
    case 1: c.id = 0; break;
    case 2: c.geometryRevision = 2; break;
    case 3: c.topologyRevision = 0; break;
    case 4: ++c.triangleCount; break;
    case 5: c.sources.push_back(c.sources[0]); break;
    case 6: c.sources[0].world[below(16)] += 0.5f; break;
    case 7: c.sources[0].firstValidVertex = 1; break;
    case 8: c.sources[0].submissionFence = 0; break;
    case 9: c.sources[0].indexCount += 3; break;
    case 10: i.id += 1; break;
    case 11: i.geometryId += 5; break;
    case 12: i.world[0] = i.world[1] = i.world[2] = 0; break;
    case 13: i.world[3] = 1; break;
    case 14: v.origin[below(3)] = 1; break;
    case 15: v.arenaTriangles = below(v.arenaTriangles); break;
    case 16: v.arenaInstances = uint32_t(v.instances.size()) - 1; break;
    case 17: v.nativeOpaqueCandidate = false; break;
    case 18: v.instances.clear(); break;
    case 19: v.chunks.push_back(v.chunks[0]), v.chunks.back().id = 999; break;
    case 20: c.sources.clear(); break;
    case 21: v.certificate.completeCoverage = false; break;
    case 22: v.receiverRegion.enabled = true; break;
    default: c.sources[0].storageBindable = false;
    }
}

static HybridAoSoftwareScene software(Card& d, const HybridAoGpuGeometrySnapshot& v, uint64_t token) {
    HybridAoSoftwareScene s;
    s.nodeCount = 1 + below(200), s.triangleCount = 1 + below(200), s.maxVisits = one(20) ? 4 + below(8) : 8 + below(100), s.instanceCount = 1 + below(50);
    s.nodes = d.buffer(s.nodeCount * 48), s.triangles = d.buffer(s.triangleCount * 48), s.instances = d.buffer(s.instanceCount * 64);
    s.sceneToken = token, s.revision = 1, s.submissionFence = d.fence, s.boundsPadding = 0.1f, s.distanceError = 0.01f, s.historySource = 5;
    s.snapshotCertified = s.opaqueTwoSided = s.completeCoverage = s.numericsCertified = true;
    s.sourceId = v.sourceId, s.sourceGeometryRevision = v.certificate.geometryRevision;
    if (one(40)) s.origin[1] = 1;
    if (one(40)) s.historySource = 4 + below(4);
    if (one(40)) ++s.sourceGeometryRevision;
    if (one(40)) s.submissionFence = 1;
    return s;
}

static void backend(Card& d, int game) {
    d.about.backend = game % 2 ? gfx::Backend::Vulkan : gfx::Backend::Metal;
    d.about.rayTracing = d.about.rayTracingHardware = true;
}

static uint64_t rooms(int fails) {
    r.seed(3 + uint32_t(fails));
    Card d;
    uint32_t published = 0, reused = 0, ahead = 0, checked = 0, counted = 0, news = 0;
    for (int game = 0; game < 160; ++game) {
        d.late.clear();
        d.fails = 0, d.healthy = true, d.dice = uint32_t(game * 7919 + fails), d.odd = game % 4 == 3 ? 40 : 0;
        backend(d, game);
        if (const auto budget = d.acquireGpuAllocationBudget()) budget->setLimit(game % 5 == 4 ? 300000 : 0);
        HybridAoNativeOpaqueOwner owner;
        HybridAoNativeAssistOwner assist;
        HybridAoNativeDiagnosticOwner diagnostic;
        auto v = models(d);
        uint32_t rays = 1 + below(400);
        for (int k = 0; k < 50; ++k) {
            d.next(), d.fails = fails;
            const uint64_t token = uint64_t(k + 1);
            if (one(12)) drop(d, v), v = models(d), v.certificate.geometryRevision = v.staticSceneRevision = uint64_t(k + 2);
            if (one(12)) v.instances[0].world[12] += 1, v.staticSceneRevision = ++v.certificate.geometryRevision;
            if (one(20)) v.instances[0].world[13] += 1;   // told as if nothing had moved
            if (one(15)) v.staticSceneRevision = one(2) ? 0 : v.certificate.geometryRevision;
            v.certificate.sceneToken = token, v.submissionFence = d.fence;
            for (auto& c : v.chunks) c.sources[0].submissionFence = d.fence;
            auto asked = v;
            if (one(12)) spoil(asked);
            if (one(90)) d.healthy = false;
            const uint64_t memory = one(9) ? below(100000) : 8000000, work = one(20) ? below(5000) : 1u << 30;
            const auto s = owner.publish(d, asked, token, memory, work);
            const auto n = owner.stats();
            d.note("stats", {double(n.status), double(n.bytes), double(n.stagingBytes), double(n.buildBytes), double(n.work), double(n.blas), double(n.instances), double(n.reused), double(owner.bytes())});
            reused += n.reused;
            if (s) {
                ++published;
                d.note("scene", {double(s->tlas.id), double(s->validity.handle.id), double(s->validity.bytes), double(s->globalValidity.handle.id), double(s->globalValidity.bytes), double(s->sourceId),
                                 double(s->sceneToken), double(s->submissionFence), double(s->geometryRevision), double(s->triangles), double(s->instances)});
                if (one(10)) rays = 1 + below(one(3) ? 40000 : 400);
                const auto soft = software(d, v, token);
                const auto from = d.buffer(uint64_t(rays) * 32), to = one(40) ? from : d.buffer(uint64_t(rays) * 32);
                const float error = one(30) ? 0.001f : 0.02f, tolerance = one(40) ? -1.f : 0.01f;
                const uint64_t room = one(12) ? below(60000) : 9000000, steps = one(20) ? below(100000) : 1ull << 40;
                if (one(60)) d.healthy = false;
                bool counts = true, ok;
                if (game % 3) ok = assist.run(d, *s, soft, token, from, to, rays, error, tolerance, room, steps, &counts), ahead += ok, counted += counts;
                else ok = diagnostic.submit(d, *s, soft, token, from, to, rays, error, tolerance, room, steps), checked += ok;
                d.note("rays", {double(ok), double(counts), double(assist.bytes()), double(diagnostic.bytes())});
                for (auto b : {from, soft.nodes, soft.triangles, soft.instances}) d.destroyBuffer(b.handle);
                if (to.handle.id != from.handle.id) d.destroyBuffer(to.handle);
            }
            d.healthy = true;
            if (one(4)) assist.collect(one(2) ? UINT64_MAX : d.completed), diagnostic.collect(d.completed);
            const auto a = assist.latest(7, v.certificate.geometryRevision);
            const auto c = diagnostic.latest(7);
            news += a.valid + c.valid;
            d.note("news", {double(a.sourceId), double(a.revision), double(a.view), double(a.fence), double(a.rays), double(a.invalid), double(a.noPrefixFallback), double(a.accepted), double(a.prefixFallback), double(a.valid)});
            d.note("news", {double(c.sourceId), double(c.view), double(c.fence), double(c.revision), double(c.agreedHits), double(c.agreedMisses), double(c.conflicts), double(c.unknown), double(c.rays), double(c.valid), double(c.geometryValid)});
            if (one(15)) owner.trimCompleted(below(200000));
            if (one(20)) assist.trimCompleted(), diagnostic.trimCompleted();
            const uint64_t until = one(2) ? d.completed : UINT64_MAX;
            d.note("may go", {double(owner.canShutdown(until)), double(assist.canShutdown(until)), double(diagnostic.canShutdown(until)), double(d.acquireGpuAllocationBudget()->stats().charged())});
            if (one(60)) owner.shutdownAfterGpuIdle(), assist.shutdownAfterGpuIdle(), diagnostic.shutdownAfterGpuIdle();
        }
        owner.shutdownAfterGpuIdle(), assist.shutdownAfterGpuIdle(), diagnostic.shutdownAfterGpuIdle(), drop(d, v);
        d.note("gone", {double(d.acquireGpuAllocationBudget()->stats().charged()), double(d.buffers.size()), double(d.accels.size())});
    }
    std::printf("%u scenes, %u used again, %u ahead, %u of them counted, %u checked, %u news\n", published, reused, ahead, counted, checked, news);
    return end(d, "rooms");
}

// Single steps with numbers that may be wrong.
static uint64_t steps() {
    r.seed(77);
    Card d;
    d.fails = 20;
    std::array<uint32_t, 5> good{};
    for (int i = 0; i < 20000; ++i) {
        ++d.fence, d.completed = d.fence - 1 - (one(40) ? 0 : 1), d.healthy = !one(60);
        backend(d, i / 5);
        if (one(40)) d.about.rayTracingHardware = false;
        if (one(40)) d.about.rayTracing = false;
        if (one(40)) d.about.backend = gfx::Backend::GLES3;
        const auto size = [](uint64_t n) { return one(30) ? n - below(uint32_t(n)) : n + below(20); };
        const auto buffer = [&](uint64_t n) {
            auto b = d.buffer(size(n));
            if (one(30)) b.bytes = n;
            if (one(60)) b.handle = {};
            return b;
        };
        const gfx::ComputeHandle kernel{one(50) ? 0 : 9u}, second{one(50) ? 0 : 10u}, third{one(50) ? 0 : 11u};
        const uint32_t n = 1 + below(one(8) ? 40000 : 300);
        const uint64_t work = one(9) ? n + below(n) : 1ull << 40;
        const int kind = i % 5;
        bool ok = false;
        if (kind == 0) {
            const auto l = hybridAoNativeValidityLayout(n);
            HybridAoNativeValidityBuffers b;
            if (l.aWords || one(30)) b.a = buffer(uint64_t(l.aWords ? l.aWords : 1) * 4);
            if (l.bWords || one(30)) b.b = buffer(uint64_t(l.bWords ? l.bWords : 1) * 4);
            const auto from = buffer(uint64_t(n) * 4);
            b.global = one(30) ? from : buffer(4);
            ok = encodeHybridAoNativeValidityReduce(d, kernel, from, b, n, one(9) ? l.work - below(2) : l.work);
        } else if (kind == 1) {
            auto v = models(d);
            v.certificate.sceneToken = 3, v.submissionFence = d.fence;
            for (auto& c : v.chunks) c.sources[0].submissionFence = d.fence;
            if (one(3)) spoil(v);
            const uint64_t memory = one(9) ? below(100000) : 1u << 30, amount = one(9) ? below(20000) : 1u << 30;
            auto p = makeHybridAoNativeOpaquePlan(d, v, 3, memory, amount);
            d.note("plan", {double(p.has_value())});
            if (p) {
                d.note("plan", {double(p->sourceId), double(p->sceneToken), double(p->submissionFence), double(p->stagingBytes), double(p->stagingWork), double(p->staticSceneRevision), double(p->geometryRevision),
                                double(p->triangles), double(p->chunks.size()), double(p->instances.size())});
                for (const auto& c : p->chunks) d.note("model", {double(c.id), double(c.revision), double(c.firstTriangle), double(c.triangleCount), double(c.source.vertices.handle.id), double(c.source.indexCount)});
                for (const auto& c : p->instances) d.note("copy", {double(c.chunk), double(c.instance.userId), double(c.instance.mask), double(c.instance.flags), double(c.instance.blas.id)}), d.bytes(c.instance.transform, 48);
                HybridAoNativeOpaqueStage s{buffer(uint64_t(p->triangles) * 48), buffer(uint64_t(p->triangles) * 12), buffer(uint64_t(p->triangles) * 4)};
                if (one(30)) s.indices = s.positions;
                if (one(30)) s.validity = p->chunks[0].source.indices;
                if (one(20)) ++p->chunks[below(uint32_t(p->chunks.size()))].firstTriangle;
                if (one(20)) ++p->submissionFence;
                if (one(20)) ++p->triangles;
                ok = encodeHybridAoNativeOpaqueStage(d, kernel, second, *p, s);
            }
        } else {
            HybridAoNativeOpaquePublication s;
            s.sourceId = 7, s.sceneToken = one(40) ? 2 : 3, s.submissionFence = d.fence - (one(40) ? 1 : 0), s.geometryRevision = one(40) ? 0 : 1, s.triangles = 1 + below(300), s.instances = 1 + below(one(20) ? 1100 : 90);
            s.validity = buffer(uint64_t(s.triangles) * 4), s.globalValidity = one(40) ? s.validity : buffer(4);
            d.odd = one(5) ? 9 : 0, s.tlas = d.put(true, s.instances, 1u << 30), d.odd = 0;
            if (!one(30)) d.accels[s.tlas.id].state = gfx::AccelState::Built;
            const uint64_t bytes = uint64_t(n) * 32;
            HybridAoNativeOpaqueValidationBuffers b{buffer(bytes), buffer(bytes), buffer(bytes), buffer(bytes)};
            if (one(30)) b.hits = b.rays;
            if (one(30)) b.accepted = b.reference;
            if (kind == 2) ok = dispatchHybridAoNativeOpaqueQuery(d, kernel, s, one(40) ? 8 : 7, 3, b.rays, b.hits, n, work);
            else {
                HybridAoGpuGeometrySnapshot v;
                v.sourceId = 7, v.certificate.geometryRevision = 1;
                const auto soft = software(d, v, 3);
                const float error = one(30) ? 0.001f : 0.02f, tolerance = one(40) ? -1.f : 0.01f;
                ok = encodeHybridAoNativeOpaqueValidation(d, kernel, second, third, s, soft, 3, b, n, error, tolerance, one(9) ? uint64_t(n) * soft.visitWork() * soft.maxVisits : 1ull << 40);
            }
        }
        good[size_t(kind)] += ok;
        d.note("step", {double(kind), double(ok)});
        d.buffers.clear(), d.accels.clear();
    }
    for (int i = 0; i < 3000; ++i) {
        const uint64_t n = i < 300 ? uint64_t(i) : below(one(9) ? UINT32_MAX : 4100000);
        const uint32_t visits = below(one(9) ? 100000 : 200);
        const auto a = hybridAoNativeAssistLayout(n, visits);
        const auto c = hybridAoNativeDiagnosticLayout(n);
        const auto v = hybridAoNativeValidityLayout(uint32_t(n));
        d.note("layout", {double(a.rays), double(a.prefixVisits), double(a.bytes), double(a.work), double(c.rays), double(c.aWords), double(c.bWords), double(c.bytes), double(c.work), double(v.triangles), double(v.aWords),
                          double(v.bWords), double(v.work)});
    }
    std::printf("steps that went: %u %u %u %u %u\n", good[0], good[1], good[2], good[3], good[4]);
    return end(d, "steps");
}

// Whether the hardware is worth it.
static uint64_t trials() {
    r.seed(5);
    Card d;
    d.scopes = true;
    uint32_t chosen = 0, better = 0;
    for (int game = 0; game < 100; ++game) {
        HybridAoNativeAssistAdaptive a;
        HybridAoNativeAssistTimingKey key;
        key.source = 4, key.revision = 1, key.width = key.height = 32, key.fullWidth = key.fullHeight = 128, key.samples = 2, key.maxVisits = 64, key.viewProjection.fill(0.5f);
        double soft = 2, hard = real(1, 3);
        uint64_t view = 0;
        for (int k = 0; k < 400; ++k) {
            ++d.fence;
            if (!one(4)) d.completed = d.fence - 1 - below(3);
            view += one(60) ? below(200) : 1;
            if (one(100)) ++key.revision;
            if (one(100)) hard = real(1, 3);
            if (one(200)) key.viewProjection[3] = one(2) ? 0.5f : NAN;
            d.healthy = !one(300);
            const bool ready = a.prepare(d, key, view), ahead = a.choose(one(40) ? view + 1 : view);
            chosen += ahead;
            const bool measures = a.canMeasure() && !one(6);
            if (measures) {
                const uint64_t tag = d.gpuScopeTimingRouter().begin(d);
                if (tag) d.endGpuScope(), a.record(d, tag, one(50) ? d.fence - 1 : d.fence, view, ahead);
                if (tag && !one(20)) d.times.push_back({tag, one(30) ? -1. : (ahead ? hard : soft) * double(real(0.8, 1.2)), !one(20)});
            }
            float vp[16];
            std::fill_n(vp, 16, 0.5f);
            const auto n = a.report(4, key.revision);
            better += n.preferred;
            d.note("trial", {double(ready), double(ahead), double(measures), n.softwareMs, n.assistMs, double(n.softwareSamples), double(n.assistSamples), double(n.preferred), double(a.matchesView(vp, 128, 128)),
                             double(a.report(5, 1).preferred), double(d.gpuScopeTimingRouter().pending())});
            d.healthy = true;
        }
        a.reset(one(2) ? &d : nullptr), d.note("left", {double(d.gpuScopeTimingRouter().pending())});
    }
    std::printf("%u ahead, %u times it was better\n", chosen, better);
    return end(d, "trials");
}

static void speed() {
    Card d;
    backend(d, 0);
    r.seed(1);
    HybridAoNativeOpaqueOwner owner;
    auto v = models(d);
    while (v.chunks.size() < 40) drop(d, v), v = models(d);
    double all = 0;
    for (int k = 0; k < 20000; ++k) {
        ++d.fence, d.completed = d.fence - 1;
        v.certificate.sceneToken = uint64_t(k + 1), v.submissionFence = d.fence;
        for (auto& c : v.chunks) c.sources[0].submissionFence = d.fence;
        if (k % 10 == 0) v.staticSceneRevision = ++v.certificate.geometryRevision;
        const auto a = std::chrono::steady_clock::now();
        owner.publish(d, v, uint64_t(k + 1), 80000000, 1u << 30);
        all += std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - a).count();
    }
    std::printf("  a scene of %zu models %.1f us\n", v.chunks.size(), all / 20000);
}

int main() {
    const uint64_t a = rooms(0), b = rooms(15), c = steps(), e = trials();
    if (std::getenv("NEMI_TIME")) speed();
    return a == 0x8d74594ada94c88aull && b == 0x81f6a368a7fa96a3ull && c == 0x00952e5516a2ab50ull && e == 0x2d0562717aaf2f27ull ? 0 : 1;
}
