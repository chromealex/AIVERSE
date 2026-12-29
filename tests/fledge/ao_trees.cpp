// Trees for shadows in corners that the graphics card builds (engine/render/LumaWeaveHybridAo{GpuGeometryOwner,RegionalOwner,MortonScratch}.h;
// engine/fledge/ao_build.fdg, ao_scratch.fdg, ao_meshes.fdg, ao_regions.fdg): every call of the device and every answer is that of the old C++.
#include "engine/render/LumaWeaveHybridAoGpuGeometryOwner.h"
#include "engine/render/LumaWeaveHybridAoRegionalOwner.h"
#include "trace_device.h"
#include <chrono>
#include <cstdlib>
#include <memory>
#include <random>

using namespace nemi;
using namespace nemi::render::hybrid;

static std::mt19937 r(23);
static uint32_t below(uint32_t n) { return uint32_t(r() % n); }
static bool one(uint32_t n) { return below(n) == 0; }
static float real(double a, double b) { return float(a + (b - a) * (double(r() >> 8) / 16777216.)); }

struct Card : TraceDevice {
    HybridAoGpuQualityParams asked;                 // of the last question how good trees are
    std::vector<HybridAoGpuQualityParams> asking;   // one for each reading
    void setComputeUniforms(const void* p, size_t n) override {
        if (n == sizeof asked) std::memcpy(&asked, p, n);
        TraceDevice::setComputeUniforms(p, n);
    }
    struct BufferReading { BufferReadFn to; size_t bytes; };
    std::vector<BufferReading> bufferReadings;
    bool readBufferAsync(gfx::BufferHandle b, size_t n, BufferReadFn to) override {
        note("read buffer", {double(b.id), double(n)});
        if (!good() || !buffers.count(b.id)) return false;
        bufferReadings.push_back({std::move(to), n}), asking.push_back(asked);
        return true;
    }
    bool supportsGlesComputeResources(uint32_t, uint32_t) const override { return true; }
    bool bindComputeGeometryRead(int s, gfx::BufferHandle b, bool) override { return note("compute geometry", {double(s), double(b.id)}), good(); }
    void forget() { bufferReadings.clear(), asking.clear(); }
    HybridLightingBuffer buffer(uint32_t bytes) {
        const int before = fails;
        fails = 0;
        gfx::BufferDesc d;
        d.size = bytes, d.type = gfx::BufferType::Storage;
        const auto b = createBuffer(d);
        fails = before;
        return {b, bytes};
    }
    void next() {
        if (!::one(12)) ++fence;
        const uint32_t behind = 1 + below(3);
        if (!::one(6)) completed = std::max(completed, fence > behind ? fence - behind : 0);
        std::vector<BufferReading> later;
        std::vector<HybridAoGpuQualityParams> left;
        for (size_t at = 0; at < bufferReadings.size(); ++at) {
            auto& w = bufferReadings[at];
            if (::one(3)) {
                later.push_back(std::move(w)), left.push_back(asking[at]);
                continue;
            }
            std::vector<uint8_t> got(::one(20) ? 0 : w.bytes);
            const uint32_t kind = below(3);
            for (size_t i = 0; i + 16 <= got.size(); i += 16) {
                const float cost = real(0.5, kind == 0 ? 1.0 : 2.0), over = real(0, kind == 2 ? 0.9 : 0.1), samples = ::one(30) ? 5.f : float(std::min(asking[at].ranges[i / 16].internal, 64u));
                const float words[4]{cost, over, samples, ::one(30) ? 0.f : 1.f};
                std::memcpy(got.data() + i, words, 16);
            }
            w.to(std::move(got));
        }
        bufferReadings = std::move(later), asking = std::move(left);
    }
};

