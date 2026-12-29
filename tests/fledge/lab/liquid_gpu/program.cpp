// The GPU steps of LIQUA: the classes of engine/fluid/GpuLiqua*.h and LiquaGpuStep.h against liquid_gpu.fdg and liquid_steps.fdg, every call written down.
#include "engine/fluid/GpuLiquaFlip.h"
#include "engine/fluid/GpuLiquaFlood.h"
#include "engine/fluid/GpuLiquaLattice.h"
#include "engine/fluid/GpuLiquaSurface.h"
#include "engine/fluid/LiquaData.h"
#include "engine/fluid/LiquaGpuStep.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/neighbour_grid.h"
#include "engine/compute/shaders/generated/radix_sort.h"
#ifndef OLD
#define Vec3 FledgeVec3
#include "engine/fledge/generated/nemi_fdg.h"
#undef Vec3
#endif
#include "recorder_trace.h"
#include <random>
#include <set>
using namespace nemi; using namespace nemi::fluid;
static std::mt19937_64 rng;
static int64_t in(int64_t a, int64_t b) { return b <= a ? a : a + int64_t(rng() % uint64_t(b - a + 1)); }
static bool chance(int p) { return in(0, 99) < p; }
static Real milli(int64_t a, int64_t b) { return Real::fromRatio(in(a, b), 1000); }
static Vec3 vec(int64_t a, int64_t b) { const Real x = milli(a, b), y = milli(a, b), z = milli(a, b); return {x, y, z}; }
static constexpr bool exact = compute::kGpuRealDeterministic<Real>;
static int kinds[24];
static void sum(Real v) { double d = v.toDouble(); if (d == 0) d = 0; add(&d, 8); }

struct Wet : Recorder {
    bool birth = false;   // kernels may be refused too
    std::set<uint32_t> kernels;
    gfx::ComputeHandle createCompute(const gfx::ComputeDesc& d) override {
        if (birth && random(9) == 0) return {};
        add("kernel"), add(d.label && std::strcmp(d.label, "LIQUA mesh") ? d.label : "LIQUA surface"), add(d.glsl), add(d.msl), add(uint64_t(d.vulkanLayout)), add(d.storageUniformSlots), add(d.glesBufferMask), add(d.glesPortable);
        kernels.insert(++next);
        return {next};
    }
    gfx::BufferHandle createBuffer(const gfx::BufferDesc& d) override { auto e = d; if (!e.label) e.label = ""; if (e.data) add(e.data, e.size); return Recorder::createBuffer(e); }
    void destroyCompute(gfx::ComputeHandle h) override { gone += 7000003ull * h.id; kernels.erase(h.id); }
    void beginFrame(int w, int h) override { add("frame"), add(uint64_t(w)), add(uint64_t(h)); }
    void endFrame() override { add("frame end"); }
    bool waitForSubmittedGpuWork() override { add("wait"); return accepts(); }
    bool readBuffer(gfx::BufferHandle h, void* to, size_t bytes) override {
        add("get"), add(h.id), add(bytes);
        auto* w = static_cast<uint32_t*>(to);
        for (size_t i = 0; i < bytes / 4; ++i) {
            if (exact) w[i] = i % 2 ? (random(2) ? 0 : 0xffffffffu) : random(1u << 30) * 4;
            else { const float f = around(4); std::memcpy(w + i, &f, 4); }
        }
        return accepts();
    }
    bool gpuHealthy() const override { return healthy; }
};

