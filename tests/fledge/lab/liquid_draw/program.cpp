// LiquaRenderer against liquid_draw.fdg: every call to the device, on random liquids, cameras and settings.
#include "engine/fluid/LiquaRender.h"
#ifdef OLD
#include "engine/fluid/LiquaRender.cpp"
#endif
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/render/shaders/generated/liqua_draw.h"
#ifndef OLD
#define Vec3 FledgeVec3
#include "engine/fledge/generated/nemi_fdg.h"
#undef Vec3
#endif
#include "tests/fledge/trace_device.h"
#include <functional>
#include <condition_variable>
#include <mutex>
#include <random>
#include <thread>
using namespace nemi; using namespace nemi::fluid; using render::float3;
static std::mt19937_64 rng;
static int64_t in(int64_t a, int64_t b) { return b <= a ? a : a + int64_t(rng() % uint64_t(b - a + 1)); }
static bool chance(int p) { return in(0, 99) < p; }
static float part(float a, float b) { return a + (b - a) * float(in(0, 1 << 20)) / float(1 << 20); }
static Real milli(int64_t a, int64_t b) { return Real::fromRatio(in(a, b), 1000); }
static Vec3 vec(int64_t a, int64_t b) { const Real x = milli(a, b), y = milli(a, b), z = milli(a, b); return {x, y, z}; }
static int kinds[8];

struct Out { bool ok; size_t count, sent; uint32_t front, thick; std::string error; };
struct Side {   // what the test asks of either renderer
    virtual ~Side() = default;
    TraceDevice d;
#ifdef OLD
    LiquaRenderer r;
#endif
};
static float words[120]; static int64_t nums[12]; static std::vector<float> at; static std::vector<uint32_t> mat;
static LiquaRenderMaterial lookOf() { LiquaRenderMaterial m; m.color = {words[0], words[1], words[2]}; m.opacity = words[3]; m.emission = words[4]; m.hotTemp = words[5]; m.coldTemp = words[6]; m.absorption = words[7]; return m; }

