// Light and shadows that rays along the screen, ray tracing hardware and fields find together (engine/render/LumaWeaveHybrid{Coordinator,ViewRuntime,
// CompositeBridge,FusedDispatch,DepthDispatch,DepthResources,NativeRuntime,NativeAoFrame,TraceFrame,AoOwner,...}.h; engine/fledge/mixed_screen.fdg,
// mixed_rays.fdg): the calls of the device and the answers are those of the old C++, also with wrong sizes, little memory and a card that fails.
#include "engine/render/LumaWeaveHybridAoOwner.h"
#include "engine/render/LumaWeaveHybridCompositeBridge.h"
#include "engine/render/LumaWeaveHybridDepthDispatch.h"
#include "engine/render/LumaWeaveHybridDepthResources.h"
#include "trace_device.h"
#include <array>
#include <chrono>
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
    gfx::TextureTableCaps tables{true, 512, ""};
    gfx::TextureTableCaps textureTableCaps() const override { return tables; }
    bool bindComputeTextureTable(gfx::TextureTableHandle t) override { return note("compute table", {double(t.id)}), good(); }
    bool useComputeBuffers(const gfx::BufferHandle* b, uint32_t n) override { return note("use buffers", {double(n)}), bytes(b, n * 4), good(); }
    bool bindComputeAccel(int s, gfx::AccelerationStructureHandle h) override { return note("compute accel", {double(s), double(h.id)}), good(); }
    bool supportsGlesComputeResources(uint32_t a, uint32_t b) const override { return a <= 4 && b <= 2; }
    void next() {
        if (!::one(12)) ++fence;
        const uint32_t behind = 1 + below(3);
        if (!::one(6)) completed = std::max(completed, fence > behind ? fence - behind : 0);
    }
};
static uint64_t end(Card& d, const char* what) {
    std::printf("%s %016llx of %llu calls\n", what, (unsigned long long)d.hash, (unsigned long long)d.calls);
    return d.hash;
}
static void backend(Card& d, uint32_t which) {
    const gfx::Backend all[] = {gfx::Backend::Metal, gfx::Backend::Vulkan, gfx::Backend::Vulkan, gfx::Backend::Metal, gfx::Backend::GLES3};
    d.about.backend = all[which % 5], d.about.rayTracing = d.about.rayTracingHardware = true;
}

static FusedUniforms uniforms() {
    FusedUniforms u;
    for (float& x : u.vp) x = real(-2, 2);
    for (float& x : u.invVP) x = real(-2, 2);
    for (float& x : u.eye) x = real(-90, 90);
    for (float& x : u.light) x = real(-1, 1);
    for (float& x : u.params) x = real(0.01, 0.9);
    u.flags[1] = below(2), u.flags[2] = below(2), u.frame[0] = below(1000), u.frame[3] = below(9);
    if (one(40)) u.vp[below(16)] = NAN;
    if (one(40)) u.invVP[below(16)] = INFINITY;
    if (one(40)) u.eye[below(4)] = -INFINITY;
    if (one(40)) u.light[below(4)] = NAN;
    if (one(40)) u.params[below(4)] = -1;
    if (one(40)) u.params[0] = 0;
    if (one(40)) u.params[3] = 1;
    if (one(40)) u.flags[1 + below(2)] = 2;
    if (one(20)) u.rects[14][3] = 5;   // is written over only as far as there are levels
    return u;
}

