// liquid.fdg, liquid_lattice.fdg, liquid_flip.fdg and liquid_mesh.fdg give the numbers that the C++ they replaced gave, on every machine.
#include "engine/fluid/Liqua.h"
#include "engine/fluid/LiquaFlip.h"
#include "engine/fluid/LiquaLattice.h"
#include "engine/fluid/LiquaMesh.h"
#include <bit>
#include <chrono>
#include <cstdio>
using namespace nemi;
using namespace nemi::fluid;

struct Rolls {
    uint32_t state;
    int below(int n) { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return int(state % uint32_t(n)); }
    Fixed part(int low, int high) { return Fixed::fromRatio(low + below(high - low + 1), 100); }
    BasicVec3<Fixed> point(int low, int high) { const Fixed x = part(low, high), y = part(low, high), z = part(low, high); return {x, y, z}; }
};
template <class F> static double milliseconds(int times, F run) {
    const auto from = std::chrono::steady_clock::now();
    for (int i = 0; i < times; ++i) run();
    return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count() / times;
}
static void add(uint64_t& to, Fixed v) { to = (to ^ v.bits()) * 1099511628211ull; }

// Particles of every material with a floor, a body that moves, a tap and, in odd worlds, an open side with a zone.
static uint64_t particles(int k) {
    Rolls r{uint32_t(k) * 977u + 5u};
    LiquaParams p;
    p.iterations = 2 + k;
    for (int m = 0; m < 4; ++m) p.materials[m] = liquaPreset<Fixed>(LiquaPreset((k + m) % 5));
    if (k % 2) {
        p.open = true;
        p.limitLo = p.boxLo - BasicVec3<Fixed>{Fixed::fromInt(1), {}, Fixed::fromInt(1)};
        p.limitHi = p.boxHi + BasicVec3<Fixed>{Fixed::fromInt(1), Fixed::fromInt(1), Fixed::fromInt(1)};
    }
    LiquaSolver s;
    uint64_t sum = 0;
    if (!s.configure(p)) return sum;
    BasicLiquaSdf<Fixed> floor;
    floor.dims = {6, 6, 6};
    floor.origin = p.boxLo;
    floor.cell = Fixed::fromRatio(1, 4);
    for (int z = 0; z < 6; ++z) for (int y = 0; y < 6; ++y) for (int x = 0; x < 6; ++x) floor.values.push_back(Fixed::fromRatio(y * 25 - 6 - x, 100));
    s.setSdf(floor);
    s.setApic(k == 2);
    for (int i = 0; i < 300; ++i) s.addParticle(r.point(5, 95), r.point(-100, 100), uint32_t(r.below(4)), r.part(0, 90000));
    BasicLiquaEmitter<Fixed> tap;
    tap.position = {Fixed::fromRatio(1, 2), Fixed::fromRatio(4, 5), Fixed::fromRatio(1, 2)};
    tap.velocity = {{}, Fixed::fromInt(-2), {}};
    tap.radius = Fixed::fromRatio(1, 10);
    for (int i = 0; i < 80; ++i) {
        BasicLiquaBody<Fixed> ball;
        ball.shape = LiquaShape(i / 40);
        ball.center = {Fixed::fromRatio(20 + i % 40, 100), Fixed::fromRatio(3, 10), Fixed::fromRatio(1, 2)};
        ball.halfExtents = {Fixed::fromRatio(1, 8), Fixed::fromRatio(1, 8), Fixed::fromRatio(1, 8)};
        s.setBodies(std::vector{ball});
        s.emit(tap);
        s.step();
        add(sum, s.bodyImpulse(0).x); add(sum, s.bodyImpulse(0).y); add(sum, s.bodyAngularImpulse(0).z);
        sum = (sum ^ s.hash()) * 1099511628211ull;
    }
    for (Fixed v : s.densityRatio()) add(sum, v);
    return sum;
}

static uint64_t lattice(int k) {
    Rolls r{uint32_t(k) * 331u + 7u};
    LiquaLattice a;
    uint64_t sum = 0;
    if (!latticeInit(a, {9u, 7u, uint32_t(5 + k)}, Fixed::fromRatio(60 + 20 * k, 100))) return sum;
    const int cells = int(a.cells.size());
    for (int i = 0; i < 30; ++i) a.solid[size_t(r.below(cells))] = 1;
    for (int i = 0; i < 40; ++i) {
        const auto cell = uint32_t(r.below(cells));
        const BasicVec3<Fixed> way = r.point(-9, 9);
        latticeSeed(a, cell, r.part(60, 150), way);
        latticeSeedSmoke(a, cell, r.part(0, 100));
    }
    std::vector<LatticeCell<Fixed>> next;
    for (int i = 0; i < 100; ++i) latticeStep(a, next);
    for (const auto& cell : a.cells) for (Fixed v : cell) add(sum, v);
    for (Fixed v : a.smoke) add(sum, v);
    return sum;
}

