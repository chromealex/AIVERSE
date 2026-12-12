// LIQUA CPU reference solver: rest stability, dam break, container bounds, determinism, both scalars.
#include "engine/fluid/Liqua.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>

using namespace aiverse;
using namespace aiverse::fluid;

static int g_failures = 0;
#define CHECK(cond, ...) do { if (!(cond)) { ++g_failures; std::printf("FAIL %s:%d: ", __FILE__, __LINE__); std::printf(__VA_ARGS__); std::printf("\n"); } } while (0)

template <class S>
static BasicLiquaParams<S> boxParams(int sizeTenths) {
    BasicLiquaParams<S> p;
    p.boxHi = {S::fromRatio(sizeTenths, 10), S::fromRatio(sizeTenths, 10), S::fromRatio(sizeTenths / 2, 10)};
    return p;
}

struct Stats { double meanY = 0, maxY = 0, minX = 1e9, maxX = -1e9, maxSpeed = 0, maxDensity = 0, meanDensity = 0; bool finite = true; bool inside = true; };

template <class S>
static Stats stats(const BasicLiquaSolver<S>& s) {
    Stats st;
    const auto& c = s.constants();
    for (size_t i = 0; i < s.size(); ++i) {
        const auto& x = s.positions()[i];
        const auto& v = s.velocities()[i];
        const double px = x.x.toDouble(), py = x.y.toDouble(), pz = x.z.toDouble();
        if (!std::isfinite(px) || !std::isfinite(py) || !std::isfinite(pz)) st.finite = false;
        if (x.x < c.lo.x || c.hi.x < x.x || x.y < c.lo.y || c.hi.y < x.y || x.z < c.lo.z || c.hi.z < x.z) st.inside = false;
        st.meanY += py; st.maxY = std::max(st.maxY, py);
        st.minX = std::min(st.minX, px); st.maxX = std::max(st.maxX, px);
        const double sp = std::sqrt(v.x.toDouble() * v.x.toDouble() + v.y.toDouble() * v.y.toDouble() + v.z.toDouble() * v.z.toDouble());
        st.maxSpeed = std::max(st.maxSpeed, sp);
    }
    for (size_t i = 0; i < s.densityRatio().size(); ++i) {
        const double d = s.densityRatio()[i].toDouble();
        st.maxDensity = std::max(st.maxDensity, d); st.meanDensity += d;
    }
    if (s.size()) { st.meanY /= double(s.size()); st.meanDensity /= double(s.size()); }
    return st;
}

template <class S>
static void testKernels(const char* mode) {
    const S one = S::fromInt(1);
    CHECK(liquaPoly6(S{}) == one, "%s poly6(0) == 1", mode);
    CHECK(liquaPoly6(one) == S{}, "%s poly6(1) == 0", mode);
    CHECK(liquaSpikyOverR(S{}, S::fromRatio(64, 7)) == S{}, "%s spiky(0) == 0", mode);
    const double d0 = liquaLatticeDensity(S::fromRatio(1, 2)).toDouble();
    CHECK(d0 > 3.0 && d0 < 12.0, "%s lattice density %f", mode, d0);
    BasicLiquaParams<S> bad; bad.iterations = 0;
    CHECK(!validLiquaParams(bad), "%s rejects zero iterations", mode);
    bad = {}; bad.boxHi = bad.boxLo;
    CHECK(!validLiquaParams(bad), "%s rejects empty box", mode);
    BasicLiquaSolver<S> s;
    CHECK(!s.addParticle({}), "%s add before configure refused", mode);
}

// A resting block settles without exploding or drifting: speeds die down and density stays near rest.
template <class S>
static void testRest(const char* mode) {
    BasicLiquaSolver<S> s;
    CHECK(s.configure(boxParams<S>(6)), "%s configure", mode);
    const uint32_t n = s.fillBox({S{}, S{}, S{}}, {S::fromRatio(6, 10), S::fromRatio(2, 10), S::fromRatio(3, 10)});
    CHECK(n == 288, "%s fill %u", mode, n);
    const double startMeanY = stats(s).meanY;
    for (int k = 0; k < 240; ++k) s.step();
    const Stats st = stats(s);
    CHECK(st.finite && st.inside, "%s rest finite/inside", mode);
    CHECK(st.maxSpeed < 2.0, "%s rest max speed %f kernel units/s", mode, st.maxSpeed);
    CHECK(st.maxDensity < 1.25, "%s rest max density ratio %f", mode, st.maxDensity);
    CHECK(std::fabs(st.meanY - startMeanY) < 0.5, "%s rest mean height %f -> %f", mode, startMeanY, st.meanY);
    std::printf("%s rest: n=%u meanY %.3f->%.3f maxSpeed %.3f maxDensity %.3f meanDensity %.3f\n", mode, n, startMeanY,
                st.meanY, st.maxSpeed, st.maxDensity, st.meanDensity);
}