static uint64_t cameras(int fails) {
    r.seed(11 + uint32_t(fails));
    Card d;
    uint32_t views = 0, seen = 0, put = 0, gone = 0;
    for (int game = 0; game < 250; ++game) {
        d.fails = fails, d.healthy = true, backend(d, uint32_t(game));
        HybridCoordinator all;
        const uint64_t budget = one(4) ? 1 + below(3000000) : 1ull << 31;
        if (one(5)) all.setMobileQualityCeiling(ResolutionTier(below(5)));
        if (one(9)) all.markSubmitted(below(uint32_t(d.fence) + 2));
        bool ready = false;
        for (int k = 0; k < 60; ++k) {
            d.next();
            if (!ready || one(20)) ready = all.init(d, one(30) ? budget + 1 : one(40) ? 0 : budget) || ready;
            if (one(90)) d.healthy = false;
            float gpu = one(20) ? NAN : real(0, 12);
            const float target = one(20) ? 0.f : real(3, 9);
            bool changed = false;
            const uint32_t many = one(10) ? 130 : 1;
            for (uint32_t i = 0; i < many; ++i) {
                if (game % 3) changed |= all.observeFrame(gpu, target, one(60));
                else {
                    const uint64_t sample = one(9) ? below(100) : uint64_t(k) * 200 + i + 1;
                    const auto heat = ThermalPressure(one(30) ? below(4) : 0);
                    changed |= all.observeMobileFrame(sample, gpu, target, heat, one(60));
                }
            }
            const ViewResourceKey key{below(2), below(4), one(30) ? 2u : 1u, 1 + (one(3) ? 200 : below(one(9) ? 5000 : 300)), 1 + (one(2) ? 100 : below(200)), one(8)};
            const uint32_t limit = one(9) ? below(400) : 8192, modes = one(20) ? below(9) : one(3) ? 1 + below(7) : 7;
            const auto e = all.traceExtent(key.width, key.height);
            d.note("state", {double(ready), double(changed), double(e.width), double(e.height), double(e.divisor), double(all.extendedComposite()), double(all.compositePipeline().id),
                             double(all.pipelines().valid()), double(all.pipelines().trace.id)});
            HybridViewRuntime* v = nullptr;
            switch (below(3)) {
            case 0: v = all.acquireAdaptive(key, limit, d.completed, modes); break;
            case 1: v = all.acquireMobileView(key, limit, d.completed, ResolutionTier(below(5)), modes); break;
            default: {
                const uint32_t w = 1 + below(key.width + (one(9) ? 5 : 0)), h = one(20) ? 0 : 1 + below(key.height);
                v = all.acquire(key, w, h, limit, d.completed, modes);
            }
            }
            d.note("view", {double(v != nullptr), v ? double(v->bytes()) : 0, double(all.bytes())});
            if (v) {
                ++views;
                const auto u = uniforms();
                const gfx::TextureHandle depth{one(40) ? 0 : 5u}, surface{one(40) ? 0 : 6u}, scene{one(40) ? 0 : 7u};
                HybridPipelines p = all.pipelines();
                if (one(20)) p.streaming = {};
                if (one(40)) p.trace = {};
                const uint32_t steps = one(20) ? below(300) : 64, want = one(4) ? 1 + below(7) : modes;
                const bool ok = v->run(d, p, depth, surface, scene, u, steps, want);
                seen += ok;
                d.note("run", {double(ok), double(v->result(0).id), double(v->result(1).id), double(v->result(2).id), double(v->result(3).id)});
                CompositeInputs in;
                in.scene = scene, in.neutral = {one(20) ? 0 : 8u}, in.material = {one(5) ? 0 : 9u}, in.specularWeight = {one(5) ? 0 : 10u}, in.environment = {one(5) ? 0 : 11u};
                in.selectedDirect = {one(5) ? 0 : 12u}, in.depth = {one(3) ? 0 : 5u}, in.surface = {one(5) ? 0 : 6u};
                in.indirectDisjoint = !one(5), in.directLobeExact = !one(5), in.environmentLobeExact = !one(5);
                const gfx::TextureHandle out{one(20) ? 9u + below(3) : one(40) ? 0 : 20u};
                const uint32_t wide = one(40) ? 0 : key.width, kinds = one(3) ? below(16) : 7;
                const auto c = compositeView(d, all, *v, in, out, wide, key.height, kinds);
                put += c.encoded;
                d.note("composite", {double(c.encoded), double(c.modes)});
            }
            d.healthy = true;
            if (!one(4)) all.markSubmitted(one(60) ? 0 : d.fence);
            const uint64_t world = below(2), camera = below(4);
            if (one(15)) d.note("remove", {double(all.remove(world, camera, d.completed)), double(all.bytes())});
            if (one(40)) {
                const bool ok = all.shutdown(d.completed);
                gone += ok, ready = ready && !ok;
                d.note("shutdown", {double(ok), double(all.bytes())});
            }
            if (one(80)) all.shutdownAfterGpuIdle(), ready = false;
        }
        all.shutdownAfterGpuIdle();
        d.note("gone", {double(d.textures.size())});
    }
    std::printf("%u views, %u seen, %u put over the scene, %u times all gone\n", views, seen, put, gone);
    return end(d, "cameras");
}

