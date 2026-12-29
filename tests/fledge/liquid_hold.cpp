// What LIQUA does between the steps (engine/fledge/liquid_hold.fdg) against the digests of the C++ code it came from, on random numbers: particles
// that go in and out, the zone of particles, the trade with a flood, ground, bodies, presets, reports and the surface for pictures.
#include "engine/fluid/GpuLiquaSurface.h"
#include "engine/fluid/LiquaData.h"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <random>
using namespace nemi;
using namespace nemi::fluid;
namespace nw = nemi::lib::nereid;
static std::mt19937_64 rng;
static int64_t in(int64_t a, int64_t b) { return b <= a ? a : a + int64_t(rng() % uint64_t(b - a + 1)); }
static bool chance(int p) { return in(0, 99) < p; }
static Real milli(int64_t a, int64_t b) { return Real::fromRatio(in(a, b), 1000); }
static Vec3 vec(int64_t a, int64_t b) { const Real x = milli(a, b), y = milli(a, b), z = milli(a, b); return {x, y, z}; }
struct Sum {
    uint64_t h = 1469598103934665603ull;
    void u(uint64_t v) { h = (h ^ v) * 1099511628211ull; h ^= h >> 29; }
    void d(double v) { if (v == 0) v = 0; uint64_t b; std::memcpy(&b, &v, 8); u(b); }
    void r(Real v) { d(v.toDouble()); }
    void v(Vec3 a) { r(a.x); r(a.y); r(a.z); }
};
static int kinds[16];

static LiquaParams setup(bool open) {
    LiquaParams p;
    p.h = milli(80, 400);
    p.spacing = milli(400, 700);
    p.density = milli(800000, 1300000);
    p.boxLo = vec(-6000, 3000);
    const Vec3 size = vec(700, 3000);
    p.boxHi = p.boxLo + size;
    for (size_t i = 0; i < p.materials.size(); ++i) p.materials[i] = liquaPreset<Real>(LiquaPreset(in(0, 4)));
    p.open = open;
    if (open) {
        const Vec3 below = vec(200, 6000), above = vec(200, 6000);
        p.limitLo = p.boxLo - below;
        p.limitHi = p.boxHi + above;
    }
    return p;
}
static void fill(LiquaSolver& s, int most) {
    const auto& p = s.params();
    for (int i = int(in(0, most)); i > 0; --i) {
        const Vec3 at = p.boxLo + vec(-2000, 4000), speed = vec(-3000, 3000);
        const auto material = uint32_t(in(0, 8));
        const Real heat = milli(10000, 1300000);
        s.addParticle(at, speed, material, heat);
    }
    if (s.apic()) for (size_t i = 0; i < s.size(); ++i) for (auto& c : s.affineAt(i)) c = milli(-900, 900);
}
static void all(Sum& s, const LiquaSolver& l) {
    s.u(l.size()); s.u(l.hash());
    for (size_t i = 0; i < l.size(); i += 7) { s.v(l.positions()[i]); s.v(l.velocities()[i]); s.r(l.temperatures()[i]); s.u(l.materials()[i]); }
}
static Real hills(Real x, Real z, Real level) { return level + fxSinTurns(x / Real::fromInt(9)) + fxCosTurns(z / Real::fromInt(7)) / Real::fromInt(2); }

