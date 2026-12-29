// The light of lamps on the whole screen and what the card gets for it (engine/render/LumaWeaveScreenMetal.h, LumaWeavePagedGeometryUpload.h,
// LumaWeaveShadowGpu{Packet,Upload}.h, LumaWeaveShadowDiagnostics.h, LumaWeaveTextureRetirement.h; engine/fledge/{luma_screen,luma_send,shadow_packet}.fdg):
// the calls of the device and the answers are those of the old C++, also with spoiled lists and a card that fails.
#include "engine/render/LumaWeaveClusters.h"
#include "engine/render/LumaWeaveScreenMetal.h"
#include "engine/render/VirtualShadowLightRegistry.h"
#include "trace_device.h"
#include <chrono>
#include <cstdlib>
#include <random>

using namespace nemi;
using namespace nemi::render;

static std::mt19937 r;
static uint32_t below(uint32_t n) { return uint32_t(r() % n); }
static bool one(uint32_t n) { return below(n) == 0; }
static float real(double a, double b) { return float(a + (b - a) * (double(r() >> 8) / 16777216.)); }
static float odd() {
    const float all[] = {NAN, INFINITY, -INFINITY, -1, 0, 1e30f};
    return all[below(6)];
}

struct Card : TraceDevice {
    std::vector<std::pair<BufferReadFn, size_t>> asked;
    uint32_t refused = 0;
    bool fences = true, reads = true, shared = true;
    uint64_t frame = 1;
    uint64_t gpuSubmissionFence() const override { return fences ? fence : 0; }
    uint64_t gpuCompletedFence() const override { return fences ? completed : 0; }
    uint64_t frameSerial() const override { return frame; }
    bool supportsStorageUniformCompute(uint32_t) const override { return true; }
    bool supportsStorageBufferCopy() const override { return true; }
    bool supportsComputeGeometryRead() const override { return true; }
    bool canUpdateSharedBuffers() const override { return shared; }
    bool copyStorageBufferChecked(gfx::BufferHandle a, gfx::BufferHandle b, size_t n, size_t from, size_t to) override {
        return note("copy", {double(a.id), double(b.id), double(n), double(from), double(to)}), good();
    }
    bool computeVertexStreamReadable(gfx::BufferHandle) const override { return true; }
    bool computeIndexStreamReadable(gfx::BufferHandle) const override { return true; }
    bool bindComputeGeometryRead(int s, gfx::BufferHandle b, bool i) override { return note("compute geometry", {double(s), double(b.id), double(i)}), good(); }
    bool readBufferRangeAsync(gfx::BufferHandle b, size_t at, size_t n, BufferReadFn to) override {
        if (refused == b.id && !at) return refused = 0, false; // the same question again, the other way
        refused = 0;
        note("read buffer", {double(b.id), double(at), double(n)});
        if (!reads || !good()) return refused = b.id, false;
        asked.emplace_back(std::move(to), n);
        return true;
    }
    bool readBufferAsync(gfx::BufferHandle b, size_t n, BufferReadFn to) override {
        if (refused == b.id) return refused = 0, false;
        const bool ok = readBufferRangeAsync(b, 0, n, std::move(to));
        return refused = 0, ok;
    }
    void answer(bool all) { // what comes back: what the shader writes, or nothing, or something else
        while (!asked.empty() && (all || !::one(3))) {
            auto [to, n] = std::move(asked.front());
            asked.erase(asked.begin());
            std::vector<uint8_t> bytes(::one(12) ? n / 2 : n, 0);
            const uint32_t word = ::one(3) ? 0x4c534d46u : ::one(9) ? 1u : 0x80000000u;
            if (bytes.size() == 4) std::memcpy(bytes.data(), &word, 4);
            if (bytes.size() == 32) {
                uint32_t c[8]{below(900), below(900), below(90), below(90), below(300), 0, 0, 0};
                if (::one(5)) c[below(8)] = 70000;
                std::memcpy(bytes.data(), c, 32);
            }
            to(std::move(bytes));
        }
    }
    void next() {
        ++frame;
        if (!::one(12)) ++fence;
        const uint32_t behind = 1 + below(3);
        if (!::one(6)) completed = std::max(completed, fence > behind ? fence - behind : 0);
        healthy = healthy ? !::one(150) : ::one(3);
    }
};
static uint64_t end(Card& d, const char* what) {
    std::printf("%s %016llx of %llu calls\n", what, (unsigned long long)d.hash, (unsigned long long)d.calls);
    return d.hash;
}
static void backend(Card& d, uint32_t which) { d.about.backend = which % 5 == 4 ? gfx::Backend::GLES3 : which % 2 ? gfx::Backend::Vulkan : gfx::Backend::Metal; }