static RtFrameResources scene() {
    RtFrameResources s;
    s.available = !one(40), s.tlas = {one(40) ? 0 : 30u}, s.materials = {one(40) ? 0 : 31u}, s.instances = {one(40) ? 0 : 32u}, s.textures = {one(40) ? 0 : 33u};
    s.textureCapacity = one(40) ? 0 : one(40) ? 600 : 256, s.instanceRecords = one(40) ? 0 : 1 + below(one(20) ? 20000000 : 90), s.materialRecords = one(40) ? 0 : 1 + below(70);
    for (uint32_t i = below(5); i > 0; --i) s.geometry.push_back({40 + i});
    return s;
}
static HybridLightingBuffer buffer(uint32_t id, uint64_t bytes) {
    if (one(50)) bytes -= 1 + below(uint32_t(bytes));
    if (one(90)) id = 60 + below(5);
    return {{one(70) ? 0 : id}, bytes + below(3)};
}

static uint64_t corners(int fails) {
    r.seed(23 + uint32_t(fails));
    Card d;
    uint32_t encoded = 0, consumed = 0, fenced = 0;
    for (int game = 0; game < 200; ++game) {
        d.fails = fails, d.healthy = true, backend(d, uint32_t(game));
        HybridAoOwner owner;
        for (int k = 0; k < 60; ++k) {
            d.next();
            if (one(90)) d.healthy = false;
            if (one(300)) d.fence = 1;
            if (one(200)) d.completed = d.fence;
            d.tables.supported = !one(60);
            HybridAoViewRequest q;
            q.width = 1 + below(one(5) ? 64 : 16), q.height = 1 + below(16), q.samples = 1 + below(one(20) ? 1100 : 4);
            q.memoryBudget = one(4) ? below(600000) : 90000000, q.workBudget = one(9) ? below(20000) : 1ull << 40;
            q.radius = one(40) ? 0.f : 1.f, q.tolerance = one(40) ? -1.f : 0.01f, q.distanceError = real(0, 0.01), q.certifiedMaterialRecords = !one(40), q.completeCoverage = !one(3);
            HybridAoReceiverParams p{};
            for (int i = 0; i < 16; ++i) reinterpret_cast<float*>(&p)[i] = real(-1, 1);
            float* limits = reinterpret_cast<float*>(&p) + 20;
            limits[0] = 1, limits[1] = 0.01f, limits[2] = 0.001f, limits[3] = one(40) ? 2.f : 1.f;
            p.dimensions[0] = one(40) ? 3 : q.width, p.dimensions[1] = q.height, p.dimensions[2] = q.width * 2, p.dimensions[3] = q.height * 2;
            const gfx::TextureHandle depth{one(40) ? 0 : 5u}, surface{one(40) ? 5u : 6u};
            const auto s = scene();
            const auto out = owner.run(d, s, depth, surface, p, q, uint32_t(k), [&](gfx::Device& c, HybridLightingBuffer ao, HybridLightingBuffer places, uint32_t w, uint32_t h) {
                static_cast<Card&>(c).note("consumer", {double(ao.handle.id), double(ao.bytes), double(places.handle.id), double(places.bytes), double(w), double(h)});
                if (one(40)) throw std::runtime_error("no");
                return !one(9);
            });
            encoded += out.encoded, consumed += out.consumed, fenced += out.fenced;
            const uint64_t until = one(2) ? d.completed : UINT64_MAX;
            d.note("corners", {double(out.encoded), double(out.consumed), double(out.fenced), double(owner.bytes()), double(owner.canShutdown(until))});
            d.healthy = true;
            if (one(50)) d.note("shutdown", {double(owner.shutdown(d.completed))});
            if (one(80)) owner.shutdownAfterGpuIdle();
        }
        owner.shutdownAfterGpuIdle();
        d.note("gone", {double(d.buffers.size()), double(owner.bytes())});
    }
    std::printf("%u encoded, %u consumed, %u fenced\n", encoded, consumed, fenced);
    return end(d, "corners");
}