static void rows(Sum& s) {
    LiquaSolver l;
    const bool open = chance(50), apic = chance(30);
    l.setApic(apic);
    const auto p = setup(open);
    if (!l.configure(p)) return;
    fill(l, 300);
    all(s, l);
    const Vec3 a = p.boxLo + vec(-500, 1500), b = a + vec(100, 2000);
    const auto slot = uint32_t(in(0, 8));
    const Real warm = milli(0, 90000);
    s.u(l.fillBox(a, b, slot, warm));
    BasicLiquaEmitter<Real> e;
    e.position = p.boxLo + vec(0, 1000);
    e.velocity = vec(-9000, 9000);
    e.radius = milli(0, 500);
    e.material = uint32_t(in(0, 8));
    for (int i = 0; i < 4; ++i) { s.u(l.emit(e)); s.r(e.travel); }
    all(s, l);
    const Vec3 c = p.boxLo + vec(-500, 1500), d = c + vec(0, 2000);
    const uint32_t drained = l.drainBox(c, d), lost = l.removeOutsideLimit();
    s.u(drained); s.u(lost); all(s, l);
    kinds[0] += drained > 0; kinds[1] += lost > 0;
    s.r(l.particleMass());
    s.u(l.neighborParamsFor(size_t(in(0, 3000000))).dims[0]);
}
static void zones(Sum& s) {
    LiquaSolver l;
    const auto p = setup(chance(96));
    if (!l.configure(p)) return;
    fill(l, 60);
    const Real level = p.boxLo.y - milli(-300, 1500);
    if (chance(60)) l.setSdf(liquaHeightSdf(p, [&](Real x, Real z) { return hills(x, z, level); }));
    LiquaZone z;
    z.radius = milli(300, 2500);
    z.depth = milli(100, 1500);
    z.margin = milli(0, 900);
    z.hasLevel = chance(50);
    z.level = p.boxLo.y + milli(0, 1500);
    z.enabled = chance(96);
    Vec3 at = p.boxLo + vec(0, 2000);
    World w;
    const auto lake = w.create();
    nw::WaterBodyComponent body;
    body.footprint = nw::WaterFootprint(in(0, 2));
    body.center = at + vec(-1500, 1500);
    body.halfExtents.x = milli(500, 4000);
    body.halfExtents.y = milli(500, 4000);
    body.radius = milli(500, 4000);
    body.bottomY = p.boxLo.y - milli(0, 1500);
    body.surfaceY = p.boxLo.y + milli(-200, 1500);
    w.add<nw::WaterBodyComponent>(lake, body);
    if (chance(30)) z.water = lake;
    for (int i = 0; i < 5; ++i) {
        const auto water = liquaZoneWater(&w, z, at);
        const auto r = liquaZoneUpdate(l, z, at, water);
        s.u(r.spawned); s.u(r.returned); s.u(z.placed); s.v(z.placedCenter); s.r(z.placedTop); s.r(z.placedBottom); s.u(z.spawned); s.u(z.returned);
        s.u(l.params().zone); s.r(l.params().zoneX); s.r(l.params().zoneTop); s.r(l.constants().zoneR);
        all(s, l);
        kinds[2] += r.spawned > 0; kinds[3] += r.returned > 0; kinds[4] += water.found;
        at = at + vec(-400, 400);
        if (chance(15)) w.get<nw::WaterBodyComponent>(lake).surfaceY += milli(-300, 300);
        if (chance(30)) fill(l, 30);
    }
}
static void lakes(Sum& s) {
    World w;
    LiquaVolume v;
    const auto p = setup(chance(50));
    if (!v.solver.configure(p)) return;
    fill(v.solver, 300);
    const auto tank = w.create();
    w.add<LiquaVolume>(tank, v);
    LiquaNereidLink link;
    link.volume = tank;
    for (int i = int(in(1, 3)); i > 0; --i) {
        nw::WaterBodyComponent b;
        b.footprint = nw::WaterFootprint(in(0, 2));
        b.center = p.boxLo + vec(-500, 2500);
        b.halfExtents.x = milli(-50, 1500);
        b.halfExtents.y = milli(100, 1500);
        b.radius = milli(-50, 1500);
        b.bottomY = p.boxLo.y - milli(-300, 500);
        b.surfaceY = p.boxLo.y + milli(0, 1500);
        b.enabled = chance(90);
        const auto e = w.create();
        w.add<nw::WaterBodyComponent>(e, b);
        if (chance(20)) link.water = e;
    }
    const auto e = w.create();
    w.add<LiquaNereidLink>(e, link);
    handOverToNereid(w);
    const auto& l = w.get<LiquaNereidLink>(e);
    kinds[5] += l.handed > 0;
    s.u(l.handed); s.r(l.handedVolume);
    all(s, w.get<LiquaVolume>(tank).solver);
}
static void floods(Sum& s) {
    LiquaSolver l;
    auto p = setup(chance(30));
    if (!l.configure(p)) return;
    fill(l, 200);
    nw::WaterFloodResource g;
    g.gridCm = uint32_t(in(8, 400));
    g.originXcm = int32_t(in(-900, 300)); g.originZcm = int32_t(in(-900, 300));
    g.externalVolumeCm = chance(8) ? 1000000000ull - uint64_t(in(0, 1)) : uint64_t(in(0, 400));
    const auto body = Entity{};
    for (int x = 0; x < 3; ++x) for (int z = 0; z < 3; ++z) {
        nw::WaterFloodCell c;
        c.x = x; c.z = z; c.groundCm = int32_t(in(-500, 300)); c.volumeCm = uint32_t(in(0, 300));
        c.flowXcmPerSec = int32_t(in(-300, 300)); c.flowZcmPerSec = int32_t(in(-300, 300));
        c.waterBody = body;
        g.cells.push_back(c);
        for (int k = 0; k < 2; ++k) { nw::WaterFloodPort q{x, z, k ? nw::WaterFloodPortKind::Outflow : nw::WaterFloodPortKind::Inflow, 5}; q.waterBody = body; g.ports.push_back(q); }
    }
    for (int i = 0; i < 8; ++i) {
        LiquaFloodLink k;
        k.x = int32_t(in(0, 2)); k.z = int32_t(in(0, 2));
        k.release = chance(50);
        k.lipCm = uint32_t(in(0, 300)); k.maxIntake = uint32_t(in(0, 90)); k.jetCmPerSec = int32_t(in(-5, 900));
        k.carryMm3 = chance(80) ? uint64_t(in(0, 4000000)) : uint64_t(in(0, 110000000000));
        if (k.release && chance(80)) {   // near the box
            auto& c = g.cells[size_t(k.x * 3 + k.z)];
            c.groundCm = int32_t((p.boxLo.y * Real::fromInt(100)).toInt()); c.volumeCm = uint32_t(in(0, 100));
            g.originXcm = int32_t((p.boxLo.x * Real::fromInt(100)).toInt()) - k.x * int32_t(g.gridCm);
            g.originZcm = int32_t((p.boxLo.z * Real::fromInt(100)).toInt()) - k.z * int32_t(g.gridCm);
        }
        s.u(validFloodLink(k));
        const bool look = chance(30);
        const auto mask = [&](const LiquaSolver& t, Vec3 lo, Vec3 hi, std::vector<uint32_t>& out) {
            s.v(lo); s.v(hi);
            out.assign(t.size(), 0);
            for (size_t j = 0; j < t.size(); ++j) out[j] = (j * 7 + size_t(i)) % 3 == 0 || liquaFloodInside(t.worldPosition(j), lo, hi);
            return i % 4 != 0;
        };
        const auto n = exchangeLiquaFlood(l, k, g, look ? LiquaFloodMask(mask) : LiquaFloodMask{});
        kinds[k.release ? 6 : 7] += n > 0;
        s.u(n); s.u(k.carryMm3); s.u(g.externalVolumeCm); s.u(g.revision);
    }
    all(s, l);
}
static void grounds(Sum& s) {
    LiquaVolumeDesc d;
    d.params = setup(chance(50));
    auto& p = d.params;
    if (!validLiquaParams(p)) return;
    if (chance(20)) {
        const auto wide = std::to_string(in(0, 9)), deep = std::to_string(in(0, 9));
        const Json map = Json::parse("{\"size\": [" + wide + ", " + deep + "]}");
        liquaDefaultLimit(d, map);
        s.v(p.limitLo); s.v(p.limitHi);
        if (!validLiquaParams(p)) return;
    }
    if (p.open && chance(80)) { p.limitLo = p.boxLo - vec(100, 1500); p.limitHi = p.boxHi + vec(100, 1500); }
    const Real level = p.boxLo.y + milli(-2500, 1500);
    d.sdf = liquaHeightSdf(p, [&](Real x, Real z) { return hills(x, z, level); });
    kinds[8] += d.sdf.values.empty();
    for (auto n : d.sdf.dims) s.u(n);
    s.v(d.sdf.origin); s.r(d.sdf.cell); s.u(d.sdf.values.size());
    for (size_t i = 0; i < d.sdf.values.size(); i += 13) s.r(d.sdf.values[i]);
    LiquaFillDesc f;
    f.lo = p.boxLo; f.hi = p.boxHi;
    d.fills.push_back(f);
    LiquaVolume v;
    s.u(liquaBuildVolume(d, v));
    const auto& k = v.solver.sdf();
    s.v(k.origin); s.r(k.cell); s.r(v.solver.sdfInvCell());
    for (size_t i = 0; i < k.values.size(); i += 17) s.r(k.values[i]);
    all(s, v.solver);
    std::string bytes;
    Archive out(&bytes);
    io(out, v);
    for (char c : bytes) s.u(uint8_t(c));
}
static void bodies(Sum& s) {
    LiquaSolver l;
    const auto p = setup(false);
    if (!l.configure(p)) return;
    fill(l, 40);
    std::vector<BasicLiquaBody<Real>> list;
    for (int i = int(in(0, 17)); i > 0; --i) {
        LiquaBodyLink link;
        link.shape = LiquaShape(chance(95) ? in(0, 1) : 2);
        link.halfExtents = vec(50, 900);
        WorldTransform t;
        t.position = p.boxLo + vec(0, 2000);
        const Real x = milli(-999, 999), y = milli(-999, 999), z = milli(-999, 999), w = milli(-999, 999);
        t.rotation = {x, y, z, w};
        list.push_back(liquaBodyFrom(link, t));
        for (const auto& a : list.back().axes) s.v(a);
    }
    const bool taken = l.setBodies(list);
    s.u(taken); s.u(l.bodies().size());
    kinds[9] += taken; kinds[10] += !taken;
    for (const auto& b : l.bodies()) { s.v(b.center); s.v(b.halfExtents); s.u(uint32_t(b.shape)); }
    std::vector<Vec3> push(l.bodies().size() * 2);
    for (auto& v : push) v = vec(-900, 900);
    s.u(l.adoptSubstep(l.positions(), l.velocities(), l.temperatures(), push));
    for (size_t b = 0; b < l.bodies().size(); ++b) { s.v(l.bodyImpulse(b)); s.v(l.bodyAngularImpulse(b)); }
}
static void runs(Sum& s) {
    LiquaVolumeDesc d;
    d.params = setup(chance(60));
    d.params.boxHi = d.params.boxLo + vec(500, 900);
    if (!validLiquaParams(d.params)) return;
    if (chance(80)) { LiquaFillDesc f; f.lo = d.params.boxLo; f.hi = d.params.boxHi; f.material = uint32_t(in(0, 7)); f.temperature = milli(500000, 1200000); d.fills.push_back(f); }
    if (chance(50)) { BasicLiquaEmitter<Real> e; e.position = d.params.boxLo + vec(200, 400); e.velocity = vec(-3000, 3000); e.radius = milli(100, 200); d.emitters.push_back(e); }
    if (chance(50)) { LiquaDrainDesc r; r.lo = d.params.boxLo; r.hi = r.lo + vec(100, 400); d.drains.push_back(r); }
    if (d.params.open && chance(50)) { d.zone = true; d.zoneDesc.radius = milli(400, 900); d.zoneDesc.depth = milli(200, 500); d.zoneDesc.center = d.params.boxLo; d.zoneDesc.hasLevel = true; d.zoneDesc.level = d.params.boxLo.y + milli(100, 500); }
    const auto st = liquaRun(d, 2);
    s.u(st.particles); s.u(st.emitted); s.u(st.drained); s.u(st.frozen); s.u(st.lost); s.u(st.zoneSpawned); s.u(st.zoneReturned); s.u(st.steps); s.u(st.hash);
    for (double v : {st.meanY, st.maxY, st.maxSpeed, st.minX, st.maxX, st.minZ, st.maxZ, st.meanTemp}) s.d(v);
    kinds[11] += st.frozen > 0; kinds[12] += st.particles == 0;
}
struct Builder {
    std::vector<float> v; std::vector<uint32_t> t;
    uint32_t addVertex(render::float3 p, render::float3 n, uint32_t c) { for (float x : {p.x, p.y, p.z, n.x, n.y, n.z}) v.push_back(x); return uint32_t(v.size() / 6 - 1) + c % 2; }
    void addTriangle(uint32_t a, uint32_t b, uint32_t c) { t.insert(t.end(), {a, b, c}); }
};
static void surfaces(Sum& s) {
    const Vec3 a = vec(-3000, 3000), b = a + vec(-100, 1500);
    const auto f = [](Vec3 v) { return render::float3{float(v.x.toDouble()), float(v.y.toDouble()), float(v.z.toDouble())}; };
    const float spacing = float(in(0, 200)) / 1000.f;
    const auto wide = liquaSurfaceGrid(f(a), f(b), spacing);
    s.u(wide.nx); s.u(wide.ny); s.u(wide.nz); s.d(wide.origin.x); s.d(wide.origin.y); s.d(wide.origin.z); s.d(wide.step); s.d(wide.iso);
    LiquaMeshGrid g{uint32_t(in(3, 12)), uint32_t(in(3, 12)), uint32_t(in(3, 12)), {0, 0, 0}, 0.1f, 0.4f};
    std::vector<LiquaMeshParticle> list;
    for (int i = int(in(1, 20)); i > 0; --i) list.push_back({f(vec(0, 1000)), 0.15f, f(vec(-900, 900)), 0.f});
    LiquaMesh m;
    if (!buildLiquaMesh(g, list, m)) return;
    if (chance(20) && !m.cells.empty()) {
        auto& cell = m.cells[size_t(in(0, int64_t(m.cells.size()) - 1))];
        const auto how = in(0, 3);
        if (how == 0) cell[0] = 11;
        else if (cell[0] && how == 1) cell[1] = uint32_t(m.vertices.size());
        else if (cell[0] && how == 2) m.vertices[cell[1]].normal.x += 0.1f;
        else if (cell[0]) m.vertices[cell[2]].active = 0;
    }
    Builder out;
    const bool ok = m.append(out, uint32_t(in(0, 1)));
    kinds[13] += ok; kinds[14] += !ok;
    s.u(ok); s.u(out.v.size());
    for (float v : out.v) s.d(v);
    for (uint32_t v : out.t) s.u(v);
}
int main(int argc, char** argv) {
    void (*const parts[])(Sum&) = {rows, zones, lakes, floods, grounds, bodies, runs, surfaces};
    const char* const names[] = {"rows", "zones", "lakes", "floods", "grounds", "bodies", "runs", "surfaces"};
    const int cases[] = {300, 60, 300, 300, 24, 300, 20, 200};
    if (argc > 1 && argv[1][0] == 't') {
        LiquaParams p; p.open = true; p.limitLo = {Real::fromInt(-60), Real::fromInt(-60), Real::fromInt(-60)}; p.limitHi = {Real::fromInt(60), Real::fromInt(60), Real::fromInt(60)};
        LiquaSolver l; l.configure(p);
        LiquaZone z; z.radius = Real::fromInt(2); z.depth = Real::fromInt(1); z.hasLevel = true; z.level = Real::fromInt(1);
        size_t sink = 0;
        const auto time = [&](const char* name, int n, auto f) { double best = 1e18; for (int k = 0; k < 7; ++k) { const auto a = std::chrono::steady_clock::now(); for (int i = 0; i < n; ++i) f(i); best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - a).count() / n); } printf("%-16s %10.2f us\n", name, best); };
        int step = 0;
        time("zone moves", 4, [&](int) { const Vec3 c{Real::fromRatio(++step, 20), {}, {}}; sink += liquaZoneUpdate(l, z, c, liquaZoneWater(nullptr, z, c)).spawned; });
        printf("%zu particles\n", l.size());
        time("drain", 4, [&](int) { sink += l.drainBox(Vec3{Real::fromInt(50), {}, {}}, Vec3{Real::fromInt(51), {}, {}}); });
        time("limit", 4, [&](int) { sink += l.removeOutsideLimit(); });
        time("hash", 4, [&](int) { sink += l.hash(); });
        time("one particle", 2000, [&](int) { sink += l.addParticle({}); });
        time("ground", 2, [&](int) { LiquaParams q; q.boxHi = {Real::fromInt(4), Real::fromInt(2), Real::fromInt(4)}; sink += liquaHeightSdf(q, [&](Real x, Real k) { return x / Real::fromInt(8) + k / Real::fromInt(9); }).values.size(); });
        printf("%zu\n", sink);
        return 0;
    }
    const bool print = argc > 1 && argv[1][0] == 'p';
    const int seed = print ? std::atoi(argv[2]) : 1, times = print ? std::atoi(argv[3]) : 1;