static LiquaParams setup(bool open) {
    LiquaParams p;
    p.h = milli(80, 400); p.spacing = milli(400, 700); p.density = milli(800000, 1300000);
    p.boxLo = vec(-6000, 3000);
    const Vec3 size = vec(700, 3000);
    p.boxHi = p.boxLo + size;
    p.maxNeighbors = uint32_t(in(20, 60)); p.iterations = int(in(1, 5));
    for (size_t i = 0; i < p.materials.size(); ++i) p.materials[i] = liquaPreset<Real>(LiquaPreset(in(0, 4)));
    p.open = open;
    if (open) { const Vec3 below = vec(200, 6000), above = vec(200, 6000); p.limitLo = p.boxLo - below; p.limitHi = p.boxHi + above; }
    return p;
}
static void more(LiquaSolver& s, int n) {
    for (; n > 0; --n) {
        const Vec3 at = s.params().boxLo + vec(-200, 3000), speed = vec(-3000, 3000);
        const auto material = uint32_t(in(0, 7));
        const Real heat = milli(10000, 1300000);
        s.addParticle(at, speed, material, heat);
    }
}
static void all(const LiquaSolver& l) {
    add(l.size());
    for (size_t i = 0; i < l.size(); ++i) {
        for (const auto& v : {l.positions()[i], l.velocities()[i]}) { sum(v.x); sum(v.y); sum(v.z); }
        sum(l.temperatures()[i]); add(l.materials()[i]);
    }
}
static void bodies(LiquaSolver& s) {
    std::vector<BasicLiquaBody<Real>> list(size_t(in(1, 5)));
    for (auto& b : list) { b.shape = LiquaShape(in(0, 1)); b.center = vec(-3000, 3000); b.halfExtents = vec(10, 900); }
    s.setBodies(list);
}

struct Tick { int what; int key; uint32_t count; bool fresh; };
struct Play {   // one scenario, the same on both sides
    Wet d;
    LiquaSolver live[4];
    int turns = 0, most = int(in(3, 14));
    uint32_t spare = uint32_t(chance(50) ? 64 : in(1, 5));
    int grows = 0;
    Play() {
        const gfx::Backend b[] = {gfx::Backend::Metal, gfx::Backend::Vulkan, gfx::Backend::GLES3};
        d.about.backend = b[in(0, 2)];
        d.compute = chance(96);
    }
    Tick next() {
        d.next_frame();
        if (turns++ >= most) return {0};
        d.refuses = chance(20) ? uint32_t(in(20, 400)) : 0;
        d.healthy = chance(95);
        const int dice = int(in(0, 99));
        if (dice < 6) return {2};
        if (dice < 10) return {3};
        const int key = int(in(0, 3));
        auto& s = live[key];
        const bool fresh = !s.configured() || chance(15);
        if (fresh) {
            s = {};
            const auto p = setup(chance(50));
            s.configure(p);
            if (chance(50)) { const Real level = p.boxLo.y + milli(-300, 700); s.setSdf(liquaHeightSdf(p, [&](Real x, Real z) { return level + x / Real::fromInt(8) - z / Real::fromInt(5); })); }
            if (chance(30)) bodies(s);
        }
        if (chance(fresh ? 85 : 30)) more(s, int(in(0, 200)));
        const bool has = !s.bodies().empty();
        return {1, key, uint32_t(has && chance(90) ? 1 : in(0, 6)), fresh};
    }
    void grow(LiquaSolver& s) { ++grows; if (chance(60)) more(s, int(in(0, 40))); }
    void after(Tick t, bool ok, bool again, uint64_t batches, uint64_t steps, size_t volumes, size_t n0) {
        auto& s = live[t.key];
        add(ok); add(again); add(batches); add(steps); add(volumes);
        kinds[0] += ok; kinds[1] += again; kinds[2] += ok && !s.bodies().empty(); kinds[3] += !ok && !again; kinds[4] += ok && s.size() > n0;
        if (!ok) while (s.size() > n0) s.removeParticle(s.size() - 1);
        all(s);
        if (ok) for (size_t b = 0; b < s.bodies().size(); ++b) for (const auto& v : {s.bodyPush(b), s.bodyTorquePush(b)}) { sum(v.x); sum(v.y); sum(v.z); }
    }
};

static compute::Kernel source(int i) {
    namespace k = compute::liqua; namespace n = compute::neighbour_grid; namespace r = compute::radix_sort;
    switch (i) {
        case 0: return k::predict(exact); case 1: return k::pressure(exact); case 2: return k::correct(exact); case 3: return k::apply(exact);
        case 4: return k::velocity(exact); case 5: return k::viscosity(exact); case 6: return k::clear(exact); case 7: return k::bodies(exact);
        case 8: return k::heat(exact); case 9: return k::settle(exact);
        case 10: return n::keys(); case 11: return n::clear(); case 12: return n::findRanges(); case 13: return n::neighbours(); case 14: return n::nearest();
        case 15: return r::count(); case 16: return r::scan(); case 17: return r::add(); default: return r::scatter();
    }
}