// ---- pictures that wait

static uint64_t waiting() {
    r.seed(1);
    Card d;
    for (int game = 0; game < 400; ++game) {
        LumaWeaveTextureRetirement all;
        LumaWeaveGraphicsUseGate gate;
        const auto free = [&](gfx::TextureHandle t) { d.note("free", {double(t.id)}); };
        uint64_t fence = 1;
        for (int k = 0; k < 60; ++k) {
            fence += below(3);
            const uint32_t n = below(7);
            const bool room = all.prepare(n);
            d.add(room);
            for (uint32_t i = 0; room && i < n; ++i) {
                gfx::TextureHandle t{one(9) ? 0 : d.made++};
                const uint64_t at = one(20) ? 0 : fence;
                all.retire(t, at), d.add(t.id);
            }
            if (one(3)) d.add(all.collect(one(9) ? 0 : fence - below(3), free));
            if (one(40)) d.add(all.drainAfterGpuIdle(free));
            d.add(all.pendingCount()), d.add(all.unfencedCount());
            const uint32_t late = one(2) ? 0 : below(4);
            if (one(4)) gate.markUsed(one(20) ? 0 : fence - std::min<uint64_t>(late, fence));
            if (one(40)) gate.afterGpuIdle();
            d.add(gate.canRelease(fence - below(4))), d.add(gate.hasUnconfirmedWork());
        }
    }
    return end(d, "waiting");
}

// ---- a scene of lamps