static uint64_t steps() {
    r.seed(77);
    Card d;
    d.fails = 15;
    std::array<uint32_t, 11> good{};
    HybridNativeRuntime room;
    std::array<DepthResources, 2> levels;
    LumaWeaveTextureRetirement old;
    for (int i = 0; i < 60000; ++i) {
        ++d.fence, d.completed = d.fence - 1, d.healthy = !one(60);
        backend(d, one(9) ? 4 : below(4));
        if (one(40)) d.about.rayTracingHardware = false;
        if (one(40)) d.about.rayTracing = false;
        const int kind = i % 11;
        const uint32_t n = one(60) ? 0 : 1 + below(one(30) ? 1u << 31 : 5000);
        const uint64_t wide = n, work = one(9) ? below(uint32_t(std::min<uint64_t>(wide * 5 + 1, UINT32_MAX))) : 1ull << 50;
        const gfx::ComputeHandle kernel{one(50) ? 0 : 9u}, second{one(50) ? 0 : 10u}, third{one(50) ? 0 : 11u};
        const auto s = scene();
        int orders = one(4) ? int(below(5)) : 99;
        const auto order = [&] { return d.note("order"), orders-- != 0; };
        const auto image = [](uint32_t id) { return gfx::TextureHandle{one(60) ? 0 : one(60) ? 70 : id}; };
        int ok = 0;
        HybridNativePackParams pack{{n, one(30) ? 2u : 1u, below(one(30) ? 3 : 2), below(3)}, {one(30) ? -1.f : 0.01f, 1, 2, 3}};
        switch (kind) {
        case 0: {
            const auto a = buffer(60, wide * 128 + 1), b = buffer(61, wide * 32 + 1);
            ok = dispatchHybridEvidenceFusion(d, kernel, a, b, n, work);
            break;
        }
        case 1: {
            const auto a = buffer(60, wide * 32 + 1), b = buffer(61, wide * 32 + 1);
            const float width = one(20) ? -1.f : one(20) ? NAN : real(0, 2);
            ok = dispatchHybridEvidenceConvert(d, kernel, a, b, n, width, work);
            break;
        }
        case 2: {
            const bool answers = one(2);
            const auto a = buffer(60, wide * (answers ? 32 : 64) + 1), b = buffer(61, wide * 32 + 1), c = buffer(62, wide * 32 + 1);
            ok = dispatchHybridLightingResolve(d, kernel, answers, a, answers ? HybridLightingBuffer{} : b, c, n, work);
            break;
        }
        case 3: {
            const auto a = buffer(60, wide * 32 + 1), b = buffer(one(60) ? 31 + below(2) : 61, wide * 32 + 1);
            ok = dispatchHybridMaterialQuery(d, kernel, s, a, b, n, work);
            break;
        }
        case 4: {
            const auto a = buffer(60, wide * 32 + 1), b = buffer(61, wide * 32 + 1);
            ok = dispatchHybridNativeQuery(d, kernel, s.tlas, a, b, n, one(30) ? 256 : below(256), work);
            break;
        }
        case 5: {
            HybridTraceFrameBuffers b;
            b.rays = buffer(60, wide * 32 + 1), b.nativeHits = buffer(61, wide * 32 + 1), b.evidence = buffer(62, wide * 128 + 1), b.fused = {};
            if (one(2)) ok = dispatchHybridNativePack(d, kernel, b, pack, work);
            else b.fused = buffer(63, wide * 32 + 1), ok = encodeHybridNativeBatch(d, s, kernel, second, third, b, pack, work, order);
            break;
        }
        case 6: {
            HybridTraceFrameBuffers b;
            b.rays = buffer(60, wide * 32 + 1), b.nativeHits = buffer(61, wide * 32 + 1), b.evidence = buffer(62, wide * 128 + 1), b.fused = buffer(63, wide * 32 + 1);
            HybridBackendRequest q{!one(20), !one(4), !one(4), !one(4), !one(4)};
            HybridBackendResources have{!one(4), !one(4), !one(4), !one(9), !one(4)};
            HybridTraceFrameBudget w{one(5) ? 0 : 1 + wide, one(9) ? wide / 2 : wide, one(4) ? 0 : wide, one(20) ? 0 : wide * 4, one(20) ? 0 : wide * 4};
            const uint64_t total = one(9) ? below(70000) : 1ull << 50;
            d.note("who", {double(selectHybridBackend(d, q, have))});
            const auto call = [&](const char* name) {
                return [&d, name](const HybridTraceFrameBuffers& x, uint32_t count, uint64_t limit) { return d.note(name, {double(x.rays.handle.id), double(count), double(limit)}), !one(20); };
            };
            const auto put = [&](const HybridTraceFrameBuffers& x, uint32_t count, bool a, bool h, bool c, uint64_t limit) {
                return d.note("pack", {double(x.evidence.handle.id), double(count), double(a), double(h), double(c), double(limit)}), !one(20);
            };
            const auto result = encodeHybridTraceFrame(d, q, have, s, kernel, second, b, n, w, total, call("screen"), call("software"), put, order);
            d.note("frame", {double(result)}), ok = result == HybridTraceFrameResult::Encoded;
            break;
        }
        case 7: {   // room for rays, over many turns
            if (one(9)) room.shutdownAfterGpuIdle();
            if (one(3)) {
                const uint32_t many = one(30) ? 0 : 1 + below(4000);
                const uint64_t memory = one(9) ? below(900000) : 1ull << 40;
                d.note("room", {double(room.initialize(d, many, 256, memory)), double(room.bytes())});
            }
            HybridLightingBuffer rays;
            const bool got = room.acquire(one(20) ? 0 : d.completed, rays);
            d.note("lease", {double(got), double(rays.handle.id), double(rays.bytes)});
            pack.counts[0] = one(30) ? 0 : 1 + below(1500);
            auto same = s;
            if (!one(20)) same.textureCapacity = 256;
            ok = room.encode(same, pack, one(9) ? below(9000) : 1u << 30, order);
            d.note("result", {double(ok), double(room.result().handle.id), double(room.result().bytes)});
            if (!one(30)) d.note("finish", {double(room.finish(one(60) ? 0 : d.fence))});
            break;
        }
        case 8: {   // corners in that room
            const uint32_t count = one(40) ? 0 : 1 + below(300), each = one(40) ? 1025 : 1 + below(4);
            const auto places = buffer(64, count * 48 + 1), ranges = buffer(65, count * 16 + 1), evidence = buffer(66, uint64_t(count) * each * 32 + 1), out = buffer(67, count * 32 + 1);
            auto same = s;
            if (!one(20)) same.textureCapacity = 256;
            const uint64_t limit = one(9) ? below(20000) : 1u << 30;
            if (one(2)) ok = encodeHybridNativeAoGpu(d, room, same, kernel, second, third, places, ranges, evidence, out, count, each, uint32_t(i), d.completed, pack, one(30) ? -1.f : 0.1f, limit, order);
            else ok = encodeHybridNativeAoFrame(d, room, same, kernel, third, places, ranges, evidence, out, count, each, uint32_t(i), d.completed, pack, limit,
                    [&](HybridLightingBuffer a, HybridLightingBuffer b, uint32_t all) { return d.note("convert", {double(a.handle.id), double(b.handle.id), double(all)}), !one(20); }, order);
            d.note("finish", {double(room.finish(d.fence))});
            break;
        }
        case 9: {   // levels of the depth
            auto& l = levels[below(2)];
            if (one(2)) {
                if (one(2)) l.releaseAfterCompletion(d);
                else l.retire(old, one(9) ? 0 : d.fence);
                if (old.pendingCount() > 20) old.drainAfterGpuIdle([&](gfx::TextureHandle t) { d.destroyTexture(t); });
            }
            const bool big = one(9);
            const ViewResourceKey key{1, below(2), 1, one(40) ? 0 : 1 + below(big ? 17000 : 300), 1 + below(200), false};
            const bool far = one(2), tiled = one(4);
            ok = l.allocate(d, key, one(5) ? below(400000) : 1ull << 40, far, tiled);
            d.note("levels", {double(ok), double(l.count()), double(l.bytes()), double(l.level(0).id), double(l.level(3).id), double(l.matches(key))});
            const auto from = image(71), to = image(72);
            const bool reversed = one(2), reduce = one(2);
            const uint32_t w = below(50), h = 1 + below(50);
            d.note("level", {double(dispatchDepthLevel(d, kernel, from, to, w, h, reversed, reduce, 1 + below(2)))});
            break;
        }
        default: {
            const uint32_t w = 1 + below(400), h = 1 + below(300);
            auto plan = planCompactAtlas(w, h, 8192, UINT64_MAX);
            if (one(20)) plan->levels[below(plan->count)].width += 1;
            if (one(20)) plan->levels[below(plan->count)].y += 900;
            if (one(20)) plan->count -= 1;
            if (one(40)) plan->count = 16;
            const auto a = image(73), b = image(74), c = image(75), to = image(76);
            const uint32_t x = one(40) ? w + 1 : 1 + below(w), y = one(40) ? 0 : 1 + below(h), far = one(20) ? below(300) : 64;
            auto u = uniforms();
            u.flags[0] = below(one(20) ? 4 : 3), u.flags[3] = below(2);
            const gfx::BufferHandle rays{one(3) ? 77u : 0};
            ok = dispatchFused(d, kernel, a, b, c, to, *plan, u, x, y, far, rays, one(9) ? uint64_t(x) * y / 2 : uint64_t(x) * y);
            const uint64_t limit = one(4) ? below(90000) : 1u << 30;
            d.note("hits", {double(allocateFusedHits(d, x, y, limit).id)});
        }
        }
        good[size_t(kind)] += uint32_t(ok);
        d.note("step", {double(kind), double(ok)});
    }
    std::printf("steps that went:");
    for (const uint32_t g : good) std::printf(" %u", g);
    std::printf("\n");
    return end(d, "steps");
}