static void scene(TraceDevice& d, int turns, const std::function<Out(int)>& run) {
    for (int i = 0; i < turns; ++i) {
        d.fails = chance(10) ? 120 : 0;
        int what = i == 0 ? 1 : 0;
        if (!what) { const int dice = int(in(0, 99)); what = dice < 4 ? 1 : dice < 35 ? 2 : dice < 62 ? 3 : dice < 85 ? 4 : dice < 98 ? 5 : 6; }
        std::memset(nums, 0, sizeof nums);
        if (what == 2) {
            const int n = int(chance(8) ? 0 : chance(10) ? in(1000, 5000) : in(1, 300));
            at.assign(size_t(n) * 4 + 4, 0); mat.assign(size_t(n) + 1, 0);
            for (int k = 0; k < n; ++k) {
                for (int a = 0; a < 3; ++a) at[size_t(4 * k + a)] = part(-20, 20);
                at[size_t(4 * k + 3)] = chance(3) ? NAN : chance(3) ? INFINITY : part(-2000, 9000);
                mat[size_t(k)] = uint32_t(in(0, 11));
            }
            nums[1] = n;
        } else if (what == 3) {
            for (int k = 0; k < 32; ++k) words[k] = part(-2, 2);
            for (int k = 32; k < 35; ++k) words[k] = chance(4) ? 0 : part(-1, 1);
            words[35] = part(0, 1);
            nums[1] = chance(4) ? 0 : in(1, 5) * 160 + in(0, 3); nums[2] = in(1, 3) * 100;
            nums[3] = chance(50);
            if (chance(40)) { nums[4] = in(1, chance(70) ? 40 : 6000); nums[5] = chance(97) ? 901 : 0; nums[6] = chance(97) ? 902 : 0; nums[7] = in(0, 50) * 3 + (chance(5) ? 1 : 0); }
        } else if (what == 4) {
            nums[1] = chance(70) ? 0 : 12; nums[2] = chance(50) ? 77 : 0; nums[3] = chance(70);
        } else if (what == 5) {
            for (float& x : words) x = part(-5, 5);
            words[8] = part(0.001f, 0.4f); words[10] = part(-0.01f, 0.2f); words[11] = part(-0.01f, 0.2f);
            nums[1] = in(0, 7); nums[2] = in(0, 9); nums[3] = in(1, 4); nums[4] = in(0, 10); nums[5] = chance(60) ? 0 : in(1, 3);
        }
        const Out o = run(what);
        kinds[what] += o.ok;
        d.note("result", {double(o.ok), double(o.count), double(o.sent), double(o.front), double(o.thick)});
        d.word(o.error.c_str());
    }
}
static void places(TraceDevice& d) {
    LiquaSolver s; LiquaParams p;
    p.h = milli(80, 400); p.boxLo = vec(-6000, 3000); p.boxHi = p.boxLo + vec(1000, 3000);
    s.configure(p);
    for (int i = int(in(1, 60)); i > 0; --i) { const Vec3 a = p.boxLo + vec(0, 3000); const auto m = uint32_t(in(0, 7)); const Real heat = milli(0, 900000); s.addParticle(a, {}, m, heat); }
    std::vector<float> out(s.size() * 4);
#ifdef OLD
    std::vector<LiquaRenderParticle> r;
    liquaRenderParticles(s, r);
    for (size_t i = 0; i < r.size(); ++i) { out[4 * i] = r[i].x; out[4 * i + 1] = r[i].y; out[4 * i + 2] = r[i].z; out[4 * i + 3] = r[i].temperature; }
#else
#if NEMI_NUMERIC_FLOAT
    using L = fl_arr_Float; using R = ::Float;
#define SEEN nemi_fdg_lab_seen_float
#else
    using L = fl_arr_Fix; using R = ::Fix;
#define SEEN nemi_fdg_lab_seen
#endif
    auto l = liquaSetup(p);
    const auto line = [](const void* q, size_t n) { return L{static_cast<R*>(const_cast<void*>(q)), int64_t(n)}; };
    SEEN(line(l.setup.data(), l.setup.size()), {l.counts.data(), int64_t(l.counts.size())}, line(s.positions().data(), s.size() * 3), line(s.temperatures().data(), s.size()), {out.data(), int64_t(out.size())});
#endif
    d.bytes(out.data(), out.size() * 4);
}