#ifdef NEMI_NUMERIC_FLOAT
    static const uint64_t want[] = {0x1078b5b471459c4cull, 0x6920f1e65c8853e2ull, 0xcdc63dbe56031571ull, 0x25072e748754a0a0ull, 0xec3b330dc508e9b8ull, 0x285157d6c2806bf1ull, 0xbf83d8266cd29fb8ull, 0xf5fc3b5aa2a6bc9eull};
#else
    static const uint64_t want[] = {0x2406e99832b13df9ull, 0x52119298c0cc60c5ull, 0x8928eac5a884f2a6ull, 0x66a523181ff58872ull, 0xd81b9bd349c4dda7ull, 0x88252428906b2800ull, 0x17a38cac50e9d73cull, 0xd6974e3d4df546b4ull};
#endif
    bool ok = true;
    for (size_t i = 0; i < std::size(parts); ++i) {
        rng.seed(uint64_t(seed) * 977 + i);
        Sum s;
        const int step = std::max(1, cases[i] / 10);
        for (int k = 0; k < cases[i] * times; ++k) { parts[i](s); if (print && k % step == 0) printf("%s %d %016llx\n", names[i], k, (unsigned long long)s.h); }
        if (print) printf("%s 0x%016llxull\n", names[i], (unsigned long long)s.h);
        else if (s.h != want[i]) { ok = false; printf("%s: %016llx\n", names[i], (unsigned long long)s.h); }
    }
    if (print) { for (int k : kinds) printf("%d ", k); printf("\n"); }
    if (!print) puts(ok ? "liquid hold ok" : "liquid hold differs from the C++");
    return ok ? 0 : 1;
}