static HybridAoAlphaSource holes(uint32_t texels, bool part) {
    HybridAoAlphaSource a;
    a.enabled = true, a.certified = !one(200);
    a.width = 1 + below(4), a.height = 1 + below(4), a.offset = below(texels > 16 ? texels - 15 : 1);
    a.flags = below(8) | (part ? 8u : 0u), a.cutoff = part ? 0.f : real(0, 1), a.factor = real(0, 1);
    a.vertexAlphaWord = one(2) ? 12u : UINT32_MAX;
    for (float& f : a.uvTransform) f = real(-3, 3);
    return a;
}

static HybridAoGpuIndexedSource source(Card& d, uint32_t triangles) {
    HybridAoGpuIndexedSource s;
    s.vertexCount = 3 + below(60), s.vertexStrideWords = 15, s.vertexOffsetWords = below(4), s.firstIndex = below(5), s.indexCount = triangles * 3;
    s.firstValidVertex = below(2), s.storageBindable = true;
    s.vertices = d.buffer((s.vertexOffsetWords + s.vertexCount * 15) * 4), s.indices = d.buffer((s.firstIndex + s.indexCount) * 4);
    for (int c = 0; c < 4; ++c)
        for (int k = 0; k < 3; ++k) s.world[c * 4 + k] = real(-2, 2);
    return s;
}

static void certify(HybridAoSoftwareCertificate& c, uint64_t token) {
    c.sceneToken = one(200) ? token + 1 : token;
    c.maxVisits = 64, c.boundsPadding = 0.01f, c.distanceError = 0.02f;
    c.snapshotCertified = c.opaqueTwoSided = c.completeCoverage = c.numericsCertified = true;
}

static void tell(Card& d, const std::optional<HybridAoSoftwareScene>& s) {
    if (!s) return d.note("no scene");
    const auto& v = *s;
    d.note("scene", {double(v.nodes.handle.id), double(v.nodes.bytes), double(v.triangles.handle.id), double(v.triangles.bytes), double(v.nodeCount), double(v.triangleCount), double(v.maxVisits),
                     double(v.sceneToken), double(v.revision), v.origin[0], v.origin[1], v.origin[2], v.boundsPadding, v.distanceError, v.barycentricGuard, v.parallelGuard, double(v.submissionFence),
                     double(v.historySource), double(v.rootIndex), double(v.instances.handle.id), double(v.instances.bytes), double(v.instanceCount)});
    d.note("holes", {double(v.alphaTriangles.handle.id), double(v.alphaTriangles.bytes), double(v.alphaTexels.handle.id), double(v.alphaTexels.bytes), double(v.alphaTexelCount), double(v.alphaCutoutCertified),
                     double(v.transmissionCertified), v.transmissionTolerance, double(v.sourceId), double(v.sourceGeometryRevision), double(v.snapshotCertified + v.opaqueTwoSided + v.completeCoverage + v.numericsCertified)});
    const auto& n = v.reactiveNodes;
    d.note("boxes", {double(n.world), double(n.sequence), double(n.submissionFence), double(n.count)});
    for (uint32_t i = 0; i < n.count; ++i) d.add(n.leaves[i]);
}

static uint64_t end(Card& d, const char* what) {
    std::printf("%s %016llx of %llu calls\n", what, (unsigned long long)d.hash, (unsigned long long)d.calls);
    return d.hash;
}