#ifdef OLD
static void play(bool birth) {
    Play p;
    p.d.birth = birth;
    {
        LiquaGpuStepper g;
        // the new one makes its kernels at once, so do it here with a batch of nothing that is left
        for (;;) {
            const Tick t = p.next();
            if (!t.what) break;
            if (t.what == 2) { g.retain([](uint64_t k) { return k % 2 == 0; }); continue; }
            if (t.what == 3) { g.shutdown(); continue; }
            auto& s = p.live[t.key];
            g.setInitialHeadroom(p.spare);
            const size_t n0 = s.size();
            const bool ok = g.substeps(p.d, nullptr, uint64_t(t.key), s, t.count, [&](uint32_t) { p.grow(s); });
            p.after(t, ok, g.retry(), g.batches(), g.steps(), g.volumes(), n0);
        }
    }
    p.d.next_frame();
    add(p.d.buffers.size()); add(p.d.kernels.size());
}
#else
#if NEMI_NUMERIC_FLOAT
using R = ::Float; using Line = fl_arr_Float;
#define LAB(x) x##_float
#else
using R = ::Fix; using Line = fl_arr_Fix;
#define LAB(x) x
#endif
static_assert(sizeof(R) == sizeof(Real));
template <class T> Line row(const T* p, size_t n) { return {reinterpret_cast<R*>(const_cast<T*>(p)), int64_t(n)}; }
template <class T> Line row(const std::vector<T>& v) { return row(v.data(), v.size() * sizeof(T) / sizeof(Real)); }
static fl_arr_u32 words(const uint32_t* p, size_t n) { return {const_cast<uint32_t*>(p), int64_t(n)}; }
static fl_arr_int ints(const void* p, size_t n) { return {static_cast<int32_t*>(const_cast<void*>(p)), int64_t(n)}; }
static void play(bool birth) {
    Play p;
    p.d.birth = birth;
    gfx::DeviceDoor door(p.d);
    std::vector<compute::Kernel> made;
    for (int i = 0; i < 19; ++i) made.push_back(source(i));
    constexpr size_t most = 9000, ground = 4000000;
    int64_t facts[12] = {};
    fledge::LiquidSetup<Real> l{};
    std::array<Real, 38> numbers{};
    int32_t cells[3]{}, size[3]{};
    Real origin[4]{};
    std::vector<Real> samples(ground), body(75), heat(most), push(30);
    std::vector<Vec3> x(most), v(most);
    std::vector<uint32_t> mat(most), shapes(5);
    Tick now{};
    size_t n0 = 0;
    const auto copy = [&](LiquaSolver& s) {
        if (s.size() > most) std::printf("too many\n"), std::abort();
        std::copy(s.positions().begin(), s.positions().end(), x.begin()); std::copy(s.velocities().begin(), s.velocities().end(), v.begin());
        std::copy(s.materials().begin(), s.materials().end(), mat.begin()); std::copy(s.temperatures().begin(), s.temperatures().end(), heat.begin());
    };
    auto turn = [&](int round) -> int {
        if (now.what == 1) {
            auto& s = p.live[now.key];
            const bool ok = facts[6];
            if (ok) {
                std::vector<Vec3> px(x.begin(), x.begin() + s.size()), pv(v.begin(), v.begin() + s.size()), pp(s.bodies().size() * 2);
                std::memcpy(pp.data(), push.data(), pp.size() * sizeof(Vec3));
                if (!s.adoptSubstep(px, pv, {heat.begin(), heat.begin() + s.size()}, pp)) std::abort();
            }
            p.after(now, ok, facts[7], uint64_t(facts[8]), uint64_t(facts[9]), size_t(facts[10]), n0);
        }
        now = p.next();
        if (now.what != 1) return now.what;
        auto& s = p.live[now.key];
        l = liquaSetup(s.params());
        std::copy(s.constants().numbers().begin(), s.constants().numbers().end(), numbers.begin());
        const auto& g = s.sdf();
        if (g.values.size() > ground) std::printf("too large %zu\n", g.values.size()), std::abort();
        for (int a = 0; a < 3; ++a) cells[a] = int(s.constants().gridDims[a]), size[a] = int(g.dims[a]);
        origin[0] = g.origin.x; origin[1] = g.origin.y; origin[2] = g.origin.z; origin[3] = s.sdfInvCell();
        std::copy(g.values.begin(), g.values.end(), samples.begin());
        for (size_t b = 0; b < s.bodies().size(); ++b) {
            shapes[b] = uint32_t(s.bodies()[b].shape);
            const auto& q = s.bodies()[b];
            const Vec3 five[] = {q.center, q.halfExtents, q.axes[0], q.axes[1], q.axes[2]};
            std::memcpy(&body[15 * b], five, sizeof five);
        }
        n0 = s.size();
        copy(s);
        facts[0] = now.key; facts[1] = now.count; facts[2] = int64_t(n0); facts[3] = int64_t(g.values.size()); facts[4] = int64_t(s.bodies().size()); facts[5] = p.spare;
        return 1;
    };
    auto grow = [&](int) -> int { auto& s = p.live[now.key]; p.grow(s); copy(s); return int(s.size()); };
    using T = decltype(turn); using G = decltype(grow);
    LAB(nemi_fdg_lab_steps)(door.door(), exact, {[](void* c, int32_t i) { return static_cast<void*>(static_cast<compute::Kernel*>(c) + i); }, made.data()}, {facts, 12},
        row(l.setup.data(), l.setup.size()), ints(l.counts.data(), l.counts.size()), row(numbers.data(), 38), ints(cells, 3), ints(size, 3), row(origin, 4), row(samples),
        words(shapes.data(), 5), row(body), row(x), row(v), words(mat.data(), most), row(heat), row(push),
        {[](void* c, int32_t i) { return int32_t((*static_cast<T*>(c))(i)); }, &turn}, {[](void* c, int32_t i) { return int32_t((*static_cast<G*>(c))(i)); }, &grow});
    p.d.next_frame();
    add(p.d.buffers.size()); add(p.d.kernels.size());
    if (!p.d.buffers.empty() || !p.d.kernels.empty()) std::printf("left behind\n");
}
#endif

