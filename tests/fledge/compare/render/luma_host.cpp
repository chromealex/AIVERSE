#include "engine/render/LumaHost.h"
#if __has_include("engine/render/LumaScreen.cpp")
#define NEW 1
#include "engine/render/LumaScreen.cpp"
#endif
#include "engine/render/LumaWeaveHybridCompositeBridge.h"
#include "engine/render/LumaWeaveHybridAoComposite.h"
#include "engine/render/LumaWeaveHybridAtlasPack.h"
#include "engine/render/LumaWeaveHybridDepthPass.h"
#include "engine/render/LumaWeaveDdgiHost.h"
#include "engine/render/LumaWeaveDdgiVisibilityDispatch.h"
#include "engine/render/LumaWeaveHybridComposite.h"
#include "engine/render/LumaWeaveHybridResolve.h"
#include "engine/render/LumaWeaveHybridStreamingDepth.h"
#include "engine/render/Renderer3D.h"
#include "trace_device.h"
#include <random>
using namespace nemi;
using namespace nemi::render;
namespace { using RMat = nemi::render::mat4; }
static std::mt19937 r;
static uint32_t below(uint32_t n) { return uint32_t(r() % n); }
static bool one(uint32_t n) { return below(n) == 0; }
static float real(double a, double b) { return float(a + (b - a) * (double(r() >> 8) / 16777216.)); }
struct Card : TraceDevice {
    std::vector<std::pair<BufferReadFn, size_t>> asked;
    uint64_t frame = 1;
    bool waits = true;
    gfx::BufferHandle createBuffer(const gfx::BufferDesc& b) override {
        if (std::getenv("NEMI_DATA") && b.size < 4000 && b.data) for (size_t i = 0; i < b.size / 4; ++i) { float x; uint32_t u; std::memcpy(&x, (const char*)b.data + i * 4, 4), std::memcpy(&u, &x, 4), std::fprintf(stderr, "  %zu %u %.9g\n", i, u, x); }
        // Up to four triangles are one leaf; the tree before gave them in the order of its own sorting.
        if (b.data && b.size <= 256 && b.size % 64 == 0 && b.type == gfx::BufferType::Storage) {
            using Row = std::array<uint32_t, 16>;
            std::vector<Row> rows(b.size / 64);
            std::memcpy(rows.data(), b.data, b.size), std::sort(rows.begin(), rows.end());
            auto c = b;
            return c.data = rows.data(), TraceDevice::createBuffer(c);
        }
        return TraceDevice::createBuffer(b);
    }
    uint64_t frameSerial() const override { return frame; }
    bool supportsStorageUniformCompute(uint32_t) const override { return true; }
    bool supportsStorageBufferCopy() const override { return true; }
    bool canUpdateSharedBuffers() const override { return true; }
    bool readBufferRangeAsync(gfx::BufferHandle b, size_t at, size_t n, BufferReadFn to) override {
        note("read buffer", {double(b.id), double(at), double(n)});
        if (!good()) return false;
        return asked.emplace_back(std::move(to), n), true;
    }
    bool readBufferAsync(gfx::BufferHandle b, size_t n, BufferReadFn to) override { return readBufferRangeAsync(b, 0, n, std::move(to)); }
    void answer(bool all) {
        while (!asked.empty() && (all || !::one(3))) {
            auto [to, n] = std::move(asked.front());
            asked.erase(asked.begin());
            std::vector<uint8_t> bytes(n, 0);
            const uint32_t word = 0x4c534d46u;
            if (n == 4) std::memcpy(bytes.data(), &word, 4);
            to(std::move(bytes));
        }
    }
    bool waitForSubmittedGpuWork() override { note("wait submitted", {}); if (!waits) return false; completed = fence, answer(true); return true; }
    bool waitForResourceIdle() override { note("wait resources", {}); return waits; }
    void next() {
        ++frame;
        if (!::one(12)) ++fence;
        const uint32_t behind = 1 + below(3);
        if (!::one(6)) completed = std::max(completed, fence > behind ? fence - behind : 0);
        healthy = healthy ? !::one(200) : ::one(2);
        waits = !::one(60);
    }
};
static Card* card;
static void say(int64_t x) { card->add(uint64_t(x)); if (std::getenv("NEMI_SAY")) std::fprintf(stderr, "say %lld\n", (long long)x); }
static uint32_t shown[12];
enum L { SET, HDR, MESH, LAMPS, MOVING, WORLD, SETTLE, MAPS, MIXED, BEGIN, VIEW, END, PROBES, W, H, CORNERS, STEP, BUDGET, HOT, MEM, BYTES, MOST, KNOWN, EPOCH, SAME, JOBS, OTHERS, MWORLD, MCAM, REV, MODES, NEUTRAL, EXACT, STEPS, OUT, LINEAR, TAKES, TOKEN, PASSES, SIDE, SHINE, VP, MIRRORS, PATIENT, FENCE, STOP, F = 48 };
constexpr int R = 20;
struct Lamp { float x[16]; int64_t w[4]; };
struct Scene {
    std::vector<std::string> settings;
    std::vector<StaticShadowGeometry> meshes;
    std::vector<std::vector<Lamp>> lists;
    std::vector<int64_t> script;
    std::vector<float> reals;
    std::vector<RMat> view;
};
static hybrid::FusedUniforms clean, used;
static void tick(int64_t n) { used = clean, card->next(), card->answer(false), say(-1000 - n); }
static bool pages(int64_t a, int64_t b, int64_t c, int64_t e, int64_t g) { card->note("pages", {double(a), double(b), double(c), double(e), double(g)}); return !card->fails || b % 5; }
#ifndef NEW
bool VirtualShadowPass::setSunVsmSourceBounds(Renderer3D&, float3 lo, float3 hi) { return pages(-1, std::bit_cast<uint32_t>(lo.x), std::bit_cast<uint32_t>(hi.x), 0, 0); }
bool VirtualShadowPass::requestLocalVsmLumaCasterPages(Renderer3D&, const LumaWeaveRegistry& s, uint64_t, uint64_t, size_t faces, int jobs, uint64_t geometry) {
    return pages(int64_t(s.lights().size()), int64_t(s.revision()), int64_t(faces), jobs, int64_t(geometry));
}
struct Behind final : PostProcess {
    gfx::PassDesc scene{};
    bool linear = true, takes = true, mirrors = false;
    bool active() const override { return true; }
    bool linearScene() const override { return linear; }
    bool supportsLegacyLocalSurfaceLighting() const override { return takes; }
    bool wantsRayTracedReflections() const override { return mirrors; }
    bool wantsSpecularGBuffer() const override { return false; }
    void acceptRayTracing(const RtFrameResources& f) override { lit = bool(f.luma); }
    bool lit = false;
    gfx::PassDesc scenePass(const gfx::PassDesc&, int, int) override { return scene; }
    void resolve(gfx::Device&, const gfx::PassDesc&, const PostFrame&) override {}
};
static void told(const std::exception& e) { say(-7777); for (const char* c = e.what(); *c; ++c) say(uint8_t(*c)); }
static void text(const std::string& s) { for (char c : s) say(uint8_t(c)); }
static std::vector<PointLight> mapped(const std::vector<Lamp>& all) {
    std::vector<PointLight> out;
    for (const auto& l : all) {
        PointLight p;
        const float* x = l.x;
        p.pos = {x[0], x[1], x[2]}, p.dir = {x[3], x[4], x[5]}, p.color = {x[6], x[7], x[8]}, p.radius = x[9], p.intensity = x[10], p.cosInner = x[11], p.cosOuter = x[12], p.sourceRadius = x[13], p.halfLength = x[14];
        p.virtualShadowLifetime = uint64_t(l.w[0]), p.shadowMode = ShadowVisibilityMode(l.w[1]);
        out.push_back(p);
    }
    return out;
}
static std::vector<LumaLight> moving(const std::vector<Lamp>& all) {
    std::vector<LumaLight> out;
    for (const auto& l : all) {
        LumaLight p;
        const float* x = l.x;
        p.key = uint64_t(l.w[2]), p.virtualShadowLifetime = uint64_t(l.w[0]), p.position = {x[0], x[1], x[2]}, p.color = {x[6], x[7], x[8]}, p.radius = x[9], p.intensity = x[10];
        if (x[13] > 0) p.kind = LumaLightKind::Sphere, p.sourceRadius = x[13];
        p.castsShadows = l.w[3], p.shadowMode = ShadowVisibilityMode(l.w[1]);
        out.push_back(p);
    }
    return out;
}
static void play(Card& d, const Scene& s) {
    auto& behind = *new Behind;
    alignas(Renderer3D) static char fake[sizeof(Renderer3D)];
    auto& renderer = reinterpret_cast<Renderer3D&>(fake);
    LightSystem& now = *new (&renderer.lights) LightSystem;
    auto* h = new LumaHost;
    uint64_t tree = 1;
    for (size_t n = 0; n < s.script.size() / F; ++n) {
        const int64_t* f = &s.script[n * F];
        const float* x = &s.reals[n * R];
        tick(int64_t(n));
        behind.linear = f[LINEAR], behind.takes = f[TAKES], behind.mirrors = f[MIRRORS];
        now = LightSystem{};
        if (f[OTHERS] == 1) now.add(PointLight{});
        if (f[OTHERS] >= 2) now.linearScene_ = true, now.quality_ = f[OTHERS] == 2 ? LightQuality::High : LightQuality::Low, now.staticGrid_ = {5};
        if (f[SET] >= 0 && !h->pipeline) {
            try {
                h->initialize(d, Json::parse(s.settings[size_t(f[SET])]), behind, now, s.meshes[size_t(f[MESH])], mapped(s.lists[size_t(f[LAMPS])]), f[HDR]);
                say(h->enabled), text(h->fallback), shown[0] += h->enabled;
            } catch (const std::exception& e) {
                told(e), ++shown[1];
                if (!h->shutdown(d)) return;
                h = new LumaHost;
                continue;
            }
            tree = 1;
        }
        if (f[CORNERS]) say(h->enableMobileSoftwareAoOnly(d, behind, now)), text(h->softwareAoSetupError), say(h->mobileAoAvailable()), shown[2] += h->mobileAoAvailable();
        if (f[MOVING] >= 0) try { say(h->setDynamicLights(moving(s.lists[size_t(f[MOVING])]))); } catch (const std::exception& e) { told(e); }
        if (f[WORLD] >= 0) {
            tree += uint64_t(f[STEP]);
            const auto& m = s.meshes[size_t(f[WORLD])];
            try {
                GiChunkedGeometryBuilder b;
                for (size_t k = 0; k < 3; ++k) b.replace(1 + k, {m.triangles.begin() + long(m.triangles.size() * k / 3), m.triangles.begin() + long(m.triangles.size() * (k + 1) / 3)}, m.albedos);
                const auto w = b.publish();
                try { h->replaceGeometry(d, w, tree), say(int64_t(h->geometryRevision)); } catch (const std::exception& e) { told(e); }
            } catch (const std::exception&) {}
        }
        for (int k = f[SETTLE] ? 1 : 0; k < 2; ++k) try { h->update(d, k == 1), say(h->published); } catch (const std::exception& e) { told(e), ++shown[3]; }
        if (f[MIXED]) say(h->enableMobileHybrid(d, uint64_t(f[BUDGET])));
        if (f[BEGIN]) say(h->beginMobileHybridFrame(x[0], x[1], f[HOT]));
        if (f[PROBES]) say(h->enableMobileDdgi(d, uint64_t(f[MEM]), uint64_t(f[BYTES]), 5, uint64_t(f[MOST])));
        if (f[MAPS]) {
            SunVsmWorldBounds b{{x[2], x[3], x[4]}, {x[5], x[6], x[7]}};
            const bool ok = h->requestLocalShadows(renderer, b, uint64_t(f[EPOCH]), f[SAME], int(f[JOBS]));
            say(ok), shown[4] += ok;
        }
        text(h->localShadowStatus()), say(h->localShadowRequested());
        if (f[VIEW]) {
            hybrid::CompositeInputs in;
            in.selectedDirect = {900020}, in.neutral = {uint32_t(f[NEUTRAL])}, in.indirectDisjoint = f[EXACT] & 1, in.directLobeExact = f[EXACT] & 2, in.environmentLobeExact = f[EXACT] & 4;
            say(h->configureMobileHybridView({uint64_t(f[MWORLD]), uint64_t(f[MCAM]), 1, uint32_t(f[W]), uint32_t(f[H]), bool(f[REV])}, clean, uint32_t(f[STEPS]), uint32_t(f[MODES]), 4096, d.gpuCompletedFence(), in, {uint32_t(f[OUT])}));
        }
        if (h->pipeline) {
            auto& l = *h->pipeline;
            const int w = int(f[W]), hh = int(f[H]);
            behind.scene.colorTarget = {900001}, behind.scene.depthTarget = {900002};
            if (f[TOKEN]) l.beginView(uint64_t(f[TOKEN]));
            l.scenePass({}, w, hh);
            behind.lit = false, l.acceptRayTracing({});
            for (const bool y : {l.wantsMaterialReceiverPass(), l.wantsSurfaceReceiverPass(), l.allowsSunVsmMaterialReceivers(), l.allowsLegacyLocalVsmDirect(), l.wantsSurfaceGBuffer(), l.wantsSpecularGBuffer(), behind.lit}) say(y);
            if (f[PASSES]) {
                const auto p = l.materialReceiverPass(w, hh);
                say(p.colorTarget.id), l.materialReceiverPublished(p.colorTarget, w, hh);
                const auto q = l.surfaceReceiverPass(w, hh);
                say(q.colorTarget.id), l.surfaceReceiverPublished(q.colorTarget, w, hh);
            }
            l.acceptCheckedSurfaceReceiverFrame({}, false);
            if (f[SIDE]) l.acceptSurfaceGBuffer({900003}, w, hh);
            if (f[SHINE]) l.acceptSpecularGBuffer({900004}, {900005}, w, hh);
            PostFrame frame;
            frame.viewProj = s.view[size_t(f[VP])], frame.cameraPos = {1, 2, 3}, frame.width = w, frame.height = hh;
            l.resolve(d, {}, frame);
            say(l.stats().composited), say(l.stats().reusedPrevious), say(l.stats().submission.virtualShadows), say(l.hybridCompositedModes());
            shown[5] += l.stats().composited, shown[6] += l.hybridEncoded(), shown[7] += l.hybridCompositedModes() != 0;
            std::vector<std::pair<float3, float3>> boxes;
            l.receiverBounds(boxes);
            for (const auto& [a, b] : boxes) for (float y : {a.x, a.y, a.z, b.x, b.y, b.z}) say(std::bit_cast<uint32_t>(y));
        }
        h->tolerateMissedCompose = f[PATIENT];
        try { h->presented(), say(int64_t(h->composedFrames * 100000 + h->missedComposeFrames)); } catch (const std::exception& e) { told(e); }
        if (f[END]) say(h->endMobileHybridFrame(f[FENCE] ? d.gpuSubmissionFence() : 0));
        if (f[STOP]) { const bool ok = h->shutdown(d); say(ok), say(h->enabled), shown[8] += ok, shown[9] += !ok; }
    }
}
#else
template<class A, class T> static A arr(std::vector<T>& v) { return {reinterpret_cast<decltype(A{}.ptr)>(v.data()), int64_t(v.size() * sizeof(T) / sizeof(*A{}.ptr))}; }
struct Budget { std::shared_ptr<gfx::GpuAllocationBudget> budget; gfx::Device* device; };
static gfx::ComputeHandle mixed(gfx::Device& d, int32_t which) {
    using namespace hybrid;
    switch (which) {
    case 0: return createStreamingDepthPipeline(d);
    case 1: return createDepthPipeline(d);
    case 2: return createPackPipeline(d);
    case 3: return createFusedPipeline(d);
    case 4: return createResolvePipeline(d);
    case 5: return createCompositePipeline(d, true);
    default: return createCompositePipeline(d);
    }
}
static void play(Card& d, const Scene& s) {
    std::string settings;
    for (const auto& x : s.settings) settings += x + "\n";
    std::vector<StaticShadowGeometry::Triangle> tris;
    std::vector<float3> colors;
    std::vector<int64_t> meshes, whole, lists;
    std::vector<float> lamps, views, backs;
    for (const auto& m : s.meshes) {
        for (const size_t x : {tris.size(), m.triangles.size(), colors.size(), m.albedos.size()}) meshes.push_back(int64_t(x));
        tris.insert(tris.end(), m.triangles.begin(), m.triangles.end()), colors.insert(colors.end(), m.albedos.begin(), m.albedos.end());
    }
    for (const auto& l : s.lists) {
        lists.push_back(int64_t(whole.size() / 4)), lists.push_back(int64_t(l.size()));
        for (const auto& x : l) lamps.insert(lamps.end(), x.x, x.x + 16), whole.insert(whole.end(), x.w, x.w + 4);
    }
    for (const auto& m : s.view) { const RMat i = m.inverse(); views.insert(views.end(), m.m, m.m + 16), backs.insert(backs.end(), i.m, i.m + 16); }
    auto script = s.script;
    auto reals = s.reals;
    std::vector<int32_t> slots(5);
    const auto kernel = compute::ao_screen::apply();
    for (int i = 0; i < 5; ++i) slots[size_t(i)] = kernel.textureSlot(d.info().backend == gfx::Backend::Metal, i);
    Budget budget{{}, &d};
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    const fl_arr_f32 p{reinterpret_cast<float*>(&used), 116};
    const fl_arr_u32 u{reinterpret_cast<uint32_t*>(&used), 116};
    nemi_fdg_host_game(door.door(), given(luma_compose::kVertex), given(luma_compose::kFragment), given(luma_compose::kMetal), given(settings),
        {[](void* p, int32_t part, int32_t which) -> int32_t {
            auto& d = *static_cast<gfx::Device*>(p);
            using namespace hybrid;
            switch (part) { case 0: return id(made(d, which)); case 2: return int32_t(hybrid::createHybridAoComposite(d).id); case 3: return int32_t(mixed(d, which).id); case 4: switch (which) {
                case 0: return int32_t(createDdgiIrradiancePipeline(d).id);
                case 1: return int32_t(createDdgiVisibilityPipeline(d).id);
                case 2: return int32_t(createDdgiTemporalPipeline(d).id);
                case 3: return int32_t(createDdgiScrollPipeline(d).id);
                case 4: return int32_t(createDdgiSamplePipeline(d).id);
                case 5: return int32_t(createDdgiComposePipeline(d).id);
                default: return int32_t(createDdgiPbrPipeline(d).id);
                }
            default: return 0; }
        }, static_cast<gfx::Device*>(&d)},
        {[](void* u, int64_t n, bool take) -> bool {
             auto& r = *static_cast<Budget*>(u);
             if (take) { if (!r.budget) r.budget = r.device->acquireGpuAllocationBudget(); return r.budget && r.budget->reserve(size_t(n)); }
             if (r.budget) r.budget->retire(size_t(n), 0);
             return true;
         }, &budget},
        {[](void*, int32_t, int64_t) -> int64_t { return 0; }, nullptr}, {[](void*, int64_t) { used = clean, card->next(), card->answer(false); }, nullptr}, {[](void*, int64_t x) { say(x); }, nullptr},
        {[](void*, int64_t a, int64_t b, int64_t c, int64_t e, int64_t g) -> bool { return pages(a, b, c, e, g); }, nullptr}, arr<fl_arr_int>(slots), arr<fl_arr_LitTri>(tris), arr<fl_arr_vec3>(colors), arr<fl_arr_long>(meshes),
        arr<fl_arr_f32>(lamps), arr<fl_arr_long>(whole), arr<fl_arr_long>(lists), arr<fl_arr_long>(script), arr<fl_arr_f32>(reals), arr<fl_arr_f32>(views), arr<fl_arr_f32>(backs), arr<fl_arr_u32>(views), arr<fl_arr_u32>(backs), p, u);
}
#endif
static StaticShadowGeometry mesh(uint32_t n) {
    StaticShadowGeometry m;
    m.albedos.resize(3);
    for (auto& a : m.albedos) a = {real(0, 1), real(0, 1), real(0, 1)};
    for (uint32_t i = 0; i < n; ++i) {
        const float x = real(-9, 9), y = real(-3, 3), z = real(-9, 9);
        StaticShadowGeometry::Triangle t;
        t.a = {x, y, z}, t.b = {x + real(0.1, 1), y, z}, t.c = {x, y + 1, z + real(0, 1)}, t.surface = below(3);
        m.triangles.push_back(t);
    }
    return m;
}
static std::vector<Lamp> lamps(uint32_t n, bool map) {
    std::vector<Lamp> out(n);
    for (uint32_t i = 0; i < n; ++i) {
        Lamp& l = out[i];
        for (int k = 0; k < 3; ++k) l.x[k] = real(-20, 20);
        const auto way = normalize(float3{real(-1, 1), real(-1, 1), 0.3f});
        l.x[3] = way.x, l.x[4] = way.y, l.x[5] = way.z;
        for (int k = 6; k < 9; ++k) l.x[k] = real(0, 1.2);
        l.x[9] = real(0.5, 9), l.x[10] = real(0, 4), l.x[12] = one(3) ? real(0.2, 0.8) : -2.f, l.x[11] = l.x[12] > 0 ? l.x[12] + 0.1f : -2.f;
        l.x[13] = one(3) ? real(0.05, 0.9) * (one(4) ? 9.f : 1.f) * 0.3f : 0.f, l.x[14] = one(4) ? real(0.1, 2) : 0.f, l.x[15] = 0;
        if (!map && l.x[13] >= l.x[9]) l.x[13] = 0;
        l.w[0] = one(3) ? 1 + below(3) : 0, l.w[1] = one(2) ? below(5) : 0, l.w[2] = (int64_t(1 + below(2)) << 32) + i, l.w[3] = !one(4);
    }
    if (n && one(12)) out[below(n)].x[9] = -1;
    if (n && !map && one(9)) out[0].w[2] = 5;
    if (n > 1 && one(12)) out[1].w[2] = out[0].w[2];
    return out;
}
static std::string settings() {
    const char* q[] = {"balanced", "high", "ultra", "exact"};
    std::string s = "{\"quality\":\"" + std::string(q[below(4)]) + "\"";
    if (one(3)) s += ",\"backend\":\"gpu\"";
    if (one(4)) s += ",\"compose\":\"staticGrid\"";
    if (one(3)) s += ",\"exactShadowResolution\":\"half\"";
    if (one(3)) s += ",\"cellSize\":" + std::string(one(2) ? "2.5" : "0.6");
    if (one(4)) s += one(2) ? ",\"region\":{\"min\":[-5,-4,-5],\"max\":[4,4,5.5]}" : ",\"region\":[{\"min\":[-9,-4,-9],\"max\":[-1,4,-1]},{\"min\":[1,-1,1],\"max\":[3,3,3]}]";
    if (one(4)) s += ",\"additionalReceiverRegions\":[{\"min\":[-1,0,0],\"max\":[2,3,4]}]";
    if (one(2)) {
        s += ",\"localShadows\":{\"mode\":\"" + std::string(one(2) ? "auto" : one(2) ? "vsm" : one(2) ? "hybrid" : one(2) ? "off" : "rayTraced") + "\"";
        if (!one(3)) s += ",\"certified\":true";
        if (one(3)) s += ",\"diagnostics\":true";
        if (one(3)) s += ",\"faceBudget\":7";
        if (one(3)) s += ",\"pageJobs\":0";
        s += "}";
    }
    if (one(7)) {
        const char* bad[] = {",\"backend\":\"cpu\"", ",\"quality\":\"x\"", ",\"compose\":\"both\"", ",\"region\":[]", ",\"region\":{\"min\":[1,2],\"max\":[3,4,5]}", ",\"region\":[{\"min\":[1,2,3],\"max\":[0,4,5]}]", ",\"cellSize\":0.1",
            ",\"cellSize\":\"2\"", ",\"quality\":5", ",\"exactShadowResolution\":\"no\"", ",\"localShadows\":3", ",\"localShadows\":{\"mode\":3}", ",\"localShadows\":{\"mode\":\"x\"}", ",\"localShadows\":{\"certified\":1}",
            ",\"localShadows\":{\"faceBudget\":17}", ",\"localShadows\":{\"faceBudget\":2.5}", ",\"localShadows\":{\"pageJobs\":\"3\"}", ",\"localShadows\":{\"pageJobs\":-1}", ",\"localShadows\":{\"x\":1}", ",\"localShadows\":null",
            ",\"region\":{\"min\":[0,0,0],\"max\":[3,3,3]},\"additionalReceiverRegions\":4", ",\"region\":{\"min\":[0,0,0],\"max\":[3,3,3]},\"additionalReceiverRegions\":[4]", ",\"localShadows\":{\"diagnostics\":0}"};
        s = "{\"quality\":\"high\"" + std::string(bad[below(23)]);
        if (s.find("quality\":5") != std::string::npos) s = "{\"quality\":5";
        if (s.find("quality\":\"x") != std::string::npos) s = "{\"quality\":\"x\"";
    }
    return s + "}";
}
static Scene scene(int game) {
    Scene s;
    const bool calm = game % 3, mixes = game % 4 == 1;
    for (int i = 0; i < 6; ++i) s.settings.push_back(settings());
    for (int i = 0; i < 5; ++i) s.meshes.push_back(mesh(i == 4 ? 0 : 1 + below(60)));
    if (game % 37 == 5) s.meshes[2] = mesh(8300);
    if (one(6) && !s.meshes[3].triangles.empty()) s.meshes[3].triangles[0].b.y = NAN;
    for (int i = 0; i < 7; ++i) s.lists.push_back(lamps(i == 0 ? 0 : 1 + below(12), i < 4));
    if (game % 37 == 7) s.lists[2] = lamps(4097, true);
    if (game % 37 == 9) s.lists[5] = lamps(4097, false);
    for (int i = 0; i < 3; ++i) { RMat m; for (float& x : m.m) x = real(-2, 2); s.view.push_back(m); }
    float* c = reinterpret_cast<float*>(&clean);
    for (int i = 0; i < 116; ++i) c[i] = real(0.1, 1);
    for (auto& x : clean.flags) x = 0;
    clean.params[3] = 0.5f;
    int64_t w = 40 + below(50), h = 30 + below(40), vp = 0;
    for (int k = 0; k < 50; ++k) {
        int64_t f[F]{};
        float x[R]{};
        f[SET] = k == 0 || one(3) ? below(6) : int64_t(-1), f[HDR] = !one(15), f[MESH] = below(5), f[LAMPS] = below(4);
        f[MOVING] = one(calm ? 12 : 3) ? 4 + below(3) : int64_t(-1), f[WORLD] = one(calm ? 12 : 3) ? below(5) : int64_t(-1), f[STEP] = !one(5), f[SETTLE] = !one(3);
        f[MAPS] = one(2), f[MIXED] = mixes && (k < 3 || one(20)), f[BEGIN] = mixes && !one(12), f[VIEW] = mixes && !one(9), f[END] = mixes && !one(12);
        f[PROBES] = one(20), f[CORNERS] = one(calm ? 40 : 9);
        if (one(12)) w = 40 + below(50), h = 30 + below(40);
        f[W] = w, f[H] = h, f[BUDGET] = one(20) ? below(20000) : 100000000, f[HOT] = one(20), f[MEM] = one(6) ? 0 : 1000000, f[BYTES] = 100000000, f[MOST] = one(6) ? below(6) : 100;
        f[EPOCH] = !one(9), f[SAME] = !one(9), f[JOBS] = one(3) ? int64_t(-1) : below(50), f[OTHERS] = one(calm ? 30 : 5) ? 1 + below(3) : 0;
        f[MWORLD] = 1, f[MCAM] = 1 + one(6), f[REV] = one(30), f[MODES] = one(12) ? below(9) : 7, f[NEUTRAL] = one(20) ? 0 : 900010, f[EXACT] = one(3) ? below(8) : 7, f[STEPS] = one(20) ? below(300) : 32, f[OUT] = one(20) ? 0 : 900011;
        f[LINEAR] = !one(20), f[TAKES] = !one(20), f[TOKEN] = one(2) ? 1000 + k : 0, f[PASSES] = !one(12), f[SIDE] = !one(6), f[SHINE] = !one(3);
        if (one(4)) vp = below(3);
        f[VP] = vp, f[MIRRORS] = one(4), f[PATIENT] = !one(3), f[FENCE] = !one(20), f[STOP] = one(calm ? 25 : 9);
        x[0] = real(1, 30), x[1] = 16;
        for (int i = 2; i < 5; ++i) x[i] = real(-50, 0), x[i + 3] = real(one(30) ? -60 : 0, 50);
        f[KNOWN] = SunVsmWorldBounds{{x[2], x[3], x[4]}, {x[5], x[6], x[7]}}.valid();
        s.script.insert(s.script.end(), f, f + F), s.reals.insert(s.reals.end(), x, x + R);
    }
    return s;
}
int main(int n, char** v) {
    const int first = n > 1 ? std::atoi(v[1]) : 0, last = n > 1 ? first + 1 : 600;
    for (const int fails : {0, 40}) for (int game = first; game < last; ++game) {
        r.seed(uint32_t(game * 2 + (fails ? 1 : 0)) + 100);
        Card d;
        card = &d;
        d.about.backend = game % 11 == 4 ? gfx::Backend::GLES3 : game % 2 ? gfx::Backend::Vulkan : gfx::Backend::Metal;
        d.made = 1000, d.fence = 5;
        const Scene s = scene(game);
        d.fails = fails;
        play(d, s);
        std::printf("%d/%d %016llx %llu\n", game, fails, (unsigned long long)d.hash, (unsigned long long)d.calls);
        std::fflush(stdout);
        d.asked.clear();
    }
    for (uint32_t x : shown) std::fprintf(stderr, "%u ", x);
}