static uint64_t meshes(int fails) {
    r.seed(23 + uint32_t(fails));
    Card d;
    uint32_t good = 0;
    for (int game = 0; game < 60; ++game) {
        HybridAoGpuGeometryOwner owner;
        d.dice = uint32_t(game * 7919 + fails), d.healthy = true;
        d.about.backend = std::array{gfx::Backend::Metal, gfx::Backend::Vulkan, gfx::Backend::GLES3}[size_t(game % 3)];
        HybridAoGpuGeometrySnapshot v;
        v.sourceId = 5, v.certificate.geometryRevision = 1, v.topologyRevision = 1;
        const auto shape = [&] {
            v.sources.clear();
            for (uint32_t i = 1 + below(4); i; --i) v.sources.push_back(source(d, 1 + below(one(4) ? 900 : 30)));
        };
        shape();
        for (int k = 0; k < 60; ++k) {
            d.next(), d.fails = fails;
            const uint64_t token = uint64_t(k + 1);
            if (one(2)) ++v.certificate.geometryRevision;
            if (one(9)) shape(), ++v.topologyRevision, ++v.certificate.geometryRevision;
            if (one(15)) v.ordering = v.ordering == HybridAoGpuOrdering::Morton ? HybridAoGpuOrdering::SourceOrder : HybridAoGpuOrdering::Morton;
            if (one(20)) v.origin[0] = real(-5, 5), ++v.certificate.geometryRevision;
            if (one(30)) v.sourceId = 5 + below(2);
            v.maxRefits = 3, v.submissionFence = one(90) ? 0 : d.fence;
            for (auto& s : v.sources) s.submissionFence = d.fence;
            certify(v.certificate, token);
            if (one(150)) d.healthy = false;
            const uint64_t memory = one(6) ? 3000 + below(200000) : 4000000, work = one(9) ? below(60000) : 100000000;
            const auto s = owner.publish(d, v, token, memory, work);
            good += s.has_value(), tell(d, s);
            const auto n = owner.stats();
            d.note("stats", {double(owner.status()), double(owner.bytes()), double(n.operation), double(n.logicalWork), double(n.allocatedBytes), double(n.triangles), double(n.nodes), double(n.mergeRounds), double(n.refits)});
            d.note("may go", {double(owner.canShutdown(d.completed)), double(owner.canShutdown(UINT64_MAX))});
            d.healthy = true;
            if (one(12)) owner.trimCompleted(below(100000), d.completed), d.note("left", {double(owner.bytes())});
            if (one(40)) owner.shutdownAfterGpuIdle();
        }
        owner.shutdownAfterGpuIdle();
        for (const auto& s : v.sources) d.destroyBuffer(s.vertices.handle), d.destroyBuffer(s.indices.handle);
        d.note("gone", {double(owner.bytes()), double(owner.status())});
    }
    d.note("made", {double(good)});
    return end(d, "meshes");
}

struct Part {
    HybridAoGpuChunk chunk;
    bool moved = true;
};