// ---- the other kernels: water on a grid, the lattice, the marks of a flood, the mesh and the surface
#ifndef OLD
struct Set {   // what a class of the old code compiles
    spatial::GpuKernelSet set;
    bool ok = false;
    fl_arr_u32 list() { return words(reinterpret_cast<const uint32_t*>(set.kernels().data()), set.kernels().size()); }
};
#endif
static gfx::BufferHandle room(Wet& d, size_t bytes) {   // sometimes too small
    gfx::BufferDesc b; b.type = gfx::BufferType::Storage;
    b.size = std::max<size_t>(16, chance(97) ? bytes + size_t(in(0, 2)) * 16 : bytes / 2);
    return d.createBuffer(b);
}
static void others() {
    Wet d;
    d.about.backend = chance(90) ? gfx::Backend::Metal : gfx::Backend::WebGPU;
    const uint32_t one = compute::kGpuRealWords<Real> * 4;
    LiquaSolver s;
    s.setApic(chance(50));
    auto p = setup(false);
    for (auto& m : p.materials) { m = {}; }
    p.h = Real::fromRatio(1, 4); p.particleRadius = Real::fromRatio(1, 50);
    const int nx = int(in(2, 9)), ny = int(in(2, 9)), nz = int(in(2, 9));
    p.boxHi = p.boxLo + Vec3{Real::fromInt(nx), Real::fromInt(ny), Real::fromInt(nz)} * p.h;
    s.configure(p);
    for (int i = int(in(0, 200)); i > 0; --i) { const Vec3 at = p.boxLo + vec(0, 3000), speed = vec(-3000, 3000); s.addParticle(at, speed, 0, p.ambientTemp); }
    if (s.apic()) for (size_t i = 0; i < s.size(); ++i) for (auto& c : s.affineAt(i)) c = milli(-900, 900);
    FlipGrid grid;
    const bool can = flipGrid(s, grid);
    const LatticeSize size{uint32_t(in(chance(5) ? 0 : 2, 9)), uint32_t(in(2, 9)), uint32_t(in(2, 9))};
    const Real omega = chance(90) ? milli(1, 1000) : milli(-300, 1900);
    const Vec3 lo = vec(-3000, 3000), hi = lo + vec(0, 3000);
    LiquaMeshGrid mg{uint32_t(in(chance(5) ? 0 : 2, 14)), uint32_t(in(2, 14)), uint32_t(in(2, 14)), {}, 0.05f, 0.3f};
    mg.origin.x = around(3); mg.origin.y = around(3); mg.origin.z = around(3); mg.step = 0.01f + part(); mg.iso = 0.1f + part();
    std::vector<LiquaMeshParticle> points(size_t(in(chance(10) ? 0 : 1, 90)));
    for (auto& q : points) { float f[8]; for (auto& v : f) v = around(5); std::memcpy(&q, f, 32); }
    const size_t n = s.size(), wide = s.apic() ? 15 : 6, cells = can ? grid.count : 1, sites = size_t(size[0]) * size[1] * size[2], nodes = size_t(mg.nx) * mg.ny * mg.nz;
    const uint32_t colour = random(1u << 30);
    const int rounds = int(in(chance(5) ? 0 : 1, 30));
    int good[7] = {};
#ifdef OLD
    GpuLiquaFlip<Real> flip; GpuLiquaLattice<Real> lattice; GpuLiquaSmoke<Real> smoke; GpuLiquaFlood<Real> flood; GpuLiquaMesh mesh; GpuLiquaSurface surface;
    flip.initialize(d); lattice.initialize(d); smoke.initialize(d); flood.initialize(d); mesh.initialize(d);
#else
    gfx::DeviceDoor door(d);
    Set flip, lattice, smoke, flood, mesh, draw;
    flip.set.initialize(d, {compute::liqua_flip::gather(exact), compute::liqua_flip::relax(exact), compute::liqua_flip::advance(exact)}, "LIQUA FLIP");
    lattice.set.initialize(d, {compute::liqua_lattice::flow(exact)}, "LIQUA D3Q19");
    smoke.set.initialize(d, {compute::liqua_lattice::smoke(exact)}, "LIQUA tracer");
    flood.set.initialize(d, {compute::liqua_flood::inside(exact)}, "LIQUA flood");
    mesh.set.initialize(d, {compute::liqua_surface::amount(), compute::liqua_surface::triangles()}, "LIQUA mesh");
    int64_t kept[14] = {};
    const auto params = liquaSetup(p);
    std::array<Real, 38> numbers;
    std::copy(s.constants().numbers().begin(), s.constants().numbers().end(), numbers.begin());
    const int32_t box[3] = {int(size[0]), int(size[1]), int(size[2])}, gs[3] = {int(grid.size[0]), int(grid.size[1]), int(grid.size[2])};
    const auto as = [](Real v) { R r; std::memcpy(&r, &v, sizeof r); return r; };
    const Samples ms{int(mg.nx), int(mg.ny), int(mg.nz), mg.origin.x, mg.origin.y, mg.origin.z, mg.step, mg.iso};
#endif
    {
#ifdef OLD
        const auto w = flipPack(s);
#else
        std::vector<uint32_t> w(n * wide * one / 4);
        const std::vector<std::array<Real, 9>> none;
        const auto& tw = s.apic() ? s.affine() : none;
        LAB(nemi_fdg_liquid_gpu_flip_state)(row(s.positions()), row(s.velocities()), row(tw), exact, words(w.data(), w.size()));
#endif
        add(w.data(), w.size() * 4);
    }
    for (int turn = 0; turn < 3; ++turn) {
        d.next_frame();
        d.refuses = 0;
        std::vector<gfx::BufferHandle> b;
        for (size_t bytes : {n * wide * one, n * wide * one, cells * 4 * one, cells * one, cells * one}) b.push_back(room(d, bytes));
        for (size_t bytes : {sites * 19 * one, sites * 4, sites * 19 * one, sites * one, sites * one}) b.push_back(room(d, bytes));
        for (size_t bytes : {n * 3 * one, n * 4}) b.push_back(room(d, bytes));
        for (size_t bytes : {points.size() * 32, sizeof(liquaMeshCases()), nodes * 16, nodes * 96, nodes * 124}) b.push_back(room(d, bytes));
        if (chance(5)) b[size_t(in(0, 16))] = b[size_t(in(0, 16))];
        d.refuses = chance(30) ? 60 : 0;
        bool r[6]; uint32_t indices = 0;
#ifdef OLD
        r[0] = flip.step(d, s, {b[0], b[1], b[2], b[3], b[4]}, uint32_t(rounds));
        r[1] = lattice.step(d, size, omega, b[5], b[6], b[7]);
        r[2] = smoke.step(d, size, b[5], b[6], b[8], b[9]);
        r[3] = flood.classify(d, uint32_t(n), lo, hi, b[10], b[11]);
        r[4] = mesh.encode(d, mg, uint32_t(points.size()), b[12], b[13], b[14], b[15], b[16]);
        GpuLiquaSurface::Output out;
        r[5] = surface.encode(d, mg, points, colour, out);
        indices = out.indexCount;
        add(out.vb.id); add(out.ib.id);
#else
        const auto ids = [&](std::initializer_list<int> list) { static thread_local int32_t x[8]; int c = 0; for (int i : list) x[c++] = int32_t(b[size_t(i)].id); return fl_arr_int{x, c}; };
        r[0] = can && LAB(nemi_fdg_liquid_gpu_flip_step)(door.door(), flip.list(), ids({0, 1, 2, 3, 4}), ints(gs, 3), row(numbers.data(), 38), as(p.dt), int(n), s.apic(), rounds, exact);
        r[1] = LAB(nemi_fdg_liquid_gpu_lattice_step)(door.door(), lattice.list(), ids({5, 6, 7}), ints(box, 3), as(omega), exact);
        r[2] = LAB(nemi_fdg_liquid_gpu_lattice_smoke)(door.door(), smoke.list(), ids({5, 6, 8, 9}), ints(box, 3), as(omega), exact);
        const Vec3 both[2] = {lo, hi};
        r[3] = LAB(nemi_fdg_liquid_gpu_flood)(door.door(), flood.list(), ids({10, 11}), int64_t(n), row(both, 6), exact);
        r[4] = nemi_fdg_liquid_gpu_mesh(door.door(), mesh.list(), ids({12, 13, 14, 15, 16}), ms, int64_t(points.size()));
        // the old class compiles its kernels when it is first needed
        if (!draw.ok && !points.empty() && liquaMeshNodes(mg, points.size()) && d.about.backend != gfx::Backend::WebGPU)
            draw.ok = draw.set.initialize(d, {compute::liqua_surface::amount(), compute::liqua_surface::triangles(), compute::liqua_surface::toDraw()}, "LIQUA surface");
        indices = uint32_t(nemi_fdg_liquid_gpu_surface(door.door(), draw.list(), {kept, 14}, ms, {reinterpret_cast<float*>(points.data()), int64_t(points.size() * 8)}, colour));
        r[5] = indices != 0;
        add(r[5] ? kept[5] : 0); add(r[5] ? kept[6] : 0);
#endif
        add(indices);
        for (int i = 0; i < 6; ++i) add(r[i]), kinds[8 + i] += r[i];
        points.resize(size_t(in(1, 90)), LiquaMeshParticle{{1, 2, 3}, 1, {1, 1, 1}, 0});
    }
#ifdef OLD
    surface.shutdown();
    flip.shutdown(d); lattice.shutdown(d); smoke.shutdown(d); flood.shutdown(d); mesh.shutdown(d);
#else
    nemi_fdg_liquid_gpu_surface_release(door.door(), {kept, 14});
    for (auto* x : {&flip, &lattice, &smoke, &flood, &mesh, &draw}) x->set.shutdown(d);
#endif
    d.next_frame();
    add(d.buffers.size()); add(d.kernels.size());
}

int main(int, char** v) {
    const int seed = std::atoi(v[2]), n = std::atoi(v[3]) * 60;
    rng.seed(uint64_t(seed)); state = 77777 + uint64_t(seed) * 1000003;
    for (int i = 0; i < n; ++i) {
        const auto r = rng;
        rng.seed(uint64_t(seed) * 100000 + uint64_t(i)); state = 99 + uint64_t(i) * 7919 + uint64_t(seed) * 104729;
        play(false);
        others(); others();
        std::printf("%d %08x\n", i, digest);
        rng = r;
    }
#ifndef OLD
    const auto kept = digest; int alive = 0;
    for (int i = 0; i < 40; ++i) play(true);
    digest = kept;
#endif
    for (int i = 8; i < 14; ++i) std::fprintf(stderr, "%d ", kinds[i]);
    std::fprintf(stderr, "ok %d again %d bodies %d refused %d grown %d\n", kinds[0], kinds[1], kinds[2], kinds[3], kinds[4]);
}