// A block of water that falls apart on the grid, with FLIP and with APIC.
static uint64_t flip(int k) {
    Rolls r{uint32_t(k) * 71u + 3u};
    LiquaParams p;
    p.h = Fixed::fromRatio(1, 8);
    LiquaSolver s;
    uint64_t sum = 0;
    if (!s.configure(p)) return sum;
    s.setApic(k == 1);
    for (int i = 0; i < 400; ++i) s.addParticle(r.point(5, 70), r.point(-100, 100), 0);
    FlipWork<Fixed> work;
    for (int i = 0; i < 40; ++i) {
        if (!flipStep(s, work, uint32_t(1 + r.below(30)))) return 0;
        sum = (sum ^ s.hash()) * 1099511628211ull;
        for (Fixed v : work.pressure) add(sum, v);
    }
    for (const auto& row : s.affine()) for (Fixed v : row) add(sum, v);
    return sum;
}

static uint64_t mesh() {
    Rolls r{17};
    const auto part = [&] { return float(r.below(1024)) / 1024; };
    std::vector<LiquaMeshParticle> points;
    for (int i = 0; i < 60; ++i) {
        LiquaMeshParticle p{};
        p.position = {part(), part(), part()};
        p.radius = .1f + part() / 4;
        p.velocity = {part() * 4 - 2, part() * 4 - 2, part() * 4 - 2};
        p.stretch = i % 3 ? part() : 0;
        points.push_back(p);
    }
    LiquaMesh out;
    if (!buildLiquaMesh({20, 18, 16, {-.3f, -.3f, -.3f}, .0875f, .3f}, points, out)) return 0;
    uint64_t sum = 0;
    for (const auto& v : out.vertices)
        for (float n : {v.position.x, v.position.y, v.position.z, v.active, v.normal.x, v.normal.y, v.normal.z}) sum = (sum ^ std::bit_cast<uint32_t>(n + 0.f)) * 1099511628211ull;
    for (const auto& cell : out.cells) for (uint32_t n : cell) sum = (sum ^ n) * 1099511628211ull;
    return sum;
}

int main() {
    // written down from the C++ of 6.0.0 before the move
    constexpr uint64_t kParticles[]{0x39c77b379aee9512ull, 0xd902d940cb151546ull, 0xb04e29af2c20607cull, 0x8dece11785d5f465ull};
    constexpr uint64_t kLattice[]{0x5b6c95bec45976d4ull, 0x69790e659bb07313ull, 0x6704e989defcaec9ull};
    constexpr uint64_t kFlip[]{0xe81b23d33f3db1b2ull, 0x87702cad5b17ac5cull};
    constexpr uint64_t kMesh = 0x6fc9f879ba620aa6ull;
    int failed = 0;
    for (int k = 0; k < 4; ++k) if (const uint64_t sum = particles(k); sum != kParticles[k]) { std::printf("particles %d: 0x%016llxull\n", k, static_cast<unsigned long long>(sum)); ++failed; }
    for (int k = 0; k < 3; ++k) if (const uint64_t sum = lattice(k); sum != kLattice[k]) { std::printf("lattice %d: 0x%016llxull\n", k, static_cast<unsigned long long>(sum)); ++failed; }
    for (int k = 0; k < 2; ++k) if (const uint64_t sum = flip(k); sum != kFlip[k]) { std::printf("flip %d: 0x%016llxull\n", k, static_cast<unsigned long long>(sum)); ++failed; }
    if (const uint64_t sum = mesh(); sum != kMesh) { std::printf("mesh: 0x%016llxull\n", static_cast<unsigned long long>(sum)); ++failed; }
    LiquaSolver s;
    s.configure({});
    s.fillBox({}, {Fixed::fromInt(1), Fixed::fromRatio(1, 2), Fixed::fromInt(1)}, 0, {});
    LiquaLattice a;
    latticeInit(a, {48, 48, 48}, Fixed::fromInt(1));
    std::vector<LatticeCell<Fixed>> next;
    std::printf("bench %zu particles: %.2f ms, 48x48x48 cells: %.2f ms\n", s.size(), milliseconds(20, [&] { s.step(); }), milliseconds(10, [&] { latticeStep(a, next); }));
    std::puts(failed ? "liquid: FAILED" : "liquid: OK");
    return failed != 0;
}