static uint64_t regions(int fails, int from) {
    r.seed(23 + uint32_t(fails));
    Card d;
    uint32_t good = 0;
    double sum[8]{};
    for (int game = from; game < 160; game += 2) {
        HybridAoRegionalOwner owner;
        d.dice = uint32_t(game * 7919 + fails), d.healthy = true;
        d.about.backend = std::array{gfx::Backend::Metal, gfx::Backend::Vulkan, gfx::Backend::GLES3}[size_t(game % 3)];
        const bool copies = game / 2 % 2, sorts = game / 4 % 2;
        bool cut = game / 8 % 2;
        const bool through = cut && game / 16 % 2;
        HybridAoGpuGeometrySnapshot v;
        v.sourceId = 9, v.certificate.geometryRevision = 1;
        v.ordering = sorts ? HybridAoGpuOrdering::Morton : HybridAoGpuOrdering::SourceOrder;
        v.quality.enabled = sorts && game % 5 != 0, v.quality.minRefits = 1 + below(2), v.quality.maxProbes = 1 + below(32);
        v.maxRefits = 1 + below(8);
        v.arenaTriangles = 400 + below(3000), v.arenaNodes = v.arenaTriangles, v.arenaInstances = copies ? 40 + below(60) : 0;
        auto atlas = std::make_shared<HybridAoAlphaAtlas>();
        atlas->certified = true, atlas->revision = 1, atlas->appendOnly = game / 32 % 2;
        atlas->texels.resize(64 + below(100));
        for (auto& t : atlas->texels) t = r();
        uint64_t next = 1;
        std::vector<Part> parts;
        const auto shape = [&](HybridAoGpuChunk& c) {
            c.sources.clear(), c.triangleCount = 0;
            for (uint32_t i = 1 + below(3); i; --i) {
                const uint32_t n = 1 + below(one(5) ? 200 : 20);
                c.sources.push_back(source(d, n)), c.triangleCount += n;
                if (cut && one(2)) c.sources.back().alpha = holes(uint32_t(atlas->texels.size()), through && one(2));
            }
            c.topologyRevision = one(9) ? 0 : ++next;
        };
        const auto add = [&] {
            Part p;
            p.chunk.id = one(300) ? 1 : 1 + below(100000), p.chunk.geometryRevision = 1, p.chunk.spatialKey = below(20);
            shape(p.chunk);
            parts.push_back(std::move(p));
        };
        for (uint32_t i = 1 + below(9); i; --i) add();
        for (int k = 0; k < 50; ++k) {
            d.next(), d.fails = fails;
            const uint64_t token = uint64_t(k + 1);
            bool changed = false;
            for (auto& p : parts) {
                if (one(4)) {
                    ++p.chunk.geometryRevision, changed = true;
                    for (auto& s : p.chunk.sources) s.world[12] += 0.1f;
                    if (one(6)) shape(p.chunk);
                }
                if (one(80)) p.chunk.spatialKey = below(20), changed = true;
            }
            if (one(10)) add(), changed = true;
            if (parts.size() > 1 && one(14)) parts.erase(parts.begin() + below(uint32_t(parts.size()))), changed = true;
            if (one(60)) v.origin[1] = real(-4, 4), changed = true;
            if (one(60)) v.sourceId = 9 + below(2), changed = true;
            if (one(70)) v.arenaTriangles = 400 + below(3000);
            if (cut && one(12)) {
                auto more = std::make_shared<HybridAoAlphaAtlas>(*atlas);
                ++more->revision;
                for (uint32_t i = 1 + below(40); i; --i) more->texels.push_back(r());
                if (one(6)) more->texels[0] ^= 1;
                atlas = more;
            }
            if (changed || one(20)) ++v.certificate.geometryRevision;
            v.chunks.clear(), v.instances.clear();
            for (auto& p : parts) {
                for (auto& s : p.chunk.sources) s.submissionFence = d.fence;
                v.chunks.push_back(p.chunk);
                if (one(12)) v.chunks.back().sources.clear();
                if (copies)
                    for (uint32_t i = 1 + (one(3) ? below(4) : 0); i; --i) {
                        HybridAoGpuInstance c;
                        c.id = p.chunk.id * 8 + i, c.geometryId = p.chunk.id, c.spatialKey = below(k < 25 ? 30 : 1);
                        if (k >= 25) c.world[12] = float(i);
                        else
                            for (int q : {0, 5, 10, 12, 13, 14, 1}) c.world[size_t(q)] = real(0.5, 2);
                        if (one(2000)) c.world[0] = c.world[1] = 0;
                        v.instances.push_back(c);
                    }
            }
            for (size_t i = v.chunks.size(); i > 1; --i) std::swap(v.chunks[i - 1], v.chunks[below(uint32_t(i))]);
            v.alphaAtlas = cut ? atlas : nullptr;
            certify(v.certificate, token);
            v.certificate.alphaCutoutCertified = cut, v.certificate.transmissionCertified = through;
            v.submissionFence = one(150) ? 0 : d.fence;
            v.reactiveHistory = {};
            if (copies && !cut && one(2)) {
                auto& h = v.reactiveHistory;
                h.world = v.sourceId, h.revision = h.sequence = token, h.halo = 1, h.gpuBounds = true;
                h.poseSources = std::min<uint32_t>(uint32_t(v.instances.size()), below(4));
                for (uint32_t i = 0; i < h.poseSources; ++i) v.reactivePoseInstances[i] = one(30) ? 3 : v.instances[i].id;
            }
            if (one(250)) d.healthy = false;
            const uint64_t memory = one(9) ? 20000 + below(400000) : 4000000, work = one(9) ? below(60000) : 100000000;
            const auto s = owner.publish(d, v, token, memory, work);
            good += s.has_value(), tell(d, s);
            const auto n = owner.stats();
            d.note("stats", {double(owner.status()), double(owner.bytes()), double(n.cachedChunks), double(n.reusedChunks), double(n.builtChunks), double(n.evictedChunks), double(n.mortonRebuiltChunks),
                             double(n.refittedChunks), double(n.mergeRounds), double(n.mortonBytes), double(n.permutationBytes), double(n.scratchBytes), double(n.scratchSlots), double(n.peakDirtyTriangles)});
            d.note("worth", {double(n.qualityProbed), double(n.qualityReceived), double(n.qualityInvalid), double(n.qualityStale), double(n.qualityRebuilt), double(n.qualityDeferred), double(n.qualityBytes)});
            d.note("more", {double(n.alphaBytes), double(n.retiredAtlasBytes), double(n.alphaAtlasUploads), double(n.activeAlphaTriangles), double(n.activeTransmissionTriangles), double(n.activeTriangles),
                            double(n.activeNodes), double(n.topNodes), double(n.activeInstances), double(n.occupiedInstances), double(n.topReused), double(n.logicalWork), double(n.allocatedBytes),
                            double(n.occupiedTriangles), double(n.occupiedNodes)});
            sum[0] += n.reusedChunks, sum[1] += n.mortonRebuiltChunks, sum[2] += n.refittedChunks, sum[3] += n.qualityReceived, sum[4] += n.qualityRebuilt, sum[5] += n.alphaAtlasUploads, sum[6] += n.topReused,
                sum[7] += s && s->reactiveNodes.count;
            d.note("may go", {double(owner.canShutdown(d.completed)), double(owner.canShutdown(UINT64_MAX))});
            d.healthy = true;
            if (one(25)) owner.trimCompleted(below(200000), d.completed), d.note("left", {double(owner.bytes())});
            if (one(60) || (one(3) && owner.status() == HybridAoPublicationStatus::Quarantined)) d.forget(), owner.shutdownAfterGpuIdle();
            if (d.buffers.size() > 3000) d.buffers.erase(d.buffers.begin());
        }
        d.forget();
        owner.shutdownAfterGpuIdle();
        d.note("gone", {double(owner.bytes()), double(owner.status()), double(d.buffers.size())});
    }
    std::printf("%u scenes; reused %.0f sorted %.0f moved %.0f answers %.0f sorted again %.0f pictures %.0f whole %.0f boxes %.0f\n", good, sum[0], sum[1], sum[2], sum[3], sum[4], sum[5], sum[6], sum[7]);
    return end(d, "regions");
}