struct Lamps {
    LumaWeaveRegistry registry;
    LumaWeaveClusters clusters;
    LumaGpuInputPacket packet;
    VirtualShadowLightRegistry maps;
};
static void lamps(Lamps& a, uint32_t most, uint64_t world) {
    std::vector<LumaLight> list(below(most + 1));
    for (size_t i = 0; i < list.size(); ++i) {
        LumaLight& l = list[i];
        l.key = (uint64_t(below(3)) << 32) | (i + 1);
        l.kind = LumaLightKind(below(4));
        l.position = {real(-20, 20), real(-5, 9), real(-20, 20)};
        l.direction = normalize(float3{real(-1, 1), real(-1, 1), real(-1, 1) + 0.01f});
        l.color = {real(0, 1), real(0, 1), real(0, 1)};
        l.radius = real(0.5, 14), l.intensity = real(0, 9);
        l.cosOuter = real(0.3, 0.8), l.cosInner = l.cosOuter + 0.1f;
        l.castsShadows = !one(4);
        l.shadowMode = ShadowVisibilityMode(one(3) ? below(5) : 0);
        l.virtualShadowLifetime = one(3) ? 0 : 1 + below(5);
        if (l.kind == LumaLightKind::Sphere || l.kind == LumaLightKind::Tube) l.sourceRadius = 0.2f, l.halfLength = l.kind == LumaLightKind::Tube ? 0.5f : 0.f;
    }
    a.registry.publish(list);
    a.clusters.rebuild(a.registry, {});
    a.packet = packLumaSources(a.registry, a.clusters);
    const float3 eye{real(-9, 9), 1, real(-9, 9)};
    a.maps.prepare(a.registry, eye, world, 1 + below(16));
}
static LocalShadowRasterBank::Binding binding(Card& d, const LocalShadowProjectionSet& set, uint64_t fence) {
    LocalShadowRasterBank::Binding b;
    b.layout = VirtualShadowAtlasLayout::make(int(1 + below(40)));
    gfx::TextureInfo atlas, table;
    atlas.format = one(30) ? gfx::PixelFormat::R32F : gfx::PixelFormat::Depth, atlas.depthReplay = !one(30), atlas.sampleCount = one(30) ? 4 : 1;
    atlas.width = b.layout.width() + (one(30) ? 1 : 0), atlas.height = b.layout.height();
    table.format = gfx::PixelFormat::RGBA8, table.sampleCount = 1, table.width = kLocalShadowTiles, table.height = kLocalShadowTiles + (one(30) ? 1 : 0);
    b.atlas = {++d.made}, d.textures[d.made] = atlas;
    b.table = {++d.made}, d.textures[d.made] = table;
    b.frame = set.frame, b.frameFence = one(40) ? fence + 1 : fence, b.renderTargetFlipY = one(2);
    return b;
}
static void mix(Card& d, const LumaVsmGpuPacket& p) {
    const auto data = p.serialize();
    d.bytes(data.data(), data.size()), d.add(p.sources.size()), d.add(p.maps.size());
}
static void mix(Card& d, const LumaVsmGpuBinding& b) {
    const uint64_t all[] = {b.sidecar.id, b.atlas.id, b.table.id, b.stamp.worldEpoch, b.stamp.geometryRevision, b.stamp.sourceRevision, b.stamp.frameFence,
                            b.clusterGeneration, b.sourceCount, b.mapCount, b.bytes, b.wordBase, b.counterWord};
    for (const uint64_t x : all) d.add(x);
}
static void mix(Card& d, const LumaVsmCounterReport& c) {
    d.add(c.serial), d.add(c.maximumEvaluations), d.add(c.stamp.frameFence), d.add(c.available), d.bytes(&c.counters, 32);
}

static uint64_t packets(int fails) {
    r.seed(5 + uint32_t(fails));
    Card d;
    uint32_t packed = 0, fit = 0, sent = 0, counted = 0;
    for (int game = 0; game < 260; ++game) {
        d.fails = fails, d.healthy = true, backend(d, uint32_t(game));
        Lamps a;
        LumaVsmGpuUpload up;
        LumaVsmCounterReadbacks counts;
        uint64_t serial = 0;
        for (int k = 0; k < 14; ++k) {
            d.next();
            if (k == 0 || one(3)) lamps(a, game % 9 ? 24 : 400, 1 + below(2));
            const auto set = a.maps.projections();
            auto b = binding(d, set, d.fence);
            const uint64_t geometry = 1 + below(3);
            ShadowVisibilityStamp stamp{1, geometry, a.registry.revision(), d.fence};
            if (one(30)) stamp.sourceRevision += below(2);
            LumaGpuInputPacket now = a.packet;
            if (one(20) && !now.lights.empty()) now.lights[below(uint32_t(now.lights.size()))].positionRadius.x += 1.f;
            if (one(20) && !now.shadowSources.empty()) ++now.shadowSources[below(uint32_t(now.shadowSources.size()))].lifetime;
            auto views = set;
            if (one(20)) views.projections[below(16)].farPlane += 0.5f;
            LumaVsmGpuPacket p;
            const bool ok = packLumaVsmGpuPacket(a.registry, now, b, views, stamp, p);
            d.add(ok), packed += ok;
            if (!ok) continue;
            mix(d, p);
            if (one(3)) { // something in it is not as it was
                const uint32_t which = below(9), at = below(uint32_t(p.sources.size())), map = below(uint32_t(p.maps.size())), word = below(4);
                if (which == 0) p.header.counts[word] ^= 1u << below(12);
                if (which == 1) p.header.worldGeometry[word] ^= 1;
                if (which == 2) p.sources[at].identity[word] ^= 1;
                if (which == 3) p.sources[at].route[word] ^= 1u << below(3);
                if (which == 4) p.sources[at].route[1] = below(4);
                if (which == 5) p.maps[map].position.x = one(2) ? p.maps[map].position.x + 0.01f : NAN;
                if (which == 6) p.maps[map].faces[below(6)].params.w += 1;
                if (which == 7) p.maps.push_back(p.maps[0]);
                if (which == 8) p.maps[map].faces[below(6)].up.w = -0.0f;
            }
            const bool same = p.matches(now, geometry, d.fence);
            d.add(same), fit += same;
            const bool diagnostics = !one(3);
            const bool gone = up.publish(d, p, now, geometry, diagnostics);
            d.add(gone), sent += gone;
            const auto bound = up.bindingForFrame(d, one(9) ? 77 : now.sourceRevision, now.clusterGeneration, geometry);
            mix(d, bound);
            const uint64_t most = one(9) ? 0 : 1800 + below(2000);
            counted += counts.queue(d, bound, one(20) ? 0 : ++serial, most);
            d.answer(false);
            if (one(2)) counts.collect(d);
            mix(d, counts.latest()), d.add(counts.dropped());
            if (one(12)) up.revoke();
            if (one(4)) up.collect(d);
            if (one(9)) d.add(up.canRelease()), d.add(up.shutdown());
            if (one(20)) d.answer(true), counts.clear();
        }
        d.answer(true), d.completed = d.fence, d.healthy = true;
        d.add(up.shutdown());
        d.asked.clear();
    }
    std::printf("%u packed, %u fit, %u sent, %u counted: ", packed, fit, sent, counted);
    return end(d, "packets");
}

