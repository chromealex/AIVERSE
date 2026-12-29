#include "engine/render/LumaWeaveDdgiHost.h"
#include "engine/render/LumaWeaveDdgiVisibilityDispatch.h"
#include "engine/compute/fledge/DeviceDoor.h"
#ifdef NEW
#include "engine/fledge/Call.h"
#include "engine/fledge/generated/nemi_fdg.h"
#endif
#include "trace_device.h"
#include <random>
using namespace nemi;
using namespace nemi::render;
using namespace nemi::render::hybrid;
static std::mt19937 r;
static uint32_t below(uint32_t n) { return uint32_t(r() % n); }
static bool one(uint32_t n) { return below(n) == 0; }
static double real(double a, double b) { return a + (b - a) * (double(r() >> 8) / 16777216.); }
struct Card : TraceDevice {
    void next() {
        if (!::one(9)) ++fence;
        if (::one(200)) fence = 0;
        else if (!fence) fence = completed + 5;
        const uint32_t behind = 1 + below(3);
        if (!::one(5)) completed = std::max(completed, fence > behind ? fence - behind : 0);
        healthy = healthy ? !::one(120) : ::one(2);
    }
};
static Card* card;
static void say(int64_t x) { card->add(uint64_t(x)); if (std::getenv("NEMI_SAY")) std::fprintf(stderr, "say %lld\n", (long long)x); }
enum L { OP, KEY, SET, ROOM, FRAME, HOT, RAYS, MOST, Q, MAT, WEIGHT, BASE, TO, SLOT, W, H, CAP, LAMPS, READS, LEVEL, REV, BYTES, TEXELS, FIRST, PROBES, X, Y, Z, WHOLE, MEM, GPU, F };
enum D { MS, WANTED, RANGE, BIAS, LEAST, POWER, FADE, KEEP, LIMIT, FAST, UNKNOWN, PX, PY, PZ, G };
struct Row { int64_t f[F]{}; double g[G]{}; };
struct Scene {
    std::vector<Row> rows;
    std::vector<DdgiViewKey> keys;
    std::vector<std::vector<DdgiCascadePlan>> sets;
    uint64_t least, most;
};
static void tick(int64_t n) { card->next(), say(-1000 - n); }
static uint32_t shown[16], done[2];
#ifndef NEW
static void play(Card& d, const Scene& s) {
    auto h = std::make_unique<DdgiHost>(s.least, s.most);
    gfx::ComputeHandle own[2]{};
    for (size_t n = 0; n < s.rows.size(); ++n) {
        const auto* f = s.rows[n].f;
        const auto* g = s.rows[n].g;
        tick(int64_t(n));
        if (!own[0].valid()) own[0] = createDdgiIrradiancePipeline(d);
        if (!own[1].valid()) own[1] = createDdgiVisibilityPipeline(d);
        const auto& key = s.keys[size_t(f[KEY])];
        const auto b = [](int64_t x) { return gfx::BufferHandle{uint32_t(x)}; };
        auto* nest = h->registry_.find(key);
        auto* v = nest ? nest->volume(size_t(f[LEVEL])) : nullptr;
        ++shown[f[OP]];
        switch (f[OP]) {
        case 0: say(h->beginFrame(uint32_t(f[FRAME]), g[MS], g[WANTED], f[HOT])); break;
        case 1: { auto* o = h->configureView(key, s.sets[size_t(f[SET])], uint32_t(f[ROOM])); say(o ? int64_t(o->size()) : -1); shown[14] += o != nullptr; break; }
        case 2: for (const auto& a : h->schedule(uint32_t(f[RAYS]), uint32_t(f[MOST]))) say(int64_t(a.volume)), say(a.probes), say(a.raysPerProbe); break;
        case 3: {
            const bool ok = h->resolve(key, b(f[Q]), b(f[MAT]), b(f[WEIGHT]), b(f[BASE]), {uint32_t(f[TO])}, uint32_t(f[SLOT]), uint32_t(f[W]), uint32_t(f[H]), uint32_t(f[CAP]), uint64_t(f[LAMPS]),
                float(g[RANGE]), float(g[BIAS]), float(g[LEAST]), float(g[POWER]), float(g[FADE]), uint64_t(f[READS]), f[WHOLE]);
            say(ok), shown[15] += ok;
            break;
        }
        case 4: say(h->endFrame()); break;
        case 5: say(h->eraseAfterGpuIdle(key)); break;
        case 6: if (v) say(v->synchronize(uint64_t(f[REV]), uint64_t(f[BYTES]))); break;
        case 7:
            if (v) {
                const DdgiUpdateBatch t{uint32_t(f[FIRST]), uint32_t(f[PROBES]), uint32_t(f[RAYS])};
                const auto light = v->freshIrradiance(), depth = v->freshVisibility();
                say(dispatchDdgiIrradiance(d, own[0], light, b(f[Q]), b(f[MAT]), v->irr_, t, uint32_t(f[CAP]), uint32_t(f[ROOM]), uint64_t(f[READS])));
                say(dispatchDdgiVisibility(d, own[1], depth, b(f[Q]), b(f[WEIGHT]), v->vis_, t, uint32_t(f[CAP]), uint32_t(f[ROOM]), float(g[RANGE]), float(g[POWER]), uint64_t(f[READS])));
                { const bool ok = v->publish(t, {float(g[KEEP]), float(g[LIMIT]), float(g[FAST]), float(g[UNKNOWN])}, uint64_t(f[LAMPS]), uint64_t(f[TEXELS])); say(ok), done[1] += ok; }
            }
            break;
        case 8:
            if (v) {
                auto next = v->volume().desc();
                next.origin[0] += double(f[X]) * next.spacing + g[PX], next.origin[1] += double(f[Y]) * next.spacing, next.origin[2] += double(f[Z]) * next.spacing;
                { const bool ok = nest->scroll(size_t(f[LEVEL]), next, uint64_t(f[LAMPS]), uint64_t(f[BYTES]), uint64_t(f[TEXELS])); say(ok), done[0] += ok && (f[X] || f[Y] || f[Z]); }
            }
            break;
        case 9: if (v) say(v->volume_.setOffset(uint32_t(f[FIRST]), {g[PX], g[PY], g[PZ]})), [&] { int64_t n = 0; for (size_t i = 0; i < v->volume_.size(); ++i) n += v->volume_.probe(uint32_t(i))->state == decltype(DdgiProbe{}.state)(0); say(n); }(); break;
        case 10: if (nest) f[X] > 0 ? nest->invalidate() : v ? v->invalidate() : (void)0; break;
        case 11: say(h->initialize(d, uint64_t(f[MEM]), uint64_t(f[GPU]))); break;
        case 12: h->shutdownAfterGpuIdle(); break;
        case 13: if (v) say(v->shutdown()); break;
        }
        say(int64_t(h->registry_.gpuBytes())), say(int64_t(h->registry_.cpuBytes()));
        if (v && f[OP] != 5 && f[OP] != 12) say(int64_t(v->metadata().id));
    }
    h->shutdownAfterGpuIdle();
}
#else
using namespace nemi::fledge::detail;
template<class A, class T> static A arr(std::vector<T>& v) { return {reinterpret_cast<decltype(A{}.ptr)>(v.data()), int64_t(v.size() * sizeof(T) / sizeof(*A{}.ptr))}; }
static void play(Card& d, const Scene& s) {
    std::vector<int64_t> script, keys, sets, plans, starts;
    std::vector<double> reals, places;
    for (const auto& x : s.rows) script.insert(script.end(), x.f, x.f + F), reals.insert(reals.end(), x.g, x.g + G);
    for (const auto& k : s.keys) for (uint64_t x : {k.world, k.camera, k.grid, k.deviceGeneration}) keys.push_back(int64_t(x));
    for (const auto& q : s.sets) {
        starts.push_back(int64_t(places.size() / 4)), starts.push_back(int64_t(q.size()));
        for (const auto& p : q) {
            for (int64_t x : {int64_t(p.volume.grid), int64_t(p.volume.volume), int64_t(p.volume.dimensions[0]), int64_t(p.volume.dimensions[1]), int64_t(p.volume.dimensions[2]), int64_t(p.volume.cascade)}) plans.push_back(x);
            for (const auto* a : {&p.irradiance, &p.visibility}) for (int64_t x : {int64_t(a->bytes), int64_t(a->probes), int64_t(a->resolution), int64_t(a->stride), int64_t(a->columns), int64_t(a->rows), int64_t(a->width), int64_t(a->height)}) plans.push_back(x);
            plans.push_back(int64_t(p.bytes));
            for (double x : {p.volume.origin[0], p.volume.origin[1], p.volume.origin[2], p.volume.spacing}) places.push_back(x);
        }
    }
    gfx::DeviceDoor door(d);
    const nemi::fledge::ThreadMemory memory;
    nemi_fdg_rooms_game(door.door(), {[](void* p, int32_t k) -> int32_t {
            auto& d = *static_cast<Card*>(p);
            switch (k) {
            case 0: return int32_t(createDdgiIrradiancePipeline(d).id);
            case 1: return int32_t(createDdgiVisibilityPipeline(d).id);
            case 2: return int32_t(createDdgiTemporalPipeline(d).id);
            case 3: return int32_t(createDdgiScrollPipeline(d).id);
            case 4: return int32_t(createDdgiSamplePipeline(d).id);
            case 5: return int32_t(createDdgiComposePipeline(d).id);
            default: return int32_t(createDdgiPbrPipeline(d).id);
            }
        }, &d},
        {[](void*, int64_t n) { tick(n); }, nullptr}, {[](void*, int64_t x) { say(x); }, nullptr}, int64_t(s.least), int64_t(s.most),
        arr<fl_arr_long>(script), arr<fl_arr_f64>(reals), arr<fl_arr_long>(keys), arr<fl_arr_long>(starts), arr<fl_arr_long>(plans), arr<fl_arr_f64>(places));
}
#endif
static Scene scene(Card& d, int game) {
    Scene s;
    s.least = 20 + below(100), s.most = s.least + below(3000);
    for (int i = 0; i < 4; ++i) s.keys.push_back({1u + below(2), 1u + uint32_t(i), 7u + uint32_t(i / 2), 1});
    if (one(8)) s.keys[1].camera = 0;
    for (int i = 0; i < 6; ++i) {
        std::vector<DdgiCascadePlan> q;
        const uint32_t levels = 1 + below(3), x = 2 + below(4), y = 2 + below(3), z = 2 + below(4);
        std::array<double, 3> eye{};
        for (double& e : eye) e = real(-9, 9);
        const double spacing = one(2) ? 0.5 : real(0.3, 2);
        planDdgiCascades(7 + uint64_t(i / 3), 10 + uint64_t(i) * (one(12) ? 1 : 10), eye, {x, y, z}, spacing, levels, 6, 14, 4096, 100000000, q);
        if (one(9) && q.size() > 1) q[1].volume.spacing = q[0].volume.spacing;
        if (one(12) && !q.empty()) q.back().volume.cascade += 1;
        if (one(12) && !q.empty()) q.back().bytes -= 1 + below(3000);
        if (one(20) && !q.empty()) q.back().visibility.probes += 1;
        if (one(20) && !q.empty()) q.back().volume.dimensions[0] += 1;
        if (one(20)) q.clear();
        s.sets.push_back(q);
    }
    std::vector<int64_t> buffers;
    for (int i = 0; i < 9; ++i) buffers.push_back(int64_t(++d.made)), d.buffers[d.made] = {100000, 1, true};
    int64_t world = 1, lamps = 1, frame = 0;
    int phase = 0;
    for (int k = 0; k < 400; ++k) {
        Row x;
        auto* f = x.f;
        auto* g = x.g;
        const int usual[] = {0, 1, 6, 6, 7, 7, 2, 3, 3, 8, 4};
        f[OP] = k == 0 ? 11 : one(7) ? below(14) : usual[phase++ % 11];
        if ((f[OP] >= 11 || f[OP] == 5) && k && !one(5)) f[OP] = 6;
        f[KEY] = one(4) ? below(4) : 0, f[SET] = f[KEY] / 2 * 3 + (one(6) ? below(3) : 0), f[ROOM] = one(20) ? 0 : 64 + below(100), f[FRAME] = frame += one(9) ? 0 : 1, f[HOT] = one(20);
        f[RAYS] = one(30) ? 0 : 1 + below(8), f[MOST] = below(40);
        for (int i : {Q, MAT, WEIGHT, BASE}) f[i] = one(60) ? 0 : buffers[size_t(one(30) ? below(9) : uint32_t(i))];
        f[TO] = one(40) ? 0 : 900001, f[SLOT] = below(9), f[W] = 1 + below(8), f[H] = 1 + below(8), f[CAP] = one(20) ? below(60) : 100, f[READS] = one(20) ? below(900) : 100000000;
        if (one(12)) ++lamps;
        if (one(25)) ++world;
        f[LAMPS] = one(30) ? 0 : lamps, f[LEVEL] = one(3) ? 0 : below(3), f[REV] = one(40) ? world - 1 : world, f[BYTES] = one(20) ? below(2000) : 1000000, f[TEXELS] = one(30) ? below(3000) : 100000000;
        f[FIRST] = below(one(3) ? 30 : 4), f[PROBES] = below(9), f[X] = int64_t(below(3)) - 1, f[Y] = one(3) ? int64_t(below(5)) - 2 : 0, f[Z] = one(3) ? int64_t(below(3)) - 1 : 0;
        f[WHOLE] = !one(30), f[MEM] = one(9) ? below(4000) : 1000000, f[GPU] = one(9) ? below(3000000) : 100000000;
        g[MS] = one(20) ? NAN : real(1, 20), g[WANTED] = one(30) ? 0 : 10, g[RANGE] = one(40) ? 0 : real(1, 40), g[BIAS] = one(40) ? -1 : 0.1, g[LEAST] = one(40) ? 2 : 0.02, g[POWER] = one(40) ? INFINITY : 50, g[FADE] = one(40) ? 0 : 1;
        g[KEEP] = one(40) ? 1.5 : 0.95, g[LIMIT] = one(40) ? -1 : 0.25, g[FAST] = one(40) ? NAN : 0.7, g[UNKNOWN] = 0.9;
        g[PX] = f[OP] == 8 && !one(20) ? 0 : real(-0.2, 0.2), g[PY] = one(4) ? -0.0 : real(-0.2, 0.2), g[PZ] = one(9) ? 5 : 0;
        s.rows.push_back(x);
    }
    (void)game;
    return s;
}
int main(int n, char** v) {
    const int first = n > 1 ? std::atoi(v[1]) : 0, last = n > 1 ? first + 1 : 300;
    for (const int fails : {0, 20}) for (int game = first; game < last; ++game) {
        r.seed(uint32_t(game * 2 + (fails ? 1 : 0)) + 100);
        Card d;
        card = &d;
        const gfx::Backend all[] = {gfx::Backend::Metal, gfx::Backend::Vulkan, gfx::Backend::Metal, gfx::Backend::Vulkan, gfx::Backend::Vulkan, gfx::Backend::GLES3};
        d.about.backend = all[game % 6], d.fence = 5;
        const Scene s = scene(d, game);
        d.fails = fails;
        play(d, s);
        std::printf("%d/%d %016llx %llu\n", game, fails, (unsigned long long)d.hash, (unsigned long long)d.calls);
    }
    std::fprintf(stderr, "moved %u published %u; ", done[0], done[1]);
    for (uint32_t x : shown) std::fprintf(stderr, "%u ", x);
}
