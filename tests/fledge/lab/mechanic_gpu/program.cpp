#include "engine/mechanics/GpuPolaris.h"
#include "engine/mechanics/GpuResonance.h"
#include "engine/mechanics/GpuUmbra.h"
#include "engine/compute/fledge/DeviceDoor.h"
#ifndef OLD
#define Vec3 FledgeVec3
#define Vec2 FledgeVec2
#include "engine/fledge/generated/nemi_fdg.h"
#undef Vec3
#undef Vec2
#endif
#include "tests/fledge/recorder.h"
#include <random>
using namespace nemi; namespace mech = nemi::lib::mechanics;
static std::mt19937_64 rng;
static int64_t in(int64_t a, int64_t b) { return b <= a ? a : a + int64_t(rng() % uint64_t(b - a + 1)); }
static bool chance(int p) { return in(0, 99) < p; }
static Real milli(int64_t a, int64_t b) { return Real::fromRatio(in(a, b), 1000); }
static constexpr bool exact = compute::kGpuRealDeterministic<Real>;
static int kinds[10];
int main(int, char** a) {
    const int seed = std::atoi(a[2]), n = std::atoi(a[3]) * 4000;
    for (int i = 0; i < n; ++i) {
        rng.seed(uint64_t(seed) * 1000003 + uint64_t(i)); state = 99 + uint64_t(i) * 7919 + uint64_t(seed) * 104729;
        const int kind = int(in(0, 4));
        Real v[15]; int poles[3] = {kind, 0, 0};
        for (auto& x : v) x = milli(-3000, 3000);
        if (kind == 0) { v[12] = milli(-2000, 0); v[1] = milli(1000, 6000); for (int c = 1; c < 4; ++c) v[3 * c + 1] = v[12] + milli(0, 2000); if (chance(5)) v[in(0, 12)] = Real::fromInt(in(-300, 300)); }
        if (kind == 1) { v[14] = milli(-20, 900); if (chance(5)) v[in(0, 13)] = Real::fromInt(in(-6000, 6000)); }
        if (kind == 2) { v[0] = milli(-10, 900000); v[1] = milli(-10, 1010); v[2] = milli(-10, 900000); v[3] = milli(900, 60000); v[4] = milli(-10, 1010); v[5] = milli(-10, 1010); v[6] = milli(-10, 1010); if (chance(10)) v[0] = Real{}; }
        if (kind == 3) { for (int k = 0; k < 3; ++k) v[k] = milli(-20, 1020); poles[1] = int(chance(5) ? in(0, 70000) : in(0, 9)); }
        if (kind == 4) { for (int k : {0, 3}) { v[k] = milli(-10, 1010); v[k + 1] = milli(500, 5000); v[k + 2] = milli(0, 9000); } poles[1] = int(in(chance(3) ? -2 : -1, 1)); poles[2] = int(in(-1, 1)); }
        std::vector<uint32_t> w; bool ok = true;
        Recorder d;
        const uint32_t word = compute::kGpuRealWords<Real> * 4, count = uint32_t(chance(5) ? 0 : in(1, 500));
        const int wide[5][2] = {{12, 6}, {15, 3}, {5, 1}, {4, 1}, {7, 3}};
        const auto buffer = [&](int each) { gfx::BufferDesc b; b.type = gfx::BufferType::Storage; b.size = std::max<size_t>(16, size_t(each) * word * (chance(95) ? count : count / 2)); b.label = ""; return d.createBuffer(b); };
        const auto x = buffer(wide[kind][0]); auto y = buffer(wide[kind][1]); if (chance(4)) y = x;
        if (chance(3)) d.fence = 0;
        const uint32_t refuse = chance(20) ? 3 : 0;
        bool ran = false;
        const auto say = [&](auto& g, auto go) { g.initialize(d); d.refuses = refuse; ran = go(g); };
#ifdef OLD
        using V = Vec3;
        if (kind == 0) { mech::umbra::Projection p; p.source = V{v[0], v[1], v[2]}; for (size_t c = 0; c < 3; ++c) p.caster[c] = V{v[3 * c + 3], v[3 * c + 4], v[3 * c + 5]}; p.receiverY = v[12]; ok = mech::umbra::GpuUmbra<>::append(w, p); }
        if (kind == 1) { mech::umbra::Support s; for (size_t c = 0; c < 3; ++c) s.before[c] = {v[2 * c], v[2 * c + 1]}, s.after[c] = {v[6 + 2 * c], v[7 + 2 * c]}; s.foot = {v[12], v[13]}; s.halfWidth = v[14]; ok = mech::umbra::GpuUmbra<>::appendSupport(w, s); }
        if (kind == 2) ok = mech::resonance::GpuResonance<>::appendSample(w, {v[0], v[1]}, {v[2], v[3], v[4], v[5]}, v[6]);
        if (kind == 3) ok = mech::resonance::GpuResonance<>::appendLink(w, {v[0], v[1], v[2], uint32_t(poles[1])});
        if (kind == 4) mech::polaris::GpuPolaris<>::appendPair(w, {mech::polaris::Pole(poles[1]), v[0], v[1], v[2]}, {mech::polaris::Pole(poles[2]), v[3], v[4], v[5]}, V{v[6], v[7], v[8]});
        if (kind < 2) { mech::umbra::GpuUmbra<> g; say(g, [&](auto& q) { return kind ? q.dispatchSupport(d, count, x, y) : q.dispatch(d, count, x, y); }); }
        else if (kind < 4) { mech::resonance::GpuResonance<> g; say(g, [&](auto& q) { return kind == 3 ? q.dispatchLinks(d, count, x, y) : q.dispatch(d, count, x, y); }); }
        else { mech::polaris::GpuPolaris<> g; say(g, [&](auto& q) { return q.dispatch(d, count, x, y); }); }
#else
        w.resize(40);
#if NEMI_NUMERIC_FLOAT
        const int got = nemi_fdg_lab_add_float({reinterpret_cast<::Float*>(v), kind == 0 ? 13 : 15}, {poles, 3}, exact, {w.data(), 40});
#else
        const int got = nemi_fdg_lab_add({reinterpret_cast<::Fix*>(v), kind == 0 ? 13 : 15}, {poles, 3}, exact, {w.data(), 40});
#endif
        ok = got >= 0; w.resize(size_t(std::max(got, 0)));
        spatial::GpuKernelSet s;
        if (kind < 2) s.initialize(d, {compute::umbra::shadows(exact)}, "UMBRA triangles");
        else if (kind < 4) s.initialize(d, {compute::resonance::levels(exact)}, "RESONANCE envelope");
        else s.initialize(d, {compute::polaris::pairForces(exact)}, "POLARIS pairs");
        d.refuses = refuse;
        gfx::DeviceDoor door(d);
        ran = nemi_fdg_lab_run(door.door(), kind, int(s.kernels()[0].id), count, int(x.id), int(y.id), exact);
#endif
        kinds[kind] += ok; kinds[5 + kind] += ran;
        add(ok); add(ran); add(w.size()); add(w.data(), w.size() * 4);
        if (i % 100 == 99) std::printf("%d %08x\n", i, digest);
    }
    for (int k : kinds) std::fprintf(stderr, "%d ", k);
    std::fprintf(stderr, "\n");
}