// ---- triangles

static std::vector<GiGpuBvhTri> triangles(uint32_t n) {
    std::vector<GiGpuBvhTri> out(n);
    for (auto& t : out) {
        const float x = real(-9, 9), y = real(-3, 3), z = real(-9, 9);
        t.a = {x, y, z, 0}, t.b = {x + real(0.1, 1), y, z, 0}, t.c = {x, y + 1, z + real(0, 1), 0}, t.albedo = {real(0, 1), 0.5f, 0.2f, 0};
    }
    return out;
}
static GiGpuBvh changed(GiGpuBvh b) {
    if (one(3)) {
        for (uint32_t i = below(6); i--;) {
            const uint32_t at = below(uint32_t(b.triangles.size()));
            b.triangles[at].albedo.x = real(0, 1);
        }
        return b;
    }
    return GiGpuBvh::fromPackedTriangles(triangles(1 + below(one(5) ? 3000 : 90)));
}
static uint64_t pages(int fails) {
    r.seed(9 + uint32_t(fails));
    Card d;
    uint32_t sent = 0, again = 0, made = 0;
    for (int game = 0; game < 220; ++game) {
        d.fails = fails, d.healthy = true, backend(d, uint32_t(game) * 2 + uint32_t(game % 3 == 1));
        LumaWeavePagedGeometryUpload up;
        GiGpuBvh bvh = GiGpuBvh::fromPackedTriangles(triangles(1 + below(200)));
        for (int k = 0; k < 40; ++k) {
            d.next();
            if (one(60)) d.fences = !d.fences;
            d.shared = !one(40);
            if (!one(5)) bvh = changed(bvh);
            if (one(4)) {
                const uint32_t tris = one(20) ? 0 : 1 + below(3000), nodes = 1 + below(2 * tris + 10), more = below(40);
                const int how = int(below(8));
                made += up.publishGpuRefit(d, tris, nodes, [&](gfx::BufferHandle a, gfx::BufferHandle b, gfx::BufferHandle c) -> bool {
                    d.note("make", {double(a.id), double(b.id), double(c.id)});
                    if (how == 0) throw std::runtime_error("no");
                    return how != 1;
                }, more);
            } else if (one(30)) {
                GiGpuBvh wrong = bvh;
                wrong.nodes[0].meta[0] = 4000000;
                d.add(up.publish(d, wrong));
            } else sent += up.publish(d, bvh);
            const auto& s = up.stats();
            const uint64_t all[] = {s.bytes, s.regions, s.triangleBytes, s.nodeBytes, s.residentCapacityBytes, s.full, s.reusedActive, s.gpuRefit,
                                    up.triangles().id, up.nodes().id, up.status().id, up.ready(), up.gpuRefitActive(), up.residentCapacityBytes()};
            for (const uint64_t x : all) d.add(x);
            again += s.reusedActive;
            if (one(3)) up.markRead(d);
            if (one(50)) up.afterGpuIdle();
            if (one(50)) d.add(up.shutdown());
        }
        d.fences = true, up.afterGpuIdle();
        d.add(up.shutdown()), d.add(d.buffers.size());
        d.buffers.clear();
    }
    std::printf("%u sent, %u again, %u made: ", sent, again, made);
    return end(d, "pages");
}

