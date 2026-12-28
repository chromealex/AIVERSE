// The angles of the simulation in Fledge against those in C++ (engine/core/FixedMath.cpp), to the bit.
#include "engine/core/FixedMath.h"
#include "engine/fledge/Turns.h"
#include <cstdio>
using namespace nemi;
using fledge::Turn;

static uint64_t state = 7;
static uint64_t next() {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return state;
}
// Of all sizes, with many small ones.
static Fixed number() {
    const uint64_t bits = next();
    return Fixed::fromRaw(int64_t(next()) >> (2 + bits % 62));
}

static int wrong = 0;
template <class S, class F> static void compare(const char* name, Turn which, const std::vector<S>& a, const std::vector<S>& b, F old) {
    const std::vector<S> got = fledge::turns<S>(which, a, b);
    int bad = got.size() == a.size() ? 0 : 1;
    for (size_t i = 0; i < got.size() && i < a.size(); ++i) bad += got[i].bits() != old(a[i], b[i]).bits();
    if (bad) std::printf("%s: %d of %zu wrong\n", name, bad, a.size());
    wrong += bad;
}

template <class S> static void all(const std::vector<S>& a, const std::vector<S>& b) {
    compare("sine", Turn::Sine, a, b, [](S x, S) { return fxSinTurns(x); });
    compare("cosine", Turn::Cosine, a, b, [](S x, S) { return fxCosTurns(x); });
    compare("tangent", Turn::Tangent, a, b, [](S x, S) { return fxTanTurns(x); });
    compare("bearing", Turn::Bearing, a, b, [](S y, S x) { return fxAtan2Turns(y, x); });
    compare("arc sine", Turn::ArcSine, a, b, [](S x, S) { return fxAsinTurns(x); });
    compare("arc cosine", Turn::ArcCosine, a, b, [](S x, S) { return fxAcosTurns(x); });
}

int main() {
    std::vector<Fixed> a, b;
    for (int64_t raw = -70000; raw <= 70000; ++raw) {
        a.push_back(Fixed::fromRaw(raw));
        b.push_back(Fixed::fromRaw(raw % 3 ? 65536 : 0));
    }
    for (int i = 0; i < 200000; ++i) {
        a.push_back(number());
        b.push_back(number());
    }
    all(a, b);
    all(std::vector<FloatReal>(a.begin(), a.end()), std::vector<FloatReal>(b.begin(), b.end()));
    std::printf("turns: %zu pairs of numbers in both modes, %d wrong\n", a.size(), wrong);
    return wrong != 0;
}