static uint64_t play() {
    TraceDevice d;
    const int turns = int(in(5, 60));
#ifdef OLD
    LiquaRenderer r;
    scene(d, turns, [&](int what) -> Out {
        bool ok = false;
        switch (what) {
            case 1: ok = r.init(d); break;
            case 2: {
                std::vector<LiquaRenderParticle> p; p.resize(size_t(nums[1]));
                for (size_t i = 0; i < p.size(); ++i) p[i] = {at[4 * i], at[4 * i + 1], at[4 * i + 2], at[4 * i + 3], mat[i]};
                ok = r.upload(p); break;
            }
            case 3: {
                LiquaCamera c;
                std::memcpy(c.view.m, words, 64); std::memcpy(c.proj.m, words + 16, 64);
                c.width = int(nums[1]); c.height = int(nums[2]); c.depthZeroToOne = nums[3]; c.lightDir = {words[32], words[33], words[34]}; c.ambient = words[35];
                LiquaRenderer::WaterSurface w; w.vb = {uint32_t(nums[5])}; w.ib = {uint32_t(nums[6])}; w.indices = uint32_t(nums[7]); w.count = size_t(nums[4]);
                ok = r.prepare(c, w); break;
            }
            case 4: r.composite(gfx::PixelFormat(nums[1]), {uint32_t(nums[2])}, nums[3]); break;
            case 5: {
                r.setMaterial(uint32_t(nums[1]), nums[2] < 5 ? liquaRenderPreset(LiquaPreset(nums[2])) : lookOf());
                r.setRadius(words[8]); r.setRefraction(words[9]); r.setThicknessScale(liquaThicknessScale(words[10], words[11])); r.setResolutionScale(int(nums[3]));
                std::vector<LiquaRenderer::ClipBox> b; b.resize(size_t(nums[4])); for (size_t i = 0; i < b.size(); ++i) std::memcpy(&b[i], words + 12 + 6 * i, 24);
                std::vector<LiquaRenderer::FadeCircle> c; c.resize(size_t(nums[5])); for (size_t i = 0; i < c.size(); ++i) std::memcpy(&c[i], words + 72 + 4 * i, 16);
                r.setClipBoxes(b); r.setFadeCircles(c); break;
            }
            default: r.shutdown();
        }
        return {ok, r.particles(), r.uploadBytes(), r.surfaceTexture().id, r.thicknessTexture().id, r.error()};
    });
    r.shutdown();
#else
    gfx::DeviceDoor door(d);
    namespace m = render::liqua_draw;
    fl_str texts[15];
    const char* plain[] = {m::depth::kVertex, m::depth::kFragment, m::depth::kMetal, m::thickness::kVertex, m::thickness::kFragment, m::thickness::kMetal,
        m::smooth_depth::kVertex, m::smooth_depth::kFragment, m::smooth_depth::kMetal, m::composite::kVertex, m::composite::kFragment, m::composite::kMetal, m::mesh::kVertex, m::mesh::kFragment, m::mesh::kMetal};
    for (int i = 0; i < 15; ++i) texts[i] = fl_cstr(plain[i]);
    at.assign(4 * 5004, 0); mat.assign(5004, 0);
    std::vector<float> atRoom(4 * 5004); std::vector<uint32_t> matRoom(5004);
    std::string error;
    // the scene is a loop of its own and so is the lab: one of them runs on a thread of its own turns by a recorded list
    struct Step { int what; int64_t n[12]; float f[120]; std::vector<float> at; std::vector<uint32_t> mat; };
    int64_t w[12]{}; float f[120]{};
    // The answers of a step are needed only for what the device writes down, so the scene asks here for one step at a time through fibers made of threads.
    std::mutex lock; std::condition_variable wake; int phase = 0, next = 0; bool ends = false;   // phase 0: scene, 1: lab
    std::thread lab([&] {
        auto turn = [&](int i) -> int {
            std::unique_lock<std::mutex> l(lock);
            if (i) { phase = 0; wake.notify_all(); }
            wake.wait(l, [&] { return phase == 1; });
            return ends ? 0 : next;
        };
        auto say = [&](fl_str s) { error = s.len < 0 ? std::string(s.ptr) : std::string(s.ptr, size_t(s.len)); return true; };
        using T = decltype(turn); using S = decltype(say);
        nemi_fdg_lab_show(door.door(), {texts, 15}, {w, 12}, {f, 120}, {atRoom.data(), int64_t(atRoom.size())}, {matRoom.data(), 5004},
            {[](void* c, int32_t i) { return int32_t((*static_cast<T*>(c))(i)); }, &turn}, {[](void* c, fl_str s) { return (*static_cast<S*>(c))(s); }, &say});
    });
    scene(d, turns, [&](int what) -> Out {
        std::unique_lock<std::mutex> l(lock);
        std::memcpy(w, nums, sizeof w); std::memcpy(f, words, sizeof f);
        if (what == 2) { std::copy(at.begin(), at.end(), atRoom.begin()); std::copy(mat.begin(), mat.end(), matRoom.begin()); }
        w[0] = 0; next = what; phase = 1; wake.notify_all();
        wake.wait(l, [&] { return phase == 0; });
        return {w[0] != 0, size_t(w[8]), size_t(w[9]), uint32_t(w[10]), uint32_t(w[11]), error};
    });
    { std::unique_lock<std::mutex> l(lock); ends = true; phase = 1; wake.notify_all(); }
    lab.join();
#endif
    places(d);
    if (!d.buffers.empty() || !d.textures.empty()) std::printf("left behind\n");
    return d.hash;
}
int main(int, char** v) {
    const int seed = std::atoi(v[2]), n = std::atoi(v[3]) * 100;
    for (int i = 0; i < n; ++i) { rng.seed(uint64_t(seed) * 100000 + uint64_t(i)); std::printf("%d %016llx\n", i, (unsigned long long)play()); }
    std::fprintf(stderr, "open %d upload %d prepare %d\n", kinds[1], kinds[2], kinds[3]);
}