// ---- the screen

static mat4 matrix() {
    mat4 m;
    for (float& x : m.m) x = real(-2, 2);
    return m;
}
struct Body { // a thing whose corners a kernel moves
    Model model;
    ModelDraw draw;
    Body(Card& d) {
        const auto buffer = [&](size_t n, gfx::BufferType type) {
            d.buffers[++d.made] = {n, 1, true};
            (void)type;
            return gfx::BufferHandle{d.made};
        };
        model.vb = buffer(30 * sizeof(ModelVertex), gfx::BufferType::Vertex), model.ib = buffer(30 * 4, gfx::BufferType::Index);
        model.nodes.resize(1), model.nodes[0].mesh = 0, model.bindWorld = {mat4::identity()};
        model.meshes.resize(1), model.materials.resize(1);
        Primitive p;
        p.indexCount = p.vertexCount = 3 * (1 + below(9));
        model.meshes[0].primitives.push_back(p);
        draw.model = &model, draw.vertexOverride = buffer(30 * sizeof(ModelVertex), gfx::BufferType::Storage), draw.vertexOverrideCount = 30;
    }
};
static std::optional<GiCpuAlphaVisibility> leaves(std::vector<GiGpuBvhTri> tris) {
    std::vector<GiCpuAlphaTriangle> cover(tris.size());
    for (auto& c : cover)
        if (one(2)) c.image = 0, c.uv = {float2{0, 0}, float2{1, 0}, float2{0, 1}};
    GiCpuAlphaImage image;
    image.filter = GiCpuAlphaFilter::Trilinear;
    image.levels = {{2, 1, {0, 255}}, {1, 1, {uint8_t(below(256))}}};
    return GiCpuAlphaVisibility::build(std::move(tris), std::move(cover), {image});
}
static uint64_t screens(int fails) {
    r.seed(13 + uint32_t(fails));
    Card d;
    uint32_t drawn = 0, exact = 0, mapped = 0, special = 0, done = 0, shown = 0, split = 0;
    for (int game = 0; game < 400; ++game) {
        d.fails = fails, d.healthy = d.fences = d.reads = true, backend(d, uint32_t(game % 11 ? game % 4 : 4));
        d.about.renderTargetFlipY = one(2), d.about.clipDepthZeroToOne = one(2);
        if (game % 13 == 5) d.fences = false;
        if (game % 26 == 5) d.reads = false;
        d.shared = game % 17 != 3;
        LumaWeaveScreenMetal s;
        LumaScreenSettings set;
        set.exact = game % 3 == 0;
        set.maxPixels = one(4) ? 64 + below(4000) : 16384;
        set.maxSamples = 1 + below(8);
        if (one(9)) set.maxCandidateEvaluations = 64 + below(4000000);
        const uint32_t field = below(6);
        if (one(30)) (&set.maxHistoryWeight)[field] = odd();
        if (one(40)) set.maxPixels = one(2) ? 63 : 90000000;
        if (one(5)) s.setExactShadowDownsample(2);
        const bool ready = s.initialize(d, set);
        d.add(ready), d.add(s.ready()), d.add(s.pbrAvailable()), d.add(s.exactShadowDownsample());
        if (!ready && !one(5)) continue;
        s.setVirtualShadowDiagnostics(!one(3));
        Lamps a;
        lamps(a, game % 7 ? 20 : 200, 1);
        GiGpuBvh bvh = GiGpuBvh::fromPackedTriangles(triangles(1 + below(60)));
        Body body(d);
        uint64_t revision = 0, scene = 1;
        mat4 inverse = matrix(), view = matrix();
        float3 eye{1, 2, 3};
        const std::array<uint32_t, 5> pictures{++d.made, ++d.made, ++d.made, ++d.made, ++d.made};
        for (int k = 0; k < 40; ++k) {
            d.next();
            d.answer(false);
            if (one(60)) s.setExactShadowDownsample(1 + below(3));
            if (one(5)) inverse = matrix(), view = matrix();
            if (one(3)) eye = {eye.x + real(-1.2, 1.2), eye.y, eye.z};
            const auto end = s.poll();
            const uint64_t ended[] = {end.completed, end.success, end.serial, end.gpuCasterStatusGated, end.gpuCasterStatusKnown, end.gpuCasterStatus};
            for (const uint64_t x : ended) d.add(x);
            done += end.success;
            if (k == 0 || one(6)) {
                if (one(2)) lamps(a, 20, 1);
                LumaGpuInputPacket p = a.packet;
                if (one(12)) {
                    const uint32_t which = below(8), at = below(uint32_t(p.cells.size()));
                    if (which == 0) p.cells[at].first = 4000000000u;
                    if (which == 1) p.uniforms.dims[below(3)] += 1;
                    if (which == 2) p.uniforms.limits[below(2)] += 1;
                    if (which == 3) p.uniforms.cellSize.y = odd();
                    if (which == 4) p.uniforms.origin.z = odd();
                    if (which == 5 && !p.candidateIndices.empty()) p.candidateIndices[0] = 5000;
                    if (which == 6) p.cells.clear();
                    if (which == 7) p.uniforms.cellSize.w = 0;
                }
                d.add(s.setSources(p));
            }
            if (k == 0 || one(4)) {
                if (!one(5)) ++revision;
                if (!one(4)) bvh = changed(bvh);
                const uint32_t which = below(6);
                const uint64_t token = one(20) ? 0 : scene;
                if (which < 2) d.add(s.setGeometry(bvh, revision));
                if (which == 2) d.add(s.setGeometry(bvh, revision, GiGpuBvh::kMaxPagedTriangles));
                if (which == 3)
                    if (const auto holes = leaves(triangles(1 + below(30)))) d.add(s.setAlphaGeometry(*holes, revision, token));
                if (which >= 4) {
                    std::vector<GiGpuVertexCasterRange> ranges;
                    d.add(appendGiGpuVertexOverrideCasters(d, body.draw, ~0u, scene, ranges, 1000));
                    const auto prefix = triangles(below(9));
                    if (which == 4 || prefix.empty()) d.add(s.setGpuCasterGeometry(prefix, ranges, revision, token));
                    else {
                        std::vector<GiCpuAlphaTriangle> cover(prefix.size());
                        cover[0].image = 0, cover[0].uv = {float2{0, 0}, float2{1, 0}, float2{0, 1}};
                        GiCpuAlphaImage image;
                        image.levels = {{1, 1, {200}}};
                        const std::vector<std::shared_ptr<const GiCpuAlphaImage>> images{std::make_shared<const GiCpuAlphaImage>(image)};
                        size_t total = prefix.size();
                        for (const auto& x : ranges) total += x.indexCount / 3;
                        const auto tail = LumaGpuAlphaPacket::buildFixed(cover, images, total, prefix);
                        d.add(bool(tail));
                        if (tail) d.add(s.setGpuCasterGeometry(prefix, ranges, revision, token, 1000, {}, {}, &*tail));
                    }
                }
            }
            if (one(3)) {
                const auto maps = a.maps.projections();
                const auto b = binding(d, maps, d.fence);
                LumaVsmGpuPacket p;
                if (packLumaVsmGpuPacket(a.registry, a.packet, b, maps, {1, s.geometryRevision(), a.registry.revision(), d.fence}, p)) d.add(s.stageVirtualShadowPacket(p));
            }
            if (k == 0 || one(9)) {
                const uint32_t w = one(20) ? 0 : 1 + below(90), h = 1 + below(70);
                d.add(s.resize(w, h));
            }
            if (one(30)) s.invalidateHistory();
            if (one(30)) s.revokeVirtualShadowPacket();
            LumaWeaveScreenMetal::SurfaceInputs surface;
            if (!one(3)) surface = {{pictures[0]}, {pictures[1]}, {pictures[2]}};
            if (one(30)) surface.depth = {};
            const uint32_t samples = set.exact && !one(4) ? 0 : one(20) ? below(12) : 1 + below(set.maxSamples), seed = r();
            const gfx::TextureHandle moves{one(2) ? pictures[4] : 0};
            const float3 from = one(50) ? float3{odd(), 0, 0} : eye;
            const gfx::TextureHandle depth{one(40) ? 0 : pictures[3]};
            const uint32_t wide = 200 + below(2);
            const auto x = s.dispatch(depth, wide, 100, inverse, view, from, samples, seed, surface, moves, one(30) ? 9 : scene);
            const uint64_t all[] = {x.encoded, x.fenceQueued, x.serial, x.sourceRevision, x.geometryRevision, x.width, x.height, x.samples, x.maximumShadowRays,
                                    x.maximumCandidateEvaluations, x.materialShaded, x.gpuCasterStatusGated, x.gpuCasterStatusReadbackQueued, x.virtualShadows, x.shadowCountersQueued};
            for (const uint64_t v : all) d.add(v);
            drawn += x.encoded, exact += x.encoded && !samples, mapped += x.virtualShadows, special += x.encoded && (x.gpuCasterStatusGated || s.alphaGeometryActive());
            split += x.encoded && !samples && s.exactShadowDownsample() == 2;
            const auto now = s.encodedOutput(one(9) ? 3 : x.serial);
            const bool fits = s.canReuseConfirmedFor(view, eye);
            const auto last = s.confirmedOutput();
            shown += last.valid();
            float3 low{}, high{};
            const bool box = s.gridBounds(low, high);
            const uint64_t facts[] = {now.id, fits, last.id, box, s.busy(), s.confirmedShaded(), s.sourceRevision(), s.clusterGeneration(), s.geometryRevision(), s.pagedGeometryActive(),
                                      s.gpuCasterGeometryActive(), s.alphaGeometryActive(), s.reliefGeometryActive(), s.geometryCurrentForScene(scene), s.sourceCount(), s.worstCandidates(),
                                      s.worstShadowCasters(), s.width(), s.height(), s.pendingRetiredTextures(), s.unfencedRetiredTextures(), s.gpuCasterSourcesSupported(true, true)};
            for (const uint64_t v : facts) d.add(v);
            d.bytes(&low, 12), d.bytes(&high, 12), mix(d, s.virtualShadowCounters()), d.add(s.droppedVirtualShadowCounterReadbacks());
            if (x.encoded && !x.fenceQueued) {
                const uint64_t which = x.serial + (one(9) ? 1 : 0);
                d.add(s.confirmExternalCompletion(which, !one(5)));
            }
            if (one(12)) d.add(s.collectRetiredTextures());
            if (one(60)) d.add(s.drainRetiredAfterGpuIdle());
            if (one(90)) d.add(s.shutdown());
        }
        d.answer(true), d.healthy = true, d.completed = d.fence;
        s.poll();
        s.drainRetiredAfterGpuIdle();
        d.add(s.shutdown());
        d.asked.clear(), d.refused = 0;
        d.buffers.clear(), d.textures.clear();
    }
    std::printf("%u drawn, %u exact, %u split, %u with maps, %u for one frame, %u done, %u shown: ", drawn, exact, split, mapped, special, done, shown);
    return end(d, "screens");
}