static uint64_t rooms(int fails) {
    r.seed(23 + uint32_t(fails));
    Card d;
    for (int game = 0; game < 200; ++game) {
        HybridAoMortonScratch pool;
        d.dice = uint32_t(game * 7919 + fails), d.healthy = true;
        for (int k = 0; k < 40; ++k) {
            d.next(), d.fails = fails;
            const uint32_t n = one(9) ? 0 : 1 + below(300);
            const uint64_t most = below(60000);
            const bool sorts = one(2);
            if (one(100)) d.healthy = false;
            const bool can = pool.canPrepare(d, n, sorts, most);
            const auto* s = pool.prepare(d, n, sorts, most);
            d.note("room", {double(can), double(pool.status()), double(s ? s->raw.handle.id : 0), double(s ? s->keys[1].handle.id : 0), double(s ? s->capacity : 0), double(pool.bytes()), double(pool.slots()),
                            double(pool.canShutdown(d.completed)), double(pool.aliases({d.made}))});
            d.healthy = true;
            if (one(9)) pool.trimCompleted(below(30000), d.completed);
            if (one(30)) pool.shutdownAfterGpuIdle();
        }
        pool.shutdownAfterGpuIdle();
    }
    HybridAoGpuQualityState state;
    HybridAoGpuQualityPolicy p;
    p.enabled = true;
    for (int i = 0; i < 20000; ++i) {
        for (auto* s : {&state.baseline, &state.latest}) s->cost = real(-0.05, 2.05), s->overlap = real(-0.05, 1.05), s->samples = float(1 + below(2)), s->valid = one(20) ? 0.f : 1.f;
        p.costGrowth = real(1, 2.1), p.overlapGrowth = real(0, 1.05), p.minRefits = below(4);
        d.add(uint64_t(state.wantsRebuild(p, below(5))) | uint64_t(p.valid()) << 1 | uint64_t(state.latest.usable()) << 2 | hybridAoQualityWork(below(100)) << 3);
        const auto t = hybridAoGpuTreeLayout(i < 5000 ? uint32_t(i) : below(4100000));
        const auto q = hybridAoGpuMortonPlan(t);
        d.add(t.leaves), d.add(t.nodes), d.add(t.bytes), d.add(t.work), d.add(q.bytes), d.add(q.buildWork), d.add(q.refitWork), d.add(q.mergeRounds);
    }
    return end(d, "rooms");
}

