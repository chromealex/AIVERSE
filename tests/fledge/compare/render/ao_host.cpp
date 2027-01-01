#if __has_include("engine/render/LumaScreen.cpp")
#define NEW 1
#include "engine/render/LumaWeaveHybridAoComposite.h"
#include "engine/render/LumaWeaveHybridAoGpuGeometryOwner.h"
#include "engine/render/LumaWeaveHybridAoRegionalOwner.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"
#else
#include "engine/render/HybridAoSceneHost.h"
#endif
#include "engine/render/HybridAoScenePolicy.h"
#include "engine/render/Math3D.h"
#include "trace_device.h"
#include <cstdlib>
#include <random>
using namespace nemi;
using namespace nemi::render;
using namespace nemi::render::hybrid;

static std::mt19937 r;
static uint32_t below(uint32_t n) { return uint32_t(r() % n); }
static bool one(uint32_t n) { return below(n) == 0; }
static float real(double a, double b) { return float(a + (b - a) * (double(r() >> 8) / 16777216.)); }

struct Card : TraceDevice {
    std::map<uint32_t, gfx::AccelStructureInfo> accels;
    uint32_t odd = 0;
    HybridAoGpuQualityParams asked;
    size_t last = 0;
    std::array<uint32_t, 4> sums{};
    std::vector<uint64_t> tags;
    std::vector<uint64_t> done_tags;
    gfx::TextureTableCaps tables{true, 512, ""};
    gfx::TextureTableCaps textureTableCaps() const override { return tables; }
    bool exact = true;
    bool bindComputeTextureTable(gfx::TextureTableHandle t) override { return note("compute table", {double(t.id)}), good(); }
    bool useComputeBuffers(const gfx::BufferHandle* b, uint32_t n) override { return note("use buffers", {double(n)}), bytes(b, n * 4), good(); }
    bool supportsGlesComputeResources(uint32_t, uint32_t) const override { return true; }
    bool bindComputeGeometryRead(int s, gfx::BufferHandle b, bool) override { return note("compute geometry", {double(s), double(b.id)}), good(); }
    gfx::AccelerationStructureHandle put(bool top, uint64_t count, uint64_t limit) {
        if (!good()) return {};
        gfx::AccelStructureInfo i;
        i.topLevel = top, i.primitives = count, i.bytes = size_t(count * 100 + 50), i.buildFence = fence, i.initialBuildBytes = i.bytes + 200;
        i.state = top ? gfx::AccelState::Empty : gfx::AccelState::Encoded;
        if (limit < i.initialBuildBytes) return {};
        if (odd && made * 7919 % odd == 0) i.state = gfx::AccelState::Failed;
        accels[++made] = i;
        return {made};
    }
    gfx::AccelerationStructureHandle createBottomLevelAccel(const gfx::BottomLevelAccelDesc& d) override {
        const auto& g = *d.geometries;
        note("bottom", {double(d.geometryCount), double(d.flags), double(d.initialBuildByteLimit), double(g.vertexBuffer.id), double(g.vertexOffset), double(g.vertexStride), double(g.vertexCount),
                        double(g.indexBuffer.id), double(g.indexOffset), double(g.indexType), double(g.indexCount), double(g.opaque), double(g.positionFormat)});
        return put(false, g.indexCount / 3, d.initialBuildByteLimit);
    }
    gfx::AccelerationStructureHandle createTopLevelAccel(const gfx::TopLevelAccelDesc& d) override {
        note("top", {double(d.maxInstances), double(d.flags), double(d.initialBuildByteLimit)});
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
    bool beginGpuScope(uint64_t tag) override {
        if (!scopes || ::one(30)) return false;
        return note("begin scope", {double(tag)}), tags.push_back(tag), true;
    }
    struct Late { BufferReadFn to; std::vector<uint8_t> data; };
    std::vector<Late> late;
    void setComputeUniforms(const void* p, size_t n) override {
        last = n;
        if (n == sizeof asked) std::memcpy(&asked, p, n);
        if (n == 16) std::memcpy(sums.data(), p, 16);
        TraceDevice::setComputeUniforms(p, n);
    }
    bool readBufferAsync(gfx::BufferHandle b, size_t n, BufferReadFn to) override {
        note("read buffer", {double(b.id), double(n)});
        if (!good()) return false;
        std::vector<uint8_t> data(n);
        if (last == sizeof asked) {
            const uint32_t kind = below(3);
            for (size_t i = 0; i + 16 <= n; i += 16) {
                const float cost = real(0.5, kind == 0 ? 1.0 : 2.0), over = real(0, kind == 2 ? 0.9 : 0.1), samples = float(std::min(asked.ranges[i / 16].internal, 64u));
                const float words[4]{cost, over, samples, ::one(30) ? 0.f : 1.f};
                std::memcpy(data.data() + i, words, 16);
            }
        } else {
            uint32_t w[8]{}, left = sums[3];
            for (int i = 0; i < 3; ++i) w[i] = below(left + 1), left -= w[i];
            w[3] = left;
            const bool ahead = buffers.count(b.id) && buffers[b.id].logicalBytes != 32;
            w[4] = ahead ? sums[3] : 1, w[5] = ahead ? 0 : sums[3];
            if (::one(15)) w[below(8)] += 1;
            std::memcpy(data.data(), w, std::min<size_t>(n, 32));
        }
        if (::one(25)) data.resize(n / 2);
        late.push_back({std::move(to), std::move(data)});
        return true;
    }
    bool calm = false;
    void next() {
        if (calm || !::one(12)) ++fence;
        const uint32_t behind = 1 + below(calm ? 2 : 3);
        if (!::one(6)) completed = std::max(completed, fence > behind ? fence - behind : 0);
        healthy = healthy ? !::one(150) : ::one(3);
        std::vector<Late> more;
        for (auto& l : late) {
            if (::one(3)) more.push_back(std::move(l));
            else l.to(std::move(l.data));
        }
        late = std::move(more);
        for (const uint64_t t : tags) {
            if (::one(4)) { done_tags.push_back(t); continue; }
            GpuTiming x{};
            x.tag = t, x.milliseconds = ::one(20) ? 0 : real(0.5, 3), x.valid = !::one(20);
            times.push_back(x);
        }
        tags = std::move(done_tags), done_tags.clear();
    }
    HybridLightingBuffer buffer(uint64_t n) {
        buffers[++made] = {size_t(n), 1, true};
        return {{made}, n};
    }
    void picture(uint32_t id, int w, int h, gfx::PixelFormat f) {
        gfx::TextureInfo t;
        t.width = w, t.height = h, t.format = f;
        textures[id] = t;
    }
};

enum L { TOKEN, ASK, LINEAR, W, H, AW, AH, SAMPLES, MEMORY, WORK, MATERIALS, COMPLETE, TARGET, SWORK, SOFT, REPLAY, DRAWS, COPIES, TRIS, PAST, STILL, MOVES, REACTS, WORLD, CAMERA, EPOCH, REVISION,
         SEQ, PMEMORY, PWORK, MOST, RIGID, BENT, ROWS, BENTROWS, RTARGET, RMEMORY, RWORK, ASTILL, AREACTS, ABENT, REGION, HEIGHT, ROOM, SCRATCH, BUILD, CHECK, AHEAD, MEASURED, BUDGET, BWORK, GIVEN, FENCE,
         ONCARD, COLOR, DEPTH, SIDE, LOBE, OUT, IDENTITY, NROWS, REFERENCE, DRAWW, READY, SREVISION, CAPACITY, SIDEEARLY, SIDEW, BATCH, FINISHW, OP, WANTS, PUBLISH, CVISITS, CREVISION, GOODVERSION, MATRIX,
         PACKET, EYE, EW, EH, FORGET, ANSWER, PUTVIEW, CANCEL, CWORLD, OWNREACT, GUIDES, GUIDEBUFFER, BATCHBUFFER, SMALL, PROVEN, SHINE, ACTIVE, CAM, YES, POLICY, REFUSED, PUBLISHED, WHY, THINGS, MOVED, BOXES, POSES, FLAT, F };
enum G { RADIUS, BIAS, EPSILON, CLEAR, ERROR, TOLERANCE, PDISTANCE, PNORMAL, PWEIGHT, PSURE, STRENGTH, PLANE, DISTANCE, NORMAL, REG, HALO = REG + 6, CPAD, CDIST, GN = 24 };
struct Scene {
    std::vector<int64_t> script;
    std::vector<float> reals;
    std::vector<HybridAoGpuGeometrySnapshot> given;       // one for each frame
    std::vector<std::shared_ptr<SdfGpuBvhPacket>> packets;
    std::vector<render::mat4> view;
    std::vector<HybridAoRigidMotionRow> rows;
    bool alone = false;
    std::vector<SceneAoPolicy> policies;
    std::vector<float> cams;
};
static HybridAoAlphaSource holes(uint32_t texels, bool part) {
    HybridAoAlphaSource a;
    a.enabled = a.certified = true;
    a.width = 1 + below(4), a.height = 1 + below(4), a.offset = below(texels > 16 ? texels - 15 : 1);
    a.flags = below(8) | (part ? 8u : 0u), a.cutoff = part ? 0.f : real(0, 1), a.factor = real(0, 1);
    a.vertexAlphaWord = one(2) ? 12u : UINT32_MAX;
    for (float& f : a.uvTransform) f = real(-3, 3);
    return a;
}
static HybridAoGpuIndexedSource source(Card& d, uint32_t triangles, bool plain) {
    HybridAoGpuIndexedSource s;
    s.vertexCount = 3 + below(60), s.vertexStrideWords = 15, s.vertexOffsetWords = below(4), s.firstIndex = below(5), s.indexCount = triangles * 3, s.storageBindable = true;
    s.vertices = d.buffer((s.vertexOffsetWords + s.vertexCount * 15) * 4), s.indices = d.buffer((s.firstIndex + s.indexCount) * 4);
    if (!plain)
        for (int c = 0; c < 4; ++c)
            for (int k = 0; k < 3; ++k) s.world[c * 4 + k] = real(-2, 2);
    return s;
}
static HybridAoReceiverRegion region() { return {true, one(2), {0, 0}, {-40, -40, 40, 40}, 9}; }
static Scene scene(Card& d, int game, int frames) {
    Scene s;
    s.alone = game % 9 == 4;
    const int kind = game % 8;   // 0,1 parts; 2 all in one; 3 parts with holes; 4 light goes through; 5, 6 for the hardware; 7 the processor
    const bool parts = kind != 2, cut = kind == 3 || kind == 4, through = kind == 4, solid = kind == 5 || kind == 6, still = kind == 6 || game % 3 == 0;
    const bool posed = kind == 1, calm = game % 5 != 0;
    d.calm = calm;
    for (int i = 0; i < 3; ++i) { render::mat4 m; for (float& x : m.m) x = real(-2, 2); s.view.push_back(m); }
    for (int i = 0; i < 4; ++i) {
        auto p = std::make_shared<SdfGpuBvhPacket>();
        p->nodes.resize(1 + below(40)), p->triangles.resize(1 + below(40)), p->originKnown = !one(20), p->coordinateError = one(20) ? 1 : 0.001, p->origin.x = float(below(3));
        if (one(20)) p->origin.y = 0.1;
        if (i == 1) *p = *s.packets[0], p->nodes[0].lo[0] += 1;
        s.packets.push_back(p);
    }
    for (int i = 0; i < 4; ++i) {
        SceneAoPolicy p;
        p.mode = one(9) ? SceneAoMode(below(3)) : SceneAoMode::Auto, p.alpha = cut ? through ? SceneAoAlpha::Transmission : SceneAoAlpha::Cutout : SceneAoAlpha::Opaque;
        p.certified = !one(12), p.customSourcesCertified = one(12), p.divisor = 1 + below(4), p.samples = 1 + below(3), p.maxVisits = 32 + below(100);
        p.instances = 60 + below(200), p.geometryMiB = one(12) ? 1 : 30, p.radius = real(0.5, 3), p.strength = real(0, 1), p.traceMegaWork = one(9) ? 1 : 100, p.maxPrimitives = 1 + below(1000);
        p.temporal = !solid && !one(4), p.historyFrames = 1 + below(30), p.historyWeight = real(0, 0.9), p.regionalWorld = one(2), p.reactiveTemporal = one(2), p.deformedTemporal = one(2);
        p.nativeAssist = solid && !one(4), p.nativeValidation = solid && one(3), p.nativeAssistAdaptive = one(2);
        if (one(20)) p.divisor = 0;
        s.policies.push_back(p);
    }
    for (int i = 0; i < 4 * 6; ++i) s.cams.push_back(real(-1, 1) * (i / 6 == 3 ? 20.f : 0.2f));
    if (one(5)) s.cams[13] = NAN;
    s.rows.resize(12);
    for (auto& row : s.rows) row.previousFromCurrent[0] = real(0, 1), row.identity[0] = r();
    HybridAoGpuGeometrySnapshot v;
    v.sourceId = 9, v.certificate.geometryRevision = 1;
    const bool sorts = !solid && game / 8 % 2;
    v.ordering = sorts ? HybridAoGpuOrdering::Morton : HybridAoGpuOrdering::SourceOrder;
    v.quality.enabled = parts && sorts && one(2), v.quality.minRefits = 1 + below(2), v.quality.maxProbes = 1 + below(32), v.maxRefits = 1 + below(8), v.topologyRevision = 1;
    if (parts) v.arenaTriangles = 1400 + below(3000), v.arenaNodes = v.arenaTriangles, v.arenaInstances = kind == 0 && game % 2 == 0 && game / 16 % 2 ? 0 : 60 + below(60);
    const bool copies = v.arenaInstances != 0;
    auto atlas = std::make_shared<HybridAoAlphaAtlas>();
    atlas->certified = true, atlas->revision = 1, atlas->appendOnly = game / 32 % 2;
    atlas->texels.resize(64 + below(100));
    for (auto& t : atlas->texels) t = r();
    uint64_t next = 1;
    std::vector<HybridAoGpuChunk> chunks;
    const auto shape = [&](HybridAoGpuChunk& c) {
        c.sources.clear(), c.triangleCount = 0;
        for (uint32_t i = solid ? 1 : 1 + below(3); i; --i) {
            const uint32_t n = 1 + below(one(5) ? 100 : 20);
            c.sources.push_back(source(d, n, solid)), c.triangleCount += n;
            if (cut && one(2)) c.sources.back().alpha = holes(uint32_t(atlas->texels.size()), through && one(2));
        }
        c.topologyRevision = solid ? 1 : ++next;
    };
    const auto add = [&] {
        HybridAoGpuChunk c;
        c.id = 1 + below(100000), c.geometryRevision = 1, c.spatialKey = solid ? 0 : below(20);
        shape(c), chunks.push_back(c);
    };
    for (uint32_t i = 1 + below(5); i; --i) add();
    if (!parts)
        for (uint32_t i = 1 + below(4); i; --i) v.sources.push_back(source(d, 1 + below(90), false));
    std::array<uint64_t, 6> seq{1, 1, 1, 1, 1, 1};
    const int ask = kind == 7 ? 1 : 2;
    int64_t aw = 2 + below(12), ah = 2 + below(12), samples = 1 + below(3), w = aw * 2, h = ah * 2;
    int64_t matrix = 0, eye = 0, treeRevision = 1, tree = 0, token = 0, small = 0, shared = -1;
    const uint32_t history = game / 3 % 4;   // none, still, reacts, moves
    const bool tries = solid && !history, aheads = kind == 6 || game / 5 % 2, times = kind == 6 || (aheads && game / 10 % 2);
    const uint32_t rare = times ? 500 : 30, turn = times ? 300 : 60;
    std::array<HybridAoReactiveHistory, 1> none{};
    (void)none;
    for (int k = 0; k < frames; ++k) {
        int64_t f[F]{};
        float g[GN]{};
        token = one(20) ? token + 3 : token + 1;
        if (one(80)) token -= 1;
        f[TOKEN] = std::max<int64_t>(token, 1), f[LINEAR] = !one(60);
        if (one(times ? 200 : calm ? 40 : 10)) aw = 2 + below(12), ah = 2 + below(12), w = aw * 2, h = ah * 2;
        if (one(40)) samples = 1 + below(3);
        f[ASK] = one(12) ? below(7) : one(5) && !tries && !cut ? 3 + below(4) : ask;
        f[W] = w, f[H] = h, f[AW] = one(60) ? w + 1 : aw, f[AH] = ah, f[SAMPLES] = samples, f[MEMORY] = one(40) ? below(40000) : 4000000, f[WORK] = one(40) ? 1000 : int64_t(1) << 40;
        f[MATERIALS] = !one(70), f[COMPLETE] = !one(70), f[TARGET] = one(40) ? below(20000) : 1000000, f[SWORK] = one(40) ? below(9000) : 1000000;
        f[SOFT] = !one(4) || tries || history, f[REPLAY] = one(2), f[DRAWS] = one(90) ? 0 : 100, f[COPIES] = 300, f[TRIS] = 4000;
        g[RADIUS] = 1, g[BIAS] = 0.01f, g[EPSILON] = 0.001f, g[CLEAR] = one(90) ? 0.f : 1.f, g[ERROR] = 0.02f, g[TOLERANCE] = 0.01f, g[PDISTANCE] = 0.15f, g[PNORMAL] = 0.9f, g[PWEIGHT] = 0.85f, g[PSURE] = 0.5f;
        g[STRENGTH] = one(60) ? 2.f : 1.f, g[PLANE] = 0.05f, g[DISTANCE] = 0.5f, g[NORMAL] = 0.85f, g[CPAD] = 0.01f, g[CDIST] = 0.02f;
        if (one(40)) g[RADIUS] = 2;
        const size_t camera = below(one(3) ? 4 : 1);
        f[PAST] = history && !one(20), f[WORLD] = 9, f[CAMERA] = 1 + int64_t(camera), f[EPOCH] = 1, f[SEQ] = int64_t(seq[camera] += one(20) ? 2 : 1), f[MOST] = 16;
        f[PMEMORY] = one(20) ? below(200000) : 4000000, f[PWORK] = one(60) ? 100 : 100000000, f[REVISION] = 1;
        f[STILL] = f[PAST] && history != 3, f[MOVES] = f[PAST] && history == 3;
        f[ASTILL] = f[STILL] && ask == 2 && !one(9), f[AREACTS] = f[ASTILL] && history == 2, f[ABENT] = f[AREACTS] && posed;
        if (one(60)) f[ABENT] = !f[ABENT];
        f[RIGID] = f[MOVES] && !one(4), f[BENT] = game % 2, f[ROWS] = one(30) ? 2 : 100, f[BENTROWS] = 10, f[RTARGET] = 1000000, f[RMEMORY] = one(20) ? 3000 : 1000000, f[RWORK] = 100000;
        f[GUIDES] = f[MOVES] && !f[RIGID];
        if (one(kind == 0 ? 3 : 40) && !history) {
            f[REGION] = 1, f[HEIGHT] = one(2), g[REG] = g[REG + 1] = -40, g[REG + 2] = g[REG + 3] = 40, g[HALO] = one(20) ? 0.1f : 9.f;
            if (f[HEIGHT]) g[REG + 5] = 3;
        }
        if (tries) f[ROOM] = one(rare) ? 2000 : 100000000, f[SCRATCH] = one(rare) ? 3000 : 10000000, f[BUILD] = 100000000, f[CHECK] = one(rare) ? 1000 : 100000000, f[AHEAD] = aheads, f[MEASURED] = times;
        if (one(60)) f[AHEAD] = 1 - f[AHEAD];
        f[BUDGET] = one(20) ? 20000 + below(300000) : 40000000, f[BWORK] = one(30) ? below(60000) : 100000000, f[GIVEN] = !one(25), f[FENCE] = !one(80), f[ONCARD] = one(30);
        f[COLOR] = 900001, f[DEPTH] = one(60) ? 0 : 900002, f[SIDE] = one(60) ? 0 : 900003, f[LOBE] = 900004, f[OUT] = one(60) ? 900004 : 900005, f[IDENTITY] = one(30) ? 0 : 900006, f[NROWS] = one(30) ? 0 : 1 + below(9);
        f[REFERENCE] = one(3) ? 900007 : 0, f[DRAWW] = one(60), f[READY] = !one(9), f[SREVISION] = 5 + below(k < 20 ? 1 : 2), f[CAPACITY] = one(40) ? 0 : 256;
        f[SIDEEARLY] = one(2), f[SIDEW] = one(60), f[BATCH] = one(9), f[FINISHW] = one(60), f[OP] = one(50) ? 1 : one(60) ? 2 : 0, f[WANTS] = one(5);
        if (shared < 0 ? one(3) : one(12)) f[PUBLISH] = shared = below(4);
        else f[PUBLISH] = -1;
        if (one(9)) ++treeRevision, tree = below(4);
        if (one(6)) small = below(3);
        f[SMALL] = small;
        f[CVISITS] = 64, f[CREVISION] = treeRevision, f[GOODVERSION] = !one(20), f[CWORLD] = 1 + (one(20) ? 1 : 0), f[PACKET] = one(20) ? -1 : tree;
        if (one(times ? 400 : history ? 40 : 4)) matrix = below(3);
        if (one(times ? 40 : 4)) eye = matrix;
        else if (one(3)) eye = below(3);
        f[MATRIX] = matrix, f[EYE] = times && !one(30) ? matrix : eye, f[EW] = w + int64_t(one(60)), f[EH] = h, f[FORGET] = one(40), f[ANSWER] = !one(5), f[PUTVIEW] = !one(20), f[CANCEL] = one(60);
        f[GUIDEBUFFER] = 1, f[BATCHBUFFER] = 1 + below(30);
        f[PROVEN] = !one(20), f[SHINE] = one(9), f[ACTIVE] = !one(40), f[CAM] = one(12) ? below(4) : below(2), f[FLAT] = one(40), f[YES] = !one(20), f[POLICY] = k == 0 || one(solid ? 60 : 25) ? below(4) : int64_t(-1);
        f[REFUSED] = one(3), f[PUBLISHED] = one(2), f[WHY] = below(21), f[THINGS] = below(99), f[MOVED] = one(2), f[BOXES] = below(9), f[POSES] = below(9);
        // ---- the scene of this frame
        bool changed = false;
        if (!still || one(rare))
            for (auto& c : chunks) {
                if (one(4)) {
                    changed = true;
                    if (solid) { if (!one(12)) c.id = 1 + below(100000); else ++c.geometryRevision; shape(c); continue; }
                    ++c.geometryRevision;
                    for (auto& x : c.sources) if (!solid) x.world[12] += 0.1f;
                    if (one(6)) shape(c);
                }
            }
        if (parts && one(still ? turn : 10)) add(), changed = true;
        if (chunks.size() > 1 && one(still ? turn : 14)) chunks.erase(chunks.begin() + below(uint32_t(chunks.size()))), changed = true;
        if (!solid && one(60)) v.origin[1] = real(-4, 4), changed = true;
        if (one(90)) v.sourceId = 9 + below(2), changed = true;
        if (!parts && one(20)) v.sources.push_back(source(d, 9, false)), changed = true, ++v.topologyRevision;
        if (cut && one(12)) {
            auto more = std::make_shared<HybridAoAlphaAtlas>(*atlas);
            ++more->revision;
            for (uint32_t i = 1 + below(40); i; --i) more->texels.push_back(r());
            atlas = more;
        }
        if (changed || (!still && one(20))) ++v.certificate.geometryRevision;
        if (changed || v.instances.empty()) {
            v.chunks.clear(), v.instances.clear();
            if (parts) {
                for (auto& c : chunks) {
                    v.chunks.push_back(c);
                    if (!solid && one(12)) v.chunks.back().sources.clear();
                    if (copies)
                        for (uint32_t i = 1 + (one(3) ? below(4) : 0); i; --i) {
                            HybridAoGpuInstance a;
                            a.id = solid && !one(200) ? v.instances.size() + 1 : c.id * 8 + i, a.geometryId = c.id, a.spatialKey = solid ? 0 : below(30);
                            for (int q : {0, 5, 10, 12, 13, 14, 1}) a.world[size_t(q)] = real(0.5, 2);
                            v.instances.push_back(a);
                        }
                }
            }
        }
        v.alphaAtlas = cut ? atlas : nullptr;
        auto& c = v.certificate;
        c.sceneToken = uint64_t(f[TOKEN]) + (one(90) ? 1 : 0), c.maxVisits = one(60) ? 70000 : 64, c.boundsPadding = 0.01f, c.distanceError = 0.02f;
        c.snapshotCertified = c.opaqueTwoSided = c.numericsCertified = true, c.completeCoverage = !one(90), c.alphaCutoutCertified = cut, c.transmissionCertified = through;
        v.staticSceneRevision = (still || one(2)) && !one(rare) ? c.geometryRevision : 0, v.nativeOpaqueCandidate = solid && !one(rare);
        v.receiverRegion = {};
        if (f[REGION]) v.receiverRegion = {true, f[HEIGHT] != 0, {g[REG + 4], g[REG + 5]}, {g[REG], g[REG + 1], g[REG + 2], g[REG + 3]}, g[HALO]};
        if (one(60)) v.receiverRegion.halo += 1;
        v.reactiveHistory = {}, v.reactivePoseInstances = {};
        if (history == 2 && copies && !cut && !one(20)) {
            auto& q = v.reactiveHistory;
            q.world = v.sourceId, q.sequence = uint64_t(f[SEQ]), q.halo = one(30) ? 0.5f : 8;
            const bool first = one(12) || q.sequence < 3;
            q.previousSequence = first ? 0 : q.sequence - 1, q.revision = first ? q.sequence : 1, q.gpuBounds = posed;
            if (!first)
                for (uint32_t i = below(4); i; --i) {
                    HybridAoReactiveBox b;
                    for (size_t a = 0; a < 3; ++a) b.lo[a] = real(-9, 0), b.hi[a] = real(0, 9);
                    q.add(b);
                }
            if (posed) {
                q.poseSources = std::min<uint32_t>(uint32_t(v.instances.size()), below(5));
                for (uint32_t i = 0; i < q.poseSources; ++i) v.reactivePoseInstances[i] = one(60) ? 3 : v.instances[i].id;
            }
        }
        s.given.push_back(v);
        s.script.insert(s.script.end(), f, f + F), s.reals.insert(s.reals.end(), g, g + GN);
    }
    return s;
}
static Card* card;
static const Scene* scene0;
static int64_t frame0;
static HybridLightingBuffer guide_buffer, batch_buffers[4];
static void say(int64_t x) { card->add(uint64_t(x)); if (std::getenv("NEMI_SAY")) std::fprintf(stderr, "say %lld\n", (long long)x); }
static void tick(int64_t n) {
    const int64_t* f = &scene0->script[size_t(n) * F];
    card->next(), say(-1000 - n);
    if (std::getenv("NEMI_ROW") && std::atoi(std::getenv("NEMI_ROW")) == n) { for (int i = 0; i < F; ++i) std::fprintf(stderr, "row %d %lld\n", i, (long long)f[i]); for (int i = 0; i < GN; ++i) std::fprintf(stderr, "real %d %.9g\n", i, scene0->reals[size_t(n) * GN + i]); }
    const auto half = gfx::PixelFormat::RGBA16F;
    const int w = int(f[W]), h = int(f[H]);
    card->picture(900001, w, h, half), card->picture(900002, w, h, gfx::PixelFormat::Depth), card->picture(900003, w, h, half), card->picture(900004, w, h, half), card->picture(900005, w, h, half);
    card->picture(900006, w, h, f[BENT] ? gfx::PixelFormat::RGBA32F : half), card->picture(900007, w, h, half);
}
static uint32_t shown[12];
static RtFrameResources solid(const int64_t* f) {
    RtFrameResources s;
    s.available = f[READY], s.tlas = {30}, s.materials = {31}, s.instances = {32}, s.textures = {33}, s.textureCapacity = uint32_t(f[CAPACITY]), s.instanceRecords = 20, s.materialRecords = 9;
    s.geometry = {{40}, {41}}, s.tableRevision = uint64_t(f[SREVISION]);
    return s;
}
#ifndef NEW
static bool live, answer;
static HybridAoAutomaticCaptureStats told_;
static HybridAoReceiverRegion region_;
static uint64_t world_;
static void text(const std::string& s) { for (char c : s) say(uint8_t(c)); }
static void sayf(float x) { say(std::bit_cast<uint32_t>(x)); }
hybrid::HybridAoAutomaticCaptureStats OpaqueAoGeometry::stats() const { return told_; }
hybrid::HybridAoReceiverRegion OpaqueAoGeometry::receiverRegion() const noexcept { return region_; }
hybrid::HybridAoAutomaticCaptureStats Renderer3D::automaticOpaqueAoStats() const { return told_; }
hybrid::HybridAoReceiverRegion Renderer3D::automaticOpaqueAoReceiverRegion() const noexcept { return region_; }
void OpaqueAoGeometry::cancel() noexcept { if (live) say(-5); live = false; }
bool OpaqueAoGeometry::begin(Renderer3D&, const HybridAoAutomaticCaptureSettings& c) {
    const auto& t = c.certificate;
    world_ = c.sourceId;
    say(-4), say(int64_t(c.sourceId)), say(int64_t(t.sceneToken)), say(int64_t(t.geometryRevision)), say(t.maxVisits), sayf(t.boundsPadding), sayf(t.distanceError), sayf(t.barycentricGuard), sayf(t.parallelGuard), say(t.alphaCutoutCertified), say(t.transmissionCertified);
    say(c.receiverRegion.enabled), sayf(c.receiverRegion.halo), sayf(c.reactiveHalo), say(c.arenaTriangles), say(c.arenaNodes), say(c.arenaInstances), say(c.maxPrimitives), say(int64_t(c.poseByteBudget)), say(int64_t(c.poseVertexBudget));
    say(c.customSourcesCertified), say(c.includeRegisteredSources), say(c.resourceAlpha.enabled), say(int(c.resourceAlpha.mode)), say(c.trackStableSceneRevision), say(c.trackReactiveHistory), say(c.trackDeformedHistory), say(c.prepareNativeOpaquePlan);
    say(int64_t(c.nativeStageBytes)), say(int64_t(c.nativeStageWork));
    return live = answer;
}
struct Behind final : PostProcess {
    bool on = true, shine = false;
    gfx::PassDesc scene{};
    bool linear = true;
    bool active() const override { return on; }
    bool wantsSpecularGBuffer() const override { return shine; }
    bool linearScene() const override { return linear; }
    gfx::PassDesc scenePass(const gfx::PassDesc&, int, int) override { return scene; }
    void resolve(gfx::Device&, const gfx::PassDesc&, const PostFrame&) override {}
};
static void play(Card& d, const Scene& s) {
    Behind behind;
    LightSystem lamps;
    LumaHost host;
    SceneAoController corners;
    alignas(Renderer3D) static char raw[sizeof(Renderer3D)];
    auto& fake = reinterpret_cast<Renderer3D&>(raw);
    using A = std::remove_reference_t<decltype(fake.aoGeometry_)>;
    auto& a = fake.aoGeometry_;
    static bool once = (new (&a.opaqueAoGeometryProvider_) A::OpaqueAoGeometryProvider(), new (&a.opaqueAoGpuGeometryProvider_) A::OpaqueAoGpuGeometryProvider(), true);
    (void)once;
    for (size_t n = 0; n < s.script.size() / F; ++n) {
        const int64_t* f = &s.script[n * F];
        const float* g = &s.reals[n * GN];
        const auto& snap = s.given[n];
        tick(int64_t(n));
        behind.linear = f[LINEAR];
        behind.scene.colorTarget = {uint32_t(f[COLOR])}, behind.scene.depthTarget = {uint32_t(f[DEPTH])};
        behind.on = f[ACTIVE], behind.shine = f[SHINE];
        live = false, answer = f[YES];
        auto& t = told_;
        t = {}, t.rejected = f[REFUSED], t.published = f[PUBLISHED], t.rejection = HybridAoCaptureRejection(f[WHY]), t.primitives = uint32_t(f[THINGS]), t.reactiveHistoryRevision = uint64_t(f[MOVED]), t.reactiveBoxes = uint32_t(f[BOXES]), t.reactivePoseSources = uint32_t(f[POSES]);
        HybridAoReceiverRegion region{};
        if (f[REGION]) region = {true, f[HEIGHT] != 0, {g[REG + 4], g[REG + 5]}, {g[REG], g[REG + 1], g[REG + 2], g[REG + 3]}, g[HALO]};
        region_ = region;
        auto& cam = fake.cam_;
        cam = {};
        const float* at = &s.cams[size_t(f[CAM]) * 6];
        cam.usePose = true, cam.position = {at[0], at[1], at[2]}, cam.target = {at[3], at[4], at[5]}, cam.ortho = f[FLAT];
        if (f[POLICY] >= 0) corners.configure(s.policies[size_t(f[POLICY])]), text(corners.status());
        const bool on = corners.begin(host, d, fake, behind, uint32_t(f[W]), uint32_t(f[H]), f[PROVEN], region);
        say(on), text(corners.status()), ++shown[11];
        if (on) {
        LumaWeavePostProcess& l = *host.pipeline;
        l.requestHybridNativeScene(f[WANTS]);
        if (std::getenv("NEMI_WHY")) std::fprintf(stderr, "told %s\n", corners.status().c_str());
        const int w = int(f[W]), h = int(f[H]);
        const auto state = [&] { say(l.wantsRayTracingScene()), say(int64_t(l.hybridAoPublicationStatus())); };
        state();
        for (int i = 0; i < 16; ++i) fake.viewProj_.m[i] = s.view[size_t(f[EYE])].m[i];
        fake.sceneW_ = int(f[EW]), fake.sceneH_ = int(f[EH]);
        const auto parts = [&](uint64_t view, HybridAoGpuGeometrySnapshot& out) {
            if (!f[GIVEN]) return false;
            out = snap, out.certificate.sceneToken = view, out.sourceId = world_, out.receiverRegion = region;
            if (auto& q = out.reactiveHistory; q.world) { q.world = world_, q.sequence = view; if (q.previousSequence) q.previousSequence = view - 1; else q.revision = view; }
            out.submissionFence = f[FENCE] ? d.fence : 1;
            for (auto& x : out.sources) x.submissionFence = d.fence;
            for (auto& c : out.chunks) for (auto& x : c.sources) x.submissionFence = d.fence;
            return true;
        };
        a.opaqueAoGpuGeometryProvider_ = {}, a.opaqueAoGeometryProvider_ = {};
        a.opaqueAoGpuGeometryProvider_ = parts;
        l.prepareOpaqueAoGeometry(fake);
        state();
        l.scenePass({}, w, h);
        l.acceptRayTracing(solid(f));
        say(int64_t(l.opaqueIndirectDiffuseTargetBudget()));
        const auto e = l.opaqueAoReflectionReplayRequest();
        say(int64_t(e.targetBudget)), say(int64_t(e.triangleBudget)), say(e.maxDraws), say(e.maxInstances);
        const auto o = l.opaqueAoMotionRasterRequest(w, h);
        say(int64_t(o.world)), say(int64_t(o.camera)), say(int64_t(o.epoch)), say(int64_t(o.sceneRevision)), say(int64_t(o.sequence)), say(o.maxRows), say(int64_t(o.targetBudget)), say(o.includeDeformed), say(o.maxDeformedRows);
        l.acceptOpaqueAoMotionRaster({uint32_t(f[IDENTITY])}, std::span(s.rows).first(size_t(f[NROWS]))), l.acceptOpaqueAoReplayReference({uint32_t(f[REFERENCE])});
        if (f[SIDEEARLY]) l.acceptSurfaceGBuffer({uint32_t(f[SIDE])}, w + int(f[SIDEW]), h);
        if (f[CANCEL]) l.cancelHybridNativeAo();
        const render::mat4& vp = s.view[size_t(f[MATRIX])];
        l.resolveOpaqueIndirectDiffuse(d, {uint32_t(f[COLOR])}, {uint32_t(f[DEPTH])}, {uint32_t(f[SIDE])}, {uint32_t(f[LOBE])}, {uint32_t(f[OUT])}, vp, w + int(f[DRAWW]), h);
        const auto tell = [&] {
            const auto x = l.hybridNativeAoStats();
            say(x.encoded), say(x.consumed), say(x.fenced), say(int64_t(l.hybridAoBackend()));
            const auto y = l.hybridNativeAoTemporalStats();
            say(y.encoded), say(y.historyUsed), say(y.consumed);
            say(int64_t(l.hybridNativeAoBytes())), say(int64_t(l.hybridAoGeometryBytes())), say(int64_t(l.hybridAoNativeDiagnosticBytes()));
            ++shown[size_t(l.hybridAoBackend())], shown[4] += x.consumed, shown[5] += y.historyUsed;
        };
        tell();
        const auto v = l.hybridAoNativeValidationReport();
        say(v.requested), say(v.sceneReady), say(v.submitted), say(int64_t(v.sourceId)), say(int64_t(v.submittedView)), say(int64_t(v.submittedFence)), say(v.submittedRays), say(int64_t(v.completed.view)), say(v.completed.valid);
        const auto u = l.hybridAoNativeAssistReport();
        say(u.requested), say(u.sceneReady), say(u.adaptive), say(u.comparable), say(u.selected), say(u.warmGeometry), say(u.attempted), say(u.encoded), say(u.countsSubmitted), say(int64_t(u.sourceId)), say(int64_t(u.revision));
        say(int64_t(u.view)), say(int64_t(u.fence)), say(u.rays), say(int64_t(u.completed.view)), say(u.completed.valid), say(std::bit_cast<int64_t>(u.timing.softwareMs)), say(std::bit_cast<int64_t>(u.timing.assistMs)), say(u.timing.softwareSamples), say(u.timing.assistSamples), say(u.timing.preferred);
        shown[6] += v.submitted, shown[7] += u.encoded, shown[8] += u.timing.softwareSamples > 2 && u.timing.assistSamples > 2, shown[9] += l.nativeAoRigidMotionOwner_.bytes() != 0;
        if (!f[SIDEEARLY]) l.acceptSurfaceGBuffer({uint32_t(f[SIDE])}, w + int(f[SIDEW]), h);
        if (f[BATCH]) {
            HybridNativePackParams pack{};
            pack.counts[0] = uint32_t(f[BATCHBUFFER]), pack.counts[1] = pack.counts[2] = 1;
            l.configureHybridNativeBatch({batch_buffers[0], batch_buffers[1], batch_buffers[2], batch_buffers[3]}, {50}, {51}, {52}, pack, 1 << 20);
        }
        PostFrame frame;
        frame.viewProj = vp, frame.width = w + int(f[FINISHW]), frame.height = h;
        l.resolve(d, {}, frame);
        say(l.hybridNativeBatchEncoded());
        tell();
        corners.finish(host, fake), text(corners.status());
        if (std::getenv("NEMI_WHY")) std::fprintf(stderr, "told %s\n", corners.status().c_str());
        }
        if (f[OP] && host.pipeline) say(host.pipeline->drainRetiredAfterGpuIdle());
    }
    const auto hash = d.hash; const auto calls = d.calls;
    if (host.pipeline) host.pipeline->drainRetiredAfterGpuIdle();
    host.pipeline.reset();
    d.hash = hash, d.calls = calls;
}
#else
using namespace nemi::fledge::detail;
int32_t x_frames_kernel(gfx::Device&, int32_t);
int32_t x_moved_kernel(gfx::Device&);
int32_t x_trees_kernel(gfx::Device&, int32_t);
int32_t x_hard_kernel(gfx::Device&, int32_t);
int32_t x_mixed_kernel(gfx::Device&, int32_t, int32_t);
static const render::mat4* g_view;
template<class T, class A> static void put(std::vector<A>& to, const T* from, size_t n) {
    const size_t at = to.size();
    to.resize(at + n * sizeof(T) / sizeof(A));
    if (n) std::memcpy((void*)(to.data() + at), from, n * sizeof(T));
}
template<class A, class T> static A arr(std::vector<T>& v) { return {reinterpret_cast<decltype(A{}.ptr)>(v.data()), int64_t(v.size() * sizeof(T) / sizeof(*A{}.ptr))}; }
static void play(Card& d, const Scene& s) {
    std::vector<int64_t> num;       // 48 for each frame
    std::vector<float> real;        // 80 for each frame
    std::vector<AoSource> sources;
    std::vector<AoWish> wishes;
    std::vector<AoCopy> copies;
    std::vector<uint32_t> texels, nodes, triangles, rows, words;
    std::vector<int64_t> packs;
    std::vector<double> places;
    std::vector<int64_t> poses;
    std::map<const void*, int64_t> atlases;
    for (const auto& v : s.given) {
        int64_t n[48]{};
        float x[80]{};
        const auto& c = v.certificate;
        n[0] = int64_t(v.sourceId), n[1] = v.ordering == HybridAoGpuOrdering::Morton, n[2] = int64_t(v.topologyRevision), n[3] = v.maxRefits;
        n[4] = int64_t(sources.size()), n[5] = int64_t(v.sources.size());
        put(sources, v.sources.data(), v.sources.size());
        n[6] = int64_t(wishes.size()), n[7] = int64_t(v.chunks.size()), n[8] = int64_t(sources.size());
        uint32_t first = 0;
        for (const auto& p : v.chunks) {
            wishes.push_back({.id = p.id, .revision = p.geometryRevision, .key = p.spatialKey, .order = p.topologyRevision, .triangles = p.triangleCount, .first = first, .count = uint32_t(p.sources.size())});
            first += uint32_t(p.sources.size()), put(sources, p.sources.data(), p.sources.size());
        }
        n[9] = first, n[10] = int64_t(copies.size()), n[11] = int64_t(v.instances.size()), put(copies, v.instances.data(), v.instances.size());
        n[12] = v.arenaTriangles, n[13] = v.arenaNodes, n[14] = v.arenaInstances, n[15] = v.quality.enabled, n[16] = v.quality.maxProbes, n[17] = v.quality.minRefits, x[0] = v.quality.costGrowth, x[1] = v.quality.overlapGrowth;
        if (const auto* a = v.alphaAtlas.get()) {
            auto [i, fresh] = atlases.try_emplace(a, int64_t(texels.size()) + 1);
            if (fresh) texels.insert(texels.end(), a->texels.begin(), a->texels.end());
            n[18] = i->second, n[19] = int64_t(a->revision), n[20] = a->certified, n[21] = a->appendOnly, n[22] = i->second - 1, n[23] = int64_t(a->texels.size());
        }
        n[24] = int64_t(v.staticSceneRevision), n[25] = v.receiverRegion.enabled, n[26] = v.receiverRegion.boundedY;
        const auto& g = v.receiverRegion;
        x[2] = g.yBounds[0], x[3] = g.yBounds[1], x[4] = g.bounds[0], x[5] = g.bounds[1], x[6] = g.bounds[2], x[7] = g.bounds[3], x[8] = g.halo;
        const auto& h = v.reactiveHistory;
        n[27] = int64_t(h.world), n[28] = int64_t(h.revision), n[29] = int64_t(h.sequence), n[30] = int64_t(h.previousSequence), n[31] = h.count, n[32] = h.gpuBounds, n[33] = h.poseSources, x[9] = h.halo;
        for (size_t i = 0; i < 8; ++i) for (size_t k = 0; k < 3; ++k) x[16 + i * 6 + k] = h.boxes[i].lo[k], x[16 + i * 6 + 3 + k] = h.boxes[i].hi[k];
        n[34] = int64_t(poses.size()), poses.insert(poses.end(), v.reactivePoseInstances.begin(), v.reactivePoseInstances.end());
        n[35] = v.nativeOpaqueCandidate, n[36] = c.maxVisits, n[37] = int64_t(c.geometryRevision), n[38] = c.snapshotCertified, n[39] = c.opaqueTwoSided, n[40] = c.completeCoverage, n[41] = c.numericsCertified, n[42] = c.alphaCutoutCertified, n[43] = c.transmissionCertified;
        n[44] = int64_t(c.sceneToken);
        x[10] = v.origin[0], x[11] = v.origin[1], x[12] = v.origin[2], x[13] = c.boundsPadding, x[14] = c.distanceError, x[15] = c.transmissionTolerance, x[64] = c.barycentricGuard, x[65] = c.parallelGuard;
        num.insert(num.end(), n, n + 48), real.insert(real.end(), x, x + 80);
    }
    for (const auto& p : s.packets) {
        packs.push_back(int64_t(nodes.size())), packs.push_back(int64_t(p->nodes.size() * 12)), packs.push_back(int64_t(triangles.size())), packs.push_back(int64_t(p->triangles.size() * 12)), packs.push_back(p->originKnown);
        put(nodes, p->nodes.data(), p->nodes.size()), put(triangles, p->triangles.data(), p->triangles.size());
        for (double q : {p->origin.x, p->origin.y, p->origin.z, p->coordinateError}) places.push_back(q);
    }
    put(rows, s.rows.data(), s.rows.size());
    std::vector<float> views, backs;
    for (const auto& m : s.view) { const render::mat4 i = m.inverse(); views.insert(views.end(), m.m, m.m + 16), backs.insert(backs.end(), i.m, i.m + 16); }
    std::vector<int32_t> slots(5);
    const auto kernel = compute::ao_screen::apply();
    for (int i = 0; i < 5; ++i) slots[size_t(i)] = kernel.textureSlot(d.info().backend == gfx::Backend::Metal, i);
    auto script = s.script;
    auto reals = s.reals;
    std::vector<int64_t> buffers{guide_buffer.handle.id, int64_t(guide_buffer.bytes)};
    for (const auto& b : batch_buffers) buffers.push_back(b.handle.id), buffers.push_back(int64_t(b.bytes));
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    auto ledger = d.acquireGpuAllocationBudget();
    static int64_t names = std::numeric_limits<int64_t>::min();
    auto policies = s.policies;
    auto cams = s.cams;
    names = nemi_fdg_corner_game(door.door(), names, arr<fl_arr_AoPolicy>(policies), arr<fl_arr_f32>(cams),
        s.alone,
        {[](void* p, int32_t part, int32_t which, int32_t n) -> int32_t {
             auto& d = *static_cast<gfx::Device*>(p);
             switch (part) { case 0: return x_frames_kernel(d, which); case 1: return x_trees_kernel(d, which); case 2: return x_hard_kernel(d, which); case 3: return x_mixed_kernel(d, which, n); case 4: return x_moved_kernel(d); default: return int32_t(createHybridAoComposite(d).id); }
         }, &d},
        {[](void* p, int32_t what, int64_t n) -> double {
             auto& d = *static_cast<gfx::Device*>(p);
             auto& r = d.gpuScopeTimingRouter();
             static std::vector<uint64_t> scopes;
            if (std::getenv("NEMI_WHY")) std::fprintf(stderr, "clock %d %lld\n", what, (long long)n);
            switch (what) { case 0: { const uint64_t t = r.begin(d); if (!t) return 0; scopes.push_back(t); return double(scopes.size()); } case 1: return d.endGpuScope(), 0; case 2: return r.cancel(scopes[size_t(n) - 1]), 0; case 3: return r.poll(d), 0;
             default: { const auto s = r.take(scopes[size_t(n) - 1]); return !s ? -1e300 : s->valid ? s->milliseconds : 0.0; } }
         }, &d},
        {[](void* p, int32_t what, int64_t n) -> int64_t {
            auto& b = *static_cast<gfx::GpuAllocationBudget*>(p);
            switch (what) { case 0: return b.reserve(size_t(n)); case 1: return b.retire(size_t(n), 0), 1; case 2: return b.collect(uint64_t(n)), 1;
            default: { const auto s = b.stats(); return !s.limit ? -1 : s.charged() >= s.limit ? 0 : int64_t(s.limit - s.charged()); } }
         }, ledger.get()},
        {[](void*, double x) { return std::bit_cast<int64_t>(x); }, nullptr}, {[](void*, int64_t n) { tick(n); }, nullptr}, {[](void*, int64_t x) { say(x); }, nullptr},
        {[](void*, int64_t a, int64_t b, int64_t w, int64_t h) { card->note("own", {double(a), double(b), double(w), double(h)}); }, nullptr},
        arr<fl_arr_int>(slots), arr<fl_arr_long>(script), arr<fl_arr_f32>(reals), arr<fl_arr_long>(num), arr<fl_arr_f32>(real), arr<fl_arr_AoSource>(sources), arr<fl_arr_AoWish>(wishes), arr<fl_arr_AoCopy>(copies),
        arr<fl_arr_u32>(texels), arr<fl_arr_u32>(nodes), arr<fl_arr_u32>(triangles), arr<fl_arr_u32>(rows), arr<fl_arr_long>(packs), arr<fl_arr_f64>(places), arr<fl_arr_long>(poses), arr<fl_arr_f32>(views), arr<fl_arr_f32>(backs), arr<fl_arr_long>(buffers));
}
#endif
int main(int n, char** v) {
    const int first = n > 1 ? std::atoi(v[1]) : 0, last = n > 1 ? first + 1 : 240;
    for (const int fails : {0, 20}) for (int game = first; game < last; ++game) {
        r.seed(uint32_t(game * 2 + (fails ? 1 : 0)) + 100);
        Card d;
        card = &d;
        const gfx::Backend all[] = {gfx::Backend::Metal, gfx::Backend::Vulkan, gfx::Backend::Metal, gfx::Backend::Vulkan, gfx::Backend::GLES3};
        d.about.backend = all[game / 2 % 5], d.about.rayTracing = d.about.rayTracingHardware = game % 7 != 3;
        d.about.renderTargetFlipY = one(2), d.about.clipDepthZeroToOne = one(2);
        d.odd = one(4) ? 9 : 0, d.scopes = !one(4), d.exact = !one(4);
        if (one(5)) d.acquireGpuAllocationBudget()->setLimit(20000 + below(400000));
        guide_buffer = d.buffer(100000);
        for (auto& b : batch_buffers) b = d.buffer(8000);
        const Scene s = scene(d, game, 80);
        scene0 = &s, d.fails = fails;
        play(d, s);
        d.late.clear();
        std::printf("%d/%d %016llx %llu\n", game, fails, (unsigned long long)d.hash, (unsigned long long)d.calls);
    }
#ifndef NEW
    std::fprintf(stderr, "backends %u %u %u %u, taken %u, with history %u, checked %u, ahead %u, timed %u, rigid %u, stopped %u\n", shown[0], shown[1], shown[2], shown[3], shown[4], shown[5], shown[6], shown[7], shown[8], shown[9], shown[10]);
#endif
}