static void speed() {
    using Clock = std::chrono::steady_clock;
    const auto us = [](Clock::time_point from, int n) { return std::chrono::duration<double, std::micro>(Clock::now() - from).count() / n; };
    r.seed(3);
    Card d;
    d.about.backend = gfx::Backend::Metal;
    Lamps a;
    lamps(a, 400, 1);
    const auto set = a.maps.projections();
    const LocalShadowRasterBank::Binding b = [&] {
        LocalShadowRasterBank::Binding x;
        x.layout = VirtualShadowAtlasLayout::make(8), x.atlas = {1}, x.table = {2}, x.frame = set.frame, x.frameFence = 1;
        return x;
    }();
    LumaVsmGpuPacket p;
    auto t = Clock::now();
    bool ok = true;
    for (int i = 0; i < 2000; ++i) ok &= packLumaVsmGpuPacket(a.registry, a.packet, b, set, {1, 1, a.registry.revision(), 1}, p);
    std::printf("maps of %zu lamps %d: %.2f us; ", a.packet.lights.size(), int(ok), us(t, 2000));
    LumaWeavePagedGeometryUpload up;
    GiGpuBvh bvh = GiGpuBvh::fromPackedTriangles(triangles(8000));
    up.publish(d, bvh);
    t = Clock::now();
    for (int i = 0; i < 100; ++i) up.publish(d, bvh);
    std::printf("the same 8000 triangles: %.1f us; ", us(t, 100));
    struct Quiet : Card {
        void setComputeUniforms(const void*, size_t) override {}
        void setComputeBuffer(int, gfx::BufferHandle) override {}
        void setComputeTexture(int, gfx::TextureHandle) override {}
        bool bindComputeStorageTexture(int, gfx::TextureHandle) override { return true; }
        bool beginCompute(gfx::ComputeHandle) override { return true; }
        void endCompute() override {}
        bool dispatchChecked(uint32_t, uint32_t) override { return true; }
    } q;
    q.about.backend = gfx::Backend::Metal;
    LumaWeaveScreenMetal s;
    ok = s.initialize(q) && s.setSources(a.packet) && s.setGeometry(GiGpuBvh::fromPackedTriangles(triangles(100)), 1) && s.resize(64, 64);
    const mat4 m = matrix();
    t = Clock::now();
    for (int i = 0; i < 100000; ++i) ++q.fence, ++q.frame, q.completed = q.fence - 1, s.poll(), ok &= s.dispatch({5}, 64, 64, m, m, {1, 2, 3}, 1, 7, {{6}, {7}, {8}}).encoded;
    std::printf("a frame %d: %.2f us\n", int(ok), us(t, 100000));
    q.completed = q.fence, s.poll(), s.shutdown();
    d.completed = d.fence, up.shutdown();
}

int main() {
    const bool ok[] = {waiting() == 0xd953adb7b9562bdd, packets(0) == 0xb301be26684d3ab0, packets(40) == 0xd8870a115a76bdf0, pages(0) == 0x8e024a2014635385,
                       pages(40) == 0x26baa947da54f029, screens(0) == 0xf050d1cd36ab54ba, screens(25) == 0x147c5e81984c9871};
    if (std::getenv("NEMI_TIME")) speed();
    int wrong = 0;
    for (const bool x : ok) wrong += !x;
    std::printf("%d of 7 parts differ\n", wrong);
    return wrong != 0;
}