static void times() {
    Card d;
    d.about.backend = gfx::Backend::Metal;
    HybridAoRegionalOwner owner;
    HybridAoGpuGeometrySnapshot v;
    v.sourceId = 9, v.ordering = HybridAoGpuOrdering::Morton, v.arenaTriangles = 400000, v.arenaNodes = 200000, v.arenaInstances = 4000, v.maxRefits = 100;
    for (uint32_t i = 0; i < 300; ++i) {
        HybridAoGpuChunk c;
        c.id = i + 1, c.geometryRevision = 1, c.spatialKey = below(1000), c.topologyRevision = 1;
        c.sources.push_back(source(d, 300)), c.triangleCount = 300;
        v.chunks.push_back(c);
        for (uint32_t k = 0; k < 3; ++k) {
            HybridAoGpuInstance q;
            q.id = i * 3 + k + 1, q.geometryId = i + 1, q.spatialKey = below(1000), q.world[12] = float(i);
            v.instances.push_back(q);
        }
    }
    const auto run = [&](const char* what, auto&& change) {
        double best = 1e9;
        for (int k = 0; k < 40; ++k) {
            ++d.fence, d.completed = d.fence - 1;
            change(), ++v.certificate.geometryRevision;
            certify(v.certificate, d.fence), v.certificate.sceneToken = d.fence, v.submissionFence = d.fence;
            for (auto& c : v.chunks) c.sources[0].submissionFence = d.fence;
            const auto a = std::chrono::steady_clock::now();
            const bool ok = owner.publish(d, v, d.fence, 1u << 30, 1u << 30).has_value();
            best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - a).count());
            if (!ok) std::printf("failed %d\n", int(owner.status()));
        }
        std::printf("  %-28s %8.1f us\n", what, best);
    };
    run("900 places, one moves", [&] { v.instances[below(900)].world[13] += 1; });
    run("and ten trees move", [&] {
        for (int i = 0; i < 10; ++i) ++v.chunks[size_t(i * 7)].geometryRevision;
    });
}

int main(int argc, char** argv) {
    const std::string which = argc > 1 ? argv[1] : "";
    bool ok = true;
    const auto same = [&](uint64_t got, uint64_t want) { ok &= got == want; };
    if (which.empty() || which == "meshes") same(meshes(0), 0x0a0b4c99d76a543dull), same(meshes(12), 0xf1777f7bedc7e1f0ull);
    if (which.empty() || which == "regions") same(regions(0, 0), 0xebac6ff1f832a713ull), same(regions(4, 1), 0xddf6775b684ef75full);
    if (which.empty() || which == "rooms") same(rooms(0), 0x2171b3e7c5b62249ull), same(rooms(60), 0x31497f65a8326b73ull);
    if (std::getenv("NEMI_TIME")) times();
    return ok ? 0 : 1;
}