// Dam break: a tall column in a corner collapses and spreads over the floor; nothing leaves the container.
template <class S>
static Stats testDamBreak(const char* mode, int steps) {
    BasicLiquaSolver<S> s;
    CHECK(s.configure(boxParams<S>(8)), "%s configure", mode);
    const uint32_t n = s.fillBox({S{}, S{}, S{}}, {S::fromRatio(2, 10), S::fromRatio(5, 10), S::fromRatio(4, 10)});
    const Stats st0 = stats(s);
    for (int k = 0; k < steps; ++k) s.step();
    const Stats st = stats(s);
    CHECK(st.finite && st.inside, "%s dam finite/inside", mode);
    CHECK(st.maxX > st0.maxX + 2.0, "%s dam spread maxX %f -> %f", mode, st0.maxX, st.maxX);
    CHECK(st.meanY < st0.meanY - 0.5, "%s dam fell meanY %f -> %f", mode, st0.meanY, st.meanY);
    std::printf("%s dam: n=%u meanY %.3f->%.3f maxX %.3f->%.3f maxSpeed %.3f\n", mode, n, st0.meanY, st.meanY, st0.maxX,
                st.maxX, st.maxSpeed);
    return st;
}

// Two runs from the same input give the same bits.
template <class S>
static void testDeterminism(const char* mode) {
    uint64_t h[2];
    for (int r = 0; r < 2; ++r) {
        BasicLiquaSolver<S> s;
        s.configure(boxParams<S>(6));
        s.fillBox({S{}, S{}, S{}}, {S::fromRatio(2, 10), S::fromRatio(3, 10), S::fromRatio(3, 10)});
        for (int k = 0; k < 60; ++k) s.step();
        h[r] = s.hash();
    }
    CHECK(h[0] == h[1], "%s hash %llx vs %llx", mode, (unsigned long long)h[0], (unsigned long long)h[1]);
}

// A jet: particles added with a velocity travel along it before gravity bends them down.
template <class S>
static void testJet(const char* mode) {
    BasicLiquaSolver<S> s;
    s.configure(boxParams<S>(10));
    const S speed = S::fromInt(2);
    for (int k = 0; k < 120; ++k) {
        if (k % 4 == 0)
            for (int a = 0; a < 3; ++a)
                s.addParticle({S::fromRatio(5, 100), S::fromRatio(50 + a * 4, 100), S::fromRatio(25, 100)}, {speed, S{}, S{}});
        s.step();
    }
    const Stats st = stats(s);
    CHECK(st.finite && st.inside, "%s jet finite/inside", mode);
    CHECK(st.maxX > 4.0, "%s jet reached x %f kernel units", mode, st.maxX);
}

int main() {
    testKernels<Fixed>("fixed");
    testKernels<FloatReal>("float");
    testRest<Fixed>("fixed");
    testRest<FloatReal>("float");
    const Stats a = testDamBreak<Fixed>("fixed", 240);
    const Stats b = testDamBreak<FloatReal>("float", 240);
    // The two scalars run the same algorithm; the flow is chaotic, so compare only coarse shape.
    CHECK(std::fabs(a.meanY - b.meanY) < 0.75, "fixed/float dam mean height %f vs %f", a.meanY, b.meanY);
    testDeterminism<Fixed>("fixed");
    testDeterminism<FloatReal>("float");
    testJet<Fixed>("fixed");
    testJet<FloatReal>("float");
    if (g_failures) { std::printf("liqua: %d failures\n", g_failures); return 1; }
    std::printf("liqua: all checks passed\n");
    return 0;
}