static void speed() {
    Card d;
    backend(d, 1);
    r.seed(1);
    HybridCoordinator all;
    all.init(d, 1ull << 31);
    FusedUniforms u;
    u.params[0] = 1;
    CompositeInputs in;
    in.scene = {7}, in.neutral = {8}, in.material = {9}, in.specularWeight = {10}, in.environment = {11}, in.selectedDirect = {12}, in.depth = {5}, in.surface = {6};
    in.indirectDisjoint = in.directLobeExact = in.environmentLobeExact = true;
    auto a = std::chrono::steady_clock::now();
    const auto took = [&] { return std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - a).count() / 20000; };
    for (int k = 0; k < 20000; ++k) {
        ++d.fence, d.completed = d.fence - 1;
        auto* v = all.acquireAdaptive({1, 1, 1, 1920, 1080, false}, 8192, d.completed);
        v->run(d, all.pipelines(), {5}, {6}, {7}, u, 64);
        compositeView(d, all, *v, in, {20}, 1920, 1080, 7);
        all.markSubmitted(d.fence);
    }
    std::printf("  a picture along the screen %.2f us\n", took());
    HybridAoOwner owner;
    RtFrameResources s;
    s.available = true, s.tlas = {30}, s.materials = {31}, s.instances = {32}, s.textures = {33}, s.textureCapacity = 256, s.instanceRecords = s.materialRecords = 9;
    HybridAoViewRequest q;
    q.width = 480, q.height = 270, q.samples = 4, q.memoryBudget = q.workBudget = 1ull << 40, q.certifiedMaterialRecords = q.completeCoverage = true;
    HybridAoReceiverParams p{};
    float* limits = reinterpret_cast<float*>(&p) + 20;
    limits[0] = 1, limits[1] = 0.01f, limits[2] = 0.001f, limits[3] = 1;
    p.dimensions[0] = 480, p.dimensions[1] = 270, p.dimensions[2] = 1920, p.dimensions[3] = 1080;
    a = std::chrono::steady_clock::now();
    for (int k = 0; k < 20000; ++k) {
        ++d.fence, d.completed = d.fence - 1;
        owner.run(d, s, {5}, {6}, p, q, uint32_t(k), [](gfx::Device&, HybridLightingBuffer, HybridLightingBuffer, uint32_t, uint32_t) { return true; });
    }
    std::printf("  shadows in corners %.2f us\n", took());
}

int main() {
    const uint64_t a = cameras(0), b = cameras(10), c = corners(0), e = corners(10), f = steps();
    if (std::getenv("NEMI_TIME")) speed();
    return a == 0x58ffe2162f720f31ull && b == 0xd4d4b35c07fb672dull && c == 0x58a36c7685ce4403ull && e == 0x45eaa06a8dbb963bull && f == 0x8c8a3ab733c53479ull ? 0 : 1;
}
