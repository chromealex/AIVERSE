// The light of lamps on the whole screen and what the card gets for it (engine/render/LumaWeaveScreenMetal.h, LumaWeavePagedGeometryUpload.h,
// LumaWeaveShadowGpu{Packet,Upload}.h, LumaWeaveShadowDiagnostics.h, LumaWeaveTextureRetirement.h; engine/fledge/{luma_screen,luma_send,shadow_packet}.fdg):
// the calls of the device and the answers are those of the old C++, also with spoiled lists and a card that fails.
#include "engine/render/LumaWeavePostProcess.h"
#if __has_include("engine/render/LumaScreen.cpp")
#define NEW 1
#include "engine/render/LumaScreen.cpp"
#include "engine/render/fledge/LampMaps.h"
#endif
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

static nemi::render::mat4 matrix() {
    nemi::render::mat4 m;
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
        model.nodes.resize(1), model.nodes[0].mesh = 0, model.bindWorld = {nemi::render::mat4::identity()};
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

// ---- the layer
static Card* card;
static VirtualShadowLightRegistry* maps0;
static LumaVsmGpuPacket packet0;
static Lamps* lamps0;
static uint32_t gave;
static bool make_maps(const LumaGpuInputPacket& p, uint64_t geometry, LumaVsmGpuPacket& out) { // of the lamps as they are now, which may be others than those sent
    if (one(5)) return false;
    const auto set = lamps0->maps.projections();
    const auto b = binding(*card, set, card->fence);
    ShadowVisibilityStamp stamp{1, geometry, lamps0->registry.revision(), card->fence};
    const bool ok = packLumaVsmGpuPacket(lamps0->registry, lamps0->packet, b, set, stamp, out);
    return ok;
}
constexpr int F = 40;
struct Scene {
    std::vector<std::unique_ptr<Lamps>> lamps;
    std::vector<GiGpuBvh> trees;
    std::vector<std::optional<GiCpuAlphaVisibility>> holes;
    std::vector<nemi::render::mat4> inverse, view;
    std::vector<float3> eyes;
    std::vector<int64_t> script;
};
static int lamp_now(const Scene& s, int n) { int at = 0; for (int i = 0; i <= n; ++i) if (s.script[i * F + 8] >= 0) at = int(s.script[i * F + 8]); return at; }
static Scene scene(int game, int frames) {
    Scene s;
    for (int i = 0; i < 4; ++i) s.lamps.push_back(std::make_unique<Lamps>()), lamps(*s.lamps.back(), i == 3 ? 0 : game % 7 ? 20 : 150, 1);
    for (int i = 0; i < 5; ++i) {
        std::vector<GiGpuBvhTri> t = triangles(1 + below(60));
        s.trees.push_back(GiGpuBvh::fromPackedTriangles(t));
        s.holes.emplace_back();
        if (i >= 3) s.holes.back() = leaves(triangles(1 + below(30)));
    }
    for (int i = 0; i < 3; ++i) s.view.push_back(matrix()), s.inverse.push_back(s.view.back().inverse()), s.eyes.push_back({real(-3, 3), 1, real(-3, 3)});
    int lamp = 0, tree = 0, m = 0, e = 0;
    int64_t w = 40 + below(50), h = 30 + below(40);
    const bool calm = game % 3, checked = game % 4 == 3;
    const int64_t best = checked ? 3 + below(3) : 1 + below(5);
    for (int k = 0; k < frames; ++k) {
        int64_t f[F]{};
        f[0] = k == 0 ? best : one(calm ? 30 : 6) ? int64_t(below(6)) : int64_t(-1);
        f[1] = one(calm ? 40 : 9) ? !checked && one(2) : int64_t(-1);
        f[2] = !one(30), f[3] = one(calm ? 40 : 8), f[4] = one(calm ? 30 : 5) ? 1 + below(3) : 0;
        f[5] = !one(30), f[6] = !one(30), f[7] = !one(30);
        f[8] = k == 0 || one(6) ? below(20) ? int64_t(below(3)) : int64_t(3) : int64_t(-1);
        const bool sent = k == 0 || one(checked ? 2 : 6);
        f[9] = sent ? int64_t(tree = checked || one(4) ? below(5) : below(3)) : int64_t(-1);
        f[10] = one(5) ? 0 : 1, f[11] = checked ? 1 + one(4) : one(20) ? 1 + below(2) : 0;
        f[12] = checked || one(3) ? 1000 + below(3) + 10 * (k + 1) : 0;
        if (one(12)) w = one(20) ? 0 : 40 + below(50), h = 30 + below(40);
        f[13] = w, f[14] = h, f[15] = one(40) ? 0 : 900001, f[16] = one(40) ? 0 : 900002;
        f[17] = one(calm ? 20 : 5) ? 1 + below(2) : 0, f[18] = one(calm ? 20 : 5) ? 1 + below(2) : 0;
        f[19] = one(2) ? 900003 : 0;
        if (one(4)) m = below(3);
        if (one(4)) e = below(3);
        f[20] = m, f[21] = e, f[22] = one(40), f[24] = one(40), f[25] = one(60), f[26] = k == 0 || one(50), f[28] = one(9);
        f[29] = one(12) ? 0 : 900004, f[30] = 900005, f[31] = one(12) ? 0 : 900006, f[32] = 900007, f[33] = one(9), f[34] = !one(8), f[35] = one(3);
        s.script.insert(s.script.end(), f, f + F);
    }
    return s;
}
static uint32_t lit, matched, tested;
static void say(int64_t x) { card->add(uint64_t(x)); if (std::getenv("NEMI_SAY")) std::fprintf(stderr, "say %lld\n", (long long)x); }

#ifndef NEW
bool VirtualShadowPass::buildLumaVsmGpuPacket(const Renderer3D&, const LumaGpuInputPacket& p, uint64_t geometry, LumaVsmGpuPacket& out) const { return make_maps(p, geometry, out); }
struct Behind final : PostProcess {
    gfx::PassDesc scene{};
    bool on = true, linear = true, takes = true;
    bool active() const override { return on; }
    bool linearScene() const override { return linear; }
    bool supportsLegacyLocalSurfaceLighting() const override { return takes; }
    gfx::PassDesc scenePass(const gfx::PassDesc&, int, int) override { return scene; }
    void resolve(gfx::Device&, const gfx::PassDesc&, const PostFrame&) override {}
};
static void play(Card& d, const Scene& s) {
    Behind behind;
    // The layer keeps a reference: one object, which is changed.
    LightSystem now;
    LumaWeavePostProcess l(behind, now);
    uint64_t tree = 0;
    alignas(Renderer3D) static char fake[sizeof(Renderer3D)];
    for (size_t n = 0; n < s.script.size() / F; ++n) {
        const int64_t* f = &s.script[n * F];
        lamps0 = s.lamps[size_t(lamp_now(s, int(n)))].get();
        d.next(), d.answer(false), say(-1000 - int64_t(n));
        behind.linear = f[5], behind.on = f[6], behind.takes = f[7];
        now = LightSystem{};
        if (f[4] == 1) now.add(PointLight{});
        if (f[4] >= 2) now.linearScene_ = true, now.quality_ = f[4] == 2 ? LightQuality::High : LightQuality::Low, now.staticGrid_ = {5};
        if (f[26]) say(l.initialize(d));
        if (f[1] >= 0) l.setAdaptiveBudgetEnabled(f[1]);
        if (f[0] >= 0) l.setQuality(LumaWeaveQuality(f[0]));
        l.setEnabled(f[2]), l.setStaticGridComposition(f[3]);
        if (f[12]) l.beginView(uint64_t(f[12]));
        if (f[8] >= 0) say(l.publishSources(s.lamps[size_t(f[8])]->registry, s.lamps[size_t(f[8])]->clusters));
        if (f[9] >= 0) {
            tree += uint64_t(f[10]);
            const auto& holes = s.holes[size_t(f[9])];
            if (!f[11] && !holes) say(l.publishGeometry(s.trees[size_t(f[9])], tree));
            else {
                if (f[11] == 1) say(l.requireCheckedSurfaceView(tree));
                say(holes ? l.publishFreshCheckedAlphaGeometry(*holes, tree, l.currentViewToken())
                          : l.publishFreshCheckedGeometry(s.trees[size_t(f[9])], tree, l.currentViewToken(), GiGpuBvh::kMaxPagedTriangles));
            }
        }
        if (f[35]) {
            l.acceptLocalVsmShadowPacket(reinterpret_cast<Renderer3D&>(fake));
            const auto b = l.localVsmGpuBinding();
            say(b.sidecar.id), say(b.wordBase);
        }
        const int w = int(f[13]), h = int(f[14]);
        const auto plan = l.planCheckedSurfaceReceivers(tree);
        say(plan.valid());
        behind.scene.colorTarget = {uint32_t(f[15])}, behind.scene.depthTarget = {uint32_t(f[16])};
        l.scenePass({}, w, h);
        const auto token = l.currentViewToken();
        if (f[17] == 1) say(l.setReceiverMaterial({uint32_t(f[29])}, {uint32_t(f[30])}, uint32_t(w), uint32_t(h), f[33] ? 77 : token));
        if (f[18] == 1) say(l.setReceiverSurface({uint32_t(f[31])}, {uint32_t(f[32])}, uint32_t(w), uint32_t(h), token));
        say(l.wantsMaterialReceiverPass()), say(l.wantsSurfaceReceiverPass()), say(l.allowsSunVsmMaterialReceivers()), say(l.allowsLegacyLocalVsmDirect());
        if (!f[17]) {
            const auto p = l.materialReceiverPass(w, h);
            say(p.colorTarget.id), say(p.depthTarget.id), l.materialReceiverPublished(p.colorTarget, w, h);
        }
        if (!f[18]) {
            const auto p = l.surfaceReceiverPass(w, h);
            say(p.colorTarget.id), say(p.depthTarget.id), l.surfaceReceiverPublished(p.colorTarget, w, h);
        }
        l.acceptCheckedSurfaceReceiverFrame(plan, f[34]);
        if (f[19]) l.acceptObjectMotionVectors(gfx::TextureHandle{uint32_t(f[19])});
        PostFrame frame;
        frame.viewProj = s.view[size_t(f[20])], frame.cameraPos = s.eyes[size_t(f[21])], frame.width = w + int(f[22]), frame.height = h;
        float3 lo, hi;
        l.resolve(d, {}, frame);
        const auto& r = l.stats();
        for (const bool x : {r.eligible, r.exclusive, r.composited, r.reusedPrevious, r.legacyConflict, r.materialMissing, r.gpuBusy, r.surfaceAvailable, r.materialShaded,
                             r.checkedReceiversRequested, r.checkedReceiversComplete, r.gpuCasterCompositionEncoded, r.objectVelocity, r.idle}) say(x);
        const auto& c = r.quality;
        say(c.downsample), say(c.width), say(c.height), say(c.samples), say(int64_t(c.worstCandidateEvaluations)), say(int64_t(c.maximumShadowRays)), say(int64_t(c.outputBytes));
        const auto& x = r.submission;
        for (const uint64_t v : {uint64_t(x.encoded), uint64_t(x.fenceQueued), x.serial, x.sourceRevision, x.geometryRevision, uint64_t(x.width), uint64_t(x.height), uint64_t(x.samples),
                                 uint64_t(x.maximumShadowRays), uint64_t(x.maximumCandidateEvaluations), uint64_t(x.materialShaded), uint64_t(x.gpuCasterStatusGated),
                                 uint64_t(x.gpuCasterStatusReadbackQueued), uint64_t(x.virtualShadows), uint64_t(x.shadowCountersQueued)}) say(int64_t(v));
        const auto& e = r.lastGpuCompletion;
        say(e.completed), say(e.success), say(int64_t(e.serial)), say(e.gpuCasterStatusGated), say(e.gpuCasterStatusKnown), say(e.gpuCasterStatus);
        say(int(l.quality()));
        lit += r.composited && !r.idle, matched += x.virtualShadows, tested += r.checkedReceiversComplete;
        if (l.screen().gridBounds(lo, hi))
            for (const auto [a, b] : {std::pair{lo.x, hi.x}, {lo.y, hi.y}, {lo.z, hi.z}}) say(std::bit_cast<uint32_t>(a)), say(std::bit_cast<uint32_t>(b));
        say(int64_t(l.pendingRetiredTextures())), say(int64_t(l.unfencedRetiredTextures()));
        if (f[28]) say(int64_t(l.collectRetiredTextures()));
        if (f[24]) say(l.drainRetiredAfterGpuIdle());
        if (f[25]) say(l.shutdown());
    }
    d.answer(true), d.healthy = true, d.completed = d.fence;
    d.asked.clear();
    // What is left is of no interest: the device goes too.
    const auto hash = d.hash;
    const auto calls = d.calls;
    l.pollGpu(), l.drainRetiredAfterGpuIdle(), l.shutdown();
    d.hash = hash, d.calls = calls;
}
#else
template<class T, class A> static void put(std::vector<A>& to, const std::vector<T>& from) {
    const size_t at = to.size();
    static_assert(sizeof(T) % sizeof(A) == 0);
    to.resize(at + from.size() * sizeof(T) / sizeof(A));
    if (!from.empty()) std::memcpy(to.data() + at, from.data(), from.size() * sizeof(T));
}
struct Budget { std::shared_ptr<gfx::GpuAllocationBudget> budget; gfx::Device* device; };
static std::vector<ivec4> m_head(3);
static std::vector<ShadowRow> m_rows(4096);
static std::vector<vec4> m_maps(26 * 128), m_layout(1);
static std::vector<LampMap> m_live(kLocalShadowLayers);
static std::vector<uint8_t> r_head(48), r_rows(32 * 4096), r_maps(416 * 128);
static std::vector<int64_t> m_num(12);
static const Scene* scene0;
static int64_t frame0;
static bool give(void*, int64_t geometry) {
    LumaVsmGpuPacket p;
    if (!make_maps({}, uint64_t(geometry), p)) return false;
    std::memcpy(m_head.data(), &p.header, 48), std::memcpy(r_head.data(), &p.header, 48);
    std::memcpy((void*)m_rows.data(), p.sources.data(), p.sources.size() * 32), std::memcpy(r_rows.data(), p.sources.data(), p.sources.size() * 32);
    std::memcpy(m_maps.data(), p.maps.data(), p.maps.size() * 416), std::memcpy(r_maps.data(), p.maps.data(), p.maps.size() * 416);
    const GivenLampMaps live(p.binding.frame);
    std::copy(live.maps.begin(), live.maps.end(), m_live.begin());
    m_layout[0] = layout(p.binding);
    const auto& b = p.binding;
    if (!p.stamp.valid() || !b.valid() || b.split() || b.frameFence != p.stamp.frameFence) return false;
    m_num = {int64_t(p.sources.size()), int64_t(p.maps.size()), int64_t(p.stamp.worldEpoch), int64_t(p.stamp.geometryRevision), int64_t(p.stamp.sourceRevision), int64_t(p.stamp.frameFence),
             int64_t(p.clusterGeneration), b.atlas.id, b.table.id, b.layout.width(), b.layout.height(), kLocalShadowTiles};
    return true;
}
template<class A, class T> static A arr(std::vector<T>& v) { return {reinterpret_cast<decltype(A{}.ptr)>(v.data()), int64_t(v.size() * sizeof(T) / sizeof(*A{}.ptr))}; }
static void play(Card& d, const Scene& s) {
    std::vector<LumaGpuLight> lights;
    std::vector<LumaShadowSourcePolicy> policies;
    std::vector<LampCell> cells;
    std::vector<uint32_t> list, grid, inverse, view;
    std::vector<int64_t> at, tree_at;
    std::vector<int32_t> tris, nodes;
    for (const auto& x : s.lamps) {
        const auto& p = x->packet;
        for (const int64_t v : {int64_t(lights.size()), int64_t(p.lights.size()), int64_t(cells.size()), int64_t(p.cells.size()), int64_t(list.size()), int64_t(p.candidateIndices.size()),
                                int64_t(p.sourceRevision), int64_t(p.clusterGeneration)}) at.push_back(v);
        put(lights, p.lights), put(policies, p.shadowSources), put(cells, p.cells), put(list, p.candidateIndices);
        const size_t g = grid.size();
        grid.resize(g + 16), std::memcpy(&grid[g], &p.uniforms, 64);
    }
    for (size_t i = 0; i < s.trees.size(); ++i) {
        GiGpuBvh b = s.trees[i];
        size_t logical = b.nodes.size();
        if (s.holes[i]) {
            auto p = LumaGpuAlphaPacket::build(*s.holes[i]);
            b = p->bvh_, logical = b.nodes.size();
            b.nodes.insert(b.nodes.end(), p->tail_.begin(), p->tail_.end());
        }
        for (const int64_t v : {int64_t(tris.size() / 16), int64_t(b.triangles.size()), int64_t(nodes.size() / 12), int64_t(b.nodes.size()), int64_t(logical)}) tree_at.push_back(v);
        put(tris, b.triangles), put(nodes, b.nodes);
    }
    put(inverse, s.inverse), put(view, s.view);
    std::vector<vec3> eyes;
    for (const auto e : s.eyes) eyes.push_back({e.x, e.y, e.z});
    auto script = s.script;
    Budget budget{{}, &d};
    scene0 = &s, frame0 = -1;
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    nemi_fdg_layer_game(given(luma_compose::kVertex), given(luma_compose::kFragment), given(luma_compose::kMetal), door.door(), Kernels{d},
        {[](void* u, int64_t n, bool take) -> bool {
             auto& r = *static_cast<Budget*>(u);
             if (take) { if (!r.budget) r.budget = r.device->acquireGpuAllocationBudget(); return r.budget && r.budget->reserve(size_t(n)); }
             if (r.budget) r.budget->retire(size_t(n), 0);
             return true;
         }, &budget},
        {[](void*) { ++frame0; lamps0 = scene0->lamps[size_t(lamp_now(*scene0, int(frame0)))].get(); card->next(), card->answer(false); }, nullptr},
        {[](void*, int64_t x) { say(x); }, nullptr}, {give, nullptr}, arr<fl_arr_long>(script), arr<fl_arr_LumaRow>(lights), arr<fl_arr_ShadowPolicy>(policies), arr<fl_arr_LampCell>(cells),
        arr<fl_arr_u32>(list), arr<fl_arr_u32>(grid), arr<fl_arr_u8>(lights), arr<fl_arr_u8>(cells), arr<fl_arr_u8>(list), arr<fl_arr_long>(at), arr<fl_arr_int>(tris), arr<fl_arr_int>(nodes),
        arr<fl_arr_u8>(tris), arr<fl_arr_u8>(nodes), arr<fl_arr_long>(tree_at), arr<fl_arr_u32>(inverse), arr<fl_arr_u32>(view), arr<fl_arr_vec3>(eyes), arr<fl_arr_ivec4>(m_head),
        arr<fl_arr_ShadowRow>(m_rows), arr<fl_arr_vec4>(m_maps), arr<fl_arr_LampMap>(m_live), arr<fl_arr_u8>(r_head), arr<fl_arr_u8>(r_rows), arr<fl_arr_u8>(r_maps), arr<fl_arr_long>(m_num), arr<fl_arr_vec4>(m_layout));
    d.answer(true), d.asked.clear();
}
#endif
int main(int n, char** v) {
    const int first = n > 1 ? std::atoi(v[1]) : 0, last = n > 1 ? first + 1 : 400;
    for (const int fails : {0, 30}) for (int game = first; game < last; ++game) {
        r.seed(uint32_t(game * 2 + (fails ? 1 : 0)) + 100);
        Card d;
        card = &d;
        d.fails = fails, backend(d, uint32_t(game % 11 ? game % 4 : 4));
        d.about.renderTargetFlipY = one(2);
        if (game % 13 == 5) d.fences = false;
        d.made = 1000;
        const Scene s = scene(game, 60);
        play(d, s);
        std::printf("%d/%d %016llx %llu\n", game, fails, (unsigned long long)d.hash, (unsigned long long)d.calls);
    }
    std::fprintf(stderr, "%u lit, %u with maps, %u checked\n", lit, matched, tested);
}
